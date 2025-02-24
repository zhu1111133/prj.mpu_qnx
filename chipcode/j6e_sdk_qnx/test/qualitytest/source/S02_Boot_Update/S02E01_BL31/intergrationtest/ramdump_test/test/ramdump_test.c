/*
 * ramdump_test.c --- get crash ramdump from bl31 by ramdump
 *
 * Copyright (C) 2021, Schspa, all rights reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <stdbool.h>
#include <errno.h>

#define RAMDUMP_HELPER_PATH "/dev/ramdump_helper"
#define PLAT_MAX_CORES_PER_CLUSTER	(4)
#define PLAT_MAX_PE_PER_CPU		(1)
#define PLAT_CLUSTER_COUNT		(4)
#define PLATFORM_CORE_COUNT		(PLAT_CLUSTER_COUNT * PLAT_MAX_CORES_PER_CLUSTER)
#define PLAT_CORE_CONTEXT_SIZE 552

static struct {
	const char *name;
	uint32_t offset;
} core_regs[] = {
	{ "X0" ,            0		},
	{ "X1" ,            1		},
	{ "X2" ,            2		},
	{ "X3" ,            3		},
	{ "X4" ,            4		},
	{ "X5" ,            5		},
	{ "X6" ,            6		},
	{ "X7" ,            7		},
	{ "X8" ,            8		},
	{ "X9" ,            9		},
	{ "X10",            10		},
	{ "X11",            11		},
	{ "X12",            12		},
	{ "X13",            13		},
	{ "X14",            14		},
	{ "X15",            15		},
	{ "X16",            16		},
	{ "X17",            17		},
	{ "X18",            18		},
	{ "X19",            19		},
	{ "X20",            20		},
	{ "X21",            21		},
	{ "X22",            22		},
	{ "X23",            23		},
	{ "X24",            24		},
	{ "X25",            25		},
	{ "X26",            26		},
	{ "X27",            27		},
	{ "X28",            28		},
	{ "X29",            29		},
	{ "X30",            0		},
	{ "X31",            0	},
	{ "SCR_EL3",        0		},
	{ "ESR_EL3",        0 		},
	{ "RUNTIME_SP",     0 	},
	{ "RUNTIME_SP",     0 	},
	{ "SPSR_EL3",       0 		},
	{ "ELR_EL3",        0 		},
	{ "PWRC_EL0",       0 		},
	{ "SPSR_EL1",       0		},
	{ "ELR_EL1",        0		},
	{ "SCTLR_EL1",      0		},
	{ "ACTLR_EL1",      0		},
	{ "CPACR_EL1",      0		},
	{ "CSSELR_EL1",     0		},
	{ "SP_EL1",         0		},
	{ "ESR_EL1",        0		},
	{ "TTBR0_EL1",      0		},
	{ "TTBR1_EL1",      0		},
	{ "MAIR_EL1",       0		},
	{ "AMAIR_EL1",      0		},
	{ "TCR_EL1",        0		},
	{ "TPIDR_EL1",      0		},
	{ "TPIDR_EL0",      0		},
	{ "TPIDRRO_EL0",    0	},
	{ "PAR_EL1",        0		},
	{ "FAR_EL1",        0		},
	{ "AFSR0_EL1",      0		},
	{ "AFSR1_EL1",      0		},
	{ "CONTEXTIDR_EL1", 0	},
	{ "VBAR_EL1",       0		},
};
/**
 * xtou64
 * Take a hex string and convert it to a 64bit number (max 16 hex digits).
 * The string must only contain digits and valid hex characters.
 */
uint64_t xtou64(const char *str)
{
	uint64_t res = 0;
	char c;

	while ((c = *str++)) {
		char v = (c & 0xF) + (c >> 6) | ((c >> 3) & 0x8);
		res = (res << 4) | (uint64_t) v;
	}

	return res;
}

int main (int argc, char **argv)
{
	char *ramdump_helper_path = RAMDUMP_HELPER_PATH;
	int c;
	FILE *ramdump_f;
	size_t count;
	uint64_t res[PLATFORM_CORE_COUNT * PLAT_CORE_CONTEXT_SIZE] = { 0 };
	int ret = 0;
	size_t index;
	size_t ctx_index = 61;

	ramdump_f = fopen(ramdump_helper_path, "r");
	if (!ramdump_f) {
		perror(ramdump_helper_path);
		return errno;
	}

	// count = fwrite(cmd, sizeof(cmd), 1, ramdump_f);
	// if (count < 1) {
	// 	fprintf(stderr, "Faile to write command\n");
	// 	fclose(ramdump_f);
	// 	ret = -EIO;
	// 	goto out;
	// }

	count = fread(res, sizeof(res), 1, ramdump_f);
	if (count < 1) {
		fprintf(stderr, "Failed to read result\n");
		ret = -EIO;
		goto out;
	}
	fprintf(stdout, "Res:");
	for (index = 0; index < sizeof(res) / sizeof(res[0]); index++) {
		if ((index+67) % 69 == 0) {
			ctx_index = 0;
			fprintf(stdout, "CPU %ld\n", (index+67) / 69 - 1);
		}
		if(ctx_index < 61) {
			fprintf(stdout, "%s:  %lx\n", core_regs[ctx_index++].name, res[index]);
		} else {
			fprintf(stdout, "%lx\n", res[index]);
		}
	}
	fprintf(stdout, "\n");

out:
	fclose(ramdump_f);

	return ret;
}
