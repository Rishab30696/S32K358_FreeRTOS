# =============================================================================
#  CMake toolchain file for S32K358 (Arm Cortex-M7) - arm-none-eabi-gcc
#
#  Usage (from Git Bash / MSYS2 / WSL):
#     cmake -B build -G "Unix Makefiles" \
#           -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
#     cmake --build build
#
#  If arm-none-eabi-gcc is not on your PATH, set ARM_TOOLCHAIN_DIR, e.g.:
#     -DARM_TOOLCHAIN_DIR=/c/.../toolchain-gccarmnoneeabi/bin
# =============================================================================
set(CMAKE_SYSTEM_NAME      Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Locate the toolchain: PATH first, then the bundled PlatformIO GCC.
if(NOT ARM_TOOLCHAIN_DIR)
    find_program(_arm_gcc arm-none-eabi-gcc)
    if(_arm_gcc)
        get_filename_component(ARM_TOOLCHAIN_DIR "${_arm_gcc}" DIRECTORY)
    else()
        set(ARM_TOOLCHAIN_DIR "C:/Users/Rishab Kulkarni/.platformio/packages/toolchain-gccarmnoneeabi/bin")
    endif()
endif()

find_program(CMAKE_C_COMPILER   NAMES arm-none-eabi-gcc     PATHS "${ARM_TOOLCHAIN_DIR}" NO_DEFAULT_PATH)
find_program(CMAKE_ASM_COMPILER NAMES arm-none-eabi-gcc     PATHS "${ARM_TOOLCHAIN_DIR}" NO_DEFAULT_PATH)
find_program(CMAKE_OBJCOPY      NAMES arm-none-eabi-objcopy PATHS "${ARM_TOOLCHAIN_DIR}" NO_DEFAULT_PATH)
find_program(CMAKE_SIZE         NAMES arm-none-eabi-size    PATHS "${ARM_TOOLCHAIN_DIR}" NO_DEFAULT_PATH)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
