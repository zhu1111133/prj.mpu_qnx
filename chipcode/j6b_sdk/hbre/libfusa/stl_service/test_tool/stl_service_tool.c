//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * SPDX-License-Identifier: LicenseRef-HorizonRobotics-Proprietary
 */
#if defined(__linux__)
#include <sys/time.h>
#include "logging.h"
#include "../src/test_libs.h"
#endif
#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <signal.h>
#include <regex.h>
#include <sys/ioctl.h>
#include <sys/file.h>
#include <fcntl.h>
#include "diag_lib.h"
#include "diaglib.h"
#include "diag_lib_internal.h"
#include "diag_lib_osal.h"

#include "stl_service_config.h"
#include "stl_service.h"

#include <string.h>

#define IOCS_SET_INJECT_FLAG                    _IOWR(FUSA_STL_MAGIC, 0x83, int)

typedef struct {
    int moduleid;
    int eventid;
    char event_level[32];
    char event_status[32];
    int fchmid;
    int fchm_err_code;
} diag_info_t;

static int parse_log(const char *log, diag_info_t *info) {
    const char *pattern = "([0-9]+)-([0-9]+)-([A-Za-z]+)-([A-Za-z]+) *\\(([0-9]+), *([0-9]+)";
    regex_t regex;
    regmatch_t matches[7];

    if (regcomp(&regex, pattern, REG_EXTENDED) != 0) {
        fprintf(stderr, "Failed to compile regex.\n");
        return -1;
    }

    int status = regexec(&regex, log, 7, matches, 0);
    if (status == 0) {
        char buf[64];
        printf("\n");
        printf("## ======================================================================================== ##\n");
        printf("##                                   *** Log Info ***                                       ##\n");
        printf("## ======================================================================================== ##\n");

        // moduleid
        snprintf(buf, matches[1].rm_eo - matches[1].rm_so + 1, "%s", log + matches[1].rm_so);
        info->moduleid = atoi(buf);

        // eventid
        snprintf(buf, matches[2].rm_eo - matches[2].rm_so + 1, "%s", log + matches[2].rm_so);
        info->eventid = atoi(buf);

        // event_level
        snprintf(info->event_level, matches[3].rm_eo - matches[3].rm_so + 1, "%s", log + matches[3].rm_so);

        // event_status
        snprintf(info->event_status, matches[4].rm_eo - matches[4].rm_so + 1, "%s", log + matches[4].rm_so);

        // fchmid
        snprintf(buf, matches[5].rm_eo - matches[5].rm_so + 1, "%s", log + matches[5].rm_so);
        info->fchmid = atoi(buf);

        // fchm_err_code
        snprintf(buf, matches[6].rm_eo - matches[6].rm_so + 1, "%s", log + matches[6].rm_so);
        info->fchm_err_code = atoi(buf);

        regfree(&regex);
        return 0;
    } else {
        regfree(&regex);
        return -1;
    }
}

#ifdef __QNX__
#define USER_STL_ALL 23
uint16_t user_module_list[USER_STL_ALL] = {ModuleId_Emmc0, ModuleId_Timer0, ModuleId_Timer1, ModuleId_Timer3, ModuleId_Timer4, ModuleId_Timer5, 
                            ModuleId_Vdsp0, ModuleId_Mailbox3, ModuleId_Mailbox4, ModuleId_Hwspinlock1, ModuleId_Hwspinlock2,
                            ModuleId_Mdma2, ModuleId_Mdma3, ModuleId_Gmac1, ModuleId_Gmac2, ModuleId_Spi0, ModuleId_Xpcs0, ModuleId_Xpcs1,
                            ModuleId_Gpio0, ModuleId_Gpio1, ModuleId_Gpio2, ModuleId_Gpio3};
uint8_t stl_location_module_id(uint16_t module_id) {
    int32_t i;

    for (i = 0; i < USER_STL_ALL; i++) {
        if (user_module_list[i] != module_id) {
            continue;
        }
        return (uint8_t)USER_SPACE_LOC;
    }
    return (uint8_t)KERNEL_SPACE_LOC;
}

/**
* @NO{S20E02C01I}
* @brief Set period_permit
*
* @param[in] period_permit
* @param[out] None
*
* @retval "= 0": success
* @retval "< 0": Failure
*
* @data_read None
* @data_updated None
*
* @callgraph
* @callergraph
* @design
*/
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_set_period_permit(struct diaglib_period_permit *permit_info)
{
    int32_t fd;
    int32_t ret;
    if ((fd = open("/dev/diag_dev", (int32_t)O_RDWR)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }

    struct diaglib_period_permit permit_info_to;
    permit_info_to.all_period_permit = permit_info->all_period_permit;
    permit_info_to.period_time = permit_info->period_time;
    permit_info_to.module_id = permit_info->module_id;
    permit_info_to.module_permit = permit_info->module_permit;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_SET_PERIOD_PERMIT, &permit_info_to, sizeof(struct diaglib_period_permit));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev error, IOCS_SET_PERIOD_PERMIT\n");
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}
#else
extern int32_t diag_set_period_permit(struct diaglib_period_permit *permit_info);
#endif

