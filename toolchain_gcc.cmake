# Generic System for ARM
set( CMAKE_SYSTEM_NAME Generic )
set( CMAKE_SYSTEM_PROCESSOR arm )

# GCC C compiler
set( TOOLCHAIN_PREFIX arm-none-eabi-)
set( CMAKE_C_COMPILER ${TOOLCHAIN_PREFIX}gcc )

# Print message to know we arrived here...
message( STATUS "${CMMAKE_CURRENT_LIST_FILE} is being read..." )

# Define assembly language compiler
set( CMAKE_ASM_COMPILER ${CMAKE_C_COMPILER} )

# Variable for GCC objcopy.exe
set( CMAKE_OBJCOPY ${TOOLCHAIN_PREFIX}objcopy )

# Variable for GCC size.exe
set( CMAKE_SIZE ${TOOLCHAIN_PREFIX}size )

# Provide suffixes for executables
set(CMAKE_EXECUTABLE_SUFFIX_ASM ".elf")
set(CMAKE_EXECUTABLE_SUFFIX_C ".elf")

# Prevent CMake from executing test compilations
set( CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY )