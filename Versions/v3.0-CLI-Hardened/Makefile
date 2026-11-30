all: ioana-sec.iso

boot.o: boot.s
	nasm -f elf32 boot.s -o boot.o

kernel.o: kernel.c
	gcc -m32 -ffreestanding -O2 -c kernel.c -o kernel.o

ioana.bin: boot.o kernel.o link.ld
	ld -m elf_i386 -T link.ld -o ioana.bin boot.o kernel.o

ioana-sec.iso: ioana.bin
	sed -i "s/v1.0/v3.0/g" iso/boot/grub/grub.cfg 2>/dev/null || true
	mkdir -p iso/boot/grub
	cp ioana.bin iso/boot/ioana.bin
	echo 'set timeout=3' > iso/boot/grub/grub.cfg
	echo 'set default=0' >> iso/boot/grub/grub.cfg
	echo 'menuentry "Ioana OS v1.0 - Defensive Security (CEO: Julyano Don)" {' >> iso/boot/grub/grub.cfg
	echo '    multiboot /boot/ioana.bin' >> iso/boot/grub/grub.cfg
	echo '    boot' >> iso/boot/grub/grub.cfg
	echo '}' >> iso/boot/grub/grub.cfg
	grub-mkrescue -o ioana-sec.iso iso

run: ioana-sec.iso
	qemu-system-i386 -cdrom ioana-sec.iso

clean:
	rm -rf *.o *.bin *.iso iso