static void help_info(void)
{
    (void)fprintf(stderr,
        "  -F <function num> Based on parameter selection function  (Range:1~15)\n"
        "        1:  --Inject hardware error \n"
        "              #Example: stl_service_tool -F 1 -m 1 -f 21 -c 2 \n"
        "  -m  :Module_id  (Range:1~more)\n"
        "  -e  :Event_id  (Range:1~56)\n"
        "  -f  :Fchm_id  (Range:1~22)\n"
        "  -c  :Fchm_err_code  (Range:1~more)\n"
        "  -s  :Error source id  (Range:0~more)\n"
        "  -n  :The number (Send event or Inject error)(Range:1~more)\n"
        "  -T  :STL period check time (Range:50~more (ms)\n"
        "  -C  :The answer core of fusa interrupt\n"
        "        0:  --Acore interrupt\n"
        "        1:  --Rcore interrupt\n"
        "  -l  :Event_level  (Range:1~2)\n"
        "        1:  --NCF_LEVEL\n"
        "        2:  --CF_LEVEL\n"
        "  -t  :Event_status  (Range:1~2)\n"
        "        1:  --EventStaSuccess\n"
        "        2:  --EventStaFail\n"
        "  -o  :Switch  (Range:1~2)\n"
        "        1:  --Turn on\n"
        "        2:  --Turn off\n");
}

static void usage(char *progname)
{
    (void)fprintf(stderr,
        "\npara: %s [options]\n\n"
        "  -F <function num> Based on parameter selection function  (Range:1~15)\n"
        "        1:  --Inject hardware error \n"
        "              #Example: stl_service_tool -F 1 -m 1 -f 21 -c 2 \n"
        "  -m  :Module_id  (Range:1~more)\n"
        "  -e  :Event_id  (Range:1~56)\n"
        "  -f  :Fchm_id  (Range:1~22)\n"
        "  -c  :Fchm_err_code  (Range:1~more)\n"
        "  -s  :Error source id  (Range:0~more)\n"
        "  -n  :The number (Send event or Inject error)(Range:1~more)\n"
        "  -T  :STL period check time (Range:50~more (ms)\n"
        "  -C  :The answer core of fusa interrupt\n"
        "        0:  --Acore interrupt\n"
        "        1:  --Rcore interrupt\n"
        "  -l  :Event_level  (Range:1~2)\n"
        "        1:  --NCF_LEVEL\n"
        "        2:  --CF_LEVEL\n"
        "  -t  :Event_status  (Range:1~2)\n"
        "        1:  --EventStaSuccess\n"
        "        2:  --EventStaFail\n"
        "  -o  :Switch  (Range:1~2)\n"
        "        1:  --Turn on\n"
        "        2:  --Turn off\n",
        progname);
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM
static int32_t diag_transfer_diag_driver_msg(uint16_t module_id, uint16_t event_id, uint8_t event_level,uint8_t event_status,
    uint16_t fchm_id, uint16_t fchm_err_code, uint32_t fchm_fault_sequence, uint8_t send_type, uint32_t send_num)
{
    struct diag_test_arg msg;
    int32_t fd;
    int32_t ret;

    if ((fd = open("/dev/diag_test_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }
    msg.module_id = module_id;
    msg.event_id = event_id;
    msg.event_level = event_level;
    msg.event_status = event_status;
    msg.fchm_id = fchm_id;
    msg.fchm_err_code = fchm_err_code;
    msg.fchm_fault_sequence = fchm_fault_sequence;
    msg.send_type = send_type;
    msg.send_num = send_num;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_TRANSFER_TEST, &msg, sizeof(struct diag_test_arg));
    if (ret < 0) {
        pr_err("osal_ioctl diag test dev error, ret:%d\n", ret);
        close(fd);
        return ret;
    }

    close(fd);
    return 0;
}

struct inject_fusa_fg {
    uint16_t module_id;
    int8_t get_inject_flag;
};
static int32_t driver_inject_error_set_flag(uint16_t module_id, int8_t get_inject_flag)
{
    int32_t fd;
    int32_t ret;
    struct inject_fusa_fg get_flag = {0};

    /* kernel space stl inject */
    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -2;
    }
    get_flag.module_id = module_id;
    get_flag.get_inject_flag = get_inject_flag;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_SET_INJECT_FLAG, &get_flag, sizeof(struct inject_fusa_fg));
    if (ret < 0) {
        pr_err("ioctl diag dev IOCS_SET_INJECT_FLAG error, ret:%d\n", ret);
        close(fd);
        return -3;
    }
    close(fd);
    return 0;
}

static int32_t driver_inject_error(uint16_t module_id, uint16_t source_id, uint16_t fchm_id, uint16_t fchm_err_code, uint16_t err_bit)
{
    struct stl_inject_info inject_info;
    int32_t fd;
    int32_t ret;

    pr_warn("Kernel stl_inject begin inject hardware error, module_id %d, source_Id:%d, magic1_id %d, magic2_id %d, begin inject error\n", module_id, source_id, fchm_id, fchm_err_code);
    /* kernel space stl inject */
    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -2;
    }

    inject_info.module_id = module_id;
    inject_info.source_id = source_id;
    inject_info.fchm_id = fchm_id;
    inject_info.fchm_err_code = fchm_err_code;
    inject_info.err_bit = err_bit;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_INJECT_ERR_INFO, &inject_info, sizeof(struct stl_inject_info));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_INJECT_ERR_INFO error, ret:%d\n", ret);
        close(fd);
        return -3;
    }
    close(fd);
    return 0;
}

