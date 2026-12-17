# 01_adc_filter — АЦП + цифровой фильтр (sample + A−B)

## Назначение

Тестовый проект для отработки опроса АЦП (ADC) микроконтроллера STM32F1xx и
цифровой фильтрации полученного сигнала.

Идея фильтра — экспоненциальное сглаживание (НЧ-фильтр 1-го порядка), которое
в одну строку выглядит как «sample + A − B»:

    filtered = filtered + (sample - filtered) / K;

Здесь:
- `sample`   — текущее «сырое» значение АЦП (A);
- `filtered` — отфильтрованное значение (B);
- `K`        — коэффициент сглаживания (чем больше K, тем сильнее фильтрация
  и тем медленнее реакция).

При `K = 1` фильтр просто повторяет вход; при больших `K` выход сглаживается
(подавляется шум/дребезг измерений).

## Что уже готово

- Общий HAL подключается из `../drivers/` (Makefile собирает его автоматически).
- `Inc/stm32f1xx_hal_conf.h` — включены модули ADC, DMA, GPIO, RCC, PWR, TIM,
  UART, EXTI, FLASH, CORTEX.
- `Src/system_stm32f1xx.c`, `Src/startup_stm32f105xc.s`.
- `STM32F105VCTx_FLASH.ld` (256K Flash / 64K RAM), чип STM32F105VC, HSE 4 МГц.

## Что нужно реализовать (код — на вас)

Добавьте в `Src/` минимум `main.c`:

1. `SystemClock_Config()` — тактирование (HSE/PLL);
2. `HAL_Init()`;
3. `MX_ADC1_Init()` — ADC1: канал, время выборки, режим (прерывание/DMA или опрос);
4. в главном цикле — чтение АЦП (`HAL_ADC_GetValue`) и фильтр;
5. при необходимости — `stm32f1xx_it.c` (обработчики прерываний) и
   `stm32f1xx_hal_msp.c` (`HAL_MspInit`).

Предлагаемая структура (можно менять):

    Src/
      main.c        # main(), SystemClock_Config(), цикл
      adc.c         # работа с АЦП (HAL_ADC_*)
      filter.c      # цифровой фильтр
    Inc/
      stm32f1xx_hal_conf.h   # уже есть
      adc.h
      filter.h

## Сборка и прошивка

Требования: ARM GNU Toolchain, GNU Make, ST-Link + ПО — см. корневой `README.md`.

Из корня проекта (`01_adc_filter/`):

    make            # сборка → build/adc_filter.elf/.hex/.bin
    make flash      # прошивка (по умолчанию OpenOCD + ST-Link)
    make flash PROGRAMMER=stm32cubeprogrammer
    make flash PROGRAMMER=stflash
    make clean      # очистить build/

### В VS Code

1. Откройте папку `TestStm32F1XX`.
2. `Ctrl+Shift+B` → `01_adc_filter: build`.
3. `Terminal → Run Task...` → `01_adc_filter: flash (OpenOCD)`
   или `01_adc_filter: flash (STM32CubeProgrammer)`.

## Полезные ссылки

- [STM32F1 ADC (HAL) — UM1850](https://www.st.com/resource/en/user_manual/um1850-description-of-stm32f1-hal-and-lowlayer-drivers-stmicroelectronics.pdf)
- [Экспоненциальное сглаживание](https://ru.wikipedia.org/wiki/Экспоненциальное_сглаживание)
