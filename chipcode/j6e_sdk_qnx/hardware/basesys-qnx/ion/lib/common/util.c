#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <stdatomic.h>
#include <dirent.h>

#include "osal.h"
#include "mm_types.h"
#include "hb_mem_log.h"
#include "ion.h"
#include "util.h"

void *kmalloc_array(size_t n, size_t size, uint32_t flags)
{
	return osal_kmalloc(n * size, flags);
}
#if 0
unsigned long __get_free_page(uint32_t gfp)
{
	void *p = NULL;

	posix_memalign(&p, PAGE_SIZE, PAGE_SIZE);
	return (unsigned long)p;
}
#endif
//语义如下，需要用原子方式实现
#if 0
unsigned long cmpxchg(void *ptr, unsigned long old, unsigned long new)
{
	unsigned long *tmp = (unsigned long *)ptr;
	if(old == *tmp) {
		*tmp = new;
		return old;
	}
	return *tmp;
}
#else
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
unsigned long cmpxchg(void *ptr, unsigned long old, unsigned long new)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	volatile atomic_ulong *tmp = (volatile atomic_ulong *)ptr;
	unsigned long *p_old = &old;

	if (atomic_compare_exchange_strong(tmp, p_old, new)) {
		return old;
	} else {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		return *(unsigned long *)ptr;
	}
}

#endif
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void cpu_relax(void)
{
	sleep(1);
}

int get_process_name_by_pid(pid_t hb_pid, char *name_buf, int name_max_len)
{
    #define BUF_SIZE    256
    FILE *fp;
    char filepath[50];
    char buf[BUF_SIZE];
    char ch = '/';
    char *pch = NULL;
    int ret = -1;

    sprintf(filepath, "/proc/%d/exefile", hb_pid);
    fp = fopen(filepath, "r");
    if (NULL != fp) {
        memset(buf, 0, BUF_SIZE);
        if (fgets(buf, BUF_SIZE - 1, fp) == NULL) {
            fclose(fp);
            return ret;
        }
        // exefile内容为：/usr/sbin/xxx, 最后部分为进程名称
        pch = strrchr(buf, (int)ch);
        if (pch != NULL) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
            snprintf(name_buf, (size_t)name_max_len, "%s", pch+1);
        } else {
            snprintf(name_buf, (size_t)name_max_len, "%s", buf);
        }
        fclose(fp);
        ret = 0;
   }

   return ret;
}

//return 0 : 可继续下一次写入
//return others : 出错或截断，不允许继续写入
int32_t ion_snprintf(char *buf, size_t max_len, int32_t *written_len, const char *format, ...)
{
	int32_t n = 0;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
    va_list args;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
    va_start(args, format);
	n = vsnprintf(buf, max_len, format, args);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
    va_end(args);
	if (n < 0) {
		MEMLOG(WARN, "%s <%s:%d> Failed to do snprintf (%d).\n", TAG, __FUNCTION__, __LINE__, n);
		*written_len = 0;
		return -1;
	}

	if ((size_t)n >= max_len) {
		MEMLOG(WARN, "%s <%s:%d> Input string len %d exceed max buf limit (%ld).\n", TAG, __FUNCTION__, __LINE__, n, max_len);
		*written_len = (int32_t)max_len;
		return -2;
	}

	*written_len = n;

	return 0;
}
