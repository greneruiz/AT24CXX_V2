# Minimum CMake Version
cmake_minimum_required( VERSION 3.12 )

# Project name
project( eeprom_demo )

# Variable for main source folder
set( PROJECT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/main )

# Variables used for pre-processor definitions:
# MCU parameters
set( MCU_TYPE STM32 )
set( MCU_FAMILY STM32F4xx )
set( MCU_MODEL STM32F401xC )

# MCU clock speed
set( MCU_CLOCK_SPEED 25000000 )

# GCC CFlags
set( CPU_PARAMETERS
	-mcpu=cortex-m4
	-mthumb
	-mfpu=fpv4-sp-d16
	-mfloat-abi=hard
	-D__FPU_PRESENT=1U
	--specs=nano.specs
)

# Common Flags
set( COMMON_PARAMETERS
	-Wall
	-Wextra
	-Wpedantic
	)

# Variable for Linker script
set( MCU_LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/linker/stm32f4_linker.ld )

# Variable for Executable Filename
set( EXECUTABLE ${CMAKE_PROJECT_NAME} )

# Language settings
enable_language( C ASM )
set( CMAKE_C_STANDARD 11 )
set( CMAKE_C_STANDARD_REQUIRED ON )
set( CMAKE_C_EXTENSIONS ON )

# Variables for file directories:
# Core: ARM and STMicro- provided header files
set( CORE_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/core_stm32 )

# Drivers: Device drivers
set( DRIVERS_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/device_drivers )

# Hardware abstraction layer
set( G_HAL_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/g_hal )

# STM32 specific register-level drivers
set( STM32_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/stm32_drivers )



# List all C files by GLOB_RECURSE. Note: Must re-run CMake when adding or removing files !!
file( GLOB_RECURSE DRIVER_SOURCES FOLLOW_SYMLINKS
	${CORE_INCLUDE_DIR}/*.c
	${DRIVERS_INCLUDE_DIR}/*.c
	${G_HAL_INCLUDE_DIR}/*.c
	${STM32_INCLUDE_DIR}/*.c
	${PROJECT_DIR}/*.c
)

# Add object files (from .c) to executable
add_executable(
	${EXECUTABLE}
	${DRIVER_SOURCES}
)

# Provide compiler pre-processor definitions
target_compile_definitions( ${EXECUTABLE} PRIVATE ${MCU_TYPE} ${MCU_MODEL} MCU_CLOCK_SPEED=${MCU_CLOCK_SPEED} )

# Provide include directories
target_include_directories( ${EXECUTABLE} PRIVATE
	${PROJECT_DIR}
	${CORE_INCLUDE_DIR}
	${DRIVERS_INCLUDE_DIR}
	${G_HAL_INCLUDE_DIR}
	${STM32_INCLUDE_DIR}
	)

# GCC extra CFlags
target_compile_options( ${EXECUTABLE} PRIVATE
	${CPU_PARAMETERS}
	${COMMON_PARAMETERS}
	-ffunction-sections
	-fdata-sections
	$<$<CONFIG:Debug>: -Og -ggdb>
	$<$<CONFIG:Release>: -Os>
)

## Linker options: nostdlib
#target_link_options(${EXECUTABLE} PRIVATE
#	${CPU_PARAMETERS}
#	-nostdlib
#	--specs=nosys.specs
#	-T${MCU_LINKER_SCRIPT}
#	-Wl,-Map=${CMAKE_PROJECT_NAME}.map
#	-Wl,--print-memory-usage
#	)

# Linker options: newlib-nano
target_link_options(${EXECUTABLE} PRIVATE
	${CPU_PARAMETERS}
	-Wl,--gc-sections
	-static
	--specs=nosys.specs
	-T${MCU_LINKER_SCRIPT}
	-Wl,-Map=${CMAKE_PROJECT_NAME}.map
	-Wl,--start-group -lc -lm -Wl,--end-group
	-Wl,--print-memory-usage
	)

# Post-build command: GCC Size
add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
	COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${EXECUTABLE}>
	)

# Custom command: Generate .hex and .bin files from the .elf:
add_custom_command(TARGET ${EXECUTABLE} POST_BUILD
	COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${EXECUTABLE}>
	${EXECUTABLE}.hex
	COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${EXECUTABLE}>
	${EXECUTABLE}.bin
	)