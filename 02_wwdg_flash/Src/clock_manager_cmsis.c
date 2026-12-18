
#include "clock_manager.h"
#include "clock_config.h"

static const uint8_t AHB_SHIFT_TABLE[16] =
{
    0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U,
    1U, 2U, 3U, 4U,
    6U, 7U, 8U, 9U
};

static const uint8_t APB_SHIFT_TABLE[8] =
{
    0U, 0U, 0U, 0U,
    1U, 2U, 3U, 4U
};

static uint32_t ClockManager_GetTimerClock(uint32_t pclk_hz, uint32_t ppre_code){
    if (ppre_code < 4U)
        return pclk_hz;

    return pclk_hz * 2U;
}

static uint32_t ClockManager_GetAdcClock(uint32_t cfgr, uint32_t pclk2_hz){
    static const uint8_t adc_prescaler[4] ={ 2U, 4U, 6U, 8U };

    uint32_t code;
    code = (cfgr >> 14U) & 0x03U;

    return pclk2_hz / adc_prescaler[code];
}

ClockStatus_t ClockManager_Read(ClockInfo_t *info)
{
    uint32_t cfgr;
    uint32_t cr;

    uint32_t hpre_code;
    uint32_t ppre1_code;
    uint32_t ppre2_code;

    if (info == 0)
        return CLOCK_STATUS_NULL_POINTER;

    SystemCoreClockUpdate();

    cr   = RCC->CR;
    cfgr = RCC->CFGR;

    info->rcc_cr    = cr;
    info->rcc_cfgr  = cfgr;
    info->rcc_cfgr2 = RCC->CFGR2;

    hpre_code  = (cfgr >> 4U)  & 0x0FU;
    ppre1_code = (cfgr >> 8U)  & 0x07U;
    ppre2_code = (cfgr >> 11U) & 0x07U;

    info->hclk_hz = SystemCoreClock;

    info->sysclk_hz = info->hclk_hz << AHB_SHIFT_TABLE[hpre_code];
    info->pclk1_hz  = info->hclk_hz >> APB_SHIFT_TABLE[ppre1_code];
    info->pclk2_hz  = info->hclk_hz >> APB_SHIFT_TABLE[ppre2_code];

    info->tim_apb1_hz   = ClockManager_GetTimerClock(info->pclk1_hz, ppre1_code);
    info->tim_apb2_hz   = ClockManager_GetTimerClock(info->pclk2_hz, ppre2_code);
    info->adcclk_hz     = ClockManager_GetAdcClock(cfgr, info->pclk2_hz);

    switch ((cfgr >> 2U) & 0x03U)
    {
        case 0U:
            info->source = CLOCK_SOURCE_HSI;
            break;

        case 1U:
            info->source = CLOCK_SOURCE_HSE;
            break;

        case 2U:
            info->source = CLOCK_SOURCE_PLL;
            break;

        default:
            info->source = CLOCK_SOURCE_UNKNOWN;
            break;
    }

    info->hse_ready = ((cr & RCC_CR_HSERDY) != 0U);
    info->pll_ready = ((cr & RCC_CR_PLLRDY) != 0U);

    if (info->source == CLOCK_SOURCE_UNKNOWN ||
        info->sysclk_hz == 0U ||
        info->hclk_hz   == 0U ||
        info->pclk1_hz  == 0U ||
        info->pclk2_hz  == 0U)
    { return CLOCK_STATUS_UNSUPPORTED_CLOCK; }

    if (info->pclk1_hz > 36000000UL)
    { return CLOCK_STATUS_APB1_LIMIT_ERROR; }

    return CLOCK_STATUS_OK;
}

ClockStatus_t ClockManager_CheckProject( const ClockInfo_t *info){
    if (info == 0)
    { return CLOCK_STATUS_NULL_POINTER; }

    if (info->sysclk_hz != CLOCK_EXPECT_SYSCLK_HZ ||
        info->hclk_hz   != CLOCK_EXPECT_HCLK_HZ   ||
        info->pclk1_hz  != CLOCK_EXPECT_PCLK1_HZ  ||
        info->pclk2_hz  != CLOCK_EXPECT_PCLK2_HZ)
    { return CLOCK_STATUS_PROJECT_MISMATCH; }

    return CLOCK_STATUS_OK;
}