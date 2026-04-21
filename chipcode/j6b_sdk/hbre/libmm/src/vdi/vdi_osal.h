/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2019 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef HB_VDI_OSAL_H
#define HB_VDI_OSAL_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "vputypes.h"
#ifdef __QNX__
#include <devctl.h>
#endif

#define DEBUG_LEVEL1 (1)
#define DEBUG_LEVEL2 (2)
#define DEBUG_LEVEL3 (3)
#define DEBUG_LEVEL4 (4)
#define DEBUG_LEVEL5 (5)
#define DEBUG_LEVEL6 (6)

enum {NONE=0, ERR, WARN, INFO, TRACE, VERBOSE, MAX_LOG_LEVEL};
enum
{
	LOG_HAS_DAY_NAME   =    1UL << 0U, /**< Include day name [default: no] 	      */
	LOG_HAS_YEAR       =    1UL << 1U, /**< Include year digit [no]		      */
	LOG_HAS_MONTH	  =    1UL << 2U, /**< Include month [no]		      */
	LOG_HAS_DAY_OF_MON =    1UL << 3U, /**< Include day of month [no]	      */
	LOG_HAS_TIME	  =   1UL << 4U, /**< Include time [yes]		      */
	LOG_HAS_MICRO_SEC  =   1U << 5U, /**< Include microseconds [yes]             */
	LOG_HAS_FILE	  =   1UL << 6U, /**< Include sender in the log [yes] 	      */
	LOG_HAS_NEWLINE	  =  1UL << 7U, /**< Terminate each call with newline [yes] */
	LOG_HAS_CR	  =  1UL << 8U, /**< Include carriage return [no] 	      */
	LOG_HAS_SPACE	  =  1UL << 9U, /**< Include two spaces before log [yes]    */
	LOG_HAS_COLOR	  = 1UL << 10U, /**< Colorize logs [no]	      */
	LOG_HAS_LEVEL_TEXT = 1UL << 11U /**< Include level text string [no]	      */
};
enum {
	TERM_COLOR_R	= 2,    /**< Red            */
	TERM_COLOR_G	= 4,    /**< Green          */
	TERM_COLOR_B	= 1,    /**< Blue.          */
	TERM_COLOR_BRIGHT = 8    /**< Bright mask.   */
};

#define MAX_PRINT_LENGTH (512)
#define MAX_LARGE_PRINT_LENGTH (1024)

#ifdef ANDROID
#undef LOG_NDEBUG
#define LOG_NDEBUG 0
#undef LOG_TAG
#define LOG_TAG "VPUAPI"
#endif

#define IMS (MAX_LOG_LEVEL + 1)
#define VLOG LogMsg
#define JLOG LogMsg
#define DEBUG_FUNC_IN() VLOG(TRACE, "%s %s %d in)\n", FILE_TAG, __FUNCTION__, __LINE__);
#define DEBUG_FUNC_OUT() VLOG(TRACE, "%s %s %d out)\n", FILE_TAG, __FUNCTION__, __LINE__);
#define LOG_ENABLE_FILE	SetLogDecor(GetLogDecor()|LOG_HAS_FILE);

typedef void * osal_file_t;
#ifndef SEEK_SET
#define	SEEK_SET	0
#endif

#ifndef SEEK_CUR
#define	SEEK_CUR	1
#endif

#ifndef SEEK_END
#define	SEEK_END	2
#endif

#if defined(_WIN32) || defined(__WIN32__) || defined(_WIN64) || defined(WIN32) || defined(__MINGW32__)
#elif defined(linux) || defined(__linux) || defined(ANDROID)
#else

#ifndef stdout
#define	stdout	(void * )1
#endif
#ifndef stderr
#define	stderr	(void * )1
#endif

#endif

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef void*   osal_thread_t;
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef void*   osal_mutex_t;
typedef void*   osal_mutex_attr_t;

#ifdef __QNX__
#define osal_ioctl(handle, cmd, data, size)					\
({																															\
	int __ret, __ret_value = -1;                       				\
	__ret = devctl((handle), (cmd), (data), (size), &__ret_value);  \
	(__ret == EOK) ? __ret_value : __ret;							\
})

