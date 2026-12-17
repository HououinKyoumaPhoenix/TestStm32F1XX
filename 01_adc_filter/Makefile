# ============================================================
#  Проект: 01_adc_filter — АЦП + цифровой фильтр (STM32 HAL)
#  Сборка:    make
#  Прошивка:  make flash   (по умолчанию OpenOCD + ST-Link)
#  Очистка:   make clean
# ============================================================

TARGET    = adc_filter
BUILD_DIR = build
LDSCRIPT  = STM32F105VCTx_FLASH.ld
DEVICE    = STM32F105xC

# --- Пути к общему HAL (drivers/) ---
HAL_DIR   = ../drivers/STM32F1xx_HAL_Driver
CMSIS_DIR = ../drivers/CMSIS

# --- ARM GNU Toolchain ---
PREFIX    = arm-none-eabi-
CC        = $(PREFIX)gcc
AS        = $(PREFIX)gcc
LD        = $(PREFIX)gcc
OBJCOPY   = $(PREFIX)objcopy
OBJDUMP   = $(PREFIX)objdump
SIZE      = $(PREFIX)size

# --- Процессор: Cortex-M3 ---
CPU       = -mcpu=cortex-m3
MCU       = $(CPU) -mthumb

# --- Флаги компиляции ---
CFLAGS    = $(MCU) -Wall -Wextra -Os -g3 -ffunction-sections -fdata-sections -std=gnu11
CFLAGS   += -D$(DEVICE)
CFLAGS   += -DUSE_HAL_DRIVER
CFLAGS   += -IInc
CFLAGS   += -I$(HAL_DIR)/Inc
CFLAGS   += -I$(HAL_DIR)/Inc/Legacy
CFLAGS   += -I$(CMSIS_DIR)/Include
CFLAGS   += -I$(CMSIS_DIR)/Device/ST/STM32F1xx/Include
ASFLAGS   = $(MCU) -g3
LDFLAGS   = $(MCU) -T$(LDSCRIPT) -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(TARGET).map
LDFLAGS  += --specs=nano.specs --specs=nosys.specs

# --- Исходники проекта (ваш код: main.c, ...) ---
APP_C   = $(wildcard Src/*.c)
APP_ASM = $(wildcard Src/*.s)

# --- Исходники общего HAL ---
HAL_C   = $(wildcard $(HAL_DIR)/Src/*.c)

APP_OBJ = $(patsubst %.c,$(BUILD_DIR)/%.o,$(APP_C))
APP_OBJ += $(patsubst %.s,$(BUILD_DIR)/%.o,$(APP_ASM))
HAL_OBJ = $(addprefix $(BUILD_DIR)/hal/,$(notdir $(HAL_C:.c=.o)))
OBJECTS = $(APP_OBJ) $(HAL_OBJ)

ifeq ($(strip $(APP_C) $(APP_ASM)),)
$(error В Src/ нет ваших исходников. Добавьте main.c в Src/ и повторите сборку.)
endif

# --- Программатор: openocd | stm32cubeprogrammer | stflash ---
PROGRAMMER ?= openocd

OPENOCD           ?= openocd
OPENOCD_INTERFACE ?= interface/stlink.cfg
OPENOCD_TARGET    ?= target/stm32f1x.cfg
STM32_PROG        ?= STM32_Programmer_CLI
STFLASH           ?= st-flash

.PHONY: all flash clean

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin
	@$(SIZE) $(BUILD_DIR)/$(TARGET).elf

# --- Правила сборки проекта ---
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "CC  $<"
	@$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	@echo "AS  $<"
	@$(AS) -c $(ASFLAGS) $< -o $@

# --- Правила сборки HAL ---
$(BUILD_DIR)/hal/%.o: $(HAL_DIR)/Src/%.c
	@mkdir -p $(dir $@)
	@echo "CC  $<"
	@$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS)
	@echo "LD  $@"
	@$(LD) $(LDFLAGS) $(OBJECTS) -o $@

$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf
	@$(OBJCOPY) -O ihex $< $@

$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	@$(OBJCOPY) -O binary $< $@

flash: $(BUILD_DIR)/$(TARGET).elf
ifeq ($(PROGRAMMER), openocd)
	$(OPENOCD) -f $(OPENOCD_INTERFACE) -f $(OPENOCD_TARGET) -c "program $(BUILD_DIR)/$(TARGET).elf verify reset exit"
else ifeq ($(PROGRAMMER), stm32cubeprogrammer)
	$(STM32_PROG) -c port=SWD -w $(BUILD_DIR)/$(TARGET).elf -v -rst
else ifeq ($(PROGRAMMER), stflash)
	$(STFLASH) write $(BUILD_DIR)/$(TARGET).bin 0x08000000
else
	$(error Неизвестный PROGRAMMER: "$(PROGRAMMER)". Используйте openocd, stm32cubeprogrammer или stflash)
endif

clean:
	@rm -rf $(BUILD_DIR)
