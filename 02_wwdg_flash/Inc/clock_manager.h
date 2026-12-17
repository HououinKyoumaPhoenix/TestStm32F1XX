#ifndef CLOCK_MANAGER_H
#define CLOCK_MANAGER_H

#include "stm32f1xx_hal.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    uint32_t sysclk_hz;
    uint32_t hclk_hz;
    uint32_t pclk1_hz;
    uint32_t pclk2_hz;
    uint32_t rcc_cfgr;
    uint32_t rcc_cfgr2;
} ClockInfo_t;

HAL_StatusTypeDef ClockManager_ReadClockInfo(ClockInfo_t *clock_info);
void SystemClock_Config(void);

#ifdef __cplusplus
}
#endif

#endif /* CLOCK_MANAGER_H */