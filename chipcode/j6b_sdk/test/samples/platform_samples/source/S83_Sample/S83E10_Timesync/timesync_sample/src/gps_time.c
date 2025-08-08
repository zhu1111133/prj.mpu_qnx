
#include <malloc.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <termios.h>
#include <logging.h>
#include "gps_time.h"

#define NMEA_CHAR_MIN	' '
#define NMEA_CHAR_MAX	'~'
#define NMEA_MAX_LENGTH	256
#define CANONICAL 1

enum nmea_state {
      NMEA_IDLE,
      NMEA_HAVE_DOLLAR,
      NMEA_HAVE_STARTG,
      NMEA_HAVE_STARTX,
      NMEA_HAVE_BODY,
      NMEA_HAVE_CSUMA,
      NMEA_HAVE_CSUM_MSB,
      NMEA_HAVE_CSUM_LSB,
      NMEA_HAVE_PENULTIMATE,
  };

struct nmea_parser {
    char sentence[NMEA_MAX_LENGTH + 1];
    char payload_checksum[3];
    enum nmea_state state;
    uint8_t checksum;
    int offset;
};

static void nmea_reset(struct nmea_parser *np);

#ifdef __linux__
static int open_serial_baud(const char *name, tcflag_t baud, int icrnl, int hwfc)
{
	struct termios nterm;
	int fd;

	fd = open(name, O_RDWR | O_NOCTTY);
	if (fd < 0) {
		pr_err("GPS monitor: cannot open %s : %m\n", name);
		return fd;
	}
	memset(&nterm, 0, sizeof(nterm));

	/* Input Modes */
	nterm.c_iflag = IGNPAR; /* Ignore framing errors and parity errors */
	if (icrnl) {
		/* Translate carriage return to newline on input */
		nterm.c_iflag |= ICRNL;
	}

	/* Output Modes */
	nterm.c_oflag = 0;

	/* Control Modes */
	nterm.c_cflag = baud;
	nterm.c_cflag |= CS8;    /* Character size */
	nterm.c_cflag |= CLOCAL; /* Ignore modem control lines */
	nterm.c_cflag |= CREAD;  /* Enable receiver */
	if (hwfc) {
		/* Enable RTS/CTS (hardware) flow control */
		nterm.c_cflag |= CRTSCTS;
	}

	/* Local Modes */
	if (CANONICAL) {
		nterm.c_lflag = ICANON; /* Enable canonical mode */
	}

	nterm.c_cc[VTIME] = 10;   /* timeout is 10 deciseconds */
	nterm.c_cc[VMIN] = 1;     /* blocking read until N chars received */
	tcflush(fd, TCIFLUSH);
	tcsetattr(fd, TCSANOW, &nterm);
	return fd;
}

int serial_open(const char *name, int bps, int icrnl, int hwfc)
{
	tcflag_t baud;

	switch (bps) {
	case 1200:
		baud = B1200;
		break;
	case 1800:
		baud = B1800;
		break;
	case 2400:
		baud = B2400;
		break;
	case 4800:
		baud = B4800;
		break;
	case 9600:
		baud = B9600;
		break;
	case 19200:
		baud = B19200;
		break;
	case 38400:
		baud = B38400;
		break;
	case 57600:
		baud = B57600;
		break;
	case 115200:
		baud = B115200;
		break;
	case 230400:
		baud = B230400;
		break;
	case 460800:
		baud = B460800;
		break;
	case 921600:
		baud = B921600;
		break;
	default:
		return -1;
	}

	return open_serial_baud(name, baud, icrnl, hwfc);
}
#endif

static void nmea_accumulate(struct nmea_parser *np, char c)
{
	if (c < NMEA_CHAR_MIN || c > NMEA_CHAR_MAX) {
		nmea_reset(np);
		return;
	}
	if (np->offset == NMEA_MAX_LENGTH) {
		nmea_reset(np);
	}
	np->sentence[np->offset++] = c;
	np->checksum ^= c;
}

