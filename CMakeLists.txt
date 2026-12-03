cmake_minimum_required(VERSION 3.10)

project(Miku_Light
    LANGUAGES C)

add_executable(PROJECT_NAME 
    main.c
    timer_setup.c
    )

set(PROJECT_EXECUTABLE ${PROJECT_NAME}.hex)

target_include_directories(PROJECT_NAME PRIVATE
    "./inc"
    "C:/Users/lauka/Documents/Microcontroller_files/.dev_tools/avr8-gnu-toolchain-win32_x86_64/avr/include"
    )

add_custom_command(TARGET PROJECT_EXECUTABLE POST_BUILD
    COMMAND "${OBJCOPY} -O ihex -R .eeprom PROJECT_NAME ${CMAKE_CURRENT_BINARY_DIR}/Miku_Light.hex"
    COMMENT "Uploading Miku_Light.hex to ATTiny85"
    VERBATIM)

add_custom_target(upload
    COMMAND "${UPLOAD} -c arduino_as_isp -p t85 -U flash:w:${CMAKE_CURRENT_BINARY_DIR}/Miku_Light.hex:i"
    DEPENDS PROJECT_EXECUTABLE
    COMMENT "Uploading Miku_Light.hex to ATTiny85"
    VERBATIM)