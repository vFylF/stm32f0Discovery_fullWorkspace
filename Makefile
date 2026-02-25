# Project Name
TARGET = firmware

# Directories
BUILD_DIR = build
SRC_DIR = src

# STM32CubeF0 paths (теперь через субмодуль)
CUBE_DIR = STM32CubeF0
CMSIS_DEVICE_INC_DIR = $(CUBE_DIR)/Drivers/CMSIS/Device/ST/STM32F0xx/Include
CMSIS_CORE_DIR = $(CUBE_DIR)/Drivers/CMSIS/Include
CMSIS_DEVICE_SRC_DIR = $(CUBE_DIR)/Drivers/CMSIS/Device/ST/STM32F0xx/Source/Templates

# Startup file
STARTUP_FILE = $(CMSIS_DEVICE_SRC_DIR)/gcc/startup_stm32f051x8.s

# System file
SYSTEM_FILE = $(CMSIS_DEVICE_SRC_DIR)/system_stm32f0xx.c

# Toolchain paths (локальные, не в git)
XPACKS_DIR = xpacks/@xpack-dev-tools
GCC_PATH = $(XPACKS_DIR)/arm-none-eabi-gcc/.content/bin
OPENOCD_PATH = $(XPACKS_DIR)/openocd/.content/bin

# Toolchain
CC = $(GCC_PATH)/arm-none-eabi-gcc
OBJCOPY = $(GCC_PATH)/arm-none-eabi-objcopy
SIZE = $(GCC_PATH)/arm-none-eabi-size
OPENOCD = $(OPENOCD_PATH)/openocd.exe

# Compiler flags
CFLAGS = -mcpu=cortex-m0 -mthumb
CFLAGS += -DSTM32F051x8
CFLAGS += -I$(CMSIS_DEVICE_INC_DIR)
CFLAGS += -I$(CMSIS_CORE_DIR)
CFLAGS += -O0 -g3 -Wall

# Linker flags
LDFLAGS = -Wl,-Map=$(BUILD_DIR)/$(TARGET).map
LDFLAGS += -Tstm32f051r8.ld
LDFLAGS += --specs=nosys.specs

# Source files
SRCS = $(SRC_DIR)/main.c
SRCS += $(SYSTEM_FILE)
ASM_SRCS = $(STARTUP_FILE)

# Object files
OBJS = $(BUILD_DIR)/main.o \
       $(BUILD_DIR)/system_stm32f0xx.o \
       $(BUILD_DIR)/startup_stm32f051x8.o

# Default target
all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).bin
	@echo "Build complete!"
	$(SIZE) $(BUILD_DIR)/$(TARGET).elf

# Link
$(BUILD_DIR)/$(TARGET).elf: $(OBJS) | $(BUILD_DIR)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

# Compile C files
$(BUILD_DIR)/main.o: $(SRC_DIR)/main.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/system_stm32f0xx.o: $(SYSTEM_FILE) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile startup file
$(BUILD_DIR)/startup_stm32f051x8.o: $(STARTUP_FILE) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Create build directory
$(BUILD_DIR):
	if not exist "$(BUILD_DIR)" mkdir $(BUILD_DIR)

# Generate binary
$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

# Clean
clean:
	if exist "$(BUILD_DIR)" rmdir /s /q $(BUILD_DIR)
	@echo "Cleaned!"

# Flash
flash: $(BUILD_DIR)/$(TARGET).bin
	$(OPENOCD) -f interface/stlink.cfg -f target/stm32f0x.cfg -c "program $(BUILD_DIR)/$(TARGET).elf verify reset exit"

# Проверка субмодуля
check-submodule:
	@echo "Checking STM32CubeF0 submodule..."
	@git submodule status

.PHONY: all clean flash check-submodule