//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <getopt.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/mman.h>
#ifdef __linux__
#include <asm/types.h>
#endif
#include <signal.h>

#include "hrut_ddr.h"

static int g_ddrmonitor_fd[DDR_MONITOR_CNT];
static monitor_data_t *g_ddr_info[DDR_MONITOR_CNT];
pthread_t g_tid[DDR_MONITOR_CNT];
pthread_t g_show_tid;
bool g_thread_exit = false;
struct timeval g_tv;

input_config_t g_in_cfg;

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Set the port info cfg from range object
 *
 * @param[in/out] port_id_range: port_range from g_port_id_range
 * @param[in/out] port_info_cfg:
 *
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated port_info_cfg: desc for sample_data_updated1
 *
 * @callgraph
 * @callergraph
 * @design
 */
void set_port_info_cfg_from_range(const uint32_t port_id_range,
			       struct ddr_perf_mon_port_info *port_info_cfg)
{
	port_info_cfg->read_low_bound = port_id_range & (0xFF);
	port_info_cfg->read_up_bound = (port_id_range >> 8) & 0xFF;
	port_info_cfg->write_low_bound = port_id_range & (0xFF);
	port_info_cfg->write_up_bound = (port_id_range >> 8) & 0xFF;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Print usage and examples.
 *
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void usage()
{
    printf("Usage: hrut_ddr [OPTION]...\n");
    printf("Show and calculate memory throughput through AXI bus in each period.\n");
    printf("\n");
    printf("Mandatory arguments to long options are mandatory for short options too.\n");

    printf("   -t, --type     The type of monitoring range.    Supported\n");
    printf("                  values for type are(case-insensitive)\n");
    printf("                  when multiple types are specified, Enclose in quotation marks \n");
    #if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
    printf("                  e.g. -t \"mcu cpu\"\n");
    #endif
    #if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
    printf("                  e.g. -t \"cpu bpu\"\n");
    #endif
    printf("                  If the types exceeds 1, a RoundRobin method is used.\n");
    printf("                       For accuracy, set as few types as possible\n");
    printf("                  e.g. In the first period the mcu data is read, second period the cpu data is read. \n");
    printf("                  The elapsed time gets averaged, and each type result in one round put into one table \n");
    printf("                     ");
    for (int idx_type = 0; idx_type < TYPE_CNT; idx_type++) {
        printf("%s  ", g_ports_name[idx_type]);
	#if (TYPE_CNT > 7)
        if ((idx_type + 1) % 8 == 0)
            printf("\n                   ");
	#endif
    }
    printf("\n");
    printf("                  cpu        only monitor the throughput of CPU master range\n");
    printf("                  bpu        only monitor the throughput of BPU master range\n");
    #if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
    printf("                  cam        only monitor the throughput of Camera master range\n");
    #endif
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
    printf("                  all        monitor the throughput of all range types (default)\n");
    printf("                  J6E/J6M Note: type 'all' contains all types, cam contains cpe cpelite");
    #endif
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
    printf("                  J6P Note: cam contains cpe, cpelite, idu. "
				"bpu id range: bpu_p0, bpu_p1(only in vm), bpu_p2(only in vm)\n");
    #endif
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
    printf("                  J6B Note: vision(contains cam and video) and mcu are measured by default by fixed port\n");
    #endif
    printf("                  rr_all     RoundRobin between all range types\n");
    printf("   -p, --period   The sample period for monitored range. (unit: us, default: 1000, range:[1000, 2000000])\n");
    printf("   -d, --device   The char device of DDR Perf Monitor.\n");
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
    printf("                  J6E: [0~5]\n");
    #endif
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
    printf("                  J6P: [0~15]\n");
    #endif
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
    printf("                  J6B: [0~1]\n");
    #endif
    printf("                    all (default). DDR sys is in interleaving mode by default,\n");
    printf("                    the DDR bandwidth is evenly distributed across each DDR performance device.\n");
    printf("   -n, --number   The sampling period times for monitored range before copying to userspace. (0~%d] default: 100\n",
           MAX_RECORD_CNT);
    printf("                  !!!When in roundrobin mode, this is forcely set to 1\n");
    printf("   -N, --over_all Overall read times. i.e. Approximately how much tables you get in commands line\n");
    printf("   -f, --filename the csv output filename\n");
    printf("   -r, --raw      Output raw data, hexadecimal format, without conversion. Decimal by default\n");
    printf("   -c, --csv      Output csv format data\n");
    printf("   -D, --dissh    Disable shell output\n");
    printf("\n");
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
    printf(DDR_PERF_INTRODUCTION);
    #endif
    printf("Example:\n");
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE
    printf("hrut_ddr -t all -p 1000 -d 0\n");
    printf("hrut_ddr -t all -p 1000 -r\n");
    printf("hrut_ddr -t cpu -p 1000\n");
    printf("hrut_ddr -t \"cpu mcu\" -p 1000 -c -f \"mon0.csv\"\n");
    printf("hrut_ddr -d \"0 1\" -p 1000\n");
    #endif
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
    printf("hrut_ddr -t cpu -p 1000 -d 0\n");
    printf("hrut_ddr -t cpu -p 1000 -r\n");
    printf("hrut_ddr -t cpu -p 1000\n");
    printf("hrut_ddr -t \"cpu mcu\" -p 1000 -c -f \"mon0.csv\"\n");
    printf("hrut_ddr -d \"0 1\" -p 1000\n");
    printf("SLC: A portion of the CPU's bandwidth is routed through the SLC cache; therefore, the CPU and SLC must be tested together.\n");
    printf("Measurement error margins: BPU <9%% (via subtraction), VDO ~0.97%%, CAM ~4%%.\n");
    #endif
    #ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
    printf("hrut_ddr -t cpu -p 1000 -d 0\n");
    printf("hrut_ddr -t cpu -p 1000 -r\n");
    printf("hrut_ddr -t cpu -p 1000\n");
    printf("hrut_ddr -t bpu -p 1000 -c -f \"mon0.csv\"\n");
    printf("hrut_ddr -d \"0\" -p 1000\n");
    #endif
}

thread_data_t g_merge_thread_data;

thread_data_t* malloc_g_merged_thread_data(void){
		g_merge_thread_data.ddr_info = malloc(MAX_RECORD_CNT * sizeof(monitor_data_t));
		if (g_merge_thread_data.ddr_info == NULL)
			return NULL;
	return &g_merge_thread_data;
}

void free_g_merged_thread_data(void){
	free(g_merge_thread_data.ddr_info);
}

thread_data_t* get_g_merged_thread_data(void){
	return &g_merge_thread_data;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Merge t_data_lists's ddr_info into t_data_lists[0].ddr_info.
 *
 * @param[in/out] t_data_lists: thread_data_t array pointer.
 * @param[in] info_grps_cnt: Number of monitor_data_t needed to be merged.
 * thread_data_t member
 *
 *
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void merge_all_ddr_monitor_perf(thread_data_t *t_data_lists,
				       					const int info_grps_cnt)
{
	int idx_sys = 0, idx_info = 0;
	monitor_data_t *ddr_info_0, *ddr_info_1;
	uint32_t *p0, *p1, *p0_end;
	thread_data_t * merged_t_data = get_g_merged_thread_data();

	memset(merged_t_data->ddr_info, 0, MAX_RECORD_CNT * sizeof(monitor_data_t));
	for (idx_sys = 0; idx_sys < DDR_MONITOR_CNT; idx_sys++) {
		if (g_in_cfg.devices_enable[idx_sys] != true)
			continue;
		ddr_info_0 = merged_t_data->ddr_info;
		ddr_info_1 = t_data_lists[idx_sys].ddr_info;
		/* add ddr_info_1 to ddr_info_0, 64 bits elapsed_us excluded */
		for (idx_info = 0; idx_info < info_grps_cnt;
		     idx_info++, ddr_info_0++, ddr_info_1++) {
			ddr_info_0->elapsed_us = ddr_info_1->elapsed_us;
			p0 = (uint32_t *)ddr_info_0 +
			     sizeof(uint64_t) / sizeof(uint32_t);
			p1 = (uint32_t *)ddr_info_1 +
			     sizeof(uint64_t) / sizeof(uint32_t);
			p0_end = (uint32_t *)ddr_info_0 +
				 sizeof(struct monitor_data) / sizeof(uint32_t);
			while (p0 < p0_end) {
				*p0 += *p1;
				p0++;
				p1++;
			}
		}
	}
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Print dash_cnt's '-' to std output
 *
 * @param[in] dash_cnt: Number of dash to print to std output.
 *
 *
 * @data_read None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void show_dash(const int dash_cnt)
{
	for (int i = 0; i < dash_cnt; i++) {
		printf("-");
	}
	printf("\n");
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Show banner using bpt configuration.
 *
 * @param[in/out] bpt: Contains names of row and col, cell data,
 * cell dimension.
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void show_banner(const banner_prop_t *bpt)
{
	int ports_cnt = 0;
	int i = 0, j = 0;
	char format_hex[] = "|0x%0*lx";
	char format_dec[] = "|%*ld";
	char *p_form;
	long total = 0;
	int a_row_width = 0;
	int cell_format_width = bpt->cell_width;
	if (g_in_cfg.flag_raw) {
		p_form = format_hex;
		cell_format_width -= 2;
	} else
		p_form = format_dec;
	for (i = 0; i < TYPE_CNT; i++) {
		if (g_in_cfg.virtual_ports_enable[i])
			ports_cnt++;
	}
	/* cal row_width */
	a_row_width =
		bpt->row_name_width + 1 + bpt->cell_cols * (bpt->cell_width + 1);
	if (bpt->need_total)
		a_row_width += bpt->cell_width + 1;
	/* print section name */
	if (strlen(bpt->section_name) != 0)
		printf("%s:\n", bpt->section_name);
	show_dash(a_row_width);
	/* print column name */
	printf("%*s", bpt->row_name_width, bpt->col_name[0]);
	for (i = 1; i < bpt->cell_cols + 1; ++i) {
		printf("|%*s", bpt->cell_width, bpt->col_name[i]);
	}
	if (bpt->need_total) {
		printf("|%*s", bpt->cell_width, "Total");
	}
	printf("\n");
	show_dash(a_row_width);
	/* print per row data */
	for (i = 0; i < bpt->cell_rows; i++) {
		total = 0;
		printf("%*s", bpt->row_name_width, bpt->row_name[i]);
		for (j = 0; j < bpt->cell_cols; j++) {
			printf(p_form, cell_format_width,
			       bpt->cells[i * bpt->cell_cols + j]);
		}
		if (bpt->need_total) {
			for (j = 0; j < bpt->cell_cols; j++) {
				total += bpt->cells[i * bpt->cell_cols + j];
			}
			printf(p_form, cell_format_width, total);
		}
		printf("\n");
		show_dash(a_row_width);
	}
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief diplay elapsed_us, max_ports's ports info, monitor_attr.
 *
 * @param[in/out] elapsed_us: time elapsed
 * @param[in/out] port: pointer for port_data_t
 * @param[in/out] ports_cnt: how much ports input
 * @param[in/out] monitor_attr: monitor attr
 * @param[in/out] ports_enabled:
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void cmd_show_monitor_data_raw(uint64_t elapsed_us, port_data_t *port,
	const int ports_cnt, monitor_attr_t *monitor_attr, const char * ports_name[TYPE_CNT])
{
	static const int section_cnt = 3;
	int port_idx = 0;
	int idx = 0;
	int idx_col = 0;
	char sections_name[][NAME_WIDTH] = { "Read", "Write", "Statistics" };
	char(*row_name[3])[NAME_WIDTH] = { read_row_name, write_row_name,
					   statics_row_name };
	const int cols_bf_aft = 3;
	#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	char read_col_name[TYPE_CNT + cols_bf_aft + PORTS_FIXED_CNT][NAME_WIDTH];
	char write_col_name[TYPE_CNT + cols_bf_aft + PORTS_FIXED_CNT][NAME_WIDTH];
	#else
	char read_col_name[TYPE_CNT + cols_bf_aft][NAME_WIDTH];
	char write_col_name[TYPE_CNT + cols_bf_aft][NAME_WIDTH];
	#endif
	char stat_col_name[][NAME_WIDTH] = { "Entry", "Perf" };
	char(*col_name[3])[NAME_WIDTH] = { read_col_name, write_col_name,
					   stat_col_name };
	banner_prop_t bpt = {
		.row_name_width = NAME_WIDTH,
		.cell_width = CELL_WIDTH,
		.is_raw = g_in_cfg.flag_raw,
	};

	int cell_cols[3];
	int cell_rows[] = {
		sizeof(read_row_name) / sizeof(read_row_name[0]),
		sizeof(write_row_name) / sizeof(write_row_name[0]),
		sizeof(statics_row_name) / sizeof(statics_row_name[0]),
	};
	int need_total[] = { 1, 1, 0 };
	cell_cols[0] = ports_cnt;
	cell_cols[1] = ports_cnt;
	cell_cols[2] = 1;

	snprintf(read_col_name[0], NAME_WIDTH, "Perf per Period");
	snprintf(write_col_name[0], NAME_WIDTH, "Perf per Period");
	for (idx = 0, idx_col = 1; idx < ports_cnt; idx++, idx_col++) {
		snprintf(read_col_name[idx_col], NAME_WIDTH, "P%d:%s", idx_col,
			 ports_name[idx]);
		snprintf(write_col_name[idx_col], NAME_WIDTH, "P%d:%s", idx_col,
			 ports_name[idx]);
	}

	/* construct data */
	#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	uint64_t r_data[(TYPE_CNT + PORTS_FIXED_CNT) * sizeof(read_row_name) /
			sizeof(read_row_name[0])];
	uint64_t w_data[(TYPE_CNT + PORTS_FIXED_CNT) * sizeof(write_row_name) /
			sizeof(write_row_name[0])];
	#else
	uint64_t r_data[TYPE_CNT * sizeof(read_row_name) /
			sizeof(read_row_name[0])];
	uint64_t w_data[TYPE_CNT * sizeof(write_row_name) /
			sizeof(write_row_name[0])];
	#endif
	uint64_t stat_data[sizeof(statics_row_name) /
			   sizeof(statics_row_name[0])];
	uint64_t *data[] = { r_data, w_data, stat_data };
	uint64_t *p_long = NULL;

	for (port_idx = 0, idx_col = 0; port_idx < ports_cnt; port_idx++) {
		p_long = r_data;
		p_long[0 * cell_cols[0] + idx_col] = port[port_idx].raddr_tx_num;
		p_long[1 * cell_cols[0] + idx_col] = port[port_idx].rdata_tx_num;
		p_long[2 * cell_cols[0] + idx_col] = port[port_idx].raddr_st_cyc;
		p_long[3 * cell_cols[0] + idx_col] = port[port_idx].ra2lstrd_lanency;

		p_long = w_data;
		p_long[0 * cell_cols[1] + idx_col] = port[port_idx].waddr_tx_num;
		p_long[1 * cell_cols[1] + idx_col] = port[port_idx].wdata_tx_num;
		p_long[2 * cell_cols[1] + idx_col] = port[port_idx].waddr_st_cyc;
		p_long[3 * cell_cols[1] + idx_col] = port[port_idx].wa2bresp_latency;

		idx_col++;
	}

	p_long = stat_data;
	p_long[0] = monitor_attr->rd_cmd_tx_num;
	p_long[1] = monitor_attr->wr_cmd_tx_num;
	p_long[2] = monitor_attr->mwr_cmd_tx_num;
	p_long[3] = monitor_attr->rdwr_switch_num;
	p_long[4] = monitor_attr->act_cmd_num;
	p_long[5] = monitor_attr->act_cmd_for_rd_tx_num;
	p_long[6] = monitor_attr->war_hazardz_num;
	p_long[7] = monitor_attr->raw_hazard_num;
	p_long[8] = monitor_attr->waw_hazard_num;
	p_long[9] = monitor_attr->precharge_cmd_tx_num;
	p_long[10] = monitor_attr->precharge_cmd_for_rdwr_tx_num;

	printf("\n");
	printf("Elapsed time[%.3lf] ms\n", elapsed_us * 1.0 / MS_TO_US);
	for (idx = 0; idx < section_cnt; idx++) {
		bpt.section_name = sections_name[idx];
		bpt.row_name = row_name[idx];
		bpt.col_name = col_name[idx];
		bpt.cell_cols = cell_cols[idx];
		bpt.cell_rows = cell_rows[idx];
		bpt.need_total = need_total[idx];
		bpt.cells = data[idx];
		show_banner(&bpt);
	}
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Cal bandwidth in MB per secs using raw data from regs.
 *
 * @param[in/out] num: Raw data from.
 * @param[in/out] use_bl2: two blusts two per read.
 * @param[in/out] msecs: Microseconds.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
uint64_t raw_to_MB_s(const uint64_t num, const int use_bl2,
							const uint32_t usecs)
{
	/* one raddr 512 bits. except mcu 256 bits*/
	double ret;
	if (use_bl2)
		/* 64 * 2^(-20) / 10^-6 / period */
		ret = num * 61.035 / usecs;
	else {
		ret = num * 30.518 / usecs;
	}
	return (uint64_t)ret;
}
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
/**
 * Converts raw data rate to megabytes per second (MB/s).
 *
 * This function calculates the data transfer rate in MB/s based on the raw data volume, burst length, and time.
 * It primarily addresses the conversion of data volumes in specific contexts, considering the difference in data width between the storage medium and the MCU.
 *
 * @param num The raw data volume, representing the amount of data transferred.
 * @param burst_len The burst length, indicating the number of data units transferred in a single burst.
 * @param usecs The time taken in microseconds, used to calculate the data transfer rate.
 * @return Returns the data transfer rate in MB/s as a uint64_t type.
 *
 * Note: The calculation involves converting raw data to actual data volume and considering the burst transfer characteristics of the data.
 *       The conversion factor of "30.518" is used to convert raw data to MB/s, which is derived from specific hardware characteristics and conversion requirements.
 */
uint64_t raw_to_MB_s(const uint64_t num, const double burst_len,
                     const uint32_t usecs)
{
    /* one raddr 512 bits. except mcu 256 bits*/
    double ret;
    ret = num * 30.518 * burst_len / usecs;
    return (uint64_t)ret;
}

/**
 * Retrieves the burst length associated with the given read configuration.
 *
 * This function searches for a matching read configuration in the predefined
 * port ID range array `g_port_id_range`. If a match is found, it returns the
 * corresponding burst length from the `g_bl` array. If no match is found,
 * the default burst length of 2 is returned.
 *
 * @param rd_cfg The read configuration value used to determine the burst length.
 * @return The burst length corresponding to the provided read configuration.
 */
float get_busrt_len(const uint32_t rd_cfg, bl_type_t bl_type)
{
	float ret = 2;
	int has_ret = 0;
	for(int i = 0; i < TYPE_CNT; i++) {
		if (rd_cfg == g_port_id_range[i]) {
			has_ret = 1;
			if (bl_type == BL_READ)
				ret = g_bl[i][0];
			if (bl_type == BL_WRITE)
				ret = g_bl[i][1];
		}
	}
	if (0 == has_ret) {
		printf("[HRUT_DDR_ERROR] No match found for rd_cfg 0x%x", rd_cfg);
		ret = 2; /* default to cpu burst len 2*/
	}
	return ret;
}

int find_first_enabled_device(void){
	int idx = 0;
	for (; idx < DDR_MONITOR_CNT; idx++) {
		if(true == g_in_cfg.devices_enable[idx])
			break;
	}
	return idx;
}

#endif


int get_enabled_devices_cnt(void){
	int cnt = 0;
	for (int i = 0; i < DDR_MONITOR_CNT; i++) {
		if(true == g_in_cfg.devices_enable[i])
			cnt++;
	}
	return cnt;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief
 *
 * @param[in] rd_cfg:
 *
 * @retval =0: False.
 * @retval =1: True.
 *
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int is_type_mcu(const uint32_t rd_cfg)
{
	int ret = 0;
	#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (rd_cfg == g_port_id_range[TYPE_MCU])
		ret = 1;
	#endif
	return ret;
}

static void print_datetime(const struct timeval *g_tv, const long microseconds) {
    struct timeval new_tv;
    long add_sec = microseconds / 1000000;
    long add_usec = microseconds % 1000000;

    new_tv.tv_sec = g_tv->tv_sec + add_sec;
    new_tv.tv_usec = g_tv->tv_usec + add_usec;

    if (new_tv.tv_usec >= 1000000) {
        new_tv.tv_sec += new_tv.tv_usec / 1000000;
        new_tv.tv_usec %= 1000000;
    }

    struct tm local_tm;
    localtime_r(&new_tv.tv_sec, &local_tm);

    int year = local_tm.tm_year + 1900;
    int month = local_tm.tm_mon + 1;
    int day = local_tm.tm_mday;
    int hours = local_tm.tm_hour;
    int minutes = local_tm.tm_min;
    int seconds = local_tm.tm_sec;
    int milliseconds = new_tv.tv_usec / 1000;
    int microseconds_left = new_tv.tv_usec % 1000;

    printf("\tlocaltime: %04d-%02d-%02d %02d:%02d:%02d.%03d%03d\n",
           year, month, day, hours, minutes, seconds, milliseconds, microseconds_left);
}


/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief
 *
 * @param[in] elapsed_us: time elapsed since program running.
 * @param[in] ports: Pointers array of port_data_t.
 * @param[in] ports_cnt: Counts of port_data_t in *ports.
 * @param[in] monitor_attr: monitor_attr_t of a DDR monitor.
 * @param[in] ports_name: Pointer array of ports' name.
 *
 *
 * @data_read elapsed_us
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void cmd_show_monitor_data(uint64_t elapsed_us, port_data_t *ports,
	int ports_cnt, monitor_attr_t *monitor_attr, const char * ports_name[TYPE_CNT])
{
	int idx = 0;
	int idx_col = 0;
	int idx_row = 0;
	int idx_port = 0;
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
	int use_bl2 = 1; /* 1 addr 2 blusrt ddr io*/
	#endif
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	float rd_bl = 2;
	float wr_bl = 2;
	int devices_enabled = 0;
	#endif
	char row_name[][NAME_WIDTH] = { "Read", "Write" };
	uint64_t r_bandwidth = 0;
	uint64_t w_bandwidth = 0;

	int cell_rows = 2;
	int cell_cols = 0;
	uint64_t sum = 0;
	int need_sum_col = 0;
	const int cols_bef_aft = 3;
	#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	uint64_t cell[2 * (TYPE_CNT + cols_bef_aft + PORTS_FIXED_CNT)];
	char read_col_name[TYPE_CNT + cols_bef_aft + PORTS_FIXED_CNT][NAME_WIDTH];
	#else
	uint64_t cell[2 * (TYPE_CNT + cols_bef_aft)];
	char read_col_name[TYPE_CNT + cols_bef_aft][NAME_WIDTH];
	#endif

	banner_prop_t bpt = {
		.row_name_width = NAME_WIDTH,
		.cell_width = CELL_WIDTH,
		.is_raw = g_in_cfg.flag_raw,
	};

	if (ports_cnt > 1)
		need_sum_col = 1;

	(void)monitor_attr;
	memset(cell, 0, sizeof(cell));
	cell_cols = ports_cnt + 1 + need_sum_col; /* port cols, [sum cols], bandwidth col */

	snprintf(read_col_name[0], NAME_WIDTH, "Perf(MiB/s)");

	/* each range name*/
	for (idx = 0, idx_col = 1; idx < ports_cnt; idx++, idx_col++) {
		snprintf(read_col_name[idx_col], NAME_WIDTH, "Range%d:%s", idx_col,
			 ports_name[idx]);
	}
	/* name of range_sum, bandwidth */
	if (need_sum_col) {
		snprintf(read_col_name[idx_col], NAME_WIDTH, "Range_sum");
		idx_col++;
	}
	snprintf(read_col_name[idx_col], NAME_WIDTH, "Bandwidth");

	/* construct data */
	/* read and write row*/
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
	for (idx_port = 0, idx_col = 0;
		 idx_port < ports_cnt; idx_port++, idx_col++) {
		if(is_type_mcu(ports[idx_port].master_rid_cfg / get_enabled_devices_cnt()))
			use_bl2 = 0;
		else
			use_bl2 = 1;
		cell[idx_col] = raw_to_MB_s(ports[idx_port].raddr_tx_num, use_bl2, g_in_cfg.sample.period);
		cell[1 * cell_cols + idx_col] =
			raw_to_MB_s(ports[idx_port].waddr_tx_num, use_bl2, g_in_cfg.sample.period);
	}
	#endif
	#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	for (idx_port = 0, idx_col = 0;
		idx_port < ports_cnt; idx_port++, idx_col++) {
		devices_enabled = get_enabled_devices_cnt();
		rd_bl = get_busrt_len(ports[idx_port].master_rid_cfg/devices_enabled, BL_READ);
		wr_bl = get_busrt_len(ports[idx_port].master_rid_cfg/devices_enabled, BL_WRITE);
		cell[idx_col] = raw_to_MB_s(ports[idx_port].raddr_tx_num, rd_bl, g_in_cfg.sample.period);
		cell[1 * cell_cols + idx_col] =
			raw_to_MB_s(ports[idx_port].waddr_tx_num, wr_bl, g_in_cfg.sample.period);
	}
	#endif
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	for (idx_port = 0, idx_col = 0;
		idx_port < ports_cnt - PORTS_FIXED_CNT; idx_port++, idx_col++) {
		devices_enabled = get_enabled_devices_cnt();
		rd_bl = get_busrt_len(ports[idx_port].master_rid_cfg/devices_enabled, BL_READ);
		wr_bl = get_busrt_len(ports[idx_port].master_rid_cfg/devices_enabled, BL_WRITE);
		cell[idx_col] = raw_to_MB_s(ports[idx_port].raddr_tx_num, rd_bl, g_in_cfg.sample.period);
		cell[1 * cell_cols + idx_col] =
			raw_to_MB_s(ports[idx_port].waddr_tx_num, wr_bl, g_in_cfg.sample.period);
	}
	for (idx_port = ports_cnt - PORTS_FIXED_CNT, idx_col = idx_port;
		idx_port < ports_cnt; idx_port++, idx_col++) {
		cell[idx_col] = raw_to_MB_s(ports[idx_port].rdata_tx_num, RW_DATA_BL, g_in_cfg.sample.period) / 2; /* 128 bits */
		cell[1 * cell_cols + idx_col] =
			raw_to_MB_s(ports[idx_port].wdata_tx_num, RW_DATA_BL, g_in_cfg.sample.period) / 2 ;/* 128 bits*/
	}
	#endif
	/* range sum */
	for (idx_row = 0; idx_row < 2; idx_row++) {
		sum = 0;
		for (idx_col = 0; idx_col < ports_cnt; idx_col++) {
			sum += cell[idx_row * cell_cols + idx_col];
		}
		cell[idx_row * cell_cols + ports_cnt] = sum;
	}

	/* Monitor Bandwidth use rdata, wdata */
	#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	for (idx_port = 0; idx_port < ports_cnt - PORTS_FIXED_CNT; idx_port++) {
		r_bandwidth += ports[idx_port].rdata_tx_num;
		w_bandwidth += ports[idx_port].wdata_tx_num;
	}
	r_bandwidth /= (ports_cnt - PORTS_FIXED_CNT);
	w_bandwidth /= (ports_cnt - PORTS_FIXED_CNT);
	/* add fixed ports bandwidth */
	for (idx_port = ports_cnt - PORTS_FIXED_CNT; idx_port < ports_cnt; idx_port++) {
		r_bandwidth += ports[idx_port].rdata_tx_num / 2; /* 128 bits*/
		w_bandwidth += ports[idx_port].wdata_tx_num / 2; /* 128 bits*/
	}
	#else
	for (idx_port = 0; idx_port < ports_cnt; idx_port++) {
		r_bandwidth += ports[idx_port].rdata_tx_num;
		w_bandwidth += ports[idx_port].wdata_tx_num;
	}
	r_bandwidth /= ports_cnt;
	w_bandwidth /= ports_cnt;
	#endif
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
	cell[cell_cols - 1] = raw_to_MB_s(r_bandwidth, 0, g_in_cfg.sample.period);
	cell[2 * cell_cols - 1] = raw_to_MB_s(w_bandwidth, 0, g_in_cfg.sample.period);
	#endif
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	cell[cell_cols - 1] = raw_to_MB_s(r_bandwidth, RW_DATA_BL, g_in_cfg.sample.period);
	cell[2 * cell_cols - 1] = raw_to_MB_s(w_bandwidth, RW_DATA_BL, g_in_cfg.sample.period);
	#endif

	printf("\n");
	printf("Elapsed time[%.3lf] ms", elapsed_us / MS_TO_US);
	print_datetime(&g_tv, elapsed_us);
	/* construct bpt */
	bpt.section_name = "";
	bpt.row_name = row_name;
	bpt.col_name = read_col_name;
	bpt.cell_cols = cell_cols;
	bpt.cell_rows = cell_rows;
	bpt.need_total = 0;
	bpt.cells = cell;
	show_banner(&bpt);
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief
 *
 * @param[in/out] fd: FILE pointer to be write into
 * @param[in] elapsed_us: time elapsed since program running.
 * @param[in] ports: Pointers array of port_data_t.
 * @param[in] ports_cnt: Counts of port_data_t in *ports.
 * @param[in] monitor_attr: monitor_attr_t of a DDR monitor.
 * @param[in] ports_name: Pointer array of ports' name.
 *
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void fprintf_monitor_data_fd(FILE *fd, uint64_t elapsed_us,
				    port_data_t *ports, int ports_cnt,
				    monitor_attr_t *monitor_attr,
				    const char * ports_name[TYPE_CNT])
{
	uint32_t *p_u32 = NULL;
	int i = 0, j = 0;
	int port_idx = 0;
	uint64_t num_u64 = 0;
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	float burst_len = 2;
	float rd_bl = 2;
	float wr_bl = 2;
	uint32_t rd_cfg = 0;
	int devices_enabled = 0;
	#endif

	fprintf(fd, "%.3lf", elapsed_us / MS_TO_US);
	p_u32 = (uint32_t *)&monitor_attr->enable_status;
	/* monitor info exclude port info */
	while (p_u32 <= &monitor_attr->enter_selfref_rank1_num) {
		fprintf(fd, ",%u", *p_u32);
		p_u32++;
	}
	/* port info only */
	for (i = 0; i < ports_cnt; i++) {
		p_u32 = &ports[port_idx].master_rid_cfg;
		fprintf(fd, ",%s", ports_name[i]);
		#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
		for (j = 0; j < port_mem_cnt; j++, p_u32++) {
			if (1 == j || 6 == j) {
				num_u64 = raw_to_MB_s(*p_u32, 1, g_in_cfg.sample.period);
				fprintf(fd, ",%lu", num_u64);
			} else if (2 == j || 7 == j){
				num_u64 = raw_to_MB_s(*p_u32, 0, g_in_cfg.sample.period);
				fprintf(fd, ",%lu", num_u64);
			}
			else
				fprintf(fd, ",%u", *p_u32);
		}
		#endif
		#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
		rd_cfg = p_u32[0];
		devices_enabled = get_enabled_devices_cnt();
		rd_bl = get_busrt_len(rd_cfg/devices_enabled, BL_READ);
		wr_bl = get_busrt_len(rd_cfg/devices_enabled, BL_WRITE);
		for (j = 0; j < port_mem_cnt; j++, p_u32++) {
			/* for rw_addr, multiple burst_len */
			if (1 == j || 6 == j) {
				if (1 == j) {
					burst_len = rd_bl;
				} else {
					burst_len = wr_bl;
				}
				#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
					if (i >= ports_cnt - PORTS_FIXED_CNT)
						num_u64 = raw_to_MB_s(*(p_u32+1), 1, g_in_cfg.sample.period) / 2 ;/* fixed ports*/
					else
						num_u64 = raw_to_MB_s(*p_u32, burst_len, g_in_cfg.sample.period);
				#else
					num_u64 = raw_to_MB_s(*p_u32, burst_len, g_in_cfg.sample.period);
				#endif
				fprintf(fd, ",%lu", num_u64);
			} else if (2 == j || 7 == j){
				/* for rdata_tx_num and wdata_tx_num, burst len set to 2 */
				#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
					if (i >= ports_cnt - PORTS_FIXED_CNT)
						num_u64 = raw_to_MB_s(*p_u32, 1, g_in_cfg.sample.period) / 2; /* fixed ports*/
					else
						num_u64 = raw_to_MB_s(*p_u32, burst_len, g_in_cfg.sample.period);
				#else
					num_u64 = raw_to_MB_s(*p_u32, RW_DATA_BL, g_in_cfg.sample.period);
				#endif
				fprintf(fd, ",%lu", num_u64);
			}
			else
				fprintf(fd, ",%u", *p_u32);
		}
		#endif
		port_idx++;
	}

	fprintf(fd, "\r\n");
	fflush(fd);
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Show single DDR_MONITOR's ddr_info.
 *
 * @param[in/out] data: thread_data_t data of one show thread.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int show_single_ddr_monitor_perf(thread_data_t *data) /* TODO: change into ddr_info*/
{
	int idx_record = 0;
	int idx = 0, real_ports_cnt = 0;
	int idx_port = 0;
	const char *names_port[TYPE_CNT] = {NULL};
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	const int max_port_idx = PORTS_READ_CNT_J6B;
	# else
	const int max_port_idx = PORTS_PER_SYS;
	#endif
	int len = data->records_cnt;
	monitor_data_t *monitor_data = data->ddr_info;

	for (; idx < TYPE_CNT; idx++)
		if (g_in_cfg.real_ports_enabled[idx] != false) {
			real_ports_cnt++;
			names_port[idx_port] = g_ports_name[idx];
			idx_port++;
		}
	if(real_ports_cnt > PORTS_PER_SYS)
		return -EINVAL;
	/* add fixed ports */
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	for (idx = 0; idx < PORTS_FIXED_CNT; idx ++, idx_port++) {
		names_port[idx_port] = g_fixed_ports_name[idx];
	}
	#endif

	for (idx_record = 0; idx_record < len; idx_record++, monitor_data++) {
		/* 1. cmd output */
		if (g_in_cfg.cmd_output) {
			if (g_in_cfg.flag_raw)
				cmd_show_monitor_data_raw( monitor_data->elapsed_us,
					monitor_data->port_data, max_port_idx,
					&monitor_data->monitor_attr, names_port);
			else
				cmd_show_monitor_data(monitor_data->elapsed_us,
					monitor_data->port_data, max_port_idx,
					&monitor_data->monitor_attr, names_port);
		}
		/* 2. csv output */
		if (g_in_cfg.csv_output) {
			fprintf_monitor_data_fd(g_in_cfg.csv_fd,
						monitor_data->elapsed_us,
						monitor_data->port_data,
						max_port_idx,
						&monitor_data->monitor_attr,
						names_port);
		}
	}

	return 0;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Show single DDR_MONITOR's ddr_info.
 *
 * @param[in/out] t_data_list: thread_data_t data of show threads.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int show_all_ddr_monitor_perf(thread_data_t *t_data_list,
				     bool *devices_enable)
{
	int min_records_cnt = INT32_MAX;
	int idx_mnt;

	for (idx_mnt = 0; idx_mnt < DDR_MONITOR_CNT; idx_mnt++) {
		if (devices_enable[idx_mnt]) {
			min_records_cnt = MIN(min_records_cnt, t_data_list[idx_mnt].records_cnt);
		}
	}
	if (min_records_cnt == 0 || min_records_cnt == INT32_MAX) {
		return -1;
	}

	merge_all_ddr_monitor_perf(t_data_list, min_records_cnt);
	g_merge_thread_data.records_cnt  = min_records_cnt;
	show_single_ddr_monitor_perf(&g_merge_thread_data);

	return 0;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief
 *
 * @param[in/out] arg:
 *
 * @retval void*
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *show_thread(void *arg)
{
	int idx_mnt = 0;
	thread_data_t *t_data_list = arg;
	int is_exit = 0;
	int is_showable = 1; /* when any devices didn't read enough data, showable sets 0*/

	if (t_data_list == NULL)
		return NULL;

	while (true) {
		is_showable = 1;
		if (g_thread_exit)
			pthread_exit(NULL);
		for (idx_mnt = 0; idx_mnt < DDR_MONITOR_CNT; idx_mnt++) {
			if (false == g_in_cfg.devices_enable[idx_mnt])
				continue;
			pthread_mutex_lock(&t_data_list[idx_mnt].lock);
			if (t_data_list[idx_mnt].records_cnt == 0) {
				is_showable = 0;
				break;
			}
		}
		if (is_showable) {
			if (!g_in_cfg.roundrobin) {
				show_all_ddr_monitor_perf(t_data_list, g_in_cfg.devices_enable);
			}
			for (idx_mnt = 0; idx_mnt < DDR_MONITOR_CNT; idx_mnt++) {
				t_data_list[idx_mnt].records_cnt = 0;
			}
		}
		idx_mnt = idx_mnt < DDR_MONITOR_CNT ? idx_mnt : DDR_MONITOR_CNT - 1;
		for (; idx_mnt >= 0; idx_mnt--) {
			if (false == g_in_cfg.devices_enable[idx_mnt])
				continue;
			pthread_mutex_unlock(&t_data_list[idx_mnt].lock);
		}
		for (idx_mnt = 0; idx_mnt < DDR_MONITOR_CNT; idx_mnt++) {
			if (g_in_cfg.devices_enable[idx_mnt]) {
				if (t_data_list[idx_mnt].times_exit <=0) {
					is_exit = 1;
				}
			}
		}
		if (is_exit)
			pthread_exit(NULL);
		usleep(150);
	}
	return NULL;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Function of read thread.
 *
 * @param[in/out] arg: Thread arg.
 *
 * @retval void*
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *read_thread(void *arg)
{
	size_t ret = 0;
	thread_data_t *data = arg;
	monitor_data_t *ddr_info = data->ddr_info;
	int fd = data->ddrmonitor_fd;
	const int size_per_read = MAX_RECORD_CNT * sizeof(monitor_data_t);

	if (ddr_info == NULL)
		return NULL;

	if (fd < 0)
		return NULL;

	while (true) {
		if (data->times_exit <= 0 || g_thread_exit)
			pthread_exit(NULL);
		data->times_exit--;
		pthread_mutex_lock(&data->lock);
		ret = read(fd, ddr_info, size_per_read);
		if (ret > 0 && ret <= size_per_read) {
			data->records_cnt = ret / sizeof(monitor_data_t);
			pthread_mutex_unlock(&data->lock);
			pthread_cond_signal(&data->ready);
			usleep(100);
		} else {
			pthread_mutex_unlock(&data->lock);
		}
	}

	return data;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Get the port t from port_name.
 *
 * @param[in/out] port_name:
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int get_port_t_from_name(const char *port_name)
{
	int ret = -1;
	int i;
	if(port_name) {
		for (i = 0; i <= TYPE_CNT; i++) {
			if (!strcmp(port_name, g_ports_name[i])) {
				ret = i;
				break;
			}
		}
	}

	return ret;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief
 *
 * @param[in/out] index: index of ddr_monitor. starting from 0.
 *
 * @retval true: Is a ddr_monitor dev.
 * @retval false: Is not.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static bool is_dev(const int index)
{
	struct stat buf;
	char dev_name[DEV_NAME] = "";
	int ret;

	snprintf(dev_name, DEV_NAME, "/dev/ddrmonitor%d", index);
	ret = stat(dev_name, &buf);

	return ret < 0 ? false : !!S_ISCHR(buf.st_mode);
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief
 *
 * @param[in/out] devices_enable: Array of devices enabled.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int open_devices(bool devices_enable[DDR_MONITOR_CNT])
{
	int i = 0;
	char dev_name[DEV_NAME] = "";

	for (i = 0; i < DDR_MONITOR_CNT; i++) {
		if (false == devices_enable[i]) {
			continue;
		}

		snprintf(dev_name, DEV_NAME, "/dev/ddrmonitor%d", i);
		if (is_dev(i)) {
			g_ddrmonitor_fd[i] =
				open(dev_name, O_RDWR | O_NONBLOCK, 0);
			if (g_ddrmonitor_fd[i] < 0)
				return -1;
		} else {
			printf("Error: %s not found!\n", dev_name);
			return -1;
		}
		g_ddr_info[i] = malloc(MAX_RECORD_CNT * sizeof(monitor_data_t));
		if (g_ddr_info[i] == NULL)
			return -ENOSPC;
	}

	return 0;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Start ddr monitor sampling.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int start_sample()
{
	int i, ret;

	for (i = 0; i < DDR_MONITOR_CNT; i++) {
		if (!g_in_cfg.devices_enable[i]) {
			continue;
		}

		if (g_ddrmonitor_fd[i] > 0) {
			/* 1. stop monitor */
			ret = ioctl(g_ddrmonitor_fd[i], IOCTL_DDR_MONITOR_STOP);
			if (ret < 0) {
				perror("stop sample failed");
				return -1;
			}
			/* 2. set port monitoring range */
			set_port_info_cfg_from_range(
							g_port_id_range[g_in_cfg.port_type],
							&g_in_cfg.port_info_cfg);
			/* TODO set multi real ports here */
			ret = ioctl(
					g_ddrmonitor_fd[i], IOCTL_DDR_MONITOR_PORT_SET,
						&g_in_cfg.port_info_cfg); /* TODO change range setting */
			if (ret < 0) {
				perror("PORT set failed\n");
				return -1;
			}
			/* 3. set sample config: period, n */
			ret = ioctl(g_ddrmonitor_fd[i], IOCTL_DDR_MONITOR_SAMPLE_SET,
				    	&g_in_cfg.sample);
			if (ret < 0) {
				perror("set sample failed");
				return -1;
			}
			/* 4. start sample */
			ret = ioctl(g_ddrmonitor_fd[i], IOCTL_DDR_MONITOR_START);
			if (ret < 0) {
				perror("Monitor start failed\n");
				return -1;
			}
		} else {
			perror("ddrmonitor_fd <=0\n");
			return -1;
		}
	}

	return 0;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Write column name. Monitor member; ports name, several ports members
 *
 * @param[in] fd: File to write csv header.
 *
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void print_header_fd(FILE *fd)
{
	int i, j;
	/* write header */
	for (i = 0; i < moni_mem_cnt; i++) { /*TODO reduce global val use */
		fprintf(fd, "%s,", monitor_mem_name[i]);
	}
	for (i = 0; i < TYPE_CNT; i++) {
		if (false == g_in_cfg.virtual_ports_enable[i])
			continue;
		fprintf(fd, "type,");
		for (j = 0; j < port_mem_cnt; j++) {
			fprintf(fd, "%s,", port_mem_name[j]);
		}
	}
	#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	for (i = 0; i < PORTS_FIXED_CNT; i++) {
		fprintf(fd, "type,");
		for (j = 0; j < port_mem_cnt; j++) {
			fprintf(fd, "%s,", port_mem_name[j]);
		}
	}
	#endif
	fprintf(fd, "\n");
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief
 *
 * @param[in/out] read_tids: Pointer of reading threads.
 * @param[in/out] show_tid: Pointer of showing thread.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int start_threads(pthread_t *read_tids, pthread_t *show_tid)
{
	int i = 0, ret;
	static thread_data_t data[DDR_MONITOR_CNT];

	if (read_tids == NULL)
		return -1;

	for (i = 0; i < DDR_MONITOR_CNT; i++) {
		if (false == g_in_cfg.devices_enable[i]) {
			continue;
		}

		if (g_ddr_info[i] == NULL)
			return -1;

		if (g_in_cfg.roundrobin)
			data[i].times_exit = g_in_cfg.rr_times;
		else
			data[i].times_exit = g_in_cfg.over_all_times / g_in_cfg.sample.num + 1;

		data[i].ddr_info = g_ddr_info[i];
		data[i].ddrmonitor_fd = g_ddrmonitor_fd[i];
		data[i].idx = i;
		pthread_cond_init(&data[i].ready, NULL);
		pthread_mutex_init(&data[i].lock, NULL);

		ret = pthread_create(&read_tids[i], NULL, read_thread, &data[i]);
		if (ret < 0) {
			return -1;
		}
	}

	ret = pthread_create(show_tid, NULL, show_thread, data);
	if (ret < 0) {
		perror("show thread created failed");
		return -1;
	}

	return 0;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Thread wait untils all reading and showing threads exists.
 *
 * @param[in/out] read_tids: Pointer of reading threads.
 * @param[in/out] show_tid: Pointer of showing thread.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int wait_close_threads(pthread_t *read_tids, pthread_t *show_tid)
{
	int i, ret;
	thread_data_t *data;

	if (read_tids == NULL)
		return -EINVAL;

	for (i = 0; i < DDR_MONITOR_CNT; i++) {
		if (false == g_in_cfg.devices_enable[i]) {
			continue;
		}

		ret = pthread_join(read_tids[i], (void **)&data);
		if (ret < 0) {
			return -EFAULT;
		}
	}

	ret = pthread_join(*show_tid, NULL);
	if (ret < 0) {
		return -1;
	}

	return 0;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Close ddr_monitor devices that opened.
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void close_devices()
{
	int i = 0;

	for (i = 0; i < DDR_MONITOR_CNT; i++) {
		if (false == g_in_cfg.devices_enable[i]) {
			continue;
		}

		if (g_ddrmonitor_fd[i] > 0)
			close(g_ddrmonitor_fd[i]);

		if (g_ddr_info[i] != NULL) {
			free(g_ddr_info[i]);
			g_ddr_info[i] = NULL;
		}
	}
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Print configuration for users to self check.
 *
 * @param[in/out] cfg:
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int print_cfg(const input_config_t *cfg)
{
	int idx = 0;

	if (NULL == cfg) {
		printf("Dont input NULL pointer\n");
		return -EINVAL;
	}

	/* print ddr monitors enabled */
	if (cfg->device_index == DDR_MONITOR_CNT) {
		printf("ddr monitors devices all enabled\n");
	} else {
		printf("devices enabled:\t");
		for (idx = 0; idx < DDR_MONITOR_CNT; idx++)
			if (cfg->devices_enable[idx])
				printf("%d\t", idx);
		printf("\n");
	}
	/* prints subsys enabled */
	if (cfg->port_type == TYPE_CNT) {
		printf("all subsys ddr perf enabled\n");
	} else {
		printf("subsys enabled:\t");
		for (idx = 0; idx < TYPE_CNT; idx++)
			if (cfg->virtual_ports_enable[idx])
				printf("%s\t", g_ports_name[idx]);
		printf("\n");
	}

	if (cfg->cmd_output)
		printf("cmd output enabled\n");

	if (cfg->csv_output)
		printf("csv_output enabled\n");

	if (cfg->flag_raw)
		printf("flag_raw enabled\n");

	if (cfg->roundrobin)
		printf("roundrobin enabled\n");

	printf("sample config:\n");
	printf("\tperiod: %d, num: %d\n", cfg->sample.period,
	       cfg->sample.num);
	if (g_in_cfg.roundrobin == true) {
		printf("when in round_robin mode, num forcibly set to 1\r\n");
	}

	return 0;
}

static const char short_options[] = "t:p:d:n:N:f:crhD";
static const struct option long_options[] = {
	{ "type", required_argument, NULL, 't' },
	{ "period", required_argument, NULL, 'p' },
	{ "device", required_argument, NULL, 'd' },
	{ "number", required_argument, NULL, 'n' },
	{ "over_all", no_argument, NULL, 'N' },
	{ "filename", no_argument, NULL, 'f' },
	{ "raw", no_argument, NULL, 'r' },
	{ "csv", no_argument, NULL, 'c' },
	{ "help", no_argument, NULL, 'h' },
	{ "dissh", no_argument, NULL, 'D' },
	{ 0, 0, 0, 0 }
};

static void handle_opt_t_rr_all() {
	int idx;
	g_in_cfg.virt_ports_cnt = 0;
	g_in_cfg.roundrobin = true;
	for (idx = 0; idx < TYPE_CNT; idx++) {
		g_in_cfg.virtual_ports_enable[idx] = true;
		g_in_cfg.virt_ports_cnt++;
	}
	printf("rr_all is used");
}

static int handle_op_t(char *token)
{
	int idx = 0;
	int is_rr_all = 0;
	g_in_cfg.virt_ports_cnt = 0;
	token = strtok(token, " ");
	while (token != NULL) {
		idx = get_port_t_from_name(token);
		if (idx < 0 || idx > TYPE_CNT) {
			printf("error wrong type %s\n", token);
			return -1;
		}
		else if (idx == TYPE_CNT) {
			is_rr_all = 1;
			break;
		}
		g_in_cfg.port_type = idx;
		g_in_cfg.virtual_ports_enable[idx] = true;
		token = strtok(NULL, " ");
	}

	if (is_rr_all) {
		handle_opt_t_rr_all();
		goto exit;
	}

	if (true == g_in_cfg.virtual_ports_enable[TYPE_CNT]) {
		for (idx = 0; idx < TYPE_CNT; idx++)
			g_in_cfg.virtual_ports_enable[idx] = true;
	}
	/* cal virtual ports */
	for (idx = 0; idx < TYPE_CNT; idx++) {
		if (false != g_in_cfg.virtual_ports_enable[idx])
			g_in_cfg.virt_ports_cnt++;
	}
	if (g_in_cfg.virt_ports_cnt > PORTS_PER_SYS){
	/* use round robin mode*/
		g_in_cfg.roundrobin = true;
	}
	else {
	/* set multi real ports*/
		for (idx = 0; idx < TYPE_CNT; idx++) {
		if (false != g_in_cfg.virtual_ports_enable[idx])
			g_in_cfg.real_ports_enabled[idx] = true;
		}
	}
exit:
	return 0;
}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
static int32_t get_ddrsys_cnt(void) {
	int fd;
	uint32_t value = 0;
	char buf[32] = {0};
	ssize_t bytes_read;
	char *endptr;

	fd = open(PG_MAP_PATH, O_RDONLY);
	if (fd < 0) {
		perror("Failed to open file");
		return DDR_MONITOR_CNT;
	}

	bytes_read = read(fd, buf, sizeof(buf) - 1);
	if (bytes_read <= 0) {
		close(fd);
		return DDR_MONITOR_CNT;
	}

	close(fd);

	buf[bytes_read] = '\0';
	value = strtoul(buf, &endptr, 0);
	if (endptr == buf) {
		return DDR_MONITOR_CNT;
	}

	if (value & BIT_26_MASK) {
		return 12;
	} else {
		return DDR_MONITOR_CNT;
	}
}
#endif


static int handle_op_d(char *token)
{
	int idx = 0;
	token = strtok(optarg, " ");
	while (token != NULL) {
		idx = atoi(token);
		if (idx < 0 || idx > DDR_MONITOR_CNT) {
			printf("dev id %d is invalid\n", idx);
			return -1;
		}
		g_in_cfg.devices_enable[idx] = true;
		if (idx == DDR_MONITOR_CNT) {
			g_in_cfg.device_index = DDR_MONITOR_CNT;
			break;
		} else {
			g_in_cfg.device_index = idx;
		}

		token = strtok(NULL, " ");
	}
	if (g_in_cfg.device_index == DDR_MONITOR_CNT) {
		for (idx = 0; idx < DDR_MONITOR_CNT; idx++ )
			g_in_cfg.devices_enable[idx] = true;
	}

	return 0;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Parse option from cmdline.
 *
 * @param[in/out] argc: Arg counts.
 * @param[in/out] argv: Arg values.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int option_parse(int argc, char *argv[])
{
	int ret = 0;
	int c;
	int period, num;
	int max_opts_left = 100;
	int is_opt_t_empty = 1; /* whether -t is used */
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
	char str_all_array[10] = {"all"};
	#endif
	#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	char str_all_array[10] = {"cpu"};
	#endif
	ddr_monitor_sample_t sample = { 1000, 100 };
	input_config_t cfg = {
		.device_index = DDR_MONITOR_CNT,
		.port_type = TYPE_NONE,
		.flag_raw = false,
		.cmd_output = true,
		.csv_output = false,
		.roundrobin = false, /* time round */
		.devices_enable = { false },
		.virtual_ports_enable = { false },
		.real_ports_enabled = { false },
		.sample = sample,
		.over_all_times = INT32_MAX - 10, /* incase sample.n = 1 */
		.csv_fd = NULL,
		.csv_name = "ddr_perf_mon.csv",
		.port_info_cfg = {
			.port_sel = 0,
			.port_start = 1,
			.read_low_bound = 0,
			.read_up_bound = 0xFF,
			.write_low_bound = 0,
			.write_up_bound = 0xFF,
		}
	};
	g_in_cfg = cfg;

	for (; max_opts_left > 0; max_opts_left--) {
		c = getopt_long(argc, argv, short_options, long_options, NULL);

		/* Detect the end of the options. */
		if (c == -1)
			break;

		switch (c) {
		case 't':
			ret = handle_op_t(optarg);
			is_opt_t_empty = 0;
			if (ret)
				return -1;
			break;
		case 'p':
			period = atoi(optarg);
			if (period < 1000 || period > 2000000) {
				printf("period should be in range [1000, 2000000]\n");
				return -1;
			}
			g_in_cfg.sample.period = period;
			break;
		case 'd':
			if (handle_op_d(optarg))
				return -1;
			break;
		case 'n':
			num = atoi(optarg);
			if (num > MAX_RECORD_CNT || num < 1) {
				printf("n should be in range[1, %d]\n", MAX_RECORD_CNT);
				return -1;
			}
			g_in_cfg.sample.num = num;
			break;
		case 'r':
			g_in_cfg.flag_raw = 1;
			break;
		case 'c':
			g_in_cfg.csv_output = true;
			break;
		case 'h':
			usage();
			return 0;
			break;
		case 'D':
			g_in_cfg.cmd_output = false;
			break;
		case 'N':
			num = atoi(optarg);
			if (num < 1) {
				printf("N should > 0");
				return -1;
			}
			g_in_cfg.over_all_times = num;
			break;
		case 'f':
			strcpy(g_in_cfg.csv_name, optarg);
			break;
		case '?':
		default:
			return -1;
		}
	}

	if (is_opt_t_empty) {
		handle_op_t(str_all_array);
	}
	if (g_in_cfg.roundrobin == true) {
		g_in_cfg.sample.num = 1;
	}
	if (g_in_cfg.device_index == DDR_MONITOR_CNT)
		memset(&g_in_cfg.devices_enable, true, DDR_MONITOR_CNT);
	if (g_in_cfg.port_type == TYPE_CNT)
		memset(&g_in_cfg.virtual_ports_enable, true, TYPE_CNT);
	else if (g_in_cfg.port_type == TYPE_NONE) {
		#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
		g_in_cfg.port_type = TYPE_ALL;
		g_in_cfg.virtual_ports_enable[TYPE_ALL] = true;
		#endif
		#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
		g_in_cfg.port_type = TYPE_CPU;
		g_in_cfg.virtual_ports_enable[TYPE_CPU] = true;
		#endif
	}

	#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	int32_t dev_cnt = get_ddrsys_cnt();
	for (int32_t i = dev_cnt; i < DDR_MONITOR_CNT; i++) {
		g_in_cfg.devices_enable[i] = false;
	}

	#endif
	print_cfg(&g_in_cfg);

	return 1;
}


/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Begin ddr monitoring.
 *
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated sample_data_updated1: desc for sample_data_updated1
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int mon_sys()
{
	int ret = 0;

	ret = start_sample();
	if (ret < 0) {
		printf("Error: start sample failed!\n");
		return -1;
	}

	ret = start_threads(g_tid, &g_show_tid);
	if (ret < 0) {
		printf("Error: start threads failed!\n");
		return -2;
	}

	/* process get blocked here untils threads exit */
	ret = wait_close_threads(g_tid, &g_show_tid);
	if (ret < 0) {
		printf("Error: close threads failed!\n");
	}

	return ret;
}

/**@brief get single monitor_data_t based on sample
*/
int get_single_mondata(monitor_data_t mondata[DDR_MONITOR_CNT], port_t idx_type)
{
	int ret = 0;
	g_in_cfg.port_type = idx_type;

	ret = start_sample();
	if (ret < 0) {
		printf("Error: start sample failed!\n");
		return -1;
	}

	ret = start_threads(g_tid, &g_show_tid);
	if (ret < 0) {
		printf("Error: start threads failed!\n");
		return -2;
	}

	/* process get blocked here untils threads exit */
	ret = wait_close_threads(g_tid, &g_show_tid);
	if (ret < 0) {
		printf("Error: close threads failed!\n");
	}
	for (int idx_mon = 0; idx_mon < DDR_MONITOR_CNT; idx_mon++) {
		if (g_in_cfg.devices_enable[idx_mon] == true)
			/* discard first record, it contains count of last cfg */
			memcpy(&mondata[idx_mon], &g_ddr_info[idx_mon][1], sizeof(monitor_data_t));
	}
	return ret;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief diplay elapsed_us, max_ports's ports info, monitor_attr.
 *
 * @param[in/out] elapsed_us: time elapsed
 * @param[in/out] ports: pointer for port_data_t
 * @param[in/out] ports_cnt: how much ports input
 * @param[in/out] monitor_attr: monitor attr
 * @param[in/out] port_names: ports name
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static void rr_show_monitor_data(uint64_t elapsed_us, port_data_t *ports,
	const int ports_cnt, monitor_attr_t *monitor_attr, const char * port_names[TYPE_CNT + PORTS_FIXED_CNT])
#else
static void rr_show_monitor_data(uint64_t elapsed_us, port_data_t *ports,
	const int ports_cnt, monitor_attr_t *monitor_attr, const char * port_names[TYPE_CNT])
#endif
{
	if (g_in_cfg.cmd_output) {
		if (g_in_cfg.flag_raw)
			cmd_show_monitor_data_raw(elapsed_us, ports, ports_cnt, monitor_attr,
					port_names);
		else {
			cmd_show_monitor_data(elapsed_us, ports, ports_cnt, monitor_attr,
					port_names);
		}
	}

	if (g_in_cfg.csv_output)
		fprintf_monitor_data_fd(g_in_cfg.csv_fd, elapsed_us, ports, ports_cnt,
					monitor_attr,
					port_names);
}

/**
 * @ASIL{B}
 * @NO{S81E25C02I}
 * @brief Show ddr_mon_data using round robin way.
 *
 * @param[in/out] rr_mon_data: monitor_data_t of all types and all devices.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int rr_show_all_types_mondata(monitor_data_t rr_mon_data[TYPE_CNT][DDR_MONITOR_CNT])
{
	int ret = 0;
	uint64_t elapsed_us = 0;
	struct timeval tv;
	gettimeofday(&tv,NULL);
	elapsed_us = (tv.tv_sec - g_tv.tv_sec)*1000000 + tv.tv_usec - g_tv.tv_usec; /* usecs */

	int i_type, i_mon, i_port;
	uint32_t *p_u32 = NULL, *p_u32_end = NULL, *p_u32_dst = NULL;
	monitor_attr_t monitor_attr;
	monitor_data_t *monitor_data = NULL;
	int ports_cnt = g_in_cfg.virt_ports_cnt;
	#if  defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
	const char *port_names[TYPE_CNT + PORTS_FIXED_CNT] = {NULL};
	port_data_t ports[TYPE_CNT + PORTS_FIXED_CNT];
	#else
	const char *port_names[TYPE_CNT] = {NULL};
	port_data_t ports[TYPE_CNT];
	#endif

	if (rr_mon_data == NULL) {
		ret = -1;
		goto err;
	}
	memset(ports, 0, sizeof(ports));
	memset(&monitor_attr, 0, sizeof(monitor_attr_t));

	for (i_type = 0, i_port = 0; i_type < TYPE_CNT; i_type++) {
		if (false == g_in_cfg.virtual_ports_enable[i_type])
			continue;

		port_names[i_port] = g_ports_name[i_type];
		for (i_mon = 0; i_mon < DDR_MONITOR_CNT; i_mon++) {
			if (false == g_in_cfg.devices_enable[i_mon]) {
				continue;
			}

			monitor_data = &rr_mon_data[i_type][i_mon];
			if (monitor_data == NULL) {
				ret = -1;
				goto err;
			}

			/* copy ports info */
			p_u32 = (uint32_t *)monitor_data->port_data;
			#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
			p_u32_end = (uint32_t *)(monitor_data->port_data +
						 PORTS_PER_SYS);
			p_u32_dst = (uint32_t *)(ports + i_port);
			#else
			p_u32_end = (uint32_t *)(monitor_data->port_data +
						 PORTS_PER_SYS);
			p_u32_dst = (uint32_t *)(ports + i_port);
			#endif
			if (p_u32 == NULL || p_u32_end == NULL || p_u32_dst == NULL) {
				ret = -1;
				goto err;
			}
			do {
				*p_u32_dst += *p_u32;
				p_u32++;
				p_u32_dst++;
			} while (p_u32 < p_u32_end);

			/* sum monitor_attr */
			p_u32 = (uint32_t *)(&monitor_data->monitor_attr);
			p_u32_end = (uint32_t *)(&monitor_data->monitor_attr + 1);
			p_u32_dst = (uint32_t *)&monitor_attr;
			do {
				*p_u32_dst += *p_u32;
				p_u32++;
				p_u32_dst++;
			} while (p_u32 < p_u32_end);

			#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
			/* sum fixed port data */
			p_u32 = (uint32_t *)(&monitor_data->port_data[PORTS_PER_SYS]);
			p_u32_end = (uint32_t *)(&monitor_data->port_data[PORTS_READ_CNT_J6B]);
			p_u32_dst = (uint32_t *)(ports + ports_cnt);
			do {
				*p_u32_dst += *p_u32;
				p_u32++;
				p_u32_dst++;
			} while (p_u32 < p_u32_end);
			#endif
		} /* i_mon */
		i_port++;
	} /* i_type */

	if (monitor_data == NULL) {
		ret = -1;
		goto err;
	}
	/* average */
	/* average mon attr*/
	p_u32 = (uint32_t *)&monitor_data->monitor_attr;
	p_u32_end =
		(uint32_t *)(&monitor_data->monitor_attr + 1);
	p_u32_dst = (uint32_t *)&monitor_attr;
	do {
		*p_u32 /= ports_cnt;
		p_u32++;
	} while (p_u32 < p_u32_end);
	#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	/* get average for j6b extra read_ports*/
	p_u32 = (uint32_t *)(ports + ports_cnt);
	p_u32_end =
		(uint32_t *)(ports + ports_cnt + PORTS_FIXED_CNT);
	p_u32_dst = (uint32_t *)&monitor_attr;
	do {
		*p_u32 /= ports_cnt;
		p_u32++;
	} while (p_u32 < p_u32_end);

	/* set fixed ports */
	for (int i = ports_cnt; i < PORTS_FIXED_CNT + ports_cnt; i++) {
		port_names[i] = g_fixed_ports_name[i - ports_cnt];
	}
	ports_cnt += PORTS_FIXED_CNT;
	#endif


	rr_show_monitor_data(elapsed_us, ports, ports_cnt, &monitor_attr, port_names);

err:
	return ret;
}

/**
 * @NO{S81E25C02I}
 * @ASIL{B}
 * @brief Begin ddr sys monitor using time roundrobin method.
 *
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int mon_sys_roundrobin()
{
	int ret = 0;
	int i = 0;
	port_t idx_type = 0;
	monitor_data_t rr_mon_data[TYPE_CNT][DDR_MONITOR_CNT];
	g_in_cfg.rr_times = 1;
	g_in_cfg.sample.num = 2; /* read 2, discard first*/

	for (i = 0; i < g_in_cfg.over_all_times; i++) {
		for (idx_type = 0; idx_type < TYPE_CNT; idx_type++) {
			if (false == g_in_cfg.virtual_ports_enable[idx_type]) {
				continue;
			}
			ret = get_single_mondata(rr_mon_data[idx_type], idx_type);
			if (ret < 0)
				return -1;
		}

		ret = rr_show_all_types_mondata(rr_mon_data);
		if (ret < 0)
			return -2;
	}

	return 0;
}

/**
 * @NO{SxxExxCxx}
 * @ASIL{B}
 * @brief Run a group of args.
 *
 * @param[in/out] argc: Arg count.
 * @param[in/out] argv: Arg values.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int main(int argc, char *argv[])
{
	int ret = 0;
	int i = 0;

	ret = option_parse(argc, argv);
	if (!ret) {
		return 0;
	} else if (ret < 0) {
		printf("Error: Invalid arguments.\n");
		#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
		usage();
		#endif
		return -1;
	}

	if (argc < 3) {
		printf("Error: Too few arguments\n");
		return -1;
	}

	if (g_in_cfg.csv_output) {
		g_in_cfg.csv_fd = fopen(g_in_cfg.csv_name, "w");
		if (g_in_cfg.csv_fd == NULL) {
			printf("Error: Open csv output failed!\n");
			return -1;
		}
		print_header_fd(g_in_cfg.csv_fd);
	}

	if (NULL == malloc_g_merged_thread_data()) {
		printf("Error: malloc g_merged_thread_data failed!\n");
		return -ENOSPC;
	}

	ret = open_devices(g_in_cfg.devices_enable);
	if (ret < 0) {
		printf("Error: Open failed!\n");
		return -1;
	}

	gettimeofday(&g_tv,NULL);

	if (g_in_cfg.roundrobin) {
		mon_sys_roundrobin();
	} else {
		mon_sys();
	}

	/* inform driver to stop */
	for (i = 0; i < DDR_MONITOR_CNT; i++) {
		if (false == g_in_cfg.devices_enable[i])
			continue;
		ret = ioctl(g_ddrmonitor_fd[i], IOCTL_DDR_MONITOR_STOP);
		if (ret < 0)
			perror("stop sample failed");
	}

	/* close the output csv if present */
	if (g_in_cfg.csv_fd != NULL) {
		fclose(g_in_cfg.csv_fd);
		printf("file %s closed\n", g_in_cfg.csv_name);
	}
	free_g_merged_thread_data();
	/* close device */
	close_devices();
	return ret;
}
