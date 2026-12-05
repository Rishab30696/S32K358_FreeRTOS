# QEMU MPS2-AN500 run target

This directory builds the existing FreeRTOS application for QEMU's
`mps2-an500` machine, which models a Cortex-M7. **It does not emulate the
S32K358 SoC.** This target is useful for exercising the Cortex-M7 FreeRTOS
port, startup flow, scheduler, queues, delays, and software timers. It does not
validate S32K358-specific clocks, SWT, GPIO, memory controllers, or peripherals.

## Requirements

Install `arm-none-eabi-gcc` (including binutils/newlib specs), GNU Make, and a
QEMU build containing `qemu-system-arm` with the `mps2-an500` machine.

## Build and run

From the repository root:

```sh
make -C qemu
make -C qemu run
```

The simulator board hooks use QEMU semihosting to print startup and simulated
LED-toggle messages. Stop the continuous demo with `Ctrl-A`, then `X` in the
QEMU terminal. You can override tool names, for example:

```sh
make -C qemu CROSS=arm-none-eabi- QEMU=qemu-system-arm
```

## GDB

In one terminal, start QEMU paused with its GDB server:

```sh
make -C qemu debug
```

In another terminal:

```sh
arm-none-eabi-gdb qemu/build/s32k358_freertos_qemu.elf
(gdb) target remote :3333
(gdb) continue
```

## Implementation notes

- `mps2_an500.ld` uses the AN500's QEMU flash/RAM layout (flash at `0x00000000`,
  RAM at `0x20000000`). The physical S32K358 linker script remains untouched.
- `S32K358_QEMU` makes `SystemInit()` set VTOR to the simulator image and skip
  the S32K358 SWT register writes. The Cortex-M7 FPU setup is retained.
- QEMU's simulated board hooks replace the normal weak board hooks and report
  activity through semihosting. Do not enable semihosting for untrusted images.
- The build outputs are isolated under `qemu/build/`.
