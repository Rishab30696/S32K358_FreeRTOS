# =============================================================================
#  build.ps1  -  Native PowerShell build for S32K358_FreeRTOS
#
#  Builds the Cortex-M7 image with arm-none-eabi-gcc without needing bash/make.
#
#  Usage (from the project folder, or call by path):
#     .\build.ps1              # incremental build -> build\s32k358_freertos.elf
#     .\build.ps1 -Clean       # clean then build
#     .\build.ps1 -Cross "C:\path\to\gcc\bin"   # explicit toolchain folder
#
#  If PowerShell blocks the script, run once:
#     Set-ExecutionPolicy -Scope Process -ExecutionPolicy Bypass
# =============================================================================
[CmdletBinding()]
param(
    [switch]$Clean,
    [string]$Cross = ""
)

$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $Root

# --- Locate the ARM toolchain ------------------------------------------------
if ($Cross -eq "") {
    $gc = Get-Command "arm-none-eabi-gcc.exe" -ErrorAction SilentlyContinue
    if ($gc) {
        $bin = Split-Path -Parent $gc.Source
    } else {
        # Fallback: bundled PlatformIO GCC (the one that built this project).
        $bin = "C:/Users/Rishab Kulkarni/.platformio/packages/toolchain-gccarmnoneeabi/bin"
    }
} else {
    $bin = $Cross
}

$gcc     = Join-Path $bin "arm-none-eabi-gcc.exe"
$objcopy = Join-Path $bin "arm-none-eabi-objcopy.exe"
$size    = Join-Path $bin "arm-none-eabi-size.exe"

if (-not (Test-Path $gcc)) {
    throw "arm-none-eabi-gcc not found at '$gcc'. Pass -Cross <bin-dir>."
}

$Build  = Join-Path $Root "build"
$ObjDir = Join-Path $Build "obj"

if ($Clean -and (Test-Path $Build)) { Remove-Item -Recurse -Force $Build }
New-Item -ItemType Directory -Force -Path $ObjDir | Out-Null

# --- Source files ------------------------------------------------------------
$srcs  = @()
$srcs += Get-ChildItem (Join-Path $Root "startup")  -Filter *.c -File | ForEach-Object FullName
$srcs += Get-ChildItem (Join-Path $Root "src")      -Filter *.c -File | ForEach-Object FullName
$srcs += Get-ChildItem (Join-Path $Root "freertos/Source") -Filter *.c -File | ForEach-Object FullName
$srcs += Join-Path $Root "freertos/Source/portable/GCC/ARM_CM7/r0p1/port.c"
$srcs += Join-Path $Root "freertos/Source/portable/MemMang/heap_4.c"

# --- Compiler / linker flags (relative includes; CWD is $Root) ----------------
$mcu    = @("-mcpu=cortex-m7","-mthumb","-mfpu=fpv5-d16","-mfloat-abi=hard")
$inc    = @("-Iinclude","-Ifreertos/Source/include",
            "-Ifreertos/Source/portable/GCC/ARM_CM7/r0p1")
$cflags = $mcu + $inc + @(
            "-std=c11","-O2","-g3",
            "-Wall","-Wextra","-Wshadow","-Wno-override-init",
            "-ffunction-sections","-fdata-sections","-fno-common",
            "-MMD","-MP")

# --- Compile -----------------------------------------------------------------
$objs = @()
foreach ($s in $srcs) {
    $base = [IO.Path]::GetFileNameWithoutExtension($s)
    $o    = Join-Path $ObjDir "$base.o"
    Write-Host ("CC  " + $base + ".o")
    & $gcc @cflags -c $s -o $o
    if ($LASTEXITCODE -ne 0) { throw "Compilation failed: $s" }
    $objs += $o
}

# --- Link --------------------------------------------------------------------
$elf     = Join-Path $Build "s32k358_freertos.elf"
$hex     = Join-Path $Build "s32k358_freertos.hex"
$binFile = Join-Path $Build "s32k358_freertos.bin"
$map     = "build/s32k358_freertos.map"

$ldflags = $mcu + @(
            "-T","s32k358_flash.ld",
            "-Wl,--gc-sections","-Wl,--cref",
            "-Wl,-Map=$map","-Wl,--print-memory-usage",
            "--specs=nano.specs","--specs=nosys.specs")

Write-Host "LD  s32k358_freertos.elf"
& $gcc @objs @ldflags -o $elf
if ($LASTEXITCODE -ne 0) { throw "Link failed." }

Write-Host "OBJCOPY  .hex / .bin"
& $objcopy -O ihex   $elf $hex
& $objcopy -O binary $elf $binFile

& $size $elf

Write-Host ""
Write-Host ("BUILD OK -> " + $elf) -ForegroundColor Green
