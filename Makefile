CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
			-nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T source/link.ld -melf_i386
AS = nasm
ASFLAGS = -f elf

TEMP  = temp
KODIR = iso/boot
ISOODIR = iso
OBJECTS = $(TEMP)/loader.o $(TEMP)/keyboard.o \
			$(TEMP)/interrupts.o  $(TEMP)/IO.o \
			$(TEMP)/Interrupts.o $(TEMP)/framebuffer.o \
			$(TEMP)/terminal.o $(TEMP)/filesystem.o  \
			$(TEMP)/kernelMain.o $(TEMP)/input.o

all : clean setup run_tpi 

run_normal: $(ISOODIR)/os.iso
	qemu-system-i386 -nographic -boot d -cdrom $< -m 32 -d cpu -D logQ.txt
run_tpi: $(ISOODIR)/os.iso
	qemu-system-i386 -display curses -monitor telnet::45455,server,nowait -boot d -cdrom $< -m 32 -d int -D logQ.txt 
	
$(ISOODIR)/os.iso: $(KODIR)/kernel.elf
	genisoimage -R                              \
				-b boot/grub/stage2_eltorito    \
				-no-emul-boot                   \
				-boot-load-size 4               \
				-A os                           \
				-input-charset utf8             \
				-quiet                          \
				-boot-info-table                \
				-o $@                           \
				iso

$(KODIR)/kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o $@

$(TEMP)/%.o: drivers/c/%.c
	$(CC) $(CFLAGS)  $< -o $@

$(TEMP)/%.o: drivers/asm/%.asm
	$(AS) $(ASFLAGS) $< -o $@
	
$(TEMP)/loader.o:
	$(AS) $(ASFLAGS) source/loader.asm -o $@

clean:
	rm -rf temp
	rm -f $(ISOODIR)/os.iso 
	rm -f $(KODIR)/kernel.elf

setup:
	mkdir temp