static int32_t diag_debug_switch(int32_t debug_switch)
{
    int32_t debugswitch = debug_switch;
    int32_t fd;
    int32_t ret;

    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -2;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_DEBUG_SWITCH, &debugswitch, sizeof(int32_t));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_DEBUG_SWITCH error, ret:%d\n", ret);
        close(fd);
        return -3;
    }
    close(fd);
    return 0;
}

static int32_t diag_print_switch(int32_t print_switch)
{
    int32_t printswitch = print_switch;
    int32_t fd;
    int32_t ret;

    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -2;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_PRINT_SWITCH, &printswitch, sizeof(int32_t));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_PRINT_SWITCH error, ret:%d\n", ret);
        close(fd);
        return -3;
    }
    close(fd);
    return 0;
}

static int32_t stl_service_inject_error(uint16_t module_id, uint16_t source_id, uint16_t fchm_id, uint16_t fchm_err_code, uint16_t err_bit, int8_t get_inject_flag)
{
    struct user_stl_func stl_info = { 0 };
    uint8_t stl_loc;
    int32_t ret;

    (void)driver_inject_error_set_flag(module_id, get_inject_flag);
    stl_loc = stl_location_module_id(module_id);
    /* user space stl inject */
    if (stl_loc == USER_SPACE_LOC) {
        pr_warn("user_stl_inject begin inject hardware error, module_id:%d\n", module_id);
        stl_info.module_id = module_id;
        stl_info.fchm_info.fchm_id = fchm_id;
        stl_info.fchm_info.fchm_err_code = fchm_err_code;
        stl_info.source_id = source_id;
        stl_info.err_bit = err_bit;
#if defined(__QNX__)
        int32_t fd = 0;
        fd = open(STL_SERVICE_FILE, O_RDWR);
        if (fd < 0) {
            pr_err("[%s, %d] open STL_SERVICE_FILE faild\n", __func__, __LINE__);
            return -1;
        }
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        ret = osal_ioctl(fd, IOCS_INJECT_CB, &stl_info, sizeof(struct user_stl_func));
        if (ret) {
            pr_err("[%s, %d] DIAG_IPC_FILE osal_ioctl failed\n", __func__, __LINE__);
            close(fd);
            return -2;
        }
#else
        ret = hb_send_inject_err(&stl_info);
#endif
        if (0 != ret) {
            pr_err("hb_send_inject_err failed, module_id:%d\n", stl_info.module_id);
            return -1;
        }
        return 0;
    }
    ret = driver_inject_error(module_id, source_id, fchm_id, fchm_err_code, err_bit);
    return ret;
}

int32_t stl_service_get_errcode_count(uint16_t fchm_id, uint16_t fchm_err_code)
{
    struct ncf_count ncf_cnt;
    uint32_t ncf_count;
    int32_t fd;
    int32_t ret;

    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }

    ncf_cnt.fchm_id = fchm_id;
    ncf_cnt.fchm_err_code = fchm_err_code;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_NCF_COUNT_INFO, &ncf_cnt, sizeof(struct ncf_count));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_NCF_COUNT_INFO error, ret:%d\n", ret);
        close(fd);
        return -2;
    }
    ncf_count = ncf_cnt.ncf_cnt;
    close(fd);
    return ncf_count;
}

int32_t stl_get_inject_result(uint16_t module_id, uint16_t event_id, uint8_t event_status,
                                     uint8_t event_level, uint16_t fchm_id, uint16_t fchm_err_code)
{
    struct stl_inject_result inject_info;
    int32_t fd;
    int32_t ret = -1;

    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }
    inject_info.module_id = module_id;
    inject_info.event_id = event_id;
    inject_info.event_status = event_status;
    inject_info.event_level = event_level;
    inject_info.fchm_id = fchm_id;
    inject_info.fchm_err_code = fchm_err_code;
    inject_info.result = -1;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_GET_INJECT_RESULT, &inject_info, sizeof(struct stl_inject_result));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_GET_INJECT_RESULT error, ret:%d\n", ret);
        close(fd);
        return -2;
    }
    close(fd);
    return inject_info.result;
}

