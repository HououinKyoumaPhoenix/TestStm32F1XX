# 02_wwdg_flash — оконный сторожевой таймер (WWDG) + работа с Flash

## Назначение

Тестовый проект для отработки двух вещей на STM32F1xx:

1. **WWDG (Window Watchdog)** — оконный сторожевой таймер. В отличие от IWDG,
   у WWDG есть «окно»: сброс произойдёт и если кормить слишком рано, и если
   слишком поздно. Нужно обновлять счётчик строго внутри окна.
2. **Внутренняя Flash** — запись/чтение/стирание внутренней flash-памяти МК
   (например, сохранить счётчик перезагрузок, калибровочное значение или
   настройки, переживающие сброс/выключение).

## Что уже готово

- Общий HAL подключается из `../drivers/` (Makefile собирает его автоматически).
- `Inc/stm32f1xx_hal_conf.h` — включены модули WWDG, FLASH, GPIO, RCC, PWR, TIM,
  UART, EXTI, DMA, ADC, CORTEX.
- `Src/system_stm32f1xx.c`, `Src/startup_stm32f105xc.s`.
- `STM32F105VCTx_FLASH.ld` (256K Flash / 64K RAM), чип STM32F105VC, HSE 4 МГц.

## Что нужно реализовать (код — на вас)

Добавьте в `Src/` минимум `main.c`:

1. `SystemClock_Config()` — тактирование;
2. `HAL_Init()`;
3. `MX_WWDG_Init()` — WWDG: прескалер, окно, счётчик, при необходимости EWI;
4. кормление WWDG внутри окна (`HAL_WWDG_Refresh`);
5. работа с Flash: разблокировка, стирание страницы, запись/чтение полуслов
   (`HAL_FLASHEx_Erase`, `HAL_FLASH_Program`, ...);
6. при необходимости — `stm32f1xx_it.c` и `stm32f1xx_hal_msp.c`.

Предлагаемая структура (можно менять):

    Src/
      main.c        # main(), SystemClock_Config(), цикл
      wwdg.c        # инициализация и кормление WWDG
      flash.c       # чтение/запись/стирание внутренней Flash
    Inc/
      stm32f1xx_hal_conf.h   # уже есть
      wwdg.h
      flash.h

> Не забудьте: перед записью Flash нужно разблокировать контроллер Flash
> (`HAL_FLASH_Unlock`) и после — заблокировать. Операции Flash на STM32F1
> выполняются с выключенными прерываниями.

## Сборка и прошивка

Требования: ARM GNU Toolchain, GNU Make, ST-Link + ПО — см. корневой `README.md`.

Из корня проекта (`02_wwdg_flash/`):

    make            # сборка → build/wwdg_flash.elf/.hex/.bin
    make flash      # прошивка (по умолчанию OpenOCD + ST-Link)
    make flash PROGRAMMER=stm32cubeprogrammer
    make flash PROGRAMMER=stflash
    make clean      # очистить build/

### В VS Code

1. Откройте папку `TestStm32F1XX`.
2. `Ctrl+Shift+B` → `02_wwdg_flash: build`.
3. `Terminal → Run Task...` → `02_wwdg_flash: flash (OpenOCD)`
   или `02_wwdg_flash: flash (STM32CubeProgrammer)`.

## Полезные ссылки

- RM0008 (STM32F1 Reference Manual), главы Window watchdog и Flash memory.
