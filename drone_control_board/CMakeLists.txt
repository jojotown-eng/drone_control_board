cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME drone_control_board)

# Include toolchain file
include("cmake/gcc-arm-none-eabi.cmake")

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME} LANGUAGES C CXX ASM)
message("Build type: " ${CMAKE_BUILD_TYPE})

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
if(NOT EXISTS "${CMAKE_SOURCE_DIR}/Drivers/STM32F3xx_HAL_Driver/Src/stm32f3xx_hal.c"
   OR NOT EXISTS "${CMAKE_SOURCE_DIR}/Drivers/CMSIS/Device/ST/STM32F3xx/Include/stm32f303x8.h"
   OR NOT EXISTS "${CMAKE_SOURCE_DIR}/Drivers/CMSIS/Include/core_cm4.h")
    message(FATAL_ERROR "STM32 drivers are missing. Run: cmake -P cmake/setup-drivers.cmake")
endif()
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Automatically collect application sources.
# CONFIGURE_DEPENDS makes CMake reconfigure when files are added or removed.
file(GLOB_RECURSE APPLICATION_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/Application/Src/*.c"
    "${CMAKE_SOURCE_DIR}/Application/Src/*.cpp"
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    ${APPLICATION_SOURCES}
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/Application/Include
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)

# Produce files accepted by STM32CubeProgrammer as well as the debug ELF.
add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
    COMMAND "${CMAKE_OBJCOPY}" -O ihex "$<TARGET_FILE:${CMAKE_PROJECT_NAME}>" "${CMAKE_PROJECT_NAME}.hex"
    COMMAND "${CMAKE_OBJCOPY}" -O binary "$<TARGET_FILE:${CMAKE_PROJECT_NAME}>" "${CMAKE_PROJECT_NAME}.bin"
    COMMAND "${CMAKE_SIZE}" "$<TARGET_FILE:${CMAKE_PROJECT_NAME}>"
    BYPRODUCTS "${CMAKE_PROJECT_NAME}.hex" "${CMAKE_PROJECT_NAME}.bin"
    VERBATIM
)
set_property(TARGET ${CMAKE_PROJECT_NAME} APPEND PROPERTY LINK_DEPENDS
    "${CMAKE_SOURCE_DIR}/STM32F303XX_FLASH.ld")

find_program(STM32_PROGRAMMER_CLI NAMES STM32_Programmer_CLI
    PATHS ${STM32_PROGRAMMER_HINTS})
if(STM32_PROGRAMMER_CLI)
    add_custom_target(flash
        COMMAND "${STM32_PROGRAMMER_CLI}" -c port=SWD freq=1000
            -w "$<TARGET_FILE:${CMAKE_PROJECT_NAME}>" -v -rst
        DEPENDS ${CMAKE_PROJECT_NAME}
        USES_TERMINAL VERBATIM
        COMMENT "Writing and verifying firmware via ST-LINK/SWD"
    )
else()
    message(STATUS "STM32CubeProgrammer not found: flash target disabled. Set STM32_PROGRAMMER_CLI to enable it.")
endif()
