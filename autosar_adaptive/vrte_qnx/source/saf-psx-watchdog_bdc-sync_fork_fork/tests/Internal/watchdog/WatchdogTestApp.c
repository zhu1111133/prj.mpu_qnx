//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/*
 * Watchdog Driver Test APIs
 */

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <getopt.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <stdarg.h>
#ifndef __PLATFORM_H_INCLUDED
#include <sys/platform.h>
#endif
#include "Watchdog.h"

// Variable for Watchdog Test App Signal Handler and execution loop control
static volatile uint8_t  gActivate=0x01;

pthread_t threadKeepAliveId;
static uint32_t keepAliveThreadActive = 0;
static int32_t keepAliveRefreshTime = 0;
static const char sopts[] = "dehkR:t:TL";
static const struct option lopts[] = {
	{"disable",             no_argument, NULL, 'd'},
	{"enable",              no_argument, NULL, 'e'},
	{"help",                no_argument, NULL, 'h'},
	{"keepAlive",           no_argument, NULL, 'k'},
	{"refresh",             required_argument, NULL, 'R'},			
	{"timeout",             required_argument, NULL, 't'},	
	{"gettimeout",          no_argument, NULL, 'T'},
	{"gettimeleft",		    no_argument, NULL, 'L'},
	{NULL,                  no_argument, NULL, 0x0}
};

void* cyclicallyServeKeepAlive(void* arg);
int keepAliveThreadCreateInstance(void);

static void signal_handler(int32_t signal)
{
    const char v = 'V';
    int32_t fd;
    if(SIGTERM==signal)
	{
		fd = open(WATCHDOG_DEVICE, O_WRONLY);
		(void)write(fd, &v, 1);   
		close(fd);
	}
    gActivate = 0;
}

int32_t main(int32_t argc, char *argv[])
{
	int32_t flags;
	int64_t timeLimited;
	int32_t c;
	int32_t fd;
    int32_t ret=0;

	fd = open(WATCHDOG_DEVICE, O_WRONLY);
    
    signal(SIGTERM, signal_handler);

    if (ThreadCtl(_NTO_TCTL_IO, 0) == -1) 
    {
        perror("ThreadCtl");
        return (!EOK); 
    }
	while ((c = getopt_long(argc, argv, sopts, lopts, NULL)) != -1) {
		switch (c) {
		case 'd':
    		flags = WDIOS_DISABLECARD;
    		ret = ioctl(fd, WDIOC_SETOPTIONS, &flags);
			break;
		case 'e':
			flags = WDIOS_ENABLECARD;
    		ret = ioctl(fd, WDIOC_SETOPTIONS, &flags);
			break;
		case 'k':
    		ret = ioctl(fd, WDIOC_KEEPALIVE, &flags);
			break;	
		case 'R':
			timeLimited = strtol(optarg, NULL, 0);
			flags = (int32_t)(timeLimited > INT32_MAX ? INT32_MAX : timeLimited);
			flags = (int32_t)(flags < INT32_MIN ? INT32_MIN : flags);
			keepAliveRefreshTime = flags;
			keepAliveThreadCreateInstance(); 
			break;					
		case 't':
			timeLimited = strtol(optarg, NULL, 0);
			flags = (int32_t)(timeLimited > INT32_MAX ? INT32_MAX : timeLimited);
			flags = (int32_t)(flags < INT32_MIN ? INT32_MIN : flags);
			ret = ioctl(fd, WDIOC_SETTIMEOUT, &flags);			
			break;
		case 'T':
			ret = ioctl(fd, WDIOC_GETTIMEOUT, &flags);
			printf("WDIOC_GETTIMEOUT returns %d seconds.\n",flags);
			break;
		case 'L':
			ret = ioctl(fd, WDIOC_GETTIMELEFT, &flags);
			printf("WDIOC_GETTIMELEFT returns %d seconds.\n",flags);
			break;
		case 'h':
			printf("Usage: Watchdog [options]\n");
			printf(" -d, --disable      Turn off the watchdog timer\n");
			printf(" -e, --enable       Turn on the watchdog timer\n");
			printf(" -h, --help	        Print the help message\n");
			printf(" -k, --keepAlive    Refresh the watchdog timer\n");			
			printf(" -t, --timeout=T    Set timeout to T milliseconds\n");
			printf(" -R, --refresh=T    Set keepAlive refresh time to T milliseconds\n");
			printf(" -T, --gettimeout   the  in milliseconds\n");
			printf(" -L, --gettimeleft  Get the time left until timer expires\n");
		break;
		default:
			exit(0);
		}
	}

	if(ret != EOK)
   	{
     	printf( "Error Id: %d" , ret ); 
    }  

	
	while (gActivate && keepAliveThreadActive) 
	{
        sleep(1);  
	}
	close(fd);
}


int keepAliveThreadCreateInstance()
{
	pthread_attr_t		pattr;
	struct sched_param	param;

	pthread_attr_init(&pattr);
	pthread_attr_setschedpolicy(&pattr, SCHED_RR);
	param.sched_priority = 10;
	pthread_attr_setschedparam(&pattr, &param);
	pthread_attr_setinheritsched(&pattr, PTHREAD_EXPLICIT_SCHED);

	if (pthread_create(&threadKeepAliveId, &pattr, (void *)cyclicallyServeKeepAlive, NULL) != EOK) {
		perror("pthread_create() failed");
		return (-1);
	}
	else
	{
		keepAliveThreadActive = 1;
	}

	return (EOK);
} 

void* cyclicallyServeKeepAlive(void* arg)
{
	int32_t fd;
	int32_t flags=0;
    (void)arg;
	fd = open(WATCHDOG_DEVICE, O_WRONLY);
    printf("KeepAlive Thread started.\n");

    while(1)
    {
        (void)ioctl(fd, WDIOC_KEEPALIVE, &flags);
        delay((uint32_t)keepAliveRefreshTime); //1 ms delay for each decrement of the counter
		printf("KeepAlive Thread Active.\n");
    }
    return NULL;
}