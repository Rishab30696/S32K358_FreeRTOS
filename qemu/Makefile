# =============================================================================
# QEMU MPS2-AN500 build (Cortex-M7)
# Run from the repository root with: make -C qemu [all|run|debug|clean]
# =============================================================================

TARGET := s32k358_freertos_qemu
BUILD := build
OBJDIR := $(BUILD)/obj
CROSS ?= arm-none-eabi-
CC := $(CROSS)gcc
OBJCOPY := $(CROSS)objcopy
SIZE := $(CROSS)size
QEMU ?= qemu-system-arm

MCU := -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard
INCLUDES := -I../include \
            -I../freertos/Source/include \
            -I../freertos/Source/portable/GCC/ARM_CM7/r0p1
CFLAGS := $(MCU) $(INCLUDES) -DS32K358_QEMU=1 \
          -std=gnu11 -O2 -g3 -Wall -Wextra -Wshadow -Wno-override-init \
          -ffunction-sections -fdata-sections -fno-common -MMD -MP
LDFLAGS := $(MCU) -T mps2_an500.ld -Wl,--gc-sections -Wl,--cref \
           -Wl,-Map=$(BUILD)/$(TARGET).map -Wl,--print-memory-usage \
           --specs=nano.specs --specs=nosys.specs

SRCS := ../startup/startup_s32k358.c \
        ../startup/system_s32k358.c \
        ../src/main.c \
        ../src/app_tasks.c \
        board_qemu.c \
        ../freertos/Source/list.c \
        ../freertos/Source/queue.c \
        ../freertos/Source/tasks.c \
        ../freertos/Source/timers.c \
        ../freertos/Source/event_groups.c \
        ../freertos/Source/stream_buffer.c \
        ../freertos/Source/croutine.c \
        ../freertos/Source/portable/GCC/ARM_CM7/r0p1/port.c \
        ../freertos/Source/portable/MemMang/heap_4.c
OBJS := $(patsubst ../%.c,$(OBJDIR)/%.o,$(filter ../%.c,$(SRCS))) \
        $(OBJDIR)/qemu/board_qemu.o

.PHONY: all clean size run debug check-tools
all: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).hex $(BUILD)/$(TARGET).bin

$(OBJDIR)/%.o: ../%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/qemu/board_qemu.o: board_qemu.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJS) mps2_an500.ld
	@mkdir -p $(BUILD)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

size: $(BUILD)/$(TARGET).elf
	$(SIZE) $<

check-tools:
	@command -v $(CC) >/dev/null || { echo "Missing $(CC)"; exit 1; }
	@command -v $(QEMU) >/dev/null || { echo "Missing $(QEMU)"; exit 1; }

run: all
	$(QEMU) -M mps2-an500 -cpu cortex-m7 -nographic \
		-semihosting-config enable=on,target=native \
		-kernel $(BUILD)/$(TARGET).elf

debug: all
	$(QEMU) -M mps2-an500 -cpu cortex-m7 -nographic \
		-semihosting-config enable=on,target=native -S -gdb tcp::3333 \
		-kernel $(BUILD)/$(TARGET).elf

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)
