#ifndef _UAPI_LINUX_TIMEX_H
#define _UAPI_LINUX_TIMEX_H

struct __kernel_timex_timeval {
	long long       tv_sec;
	long long		tv_usec;
};

struct __kernel_timex {
	unsigned int modes;	/* mode selector */
	int :32;            /* pad */
	long long offset;	/* time offset (usec) */
	long long freq;	/* frequency offset (scaled ppm) */
	long long maxerror;/* maximum error (usec) */
	long long esterror;/* estimated error (usec) */
	int status;		/* clock command/status */
	int :32;            /* pad */
	long long constant;/* pll time constant */
	long long precision;/* clock precision (usec) (read only) */
	long long tolerance;/* clock frequency tolerance (ppm)
				   * (read only)
				   */
	struct __kernel_timex_timeval time;	/* (read only, except for ADJ_SETOFFSET) */
	long long tick;	/* (modified) usecs between clock ticks */

	long long ppsfreq;/* pps frequency (scaled ppm) (ro) */
	long long jitter; /* pps jitter (us) (ro) */
	int shift;              /* interval duration (s) (shift) (ro) */
	int :32;            /* pad */
	long long stabil;            /* pps stability (scaled ppm) (ro) */
	long long jitcnt; /* jitter limit exceeded (ro) */
	long long calcnt; /* calibration intervals (ro) */
	long long errcnt; /* calibration errors (ro) */
	long long stbcnt; /* stability limit exceeded (ro) */

	int tai;		/* TAI offset (ro) */

	int  :32; int  :32; int  :32; int  :32;
	int  :32; int  :32; int  :32; int  :32;
	int  :32; int  :32; int  :32;
};

struct timex_timeval {
	long long       tv_sec;
	long long		tv_usec;
};

struct timex {
	unsigned int modes;	/* mode selector */
	int :32;            /* pad */
	long long offset;	/* time offset (usec) */
	long long freq;	/* frequency offset (scaled ppm) */
	long long maxerror;/* maximum error (usec) */
	long long esterror;/* estimated error (usec) */
	int status;		/* clock command/status */
	int :32;            /* pad */
	long long constant;/* pll time constant */
	long long precision;/* clock precision (usec) (read only) */
	long long tolerance;/* clock frequency tolerance (ppm)
				   * (read only)
				   */
	struct timex_timeval time;	/* (read only, except for ADJ_SETOFFSET) */
	long long tick;	/* (modified) usecs between clock ticks */

	long long ppsfreq;/* pps frequency (scaled ppm) (ro) */
	long long jitter; /* pps jitter (us) (ro) */
	int shift;              /* interval duration (s) (shift) (ro) */
	int :32;            /* pad */
	long long stabil;            /* pps stability (scaled ppm) (ro) */
	long long jitcnt; /* jitter limit exceeded (ro) */
	long long calcnt; /* calibration intervals (ro) */
	long long errcnt; /* calibration errors (ro) */
	long long stbcnt; /* stability limit exceeded (ro) */

	int tai;		/* TAI offset (ro) */

	int  :32; int  :32; int  :32; int  :32;
	int  :32; int  :32; int  :32; int  :32;
	int  :32; int  :32; int  :32;
};

/*
 * Mode codes (timex.mode)
 */
#define ADJ_OFFSET		0x0001U	/* time offset */
#define ADJ_FREQUENCY		0x0002U	/* frequency offset */
#define ADJ_MAXERROR		0x0004U	/* maximum time error */
#define ADJ_ESTERROR		0x0008U	/* estimated time error */
#define ADJ_STATUS		0x0010U	/* clock status */
#define ADJ_TIMECONST		0x0020U	/* pll time constant */
#define ADJ_TAI			0x0080U	/* set TAI offset */
#define ADJ_SETOFFSET		0x0100U  /* add 'time' to current time */
#define ADJ_MICRO		0x1000U	/* select microsecond resolution */
#define ADJ_NANO		0x2000U	/* select nanosecond resolution */
#define ADJ_TICK		0x4000U	/* tick value */

#ifndef __KERNEL__
#define ADJ_OFFSET_SINGLESHOT	0x8001U	/* old-fashioned adjtime */
#define ADJ_OFFSET_SS_READ	0xa001U	/* read-only adjtime */
#endif

/* NTP userland likes the MOD_ prefix better */
#define MOD_OFFSET	ADJ_OFFSET
#define MOD_FREQUENCY	ADJ_FREQUENCY
#define MOD_MAXERROR	ADJ_MAXERROR
#define MOD_ESTERROR	ADJ_ESTERROR
#define MOD_STATUS	ADJ_STATUS
#define MOD_TIMECONST	ADJ_TIMECONST
#define MOD_TAI	ADJ_TAI
#define MOD_MICRO	ADJ_MICRO
#define MOD_NANO	ADJ_NANO


/*
 * Status codes (timex.status)
 */
#define STA_PLL		0x0001U	/* enable PLL updates (rw) */
#define STA_PPSFREQ	0x0002U	/* enable PPS freq discipline (rw) */
#define STA_PPSTIME	0x0004U	/* enable PPS time discipline (rw) */
#define STA_FLL		0x0008U	/* select frequency-lock mode (rw) */

#define STA_INS		0x0010U	/* insert leap (rw) */
#define STA_DEL		0x0020U	/* delete leap (rw) */
#define STA_UNSYNC	0x0040U	/* clock unsynchronized (rw) */
#define STA_FREQHOLD	0x0080U	/* hold frequency (rw) */

#define STA_PPSSIGNAL	0x0100U	/* PPS signal present (ro) */
#define STA_PPSJITTER	0x0200U	/* PPS signal jitter exceeded (ro) */
#define STA_PPSWANDER	0x0400U	/* PPS signal wander exceeded (ro) */
#define STA_PPSERROR	0x0800U	/* PPS signal calibration error (ro) */

#define STA_CLOCKERR	0x1000U	/* clock hardware fault (ro) */
#define STA_NANO	0x2000U	/* resolution (0 = us, 1 = ns) (ro) */
#define STA_MODE	0x4000U	/* mode (0 = PLL, 1 = FLL) (ro) */
#define STA_CLK		0x8000U	/* clock source (0 = A, 1 = B) (ro) */

/* read-only bits */
#define STA_RONLY (STA_PPSSIGNAL | STA_PPSJITTER | STA_PPSWANDER | \
	STA_PPSERROR | STA_CLOCKERR | STA_NANO | STA_MODE | STA_CLK)

/*
 * Clock states (time_state)
 */
#define TIME_OK		0	/* clock synchronized, no leap second */
#define TIME_INS	1	/* insert leap second */
#define TIME_DEL	2	/* delete leap second */
#define TIME_OOP	3	/* leap second in progress */
#define TIME_WAIT	4	/* leap second has occurred */
#define TIME_ERROR	5	/* clock not synchronized */
#define TIME_BAD	TIME_ERROR /* bw compat */


#endif /* _UAPI_LINUX_TIMEX_H */
