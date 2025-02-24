#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "md5.h"

int main(int argc, char *argv[])
{
	uint8_t *result;

	FILE *fp;
	char *file_name = argv[1];

	if (argc > 2) {
		printf("leave, World! \n");
		exit(1);
	}

	fp = fopen(file_name, "r");
	printf("open %s sucess for md5sum\n", file_name);
	if (fp == NULL) {
		printf("can not open %s", file_name);
		exit(1);
	}
	result = md5File(fp);
	print_hash(result);

	free(result);
}