/* Notes: qnx can't use the null env for printf. */
#define osal_getenv(env_path)								\
({															\
	const char *__def_ret = "";								\
	(getenv(env_path) == NULL)? __def_ret:getenv(env_path);	\
})
#define osal_env_is_empty(env_ptr) (((env_ptr) == NULL) || (strcmp((env_ptr), "") == 0))
#else

#define osal_ioctl(handle, cmd, data, size) ioctl((handle), (cmd), (data))
#define osal_getenv(env_path)	getenv((env_path))
#define osal_env_is_empty(env_ptr) ((env_ptr) == NULL)
#endif


#if defined (__cplusplus)
extern "C" {
#endif

Int32 InitLog(void);
void DeInitLog(void);

void SetMaxLogLevel(Int32 level);
Int32 GetMaxLogLevel(void);
void SettingLogLevel(void);

//log print
void LogMsg(Int32 level, const char *format, ...);

//terminal
void osal_init_keyboard(void);
void osal_close_keyboard(void);

//memory
void * osal_memcpy (void *dst, const void * src, size_t count);
void * osal_memset (void *dst, Int32 val,size_t count);
Int32 osal_memcmp(const void* src, const void* dst, size_t size);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
void * osal_malloc(size_t size);
void * osal_realloc(void* ptr, size_t size);
void osal_free(void *p);

osal_file_t osal_fopen(const char * osal_file_tname, const char * mode);
size_t osal_fwrite(const void * p, Int32 size, Int32 count, osal_file_t fp);
size_t osal_fread(void *p, Int32 size, Int32 count, osal_file_t fp);
long osal_ftell(osal_file_t fp);
Int32 osal_fseek(osal_file_t fp, long offset, Int32 origin);
Int32 osal_fclose(osal_file_t fp);
Int32 osal_fflush(osal_file_t fp);
Int32 osal_fprintf(osal_file_t fp, const char * _Format, ...);
Int32 osal_fscanf(osal_file_t fp, const char * _Format, ...);
Int32 osal_kbhit(void);
Int32 osal_getch(void);
Int32 osal_flush_ch(void);
Int32 osal_feof(osal_file_t fp);

void osal_msleep(Uint32 millisecond);

/********************************************************************************
 * THREAD                                                                       *
 ********************************************************************************/
osal_thread_t osal_thread_create(void(*start_routine)(void*data), void*arg);
/* @return  0 - success
            2 - failure
 */
Int32 osal_thread_join(osal_thread_t thread, void** retval);
/* @return  0 - success
            1 - timed out
            2 - failure
 */
Int32 osal_thread_timedjoin(osal_thread_t thread, void** retval, Uint32 millisecond);

/********************************************************************************
 * MUTEX                                                                        *
 ********************************************************************************/
osal_mutex_attr_t osal_mutex_attr_create(void);
void osal_mutex_attr_destroy(osal_mutex_attr_t attr);
osal_mutex_t osal_mutex_create(void);
osal_mutex_t osal_mutex_create_with_attr(osal_mutex_attr_t attr);
void osal_mutex_destroy(osal_mutex_t mutex);
BOOL osal_mutex_lock(osal_mutex_t mutex);
BOOL osal_mutex_unlock(osal_mutex_t mutex);

/********************************************************************************
 * SEMAPHORE                                                                    *
 ********************************************************************************/
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef void* osal_sem_t;

/* @param   count   The number of semaphores.
 */
osal_sem_t osal_sem_init(Uint32 count);
Int32 osal_sem_wait(osal_sem_t sem);
Int32 osal_sem_post(osal_sem_t sem);
void osal_sem_destroy(osal_sem_t sem);

/********************************************************************************
 * SYSTEM TIME                                                                  *
 ********************************************************************************/
/* @brief   It returns system time in millisecond.
 */
Uint64 osal_gettime(void);
Uint64 osal_gettime_us(void);

#if defined (__cplusplus)
}
#endif
#endif				/* HB_VDI_OSAL_H */
