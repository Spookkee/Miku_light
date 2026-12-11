.PHONY: all build clean upload

all: build

build:
	@echo "Building project..."
	@cmake -B build -S src -G Ninja -DCMAKE_TOOLCHAIN_FILE=toolchain.cmake -DCMAKE_C_COMPILER=avr-gcc
	
clean:
	@echo "Cleaning build directory..."
	@rmdir /s /q build
	@mkdir build

compile:
	@echo "Compiling and uploading firmware..."
	@cmake --build build --target upload

disassemble:
	@echo "Compiling and disassembling firmware..."
	@cmake --build build --target disassemble