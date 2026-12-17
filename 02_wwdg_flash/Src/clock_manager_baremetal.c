#include <stdint.h>

#include "clock_manager.h"
#include "clock_config.h"


/* -------------------------------------------------------------------------- */
/* RCC memory-mapped registers                                                 */
/* -------------------------------------------------------------------------- */

#define RCC_BASE_ADDRESS       (0x40021000UL)

#define RCC_CR_OFFSET          (0x00UL)
#define RCC_CFGR_OFFSET        (0x04UL)
#define RCC_CFGR2_OFFSET       (0x2CUL)

/*
 * MMIO32(address): access a 32-bit memory-mapped peripheral register.
 * volatile prevents the compiler from removing/caching hardware accesses.
 */
#define MMIO32(address) \ (*(volatile uint32_t *)(uintptr_t)(address))

#define RCC_CR_REG             MMIO32(RCC_BASE_ADDRESS + RCC_CR_OFFSET)
#define RCC_CFGR_REG           MMIO32(RCC_BASE_ADDRESS + RCC_CFGR_OFFSET)
#define RCC_CFGR2_REG          MMIO32(RCC_BASE_ADDRESS + RCC_CFGR2_OFFSET)

/* RCC_CR bits */
#define RCC_CR_HSIRDY_BIT      (1UL << 1U)
#define RCC_CR_HSERDY_BIT      (1UL << 17U)
#define RCC_CR_PLLRDY_BIT      (1UL << 25U)
#define RCC_CR_PLL2RDY_BIT     (1UL << 27U)

/* RCC_CFGR fields */
#define RCC_CFGR_SWS_SHIFT     (2U)
#define RCC_CFGR_SWS_MASK      (0x03UL << RCC_CFGR_SWS_SHIFT)

#define RCC_CFGR_HPRE_SHIFT    (4U)
#define RCC_CFGR_HPRE_MASK     (0x0FUL << RCC_CFGR_HPRE_SHIFT)

#define RCC_CFGR_PPRE1_SHIFT   (8U)
#define RCC_CFGR_PPRE1_MASK    (0x07UL << RCC_CFGR_PPRE1_SHIFT)

#define RCC_CFGR_PPRE2_SHIFT   (11U)
#define RCC_CFGR_PPRE2_MASK    (0x07UL << RCC_CFGR_PPRE2_SHIFT)

#define RCC_CFGR_ADCPRE_SHIFT  (14U)
#define RCC_CFGR_ADCPRE_MASK   (0x03UL << RCC_CFGR_ADCPRE_SHIFT)

#define RCC_CFGR_PLLMUL_SHIFT  (18U)
#define RCC_CFGR_PLLMUL_MASK   (0x0FUL << RCC_CFGR_PLLMUL_SHIFT)

#define RCC_CFGR_PLLSRC_BIT    (1UL << 16U)

/* RCC_CFGR2 fields (Connectivity Line) */
#define RCC_CFGR2_PREDIV1_SHIFT    (0U)
#define RCC_CFGR2_PREDIV1_MASK     (0x0FUL << RCC_CFGR2_PREDIV1_SHIFT)

#define RCC_CFGR2_PREDIV2_SHIFT    (4U)
#define RCC_CFGR2_PREDIV2_MASK     (0x0FUL << RCC_CFGR2_PREDIV2_SHIFT)

#define RCC_CFGR2_PLL2MUL_SHIFT    (8U)
#define RCC_CFGR2_PLL2MUL_MASK     (0x0FUL << RCC_CFGR2_PLL2MUL_SHIFT)

#define RCC_CFGR2_PREDIV1SRC_BIT   (1UL << 16U)


static const uint16_t s_ahb_div_table[16] =
{
    1U, 1U, 1U, 1U,
    1U, 1U, 1U, 1U,
    2U, 4U, 8U, 16U,
    64U, 128U, 256U, 512U
};

static const uint8_t s_apb_div_table[8] =
{
    1U, 1U, 1U, 1U,
    2U, 4U, 8U, 16U
};

static const uint8_t s_adc_div_table[4] =
{
    2U, 4U, 6U, 8U
};


static void ClockManager_ClearInfo(ClockInfo_t *info){
    info->sysclk_hz = 0U;
    info->hclk_hz   = 0U;
    info->pclk1_hz  = 0U;
    info->pclk2_hz  = 0U;

    info->tim_apb1_hz = 0U;
    info->tim_apb2_hz = 0U;
    info->adcclk_hz   = 0U;

    info->source = CLOCK_SOURCE_UNKNOWN;

    info->rcc_cr    = 0U;
    info->rcc_cfgr  = 0U;
    info->rcc_cfgr2 = 0U;

    info->hse_ready = 0U;
    info->pll_ready = 0U;
}

