#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <inttypes.h>
#include <sys/iofunc.h>
#include <sys/procfs.h>
#include <sys/resource.h>
#include <secpol/secpol.h>
#include "osal.h"
#include "osal_log_ctx.h"
#include <hobot_diag.h>
#include "initrc.h"
#include "osal_thread.h"

#define MAX_SECPOL_TIMEOUT  100U
#define MAX_SERVICES_TIMEOUT 3000U
#define MAX_SERVICES 100
#define MAX_NAME_LEN 50
#define START_PRIORITY_FLAG_NORMAL  0
#define START_PRIORITY_FLAG_EARLY   1
#define START_PRIORITY_FLAG_LATER   2
#define DEVICE_NAME "/dev/service_ctl"
#define MEM_LOG_PATH "/log/mem/sys/mem.log"
#define PROC_LOG_PATH "/log//mem/proc"
#define LOW_SYSMEM_HANDLE_PATH "/system/bin/low_memory_handle.sh"
#define WAITFOR_TIMEOUT 2500 // waitfor timeout 2500ms
#define VALUE_CHANGED_CODE   (_PULSE_CODE_MINAVAIL + 2)
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define SYSTEM_MEMORY_LIMIT (500UL * 1024 * 1024)
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define SYSTEM_MEMORY_LIMIT (100UL * 1024 * 1024)
#endif
#ifndef SCNu64
#define SCNu64 "llu"
#endif

#ifndef BIT
#define BIT(n) (1UL << (n))
#endif /*BIT*/

#define QNX_USER_UID        1000U
#define QNX_DRIVER_UID      1001U
#define QNX_USER_ATTR       (PROCMGR_ADN_NONROOT|PROCMGR_AOP_ALLOW|PROCMGR_AOP_INHERIT_YES|PROCMGR_AID_EOL)
#define QNX_DRIVER_ATTR     (PROCMGR_ADN_NONROOT|PROCMGR_AOP_ALLOW|PROCMGR_AOP_INHERIT_YES|PROCMGR_AID_MEM_PHYS|PROCMGR_AID_IO|PROCMGR_AID_EOL)
#define INITRC_THREAD_STACK_SIZE    (64 * 1024)

typedef struct send_buf
{
	uint16_t type;
	int32_t value;
    uint16_t count;
} send_buf_t;

typedef union recv_buf {
    struct _pulse  pulse;
    send_buf_t      msg;
} recv_buf_t;

typedef struct Service {
    char name[16];
    char command[256];
    char args[10][128];
    int32_t arg_count;
    int32_t start_priority_flag;
    char dependencies[MAX_SERVICES][MAX_NAME_LEN];
    int32_t dep_count;
    int32_t dependencies_addr[MAX_SERVICES];
    pid_t pid;
    bool is_running;
    bool heartbeat_run_flag;
    bool is_rawoneshot;
    bool is_oneshot;
    bool is_stopped;
    bool is_heartbeat;
    bool is_unmatched;
    int32_t dependents[MAX_SERVICES];
    int32_t dep_count_reverse;
    char waitfor[MAX_NAME_LEN];
    uint64_t waitfor_time;
    char recover_command[MAX_NAME_LEN];
    int32_t recover_arg_count;
    char recover_args[10][50];
    uint32_t affinity;
    uint32_t sched;
    uint32_t priority;
    uint32_t uid;
    uint32_t gid;
    char type_name[MAX_NAME_LEN];
    char board_name[MAX_NAME_LEN];
    pthread_t heartbeat_thread;
    uint64_t limit_mem;
#ifdef RECORD_BOOTTIME
    uint64_t boottime;
#endif
} Service;

typedef struct {
    Service* local_services;
    bool boot_flag;
} ThreadArgs;

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
Service services[MAX_SERVICES];
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t service_count = 0;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
resmgr_connect_funcs_t connect_funcs;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
resmgr_io_funcs_t io_funcs;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
iofunc_attr_t io_attr;
thread_pool_t* tpp;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
thread_pool_attr_t pool_attr;
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct qnx_cdev cdev;
static uint32_t is_monitor = 1U;
static uint32_t is_secure  = 0U;
static uint64_t heartcount = 0U;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static char real_board_name[MAX_NAME_LEN];
static pthread_t services_thread[MAX_SERVICES];
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static pthread_mutex_t mutex_run_state = PTHREAD_MUTEX_INITIALIZER;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static pthread_t monitor_service_thread, control_thread, heartbeat_service_thread;
#ifdef LOW_MEMORY_DETECT
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static pthread_t monitor_memory_thread;
#endif
void start_service(Service *local_services, bool boot_flag);
void stop_service(Service *local_services);
void restart_service(Service *local_services);

