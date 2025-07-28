#!/bin/sh

me=${0##*/}
tmpdir=/tmp/measure
pidin_args='-p rb-phmd -f aNcdmuvJz'

print
print "$me - get accumulated cpu time for rb-phmd"
print
print "Hint: parameters to this script will be passed on to rb-phmd."
print

print 'Slay rb-phmd...'
slay rb-phmd
sleep 1
rm -f /dev/mqueue/phm

print 'Start rb-phmd and get utime,stime for 1s, 5s and 10s...'
cd /opt/vrte/saf-aap-platform-health-management/bin
LD_PRELOAD=/opt/vrte/lib/librb-phm.so:/opt/vrte/lib/libexm-mock-lib.so ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/saf-aap-platform-health-management/etc/ecu-cfg PROCESSIDENTIFIER=rb-phmd ./rb-phmd $* &
sleep 1
pidin $pidin_args > $tmpdir/measure_cpuload.log
print -n '.'
sleep 5
pidin $pidin_args >> $tmpdir/measure_cpuload.log
print -n '.'
sleep 10
pidin $pidin_args >> $tmpdir/measure_cpuload.log
print '.'
print
print "Results from $tmpdir/measure_cpuload.log:"
cat $tmpdir/measure_cpuload.log