static uint8_t ClockManager_DecodeMainPllMultiplier(uint32_t code, uint32_t *mul_num, uint32_t *mul_den)
{
    if ((mul_num == 0) || (mul_den == 0))
        return 0U;

    if ((code >= 2U) && (code <= 7U)){
        *mul_num = code + 2U;
        *mul_den = 1U;
        return 1U;
    }

    if (code == 13U){
        *mul_num = 13U;
        *mul_den = 2U;
        return 1U;
    }

    return 0U;
}

static uint8_t ClockManager_DecodePll2Multiplier(uint32_t code, uint32_t *mul){
    if (mul == 0)
        return 0U;

    if ((code >= 6U) && (code <= 12U)){
        *mul = code + 2U;
        return 1U;
    }

    if (code == 14U){
        *mul = 16U;
        return 1U;
    }

    if (code == 15U){
        *mul = 20U;
        return 1U;
    }

    return 0U;
}

static uint8_t ClockManager_DecodeSysclk(uint32_t cfgr, uint32_t cfgr2, uint32_t *sysclk_hz, ClockSource_t *source){
    uint32_t sws;
    uint32_t pll_code;
    uint32_t mul_num;
    uint32_t mul_den;

    uint32_t prediv1;
    uint32_t prediv2;
    uint32_t pll2_code;
    uint32_t pll2_mul;

    uint64_t numerator;
    uint64_t denominator;
    uint64_t result;

    if ((sysclk_hz == 0) || (source == 0))
        return 0U;

    *sysclk_hz = 0U;
    *source = CLOCK_SOURCE_UNKNOWN;

    sws = (cfgr & RCC_CFGR_SWS_MASK) >> RCC_CFGR_SWS_SHIFT;

    switch (sws)
    {
        case 0U:
            *source = CLOCK_SOURCE_HSI;
            *sysclk_hz = (uint32_t)CLOCK_HSI_HZ;
            return 1U;

        case 1U:
            *source = CLOCK_SOURCE_HSE;
            *sysclk_hz = (uint32_t)CLOCK_HSE_HZ;
            return 1U;

        case 2U:
            *source = CLOCK_SOURCE_PLL;
            break;

        default:
            return 0U;
    }

    pll_code = (cfgr & RCC_CFGR_PLLMUL_MASK) >> RCC_CFGR_PLLMUL_SHIFT;

    if (ClockManager_DecodeMainPllMultiplier(
            pll_code,
            &mul_num,
            &mul_den) == 0U)
    { return 0U; }

    if ((cfgr & RCC_CFGR_PLLSRC_BIT) == 0U) {
        numerator = (uint64_t)CLOCK_HSI_HZ * (uint64_t)mul_num;
        denominator = 2ULL * (uint64_t)mul_den;

        result = numerator / denominator;

        if (result > 0xFFFFFFFFULL)
            return 0U;

        *sysclk_hz = (uint32_t)result;
        return 1U;
    }

    prediv1 =
        ((cfgr2 & RCC_CFGR2_PREDIV1_MASK) >> RCC_CFGR2_PREDIV1_SHIFT) + 1U;

    if ((cfgr2 & RCC_CFGR2_PREDIV1SRC_BIT) == 0U){
        numerator = (uint64_t)CLOCK_HSE_HZ * (uint64_t)mul_num;
        denominator = (uint64_t)prediv1 * (uint64_t)mul_den;

        result = numerator / denominator;

        if (result > 0xFFFFFFFFULL)
            return 0U;

        *sysclk_hz = (uint32_t)result;
        return 1U;
    }

    prediv2 = ((cfgr2 & RCC_CFGR2_PREDIV2_MASK) >> RCC_CFGR2_PREDIV2_SHIFT) + 1U;

    pll2_code = (cfgr2 & RCC_CFGR2_PLL2MUL_MASK) >> RCC_CFGR2_PLL2MUL_SHIFT;

    if (ClockManager_DecodePll2Multiplier(pll2_code, &pll2_mul) == 0U)
        return 0U;

    numerator = (uint64_t)CLOCK_HSE_HZ
              * (uint64_t)pll2_mul
              * (uint64_t)mul_num;

    denominator = (uint64_t)prediv2
                * (uint64_t)prediv1
                * (uint64_t)mul_den;

    if (denominator == 0ULL)
        return 0U;

    result = numerator / denominator;

    if (result > 0xFFFFFFFFULL)
        return 0U;

    *sysclk_hz = (uint32_t)result;
    return 1U;
}


static uint32_t ClockManager_GetTimerClock(uint32_t pclk_hz, uint32_t ppre_code){
    if (ppre_code < 4U)
        return pclk_hz;

    return pclk_hz * 2U;
}

