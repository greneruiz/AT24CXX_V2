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
# set( RTOS_TYPE FreeRTOS )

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
set( CORE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/core_stm32 )

# Drivers: Device drivers
set( DEVICE_DRIVERS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/device_drivers )

# Hardware abstraction layer
set( G_HAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/g_hal )

# # Operating System abstraction layer
# set( G_OSAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/g_osal )

# STM32 specific register-level drivers
set( STM32_DRIVERS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/stm32_drivers )

# # FreeRTOS drivers
# set( FREERTOS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS )
# set( FREERTOS_PORT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/portable/GCC/ARM_CM4F )


#===============================================#
#				Source File List
#===============================================#

add_executable(${EXECUTABLE}
	# Core STM32F4:
	${CORE_DIR}/syscalls.c

	# STM32 Drivers:
	${STM32_DRIVERS_DIR}/stm32_i2c.c
	${STM32_DRIVERS_DIR}/stm32_dma.c
	${STM32_DRIVERS_DIR}/stm32f401xc_startup.c

	# G_HAL:
	${G_HAL_DIR}/g_hal_dma.c
	${G_HAL_DIR}/g_hal_i2c.c
	${G_HAL_DIR}/g_hal_int.c

	# #G_OSAL:
	# ${G_OSAL_DIR}/g_osal_task.c
	# ${G_OSAL_DIR}/g_osal_semaphore.c
	# ${G_OSAL_DIR}/g_osal_queue.c

	# Device Driver: EEPROM
	${DEVICE_DRIVERS_DIR}/at24cxx.c

#	# Device Driver: SSH1106
#	${DEVICE_DRIVERS_DIR}/SSH1106/

	# # FreeRTOS:
	# ${FREERTOS_PORT_DIR}/port.c
	# ${FREERTOS_DIR}/event_groups.c
	# ${FREERTOS_DIR}/heap_4.c
	# ${FREERTOS_DIR}/list.c
	# ${FREERTOS_DIR}/queue.c
	# ${FREERTOS_DIR}/stream_buffer.c
	# ${FREERTOS_DIR}/tasks.c
	# ${FREERTOS_DIR}/timers.c

	# Main project source:
	${PROJECT_DIR}/eeprom_demo.c
)

# file( GLOB_RECURSE DRIVER_SOURCES FOLLOW_SYMLINKS
# 	${CORE_DIR}/*.c
# 	${DEVICE_DRIVERS_DIR}/*.c
# 	${G_HAL_DIR}/*.c
# 	${STM32_DRIVERS_DIR}/*.c
# 	${PROJECT_DIR}/*.c
# )

# # Add object files (from .c) to executable
# add_executable(
# 	${EXECUTABLE}
# 	${DRIVER_SOURCES}
# )

# Provide compiler pre-processor definitions
target_compile_definitions( ${EXECUTABLE} PRIVATE ${MCU_TYPE} ${MCU_MODEL} MCU_CLOCK_SPEED=${MCU_CLOCK_SPEED} )

# Provide include directories
target_include_directories( ${EXECUTABLE} PRIVATE
	${PROJECT_DIR}
	${CORE_DIR}
	# ${FREERTOS_DIR}/include
	# ${FREERTOS_PORT_DIR}
	${DEVICE_DRIVERS_DIR}
#	${DEVICE_DRIVERS_DIR}/SSH1106
	${G_HAL_DIR}
	# ${G_OSAL_DIR}
	${STM32_DRIVERS_DIR}
)


# GCC extra CFlags
target_compile_options( ${EXECUTABLE} PRIVATE
	${CPU_PARAMETERS}
	${COMMON_PARAMETERS}
	-ffunction-sections
	-fdata-sections
	$<$<CONFIG:Debug>: -O0 -ggdb>
#	$<$<CONFIG:Debug>: -Og -ggdb>
	$<$<CONFIG:Release>: -Os>
)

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