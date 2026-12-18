
#include <stdint.h>
#include "wwdg_driver.h"


#define RCC_BASE_ADDRESS  0x40021000UL
#define WWDG_BASE_ADDRESS 0x40002C00UL

#define RCC_APB1ENR_ADDRESS (RCC_BASE_ADDRESS + 0x1CU)


typedef struct{
    volatile uint32_t CR;
    volatile uint32_t CFR;
    volatile uint32_t SR;

} WWDG_Registers_t;


#define WWDG_REGS ((WWDG_Registers_t *)WWDG_BASE_ADDRESS)


#define RCC_APB1ENR_REG (*(volatile uint32_t *)(uintptr_t)RCC_APB1ENR_ADDRESS)

#define WWDG_CR_T_MASK          0x7FU
#define WWDG_CR_WDGA_MASK       (1UL << 7U)
#define WWDG_CFR_W_MASK         0x7FU
#define WWDG_CFR_WDGTB_MASK     (3UL << 7U)
#define WWDG_CFR_EWI_MASK       (1UL << 9U)
#define WWDG_SR_EWIF_MASK       (1UL << 0U)
#define RCC_APB1ENR_WWDGEN_MASK (1UL << 11U)


void WWDG_EnableClock(void){
    RCC_APB1ENR_REG |= RCC_APB1ENR_WWDGEN_MASK;
}


uint8_t WWDG_IsClockEnabled(void){
    return (uint8_t)((RCC_APB1ENR_REG & RCC_APB1ENR_WWDGEN_MASK) != 0U);
}


uint8_t WWDG_GetCounter(void){
    return (uint8_t)(WWDG_REGS->CR & WWDG_CR_T_MASK);
}


uint8_t WWDG_GetWindow(void){
    return (uint8_t)(WWDG_REGS->CFR & WWDG_CFR_W_MASK);
}


uint8_t WWDG_GetPrescalerCode(void){
    return (uint8_t)((WWDG_REGS->CFR & WWDG_CFR_WDGTB_MASK) >> 7U);
}


uint8_t WWDG_IsEnabled(void){
    return (uint8_t)((WWDG_REGS->CR & WWDG_CR_WDGA_MASK) != 0U);
}


uint8_t WWDG_IsEwiEnabled(void){
    return (uint8_t)((WWDG_REGS->CFR & WWDG_CFR_EWI_MASK) != 0U);
}


uint8_t WWDG_IsEwiPending(void){
    return (uint8_t)((WWDG_REGS->SR & WWDG_SR_EWIF_MASK) != 0U);
}


void WWDG_ClearEwiFlag(void){
    WWDG_REGS->SR = 0U;
}


WWDG_DriverStatus_t WWDG_ReadRegisters(WWDG_RegisterSnapshot_t *snapshot){
    if (snapshot == 0)
        return WWDG_DRIVER_NULL_POINTER;

    snapshot->cr  = WWDG_REGS->CR;
    snapshot->cfr = WWDG_REGS->CFR;
    snapshot->sr  = WWDG_REGS->SR;

    snapshot->counter           = (uint8_t)( snapshot->cr   & WWDG_CR_T_MASK);
    snapshot->window            = (uint8_t)( snapshot->cfr  & WWDG_CFR_W_MASK);
    snapshot->prescaler_code    = (uint8_t)((snapshot->cfr  & WWDG_CFR_WDGTB_MASK) >> 7U);
    snapshot->enabled           = (uint8_t)((snapshot->cr   & WWDG_CR_WDGA_MASK) != 0U);
    snapshot->ewi_enabled       = (uint8_t)((snapshot->cfr  & WWDG_CFR_EWI_MASK) != 0U);
    snapshot->ewi_pending       = (uint8_t)((snapshot->sr   & WWDG_SR_EWIF_MASK) != 0U);

    return WWDG_DRIVER_OK;
}

