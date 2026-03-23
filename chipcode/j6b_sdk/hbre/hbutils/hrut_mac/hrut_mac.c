//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include "veeprom.h"

static void help(void)
{
	printf("Usage: hrut_mac [OPTIONS] <port> <Values>\n");
	printf("       <port> eth0/eth1\n");
	printf("       default select eth0 without <port>\n");
	printf("Example: \n");
	printf("       hrut_mac g <port>\n");
	printf("       hrut_mac s <port> 00:11:22:33:44:55\n");
	printf("Options:\n");
	printf("       g   get mac value\n");
	printf("       s   set mac value\n");
	printf("       c   clear mac value\n");
	printf("       h   display this help text\n");
}

static int check_mac_para(char *c, int len)
{
	int i = 0;

	for (i = 0; i < len; i++) {
		if (c[i] == ':')
			continue;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_21_13_violation:SUPPRESS], ## violation reason SYSSW_V_21.13_01
		if (!isxdigit(c[i]))
			return 1;
	}

	return 0;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
int main(int argc, char **argv)
{
	char flag[6] = { 0 };
	char log[32] = { 0 };
	char *addr = NULL;
	char *p;
	unsigned int i = 0;
	int ret;
	FILE* outfile;
        int mac_offset;
        int mac_size;
        char* mac_path = NULL;
        unsigned char num;
	if (argc < 2) {
		help();
		return -1;
	}

    if (argc > 2 && (0 == strncmp(argv[2], "eth1", strlen(argv[2])))) {
        mac_offset = VEEPROMBAK_ETH1_MACADDR_OFFSET;
        mac_size = VEEPROMBAK_ETH1_MACADDR_SIZE;
        mac_path = "/tmp/ip_mac_eth1";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth0", strlen(argv[2])))) {
        mac_offset = VEEPROMBAK_ETH0_MACADDR_OFFSET;
        mac_size = VEEPROMBAK_ETH0_MACADDR_SIZE;
        mac_path = "/tmp/ip_mac_eth0";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth2", strlen(argv[2])))) {
        mac_offset = VEEPROMBAK_ETH2_MACADDR_OFFSET;
        mac_size = VEEPROMBAK_ETH2_MACADDR_SIZE;
        mac_path = "/tmp/ip_mac_eth2";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth3", strlen(argv[2])))) {
        mac_offset = VEEPROMBAK_ETH3_MACADDR_OFFSET;
        mac_size = VEEPROMBAK_ETH3_MACADDR_SIZE;
        mac_path = "/tmp/ip_mac_eth3";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth4", strlen(argv[2])))) {
        mac_offset = VEEPROMBAK_ETH4_MACADDR_OFFSET;
        mac_size = VEEPROMBAK_ETH4_MACADDR_SIZE;
        mac_path = "/tmp/ip_mac_eth4";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth5", strlen(argv[2])))) {
        mac_offset = VEEPROMBAK_ETH5_MACADDR_OFFSET;
        mac_size = VEEPROMBAK_ETH5_MACADDR_SIZE;
        mac_path = "/tmp/ip_mac_eth5";
		num = 3;
    } else {
        mac_offset = VEEPROMBAK_ETH0_MACADDR_OFFSET;
        mac_size = VEEPROMBAK_ETH0_MACADDR_SIZE;
        mac_path = "/tmp/ip_mac_eth0";
		num = 2;
    }

    set_partition_sel("veeprombak");
	if (veeprom_init() < 0) {
		printf("veeprom_init error\n");
		return -1;
	}

	switch(argv[1][0]) {
	case 'g':
        ret = veeprom_read(mac_offset, &flag[0], mac_size);
		if (ret < 0) {
			printf("veeprom_read ret = %d\n", ret);
			veeprom_exit();
			return -1;
		}

		snprintf(log, sizeof(log), "%02x:%02x:%02x:%02x:%02x:%02x", flag[0], flag[1],
			flag[2], flag[3], flag[4], flag[5]);
		printf("%s\n", log);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if(flag[0] == 0 && flag[1] == 0 && flag[2] == 0 && flag[3] == 0 && flag[4] == 0 && flag[5] == 0 ) {
			veeprom_exit();
			return -1;
		}

		outfile = fopen(mac_path, "wt");
		if(NULL != outfile) {
			fprintf(outfile, "%s \n", log);
			fclose(outfile);
		}
		break;
	case 's':
		if (argc < 3) {
			help();
            veeprom_exit();
			return -1;
		}
		addr = argv[num];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS] ## violation reason SYSSW_V_4.14_01
		if (check_mac_para(addr, strlen(addr))) {
			printf("Error: invalid MAC value %s !\n", addr);
			help();
            veeprom_exit();
			return -1;
		}

		p = strtok(addr, ":");
		while (p != NULL) {
			if (i == (unsigned int)6) {
				printf("Error: invalid MAC value %s !\n", addr);
				help();
                veeprom_exit();
				return -1;
			}
			//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
			//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			flag[i++] = (char)strtol(p, NULL, 16);
			p = strtok(NULL, ":");
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (flag[0] == 0 && flag[1] == 0 && flag[2] == 0 && flag[3] == 0 && flag[4] == 0 && flag[5] == 0) {
			printf("ERR: invalid MAC, do not save MAC address from user!!\n");
            veeprom_exit();
			return -1;
		}
        ret = veeprom_write(mac_offset, &flag[0], mac_size);
		if (ret < 0) {
			printf("veeprom_write ret = %d\n", ret);
			veeprom_exit();
			return -1;
		}
		break;
	case 'c':
        ret = veeprom_write(mac_offset, &flag[0], mac_size);
		if (ret < 0) {
			printf("veeprom_write ret = %d\n", ret);
			veeprom_exit();
			return -1;
		}
		break;
	case 'h':
		help();
		break;
	default:
		help();
		break;
	}

    veeprom_exit();
    return 0;
}
