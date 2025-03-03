// SPDX-License-Identifier: GPL-2.0
/*
 * Watchdog Driver Test Program
 */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <getopt.h>
#include <sys/ioctl.h>
#include <linux/types.h>
#include "hb_wdt_ioctl.h"
/* usleep 40ms */
#define DEFAULT_PING_RATE 0
#define DEFAULT_PING_X 10
#define DEFAULT_DELAY_MS 10
int fd;
const char v = 'V';
static const char sopts[] = "n:ehqcgp:x:t:m:o:fksuld:";
static const struct option lopts[] = {
	{"watchdog#n",    required_argument, NULL, 'n'},
	{"enable",              no_argument, NULL, 'e'},
	{"help",                no_argument, NULL, 'h'},
	{"pause",               no_argument, NULL, 'q'},
	{"continue",            no_argument, NULL, 'c'},
	{"getstatus",           no_argument, NULL, 'g'},
	{"pingrate",      required_argument, NULL, 'p'},
	{"pingloop",      required_argument, NULL, 'x'},
	{"mesctimeout",   required_argument, NULL, 'm'},
	{"setmode",       required_argument, NULL, 'o'},
	{"getmode",             no_argument, NULL, 'f'},
	{"kicknow",             no_argument, NULL, 'k'},
	{"stop",                no_argument, NULL, 's'},
	{"gettimeout",          no_argument, NULL, 'u'},
	{"gettimeleft",         no_argument, NULL, 'l'},
	{"delay",         required_argument, NULL, 'd'},
	{NULL,                  no_argument, NULL, 0x0}
};

/*
 * This function simply sends an IOCTL to the driver, which in turn ticks
 * the PC Watchdog card to reset its internal timer so it doesn't trigger
 * a computer reset.
 */
static void keep_alive(void)
{
	int dummy;
	int ret;

	ret = ioctl(fd, HB_WDT_RESTART, &dummy);
	if (!ret)
        	printf("restart success.\n");
    	else
        	printf("restart failed\n");
}
/*
 * The main program.  Run the program with "-d" to disable the card,
 * or "-e" to enable the card.
 */

static void term(int sig)
{
#if 0
	flags = 0;
	ret = ioctl(fd, HB_WDT_PAUSE, &flags);
	if (!ret)
		printf("Watchdog paused success.\n");
	else
		printf("Watchdog paused failed(%s)\n", strerror(errno));
#endif
	close(fd);
	exit(0);
}
static void usage(char *progname)
{
	printf("Usage: %s [options]\n", progname);
	printf(" -n, --dev=watchdog#n    Set the wdt to be test\n");
	printf(" -e, --enable            Turn on the watchdog timer\n");
	printf(" -q, --pause             Pause the watchdog timer\n");
	printf(" -c, --continue          Continue the watchdog timer\n");
	printf(" -g, --getstatus         Get the watchdog status\n");
	printf(" -h, --help              Print the help message\n");
	printf(" -p, --pingrate=P        Set ping rate to P mseconds (default %d)\n", DEFAULT_PING_RATE);
	printf(" -x, --pingloop=x        Set ping loops to x times (default %d), (0: forever)\n", DEFAULT_PING_X);
	printf(" -m, --timeout=M         Set timeout to T milliseconds\n");
	printf(" -o, --mode=O            Set watchdog mode to O(0:hw, 2:sw-nint, 34:sw)\n");
	printf(" -f, --mode=F            Get watchdog mode to F(0:hw, 2:sw-nint, 34:sw)\n");
	printf(" -k, --kicknow           Kick watchdog once\n");
	printf(" -s, --stop              Turn off the watchdog timer\n");
	printf(" -u, --gettimeout        Get the watchdog timeout (milliseconds)\n");
	printf(" -l, --gettimeleft       Get the watchdog timeleft (milliseconds)\n");
	printf(" -d, --delay             Delay some time ((milliseconds))\n");
	printf("\n");
	printf("Parameters are parsed left-to-right in real-time.\n");
	printf("Example: %s -n 1 -o 34 -e -m 11184 -p 11190\n", progname);
	printf("NOTE: if in window mode, ping carefully, get the real timeout and restart it.\n");
}