int32_t stl_service_dynamics_open_fchm(uint16_t fchm_id)
{
    int32_t fd;
    int32_t ret;
    uint16_t fchmid = fchm_id;

    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_DYNAMIC_FCHM_FUNC, &fchmid, sizeof(uint16_t));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_DYNAMIC_FCHM_FUNC error, ret:%d\n", ret);
        close(fd);
        return -2;
    }
    close(fd);
    return 0;
}


int32_t stl_service_get_register(uint16_t module_id)
{
    struct register_result_g result;
    int32_t fd;
    int32_t ret;

    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }

    result.module_id = module_id;
    result.register_result = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_GET_REGISTER_RESULT, &result, sizeof(struct register_result_g));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_GET_REGISTER_RESULT error:%s, ret:%d\n", strerror(errno), ret);
        close(fd);
        return -2;
    }
    close(fd);
    return result.register_result;
}

struct stl_selfcheck_result {
    uint16_t module_id;
    uint16_t selfcheck_result;
};
int32_t stl_service_get_selfcheck_result(uint16_t module_id)
{
    struct stl_selfcheck_result result;
    int32_t fd;
    int32_t ret;

    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }

    result.module_id = module_id;
    result.selfcheck_result = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_GET_SELFCHECK_RESULT, &result, sizeof(struct stl_selfcheck_result));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_GET_SELFCHECK_RESULT error:%s, ret:%d\n", strerror(errno), ret);
        close(fd);
        return -2;
    }
    close(fd);
    return result.selfcheck_result;
}

