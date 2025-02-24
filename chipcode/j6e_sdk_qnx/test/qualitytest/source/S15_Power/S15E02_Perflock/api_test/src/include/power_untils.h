#ifndef POWER_UT_H
#define POWER_UT_H

#ifdef __cplusplus
extern "C" {
#endif


enum POWER_TYPE{
    CPU_LOCK = 0,
    CPUHP_LOCK = 8,
    BPU_LOCK = 16,
    DDR_LOCK = 24,
};

typedef enum {
    OFFLINE = 0,
    ONLINE ,
} POWER_ONLINE;

typedef struct cpu_bpu_freq
{
    unsigned long min_freq;//1 << 0
    unsigned long max_freq;//1 << 1
    unsigned long cur_freq;//1 << 2
    POWER_ONLINE online;//1 << 3
    char governor[64]; // 1 << 4
}cpu_bpu_freq_t;

typedef struct ddr_freq
{
    unsigned long min_freq;//1 << 0
    unsigned long max_freq;//1 << 1
    unsigned long cur_freq;//1 << 2
    char governor[64]; // 1 << 4
}ddr_freq_t;

typedef struct cpu_bpu_info
{
    cpu_bpu_freq_t cpu_freq[NR_CPUS];
    cpu_bpu_freq_t bpu_freq[NR_BPUS];
    ddr_freq_t     ddr_freq;
    int            policy_count;
    int            policy_list[NR_CPUS];
}cpu_bpu_info_t;

int get_cpu_online_count() ;
POWER_ONLINE get_cpu_online(int cpu_id);
POWER_ONLINE get_bpu_online(int bpu_id);
void set_bpu_online(int bpu_id,POWER_ONLINE type);
void set_cpu_online(int cpu_id,POWER_ONLINE type);
void set_cpu_offline(int cpu_id);

void set_cpu_governor(int cpu_id,char * mode);
void set_bpu_governor(int bpu_id,char * mode);
int get_cpu_governor(int cpu_id,char *mode) ;
int get_bpu_governor(int bpu_id,char *mode) ;

int get_cpu_freq(int cpu_id,cpu_bpu_freq_t *freq);
void set_cpu_freq(int cpu_id, char *freq);
int get_bpu_freq(int bpu_id,cpu_bpu_freq_t *freq);
int get_ddr_freq(int cpu_id,ddr_freq_t *freq);
void set_ddr_governor(int ddr_id,char * mode);
int get_ddr_governor(int ddr_id,char *mode) ;
void run_debug();
int get_dev_info(cpu_bpu_info_t *dev);

void set_default_freq();

#define test_api_info(format, ...) printf("\n%s[%d] [TESTCASE] info: " format "\n", __func__, __LINE__, ##__VA_ARGS__)
#define test_api_func_case(format, ...) printf("\n%s[%d] [TESTCASE] func case: " format "\n", __func__, __LINE__, ##__VA_ARGS__)
#define test_api_bad_case(format, ...) printf("\n%s[%d] [TESTCASE] bad case: " format "\n", __func__, __LINE__, ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif
