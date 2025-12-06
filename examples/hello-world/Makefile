# Toolchain
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
AS = $(PREFIX)as
LD = $(PREFIX)ld
OBJCOPY = $(PREFIX)objcopy

# Flags
CFLAGS = -mcpu=cortex-a9 -nostdlib -g -O0
ASFLAGS = -mcpu=cortex-a9 -g

# Target
TARGET = hello.bin

# Source files
OBJS = startup.o main.o

all: $(TARGET)

# Assemble startup code
startup.o: startup.s
	$(AS) $(ASFLAGS) startup.s -o startup.o

# Compile C code
main.o: main.c
	$(CC) $(CFLAGS) -c main.c -o main.o

# Link
hello.elf: $(OBJS) linker.ld
	$(LD) -T linker.ld $(OBJS) -o hello.elf

# Extract binary
$(TARGET): hello.elf
	$(OBJCOPY) -O binary hello.elf hello.bin

# Run in QEMU
run: $(TARGET)
	qemu-system-arm -M vexpress-a9 -m 32M -nographic -kernel hello.bin

# Debug in QEMU
debug: $(TARGET)
	qemu-system-arm -M vexpress-a9 -m 32M -nographic -kernel hello.bin -s -S

# Clean
clean:
	rm -f *.o *.elf *.bin

.PHONY: all run debug clean
