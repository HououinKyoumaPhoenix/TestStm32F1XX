#include "wwdg_driver.h"
#include "stm32f1xx_hal.h"

void WWDG_EnableClock(void){
    __HAL_RCC_WWDG_CLK_ENABLE();
}

uint8_t WWDG_IsClockEnabled(void){
    return (__HAL_RCC_WWDG_IS_CLK_ENABLED() != 0U) ? 1U : 0U;
}

uint8_t WWDG_GetCounter(void){
    return (uint8_t)(WWDG->CR & WWDG_CR_T);
}

uint8_t WWDG_GetWindow(void){
    return (uint8_t)(WWDG->CFR & WWDG_CFR_W);
}

uint8_t WWDG_GetPrescalerCode(void){
    return (uint8_t)((WWDG->CFR & WWDG_CFR_WDGTB) >> 7U);
}

uint8_t WWDG_IsEnabled(void){
    return (uint8_t)((WWDG->CR & WWDG_CR_WDGA) != 0U);
}

uint8_t WWDG_IsEwiEnabled(void){
    return (uint8_t)((WWDG->CFR & WWDG_CFR_EWI) != 0U);
}

uint8_t WWDG_IsEwiPending(void){
    return (uint8_t)((WWDG->SR & WWDG_SR_EWIF) != 0U);
}


void WWDG_ClearEwiFlag(void){
    WWDG->SR = 0U;
}

WWDG_DriverStatus_t WWDG_ReadRegisters(WWDG_RegisterSnapshot_t *snapshot){
    if (snapshot == NULL)
        return WWDG_STATUS_NULL_POINTER;

        snapshot->cr    = WWDG->CR;
        snapshot->cfr   = WWDG->CFR;
        snapshot->sr    = WWDG->SR;

        snapshot->counter        = (uint8_t)(snapshot->cr & WWDG_CR_T);
        snapshot->window         = (uint8_t)(snapshot->cfr & WWDG_CFR_W);
        snapshot->prescaler_code = (uint8_t)((snapshot->cfr & WWDG_CFR_WDGTB) >> 7U);
        snapshot->enable         = (uint8_t)((snapshot->cr & WWDG_CR_WDGA) != 0U);
        snapshot->ewi_enable     = (uint8_t)((snapshot->cfr & WWDG_CFR_EWI) != 0U);
        snapshot->ewi_pending    = (uint8_t)((snapshot->sr & WWDG_SR_EWIF) != 0U);
        
    return WWDG_STATUS_OK;
}
