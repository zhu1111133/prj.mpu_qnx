#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
	
void dump_mem(_uintptr dump_addr, size_t dump_size, char *file_path) 
{
	int fd = -1;
	int writen_len = -1;

	void *mem_mapped = NULL;
	
	mem_mapped = mmap_device_memory(0, dump_size, PROT_READ|PROT_WRITE, 0, dump_addr);
	if ( mem_mapped == MAP_FAILED ) 
	{
		perror( "mmap_device_memory for physical address failed" );
		exit( EXIT_FAILURE );
	}

	if((fd = open(file_path, O_WRONLY|O_CREAT, 0644)) < 0)
	{
		perror( "open file failed" );
		exit( EXIT_FAILURE );
	}

	if((writen_len = write(fd, mem_mapped, dump_size)) != dump_size)
	{
		perror( "write file failed" );
		close(fd);
		exit( EXIT_FAILURE );
	}

	munmap(mem_mapped, dump_size);
	close(fd);
};

int main(int argc, char *argv[]) 
{
	_uintptr dump_addr = 0;
	size_t dump_size = 0;

	if(argc != 4)
	{
		printf("Usage: %s dump_addr dump_size(MB) save_path\n", argv[0]);
		exit(-1);
	}

	dump_addr = strtoll(argv[1], NULL, 16);
	dump_size = strtoll(argv[2], NULL, 10);

	printf("dump_addr: 0x%lx, dump_size = %ld, save_path = %s\n", 
			dump_addr, dump_size, argv[3]);

	dump_mem(dump_addr, dump_size, argv[3]);

	return EXIT_SUCCESS;
}
