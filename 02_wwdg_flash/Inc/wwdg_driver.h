#ifndef WWDG_DRIVER_H
#define WWDG_DRIVER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    WWDG_STATUS_OK = 0,
    WWDG_STATUS_NULL_POINTER,
    WWDG_STATUS_UNSUPPORTED_POINT,
    WWDG_STATUS_ARB1_LIMIT_ERROR
}WWDG_DriverStatus_t;

typedef struct {
    uint32_t cr;
    uint32_t cfr;
    uint32_t sr;
    uint8_t counter;
    uint8_t window;
    uint8_t prescaler_code;
    uint8_t enable;
    uint8_t ewi_enable;
    uint8_t ewi_pending;

}WWDG_RegisterSnapshot_t;

uint8_t WWDG_GetCounter(void);
uint8_t WWDG_GetWindow(void);
uint8_t WWDG_GetPrescalerCode(void);
uint8_t WWDG_IsEnabled(void);
uint8_t WWDG_IsEwiEnabled(void);
uint8_t WWDG_IsEwiPending(void);


WWDG_DriverStatus_t WWDG_ReadRegisters(WWDG_RegisterSnapshot_t *snapshot);

void WWDG_ClearEwiFlag(void);

#ifdef __cplusplus
}
#endif

#endif