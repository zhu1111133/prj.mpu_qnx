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

#include "veeprom.h"

static void help(void)
{
	printf("Usage: hrut_ipfull [OPTIONS] <port> <ip> <mask> <gate>\n");
	printf("       <port> eth0/eth1\n");
	printf("       default select eth0 without <port>\n");
	printf("Example: \n");
	printf("       hrut_ipfull g <port>\n");
	printf("       hrut_ipfull s <port> IP(x.x.x.x) MASK(y.y.y.y) GATEWAY(z.z.z.z)\n");
	printf("       hrut_ipfull c <port>\n");
	printf("Options:\n");
	printf("       g   get ipfull value\n");
	printf("       s   set ipfull value\n");
	printf("       c   clear ipfull value\n");
	printf("       h   display this help text\n");
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int main(int argc, char **argv)
{
    char flag[4] = {0};
    char log_ip[17];
    char log_mask[17];
    char log_gate[17];
    int ret;
    FILE* outfile;
	char *addr;
	char *p;
	unsigned int i;
    int ip_offset, mask_offset, gate_offset;
    int ip_size, mask_size, gate_size;
	unsigned char num;
    char* ip_path = NULL;
    char* mask_path = NULL;
    char* gate_path = NULL;

    if(argc < 2) {
		help();
        return -1;
    }
    if (argc > 2 && (0 == strncmp(argv[2], "eth1", strlen(argv[2])))) {
        ip_offset = VEEPROMBAK_ETH1_IPADDR_OFFSET;
        mask_offset = VEEPROMBAK_ETH1_IPMASK_OFFSET;
        gate_offset = VEEPROMBAK_ETH1_IPGATE_OFFSET;
        ip_size = VEEPROMBAK_ETH1_IPADDR_SIZE;
        mask_size = VEEPROMBAK_ETH1_IPMASK_SIZE;
        gate_size = VEEPROMBAK_ETH1_IPGATE_SIZE;
        ip_path = "/tmp/ip_ip_eth1";
        mask_path = "/tmp/ip_mask_eth1";
        gate_path = "/tmp/ip_gw_eth1";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth0", strlen(argv[2])))) {
        ip_offset = VEEPROMBAK_ETH0_IPADDR_OFFSET;
        mask_offset = VEEPROMBAK_ETH0_IPMASK_OFFSET;
        mask_offset = VEEPROMBAK_ETH0_IPMASK_OFFSET;
        gate_offset = VEEPROMBAK_ETH0_IPGATE_OFFSET;
        ip_size = VEEPROMBAK_ETH0_IPADDR_SIZE;
        mask_size = VEEPROMBAK_ETH0_IPMASK_SIZE;
        gate_size = VEEPROMBAK_ETH0_IPGATE_SIZE;
        ip_path = "/tmp/ip_ip_eth0";
        mask_path = "/tmp/ip_mask_eth0";
        gate_path = "/tmp/ip_gw_eth0";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth2", strlen(argv[2])))) {
        ip_offset = VEEPROMBAK_ETH2_IPADDR_OFFSET;
        mask_offset = VEEPROMBAK_ETH2_IPMASK_OFFSET;
        mask_offset = VEEPROMBAK_ETH2_IPMASK_OFFSET;
        gate_offset = VEEPROMBAK_ETH2_IPGATE_OFFSET;
        ip_size = VEEPROMBAK_ETH2_IPADDR_SIZE;
        mask_size = VEEPROMBAK_ETH2_IPMASK_SIZE;
        gate_size = VEEPROMBAK_ETH2_IPGATE_SIZE;
        ip_path = "/tmp/ip_ip_eth2";
        mask_path = "/tmp/ip_mask_eth2";
        gate_path = "/tmp/ip_gw_eth2";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth3", strlen(argv[2])))) {
        ip_offset = VEEPROMBAK_ETH3_IPADDR_OFFSET;
        mask_offset = VEEPROMBAK_ETH3_IPMASK_OFFSET;
        mask_offset = VEEPROMBAK_ETH3_IPMASK_OFFSET;
        gate_offset = VEEPROMBAK_ETH3_IPGATE_OFFSET;
        ip_size = VEEPROMBAK_ETH3_IPADDR_SIZE;
        mask_size = VEEPROMBAK_ETH3_IPMASK_SIZE;
        gate_size = VEEPROMBAK_ETH3_IPGATE_SIZE;
        ip_path = "/tmp/ip_ip_eth3";
        mask_path = "/tmp/ip_mask_eth3";
        gate_path = "/tmp/ip_gw_eth3";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth4", strlen(argv[2])))) {
        ip_offset = VEEPROMBAK_ETH4_IPADDR_OFFSET;
        mask_offset = VEEPROMBAK_ETH4_IPMASK_OFFSET;
        mask_offset = VEEPROMBAK_ETH4_IPMASK_OFFSET;
        gate_offset = VEEPROMBAK_ETH4_IPGATE_OFFSET;
        ip_size = VEEPROMBAK_ETH4_IPADDR_SIZE;
        mask_size = VEEPROMBAK_ETH4_IPMASK_SIZE;
        gate_size = VEEPROMBAK_ETH4_IPGATE_SIZE;
        ip_path = "/tmp/ip_ip_eth4";
        mask_path = "/tmp/ip_mask_eth4";
        gate_path = "/tmp/ip_gw_eth4";
		num = 3;
    } else if (argc > 2 && (0 == strncmp(argv[2], "eth5", strlen(argv[2])))) {
        ip_offset = VEEPROMBAK_ETH5_IPADDR_OFFSET;
        mask_offset = VEEPROMBAK_ETH5_IPMASK_OFFSET;
        mask_offset = VEEPROMBAK_ETH5_IPMASK_OFFSET;
        gate_offset = VEEPROMBAK_ETH5_IPGATE_OFFSET;
        ip_size = VEEPROMBAK_ETH5_IPADDR_SIZE;
        mask_size = VEEPROMBAK_ETH5_IPMASK_SIZE;
        gate_size = VEEPROMBAK_ETH5_IPGATE_SIZE;
        ip_path = "/tmp/ip_ip_eth5";
        mask_path = "/tmp/ip_mask_eth5";
        gate_path = "/tmp/ip_gw_eth5";
		num = 3;
    } else {
        ip_offset = VEEPROMBAK_ETH0_IPADDR_OFFSET;
        mask_offset = VEEPROMBAK_ETH0_IPMASK_OFFSET;
        gate_offset = VEEPROMBAK_ETH0_IPGATE_OFFSET;
        ip_size = VEEPROMBAK_ETH0_IPADDR_SIZE;
        mask_size = VEEPROMBAK_ETH0_IPMASK_SIZE;
        gate_size = VEEPROMBAK_ETH0_IPGATE_SIZE;
        ip_path = "/tmp/ip_ip_eth0";
        mask_path = "/tmp/ip_mask_eth0";
        gate_path = "/tmp/ip_gw_eth0";
		num = 2;
    }
    set_partition_sel("veeprombak");
    if (veeprom_init() < 0) {
        printf("veeprom_init error\n");
        return -1;
    }

    switch(argv[1][0]) {
        case 'g':
	    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            ret = veeprom_read(ip_offset, &flag[0], ip_size);
            if (ret < 0) {
                printf("veeprom_read ret = %d\n", ret);
                veeprom_exit();
                return -1;
            }

            sprintf(log_ip, "%d.%d.%d.%d",flag[0], flag[1], flag[2], flag[3]);
            printf("ip=%s\n", log_ip);

            if (flag[0] == (char)0) {
                printf("INFO: ip not set, drop IP value from eeprom\n");
                veeprom_exit();
                return -1;
            }
            outfile = fopen(ip_path, "wt");
            if (NULL != outfile) {
	        fprintf(outfile, "%s", log_ip);
	        fclose(outfile);
	    }
	    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            ret = veeprom_read(mask_offset, &flag[0], mask_size);
            if (ret < 0) {
                printf("veeprom_read ret = %d\n", ret);
                veeprom_exit();
                return -1;
            }

            sprintf(log_mask, "%d.%d.%d.%d",flag[0], flag[1], flag[2], flag[3]);
            printf("mask=%s\n", log_mask);
            if (flag[0] == (char)0) {
                printf("INFO: mask not set, drop MASK value from eeprom\n");
                veeprom_exit();
                return -1;
            }
            outfile = fopen(mask_path, "wt");
            if (NULL != outfile) {
                fprintf(outfile, "%s", log_mask);
	        fclose(outfile);
            }
	    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            ret = veeprom_read(gate_offset, &flag[0], gate_size);
            if (ret < 0) {
                printf("veeprom_read ret = %d\n", ret);
                veeprom_exit();
                return -1;
            }

            sprintf(log_gate, "%d.%d.%d.%d",flag[0], flag[1], flag[2], flag[3]);
            printf("gw=%s\n", log_gate);
            if (flag[0] == (char)0) {
                printf("INFO: gateway not set, drop gateway value from eeprom\n");
                veeprom_exit();
                return -1;
            }
            outfile = fopen(gate_path, "wt");
            if (NULL != outfile) {
                fprintf(outfile, "%s", log_gate);
	        fclose(outfile);
            }

            break;
        case 's':
            if (argc < 5) {
            	help();
                veeprom_exit();
                return -1;
            }
            addr = argv[num];
            i = 0;
            p = strtok(addr, ".");
            while (p != NULL) {
                if (i == (unsigned int)4) {
                    veeprom_exit();
                    return -1;
                }
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
                flag[i++] = (char)atoi(p);
                p = strtok(NULL, ".");
            }

            if (flag[0] == (char)0) {
                printf("ERR: invalid ip, do not save IP value from user input!!\n");
                veeprom_exit();
                return -1;
            }
	    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            ret = veeprom_write(ip_offset, &flag[0], ip_size);
            if (ret < 0) {
                printf("veeprom_write ret = %d\n", ret);
                veeprom_exit();
                return -1;
            }
            addr = argv[num + 1U];
            i = 0;
            p = strtok(addr, ".");
            while (p != NULL) {
                if (i == (unsigned int)4) {
                    veeprom_exit();
                    return -1;
                }
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
                flag[i++] = (char)atoi(p);
                p = strtok(NULL, ".");
            }
            if (flag[0] == (char)0) {
                printf("ERR: invalid mask, do not save MASK value from user input!!\n");
                veeprom_exit();
                return -1;
            }
	    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            ret = veeprom_write(mask_offset, &flag[0], mask_size);
            if (ret < 0) {
                printf("veeprom_write ret = %d\n", ret);
                veeprom_exit();
                return -1;
            }
            addr = argv[num + 2U];
            i = 0;
            p = strtok(addr, ".");
            while (p != NULL) {
                if (i == (unsigned int)4) {
                    veeprom_exit();
                    return -1;
                }
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
                flag[i++] = (char)atoi(p);
                p = strtok(NULL, ".");
            }
            if (flag[0] == (char)0) {
                printf("ERR: invalid gw, do not save GATEWAY value from user input!!\n");
                veeprom_exit();
                return -1;
            }
	    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            ret = veeprom_write(gate_offset, &flag[0], gate_size);
            if (ret < 0) {
                printf("veeprom_write ret = %d\n", ret);
                veeprom_exit();
                return -1;
            }

            break;
        case 'c':
            memset(&flag[0], 0, 4);
	    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            ret = veeprom_write(ip_offset, &flag[0], ip_size);
            if (ret < 0) {
                printf("clear ip_ip failed.\n");
            }
	    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            ret = veeprom_write(mask_offset, &flag[0], mask_size);
            if (ret < 0) {
                printf("clear ip_mask failed.\n");
            }
	    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            ret = veeprom_write(gate_offset, &flag[0], gate_size);
            if (ret < 0) {
                printf("clear ip_gateway failed.\n");
            }
            printf("clear all ip related setting.\n");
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
