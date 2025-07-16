#!/bin/ksh

get_pmap_data () {
	if [[ -f /proc/$1/pmap ]]; then
		cp /proc/$1/pmap $tmpdir/pmap_$1.log 
		print -n '.'
	fi	
} 

me=${0##*/}
print
print "$me - fetches memory data from running target"
print
# written by Clemens Kutz

# argument check
if [[ $# -eq 0 ]];then
	print "$me [-all | <PROCESS NAME> ... ]"
	print 
	print  Examples:
	print
	print "   $me -all"
	print "   $me rb-dlt rb-exmd"
	print
	exit
fi
if [[ $1 != -all ]];then
	filter=1
fi

# config
tmpdir=/tmp/measure
print "tmpdir= $tmpdir"
print

# create outdir if necessary
mkdir $tmpdir 2> /dev/null

#log uname
uname -a > $tmpdir/uname.log

print
print Start data collection:
print 1. get general memory stats
cat /proc/vm/stats > $tmpdir/vmstats.log

print 2. get shared memories names and sizes
find /dev/shmem -fprintf $tmpdir/shmem.log "%p,%s\n"

print -n 3. get mqueue names
if [[ -d /dev/mqueue ]]; then
	find /dev/mqueue/* -fprint $tmpdir/mqueue.log 2> /dev/null
	print
else
	print - skipped
fi

print -n 4. get mq names
if [[ -d /dev/mq ]]; then
	find /dev/mq/* -fprint $tmpdir/mq.log 2> /dev/null 
	print
else
	print - skipped
fi

print 5. get rough memory stats
pidin mem > $tmpdir/pidin_mem.log &

print -n '6. get detailled memory stats '
if [[ $filter -gt 0 ]];then
	while [[ $# -gt 0 ]]; do
		pid=$(pidin -fa -P $1|awk '(FNR==2){print $1}')
		get_pmap_data $pid
		shift
	done
else
	for pid in $(pidin -fa); do
		get_pmap_data $pid
	done
fi
print

print 7. get file descriptor table
pidin fds > $tmpdir/pidin_fds.log &

print 8. get threads overview
pidin > $tmpdir/pidin.log &

print 9. get temp directory and sizes
find /tmp/* ! -pname *$tmpdir* -fprintf $tmpdir/tmp.log "%p,%s\n"

print
print "Done. All data files are stored in $tmpdir:"
sleep 1
ls -log $tmpdir/