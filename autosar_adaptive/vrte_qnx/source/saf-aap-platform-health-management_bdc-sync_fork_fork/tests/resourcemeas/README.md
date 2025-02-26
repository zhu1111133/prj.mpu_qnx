Resource Measurement Scripts
============================

  These scripts were developed on Win 10 host and VRTE prp images (qemu).

measure_cpuload.sh 
------------------

  Gets accumulated cpu time for rb-phmd, example output:

         $ # ./measure_cpuload.sh
         
         measure_cpuload.sh - get accumulated cpu time for rb-phmd
         
         Hint: parameters to this script will be passed on to rb-phmd.
         
         Slay rb-phmd...
         Start rb-phmd and get utime,stime for 1s, 5s and 10s...
         Info and Error logging via DLT enabled !
         ...
         
         Results from /tmp/measure/measure_runtime.log:
         name  utime  stime
         ./rb-phmd   0.185  0.015
         name  utime  stime
         ./rb-phmd   0.335  0.016
         name  utime  stime
         ./rb-phmd   0.639  0.019

  utime = accumulated cpu time since process was started  
  stime = accumulated cpu time of kernel and drivers caused by process

  We can use utime to calculate cpu load caused by rb-phmd:  
  .185s / 1s = .185 = **18.5%** for the 1st sec,  
  (.335s - .185s) / 5s = .030  = **3%** for the next 5sec,  
  (.639s - .335s) / 10s = .030 = **3%** for the next 10sec

measure_dynmem.sh
-----------------

  Gets various information from the rb-phmd process and target:

         measure_dynmem.sh - fetches memory data from running target
         
         tmpdir= /tmp/measure
         
         
         Start data collection:
         1. get general memory stats
         2. get shared memories names and sizes
         3. get mqueue names
         4. get mq names
         5. get rough memory stats
         6. get detailled memory stats .
         7. get file descriptor table
         8. get threads overview
         9. get temp directory and sizes

         Done. All data files are stored in /tmp/measure:
         total 38
         -rw-r--r--   2       138 Jan 25 13:48 measure_cpuload.log
         -rw-r--r--   2       138 Jan 25 13:28 measure_runtime.log
         -rw-r--r--   2         0 Jan 25 13:34 mq.log
         -rw-r--r--   2       593 Jan 25 13:51 mqueue.log
         -rw-r--r--   2     10920 Jan 25 13:51 pidin.log
         -rw-r--r--   2     20242 Jan 25 13:51 pidin_fds.log
         -rw-r--r--   2     74202 Jan 25 13:51 pidin_mem.log
         -rw-------   2     12513 Jan 25 13:34 pmap_2514978.log
         -rw-------   2     12513 Jan 25 13:51 pmap_2981920.log
         -rw-r--r--   2      1268 Jan 25 13:51 shmem.log
         -rw-r--r--   2       703 Jan 25 13:51 tmp.log
         -rw-r--r--   2        56 Jan 25 13:51 uname.log
         -rw-r--r--   2      1297 Jan 25 13:51 vmstats.log
  
  The main file would be pidin_mem.log, there you can find the data and
  code size and also derived how much memory is allocated and actually reserved.

  Also interesting is shmem.log because this might contain /pmh/ files for
  IPC communication between the daemon and the library.
