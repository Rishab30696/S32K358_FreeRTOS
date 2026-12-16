# =============================================================================
#  S32K388 + FreeRTOS  -  CMake build
#
#  Configure & build (Git Bash / MSYS2 / WSL):
#     cmake -B build -G "Unix Makefiles" \
#           -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
#     cmake --build build
#
#  Outputs: build/s32k388_freertos.elf / .hex / .bin
# =============================================================================
cmake_minimum_required(VERSION 3.20)
project(s32k388_freertos C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)          # needed for GNU designator ranges

set(MCU_FLAGS -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard)

set(SOURCES
    startup/startup_s32k388.c
    startup/system_s32k388.c
    src/main.c
    src/app_tasks.c
    src/board.c
    src/diagnostics.c
    freertos/Source/list.c
    freertos/Source/queue.c
    freertos/Source/tasks.c
    freertos/Source/timers.c
    freertos/Source/event_groups.c
    freertos/Source/stream_buffer.c
    freertos/Source/croutine.c
    freertos/Source/portable/GCC/ARM_CM7/r0p1/port.c
    freertos/Source/portable/MemMang/heap_4.c
)

add_executable(${PROJECT_NAME}.elf ${SOURCES})

target_include_directories(${PROJECT_NAME}.elf PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/freertos/Source/include
    ${CMAKE_SOURCE_DIR}/freertos/Source/portable/GCC/ARM_CM7/r0p1
)

target_compile_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    -O2 -g3
    -Wall -Wextra -Wshadow -Wno-override-init
    -ffunction-sections -fdata-sections -fno-common
)

set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/s32k388_flash.ld)

target_link_options(${PROJECT_NAME}.elf PRIVATE
    ${MCU_FLAGS}
    -T ${LINKER_SCRIPT}
    -Wl,--gc-sections
    -Wl,--cref
    -Wl,-Map=${CMAKE_BINARY_DIR}/${PROJECT_NAME}.map
    -Wl,--print-memory-usage
    --specs=nano.specs
    --specs=nosys.specs
)

# Generate .hex and .bin after linking.
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${PROJECT_NAME}.elf> ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}.elf>
    COMMENT "Generating .hex / .bin and printing size"
)