int32_t stl_service_get_fusa_info(uint16_t module_id)
{
    uint16_t moduleid = module_id;
    int32_t fd;
    int32_t ret;

    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_GET_MODULE_ERR_INFO, &moduleid, sizeof(uint16_t));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_GET_MODULE_ERR_INFO error, ret:%d\n", ret);
        close(fd);
        return -2;
    }
    close(fd);
    return 0;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_PATH
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF
int main(int argc, char **argv)
{
    struct diaglib_period_permit pinfo = {0};
    int32_t all_period_permit = 0;
    int32_t period_time = 0;
    uint8_t payload[MAX_PAYLOAD_SIZE] = { 0 };
    int32_t register_result = 0;
    int32_t func_arg = 0;
    uint16_t module_id = 0;
    uint16_t event_id = 0;
    uint8_t event_level = 0;
    uint8_t event_status = 0;
    uint16_t source_id = 0;
    uint8_t switch_flag = 0;
    int32_t log_switch = 0;
    int32_t print_switch = 0;
    int32_t debug_switch = 0;
    uint8_t ans_core = 0;
    uint16_t fchm_id = 0;
    uint16_t fchm_err_code = 0;
    uint16_t err_bit = 0;
    int32_t num = 0;
    uint8_t type = 0;
    struct fchm_err fchm_inf = {0};
    int8_t stl_on_location = 0;
    int param_fail = 0;
    int32_t ret = -1;
    int32_t cnt;
    int32_t opt;
    int32_t i = 0;
    uint32_t value;
    int32_t lock_fd = -1;
    const char *lock_file = "/tmp/stl_service_tool.lock";

    for (int j = 0; j < 4; ++j) {
        payload[j] = j;
    }

    for (int i = 1; i < argc; ++i) {
         if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
             help_info();
             return 0;
         }
    }
    if (argc < 3 || strcmp(argv[1], "-log") == 0) {
        diag_info_t info;
        if (parse_log(argv[2], &info) == 0) {
               printf("## %-15s  -Val    -%-20s   %42s\n", "-Ctg", "Description", "##");
               printf("##  %-15s :%-5d   %-20s   %42s\n", "Module", info.moduleid, module_name[info.moduleid], "##");
               printf("##  %-15s :%-5d   %-20s   %42s\n", "Event", info.eventid, event_name[info.eventid], "##");
               printf("##  %-15s :%-5s   NCF: Non-Critical-Fault; CF: Critical-Fault   %19s\n", "Event Level", info.event_level, "##");
               printf("##  %-15s :%-5s   Occur: error has occurred; Fixed: error has been fixed  %9s\n", "Event Status", info.event_status, "##");
               printf("##  %-15s :%-5d   %-20s   %42s\n", "FCHM ID", info.fchmid, fchmid_name[info.fchmid],"##");
               printf("##  %-15s :%-5d %67s\n",  "FCHM ERR CODE", info.fchm_err_code, "##");
               printf("## ======================================================================================== ##\n");
               printf("\n");
           } else {
               printf("Failed to parse log.\n");
           }
           return 0;
    }

    char *optstring = (char *)"m:e:l:t:f:c:s:L:F:o:b:n:y:C:T:";
    while ((opt = getopt(argc, argv, optstring)) != -1) {
        switch(opt) {
            case 'm':
                module_id = (uint16_t)atoi(optarg);
                break;
            case 'e':
                event_id = (uint16_t)atoi(optarg);
                break;
            case 'l':
                event_level = (uint16_t)atoi(optarg);
                break;
            case 't':
                event_status = (uint16_t)atoi(optarg);
                break;
            case 'f':
                fchm_id = (uint16_t)atoi(optarg);
                break;
            case 'c':
                fchm_err_code = (uint16_t)atoi(optarg);
                break;
            case 's':
                source_id = (uint16_t)atoi(optarg);
                break;
            case 'o':
                switch_flag = (uint16_t)atoi(optarg);
                ans_core = (uint16_t)atoi(optarg);
                log_switch = (uint16_t)atoi(optarg);
                print_switch = (uint16_t)atoi(optarg);
                debug_switch = (uint16_t)atoi(optarg);
                all_period_permit = (uint16_t)atoi(optarg);
                break;
            case 'b':
                err_bit = (uint16_t)atoi(optarg);
                break;
            case 'n':
                num = (uint16_t)atoi(optarg);
                break;
            case 'y':
                type = (uint16_t)atoi(optarg);
                break;
            case 'C':
                ans_core = (uint16_t)atoi(optarg);
                break;
            case 'T':
                period_time = (uint16_t)atoi(optarg);
                break;
            case 'L':
                stl_on_location = (uint16_t)atoi(optarg);
                if (stl_on_location != 1 && stl_on_location != 2) {
                    pr_err(" wrong -L para: %d\n", stl_on_location);
                    return -1;
                }
                if (stl_on_location == 1) {
                    pr_err(" stl on user space\n");
                } else {
                    pr_err(" stl on kernel space\n");
                }
                break;
            case 'F':
                func_arg = (uint8_t)atoi(optarg);
                if (func_arg == 1) {
                    pr_info("INJECT HW ERROR!\n");
                } else if (func_arg == 2) {
                    pr_info("GET SELFCHECK RESULT!\n");
                } else if (func_arg == 3) {
                    pr_info("NCF ERR COUNT!\n");
                } else if (func_arg == 4) {
                    pr_info("STL LOAD RESULT!\n");
                } else if (func_arg == 5) {
                    pr_info("SEND HW EVENT!\n");
                } else if (func_arg == 6) {
                    pr_info("SEND SW EVENT!\n");
                } else if (func_arg == 7) {
                    pr_info("ERRCODE_SWITCH!\n");
                } else if (func_arg == 8) {
                    pr_info("OPEN_SUBSYS_FCHM!\n");
                } else if (func_arg == 9) {
                    pr_info("MODULE FUSA INFO!\n");
                } else if (func_arg == 10) {
                    pr_info("PERIOD_CHECK_SWITCH !\n");
                } else if (func_arg == 12) {
                    pr_info("ERRCODE_ANS_CORE!\n");
                } else if (func_arg == 13) {
                    pr_info("DIAG_LOG_PRINT_SWITCH!\n");
                } else if (func_arg == 14) {
                    pr_info("DIAG_SEND_SWITCH!\n");
                } else if (func_arg == 15) {
                    pr_info("DIAG_LOG_DEBUG_SWITCH!\n");
                } else if (func_arg == 100) {
                } else if (func_arg == 101) {
                } else if (func_arg == 102) {
                } else if (func_arg == 103) {
                } else if (func_arg == 104) {
                } else if (func_arg == 105) {
                } else if (func_arg == 106) {
#ifdef __linux__
                } else if (func_arg == 200) {
                    pr_info("Userspace stl resume!\n");
#endif
                } else {
                    pr_err("wrong para, please check!\n");
                    usage(argv[0]);
                    return -1;
                }
                break;
            default:
                param_fail = 1;
                usage(argv[0]);
                break;
            }
    }
    if (param_fail) {
        pr_err("param need to check!\n");
        return -1;
    }

    /* Acquire flock lock to prevent concurrent execution */
    lock_fd = open(lock_file, O_RDWR | O_CREAT, 0666);
    if (lock_fd < 0) {
        pr_warn("Failed to open lock file %s: %s\n", lock_file, strerror(errno));
        return -1;
    }

    /* Try to acquire exclusive lock, block until available */
    if (flock(lock_fd, LOCK_EX) < 0) {
        pr_warn("Failed to acquire lock on %s: %s\n", lock_file, strerror(errno));
        close(lock_fd);
        return -1;
    }

    switch (func_arg) {
    // [INJECT HW]
    case 1: {
        int8_t get_inject_flag;
        if (module_id == 0 || module_id >= ModuleId_Max) {
            pr_err("[INJECT HW]Please input correct moduleid!\n");
            break;
        }
        if (fchm_id == 0) {
            pr_err("[INJECT HW]Please input correct fchm_id!\n");
            break;
        }
        if (fchm_err_code == 0) {
            pr_err("[INJECT HW]Please input correct fchm_err_code!\n");
            break;
        }
        for (i = 0; i <= num; i++) {
            pr_info("[INJECT HW]module_id:%d, magic1_id:%d, magic2_id:%d inject hardware code!\n", module_id, fchm_id, fchm_err_code);
            if (event_id != 0 && event_level != 0)
                get_inject_flag = 1;
            else
                get_inject_flag = 0;
            ret = stl_service_inject_error(module_id, source_id, fchm_id, fchm_err_code, err_bit, get_inject_flag);
            if (ret) {
                pr_err("[INJECT HW]inject_fchm_error failed, ret = %d\n", ret);
                break;
            }
            if (get_inject_flag) {
                usleep(20000);
                ret = 1;
                ret = stl_get_inject_result(module_id, event_id, EventStaFail, event_level, fchm_id, fchm_err_code);
                if (ret == 0) {
                    ret = stl_get_inject_result(module_id, event_id, EventStaSuccess, event_level, fchm_id, fchm_err_code);
                    if (ret == 0) {
                        pr_info("[INJECT HW]stl_get_inject_result successfully!\n");
                    } else {
                        pr_err("[INJECT HW]stl_get_inject_result get EventStaSuccess fail\n");
                        ret = 2;
                    }
                    break;
                } else {
                    pr_err("[INJECT HW]stl_get_inject_result get EventStaFail fail, ret:%d\n", ret);
                    ret = 3;
                }
            }
            usleep(period_time);
        }
        break;
    }
    case 2: {
        if (module_id == 0 || module_id >= ModuleId_Max) {
            pr_err("[SELFCHECK RESULT]Please input correct moduleid, moduleid:%d!\n", module_id);
            break;
        }
        ret = stl_service_get_selfcheck_result(module_id);
        if (ret == 1) {
            pr_info("[SELFCHECK RESULT]module_id:%d selfcheck succ!\n", module_id);
        } else {
            pr_info("[SELFCHECK RESULT]module_id:%d selfcheck failed!\n", module_id);
        }
        break;
    }
    case 3: {
        if (fchm_id == 0 || fchm_id >= FchmId_Mcu) {
            pr_err("[COUNT]Please input correct fchm_id!\n");
            break;
        }
        if (fchm_err_code == 0) {
            pr_err("[COUNT]Please input correct fchm_err_code!\n");
            break;
        }
        cnt = stl_service_get_errcode_count(fchm_id, fchm_err_code);
        if (cnt < 0) {
            pr_err("[COUNT]stl_service_get_errcode_count fail, ret:%d !\n", cnt);
            break;
        }
        pr_info("[COUNT]magic1_id:%d, magic2_id:%d, ncf_count:%d !\n", fchm_id, fchm_err_code, cnt);
        break;
    }
    case 4: {
        if (module_id == 0 || module_id >= ModuleId_Max) {
            pr_err("[Register]Please input correct moduleid!\n");
            break;
        }
        register_result = stl_service_get_register(module_id);
        if (register_result == 0) {
            pr_err("[Register]]The stl of module_id(%d) hasn't been registered!\n", module_id);
            break;
        }
        pr_info("[Register]The stl of module_id(%d) has been registered!\n", module_id);
        break;
    }
    case 5: {
        fchm_inf.fchm_id = fchm_id;
        fchm_inf.fchm_err_code = fchm_err_code;
        fchm_inf.fchm_fault_sequence = 0xffff;
        for (i = 0; i <= num; i++) {
            ret = hb_send_hardware_event(module_id, event_id, event_level, event_status, &fchm_inf);
            if (ret < 0) {
                pr_err("[Send HW]stl_service_get_register fail, ret:%d, num:%d !\n", ret, i);
                break;
            }
            usleep(period_time);
        }
        pr_info("[Send HW] module_id %d, source_Id:%d, magic1_id %d, magic2_id %d send successfully\n", module_id, source_id, fchm_id, fchm_err_code);
        break;
    }
    case 6: {
        for (i = 0; i <= num; i++) {
            ret = hb_send_software_event_payload(module_id, event_id, event_level, event_status, payload);
            if (ret < 0) {
                pr_err("[Send SW]stl_service_get_register fail, ret:%d, num:%d !\n", ret, i);
                break;
            }
            usleep(period_time);
        }
        pr_info("[Send SW]module_id %d, event_id:%d, magic1_id %d, magic2_id %d send successfully!\n", module_id,
            event_id, fchm_id, fchm_err_code);
        break;
    }
    case 7: {
        if (fchm_id == 0 || fchm_id >= FchmId_Mcu) {
            pr_err("[SWITCH_HW]Please input correct fchm_id!\n");
            break;
        }
        if (fchm_err_code == 0) {
            pr_err("[SWITCH_HW]Please input correct fchm_err_code!\n");
            break;
        }
        if (switch_flag == 0 || switch_flag > TURN_OFF_DETECTION) {
            pr_err("[SWITCH_HW]Please input correct switch_flag!\n");
            break;
        }
        ret = hb_set_fchm_error_switch(fchm_id, fchm_err_code, (enum fchm_turn_sta)switch_flag);
        if (ret < 0) {
            pr_err("[SWITCH_HW]hb_set_fchm_error_switch fail, ret:%d !\n", ret);
            break;
        }
        pr_info("[SWITCH_HW] magic1_id(%d) magic2_id(%d) is %s!\n", fchm_id, fchm_err_code, ((switch_flag == TURN_ON_DETECTION) ? "open" : "close"));
        break;
    }
    case 8: {
        if (fchm_id == 0 || fchm_id >= FchmId_Mcu) {
            pr_err("[OPEN_FCHM]Please input correct fchm_id!\n");
            break;
        }
        ret = stl_service_dynamics_open_fchm(fchm_id);
        if (ret < 0) {
            pr_err("[OPEN_FCHM]stl_service_dynamics_open_fchm fail, ret:%d !\n", ret);
            break;
        }
        pr_info("[OPEN_FCHM] fchm_id(%d) dynamics config successfully!\n", fchm_id);
        break;
    }
    case 9: {
        if (module_id == 0 || module_id >= ModuleId_Max) {
            pr_err("[FUSA INFO]Please input correct moduleid!\n");
            break;
        }
        ret = stl_service_get_fusa_info(module_id);
        if (ret < 0) {
            pr_err("[FUSA INFO]stl_service_get_fusa_info fail, ret:%d !\n", ret);
            break;
        }
        pr_info("[FUSA INFO] module_id(%d) get fusa info successfully!\n", module_id);
        break;
    }
    case 10: {
#ifdef __QNX__
        if (all_period_permit == 0 || all_period_permit > 3) 
#else
        if (all_period_permit == 0 || all_period_permit > 2) 
#endif
        {
            pr_err("[SET PERIOD]Please input correct all_period_permit:%d!\n", all_period_permit);
            break;
        }
        pinfo.all_period_permit = all_period_permit;
        pinfo.period_time = 0;
        ret = diag_set_period_permit(&pinfo);
        if (ret < 0) {
            pr_err("[SET PERIOD]diag_set_period_permit failed:%d!\n", all_period_permit);
            break;
        }
        pr_info("[PERIOD CHECK] %s period check func!\n", ((all_period_permit == 1)? "Open":"Close"));
        break;
    }

    case 11: {
        if (period_time < 50) {
            pr_err("[SET PERIOD TIME]Please input correct period_time:%d!\n", period_time);
            break;
        }
        pinfo.all_period_permit = 0;
        pinfo.period_time = period_time;
        ret = diag_set_period_permit(&pinfo);
        if (ret < 0) {
            pr_err("[SET PERIOD TIME]diag_set_period_permit failed:%d!\n", period_time);
            break;
        }
        pr_info("[SET PERIOD TIME] set stl period check time success!\n");
        break;
    }
    case 12: {
        if (fchm_id == 0 || fchm_id >= FchmId_Mcu) {
            pr_err("[ANS_CORE]Please input correct fchm_id!\n");
            break;
        }
        if (fchm_err_code == 0) {
            pr_err("[ANS_CORE]Please input correct fchm_err_code!\n");
            break;
        }
        if (ans_core > RCORE_ANS) {
            pr_err("[ANS_CORE]Please input correct switch_flag!\n");
            break;
        }
        ret = hb_set_fchm_answer_core(fchm_id, fchm_err_code, ans_core);
        if (ret < 0) {
            pr_err("[ANS_CORE]hb_set_fchm_answer_core fail, ret:%d !\n", ret);
            break;
        }
        pr_info("[ANS_CORE] magic1_id(%d) magic2_id(%d) is %s!\n", fchm_id, fchm_err_code, ((ans_core == ACORE_ANS) ? "Acore" : "Rcore"));
        break;
    }
    case 13: {
        if (print_switch != 1 && print_switch != 2) {
            pr_err("[PRINT_SWITCH] print switch failed! log_switch:%d\n", print_switch);
            break;
        }
        ret = diag_print_switch(print_switch);
        if (ret < 0) {
            pr_err("[PRINT_SWITCH] hb_set_fchm_answer_core fail, ret:%d !\n", ret);
            break;
        }
        pr_info("[PRINT_SWITCH] magic1_id(%d) magic2_id(%d) is %s!\n", fchm_id, fchm_err_code, ((ans_core == ACORE_ANS) ? "Acore" : "Rcore"));
        break;
    }
    case 14: {
        if (log_switch != 1 && log_switch != 2) {
            pr_err("[LOG_SWITCH]log_switch failed! log_switch:%d\n", log_switch);
            break;
        }
        ret = diag_send_switch(log_switch);
        if (ret < 0) {
            pr_err("[LOG_SWITCH]hb_set_fchm_answer_core fail, ret:%d !\n", ret);
            break;
        }
        pr_info("[LOG_SWITCH] magic1_id(%d) magic2_id(%d) is %s!\n", fchm_id, fchm_err_code, ((ans_core == ACORE_ANS) ? "Acore" : "Rcore"));
        break;
    }
    case 15: {
        if (debug_switch != 1 && debug_switch != 2) {
            pr_err("[DEBUG_SWITCH] print switch failed! debug_switch:%d\n", debug_switch);
            break;
        }
        ret = diag_debug_switch(debug_switch);
        if (ret < 0) {
            pr_err("[DEBUG_SWITCH] hb_set_fchm_answer_core fail, ret:%d !\n", ret);
            break;
        }
        break;
    }
    // regmap cpu mp4 inject
    case 100: {
        ret = hb_regmap_write(1, 0xA000, 2515718915);
        if (ret) {
            pr_info("100fusa func failed ret:%d!\n", ret);
            break;
        }
        value = hb_regmap_read(1, 0xA004);
        pr_info("100hb_regmap_read value:%d!\n", value);
        if (type == 1)
            value |= (0x1 << 2);
        else
            value |= (0x1 << 3);
        ret = hb_regmap_write(1, 0xA004, value);
        if (ret) {
            pr_info("100fusa func failed ret:%d!\n", ret);
            break;
        }
        break;
    }
    // regmap cpu mp4 clear
    case 101: {
        ret = hb_regmap_write(1, 0xA000, 2515718915);
        if (ret) {
            pr_info("101fusa func failed ret:%d!\n", ret);
            break;
        }
        value = hb_regmap_read(1, 0xA004);
        pr_info("101hb_regmap_read value:%d!\n", value);
        if (type == 1)
            value &= ~(0x1 << 2);
        else
            value &= ~(0x1 << 3);
        ret = hb_regmap_write(1, 0xA004, value);
        if (ret) {
            pr_info("101fusa func failed ret:%d!\n", ret);
            break;
        }
        break;
    }
    // Report event test (External user)
    case 102: {
        for (i = 0; i <= num; i++) {
            ret = hb_diag_send_event(module_id, event_id, event_status);
            if (ret < 0) {
                pr_err("[Send SW]stl_service_get_register fail, ret:%d, num:%d !\n", ret, i);
                break;
            }
        }
        pr_info("[Send SW]module_id %d, event_id:%d, event_status %d send successfully!\n", module_id,
            event_id, event_status);
        break;
    }
    // Report event with payload test (External user)
    case 103: {
        for (i = 0; i <= num; i++) {
            ret = hb_diag_send_event_payload(module_id, event_id, event_status, payload);
            if (ret < 0) {
                pr_err("[Send Event EX]stl_service_get_register fail, ret:%d, num:%d !\n", ret, i);
                break;
            }
        }
        pr_info("[Send Event EX]module_id %d, event_id:%d, event_status %d send successfully!\n", module_id,
            event_id, event_status);
        break;
    }
    // Send driver event test
    case 104: {
        ret = diag_transfer_diag_driver_msg(module_id, event_id, event_level, event_status, fchm_id, fchm_err_code,
            0xffff, type, num);
        if (ret) {
            pr_err("[Send Kernel EVENT]diag_transfer_diag_driver_msg failed!\n");
            break;
        }
        pr_info("[Send Kernel EVENT]module_id %d, event_id:%d, event_status %d send successfully!\n", module_id,
            event_id, event_status);
        break;
    }
    // regmap cpu mp2 inject
    case 105: {
        ret = hb_regmap_write(2, 0xA000, 2515718915);
        if (ret) {
            pr_info("(mp2 inject)fusa func failed ret:%d!\n", ret);
            break;
        }
        value = hb_regmap_read(2, 0xA004);
        pr_info("(mp2 inject)hb_regmap_read value:%d!\n", value);
        if (type == 1)
            value |= (0x1 << 2);
        else
            value |= (0x1 << 3);
        ret = hb_regmap_write(2, 0xA004, value);
        if (ret) {
            pr_info("(mp2 inject)fusa func failed ret:%d!\n", ret);
            break;
        }
        break;
    }
    // regmap cpu mp2 clear
    case 106: {
        ret = hb_regmap_write(2, 0xA000, 2515718915);
        if (ret) {
            pr_info("(mp2 clear)fusa func failed ret:%d!\n", ret);
            break;
        }
        value = hb_regmap_read(2, 0xA004);
        pr_info("(mp2 clear)hb_regmap_read value:%d!\n", value);
        if (type == 1)
            value &= ~(0x1 << 2);
        else
            value &= ~(0x1 << 3);
        ret = hb_regmap_write(2, 0xA004, value);
        if (ret) {
            pr_info("(mp2 clear)fusa func failed ret:%d!\n", ret);
            break;
        }
        break;
    }
#ifdef __linux__
    // resume stl
    case 200:
        user_stl_init(STL_RESUME_STAGE);
        break;
#endif

    default:
        pr_err("[stl tool]wrong func arg:%d!\n", func_arg);
        break;
    }

    /* Release the flock lock */
    if (lock_fd >= 0) {
        flock(lock_fd, LOCK_UN);
        close(lock_fd);
    }

    return ret;
}
