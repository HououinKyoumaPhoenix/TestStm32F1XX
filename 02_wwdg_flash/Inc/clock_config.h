
#ifndef CLOCK_CONFIG_H
#define CLOCK_CONFIG_H

#include <stdint.h>

/*
 * Номинальные частоты генераторов.
 *
 * HSI: штатное номинальное значение STM32F105.
 *
 * HSE: предполагается 8 МГц по конфигурации PLL2
 * из Best.ioc. ОБЯЗАТЕЛЬНО подтвердить по схеме платы.
 */

#define CLOCK_HSI_HZ 8000000UL

#define CLOCK_HSE_HZ 8000000UL


/*
 * Ожидаемые частоты из Best.ioc.
 * Это контрольные значения проекта,
 * а не данные для вычисления фактических частот.
 */

#define CLOCK_EXPECT_SYSCLK_HZ 32000000UL
#define CLOCK_EXPECT_HCLK_HZ   32000000UL

#define CLOCK_EXPECT_PCLK1_HZ  16000000UL
#define CLOCK_EXPECT_PCLK2_HZ  32000000UL


#endif