int main(int argc, char *argv[])
{
	int flags;
	unsigned int ping_rate = DEFAULT_PING_RATE;
	unsigned int ping_loop = DEFAULT_PING_X;
	unsigned int delay_ms = DEFAULT_DELAY_MS;
	int ret;
	int c;
	int oneshot = 0;
	char devname[16] = {0};
	int i = 0;
	int nopause = 0;;
	int stop = 0;

	setbuf(stdout, NULL);
	while ((c = getopt_long(argc, argv, sopts, lopts, NULL)) != -1) {
		switch (c) {
		case 'n':
			sprintf(devname, "/dev/watchdog%s", optarg);

			fd = open(devname, O_WRONLY);
			if (fd == -1) {
				printf("%s open failed.\n", (char *)devname);
				exit(-1);
			} else {
				flags = 0;
				printf("%s opened.\n", (char *)devname);
				if (stop == 1) {
					stop = 0;
					break;
				}
			}
			break;
		case 'e':
			flags = 0;
			ret = ioctl(fd, HB_WDT_START, &flags);
			if (!ret) {;
				printf("%s start success.\n", (char *)devname);
			} else
				printf("%s start failed. '%s'\n", (char *)devname, strerror(errno));
			nopause = 0;
			break;
		case 's':
			stop = 1;
			nopause = 1;
			flags = 0;
			ret = ioctl(fd, HB_WDT_STOP, &flags);
			if (!ret) {
				printf("%s stop success.\n", (char *)devname);
			} else
				printf("%s stop failed. '%s'\n", (char *)devname, strerror(errno));
			break;
		case 'k':
			flags = 0;
			ret = ioctl(fd, HB_WDT_RESTART, &flags);
			if (!ret)
				printf("%s restart success.\n", (char *)devname);
			else
				printf("%s restart failed(%s)\n", (char *)devname, strerror(errno));
			break;
		case 'q':
			flags = 0;
			nopause = 1;
			ret = ioctl(fd, HB_WDT_PAUSE, &flags);
			if (!ret)
				printf("%s paused success.\n", (char *)devname);
			else
				printf("%s paused failed(%s)\n", (char *)devname, strerror(errno));
			break;
		case 'c':
			flags = 0;
			nopause = 1;
			ret = ioctl(fd, HB_WDT_GETSTATUS, &flags);
			if (!ret) {
				printf("%s get status: 0x%x.\n", (char *)devname, flags);
				if (0x2 & flags) {//0x20 means status is wdg stop on pause
					ret = ioctl(fd, HB_WDT_PROCEED, &flags);
					if (!ret)
						printf("%s proceed success.\n", (char *)devname);
					else
						printf("%s proceed failed(%s)\n", (char *)devname, strerror(errno));
				}
			}
			break;
		case 'g':
			flags = 0;
			ret = ioctl(fd, HB_WDT_GETSTATUS, &flags);
			if (!ret)
				printf("%s get status: 0x%x.\n", (char *)devname, flags);
			else
				printf("%s get status failed(%s)\n", (char *)devname, strerror(errno));
			break;
		case 'p':
			ping_rate = strtoul(optarg, NULL, 0);
			if (!ping_rate)
				ping_rate = DEFAULT_PING_RATE;
			printf("%s ping rate set to %u mseconds.\n", (char *)devname, ping_rate);
			break;
		case 'x':
			ping_loop = strtoul(optarg, NULL, 0);
			printf("%s ping loop set to %u.\n", (char *)devname, ping_loop);
			break;
		case 'm':
			flags = strtoul(optarg, NULL, 0);
			ret = ioctl(fd, HB_WDT_SETTIMEOUT, &flags);
			if (!ret)
				printf("%s timeout set to %u milliseconds.\n", (char *)devname, flags);
			else
				printf("%s set timeout failed '%s'\n", (char *)devname, strerror(errno));
			break;
		case 'u':
			flags = 0;
			ret = ioctl(fd, HB_WDT_GETTIMEOUT, &flags);
			if (!ret)
				printf("%s timeout is %u milliseconds.\n", (char *)devname, flags);
			else
				printf("%s get timeout failed errno '%s'\n", (char *)devname, strerror(errno));
			break;
		case 'l':
			flags = 0;
			ret = ioctl(fd, HB_WDT_GETTIMELEFT, &flags);
			if (!ret)
				printf("%s timeleft is %u milliseconds.\n", (char *)devname, flags);
			else
				printf("%s get timeleft failed errno '%s'\n", (char *)devname, strerror(errno));
			break;
		case 'o':
			flags = strtoul(optarg, NULL, 0);
			ret = ioctl(fd, HB_WDT_SETMODE, &flags);
			if (!ret)
				printf("%s mode set to %u.\n", (char *)devname, flags);
			else
				printf("%s set mode fail '%s'\n", (char *)devname, strerror(errno));
			break;
		case 'f':
			flags = 0;
			ret = ioctl(fd, HB_WDT_GETMODE, &flags);
			if (!ret)
				printf("%s get mode: %u.\n", (char *)devname, flags);
			else
				printf("%s get mode failed(%s)\n", (char *)devname, strerror(errno));
			break;
		case 'd':
			delay_ms = strtoul(optarg, NULL, 0);
			printf("%s delay_ms set to %u.\n", (char *)devname, delay_ms);
			usleep(delay_ms * 1000);
			break;
		default:
			usage(argv[0]);
			return 0;
		}
	}

	if (oneshot)
		goto end;

	signal(SIGINT, term);
	if (0 == ping_rate)
		goto end;
	if (0 == ping_loop) {
		nice(0);
		printf("%s start forever ping.\n", (char *)devname);
		while(1) {
			/* must sleep before keepalive for window wdt */
			usleep(ping_rate * 1000);
			keep_alive();
		}
	} else {
		printf("%s start %d times ping.\n", (char *)devname, ping_loop);
		for (i = 0; i < ping_loop; i++) {
			/* must sleep before keepalive for window wdt */
			usleep(ping_rate * 1000);
			keep_alive();
		}
	}
end:
	if (!nopause) {
		flags = 0;
		ret = ioctl(fd, HB_WDT_PAUSE, &flags);
		if (!ret)
			printf("%s paused success.\n", (char *)devname);
		else
			printf("%s paused failed(%s)\n", (char *)devname, strerror(errno));
	}
	return 0;
}
