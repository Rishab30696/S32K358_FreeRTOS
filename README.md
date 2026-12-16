# S32K358 + FreeRTOS

A minimal, self-contained FreeRTOS port and bring-up project for the
**NXP S32K358** (Arm Cortex-M7, S32K3 family) built with `arm-none-eabi-gcc`.

It contains a hand-written startup/vector table, a linker script with the
S32K358 memory map, the FreeRTOS V10.0.1 kernel with the `GCC/ARM_CM7/r0p1`
port, and a small demo application (queue, periodic task, software timer,
tick hook). No NXP SDK is required to build.

## Target

| Item            | Value                                              |
| --------------- | -------------------------------------------------- |
| Core            | Arm Cortex-M7, hardware FPv5 double precision      |
| Flash (PFLASH)  | 8 MB @ `0x00400000` (upper 176 KB reserved by NXP) |
| Data flash      | 128 KB @ `0x10000000`                              |
| SRAM            | ~960 KB @ `0x20400000` (1.125 MB RAM incl. TCM)    |
| DTCM            | 128 KB @ `0x20000000`                              |
| ITCM            | 64 KB @ `0x00000000`                               |
| Kernel          | FreeRTOS V10.0.1 (MIT), `GCC/ARM_CM7/r0p1` port    |
| Tick            | SysTick, 1 kHz, from the core clock                |

## Layout

```
S32K358_FreeRTOS/
├── s32k358_flash.ld          Linker script (memory map, sections)
├── Makefile                  Primary build (POSIX shell)
├── CMakeLists.txt            Alternative CMake build
├── cmake/arm-none-eabi.cmake CMake toolchain file
├── startup/
│   ├── startup_s32k358.c     Vector table + Reset_Handler
│   └── system_s32k358.c      SystemInit: watchdog off, FPU on, VTOR, clock
├── include/
│   ├── FreeRTOSConfig.h      Kernel configuration
│   ├── system_s32k358.h
│   ├── board.h
│   └── app_tasks.h
├── src/
│   ├── main.c                Entry point + configASSERT trap
│   ├── app_tasks.c           Demo tasks / timer / kernel hooks
│   ├── diagnostics.c         Heap/task stack diagnostics
│   └── board.c               Weak board hooks (LED, assert, diagnostics)
└── freertos/                 Vendored FreeRTOS V10.0.1
    └── Source/
        ├── *.c, include/*.h  Kernel
        └── portable/
            ├── GCC/ARM_CM7/r0p1/{port.c,portmacro.h}
            └── MemMang/heap_4.c
```

## Build

The toolchain is `arm-none-eabi-gcc` (tested with xPack GCC 12.3.1). It is
auto-detected on `PATH`; otherwise the PlatformIO GCC bundle is used. Override
with `make CROSS=<prefix>` or `-DARM_TOOLCHAIN_DIR=<bin>`.

### Makefile (Git Bash / MSYS2 / WSL)

```sh
make          # -> build/s32k358_freertos.elf/.hex/.bin
make size     # section sizes
make clean
```

### CMake

```sh
cmake -B build -G "Unix Makefiles" -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
cmake --build build
```

## Flash & debug

The ELF entry is `Reset_Handler`; the vector table sits at the start of
program flash (`0x00400000`) and `SystemInit()` sets `VTOR` accordingly. Flash
and debug with any Cortex-M7-capable probe, e.g.:

```sh
# J-Link example
JLinkExe -device S32K358 -if SWD -speed 4000 -autoconnect 1 \
         -CommanderScript flash.jlink       # loadbin build/s32k358_freertos.bin,0x00400000
```

## How the port works

* **Vector table** (`startup_s32k358.c`) is placed at `0x00400000`, so word 0
  is the initial MSP (top of SRAM) and word 1 is `Reset_Handler`.
* **`Reset_Handler`** copies `.data` from flash to SRAM, zeroes `.bss`, calls
  `SystemInit()`, then `main()`.
* **`SystemInit()`** disables the SWT watchdog, enables the Cortex-M7 FPU
  (the `ARM_CM7` port requires `-mfloat-abi=hard`), and sets `VTOR`.
* **`FreeRTOSConfig.h`** maps the port's `vPortSVCHandler`,
  `xPortPendSVHandler`, `xPortSysTickHandler` onto `SVC_Handler`,
  `PendSV_Handler`, `SysTick_Handler`, which the vector table references.
* The kernel configures SysTick itself in `vPortSetupTimerInterrupt()`.

## Important notes / next steps

* **Clock:** after reset the part runs from the Fast Internal RC (FIRC). The
  project sets `SystemCoreClock` to the FIRC rate so SysTick runs. For accurate
  timing at up to 240 MHz, add the NXP clock-tree initialisation (RTD
  `Clock_Ip`/`Mcu`), then update `SystemCoreClock`. Verify the FIRC value for
  your exact ordering code against the reference manual.
* **Watchdog:** `swt_disable()` uses the documented S32K3 SWT unlock sequence.
  Re-validate against the reference manual; if you rely on the watchdog,
  replace it with a service task.
* **Memory map:** confirm the SRAM length and reserved flash region against
  your specific S32K358 part/package.
* **Board hooks:** `board_init()`, `board_led_toggle()` and
  `board_assert_halt()` are weak no-ops. Provide strong definitions (e.g. GPIO
  via `Siul2_Dio`, UART via `Lpuart_Uart`) to drive real hardware.
* **Diagnostics:** `board_diagnostics_output()` is a weak no-op. Override it
  with a UART, RTT, semihosting, or other output implementation to receive a
  heap/task snapshot every five seconds and assertion/stack-overflow reports.
* **Peripheral IRQs:** all default to `Default_Handler`. Add strong handlers at
  the correct vector index (from the S32K358 interrupt map) and use
  `...FromISR()` APIs at `configMAX_SYSCALL_INTERRUPT_PRIORITY` or lower.

## License

FreeRTOS is provided under the MIT license (see `freertos/license.txt`).
Project-specific code is provided as-is for use with the S32K358.
