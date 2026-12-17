#include "clock_manager.h"

static void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef oscillator = {0};
    RCC_ClkInitTypeDef clocks = {0};

    /* HSI/2 (4 MHz) * PLL x8 = 32 MHz. This avoids assuming the board's HSE. */
    oscillator.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    oscillator.HSIState = RCC_HSI_ON;
    oscillator.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    oscillator.PLL.PLLState = RCC_PLL_ON;
    oscillator.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
    oscillator.PLL.PLLMUL = RCC_PLL_MUL8;

    if (HAL_RCC_OscConfig(&oscillator) != HAL_OK)
    {
        Error_Handler();
    }

    clocks.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                       RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    clocks.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    clocks.AHBCLKDivider = RCC_SYSCLK_DIV1;
    clocks.APB1CLKDivider = RCC_HCLK_DIV2;
    clocks.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&clocks, FLASH_LATENCY_1) != HAL_OK)
    {
        Error_Handler();
    }
}

int main(void)
{
    ClockInfo_t clocks;

    HAL_Init();
    SystemClock_Config();

    if ((ClockManager_ReadClockInfo(&clocks) != HAL_OK) ||
        (clocks.sysclk_hz != 32000000U) ||
        (clocks.hclk_hz != 32000000U) ||
        (clocks.pclk1_hz != 16000000U) ||
        (clocks.pclk2_hz != 32000000U))
    {
        Error_Handler();
    }

    while (1)
    {
    }
}