ClockStatus_t ClockManager_Read(ClockInfo_t *info){
    uint32_t cr;
    uint32_t cfgr;
    uint32_t cfgr2;

    uint32_t hpre_code;
    uint32_t ppre1_code;
    uint32_t ppre2_code;
    uint32_t adc_code;

    uint32_t hclk_hz;
    uint32_t pclk1_hz;
    uint32_t pclk2_hz;
    uint32_t sysclk_hz;

    if (info == 0)
        return CLOCK_STATUS_NULL_POINTER;

    ClockManager_ClearInfo(info);

    cr = RCC_CR_REG;
    cfgr = RCC_CFGR_REG;
    cfgr2 = RCC_CFGR2_REG;

    info->rcc_cr = cr;
    info->rcc_cfgr = cfgr;
    info->rcc_cfgr2 = cfgr2;

    info->hse_ready = ((cr & RCC_CR_HSERDY_BIT) != 0U) ? 1U : 0U;

    info->pll_ready = ((cr & RCC_CR_PLLRDY_BIT) != 0U) ? 1U : 0U;

    if (ClockManager_DecodeSysclk(cfgr, cfgr2, &sysclk_hz, &info->source) == 0U)
        return CLOCK_STATUS_UNSUPPORTED_CLOCK;

    if (sysclk_hz == 0U)
        return CLOCK_STATUS_UNSUPPORTED_CLOCK;

    hpre_code = (cfgr & RCC_CFGR_HPRE_MASK) >> RCC_CFGR_HPRE_SHIFT;

    ppre1_code = (cfgr & RCC_CFGR_PPRE1_MASK) >> RCC_CFGR_PPRE1_SHIFT;

    ppre2_code = (cfgr & RCC_CFGR_PPRE2_MASK) >> RCC_CFGR_PPRE2_SHIFT;

    adc_code = (cfgr & RCC_CFGR_ADCPRE_MASK) >> RCC_CFGR_ADCPRE_SHIFT;

    hclk_hz = sysclk_hz / (uint32_t)s_ahb_div_table[hpre_code];

    pclk1_hz = hclk_hz / (uint32_t)s_apb_div_table[ppre1_code];
    pclk2_hz = hclk_hz / (uint32_t)s_apb_div_table[ppre2_code];

    info->sysclk_hz = sysclk_hz;
    info->hclk_hz = hclk_hz;
    info->pclk1_hz = pclk1_hz;
    info->pclk2_hz = pclk2_hz;

    info->tim_apb1_hz = ClockManager_GetTimerClock(pclk1_hz, ppre1_code);

    info->tim_apb2_hz = ClockManager_GetTimerClock(pclk2_hz, ppre2_code);

    info->adcclk_hz = pclk2_hz / (uint32_t)s_adc_div_table[adc_code];

    if ((hclk_hz == 0U) || (pclk1_hz == 0U) || (pclk2_hz == 0U))
        return CLOCK_STATUS_UNSUPPORTED_CLOCK;

    if (pclk1_hz > 36000000UL)
        return CLOCK_STATUS_APB1_LIMIT_ERROR;

    if ((info->source == CLOCK_SOURCE_HSE) && (info->hse_ready == 0U))
        return CLOCK_STATUS_UNSUPPORTED_CLOCK;

    if (info->source == CLOCK_SOURCE_PLL){
        if (info->pll_ready == 0U)
            return CLOCK_STATUS_UNSUPPORTED_CLOCK;

           if (((cfgr & RCC_CFGR_PLLSRC_BIT) != 0U) &&
            ((cfgr2 & RCC_CFGR2_PREDIV1SRC_BIT) != 0U) &&
            ((cr & RCC_CR_PLL2RDY_BIT) == 0U))
        { return CLOCK_STATUS_UNSUPPORTED_CLOCK;}

        if (((cfgr & RCC_CFGR_PLLSRC_BIT) != 0U) &&
            (info->hse_ready == 0U))
        {
            return CLOCK_STATUS_UNSUPPORTED_CLOCK;
        }
    }

    return CLOCK_STATUS_OK;
}

ClockStatus_t ClockManager_CheckProject(const ClockInfo_t *info)
{
    if (info == 0)
        return CLOCK_STATUS_NULL_POINTER;

    if ((info->sysclk_hz != (uint32_t)CLOCK_EXPECT_SYSCLK_HZ) ||
        (info->hclk_hz   != (uint32_t)CLOCK_EXPECT_HCLK_HZ)   ||
        (info->pclk1_hz  != (uint32_t)CLOCK_EXPECT_PCLK1_HZ)  ||
        (info->pclk2_hz  != (uint32_t)CLOCK_EXPECT_PCLK2_HZ))
    { return CLOCK_STATUS_PROJECT_MISMATCH;}

    return CLOCK_STATUS_OK;
}
