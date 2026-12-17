# TestStm32F1XX

Набор тестовых мини-проектов для микроконтроллеров **STM32F1xx** (ядро Cortex-M3),
оформленных так, чтобы каждый проект можно было удобно **собирать и прошивать из
VS Code** (через команды/таски) или из обычной командной строки.

> Реализация прошивки — за вами. Здесь подготовлены только структура проекта,
> система сборки (Makefile) и настройки VS Code.

## Структура репозитория

    TestStm32F1XX/
    ├── .vscode/                  # настройки VS Code (таски сборки/прошивки, расширения, IntelliSense)
    ├── 01_adc_filter/            # АЦП + цифровой фильтр (экспоненциальное сглаживание)
    │   ├── Makefile
    │   ├── STM32F103C8Tx_FLASH.ld
    │   ├── Src/                  # сюда класть исходники (.c/.s)
    │   ├── Inc/                  # сюда класть заголовки (.h)
    │   └── README.md
    └── 02_wwdg_flash/            # оконный сторожевой таймер (WWDG) + работа с Flash
        ├── Makefile
        ├── STM32F103C8Tx_FLASH.ld
        ├── Src/
        ├── Inc/
        └── README.md

## Что нужно установить (Windows)

1. **ARM GNU Toolchain** (`arm-none-eabi-gcc`, `arm-none-eabi-objcopy`, ...)
   — <https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads>
   После установки добавьте её папку `bin` в `PATH`.
2. **GNU Make** — сам ARM-toolchain `make` не ставит. Возьмите Make из
   MSYS2/MinGW или пакета
   [xpack-windows-build-tools](https://github.com/xpack-dev-tools/windows-build-tools-xpack).
   Убедитесь, что `make` вызывается из командной строки.
3. **Программатор ST-Link и ПО для него** (хотя бы одно):
   - **OpenOCD** — <https://openocd.org/> (должен быть в `PATH`);
   - **STM32CubeProgrammer** — <https://www.st.com/en/development-tools/stm32cubeprogrammer.html>
     (используется CLI `STM32_Programmer_CLI`);
   - **st-flash** из проекта [stlink](https://github.com/stlink-org/stlink).

Проверка окружения:

    arm-none-eabi-gcc --version
    make --version
    openocd --version          # если используете OpenOCD
    STM32_Programmer_CLI -?    # если используете STM32CubeProgrammer

## Как пользоваться

### 1. Откройте репозиторий в VS Code

`File → Open Folder...` → выберите папку `TestStm32F1XX`.
Установите рекомендуемые расширения (VS Code предложит их сам).

### 2. Заполните исходники

Реализацию кода разместите в `Src/` и `Inc/` соответствующего проекта.
См. `README.md` внутри каждого проекта.

### 3. Сборка и прошивка через VS Code

- `Terminal → Run Build Task...` (или `Ctrl+Shift+B`) — выбрать сборку нужного проекта.
- `Terminal → Run Task...` — выбрать `flash` нужного проекта (OpenOCD или STM32CubeProgrammer).

### 4. Сборка и прошивка из командной строки

Из папки проекта:

    make            # сборка → build/<проект>.elf/.hex/.bin
    make flash      # прошивка (по умолчанию OpenOCD + ST-Link)
    make flash PROGRAMMER=stm32cubeprogrammer
    make flash PROGRAMMER=stflash
    make clean      # очистить сборку

## Выбор программатора

В каждом `Makefile` есть переменная `PROGRAMMER`:

    PROGRAMMER ?= openocd

Поддерживаются: `openocd`, `stm32cubeprogrammer`, `stflash`.
Пути к утилитам переопределяются переменными `OPENOCD`, `STM32_PROG`, `STFLASH`,
а также `OPENOCD_INTERFACE` / `OPENOCD_TARGET`.
