#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/mman.h>

void show_usage()
{
	fprintf(stderr,"devmem ADDRESS [WIDTH [VALUE]]\n");
	return;
}

int main (int argc, char *argv[])
{
	off_t target;
	unsigned page_size,mapped_size, offset_in_page;
	void *map_base, *virt_addr;
	uint32_t writeval;
	uint32_t loop_delay;

	if (!argv[1])
	{
		show_usage();
		return 0;
	}

	target = strtoull(argv[1], NULL, 0); /* allows hex, oct etc */
	page_size = mapped_size = 0x1000; //map 4K
	offset_in_page = (unsigned)target & (page_size - 1);

	map_base = (uint32_t*)mmap_device_memory(NULL, mapped_size, PROT_READ|PROT_WRITE|PROT_NOCACHE, 0, target & ~(off_t)(page_size - 1));
	if ( map_base == MAP_FAILED) {
		printf("map failed\n");
        	return -1;
	}

	virt_addr = (char*)map_base + offset_in_page;
	if (!argv[2])
	{
		//read
		printf("0x%lx=0x%x",target,*(volatile uint32_t*)virt_addr);
	}
	else
	{
		writeval = strtoull(argv[2], NULL, 0);
		*(volatile uint32_t*)virt_addr = writeval;

		/* Add loop avoid syscall to kernel.
		 * There is maybe a SError when write a invalid address.
		 * If cpu running in El1 when SError exception coming, kernel will panic.
		 * Avoid it. */
		loop_delay = 0x08000000; // abort 10ms
		while(loop_delay--) {
			__asm__ volatile("nop");
		}

		printf("Read back: 0x%lx=0x%x",target,*(volatile uint32_t*)virt_addr);
	}

	munmap_device_memory(map_base,mapped_size);

	return 0;
}
