# TestStm32F1XX

Набор тестовых мини-проектов для микроконтроллеров **STM32F1xx** (ядро Cortex-M3),
оформленных так, чтобы каждый проект можно было удобно **собирать и прошивать из
VS Code** (через команды/таски) или из обычной командной строки.

Целевой МК по умолчанию — **STM32F105VC** (как в проекте BEST). Общий HAL вынесен в
папку `drivers/` и используется всеми проектами.

> Реализация прикладной логики (`main.c`, работа с АЦП/WWDG/Flash) — за вами.
> Здесь подготовлены структура, общий HAL (STM32Cube F1 v1.8.7), система сборки
> (Makefile) и настройки VS Code.

## Структура репозитория

    TestStm32F1XX/
    ├── drivers/                      # общий STM32F1 HAL + CMSIS (полный, v1.8.7)
    │   ├── CMSIS/
    │   │   ├── Include/              # ядро CMSIS (core_cm3.h, cmsis_gcc.h, ...)
    │   │   └── Device/ST/STM32F1xx/
    │   │       ├── Include/          # заголовки всех STM32F1 (stm32f105xc.h и др.)
    │   │       └── Source/Templates/ # system_stm32f1xx.c, startup_*.s, linker *.ld
    │   └── STM32F1xx_HAL_Driver/
    │       ├── Inc/                  # заголовки HAL + LL + Legacy
    │       └── Src/                  # исходники HAL (adc, wwdg, flash, ...)
    ├── .vscode/                      # настройки VS Code (таски сборки/прошивки, расширения, IntelliSense)
    ├── 01_adc_filter/                # АЦП + цифровой фильтр (экспоненциальное сглаживание)
    │   ├── Makefile
    │   ├── STM32F105VCTx_FLASH.ld
    │   ├── Src/                      # system_stm32f1xx.c, startup_stm32f105xc.s + ваш код
    │   ├── Inc/                      # stm32f1xx_hal_conf.h + ваши заголовки
    │   └── README.md
    └── 02_wwdg_flash/                # оконный сторожевой таймер (WWDG) + работа с Flash
        ├── Makefile
        ├── STM32F105VCTx_FLASH.ld
        ├── Src/
        ├── Inc/
        └── README.md

## Что уже включено (скачивать не нужно)

- Полный HAL STM32F1xx (`stm32f1xx_hal_*.c/h`) и CMSIS — скопированы из
  STM32Cube FW F1 v1.8.7 в `drivers/`.
- В каждом проекте: `system_stm32f1xx.c`, `startup_stm32f105xc.s`,
  `stm32f1xx_hal_conf.h`, скрипт линкера под F105VC (256K Flash / 64K RAM).

## Что нужно установить (Windows)

1. **ARM GNU Toolchain** (`arm-none-eabi-gcc`, `arm-none-eabi-objcopy`, ...)
   — <https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads>
   После установки добавьте её папку `bin` в `PATH`.
2. **GNU Make** — сам ARM-toolchain `make` не ставит. Возьмите Make из MSYS2/MinGW
   или пакета [xpack-windows-build-tools](https://github.com/xpack-dev-tools/windows-build-tools-xpack).
3. **Программатор ST-Link и ПО** (хотя бы одно):
   - **OpenOCD** — <https://openocd.org/> (должен быть в `PATH`);
   - **STM32CubeProgrammer** — <https://www.st.com/en/development-tools/stm32cubeprogrammer.html>
     (CLI `STM32_Programmer_CLI`);
   - **st-flash** из [stlink](https://github.com/stlink-org/stlink).

Проверка окружения:

    arm-none-eabi-gcc --version
    make --version
    openocd --version          # если используете OpenOCD
    STM32_Programmer_CLI -?    # если используете STM32CubeProgrammer

## Как пользоваться

### 1. Откройте репозиторий в VS Code

`File → Open Folder...` → выберите папку `TestStm32F1XX`.
Установите рекомендуемые расширения (VS Code предложит сам).

### 2. Добавьте свой код

В `Src/` проекта добавьте минимум `main.c` (`SystemClock_Config()`, `HAL_Init()`,
`MX_..._Init()` и ваша логика). При необходимости — `stm32f1xx_it.c` и
`stm32f1xx_hal_msp.c`. Подробности в `README.md` каждого проекта.

### 3. Сборка и прошивка через VS Code

- `Terminal → Run Build Task...` (или `Ctrl+Shift+B`) — сборка нужного проекта;
- `Terminal → Run Task...` — `flash` нужного проекта (OpenOCD или STM32CubeProgrammer).

### 4. Сборка и прошивка из командной строки

Из папки проекта:

    make            # сборка → build/<проект>.elf/.hex/.bin
    make flash      # прошивка (по умолчанию OpenOCD + ST-Link)
    make flash PROGRAMMER=stm32cubeprogrammer
    make flash PROGRAMMER=stflash
    make clean      # очистить сборку

## Выбор программатора

В каждом `Makefile` есть переменная `PROGRAMMER` (`openocd` / `stm32cubeprogrammer` /
`stflash`). Пути к утилитам переопределяются переменными `OPENOCD`, `STM32_PROG`,
`STFLASH`, а также `OPENOCD_INTERFACE` / `OPENOCD_TARGET`.

## Смена чипа (опционально)

Проекты настроены на STM32F105VC. Для другого STM32F1:

1. В `Makefile` поменяйте `DEVICE` (например `STM32F103xB`) и `LDSCRIPT`;
2. В `Src/` положите соответствующий `startup_stm32f103xb.s` из
   `drivers/CMSIS/Device/ST/STM32F1xx/Source/Templates/gcc/`;
3. Возьмите нужный `*.ld` из `drivers/CMSIS/Device/ST/STM32F1xx/Source/Templates/gcc/linker/`;
4. Поправьте define в `.vscode/settings.json` и `HSE_VALUE` в `stm32f1xx_hal_conf.h`.
