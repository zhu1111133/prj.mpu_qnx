/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>
#define __USE_GNU
#include <pthread.h>
#include <semaphore.h>
#include "vpuconfig.h"
#include "../vdi_osal.h"
#define LOG_TAG "multimedia"
#ifdef ENABLE_SYSTEM_LOG
#include "logging.h"
#endif
#include <time.h>
#include <termios.h>
#include <unistd.h>
#ifdef __linux__
#include <sys/syscall.h>
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define gettid() syscall(SYS_gettid)
#endif

#define FILE_TAG "[VDIOSAL]"

#ifndef pr_info
#define pr_info(fmt, ...) \
	do { \
		printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif
#ifndef pr_err
#define pr_err(fmt, ...) \
	do { \
		printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif
#ifndef pr_warn
#define pr_warn(fmt, ...) \
	do { \
		printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif
#ifndef pr_debug
#define pr_debug(fmt, ...) \
	do { \
		printf(fmt, ##__VA_ARGS__); \
	} while (0);
#endif

static struct termios initial_settings, new_settings;
static Int32 peek_character = -1;

#define ANSI_COLOR_ERR      "\x1b[31m"       // RED
#define ANSI_COLOR_TRACE    "\x1b[32m"       // GREEN
#define ANSI_COLOR_WARN     "\x1b[33m"       // YELLOW
#define ANSI_COLOR_BLUE     "\x1b[34m"       // BLUE
#define ANSI_COLOR_INFO     ""
// For future
#define ANSI_COLOR_MAGENTA  "\x1b[35m"       // MAGENTA
#define ANSI_COLOR_CYAN     "\x1b[36m"       // CYAN
#define ANSI_COLOR_RESET    "\x1b[0m"        // RESET
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static Uint32 log_decor = LOG_HAS_TIME | LOG_HAS_FILE | LOG_HAS_MICRO_SEC |
			    LOG_HAS_NEWLINE |
			    LOG_HAS_SPACE;
static Int32 max_log_level = MAX_LOG_LEVEL;
static FILE *fpLog  = NULL;

#if defined(SUPPORT_SW_UART) || defined(SUPPORT_SW_UART_V2)
static pthread_mutex_t s_log_mutex;
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 InitLog()
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	fpLog = osal_fopen("ErrorLog.txt", "w");
#if defined(SUPPORT_SW_UART) || defined(SUPPORT_SW_UART_V2)
	pthread_mutex_init(&s_log_mutex, NULL);
#endif
	return 1;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void DeInitLog()
{
	if (fpLog != NULL)
	{
		osal_fclose(fpLog);
		fpLog = NULL;
	}
#if defined(SUPPORT_SW_UART) || defined(SUPPORT_SW_UART_V2)
	pthread_mutex_destroy(&s_log_mutex);
#endif
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void SetMaxLogLevel(Int32 level)
{
	max_log_level = level;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 GetMaxLogLevel()
{
	return max_log_level;
}

void SettingLogLevel()
{
	int32_t tmplevel;
	const char *env = NULL;
	env = getenv("LOGLEVEL");
	if (env == NULL) {
		return ;
	}
	errno = 0;
	//coverity[misra_c_2012_rule_21_19_violation:SUPPRESS], ## violation reason SYSSW_V_21.19_01
	tmplevel = (int32_t)strtol(env, NULL, 0);
	if ((errno == 0) &&
		(tmplevel > NONE) && (tmplevel < MAX_LOG_LEVEL)) {
		max_log_level = tmplevel;
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void LogMsg(Int32 level, const char *format, ...)
{
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list ptr;
	char logBuf[MAX_LARGE_PRINT_LENGTH] = {0};
	char secPrefix[MAX_PRINT_LENGTH] = { 0 };
	Uint64 tid;
	Int32 pid;

	if (level > max_log_level)
		return;
#if defined(SUPPORT_SW_UART) || defined(SUPPORT_SW_UART_V2)
	pthread_mutex_lock(&s_log_mutex);
#endif

	pid = (Int32)getpid();
	tid =  (Uint64)gettid();
	(void)snprintf(secPrefix, sizeof(secPrefix), "[%.5lf][%d:%ld]",
		(double)osal_gettime_us()/1000000.0, pid, tid);

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(ptr, format);
	(void)vsnprintf(logBuf, sizeof(logBuf), format, ptr);
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(ptr);

#ifdef ANDROID
	if (level == ERR) ALOGE("%s", logBuf);
	else              ALOGI("%s", logBuf);
	fputs(logBuf, stderr);
#else
	switch (level) {
	case ERR:
		pr_err("[ERROR]%s%s", secPrefix, logBuf);
		break;
	case WARN:
		pr_warn("[WARN ]%s%s", secPrefix, logBuf);
		break;
	case INFO:
		pr_info("%s%s", secPrefix, logBuf);
		break;
	case TRACE:
	case VERBOSE:
		pr_debug("%s%s", secPrefix, logBuf);
		break;
	default:
		pr_debug("%s%s", secPrefix, logBuf);
		break;
	}
#endif

	if ((log_decor & (uint32_t)LOG_HAS_FILE) != 0U && fpLog != NULL)
	{
		osal_fwrite(logBuf, (int32_t)strlen(logBuf), 1,fpLog);
		osal_fflush(fpLog);
	}

#if defined(SUPPORT_SW_UART) || defined(SUPPORT_SW_UART_V2)
	pthread_mutex_unlock(&s_log_mutex);
#endif
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void osal_init_keyboard()
{
	tcgetattr(0,&initial_settings);
	new_settings = initial_settings;
	new_settings.c_lflag &= (tcflag_t)~(uint64_t)ICANON;
	new_settings.c_lflag &= (tcflag_t)~(uint64_t)ECHO;
	//new_settings.c_lflag &= ~ISIG;
	new_settings.c_cc[VMIN] = 1;
	new_settings.c_cc[VTIME] = 0;
	tcsetattr(0, TCSANOW, &new_settings);
	peek_character = -1;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void osal_close_keyboard()
{
	tcsetattr(0, TCSANOW, &initial_settings);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 osal_kbhit()
{
	Uint8 ch;
	Int32 nread;

	if (peek_character != -1) return 1;
	new_settings.c_cc[VMIN]=0;
	tcsetattr(0, TCSANOW, &new_settings);
	nread = (int32_t)read(0,&ch,1);
	new_settings.c_cc[VMIN]=1;
	tcsetattr(0, TCSANOW, &new_settings);
	if(nread == 1)
	{
		peek_character = (Int32)ch;
		return 1;
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 osal_getch()
{
	Int32 val, nread;
	char ch;

	if(peek_character != -1)
	{
		val = peek_character;
		peek_character = -1;
		return val;
	}

	nread = (int32_t)read(0, &ch, 1);
	if (nread == 1)
		return (Int32)ch;
	else
		return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 osal_flush_ch(void)
{
	(void)fflush(stdout);
	return 1;
}

void * osal_memcpy(void * dst, const void * src, size_t count)
{
	return memcpy(dst, src, count);
}

Int32 osal_memcmp(const void* src, const void* dst, size_t size)
{
	return memcmp(src, dst, size);
}

void * osal_memset(void *dst, Int32 val, size_t count)
{
	return memset(dst, val, count);
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void * osal_malloc(size_t size)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	return malloc(size);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void * osal_realloc(void* ptr, size_t size)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	return realloc(ptr, size);
}

void osal_free(void *p)
{
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(p);//lint -e{424}
}

Int32 osal_fflush(osal_file_t fp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return fflush(fp);
}

Int32 osal_feof(osal_file_t fp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return feof(fp);
}

osal_file_t osal_fopen(const char * osal_file_tname, const char * mode)
{
	return fopen(osal_file_tname, mode);
}
size_t osal_fwrite(const void * p, Int32 size, Int32 count, osal_file_t fp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return fwrite(p, (size_t)size, (size_t)count, fp);
}
size_t osal_fread(void *p, Int32 size, Int32 count, osal_file_t fp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return fread(p, (size_t)size, (size_t)count, fp);
}

long osal_ftell(osal_file_t fp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	errno = 0;
	return ftell(fp);
}

Int32 osal_fseek(osal_file_t fp, long offset, Int32 origin)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return fseek(fp, offset, origin);
}
Int32 osal_fclose(osal_file_t fp)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return fclose(fp); //lint !e482
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 osal_fscanf(osal_file_t fp, const char * _Format, ...)
{
	Int32 ret;

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list arglist;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(arglist, _Format);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	ret = vfscanf(fp, _Format, arglist);

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(arglist);

	return ret;
}

Int32 osal_fprintf(osal_file_t fp, const char * _Format, ...)
{
	Int32 ret;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_list arglist;
	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_start(arglist, _Format);

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[cert_err33_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_err33_01
	ret = vfprintf(fp, _Format, arglist);

	//coverity[misra_c_2012_rule_17_1_violation:SUPPRESS], ## violation reason SYSSW_V_17.1_01
	va_end(arglist);

	return ret;
}

void osal_msleep(Uint32 millisecond)
{
	usleep(millisecond*1000U);
}

osal_thread_t osal_thread_create(void(*start_routine)(void*), void*arg)
{
	Int32           ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pthread_t*      thread = (pthread_t*)osal_malloc(sizeof(pthread_t));
	osal_thread_t   handle = NULL;

	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	ret = pthread_create(thread, NULL, (void*(*)(void*))start_routine, arg);
	if (ret != 0) {
		osal_free(thread);
		VLOG(ERR, "<%s:%d> Failed to pthread_create ret(%d)\n", __FUNCTION__, __LINE__, ret);
	}
	else {
		handle = (osal_thread_t)thread;
	}

	return handle;  //lint !e593
}

Int32 osal_thread_join(osal_thread_t thread, void** retval)
{
	Int32       ret;
	pthread_t   pthreadHandle;

	if (thread == NULL) {
		VLOG(ERR, "%s:%d invalid thread handle\n", __FUNCTION__, __LINE__);
		return 2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	pthreadHandle = *(pthread_t*)thread;

	ret = pthread_join(pthreadHandle, NULL);
	if (ret != 0) {
		osal_free(thread);
		VLOG(ERR, "%s:%d Failed to pthread_join ret(%d)\n", __FUNCTION__, __LINE__, ret);
		return 2;
	}

	osal_free(thread);

	return 0;
}

Int32 osal_thread_timedjoin(osal_thread_t thread, void** retval, Uint32 millisecond)
{
	Int32           ret;
	pthread_t       pthreadHandle;
	struct timespec absTime;

	if (thread == NULL) {
		VLOG(ERR, "%s:%d invalid thread handle\n", __FUNCTION__, __LINE__);
		return 2;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pthreadHandle = *(pthread_t*)thread;

#ifdef __linux__
	clock_gettime(CLOCK_REALTIME, &absTime);
	absTime.tv_nsec += (int64_t)millisecond*1000000;
	if (1000000000 < absTime.tv_nsec) {
		absTime.tv_sec++;
		absTime.tv_nsec -= 1000000000;
	}
	ret = pthread_timedjoin_np(pthreadHandle, NULL, &absTime);
#else	/* qnx */
	clock_gettime(CLOCK_MONOTONIC, &absTime);
	absTime.tv_nsec += (int64_t)millisecond*1000000;
	if (1000000000 < absTime.tv_nsec) {
		absTime.tv_sec += absTime.tv_nsec/1000000000;
		absTime.tv_nsec = absTime.tv_nsec%1000000000;
	}
	ret = pthread_timedjoin_monotonic(pthreadHandle, retval, &absTime);
#endif	/* end of __linux__ */
	if (ret == 0) {
		osal_free(thread);
		return 0;
	}
	else if (ret == ETIMEDOUT) {
		return 1;
	}
	else {
		return 2;
	}
}

osal_mutex_attr_t osal_mutex_attr_create(void)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pthread_mutexattr_t* attr = (pthread_mutexattr_t*)osal_malloc(sizeof(pthread_mutexattr_t));

	if (attr == NULL) {
		VLOG(ERR, "<%s:%d> failed to allocate memory\n", __FUNCTION__, __LINE__);
		return NULL;
	}

	if (pthread_mutexattr_init(attr) != 0) {
		osal_free(attr);
		VLOG(ERR, "<%s:%d> failed to pthread_mutexattr_init() errno(%d)\n", __FUNCTION__, __LINE__, errno);
		return NULL; //lint !e429
	}

	pthread_mutexattr_setprotocol(attr, PTHREAD_PRIO_INHERIT);

	return (osal_mutex_t)attr;
}

void osal_mutex_attr_destroy(osal_mutex_attr_t attr)
{
	Int32   ret;

	if (attr == NULL) {
		VLOG(ERR, "<%s:%d> Invalid attr handle\n", __FUNCTION__, __LINE__);
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if ((ret=pthread_mutexattr_destroy(attr)) != 0) {
		VLOG(ERR, "<%s:%d> Failed to pthread_mutex_destroy(). ret(%d)\n", __FUNCTION__, __LINE__, ret);
	}

	osal_free(attr);
}

osal_mutex_t osal_mutex_create_with_attr(osal_mutex_attr_t attr)
{
	pthread_mutex_t* mutex;

	if (attr == NULL) {
		VLOG(ERR, "<%s:%d> Invalid parameters.\n", __FUNCTION__, __LINE__);
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	mutex = (pthread_mutex_t*)osal_malloc(sizeof(pthread_mutex_t));

	if (mutex == NULL) {
		VLOG(ERR, "<%s:%d> failed to allocate memory\n", __FUNCTION__, __LINE__);
		return NULL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (pthread_mutex_init(mutex, attr) < 0) {
		osal_free(mutex);
		VLOG(ERR, "<%s:%d> failed to pthread_mutex_init() errno(%d)\n", __FUNCTION__, __LINE__, errno);
		return NULL; //lint !e429
	}

	return (osal_mutex_t)mutex;
}

osal_mutex_t osal_mutex_create(void)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pthread_mutex_t* mutex = (pthread_mutex_t*)osal_malloc(sizeof(pthread_mutex_t));

	if (mutex == NULL) {
		VLOG(ERR, "<%s:%d> failed to allocate memory\n", __FUNCTION__, __LINE__);
		return NULL;
	}

	if (pthread_mutex_init(mutex, NULL) < 0) {
		osal_free(mutex);
		VLOG(ERR, "<%s:%d> failed to pthread_mutex_init() errno(%d)\n", __FUNCTION__, __LINE__, errno);
		return NULL; //lint !e429
	}

	return (osal_mutex_t)mutex;
}

void osal_mutex_destroy(osal_mutex_t mutex)
{
	Int32   ret;

	if (mutex == NULL) {
		VLOG(ERR, "<%s:%d> Invalid mutex handle\n", __FUNCTION__, __LINE__);
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret=pthread_mutex_destroy(mutex);
	if (ret != 0) {
		VLOG(ERR, "<%s:%d> Failed to pthread_mutex_destroy(). ret(%d)\n", __FUNCTION__, __LINE__, ret);
	}

	osal_free(mutex);
}

BOOL osal_mutex_lock(osal_mutex_t mutex)
{
	Int32   ret;

	if (mutex == NULL) {
		VLOG(ERR, "<%s:%d> Invalid mutex handle\n", __FUNCTION__, __LINE__);
		return FALSE;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = pthread_mutex_lock((pthread_mutex_t*)mutex);
	if (ret != 0) {
		VLOG(ERR, "<%s:%d> Failed to pthread_mutex_lock() ret(%d)\n", __FUNCTION__, __LINE__, ret);
		return FALSE;   //lint !e454
	}

	return TRUE;    //lint !e454
}

BOOL osal_mutex_unlock(osal_mutex_t mutex)
{
	Int32 ret;

	if (mutex == NULL) {
		VLOG(ERR, "<%s:%d> Invalid mutex handle\n", __FUNCTION__, __LINE__);
		return FALSE;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = pthread_mutex_unlock((pthread_mutex_t*)mutex);
	if (ret != 0) { //lint !e455
		VLOG(ERR, "<%s:%d> Failed to pthread_mutex_unlock(). ret(%d)\n", __FUNCTION__, __LINE__, ret);
		return FALSE;
	}

	return TRUE;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
osal_sem_t osal_sem_init(Uint32 count)
{
	sem_t* semaphore;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	semaphore = (sem_t*)osal_malloc(sizeof(sem_t));
	if (sem_init(semaphore, 0, count) < 0) {
		VLOG(ERR, "<%s:%d> Failed to sem_init\n", __FUNCTION__, __LINE__);
		osal_free(semaphore);
		semaphore = NULL;
	}

	return (osal_sem_t)semaphore;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void osal_sem_destroy(osal_sem_t sem)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sem_t* semaphore = (sem_t*)sem;

	sem_destroy(semaphore);

	osal_free(semaphore);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 osal_sem_wait(osal_sem_t sem)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sem_t* semaphore = (sem_t*)sem;

	return sem_wait(semaphore);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
Int32 osal_sem_post(osal_sem_t sem)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	sem_t* semaphore = (sem_t*)sem;

	return sem_post(semaphore);
}

Uint64 osal_gettime(void)
{
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((Uint64)tp.tv_sec*1000U + (Uint64)tp.tv_nsec/1000000U);
}

Uint64 osal_gettime_us(void)
{
	struct timespec tp;

	clock_gettime(CLOCK_MONOTONIC, &tp);

	return ((Uint64)tp.tv_sec * 1000000U + (Uint64)tp.tv_nsec / 1000U);
}
