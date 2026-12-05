# =============================================================================
#  S32K358 + FreeRTOS  -  GCC Makefile
#
#  Cross-builds a Cortex-M7 image with arm-none-eabi-gcc.
#
#  Usage (from a POSIX shell: Git Bash / MSYS2 / WSL):
#     make            # build  build/s32k358_freertos.elf/.hex/.bin
#     make size       # print section sizes
#     make clean
#
#  Override the toolchain prefix if arm-none-eabi-gcc is on your PATH:
#     make CROSS=arm-none-eabi-
# =============================================================================

TARGET   := s32k358_freertos

# Toolchain: use PATH if present, otherwise the PlatformIO GCC bundle.
CROSS ?= arm-none-eabi-
ifeq ($(shell command -v $(CROSS)gcc 2>/dev/null),)
CROSS := C:/Users/Rishab Kulkarni/.platformio/packages/toolchain-gccarmnoneeabi/bin/arm-none-eabi-
endif

CC      := $(CROSS)gcc
OBJCOPY := $(CROSS)objcopy
SIZE    := $(CROSS)size

BUILD   := build
OBJDIR  := $(BUILD)/obj

# --- Source discovery --------------------------------------------------------
SRCS := $(wildcard startup/*.c) \
        $(wildcard src/*.c) \
        $(wildcard freertos/Source/*.c) \
        freertos/Source/portable/GCC/ARM_CM7/r0p1/port.c \
        freertos/Source/portable/MemMang/heap_4.c

OBJS := $(addprefix $(OBJDIR)/,$(notdir $(SRCS:.c=.o)))
VPATH := $(sort $(dir $(SRCS)))

# --- Flags -------------------------------------------------------------------
MCU     := -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard

INCLUDES := -Iinclude \
            -Ifreertos/Source/include \
            -Ifreertos/Source/portable/GCC/ARM_CM7/r0p1

CFLAGS  := $(MCU) $(INCLUDES) \
           -std=c11 -O2 -g3 \
           -Wall -Wextra -Wshadow -Wno-override-init \
           -ffunction-sections -fdata-sections -fno-common \
           -MMD -MP

LDSCRIPT := s32k358_flash.ld
LDFLAGS  := $(MCU) -T $(LDSCRIPT) \
            -Wl,--gc-sections -Wl,--cref \
            -Wl,-Map=$(BUILD)/$(TARGET).map -Wl,--print-memory-usage \
            --specs=nano.specs --specs=nosys.specs

# --- Targets -----------------------------------------------------------------
.PHONY: all clean size

all: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).hex $(BUILD)/$(TARGET).bin

$(BUILD)/$(TARGET).elf: $(OBJS) $(LDSCRIPT)
	@mkdir -p $(BUILD)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(OBJDIR)/%.o: %.c
	@mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

size: $(BUILD)/$(TARGET).elf
	$(SIZE) $<

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)
