cmake_minimum_required(VERSION 3.10)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(Miku_Light
    LANGUAGES C)

set(CMAKE_C_FLAGS ${AVR_C_FLAGS})

add_executable(${PROJECT_NAME}.elf
    main.c
    PWM_and_timer_setup.c
    button.c
    )

set(PROJECT_EXECUTABLE "${PROJECT_NAME}.elf")

target_include_directories(${PROJECT_EXECUTABLE} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../inc"
    )

add_custom_command(TARGET ${PROJECT_EXECUTABLE} POST_BUILD
    COMMAND ${AVR_OBJCOPY} -O ihex -R .eeprom $<TARGET_FILE:${PROJECT_EXECUTABLE}> ${PROJECT_NAME}.hex
    )

add_custom_target(upload
    COMMAND "${UPLOAD} -c arduino_as_isp -p ${AVR_MCU} -U flash:w:${CMAKE_CURRENT_BINARY_DIR}/Miku_Light.hex:i"
    DEPENDS ${PROJECT_EXECUTABLE}
    COMMENT "Uploading Miku_Light.hex to ATTiny85"
    VERBATIM
    )