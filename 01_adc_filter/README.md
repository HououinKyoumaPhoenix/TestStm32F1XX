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

## Что нужно реализовать (код — на вас)

В папках `Src/` и `Inc/` разместите:

1. Инициализацию тактирования (источник HSE/HSI, шина APB2 для АЦП).
2. Инициализацию АЦП: канал, время выборки, режим, разрешение 12 бит,
   прерывание по завершению или опрос флага EOC.
3. Функцию чтения АЦП (например, `uint16_t adc_read(void)`).
4. Реализацию фильтра `filtered += (sample - filtered) / K`.
5. По желанию — вывод результата (UART, индикатор, отладчик).

Предлагаемая структура (можно менять):

    Src/
      main.c        # main(), бесконечный цикл
      adc.c         # работа с АЦП
      filter.c      # цифровой фильтр
    Inc/
      adc.h
      filter.h

> Для старта проще всего взять заготовку из STM32CubeMX (для своего МК) и
> перенести `startup_*.s`, `system_*.c` и нужные драйверы (HAL/SPL/CMSIS) в
> `Src/` и `Inc/`. Либо использовать Standard Peripheral Library / HAL / CMSIS
> со своим стартапом.

## Сборка и прошивка

Требования: ARM GNU Toolchain, GNU Make, программатор ST-Link и ПО (OpenOCD /
STM32CubeProgrammer / st-flash) — см. корневой `README.md`.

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
