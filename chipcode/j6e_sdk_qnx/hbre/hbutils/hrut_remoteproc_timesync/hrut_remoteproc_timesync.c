/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2024, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include <sys/time.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>
#include <errno.h>
#include <sys/ioctl.h>

#if defined __QNX__
#include <logging.h>
#endif

#define MAX_TIMESTAMP_LEN 32
#define PERIOD_TIMER 10

static uint32_t currenttime_second;
static uint32_t currenttime_nanosecond;
static int32_t currenttime_second_diff;

static int32_t fd_timestamp_mcore;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static int32_t fd_timestamp_dcore0;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static int32_t fd_timestamp_dcore1;

static void notify_remotecores(void)
{
	ssize_t ret;
	uint32_t timestamp[3];
	timestamp[0] = currenttime_second;
	timestamp[1] = currenttime_nanosecond;
	timestamp[2] = (uint32_t)currenttime_second_diff;

	//pr_info("timestamp =%d %d \n",timestamp[0],timestamp[1]);

	ret = write(fd_timestamp_mcore,  timestamp, (size_t)sizeof(timestamp));
	if (ret < 0)
	{
		pr_info("write fd_timestamp_mcore node fail,ret %ld\n",ret);
		close(fd_timestamp_mcore);
		#if 0
		ret = write(fd_timestamp_dcore0, timestamp, sizeof(timestamp));
		if (ret < 0)
		{
			pr_info("write fd_timestamp_dcore0 node fail,ret %ld\n",ret);
			close(fd_timestamp_dcore0);
			ret = write(fd_timestamp_dcore1, timestamp, sizeof(timestamp));
			if (ret < 0)
			{
				pr_info("write fd_timestamp_dcore1 node fail,ret %ld\n",ret);
				close(fd_timestamp_dcore1);
			}
		}
		#endif
	}
}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static ssize_t localreadch(int fd, char *ptr)
{
	static ssize_t      count = 0;
	static char*        read_ptr = NULL;
	static char         read_buf[1024*4] = {0};

	if (count <= 0)
	{
		int32_t again = 0;
		do {
			again = 0;
			count = read(fd, read_buf, (size_t)sizeof(read_buf));
			if (-1 == count) {
				if (EINTR == errno)
					again = 1;
				else
					return -1;
			} else if (0 == count) {
				return 0;
			} else {
				// read success
			}
		} while (0 != again);

		read_ptr = read_buf;
	}

	count--;
	*ptr = *read_ptr++;

	return 1;
}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
static ssize_t localreadline(int fd, char *vptr, ssize_t maxlen)
{
	ssize_t         i = 0;
	ssize_t         ret = 0;
	char            ch = '\0';
	char*           ptr = NULL;

	ptr = (char *)vptr;

	for (i = 1; i < maxlen; ++i)
	{
		ret = localreadch(fd, &ch);
		if (1 == ret)
		{
			*ptr++ = ch;
			if ('\n' == ch)
				break;
		}
		else if (0 == ret)
		{
			*ptr = '\0';
			return i-1;
		}
		else
			return -1;
	}

	*ptr = '\0';

	return i;
 }
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static void get_current_time(void)
{
	struct timespec current_time;
	static int32_t diff = 0;
	static char  valueline[4096];
	char* p;
	char* p1;
	ssize_t i;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	static int fd = 0;

	if(0 == diff){
		if(0 == fd){
			fd = open("/etc/profile", O_RDONLY);
		}
		if(fd > 0){
			while(1){
				i = localreadline(fd, valueline, 4096);
				if(i == 0){
					break;
				}

				if(NULL != strstr(valueline,"TZ=")){
					pr_info("valueline %s\n",valueline);

					p = strchr(valueline, (int)'-');
					if(NULL != p){
						p1 = strchr(valueline, (int)':');
						if(NULL != p1){
							*p1 = '\0';
							p++;
							//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
							diff += atoi(p);
						}
					}else {
						p = strchr(valueline, (int)'+');
						if(NULL != p){
							p1 = strchr(valueline, (int)':');
							if(NULL != p1){
								*p1 = '\0';
								p++;
								//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
								diff -= atoi(p);
							}
						}
					}
				}
			}
		}
	}
	pr_debug("hrut_remoteproc_timesync diff %d\n",diff);

	clock_gettime(CLOCK_REALTIME, &current_time);
	currenttime_second = (uint32_t)current_time.tv_sec;
	currenttime_nanosecond = (uint32_t)current_time.tv_nsec;
	currenttime_second_diff = diff*3600;
}

static void gettime_info(int signo)
{
	get_current_time();
	notify_remotecores();
}

static int open_timestamp_node(void)
{
	fd_timestamp_mcore = open("/sys/class/remoteproc/remoteproc1/timesync", O_RDWR);
	//fd_timestamp_dcore0 = open("/sys/class/remoteproc/remoteproc1/timestamp");
	//fd_timestamp_dcore1 = open("/sys/class/remoteproc/remoteproc2/timestamp");

	if (fd_timestamp_mcore < 0)
	{
		pr_info("fd_timestamp_mcore: %d,fd_timestamp_dcore0: %d,fd_timestamp_dcore1: %d\n",fd_timestamp_mcore,fd_timestamp_dcore0,fd_timestamp_dcore1);
		return -1;
	}

	return 0;
}
static void init_sigaction(void)
{
	struct sigaction tact;
	tact.sa_handler = gettime_info;
	tact.sa_flags = 0;
	sigemptyset(&tact.sa_mask);
	sigaction(SIGALRM, &tact, NULL);
}

static void init_time()
{
	struct itimerval value;
	value.it_value.tv_sec = PERIOD_TIMER;
	value.it_value.tv_usec = 0;
	value.it_interval = value.it_value;
	setitimer((int)ITIMER_REAL, &value, NULL);
}


static void *gettime_thread(void *arg)
{
	init_sigaction();
	init_time();

	for (;;) {
		pause();
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	return NULL;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
int main ()
{
	int ret;

	ret = open_timestamp_node();
	if(ret < 0)
	{
		pr_info("open timestamp node fail\n");
		return 1;
	}

	pthread_t work_time_t;
	if(pthread_create(&work_time_t, NULL, gettime_thread, NULL))
	{
		pr_err("create work time thread error\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto create_thread_error;
	}

	pthread_join(work_time_t, NULL);

create_thread_error:
	pthread_cancel(work_time_t);
	pthread_join(work_time_t, NULL);

	return 0;
}
