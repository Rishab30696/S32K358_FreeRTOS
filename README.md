# S32K388 + FreeRTOS

A minimal, self-contained FreeRTOS bring-up project for the **NXP S32K388**
(Arm Cortex-M7, S32K3 family), built with `arm-none-eabi-gcc`.

It contains a hand-written startup/vector table, an S32K388 linker map, the
FreeRTOS V10.0.1 kernel with the `GCC/ARM_CM7/r0p1` port, and a small demo
application (queue, periodic task, software timer, tick hook). No NXP SDK is
required to build.

## Target

| Item | Value |
| --- | --- |
| Core | Cortex-M7, hardware FPv5 double precision; firmware starts on core 0 |
| PFLASH | 8 MB at `0x00400000`; first 4 KiB reserved for the boot header and upper 176 KiB for HSE |
| Firmware region | `0x00401000` through `0x00BD3FFF` |
| DFLASH | 128 KB at `0x10000000` |
| Shared SRAM | 768 KB at `0x20400000` |
| DTCM / ITCM | 64 KB at `0x20000000` / 32 KB at `0x00000000` |
| Reset clock | 48 MHz FIRC (PLL/clock-tree setup is not included) |
| Kernel | FreeRTOS V10.0.1 (MIT), `GCC/ARM_CM7/r0p1` port |

## Layout

```text
S32K388_FreeRTOS/
├── s32k388_flash.ld           Linker script (S32K388 memory map)
├── Makefile                   Primary build (POSIX shell)
├── CMakeLists.txt             Alternative CMake build
├── cmake/arm-none-eabi.cmake  CMake toolchain file
├── renode/s32k388.resc        Renode S32K388 EVB runner
├── startup/
│   ├── startup_s32k388.c      Vector table + Reset_Handler
│   └── system_s32k388.c       SystemInit: watchdog, FPU, VTOR, clock
├── include/
│   ├── FreeRTOSConfig.h       Kernel configuration
│   ├── system_s32k388.h
│   ├── board.h
│   └── app_tasks.h
├── src/                       Application and weak board hooks
└── freertos/                  Vendored FreeRTOS V10.0.1
```

## Build

The toolchain is `arm-none-eabi-gcc` (tested with xPack GCC 12.3.1). It is
auto-detected on `PATH`; otherwise the PlatformIO GCC bundle is used. Override
with `make CROSS=<prefix>` or `-DARM_TOOLCHAIN_DIR=<bin>`.

### Makefile (Git Bash / MSYS2 / WSL)

```sh
make          # -> build/s32k388_freertos.elf/.hex/.bin
make size     # section sizes
make clean
```

### CMake

```sh
cmake -B build -G "Unix Makefiles" -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
cmake --build build
```

### PowerShell

```powershell
.\build.ps1
```

## Renode

Install a Renode version that includes the upstream S32K388 platform, build the
ELF, then run from the repository root:

```sh
make
renode renode/s32k388.resc
```

The script loads `build/s32k388_freertos.elf` on Renode's S32K388 EVB model and
opens an analyzer for LPUART2. The current demo does not write to UART and the
weak LED hook is a no-op, so the analyzer will remain quiet.

## Startup and hardware limitations

* The vector table is linked at `0x00401000`; `SystemInit()` sets VTOR to that
  address. The linker reserves the first 4 KiB of PFLASH for the S32K388 boot
  header, but this project does **not** generate the IVT/boot header itself.
  The ELF can be loaded directly in Renode or started by a debugger; standalone
  boot from programmed flash requires a valid device boot header.
* `SystemInit()` assumes the 48 MHz FIRC reset clock and disables SWT using the
  S32K3 unlock sequence. Verify both against the reference manual and the
  exact S32K388 ordering code. PLL setup and production clock configuration
  are not included.
* The linker allocates application data in shared SRAM; per-core TCM is not
  used. The application is single-core and starts on Cortex-M7 core 0.
* `board_init()`, `board_led_toggle()` and `board_assert_halt()` are weak
  hooks. Provide strong definitions to drive the EVB's GPIO or a UART.
* `board_diagnostics_output()` is a weak no-op. Override it with UART, RTT,
  semihosting, or another output implementation to receive diagnostics.
* Peripheral IRQ entries default to `Default_Handler`. Add strong handlers
  using the S32K388 interrupt map, and use `...FromISR()` APIs at
  `configMAX_SYSCALL_INTERRUPT_PRIORITY` or lower.

## FreeRTOS port notes

* `Reset_Handler` copies `.data`, zeros `.bss`, calls `SystemInit()`, then
  enters `main()`.
* `SystemInit()` enables the Cortex-M7 FPU required by the `ARM_CM7` port's
  hard-float build and sets VTOR.
* `FreeRTOSConfig.h` maps the port's SVC/PendSV/SysTick handlers onto the
  exception names in the vector table. FreeRTOS configures SysTick in
  `vPortSetupTimerInterrupt()`.

## License

FreeRTOS is provided under the MIT license (see `freertos/license.txt`).
Project-specific code is provided as-is for use with the S32K388.