static void* thread_start(void* arg) {
    pthread_detach(pthread_self());
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    ThreadArgs* args = (ThreadArgs*)arg;
    start_service(args->local_services, args->boot_flag);
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    free(args);
    return NULL;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
pthread_t start_by_thread(Service* local_services) {
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    ThreadArgs* args = malloc(sizeof(ThreadArgs));
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (!args) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        printf("Failed to allocate memory for ThreadArgs\n");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }

    args->local_services = local_services;
    args->boot_flag = true;

    pthread_t thread;
    pthread_attr_t pattr;
    pthread_attr_init(&pattr);
    pthread_attr_setstacksize(&pattr, INITRC_THREAD_STACK_SIZE);
    int32_t ret = pthread_create(&thread, &pattr, thread_start, args);
    if (ret != 0) {
        printf("pthread_create failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }
    return thread;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
uint64_t parse_size(const char *str) {
    if (str == NULL || *str == '\0') {
        return 0;
    }
    char *endptr;
    //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_02
    //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_02
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
    //coverity[cert_str31_c_violation:SUPPRESS]
    //coverity[cert_err33_c_violation:SUPPRESS]
    uint64_t tmp_value = strtoull(str, &endptr, 10);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    while (*endptr && isspace((unsigned char)*endptr)) {
        endptr++;
    }

    if (strcasecmp(endptr, "B") == 0) {
        return tmp_value;
    } else if (strcasecmp(endptr, "KB") == 0) {
        return tmp_value * 1024ULL;
    } else if (strcasecmp(endptr, "MB") == 0) {
        return tmp_value * 1024ULL * 1024ULL;
    } else if (strcasecmp(endptr, "GB") == 0) {
        return tmp_value * 1024ULL * 1024ULL * 1024ULL;
    } else {
        return 0;
    }
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void print_log_to_file(const char *log_path, const char *format, ...) {
    //coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
    va_list args;
    //coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
    va_start(args, format);
    FILE *log_file = fopen(log_path, "a");
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (log_file) {
        (void)vfprintf(log_file, format, args);
        (void)fclose(log_file);
    } else {
        osal_pr_err("Failed to open log file %s\n", log_path);
    }
    //coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
    va_end(args);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t is_process_alive(pid_t pid) {
    /* if getpgid return -1 and errno is ESRCH, which means The process specified by pid doesn't exist */
    if ((getpgid(pid) == -1) && (errno == ESRCH))
        return 0;

    return 1;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t is_waitfor_done(char* path)
{
    struct stat st;

    if (stat(path, &st) == 0) {
        return 1;
    }

    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void print_status(Service *local_services) {
    printf("Service %s:\n", local_services->name);
    printf("  PID: %d\n", local_services->pid);
    printf("  Running: %d\n", local_services->is_running);
    printf("  Affinity: %d\n", local_services->affinity);
    printf("  Sched: %d %d\n", local_services->sched, local_services->priority);
    printf("  Id: %d %d\n", local_services->uid, local_services->gid);
    printf("  Type: %s\n", local_services->type_name);
    printf("  Limit: %ld\n", local_services->limit_mem);
#ifdef RECORD_BOOTTIME
    printf("  Boottime: %ldms\n", local_services->boottime);
#endif
    printf("  Dependencies: ");
    if (local_services->dep_count == 0) {
        printf("None");
    } else {
        for (int32_t j = 0; j < local_services->dep_count; j++) {
            printf("%s ", local_services->dependencies[j]);
        }
    }
    printf("\n");

    printf("  Depended on by: ");
    if (local_services->dep_count_reverse == 0) {
        printf("None");
    } else {
        for (int32_t j = 0; j < local_services->dep_count_reverse; j++) {
            printf("%s ", services[local_services->dependents[j]].name);
        }
    }
    printf("\n");
    return;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void handle_command(const char *cmd) {
    char operation[16], target[50];
    int32_t recursive = 0;
    (void)sscanf(cmd, "%s %s %d", operation, target, &recursive);

    if (strcmp(operation, "status") == 0) {
        if (strcmp(target, "all") == 0) {
            for (int32_t i = 0; i < service_count; i++) {
                print_status(&services[i]);
            }
        } else {
            for (int32_t i = 0; i < service_count; i++) {
                if (strcmp(services[i].name, target) == 0) {
                    print_status(&services[i]);
                }
            }
        }
    } else if (strcmp(operation, "start") == 0) {
        if (strcmp(target, "all") == 0) {
            for (int32_t i = 0; i < service_count; i++) {
                if (recursive) {
                    restart_service(&services[i]);
                } else {
                    start_service(&services[i], false);
                }
            }
        } else {
            for (int32_t i = 0; i < service_count; i++) {
                if (strcmp(services[i].name, target) == 0) {
                    if (recursive) {
                        restart_service(&services[i]);
                    } else {
                        start_service(&services[i], false);
                    }
                    return;
                }
            }
            printf("Service %s not found.\n", target);
        }
    } else if (strcmp(operation, "stop") == 0) {
        if (strcmp(target, "all") == 0) {
            // send sigterm
            for (int32_t i = 0; i < service_count; i++) {
                stop_service(&services[i]);
            }
            osal_msleep(1000);
            // send sigkill
            for (int32_t i = 0; i < service_count; i++) {
                osal_pr_info("Send SIGKILL to Service %s.\n", services[i].name);
                kill(services[i].pid, SIGKILL);
            }
        } else {
            for (int32_t i = 0; i < service_count; i++) {
                if (strcmp(services[i].name, target) == 0) {
                    if (recursive) {
                        stop_service(&services[i]);
                        osal_msleep(1000);
                        kill(services[i].pid, SIGKILL);
                    } else {
                        if (services[i].is_running) {
                            kill(services[i].pid, SIGKILL);
                            waitpid(services[i].pid, NULL, 0);
                            services[i].is_running = 0;
                            printf("Service %s stopped.\n", services[i].name);
                        }
                    }
                    return;
                }
            }
            printf("Service %s not found.\n", target);
        }
    } else if (strcmp(operation, "close") == 0) {
        is_monitor = 0;
    } else {
        printf("Invalid command: %s\n", cmd);
    }
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t io_write(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb) {
    char buffer[256];
    int32_t nbytes = (int32_t)resmgr_msgread(ctp, buffer, sizeof(buffer), sizeof(msg->i));
    if (nbytes == -1) return errno;
    //coverity[cert_str31_c_violation:SUPPRESS]
    buffer[nbytes] = '\0';

    iofunc_attr_unlock(ocb->attr);
    handle_command(buffer);
    iofunc_attr_lock(ocb->attr);

    // Confirm the write to the client
    _IO_SET_WRITE_NBYTES(ctp, nbytes);
    return EOK;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb) {
    int32_t ret;
    int32_t nbytes;
    char buffer[64];

    ret = snprintf(buffer, sizeof(buffer), "%lu\n", heartcount);
    if (ret <= 0) {
        osal_pr_err("snprintf failed\n");
        return -1;
    }

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    nbytes = strlen(buffer);

    if (ocb->offset >= nbytes) {
        return 0; // EOF
    }

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    int32_t left = nbytes - ocb->offset;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    int32_t to_copy = left > msg->i.nbytes ? msg->i.nbytes : left;

    _IO_SET_READ_NBYTES(ctp, to_copy);
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    MsgReply(ctp->rcvid, to_copy, buffer + ocb->offset, to_copy);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    ocb->offset += to_copy;

    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
    return _RESMGR_NOREPLY;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void *heartbeat_send_thread(void *arg) {
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    char* name = (char*)arg;
    send_buf_t send_data;
    recv_buf_t rec_data;
    int32_t server_coid;

    if ((server_coid = name_open(name, 0)) == -1) { //write service name here
        return NULL;
    }
    while(1) {
        // First send
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        send_data.type = (_IO_MAX+1);
        send_data.value = getpid();
        send_data.count = 1;
        osal_pr_debug("Send hearbeat, pid %d\n", send_data.value);
        if (MsgSend(server_coid, &send_data, sizeof(send_data), &rec_data, sizeof(rec_data)) == -1) {
            name_close(server_coid);
            return NULL;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        // Parse reply message
        if(rec_data.msg.type <= _IO_MAX) {
            MsgError(server_coid, ENOSYS);
            continue;
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        }
        if ((rec_data.msg.type == _IO_MAX + 2) && (rec_data.msg.count == send_data.count + 1) && (rec_data.msg.value == send_data.value)) {
            osal_pr_debug("hearbeat done, pid %d\n", send_data.value);
            //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
        } else {
            osal_pr_err("heartbeat reply msg err\n");
            //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
            //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
        }
        osal_msleep(1000);
        //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
    }
    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    name_close(server_coid);
    //coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
    return NULL;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void *heartbeat_recv_thread(void *arg) {
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    Service *service_ptr = (Service *)arg;
    int32_t rcvid;
    time_t now;
    //coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_02
    //coverity[UNINIT:SUPPRESS], ## violation reason SYSSW_V_CCM_01
    name_attach_t *attach;
    //coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_02
    send_buf_t reply_data;
    recv_buf_t rec_data;
    struct sigevent event;
    struct itimerspec timeout;
    //coverity[cert_str31_c_violation:SUPPRESS]
    //coverity[cert_err33_c_violation:SUPPRESS]
    time_t last_heartbeat_time = time(NULL);
    timer_t timer_id;

    if ((attach = name_attach(NULL, service_ptr->name, 0)) == NULL) {
        osal_pr_err("name_attach failed in %s\n",service_ptr->name);
        return NULL;
    }
    memset(&reply_data, 0, sizeof(reply_data));
    memset(&event, 0, sizeof(event));
    memset(&timeout, 0, sizeof(timeout));
    event.sigev_notify = SIGEV_UNBLOCK;
    //coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_02
    //coverity[UNINIT:SUPPRESS], ## violation reason SYSSW_V_CCM_01
    timer_create(CLOCK_MONOTONIC, &event, &timer_id);
    if (timer_id == -1) {
        //coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_02
        osal_pr_err("timer_create failed in %s\n",service_ptr->name);
        name_detach(attach, 0);
        return NULL;
    }
    timeout.it_value.tv_sec = 1;
    timeout.it_value.tv_nsec = 0;
    //coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
    timeout.it_interval.tv_sec = 0;
    timeout.it_interval.tv_nsec = 0;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    while (service_ptr->is_running || service_ptr->heartbeat_run_flag) {
        timer_settime(timer_id, 0, &timeout, NULL);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        rcvid = MsgReceive(attach->chid, &rec_data, sizeof(rec_data), NULL);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[cert_str31_c_violation:SUPPRESS]
        //coverity[cert_err33_c_violation:SUPPRESS]
        now = time(NULL);
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
        if (rcvid > 0) {
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            if(rec_data.msg.type <= _IO_MAX) {
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                MsgError(rcvid, ENOSYS);
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
                continue;
            }
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            if ((rec_data.msg.type == _IO_MAX + 1) && (rec_data.msg.count == 1) && (rec_data.msg.value == service_ptr->pid)) {
                //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                osal_pr_debug("Recevie hearbeat, pid %d name %s\n", rec_data.msg.value, service_ptr->name);
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
                //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                reply_data.type = _IO_MAX + 2;
                reply_data.count = rec_data.msg.count + 1;
                reply_data.value = rec_data.msg.value;
                MsgReply(rcvid, 0, &reply_data, sizeof(reply_data));
                // Updated last heartbeat time
                last_heartbeat_time = now;
            }
        } else if (rcvid == -1 && errno == ETIMEDOUT) {  // timeout
            osal_pr_err("Msg receive timeout in 1s\n");
        }

        if (now - last_heartbeat_time > 3) {
            osal_pr_err("No heartbeat received for 3 seconds, killing process %d\n", service_ptr->pid);
            stop_service(service_ptr);
            break;
        }
        osal_msleep(1000);
    }
    timer_delete(timer_id);
    name_detach(attach, 0);
    return NULL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static int32_t check_pid_file(const char *filepath) {
    int32_t pid = 0;
    FILE *fp = fopen(filepath, "r");

    if (fp == NULL)
        return -1;

    if (fscanf(fp, "%d", &pid) != 1)
        pid = -2;

    (void)fclose(fp);

    fp = fopen(filepath, "w");
    if (fp != NULL)
        (void)fclose(fp);

    return pid;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t read_sysfs_value(const char *path, char *buf, size_t buflen) {

    if ((buf == NULL)) {
        osal_pr_err("empty buffer!\n");
        return -1;
    }

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        osal_pr_err("Failed to open %s: %s\n", path, strerror(errno));
        return -1;
    }

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    if (fgets(buf, buflen, fp) == NULL) {
        osal_pr_err("Failed to read from %s: %s\n", path, strerror(errno));
        (void)fclose(fp);
        return -1;
    }

    if (strcspn(buf, "\n") >= strlen(buf)) {
        osal_pr_err("empty buffer or error buffer!\n");
        (void)fclose(fp);
        return -1;
    }

    buf[strcspn(buf, "\n")] = '\0';

    (void)fclose(fp);
    return 0;
}


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS], ## violation reason SYSSW_V_17.2_01
//coverity[HIS_CYCLE:SUPPRESS],  ## violation reason SYSSW_V_CYCLE_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_CALLS:SUPPRESS], ## violation reason SYSSW_V_HIS_CALLS_01
void start_service(Service *local_services, bool boot_flag) {
    int32_t ret;
    uint32_t secpol_count = 0U;
    uint32_t runmask;
    uint32_t flags = 0;
    posix_spawnattr_t attr;
    struct sched_param param = {0};
	uint32_t type_id;
    pid_t pid;
    char pidfile_path[256];
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    runmask = BIT(local_services->affinity);
    struct timespec start, now;
    char *exec_args[local_services->arg_count + 1];
#ifdef RECORD_BOOTTIME
    uint64_t record_time;
#endif
    // If this service is running, it seems the depend is already.
    if (local_services->is_running) {
        osal_pr_info("Service %s is already running.\n", local_services->name);
        return;
    }

    // if this time is not boot
    if (boot_flag == false) {
        // Start all depend
        for (int32_t i = 0; i < local_services->dep_count; i++) {
            for (int32_t j = 0; j < service_count; j++) {
                if (strcmp(local_services->dependencies[i], services[j].name) == 0) {
                    start_service(&services[j], false);
                    break;
                }
            }
        }
    }

    // Get Command
    for (int32_t i = 0; i < local_services->arg_count; i++)
        exec_args[i] = local_services->args[i];
    exec_args[local_services->arg_count] = NULL;

    posix_spawnattr_init(&attr);

    if (local_services->affinity != 0xFFFFU) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        flags |= POSIX_SPAWN_EXPLICIT_CPU;
        posix_spawnattr_setxflags(&attr, POSIX_SPAWN_EXPLICIT_CPU);
        ret = pthread_spawnattr_setrunmask_np(&attr, runmask);
        if (ret != 0)
            osal_pr_err("%s posix_spawnattr_setrunmask failed %d\n", local_services->name, runmask);
    }

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (local_services->priority != 0xFFFFU) {
        param.sched_priority = local_services->priority;
    } else {
        param.sched_priority = 10;
        local_services->priority = 10;
    }

    /* dont execute board-not-matched service, set oneshot for not monitoring, set running for boot check */
    if ((local_services->board_name[0] != '\0') && (strcmp(local_services->board_name, real_board_name) != 0)) {
        local_services->is_unmatched = true;
        osal_pr_info("hbinitrc will not execute service %s, because boardinfo is not right[%s %s]",   \
                    local_services->name, local_services->board_name, real_board_name);
        return;
    }

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    flags |= POSIX_SPAWN_SETSCHEDPARAM;

    posix_spawnattr_setxflags(&attr, POSIX_SPAWN_SETSCHEDPARAM);
    ret = posix_spawnattr_setschedparam(&attr, &param);
    if (ret != 0)
        osal_pr_err("%s posix_spawnattr_setschedparam failed %d\n", local_services->name, local_services->priority);

    if (local_services->sched != 0xFFFFU) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        flags |= POSIX_SPAWN_SETSCHEDULER;
        posix_spawnattr_setxflags(&attr, POSIX_SPAWN_SETSCHEDULER);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ret = posix_spawnattr_setschedpolicy(&attr, local_services->sched);
        if (ret != 0)
            osal_pr_err("%s posix_spawnattr_setschedpolicy failed %d\n", local_services->name, local_services->sched);
    }

    if (local_services->uid != 0xFFFFU && local_services->gid != 0xFFFFU) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        flags |= POSIX_SPAWN_SETCRED;
        posix_spawnattr_setxflags(&attr, POSIX_SPAWN_SETCRED);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        ret = posix_spawnattr_setcred(&attr, local_services->uid, local_services->gid);
        if (ret != 0)
            osal_pr_info("%s posix_spawnattr_setcred failed %d %d\n", local_services->name, local_services->uid, local_services->gid);
    }

    if((local_services->type_name[0] != '\0') && (is_secure == 1U)) {
    	type_id = secpol_get_type_id(NULL, local_services->type_name);
        if (type_id == SECPOL_INVALID_TYPE)
            return;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        flags |= POSIX_SPAWN_SETTYPEID;
        ret = posix_spawnattr_setxflags(&attr, POSIX_SPAWN_SETTYPEID);
        ret = posix_spawnattr_settypeid(&attr, type_id);
        if (ret != 0)
            osal_pr_err("%s posix_spawnattr_settypeid failed %s\n", local_services->name, local_services->type_name);
    }

    local_services->heartbeat_run_flag = true;
    if (local_services->is_heartbeat == true) {
        pthread_attr_t pattr;
        pthread_attr_init(&pattr);
        pthread_attr_setstacksize(&pattr, INITRC_THREAD_STACK_SIZE);
        (void)pthread_create(&local_services->heartbeat_thread, &pattr, heartbeat_recv_thread, (void *)local_services);
    }

    // different privilege for different process
    //coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
    if (local_services->uid == QNX_USER_UID) {
        if (procmgr_ability(0, QNX_USER_ATTR) != EOK) {
            perror("procmgr_ability for user noroot failed");
            return;
        }
    } else if (local_services->uid == QNX_DRIVER_UID) {
        if (procmgr_ability(0, QNX_DRIVER_ATTR) != EOK) {
            perror("procmgr_ability for driver noroot failed");
            return;
        }
    }
#ifdef RECORD_BOOTTIME
    if (boot_flag == true)
        record_time = osal_time_get_ns();
#endif
    posix_spawnattr_setxflags(&attr, flags);
    ret = posix_spawn(&local_services->pid, exec_args[0], NULL, &attr, exec_args, NULL);
    if (ret != 0) {
        printf("posix_spawn: %s\n", strerror(ret));
        local_services->is_running = false;
    }

    // waitpid for oneshot son-thread to avoid Zombie
    if (local_services->is_rawoneshot) {
        waitpid(local_services->pid, NULL, 0);
    }

    // waitfor with timeout
    if (local_services->waitfor[0] != '\0') {
        clock_gettime(CLOCK_MONOTONIC, &start);  // record start time
        while (is_waitfor_done(local_services->waitfor) == 0) {
            clock_gettime(CLOCK_MONOTONIC, &now);
            long elapsed_ms = (now.tv_sec - start.tv_sec) * 1000 +
                            (now.tv_nsec - start.tv_nsec) / 1000000;
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            if (elapsed_ms >= local_services->waitfor_time) {
                osal_pr_err("Timeout: File %s not created within %ldms\n", local_services->waitfor, local_services->waitfor_time);
                local_services->is_running = false;
                break;
            }
            osal_usleep(1000);
        }
    }
#ifdef RECORD_BOOTTIME
    if (boot_flag == true)
        local_services->boottime = (osal_time_get_ns() - record_time) / 1000000U;
#endif
    ret = snprintf(pidfile_path, sizeof(pidfile_path), "/tmp/initrc/%d.pid", local_services->pid);
    if (ret <= 0) {
        osal_pr_err("snprintf failed\n");
        return;
    }

    if (local_services->is_rawoneshot) {
        pid = check_pid_file(pidfile_path);
        if (pid > 0) {
            waitpid(local_services->pid, NULL, 0);
            local_services->pid = pid;
            local_services->is_oneshot = false;
            unlink(pidfile_path);
            osal_pr_info("Service: %s Get Pid:%d\n", local_services->name, pid);
        }
    }

    if (!local_services->is_oneshot && local_services->limit_mem != 0U) {
        struct rlimit rl;
        rl.rlim_cur = local_services->limit_mem;
        rl.rlim_max = local_services->limit_mem;

        if (prlimit(local_services->pid, RLIMIT_AS, &rl, NULL) != 0) {
            osal_pr_err("Set service %s prlimit failed\n", local_services->name);
            //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
            goto exit;
        }
    }

    /* get boardinfo */
    if (strcmp(local_services->name, "boardinfo") == 0) {
        if (read_sysfs_value("/sys/class/boardinfo/hw_name", real_board_name, sizeof(real_board_name)) == 0) {
            osal_pr_info("hbinitrc get boardinfo %s\n", real_board_name);
        } else {
            osal_pr_err("hbinitrc get boardinfo failed\n");
        }
    }

    pthread_mutex_lock(&mutex_run_state);
    local_services->is_running = true;
    local_services->heartbeat_run_flag = false;
    if (boot_flag == true) {
        // check if any service depends on this service
        if (local_services->dep_count_reverse != 0) {
            // for every dependent service
            for (int32_t k = 0; k < local_services->dep_count_reverse; k++) {
                bool can_start_flag = true;
                // for every dependent service's all dependencies
                for (int32_t i = 0; i < services[local_services->dependents[k]].dep_count; i++) {
                    if (services[services[local_services->dependents[k]].dependencies_addr[i]].is_running != true) {
                        // if the "all dependencies" is not all running, set the flag to false
                        can_start_flag = false;
                    }
                }
                // check the flag and this dependent service is running or not
                if (can_start_flag == true) {
                    services_thread[local_services->dependents[k]] = start_by_thread(&services[local_services->dependents[k]]);
                }
            }
        }
    }
    pthread_mutex_unlock(&mutex_run_state);

    /* set policy for self */
    if (strcmp(local_services->name, "secpolpush") == 0) {
        ret = -1;
        while ((ret != 0) && (secpol_count < MAX_SECPOL_TIMEOUT)) {
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            ret = secpol_transition_type(NULL, "initrc_t", SECPOL_TYPE_NAME);
            secpol_count++;
            osal_msleep(1);
        }
        local_services->is_oneshot = true;
    }

exit:
    posix_spawnattr_destroy(&attr);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS], ## violation reason SYSSW_V_17.2_01
//coverity[HIS_CYCLE:SUPPRESS],  ## violation reason SYSSW_V_CYCLE_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void stop_service(Service *local_services) {
	pid_t pid = 0;
	uint32_t count = 0U;
	osal_pr_info("Stopping service: %s\n", local_services->name);

	for (int32_t i = 0; i < local_services->dep_count_reverse; i++) {
		int32_t dependent_index = local_services->dependents[i];
		Service *dependent_service = &services[dependent_index];
		if (dependent_service->is_running) {
		stop_service(dependent_service);
		}
	}

	if (!local_services->is_running) {
		osal_pr_info("Service %s is already stopped.\n", local_services->name);
		return;
	}

	kill(local_services->pid, SIGTERM);
	osal_pr_info("Send SIGTERM to Service %s.\n", local_services->name);

	while (pid <= 0) {
		pid = waitpid(local_services->pid, NULL, WNOHANG);
		count++;
		osal_mdelay(1);
		/* send sigterm failed */
		if (count == 20U) {
			kill(local_services->pid, SIGKILL);
			waitpid(local_services->pid, NULL, 0);
			break;
		}
	}

	local_services->is_running = false;
	osal_pr_info("Service %s stopped.\n", local_services->name);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_1_1_violation:SUPPRESS], ## violation reason SYSSW_V_1.1_01
//coverity[misra_c_2012_rule_17_2_violation:SUPPRESS], ## violation reason SYSSW_V_17.2_01
//coverity[HIS_CYCLE:SUPPRESS],  ## violation reason SYSSW_V_CYCLE_01
void restart_service(Service *local_services) {
    if (local_services->is_running) {
        osal_pr_info("Service %s is already running.\n", local_services->name);
        return;
    }

    start_service(local_services, false);
    osal_pr_info("Service %s started.\n", local_services->name);

    for (int32_t i = 0; i < local_services->dep_count_reverse; i++) {
        int32_t dependent_index = local_services->dependents[i];
        Service *dependent_service = &services[dependent_index];
        if (!dependent_service->is_running) {
            restart_service(dependent_service);
        }
    }
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void monitor_service(Service *local_services) {
    if (!local_services->is_running) {
        return;
    }
    int32_t ret = 0;
    int32_t retry_cnt = 0;
    while(1) {
        if (is_process_alive(local_services->pid))
            return;
        retry_cnt++;
        if (retry_cnt > 2) {
            break;
        }
        osal_usleep(1);
    }

    local_services->is_running = false;

    // oneshot no recover
    if (local_services->is_oneshot) {
        osal_pr_info("One-shot service %s will not be restarted.\n", local_services->name);
        return;
    }
    // send fusa
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    size_t copy_len = (strlen(local_services->name) < (MAX_PAYLOAD_SIZE-1)) ? strlen(local_services->name) : (MAX_PAYLOAD_SIZE-1);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_21_15_violation:SUPPRESS], ## violation reason SYSSW_V_21.15_01
    memcpy(payload, local_services->name, copy_len+1);
    osal_pr_info("Ready to send fusa for service %s\n", local_services->name);

    /* dont do anything when reboot */
    if (is_monitor == 0U)
        return;

    waitpid(local_services->pid, NULL, 0);

    (void)diag_send_event_software_payload((uint16_t)ModuleId_Sw_AppInitrc0, (uint16_t)EventId_LostHeartErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);

    // reboot no recover
    if (strcmp(local_services->recover_command, "reboot") == 0) {
        ret = posix_spawn(NULL, "/usr/sbin/reboot", NULL, NULL, NULL, NULL);
        if (ret != EOK) {
            osal_pr_err("posix_spawn for reboot failed\n");
        }
        return;
    }

    // recover command
    if (local_services->recover_command[0] != '\0') {
        char *exec_args[local_services->recover_arg_count + 1];
        for (int32_t i = 0; i < local_services->recover_arg_count; i++) {
            exec_args[i] = local_services->recover_args[i];
        }
        exec_args[local_services->recover_arg_count] = NULL;

        pid_t child_pid;
        ret = posix_spawn(&child_pid, exec_args[0], NULL, NULL, exec_args, NULL);
        if (ret != EOK) {
            osal_pr_err("Service %s's recover failed\n", local_services->name);
        }
    }

    // no command or command will restart
    osal_pr_info("Restarting service: %s %d \n", local_services->name, local_services->pid);
    stop_service(local_services);
    osal_msleep(1000);
    restart_service(local_services);
    (void)diag_send_event_software_payload((uint16_t)ModuleId_Sw_AppInitrc0, (uint16_t)EventId_LostHeartErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaSuccess, payload);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void heartbeat_services() {
    struct sched_param param = {0};
    param.sched_priority = OSAL_THREAD_PRI_IRQ + 5;
    (void)sched_setscheduler(0, SCHED_FIFO, &param);
    while (is_monitor) {
        heartcount++;
        osal_msleep(20);
    }
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void monitor_services() {
    struct sched_param param = {0};
    param.sched_priority = OSAL_THREAD_PRI_MONITOR;
    (void)sched_setscheduler(0, SCHED_FIFO, &param);
    while (is_monitor) {
        osal_msleep(1000);
        /* force call waitpid to avoid zombie process */
        while ((waitpid(-1, NULL, WNOHANG)) > 0) {}
        /* monitor by 1s */
        for (int32_t i = 0; i < service_count; i++) {
            monitor_service(&services[i]);
            osal_msleep(1);
        }
    }
}


//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void print_dependencies() {
    for (int32_t i = 0; i < service_count; i++) {
        osal_pr_info("Service %s depends on: ", services[i].name);
        if (services[i].dep_count == 0) {
            osal_pr_info("None\n");
        } else {
            for (int32_t j = 0; j < services[i].dep_count; j++) {
                osal_pr_info("%s ", services[i].dependencies[j]);
            }
            osal_pr_info("\n");
        }
    }

    for (int32_t i = 0; i < service_count; i++) {
        osal_pr_info("Service %s is depended on by: ", services[i].name);
        if (services[i].dep_count_reverse == 0) {
            osal_pr_info("None\n");
        } else {
            for (int32_t j = 0; j < services[i].dep_count_reverse; j++) {
                osal_pr_info("%s ", services[services[i].dependents[j]].name);
            }
            osal_pr_info("\n");
        }
    }
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
void parse_init_rc(const char *filename) {
    uint32_t ret_val;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open init.rc");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }

    char line[256];
    Service *current_service = NULL;

    while (fgets(line, (int32_t)sizeof(line), file) != NULL) {
        char *line_trimmed = line;
        while (*line_trimmed == ' ' || *line_trimmed == '\t') line_trimmed++;
        if (line_trimmed[0] == '#' || line_trimmed[0] == '\n') continue;
        //coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
        if (strncmp(line_trimmed, "service", 7) == 0) {
            current_service = &services[service_count++];
            char command_with_args[256];
            (void)sscanf(line_trimmed, "service %s %[^\n]", current_service->name, command_with_args);

            strcpy(current_service->command, command_with_args);

            current_service->arg_count = 0;
            char *token = strtok(command_with_args, " ");
            while (token != NULL) {
                //coverity[cert_str31_c_violation:SUPPRESS]
                strcpy(current_service->args[current_service->arg_count++], token);
                token = strtok(NULL, " ");
            }

            current_service->dep_count = 0;
            current_service->is_oneshot = false;
            current_service->is_rawoneshot = false;
            current_service->is_heartbeat = false;
            current_service->is_unmatched = false;
            current_service->dep_count_reverse = 0;
            current_service->affinity = 0xFFFFU;
            current_service->sched    = 0xFFFFU;
            current_service->priority = 0xFFFFU;
            current_service->uid      = 0xFFFFU;
            current_service->gid      = 0xFFFFU;
            current_service->start_priority_flag = START_PRIORITY_FLAG_NORMAL;
        } else if ((strncmp(line_trimmed, "class", 5) == 0) && (current_service != NULL)) {
            //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_02
            char class[MAX_NAME_LEN];
            (void)sscanf(line_trimmed, "class %s", class);
            //coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
            if (strncmp(class, "early", 5) == 0) {
                current_service->start_priority_flag = START_PRIORITY_FLAG_EARLY;
            } else if (strncmp(class, "later", 5) == 0) {
                current_service->start_priority_flag = START_PRIORITY_FLAG_LATER;
            }
        }
    }
    rewind(file);
    service_count = 0;
    while (fgets(line, (int32_t)sizeof(line), file) != NULL) {
        char *line_trimmed = line;
        while (*line_trimmed == ' ' || *line_trimmed == '\t') line_trimmed++;  // 去除前导空格

        if (line_trimmed[0] == '#' || line_trimmed[0] == '\n') continue;
        //coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
        if (strncmp(line_trimmed, "service", 7) == 0) {
            current_service = &services[service_count++];
        } else if ((strncmp(line_trimmed, "depend", 6) == 0) && (current_service != NULL)) {
            char dependency[MAX_NAME_LEN];
            (void)sscanf(line_trimmed, "depend service %s", dependency);
            for (int32_t i = 0; i < MAX_SERVICES; i++) {
                if (strcmp(dependency, services[i].name) == 0 && \
                    services[i].start_priority_flag == current_service->start_priority_flag) {
                    strcpy(current_service->dependencies[current_service->dep_count], dependency);
                    current_service->dep_count++;
                    services[i].dependents[services[i].dep_count_reverse] = service_count - 1;
                    services[i].dep_count_reverse++;
                    break;
                }
            }
        } else if ((strncmp(line_trimmed, "oneshot", 7) == 0) && (current_service != NULL)) {
            current_service->is_oneshot = true;
            current_service->is_rawoneshot = true;
        } else if ((strncmp(line_trimmed, "heartbeat", 9) == 0) && (current_service != NULL)) {
            current_service->is_heartbeat = true;
        } else if ((strncmp(line_trimmed, "affinity", 8) == 0) && (current_service != NULL)) {
            (void)sscanf(line_trimmed, "affinity %d", &current_service->affinity);
        } else if ((strncmp(line_trimmed, "sched", 5) == 0) && (current_service != NULL)) {
            (void)sscanf(line_trimmed, "sched %d %d", &current_service->sched, &current_service->priority);
        } else if ((strncmp(line_trimmed, "id", 2) == 0) && (current_service != NULL)) {
            (void)sscanf(line_trimmed, "id %d %d", &current_service->uid, &current_service->gid);
        } else if ((strncmp(line_trimmed, "waitfor", 7) == 0) && (current_service != NULL)) {
            char waitfor[MAX_NAME_LEN];
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
            ret_val = sscanf(line_trimmed, "waitfor %255s %" SCNu64, waitfor, &current_service->waitfor_time);
            strcpy(current_service->waitfor, waitfor);
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            if (ret_val == 1) {
                current_service->waitfor_time = WAITFOR_TIMEOUT;
            }
        } else if ((strncmp(line_trimmed, "recover", 7) == 0) && (current_service != NULL)) {
            char recover[MAX_NAME_LEN];
            (void)sscanf(line_trimmed, "recover %[^\n]", recover);
            strcpy(current_service->recover_command, recover);
            current_service->recover_arg_count = 0;
            char *token = strtok(recover, " ");
            while (token != NULL) {
                strcpy(current_service->recover_args[current_service->recover_arg_count++], token);
                token = strtok(NULL, " ");
            }
        } else if ((strncmp(line_trimmed, "type", 4) == 0) && (current_service != NULL)) {
            char type[MAX_NAME_LEN];
            (void)sscanf(line_trimmed, "type %[^\n]", type);
            strcpy(current_service->type_name, type);
        } else if ((strncmp(line_trimmed, "limit", 5) == 0) && (current_service != NULL)) {
            char tmp_limit[16];
            (void)sscanf(line_trimmed, "limit %s", tmp_limit);
            current_service->limit_mem = parse_size(tmp_limit);
        } else if ((strncmp(line_trimmed, "board", 5) == 0) && (current_service != NULL)) {
            char board_name[MAX_NAME_LEN];
            (void)sscanf(line_trimmed, "board %[^\n]", board_name);
            strcpy(current_service->board_name, board_name);
        }
    }

    for(int32_t i = 0;i < service_count;i++) {
        Service temp_service = services[i];
        for(int32_t j = 0; j < temp_service.dep_count; j++) {
            for(int32_t k = 0; k < service_count; k++) {
                if (strcmp(services[k].name, temp_service.dependencies[j]) == 0) {
                    services[i].dependencies_addr[j] = k;
                    break;
                }
            }
        }
    }

    (void)fclose(file);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void start_service_by_priority(int32_t priority) {
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    int32_t wait_timeout = MAX_SERVICES_TIMEOUT;

    for (int32_t i = 0; i < service_count; i++) {
        // check the priority
        if (services[i].start_priority_flag != priority) {
            continue;
        }
        if (services[i].dep_count == 0) {
            // start the service
            services_thread[i] = start_by_thread(&services[i]);
        }
    }

    // begin wait all this group's services start
    for (int32_t i = 0; i < service_count; i++) {
        if (services[i].start_priority_flag != priority) {
            continue;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        wait_timeout = MAX_SERVICES_TIMEOUT;
        /* don't waitfor board unmatched service */
        while ((services[i].is_running != true) && (wait_timeout != 0) && (services[i].is_unmatched == false)) {
            wait_timeout --;
            osal_msleep(1);
        }
        if (wait_timeout == 0) {
            osal_pr_info("Service %s(%d) start not in default timeout\n", services[i].name, i);
        }
    }
}

#ifdef LOW_MEMORY_DETECT
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void *monitor_proc_memory(void *arg) {
    int32_t ret;
    char proc_path[32];
    char tmp_log_path[64];
    while(1) {
        for (int32_t i = 0; i < service_count; i++) {
            if (!services[i].is_oneshot && services[i].is_running) {
                ret = snprintf(proc_path, sizeof(proc_path), "/proc/%d/ctl", services[i].pid);
                if (ret <= 0) {
                    osal_pr_err("snprintf failed\n");
                    continue;
                }

                int32_t proc_fd = open(proc_path, O_RDONLY);
                if (proc_fd == -1) {
                    osal_pr_err("open %s failed", proc_path);
                    continue;
                }

                procfs_info proc_info;
                //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
                if (devctl(proc_fd, DCMD_PROC_INFO, &proc_info, sizeof(proc_info), NULL) == -1) {
                    osal_pr_err("devctl %s failed", proc_path);
                    close(proc_fd);
                    continue;
                }

                ret = snprintf(tmp_log_path, sizeof(tmp_log_path), "%s/%d_%s.log", PROC_LOG_PATH, services[i].pid, services[i].name);
                if (ret <= 0) {
                    osal_pr_err("snprintf failed\n");
                    continue;
                }
                print_log_to_file(tmp_log_path, "%ld\n", (uint64_t)proc_info.private_mem);
                close(proc_fd);
            }
        }
        osal_msleep(1000);
    }
    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_0
	return NULL;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void *write_log_thread_func(void *arg) {
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    int32_t log_handle = *(int32_t *)arg;
    uint64_t current_val;
    while (1) {
		if ((current_val = procmgr_value_current(log_handle)) == ~(uint64_t)0) {
			osal_pr_err("procmgr_value_current failed\n");
		} else {
			print_log_to_file(MEM_LOG_PATH, "%ld\n", current_val);
		}
        osal_msleep(1000);
	}
    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return NULL;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void *monitor_allmemory_thread(void *arg) {
    //coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    int32_t log_mode = *(int32_t *)arg;
    int32_t sys_mem_chid, sys_mem_coid, rc, handle;
	struct sigevent sys_mem_event;
    struct _pulse sys_mem_msg;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    uint64_t trigger_value = SYSTEM_MEMORY_LIMIT;
    uint64_t current = 0;
    pthread_t write_syslog_thread, write_proclog_thread;

	sys_mem_chid = ChannelCreate(0);
    if (sys_mem_chid == -1) {
        osal_pr_err("monitor_system_memory ChannelCreate failed\n");
        return NULL;
    }

	sys_mem_coid = ConnectAttach(0, 0, sys_mem_chid, _NTO_SIDE_CHANNEL, 0);
    if (sys_mem_coid == -1) {
        osal_pr_err("monitor_system_memory ConnectAttach failed\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
        goto exit_channal;
    }

	SIGEV_PULSE_INIT(&sys_mem_event, sys_mem_coid, -1, VALUE_CHANGED_CODE, 0);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    SIGEV_MAKE_UPDATEABLE(&sys_mem_event);

	if (MsgRegisterEvent(&sys_mem_event, SYSMGR_COID) == -1) {
		osal_pr_err("MsgRegisterEvent Failed\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
        goto exit_connect;
	}

	if ((handle = procmgr_value_notify_add(PROCMGR_VALUE_FREE_MEM|PROCMGR_VALUE_TRIGGER_DOWN,
			0, trigger_value, &sys_mem_event)) == -1) {
		osal_pr_err("Procmgr_event_notify failed\n");
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
        goto exit_event;
	}

    pthread_attr_t pattr;
    pthread_attr_init(&pattr);
    pthread_attr_setstacksize(&pattr, INITRC_THREAD_STACK_SIZE);

    //coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
    if (log_mode == 1) {
        (void)pthread_create(&write_syslog_thread, &pattr, write_log_thread_func, (void *)&handle);
    } else if (log_mode == 2) {
        (void)pthread_create(&write_syslog_thread, &pattr, write_log_thread_func, (void *)&handle);
        (void)pthread_create(&write_proclog_thread, &pattr, monitor_proc_memory, NULL);
    }

	while (1) {
		if ((rc = MsgReceivePulse(sys_mem_chid, &sys_mem_msg, sizeof(sys_mem_msg), NULL)) == -1) {
			osal_pr_err("MsgReceivePulse failed\n");
			continue;
		}

		if (sys_mem_msg.code == VALUE_CHANGED_CODE) {
			if ((current = procmgr_value_current(handle)) == ~(uint64_t)0) {
				osal_pr_err("procmgr_value_current failed\n");
			} else {
				osal_pr_err("Low memory detected! now is %ld, limit is %ld\n", current, trigger_value);
                pid_t tmp_pid;
                posix_spawn(&tmp_pid, LOW_SYSMEM_HANDLE_PATH, NULL, NULL, NULL, NULL);
                waitpid(tmp_pid, NULL, 0);
			}
		}
	}
exit_event:
    MsgUnregisterEvent(&sys_mem_event);
exit_connect:
    ConnectDetach(sys_mem_coid);
exit_channal:
    ChannelDestroy(sys_mem_chid);
    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_0
	return NULL;
}
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void *service_control_thread(void *arg) {
    resmgr_attr_t resmgr_attr;
    memset(&resmgr_attr, 0, sizeof(resmgr_attr));
    resmgr_attr.nparts_max = 1;
    resmgr_attr.msg_max_size = 2048;

    iofunc_func_init((unsigned)_RESMGR_CONNECT_NFUNCS, &connect_funcs, (unsigned)_RESMGR_IO_NFUNCS, &io_funcs);
    io_funcs.write = io_write;
    io_funcs.read  = io_read;
    iofunc_attr_init(&io_attr, (uint32_t)S_IFCHR | (uint32_t)0666, NULL, NULL);

    dispatch_t *dpp = dispatch_create();
    if (dpp == NULL) {
        perror("dispatch_create failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }

    int32_t id = resmgr_attach(dpp, &resmgr_attr, DEVICE_NAME, _FTYPE_ANY, 0,
                           &connect_funcs, &io_funcs, &io_attr);
    if (id == -1) {
        perror("resmgr_attach failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }

    osal_pr_info("Service control ready. Use `echo` to interact with %s.\n", DEVICE_NAME);

    pool_attr.handle = dpp;
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    pool_attr.context_alloc = (void *) dispatch_context_alloc;
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    pool_attr.block_func = (void *) dispatch_block;
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    pool_attr.unblock_func = (void *) dispatch_unblock;
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    pool_attr.handler_func = (void *) dispatch_handler;
    //coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
    pool_attr.context_free = (void *) dispatch_context_free;
    pool_attr.error_func = NULL;

    if (pool_attr.lo_water == 0U)
        pool_attr.lo_water = 1U;
    if (pool_attr.hi_water == 0U)
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        pool_attr.hi_water = sysconf(_SC_NPROCESSORS_CONF);
    if (pool_attr.increment == 0U)
        pool_attr.increment = 1U;
    if (pool_attr.maximum == 0U)
        pool_attr.maximum = 50U;

    if((tpp = thread_pool_create(&pool_attr,
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                POOL_FLAG_CALL_BLOCK_ERRF | POOL_FLAG_CALL_HANDLE_ERRF)) == NULL ) {
        osal_pr_err( "Unable to initialize thread pool for initrc .\n");
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
        return NULL;
    }
    thread_pool_start(tpp);

    return NULL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void start_services() {
    // start EARLY and NORMAL groups services in sequence
    start_service_by_priority(START_PRIORITY_FLAG_EARLY);
    start_service_by_priority(START_PRIORITY_FLAG_NORMAL);

    pthread_attr_t pattr;
    pthread_attr_init(&pattr);
    pthread_attr_setstacksize(&pattr, INITRC_THREAD_STACK_SIZE);

    // creat /dev/service_ctl node
    int32_t ret = pthread_create(&control_thread, &pattr, service_control_thread, NULL);
    if (ret != 0) {
        printf("pthread_create failed");
        //coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
        exit(EXIT_FAILURE);
    }

    // start LATER group services
    start_service_by_priority(START_PRIORITY_FLAG_LATER);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void *heartbeat_services_thread(void *arg) {
    heartbeat_services();
    return NULL;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
void *monitor_services_thread(void *arg) {
    monitor_services();
    return NULL;
}

static uint32_t iswhitelist(char* name)
{
	if ((strcmp(name, "slog") == 0) || (strcmp(name, "pipe") == 0) ||\
		(strcmp(name, "boardinfo") == 0) || (strcmp(name, "ufs") == 0) ||\
		(strcmp(name, "uart2") == 0) || (strcmp(name, "regmap") == 0)  ||\
		(strcmp(name, "mqueue") == 0) || (strcmp(name, "random") == 0) ||\
		(strcmp(name, "eth") == 0) || (strcmp(name, "devc-pty") == 0) || (strcmp(name, "interrupt") == 0)) {
		return 1;
    	}

	if (strstr(name, "log") != NULL)
		return 1;

	return 0;
}

static int32_t initrc_open(struct inode *inodep, struct file *filp)
{
	return 0;
}

static int32_t initrc_close(struct inode *inodep, struct file *filp)
{
	return 0;
}

static long initrc_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	struct sched_param param = {0};

	switch (cmd) {
	case GET_PIDLIST: {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		pid_t* list = osal_kzalloc(sizeof(pid_t) * service_count, OSAL_KMALLOC_KERNEL);

		for (int32_t i = 0; i < service_count; i++) {
			//coverity[cert_str31_c_violation:SUPPRESS]
			//coverity[NULL_RETURNS], ## violation reason:
            //coverity[cert_exp34_c_violation:SUPPRESS]
			list[i] = services[i].pid;
		}
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		if (copy_to_user((void __user *)args, (void *)list, sizeof(pid_t) * service_count))
			osal_pr_err("Copy to user failed");
        	osal_free(list);
        //coverity[resource_leak], ## violation reason:
        //coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
		break;
    }
	case PRE_REBOOT: {
		param.sched_priority = 252;
		(void)sched_setscheduler(0, SCHED_FIFO, &param);
		is_monitor = 0;
		for (int32_t i = service_count - 1; i >= 0; i--) {
			if (iswhitelist(services[i].name))
				continue;
			stop_service(&services[i]);
		}

		osal_msleep(1000);
		for (int32_t i = service_count - 1; i >= 0; i--) {
			if (iswhitelist(services[i].name))
				continue;
			kill(services[i].pid, SIGKILL);
		}

		break;
    }
	default:
	//coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
		break;
	}

	return 0;
}

static long initrc_unlocked_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	return initrc_ioctl(filp, cmd, args);
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static const struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = initrc_open,
	.release = initrc_close,
	.unlocked_ioctl = initrc_unlocked_ioctl,
	.compat_ioctl = initrc_ioctl,
};

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t main(int32_t argc, char *argv[]) {
    char *optstring = (char *)"f:m:s:";
    int32_t opt, sec_mode = -1, monitor_memory_mode = -1;
    char *filename = NULL;

    //Pharse command line arguments
    while ((opt = getopt(argc, argv, optstring)) != -1) {
        switch (opt) {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        case 'f':
            filename = optarg;
            break;
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        case 'm':
            //coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
            sec_mode = atoi(optarg);
            break;
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        case 's':
            //coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
            monitor_memory_mode = atoi(optarg);
            break;
        default:
            osal_pr_err("Unknown option: %c\n", opt);
            return -1;
        }
    }

    if (filename == NULL || sec_mode == -1) {
        printf("filename or sec_mode lost\n");
        return -1;
    }

    if (sec_mode == 1) {
        is_secure = 1U;
        printf("Open securepolicy\n");
    }

    printf("Filename: %s\nSec_Mode: %d\nMonitor_memory_mode: %d\n", filename, sec_mode, monitor_memory_mode);

    (void)qnx_drv_register_ops(&cdev, "initrc", 0, &fops);

    //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
    parse_init_rc(filename);
    start_services();

    print_dependencies();

    pthread_attr_t pattr;
    pthread_attr_init(&pattr);
    pthread_attr_setstacksize(&pattr, INITRC_THREAD_STACK_SIZE);

#ifdef LOW_MEMORY_DETECT
    if (monitor_memory_mode != -1)
        (void)pthread_create(&monitor_memory_thread, &pattr, monitor_allmemory_thread, (void *)&monitor_memory_mode);
#endif
    (void)pthread_create(&monitor_service_thread, &pattr, monitor_services_thread, NULL);
    (void)pthread_create(&heartbeat_service_thread, &pattr, heartbeat_services_thread, NULL);

    pthread_join(monitor_service_thread, NULL);
    pthread_join(control_thread, NULL);
    pthread_join(heartbeat_service_thread, NULL);
    return 0;
}
