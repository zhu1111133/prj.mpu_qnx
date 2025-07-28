# Makefile for rb-aptpd2

AUTOMAKE_OPTIONS = subdir-objects
lib_LTLIBRARIES = $(LIBPTPD2_LIBS_LA)
bin_PROGRAMS = rb-aptpd2
man_MANS = ptpd2.8 ptpd2.conf.5

AM_CFLAGS	= $(SNMP_CFLAGS) $(PCAP_CFLAGS) -Wall -fexceptions
AM_CPPFLAGS	= $(SNMP_CPPFLAGS) $(PCAP_CPPFLAGS)
AM_LDFLAGS	= $(SNMP_LIBS) $(PCAP_LIBS)

if LINUX_KERNEL_HEADERS
AM_CFLAGS += $(LINUX_KERNEL_INCLUDES)
endif
AM_CPPFLAGS    += -DDATADIR='"$(datadir)"' $(PTP_DBL) $(PTP_DAEMON) $(PTP_EXP) $(PTP_SNMP) $(PTP_PCAP) $(PTP_STATISTICS) $(PTP_SLAVE_ONLY) $(PTP_PTIMERS) $(PTP_UNICAST_MAX) $(PTP_DISABLE_SOTIMESTAMPING)

AM_CPPFLAGS    += -I${$DEP_DIR}/include

# Robert Bosch Modifications - START ##########################################

AM_CPPFLAGS += -I$(top_srcdir) $(RB_CPPFLAGS)

AM_LDFLAGS    += -L$(top_srcdir) $(RB_LDFLAGS) $(RB_LIBS)

# Robert Bosch Modifications - END ##########################################
NULL=

#VERSION = 2.3.1
#SHAREDLIBVER = $(SHAREDLIB).$(VERSION)
#	ptp_timers.c

EXTRA_DIST = def

# All characters in the name except for letters, numbers, the strudel (@)
# and the underscore are turned into underscores when making variable
# references.
rb_aptpd2_SOURCES =				\
	arith.c				\
	bmc.c				\
	constants.h			\
	ptp_primitives.h		\
	ptp_datatypes.h			\
	datatypes.h			\
	dep/constants_dep.h		\
	dep/datatypes_dep.h		\
	dep/ipv4_acl.h			\
	dep/ipv4_acl.c			\
	dep/msg.c			\
	dep/net.c			\
	dep/ptpd_dep.h			\
	dep/eventtimer.h		\
	dep/eventtimer.c		\
	ptp_timers.h			\
	ptp_timers.c			\
	dep/servo.c			\
	dep/iniparser/dictionary.h	\
	dep/iniparser/iniparser.h	\
	dep/iniparser/dictionary.c	\
	dep/iniparser/iniparser.c	\
	dep/configdefaults.h		\
	dep/configdefaults.c		\
	dep/daemonconfig.h		\
	dep/daemonconfig.c		\
	dep/startup.c			\
	dep/sys.c			\
	display.c			\
	management.c			\
	signaling.c			\
	protocol.c			\
	dep/ntpengine/ntp_isc_md5.c	\
	dep/ntpengine/ntp_isc_md5.h	\
	dep/ntpengine/ntpdcontrol.c	\
	dep/ntpengine/ntpdcontrol.h	\
	timingdomain.h			\
	timingdomain.c			\
	dep/alarms.h			\
	dep/alarms.c			\
	ptpd.c				\
	ptpd.h				\
	rb_impl/src/Ptpd_Rb_Consumer.c				\
	rb_impl/src/Ptpd_Rb_Provider.c				\
	rb_impl/src/Ptpd_Rb.c				\
	rb_impl/src/Ptpd_Rb_Arith.c				\
	$(NULL)

# SNMP
if SNMP
rb_aptpd2_SOURCES += dep/snmp.c
endif

# STATISTICS
if STATISTICS
rb_aptpd2_SOURCES += dep/statistics.h
rb_aptpd2_SOURCES += dep/statistics.c
rb_aptpd2_SOURCES += dep/outlierfilter.h
rb_aptpd2_SOURCES += dep/outlierfilter.c
endif

# posix timers
if PTIMERS
rb_aptpd2_SOURCES +=dep/eventtimer_posix.c
else
rb_aptpd2_SOURCES +=dep/eventtimer_itimer.c
endif

CSCOPE = cscope
GTAGS = gtags
DOXYGEN = doxygen

TAGFILES = GPATH GRTAGS GSYMS GTAGS cscope.in.out cscope.out cscope.po.out

dist:
	cd .. && make dist

#tags:
#	$(CSCOPE) -R -q -b
#	$(GTAGS)
#	$(DOXYGEN) Doxyfile