static int nmea_parse_symbol(struct nmea_parser *np, char c)
{
	switch (np->state) {
	case NMEA_IDLE:
		if (c == '$') {
			np->state = NMEA_HAVE_DOLLAR;
		}
		break;
	case NMEA_HAVE_DOLLAR:
		if (c == 'G') {
			np->state = NMEA_HAVE_STARTG;
			nmea_accumulate(np, c);
		} else {
			nmea_reset(np);
		}
		break;
	case NMEA_HAVE_STARTG:
		np->state = NMEA_HAVE_STARTX;
		nmea_accumulate(np, c);
		break;
	case NMEA_HAVE_STARTX:
		np->state = NMEA_HAVE_BODY;
		nmea_accumulate(np, c);
		break;
	case NMEA_HAVE_BODY:
		if (c == '*') {
			np->state = NMEA_HAVE_CSUMA;
		} else {
			nmea_accumulate(np, c);
		}
		break;
	case NMEA_HAVE_CSUMA:
		np->state = NMEA_HAVE_CSUM_MSB;
		np->payload_checksum[0] = c;
		break;
	case NMEA_HAVE_CSUM_MSB:
		np->state = NMEA_HAVE_CSUM_LSB;
		np->payload_checksum[1] = c;
		break;
	case NMEA_HAVE_CSUM_LSB:
		if (c == '\n') {
			/*skip the CR*/
			return 0;
		}
		if (c == '\r') {
			np->state = NMEA_HAVE_PENULTIMATE;
		} else {
			nmea_reset(np);
		}
		break;
	case NMEA_HAVE_PENULTIMATE:
		if (c == '\n') {
			return 0;
		}
		nmea_reset(np);
		break;
	}
	return -1;
}

static void nmea_reset(struct nmea_parser *np)
{
	memset(np, 0, sizeof(*np));
}

static int nmea_scan_rmc(struct nmea_parser *np, struct nmea_rmc *result)
{
	int cnt, i, msec = 0;
	char *ptr, status;
	uint8_t checksum;
	struct tm tm;

	cnt = sscanf(np->payload_checksum, "%02hhx", &checksum);
	if (cnt != 1) {
		return -1;
	}
	if (checksum != np->checksum) {
		pr_err("GPS monitor: checksum mismatch 0x%02hhx != 0x%02hhx on %s\n",
		       checksum, np->checksum, np->sentence);
		return -1;
	}
	cnt = sscanf(np->sentence,
		     "G%*cRMC,%2d%2d%2d.%d,%c",
		     &tm.tm_hour, &tm.tm_min, &tm.tm_sec, &msec, &status);
	if (cnt != 5) {
		cnt = sscanf(np->sentence,
			     "G%*cRMC,%2d%2d%2d,%c",
			     &tm.tm_hour, &tm.tm_min, &tm.tm_sec, &status);
		if (cnt != 4) {
			return -1;
		}
	}
	ptr = np->sentence;
	for (i = 0; i < 9; i++) {
		ptr = strchr(ptr, ',');
		if (!ptr) {
			return -1;
		}
		ptr++;
	}
	cnt = sscanf(ptr, "%2d%2d%2d", &tm.tm_mday, &tm.tm_mon, &tm.tm_year);
	if (cnt != 3) {
		return -1;
	}
	tm.tm_year += 100;
	tm.tm_mon--;
	tm.tm_isdst = 0;
	result->ts.tv_sec = mktime(&tm);
	result->ts.tv_nsec = msec * 1000000UL;
	result->fix_valid = status == 'A' ? true : false;
	return 0;
}

int nmea_parse(struct nmea_parser *np, const char *ptr, int buflen,
	       struct nmea_rmc *result, int *parsed)
{
	int count = 0;
	while (buflen) {
		if (!nmea_parse_symbol(np, *ptr)) {
			if (!nmea_scan_rmc(np, result)) {
				*parsed = count + 1;
				return 0;
			}
			nmea_reset(np);
		}
		buflen--;
		count++;
		ptr++;
	}
	*parsed = count;
	return -1;
}

struct nmea_parser *nmea_parser_create(void)
{
	struct nmea_parser *np;
	np = (struct nmea_parser *)malloc(sizeof(*np));
	if (!np) {
		return np;
	}
	nmea_reset(np);
	/* Ensure that mktime(3) returns a value in the UTC time scale. */
	setenv("TZ", "UTC", 1);
	return np;
}

void nmea_parser_destroy(struct nmea_parser *np)
{
	free(np);
}


