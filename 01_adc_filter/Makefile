# ============================================================
#  Проект: 01_adc_filter — АЦП + цифровой фильтр
#  Сборка:    make
#  Прошивка:  make flash   (по умолчанию OpenOCD + ST-Link)
#  Очистка:   make clean
# ============================================================

TARGET    = adc_filter
BUILD_DIR = build
LDSCRIPT  = STM32F103C8Tx_FLASH.ld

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
CFLAGS   += -DSTM32F103xB
CFLAGS   += -IInc
ASFLAGS   = $(MCU) -g3
LDFLAGS   = $(MCU) -T$(LDSCRIPT) -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(TARGET).map
LDFLAGS  += --specs=nano.specs --specs=nosys.specs

# --- Исходники (добавляйте свои папки и соответствующие -I...) ---
C_SOURCES   = $(wildcard Src/*.c)
ASM_SOURCES = $(wildcard Src/*.s)

OBJECTS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
OBJECTS += $(patsubst %.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))

ifeq ($(strip $(C_SOURCES) $(ASM_SOURCES)),)
$(error В Src/ нет исходников. Добавьте файлы .c/.s в Src/ и повторите сборку.)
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

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "CC  $<"
	@$(CC) -c $(CFLAGS) $< -o $@

$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	@echo "AS  $<"
	@$(AS) -c $(ASFLAGS) $< -o $@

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
