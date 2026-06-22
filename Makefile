CC = gcc
CFLAGS = -std=gnu99 -ffreestanding -O2 -Wall -Wextra -m32
LDFLAGS = -ffreestanding -O2 -nostdlib -m32

KERNEL_BIN = my_microkernel.bin
ISO_NAME = my_microkernel.iso
ISO_DIR = iso

OBJS = src/boot.o src/isr.o src/irq.o src/idt.o src/memory.o src/paging.o src/heap.o src/pic.o src/pit.o src/kernel.o

.PHONY: all iso run clean

all: $(KERNEL_BIN)

src/boot.o: src/boot.asm
	nasm -f elf32 src/boot.asm -o src/boot.o

src/isr.o: src/isr.asm
	nasm -f elf32 src/isr.asm -o src/isr.o

src/irq.o: src/irq.asm
	nasm -f elf32 src/irq.asm -o src/irq.o

src/idt.o: src/idt.c src/idt.h
	$(CC) $(CFLAGS) -c src/idt.c -o src/idt.o

src/memory.o: src/memory.c src/memory.h
	$(CC) $(CFLAGS) -c src/memory.c -o src/memory.o

src/paging.o: src/paging.c src/paging.h
	$(CC) $(CFLAGS) -c src/paging.c -o src/paging.o

src/heap.o: src/heap.c src/heap.h src/memory.h src/paging.h
	$(CC) $(CFLAGS) -c src/heap.c -o src/heap.o

src/pic.o: src/pic.c src/pic.h src/port.h
	$(CC) $(CFLAGS) -c src/pic.c -o src/pic.o

src/pit.o: src/pit.c src/pit.h src/port.h
	$(CC) $(CFLAGS) -c src/pit.c -o src/pit.o

src/kernel.o: src/kernel.c src/heap.h src/idt.h src/irq.h src/memory.h src/paging.h src/pic.h src/pit.h
	$(CC) $(CFLAGS) -c src/kernel.c -o src/kernel.o

$(KERNEL_BIN): $(OBJS)
	$(CC) $(LDFLAGS) -T src/linker.ld -o $(KERNEL_BIN) $(OBJS)

iso: $(KERNEL_BIN)
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL_BIN) $(ISO_DIR)/boot/$(KERNEL_BIN)
	grub-mkrescue -o $(ISO_NAME) $(ISO_DIR)

run: iso
	qemu-system-i386 -cdrom $(ISO_NAME)

clean:
	rm -f src/*.o $(KERNEL_BIN) $(ISO_NAME) $(ISO_DIR)/boot/$(KERNEL_BIN)