static int open_nmea_connection(const char *serialport, int baud)
{
	int fd;

#ifdef __linux__
	fd = serial_open(serialport, baud, 0, 0);
#endif
#ifdef __QNX__
	fd = open(serialport, O_RDWR | O_NOCTTY);
#endif
	if (fd == -1) {
		pr_err("GPS monitor: failed to open nmea source %s\n", serialport);
	}
	return fd;
}

void *monitor_nmea_status(void *arg)
{
	struct nmea_parser *np;
	struct pollfd pfd = { -1, POLLIN | POLLPRI };
	char input[256], *ptr;
	struct gps_monitor *s = (struct gps_monitor *) arg;
#ifdef __linux__
	char uart[20] = "/dev/ttyS1";
#endif
#ifdef __QNX__
	char uart[20] = "/dev/ser1";
#endif
	struct timespec rxtime;
	int cnt, num, parsed, baud = 921600;
	struct nmea_rmc rmc;

	np = nmea_parser_create();
	if (!np) {
		pr_err("GPS monitor: failed to create NMEA parser\n");
		return NULL;
	}

	pfd.fd = open_nmea_connection(uart, baud);
	if (pfd.fd == -1) {
		pr_err("GPS monitor: failed to create NMEA parser\n");
		free(np);
		return NULL;
	}

	while (1) {
		num = poll(&pfd, 1, NMEA_TMO);
		if (num < 0) {
			pr_err("GPS monitor: poll failed\n");
			break;
		}
		if (!num) {
			pr_err("GPS monitor: nmea source timed out\n");
			continue;
		}

		if (!(pfd.revents & (POLLIN | POLLPRI))) {
			continue;
		}
	
		cnt = read(pfd.fd, input, sizeof(input));
		if (cnt < 0) {
			pr_err("GPS monitor: failed to read from nmea source\n");
			continue;
		}
		if (!cnt) {
			continue;
		}
		ptr = input;
		do {
			if (!nmea_parse(np, ptr, cnt, &rmc, &parsed)) {
		        clock_gettime(CLOCK_MONOTONIC, &rxtime);
				pr_info("GPS monitor: UTC time sec:%ld nsec:%ld, rmc_fix_valid:%d\n", \
						rmc.ts.tv_sec, rmc.ts.tv_nsec, rmc.fix_valid);
				pr_info("GPS monitor: monotonic time sec:%ld nsec:%ld\n", rxtime.tv_sec,  rxtime.tv_nsec);
				pthread_mutex_lock(&s->mutex);
				s->local_monotime = rxtime;
				s->rmc_utctime = rmc.ts;
				s->rmc_fix_valid = rmc.fix_valid;
				pthread_mutex_unlock(&s->mutex);
			}
			cnt -= parsed;
			ptr += parsed;
		} while (cnt);
	}

	nmea_parser_destroy(np);
	if (pfd.fd != -1) {
		close(pfd.fd);
	}
	return NULL;
}

struct  gps_monitor* create_gps_monitor()
{
	struct  gps_monitor *gps_info;
	int err;

	gps_info = (struct  gps_monitor *) calloc(1, sizeof(*gps_info));
	if (!gps_info) {
		return NULL;
	}

	pthread_mutex_init(&gps_info->mutex, NULL);
	err = pthread_create(&gps_info->worker, NULL, monitor_nmea_status, gps_info);
	if (err) {
		pr_err("GPS monitor: failed to create gps monitor worker thread: %s\n", strerror(err));
		free(gps_info);
		return NULL;
	}

	return gps_info;
}

int get_gps_time(struct  gps_monitor *gps_info, struct timespec rxtime, struct timespec *ts, int retry)
{
	int ret = -1;
    while(ret && retry >= 0)
	{
	    pthread_mutex_lock(&gps_info->mutex);
	    if (gps_info->rmc_fix_valid == 0){
		    pr_warn("GPS no valid signal\n");
		    ret = -1;
	    }
	    else if (gps_info->local_monotime.tv_sec  < rxtime.tv_sec)
	    {
		    ret = -1;
	    } else if ((gps_info->local_monotime.tv_sec  == rxtime.tv_sec) && (gps_info->local_monotime.tv_nsec < rxtime.tv_nsec))
	    {
		    ret = -1;
	    }
	    else
	    {
		    *ts = gps_info->rmc_utctime;
		    ret = 0;
	    }
	    pthread_mutex_unlock(&gps_info->mutex);
        usleep(50000);
		retry--;
	}
	return ret;
}
