# Set the target system to Generic for embedded/bare-metal
set(CMAKE_SYSTEM_NAME Generic)

# # Specify the cross-compilers
# set(CMAKE_C_COMPILER avr-gcc)

# Find the other AVR tools
find_program(AVR_OBJCOPY avr-objcopy)
find_program(AVR_SIZE avr-size)
find_program(AVR_OBJDUMP avr-objdump)
find_program(UPLOAD avrdude)

# Define your chip and clock speed
set(AVR_MCU "attiny85")
set(AVR_F_CPU "1000000UL")

set(COM_PORT COM6)

set(AVR_C_FLAGS "-Os -mmcu=${AVR_MCU} -DF_CPU=${AVR_F_CPU} -Wall")

# Prevent CMake from trying to link a test executable during configure
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)