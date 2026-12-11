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
    COMMAND ${UPLOAD} -c arduino_as_isp -p ${AVR_MCU} -P ${COM_PORT} -U flash:w:${PROJECT_NAME}.hex:i
    DEPENDS ${PROJECT_EXECUTABLE}
    COMMENT "Uploading Miku_Light.hex to ATTiny85"
    VERBATIM
    )

add_custom_target(disassemble
    COMMAND ${AVR_OBJDUMP} -d $<TARGET_FILE:${PROJECT_EXECUTABLE}>
    DEPENDS ${PROJECT_EXECUTABLE}
    COMMENT "Disassembling Miku_Light.hex..."
    VERBATIM
    )