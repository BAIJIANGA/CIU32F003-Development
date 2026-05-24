cmake_minimum_required(VERSION 3.20)

project(ciu32f003_template C ASM)

#=============================================================================
# MCU: CIU32F003F5Px (Cortex-M0+, 24KB Flash, 3KB SRAM)
#=============================================================================
set(CPU_FLAGS  -mcpu=cortex-m0plus -mthumb)
set(FPU_FLAGS  -mfloat-abi=soft)

#=============================================================================
# Compiler Options (global)
#=============================================================================
add_compile_options(
    ${CPU_FLAGS}
    ${FPU_FLAGS}
    -Wall
    -Wextra
    -Wno-unused-parameter
    -fdata-sections
    -ffunction-sections
    -fstack-usage
    $<$<COMPILE_LANGUAGE:C>:-std=gnu11>
)

#=============================================================================
# Defines
#=============================================================================
add_compile_definitions(
    CIU32F003
)

#=============================================================================
# Linker Options
#=============================================================================
add_link_options(
    ${CPU_FLAGS}
    ${FPU_FLAGS}
    -T "${CMAKE_SOURCE_DIR}/gcc_ciu32f003.ld"
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,-Map=${CMAKE_PROJECT_NAME}.map
    --specs=nano.specs
    --specs=nosys.specs
)

#=============================================================================
# Include Paths
#=============================================================================
set(INCLUDE_DIRS
    "${CMAKE_SOURCE_DIR}/Include"
    "${CMAKE_SOURCE_DIR}/CIU32F003_Lib/Include"
    "${CMAKE_SOURCE_DIR}/CMSIS/Core"
    "${CMAKE_SOURCE_DIR}/CMSIS/Device"
)

#=============================================================================
# Source Files
#=============================================================================
set(APP_SOURCES
    Source/main.c
    Source/common.c
)

set(CMSIS_SOURCES
    CMSIS/Device/system_ciu32f003.c
)

set(STARTUP_SOURCES
    CMSIS/Device/Startup/gcc/startup_ciu32f003.s
)

set(STD_DRIVER_SOURCES
    CIU32F003_Lib/Source/ciu32f003_std.c
    CIU32F003_Lib/Source/ciu32f003_std_adc.c
    CIU32F003_Lib/Source/ciu32f003_std_comp.c
    CIU32F003_Lib/Source/ciu32f003_std_crc.c
    CIU32F003_Lib/Source/ciu32f003_std_exti.c
    CIU32F003_Lib/Source/ciu32f003_std_flash.c
    CIU32F003_Lib/Source/ciu32f003_std_gpio.c
    CIU32F003_Lib/Source/ciu32f003_std_i2c.c
    CIU32F003_Lib/Source/ciu32f003_std_lptim.c
    CIU32F003_Lib/Source/ciu32f003_std_pmu.c
    CIU32F003_Lib/Source/ciu32f003_std_rcc.c
    CIU32F003_Lib/Source/ciu32f003_std_spi.c
    CIU32F003_Lib/Source/ciu32f003_std_tim.c
    CIU32F003_Lib/Source/ciu32f003_std_uart.c
)

#=============================================================================
# Target
#=============================================================================
add_executable(${PROJECT_NAME}.elf
    ${APP_SOURCES}
    ${CMSIS_SOURCES}
    ${STARTUP_SOURCES}
    ${STD_DRIVER_SOURCES}
)

target_include_directories(${PROJECT_NAME}.elf PRIVATE ${INCLUDE_DIRS})

# Debug / Release specific compile options
target_compile_options(${PROJECT_NAME}.elf PRIVATE
    $<$<CONFIG:Debug>:-Og>
    $<$<CONFIG:Debug>:-g3>
    $<$<CONFIG:Release>:-Os>
    $<$<CONFIG:Release>:-g0>
)

#=============================================================================
# Post-Build: Generate .hex and .bin
#=============================================================================
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}.elf>
            "${CMAKE_SOURCE_DIR}/build/${PROJECT_NAME}.hex"
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf>
            "${CMAKE_SOURCE_DIR}/build/${PROJECT_NAME}.bin"
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}.elf>
    COMMENT "Generating hex, bin files and size info"
)
