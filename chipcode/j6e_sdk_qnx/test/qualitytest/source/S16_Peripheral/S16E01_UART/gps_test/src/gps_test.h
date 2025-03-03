/**
 * @file nmea.h
 * @note Copyright (C) 2020 Richard Cochran <richardcochran@gmail.com>
 * @note SPDX-License-Identifier: GPL-2.0+
 */
#ifndef HAVE_NMEA_H
#define HAVE_NMEA_H

#include <stdbool.h>
#include <time.h>
#include <poll.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_RMC_AGE	5000000000ULL
#define NMEA_TMO	2000 /*milliseconds*/

#define ADJ_TAI 0x0080
#define ADJ_NANO 0x2000
#define ADJ_SETOFFSET 0x0100

struct gps_monitor{
	pthread_t worker;
	pthread_mutex_t mutex;
	struct {
		struct timespec local_monotime;
		struct timespec rmc_utctime;
		bool rmc_fix_valid;
	};
};

/** Opaque type. */
struct nmea_parser;

struct nmea_rmc {
	struct timespec ts;
	bool fix_valid;
};

struct  gps_monitor * create_gps_monitor();
int get_gps_time(struct  gps_monitor *gps_info, struct timespec rxtime, struct timespec *ts, int retry);
/**
 * Opens a serial port device.
 * @param name		Serial port device to open.
 * @param bps		Baud rate in bits per second.
 * @param icrnl		Pass 1 to map CR to NL on input, zero otherwise.
 * @param hwfc		Pass 1 to enable hardware flow control, zero otherwise.
 * @return		An open file descriptor on success, -1 otherwise.
 */
int serial_open(const char *name, int bps, int icrnl, int hwfc);




/**
 * Parses NMEA RMC sentences out of a given buffer.
 * @param np		Pointer obtained via nmea_parser_create().
 * @param buf		Pointer to the data to be parsed.
 * @param buflen	Length of 'buf' in bytes.
 * @param rmc		Pointer to hold the result.
 * @param parsed	Returns the number of bytes parsed, possibly less than buflen.
 * @return		Zero on success, non-zero otherwise.
 */
int nmea_parse(struct nmea_parser *np, const char *buf, int buflen,
	       struct nmea_rmc *rmc, int *parsed);

/**
 * Creates an instance of an NMEA parser.
 * @return	Pointer to a new instance on success, NULL otherwise.
 */
struct nmea_parser *nmea_parser_create(void);

/**
 * Destroys an NMEA parser instance.
 * @param np	Pointer obtained via nmea_parser_create().
 */
void nmea_parser_destroy(struct nmea_parser *np);

#endif

