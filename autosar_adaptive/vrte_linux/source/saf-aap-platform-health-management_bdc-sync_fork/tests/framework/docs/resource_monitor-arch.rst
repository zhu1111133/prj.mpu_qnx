.. _arch-resource_monitor:

#################################
Resource Measurement Framework
#################################

.. toctree::
 :maxdepth: 2

Resource Measurement Approach
=============================

.. uml:: resource_measurement-arch.puml
         :caption: Resource Measurement Approach

The resource measurement consists of three different parts:

1. Python Test Infrastructure (pytest)
2. resource_monitor program for raw data collection
3. Python-based metric calculation based on captured raw data

The binary test implemented in pytest starts an executable called `resource_monitor` which itself will fork the phmd executable.
As a parent process, the `resource_monitor` knows the PID of its child process and start obtaining raw measurement data from the proc filesystem immediately.
The raw data is collected as a log file in the filesystem and will be downloaded to the host system when the test execution is finished.
Based on the raw data we calculate memory and cpu utilization using a python script.

Metric Calculation
==================

Configuration Size
------------------

For both Linux and Qnx the configuration size is obtained with a simple `ls -lah` command executed on the target, showing the number of bytes for a flatbuffer configuration file.

CPU utilization
----------------

For calculating the CPU utilization, we obtain samples of the sutime of the target process in a specific interval.
The sutime is the time that the process has spent executing on the CPU (in either kernel or user mode).
With multiple samples, the CPU utilization of a specific process can be easily calculated as:

.. math::

   100 * \frac{sutime_{t+1} - sutime_{t} }{Timestamp_{t+1} - Timestamp_{t}}

The same kind of calculation is done by tools such as `top`.

For Linux, the `sutime` is obtained via /proc/[PID]/stat, entries `stime` and `utime` where `stime` is the time the process has been scheduled in kernel mode and `utime` the amount of time in user mode.
The `stime` and `utime` are reported in clock ticks and can be converted to seconds by dividing the amount of clock ticks per second (which can be retrieved via `sysconf(_SC_CLK_TCK)` syscall).
For details refer to [proc]_. Note that the measurement accuracy depends on how long a clock tick is. Long clock ticks (e.g. 10ms) may produce inaccurate measurements for processes with low CPU load.

For QNX, the `sutime` can be obtained by opening /proc/[PID]/as and retrieving the sutime via `devctl` systemcall with `DCMD_PROC_TIDSTATUS` flag.
QNX reports `sutime` as a value in nanoseconds. For details refer to [qnx_proc]_, [qnx_cpu]_, [qnx_devctl]_ and [qnx_threadinfo]_.

Memory Utilization
------------------

The memory utilization of a process is categorized into:

* Lib(kB)
    - Memory taken up by shared libraries. This counts the complete memory of the shared library in RAM.
* Heap(kB): The current heap usage
* Stack(kB): The current stack usage
* Shmem(kB)
    - Memory taken up shared memory usage. This counts the complete memory of shmem file.
* Code(kB)
    - the .text segment of the executable, including readonly code (constants) as well as executable code
* Data(kB): Memory for initialized and uninitialized data (bss segment in QNX)
* Other(kB): Catch-all for other types of memory that cannot be mapped to other categories (Only relevant for Linux)

Note that the shared memory and shared library size that is measured will be completely accounted to the single process that we measure, when in reality this memory is used by multiple processes.
For a general introduction to the different memory categories refer to [mem_categories]_.

The following section discusses the differences between Linux and Qnx.


**QNX Specifics**

The memory data for a QNX process is obtained via /proc/[PID]/pmap. The interpretation of the pmap entries has mostly been taken from [sys_measures]_.

.. raw:: html

   <details>
   <summary><a>Sample /proc/[PID]/pmap file content</a></summary>

.. code-block::

    vaddr,size,flags,prot,maxprot,dev,ino,offset,rsv,guardsize,refcnt,mapcnt,path
    0x00000013bec28000,0x0000000000036000,0x00010071,0x05,0x0f,0x00000802,0x00000000c000001b,0x0000000000000000,0x0000000000000000,0x00000000,0x0000017b,0x00000179,/proc/boot/ldqnx-64.so.2
    0x00000013bec5e000,0x00000000001ff000,0x000800a2,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000036000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bee5d000,0x0000000000002000,0x00010072,0x01,0x0f,0x00000802,0x00000000c000001b,0x0000000000035000,0x0000000000002000,0x00000000,0x0000017b,0x00000179,/proc/boot/ldqnx-64.so.2
    0x00000013bee5f000,0x0000000000001000,0x00010072,0x03,0x0f,0x00000802,0x00000000c000001b,0x0000000000037000,0x0000000000001000,0x00000000,0x0000017b,0x00000179,/proc/boot/ldqnx-64.so.2
    0x00000013bee60000,0x0000000000001000,0x00080032,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bee61000,0x0000000000014000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000025,0x0000000000000000,0x0000000000000000,0x00000000,0x00000004,0x00000002,/opt/vrte/lib/librb-state-client.so
    0x00000013bee75000,0x0000000000200000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000014000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf075000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf076000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x0000000000000025,0x0000000000015000,0x0000000000001000,0x00000000,0x00000004,0x00000002,/opt/vrte/lib/librb-state-client.so
    0x00000013bf077000,0x0000000000001000,0x00080032,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf078000,0x000000000000d000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000024,0x0000000000000000,0x0000000000000000,0x00000000,0x00000004,0x00000002,/opt/vrte/lib/librb-ara-exec-state-client.so
    0x00000013bf085000,0x0000000000200000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x000000000000d000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf285000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf286000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x0000000000000024,0x000000000000e000,0x0000000000001000,0x00000000,0x00000004,0x00000002,/opt/vrte/lib/librb-ara-exec-state-client.so
    0x00000013bf287000,0x0000000000002000,0x00080032,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000002000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf289000,0x0000000000095000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000023,0x0000000000000000,0x0000000000000000,0x00000000,0x00000006,0x00000004,/opt/vrte/lib/libcom-communication-manager.so
    0x00000013bf31e000,0x0000000000200000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000095000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf51e000,0x0000000000005000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000005000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf523000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x0000000000000023,0x000000000009a000,0x0000000000001000,0x00000000,0x00000006,0x00000004,/opt/vrte/lib/libcom-communication-manager.so
    0x00000013bf524000,0x0000000000010000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000014,0x0000000000000000,0x0000000000000000,0x00000000,0x00000006,0x00000004,/opt/vrte/lib/librb-aralog-if.so
    0x00000013bf534000,0x0000000000200000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000010000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf734000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf735000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x0000000000000014,0x0000000000011000,0x0000000000001000,0x00000000,0x00000006,0x00000004,/opt/vrte/lib/librb-aralog-if.so
    0x00000013bf736000,0x0000000000036000,0x00000071,0x05,0x0f,0x0000040a,0x000000000000001f,0x0000000000000000,0x0000000000000000,0x00000000,0x00000006,0x00000004,/opt/vrte/lib/librb-aralog-core.so
    0x00000013bf76c000,0x00000000001ff000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000036000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf96b000,0x0000000000002000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000002000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bf96d000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x000000000000001f,0x0000000000037000,0x0000000000001000,0x00000000,0x00000006,0x00000004,/opt/vrte/lib/librb-aralog-core.so
    0x00000013bf96e000,0x0000000000024000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000011,0x0000000000000000,0x0000000000000000,0x00000000,0x00000008,0x00000006,/opt/vrte/lib/libflatcfg.so
    0x00000013bf992000,0x00000000001ff000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000024000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bfb91000,0x0000000000002000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000002000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bfb93000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x0000000000000011,0x0000000000025000,0x0000000000001000,0x00000000,0x00000008,0x00000006,/opt/vrte/lib/libflatcfg.so
    0x00000013bfb94000,0x000000000000d000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000022,0x0000000000000000,0x0000000000000000,0x00000000,0x00000006,0x00000004,/opt/vrte/lib/libpipc.so
    0x00000013bfba1000,0x00000000001ff000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x000000000000d000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bfda0000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bfda1000,0x0000000000004000,0x00000072,0x03,0x0f,0x0000040a,0x0000000000000022,0x000000000000d000,0x0000000000004000,0x00000000,0x00000006,0x00000004,/opt/vrte/lib/libpipc.so
    0x00000013bfda5000,0x0000000000004000,0x00080032,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000004000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bfda9000,0x0000000000009000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000026,0x0000000000000000,0x0000000000000000,0x00000000,0x00000008,0x00000006,/opt/vrte/lib/librb-ara-exec.so
    0x00000013bfdb2000,0x0000000000200000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000009000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bffb2000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013bffb3000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x0000000000000026,0x000000000000a000,0x0000000000001000,0x00000000,0x00000008,0x00000006,/opt/vrte/lib/librb-ara-exec.so
    0x00000013bffb4000,0x000000000000a000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000015,0x0000000000000000,0x0000000000000000,0x00000000,0x00000008,0x00000006,/opt/vrte/lib/librb-json-parser.so
    0x00000013bffbe000,0x00000000001ff000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x000000000000a000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c01bd000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c01be000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x0000000000000015,0x000000000000a000,0x0000000000001000,0x00000000,0x00000008,0x00000006,/opt/vrte/lib/librb-json-parser.so
    0x00000013c01bf000,0x0000000000006000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000017,0x0000000000000000,0x0000000000000000,0x00000000,0x00000008,0x00000006,/opt/vrte/lib/libcore-types.so
    0x00000013c01c5000,0x00000000001ff000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000006000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c03c4000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c03c5000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x0000000000000017,0x0000000000006000,0x0000000000001000,0x00000000,0x00000008,0x00000006,/opt/vrte/lib/libcore-types.so
    0x00000013c03c6000,0x00000000000dc000,0x00000071,0x05,0x0f,0x0000040a,0x000000000000001a,0x0000000000000000,0x0000000000000000,0x00000000,0x0000000c,0x0000000a,/opt/vrte/lib/libc++.so.1
    0x00000013c04a2000,0x00000000001ff000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x00000000000dc000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c06a1000,0x0000000000008000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000008000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c06a9000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x000000000000001a,0x00000000000e3000,0x0000000000001000,0x00000000,0x0000000c,0x0000000a,/opt/vrte/lib/libc++.so.1
    0x00000013c06aa000,0x0000000000002000,0x00080032,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000002000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c06ac000,0x0000000000036000,0x00010071,0x05,0x0f,0x00000802,0x00000000c000002c,0x0000000000000000,0x0000000000000000,0x00000000,0x0000017b,0x00000179,/lib/libm.so.3
    0x00000013c06e2000,0x00000000001ff000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000036000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c08e1000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c08e2000,0x0000000000001000,0x00010072,0x03,0x0f,0x00000802,0x00000000c000002c,0x0000000000036000,0x0000000000001000,0x00000000,0x0000017b,0x00000179,/lib/libm.so.3
    0x00000013c08e3000,0x00000000000b1000,0x00010071,0x05,0x0f,0x00000802,0x00000000c0000017,0x0000000000000000,0x0000000000000000,0x00000000,0x0000017b,0x00000179,/lib/libc.so.5
    0x00000013c0994000,0x0000000000200000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x00000000000b1000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c0b94000,0x0000000000004000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000004000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c0b98000,0x0000000000002000,0x00010072,0x03,0x0f,0x00000802,0x00000000c0000017,0x00000000000b5000,0x0000000000002000,0x00000000,0x0000017b,0x00000179,/lib/libc.so.5
    0x00000013c0b9a000,0x0000000000003000,0x00080032,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000003000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c0b9d000,0x0000000000016000,0x00010071,0x05,0x0f,0x00000802,0x00000000c0000019,0x0000000000000000,0x0000000000000000,0x00000000,0x0000017b,0x00000179,/lib/libgcc_s.so.1
    0x00000013c0bb3000,0x00000000001ff000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000016000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c0db2000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c0db3000,0x0000000000001000,0x00010072,0x03,0x0f,0x00000802,0x00000000c0000019,0x0000000000016000,0x0000000000001000,0x00000000,0x0000017b,0x00000179,/lib/libgcc_s.so.1
    0x00000013c0db4000,0x0000000000002000,0x00000071,0x05,0x0f,0x0000040a,0x000000000000001b,0x0000000000000000,0x0000000000000000,0x00000000,0x0000000c,0x0000000a,/opt/vrte/lib/libcatalog.so.1
    0x00000013c0db6000,0x00000000001ff000,0x00080022,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000002000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c0fb5000,0x0000000000001000,0x00080032,0x01,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00000000,0x00000000,0x00000220,{bss}
    0x00000013c0fb6000,0x0000000000001000,0x00000072,0x03,0x0f,0x0000040a,0x000000000000001b,0x0000000000002000,0x0000000000001000,0x00000000,0x0000000c,0x0000000a,/opt/vrte/lib/libcatalog.so.1
    0x000000235a284000,0x0000000000003000,0x00000001,0x03,0x0f,0x00000001,0x0000000019817679,0x0000000000000000,0x0000000000000000,0x00000000,0x00000003,0x00000001,/dev/shmem/phm_librb_phmtest_process_0_1589586269_prototype_0
    0x000000235a287000,0x0000000000003000,0x00000001,0x03,0x0f,0x00000001,0x00000000198177f9,0x0000000000000000,0x0000000000000000,0x00000000,0x00000003,0x00000001,/dev/shmem/phm_librb_phmtest_process_1_1589586269_prototype_0
    0x000000235a28a000,0x0000000000003000,0x00000001,0x03,0x0f,0x00000001,0x00000000198170b9,0x0000000000000000,0x0000000000000000,0x00000000,0x00000003,0x00000001,/dev/shmem/phm_stm_fake_process_1589586269_prototype_0
    0x000000235a28d000,0x0000000000003000,0x00000001,0x03,0x0f,0x00000001,0x0000000019817369,0x0000000000000000,0x0000000000000000,0x00000000,0x00000003,0x00000001,/dev/shmem/phm_exm_fake_process_1589586269_prototype_0
    0x000000235a290000,0x0000000000003000,0x00000001,0x03,0x0f,0x00000001,0x0000000019817d19,0x0000000000000000,0x0000000000000000,0x00000000,0x00000003,0x00000001,/dev/shmem/phm_librb_phmtest_process_0_4087037048_prototype_1
    0x000000235a293000,0x0000000000009000,0x00000001,0x03,0x0f,0x00000001,0x000000001986ee89,0x0000000000000000,0x0000000000000000,0x00000000,0x00000004,0x00000002,/dev/shmem/pipc_sd_1
    0x000000395e512000,0x0000000000061000,0x00000071,0x05,0x0f,0x0000040a,0x0000000000000061,0x0000000000000000,0x0000000000000000,0x00000000,0x00000005,0x00000003,/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd
    0x000000395e573000,0x0000000000200000,0x000800a2,0x00,0x0f,0x00000001,0x0000000000000003,0x0000000000061000,0x0000000000000000,0x00000000,0x00000000,0x00000220,{bss}
    0x000000395e773000,0x0000000000003000,0x00000032,0x01,0x0f,0x0000040a,0x0000000000000061,0x0000000000061000,0x0000000000003000,0x00000000,0x00000005,0x00000003,/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd
    0x000000395e776000,0x0000000000001000,0x00000032,0x03,0x0f,0x0000040a,0x0000000000000061,0x0000000000064000,0x0000000000001000,0x00000000,0x00000005,0x00000003,/opt/vrte/saf-aap-platform-health-management/bin/rb-phmd
    0x0000004142538000,0x0000000000080000,0x00081082,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000005000,0x00001000,0x00000000,0x00000220,{stack}
    0x00000041425ba000,0x0000000000040000,0x00081082,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000003000,0x00001000,0x00000000,0x00000220,{stack}
    0x00000041425fc000,0x0000000000040000,0x00081082,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00001000,0x00000000,0x00000220,{stack}
    0x000000414263e000,0x0000000000040000,0x00081082,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00001000,0x00000000,0x00000220,{stack}
    0x0000004142680000,0x0000000000040000,0x00081082,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000001000,0x00001000,0x00000000,0x00000220,{stack}
    0x00000057296c0000,0x0000000000059000,0x00080002,0x03,0x0f,0x00000001,0x0000000000000003,0x0000000000000000,0x0000000000059000,0x00000000,0x00000000,0x00000220,{heap}


.. raw:: html

   </details>
   </br>


Memory is accounted to the `Lib` if the path of a pmap entry matches the pattern "\*.so" or the path of a pmap entry is "{bss}", but the last non-bss entry was accounted to `Lib`.
In case the `rsv` value of such entry is 0, we count the `size` entry, otherwise the `rsv` value.
Note: The `rsv` is 0 if the memory region is backed by a file. Refer to [qnx_mem]_.

Memory is accounted to the `Heap` if the path of a pmap entry matches "{heap}". We count the `rsv` value.

Memory is accounted to the `Stack` if the path of a pmap entry matches "{stack}". We count the `rsv` value.

Memory is accounted to the `Shmem` if the path of a pmap entry matches "/dev/shmem*". We count the `size` value as `rsv` is zero in this case.

Memory is accounted to the `Code` if the path of a pmap entry matches the executable path and the memory region is marked as executable and readable or readonly (constant data). For executable memory we count the `size` value as `rsv` is zero in this case, for readonly memory the `rsv` value.

Memory is accounted to the `Data` if the path of a pmap entry matches the executable path and the memory region has read or write permissions and `rsv` is non-zero. We count the `rsv` value.

For QNX, the `Other` category is not used and always set to 0kB.


**Linux Specifics**

The memory data for a Linux process is obtained via /proc/[PID]/smaps. See [proc]_ for documentation of this file.

.. raw:: html

   <details>
   <summary><a>Sample /proc/[PID]/smaps file content</a></summary>

.. code-block::

    560e3c62e000-560e3c63d000 r--p 00000000 03:40 102                        /opt/vrte/saf-aap-platform-health-management/bin/rb-phmd
    Size:                 60 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  60 kB
    Pss:                  60 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:        60 kB
    Private_Dirty:         0 kB
    Referenced:           60 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me dw 
    560e3c63d000-560e3c681000 r-xp 0000f000 03:40 102                        /opt/vrte/saf-aap-platform-health-management/bin/rb-phmd
    Size:                272 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 264 kB
    Pss:                 264 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:       264 kB
    Private_Dirty:         0 kB
    Referenced:          264 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me dw 
    560e3c681000-560e3c697000 r--p 00053000 03:40 102                        /opt/vrte/saf-aap-platform-health-management/bin/rb-phmd
    Size:                 88 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  64 kB
    Pss:                  64 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:        64 kB
    Private_Dirty:         0 kB
    Referenced:           64 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me dw 
    560e3c697000-560e3c69a000 r--p 00068000 03:40 102                        /opt/vrte/saf-aap-platform-health-management/bin/rb-phmd
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                  12 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        12 kB
    Referenced:           12 kB
    Anonymous:            12 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me dw ac 
    560e3c69a000-560e3c69b000 rw-p 0006b000 03:40 102                        /opt/vrte/saf-aap-platform-health-management/bin/rb-phmd
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me dw ac 
    560e3c69b000-560e3c6dd000 rw-p 00000000 00:00 0                          [heap]
    Size:                264 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 176 kB
    Pss:                 176 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:       176 kB
    Referenced:          176 kB
    Anonymous:           176 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5e94000000-7f5e94021000 rw-p 00000000 00:00 0 
    Size:                132 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me nr 
    7f5e94021000-7f5e98000000 ---p 00000000 00:00 0 
    Size:              65404 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me nr 
    7f5e98000000-7f5e98021000 rw-p 00000000 00:00 0 
    Size:                132 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me nr 
    7f5e98021000-7f5e9c000000 ---p 00000000 00:00 0 
    Size:              65404 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me nr 
    7f5e9c000000-7f5e9c021000 rw-p 00000000 00:00 0 
    Size:                132 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me nr 
    7f5e9c021000-7f5ea0000000 ---p 00000000 00:00 0 
    Size:              65404 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me nr 
    7f5ea1101000-7f5ea1102000 ---p 00000000 00:00 0 
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me 
    7f5ea1102000-7f5ea1902000 rw-p 00000000 00:00 0 
    Size:               8192 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea1902000-7f5ea1903000 ---p 00000000 00:00 0 
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me 
    7f5ea1903000-7f5ea2103000 rw-p 00000000 00:00 0 
    Size:               8192 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea2103000-7f5ea210c000 rw-s 00000000 00:12 15402                      /dev/shm/pipc_sd_0
    Size:                 36 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  36 kB
    Pss:                  18 kB
    Shared_Clean:         28 kB
    Shared_Dirty:          8 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           36 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:               18 kB
    THPeligible:		0
    VmFlags: rd wr sh mr mw me ms lo 
    7f5ea210c000-7f5ea210f000 rw-s 00000000 00:12 15721                      /dev/shm/phm_librb_phmtest_process_0_4087037048_prototype_1
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr sh mr mw me ms 
    7f5ea210f000-7f5ea2112000 rw-s 00000000 00:12 15720                      /dev/shm/phm_exm_fake_process_1589586269_prototype_0
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr sh mr mw me ms 
    7f5ea2112000-7f5ea2115000 rw-s 00000000 00:12 15719                      /dev/shm/phm_stm_fake_process_1589586269_prototype_0
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr sh mr mw me ms 
    7f5ea2115000-7f5ea2118000 rw-s 00000000 00:12 15718                      /dev/shm/phm_librb_phmtest_process_1_1589586269_prototype_0
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr sh mr mw me ms 
    7f5ea2118000-7f5ea211b000 rw-s 00000000 00:12 15717                      /dev/shm/phm_librb_phmtest_process_0_1589586269_prototype_0
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr sh mr mw me ms 
    7f5ea211b000-7f5ea211c000 ---p 00000000 00:00 0 
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me 
    7f5ea211c000-7f5ea291c000 rw-p 00000000 00:00 0 
    Size:               8192 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea291c000-7f5ea291d000 ---p 00000000 00:00 0 
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me 
    7f5ea291d000-7f5ea3125000 rw-p 00000000 00:00 0 
    Size:               8224 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  36 kB
    Pss:                  36 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        36 kB
    Referenced:           36 kB
    Anonymous:            36 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea3125000-7f5ea3134000 r--p 00000000 03:00 306                        /lib/libm-2.31.so
    Size:                 60 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  60 kB
    Pss:                   7 kB
    Shared_Clean:         60 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           60 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3134000-7f5ea31cd000 r-xp 0000f000 03:00 306                        /lib/libm-2.31.so
    Size:                612 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 296 kB
    Pss:                  46 kB
    Shared_Clean:        296 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          296 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea31cd000-7f5ea3266000 r--p 000a8000 03:00 306                        /lib/libm-2.31.so
    Size:                612 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3266000-7f5ea3267000 r--p 00140000 03:00 306                        /lib/libm-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea3267000-7f5ea3268000 rw-p 00141000 03:00 306                        /lib/libm-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea3268000-7f5ea3269000 r--p 00000000 03:00 299                        /lib/libdl-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   0 kB
    Shared_Clean:          4 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            4 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3269000-7f5ea326a000 r-xp 00001000 03:00 299                        /lib/libdl-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   0 kB
    Shared_Clean:          4 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            4 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea326a000-7f5ea326b000 r--p 00002000 03:00 299                        /lib/libdl-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea326b000-7f5ea326c000 r--p 00002000 03:00 299                        /lib/libdl-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea326c000-7f5ea326d000 rw-p 00003000 03:00 299                        /lib/libdl-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea326d000-7f5ea3273000 r--p 00000000 03:40 87                         /opt/vrte/lib/librb-json-parser.so
    Size:                 24 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  24 kB
    Pss:                   7 kB
    Shared_Clean:         24 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           24 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3273000-7f5ea3276000 r-xp 00006000 03:40 87                         /opt/vrte/lib/librb-json-parser.so
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                   3 kB
    Shared_Clean:         12 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           12 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea3276000-7f5ea3278000 r--p 00009000 03:40 87                         /opt/vrte/lib/librb-json-parser.so
    Size:                  8 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3278000-7f5ea3279000 r--p 0000a000 03:40 87                         /opt/vrte/lib/librb-json-parser.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea3279000-7f5ea327a000 rw-p 0000b000 03:40 87                         /opt/vrte/lib/librb-json-parser.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea327a000-7f5ea328f000 r--p 00000000 03:40 84                         /opt/vrte/lib/librb-aralog-core.so
    Size:                 84 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  84 kB
    Pss:                  42 kB
    Shared_Clean:         84 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           84 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea328f000-7f5ea32ab000 r-xp 00015000 03:40 84                         /opt/vrte/lib/librb-aralog-core.so
    Size:                112 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 112 kB
    Pss:                  56 kB
    Shared_Clean:        112 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          112 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea32ab000-7f5ea32b3000 r--p 00031000 03:40 84                         /opt/vrte/lib/librb-aralog-core.so
    Size:                 32 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  32 kB
    Pss:                  16 kB
    Shared_Clean:         32 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           32 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea32b3000-7f5ea32b5000 r--p 00038000 03:40 84                         /opt/vrte/lib/librb-aralog-core.so
    Size:                  8 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea32b5000-7f5ea32b6000 rw-p 0003a000 03:40 84                         /opt/vrte/lib/librb-aralog-core.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea32b6000-7f5ea32b8000 rw-p 00000000 00:00 0 
    Size:                  8 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea32b8000-7f5ea32dd000 r--p 00000000 03:00 293                        /lib/libc-2.31.so
    Size:                148 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 144 kB
    Pss:                   6 kB
    Shared_Clean:        144 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          144 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea32dd000-7f5ea341e000 r-xp 00025000 03:00 293                        /lib/libc-2.31.so
    Size:               1284 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 944 kB
    Pss:                  49 kB
    Shared_Clean:        944 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          944 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea341e000-7f5ea3469000 r--p 00166000 03:00 293                        /lib/libc-2.31.so
    Size:                300 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 124 kB
    Pss:                   6 kB
    Shared_Clean:        124 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          124 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3469000-7f5ea346a000 ---p 001b1000 03:00 293                        /lib/libc-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me 
    7f5ea346a000-7f5ea346d000 r--p 001b1000 03:00 293                        /lib/libc-2.31.so
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                  12 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        12 kB
    Referenced:           12 kB
    Anonymous:            12 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea346d000-7f5ea3470000 rw-p 001b4000 03:00 293                        /lib/libc-2.31.so
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                  12 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        12 kB
    Referenced:           12 kB
    Anonymous:            12 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea3470000-7f5ea3474000 rw-p 00000000 00:00 0 
    Size:                 16 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  16 kB
    Pss:                  16 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        16 kB
    Referenced:           16 kB
    Anonymous:            16 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea3474000-7f5ea3477000 r--p 00000000 03:00 305                        /lib/libgcc_s.so.1
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                   3 kB
    Shared_Clean:         12 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           12 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3477000-7f5ea3487000 r-xp 00003000 03:00 305                        /lib/libgcc_s.so.1
    Size:                 64 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  64 kB
    Pss:                  16 kB
    Shared_Clean:         64 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           64 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea3487000-7f5ea348b000 r--p 00013000 03:00 305                        /lib/libgcc_s.so.1
    Size:                 16 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea348b000-7f5ea348c000 r--p 00016000 03:00 305                        /lib/libgcc_s.so.1
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea348c000-7f5ea348d000 rw-p 00017000 03:00 305                        /lib/libgcc_s.so.1
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea348d000-7f5ea3523000 r--p 00000000 03:00 1107                       /usr/lib/libstdc++.so.6.0.28
    Size:                600 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 600 kB
    Pss:                 150 kB
    Shared_Clean:        600 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          600 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3523000-7f5ea360c000 r-xp 00096000 03:00 1107                       /usr/lib/libstdc++.so.6.0.28
    Size:                932 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 684 kB
    Pss:                 191 kB
    Shared_Clean:        684 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          684 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea360c000-7f5ea3656000 r--p 0017f000 03:00 1107                       /usr/lib/libstdc++.so.6.0.28
    Size:                296 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  60 kB
    Pss:                  15 kB
    Shared_Clean:         60 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           60 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3656000-7f5ea3663000 r--p 001c8000 03:00 1107                       /usr/lib/libstdc++.so.6.0.28
    Size:                 52 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  52 kB
    Pss:                  52 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        52 kB
    Referenced:           52 kB
    Anonymous:            52 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea3663000-7f5ea3664000 rw-p 001d5000 03:00 1107                       /usr/lib/libstdc++.so.6.0.28
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea3664000-7f5ea3667000 rw-p 00000000 00:00 0 
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                  12 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        12 kB
    Referenced:           12 kB
    Anonymous:            12 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea3667000-7f5ea366a000 r--p 00000000 03:40 77                         /opt/vrte/lib/libcore-types.so
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                   3 kB
    Shared_Clean:         12 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           12 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea366a000-7f5ea366c000 r-xp 00003000 03:40 77                         /opt/vrte/lib/libcore-types.so
    Size:                  8 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   2 kB
    Shared_Clean:          8 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            8 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea366c000-7f5ea366d000 r--p 00005000 03:40 77                         /opt/vrte/lib/libcore-types.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   2 kB
    Shared_Clean:          4 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            4 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea366d000-7f5ea366e000 ---p 00006000 03:40 77                         /opt/vrte/lib/libcore-types.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me 
    7f5ea366e000-7f5ea366f000 r--p 00006000 03:40 77                         /opt/vrte/lib/libcore-types.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea366f000-7f5ea3670000 rw-p 00007000 03:40 77                         /opt/vrte/lib/libcore-types.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea3670000-7f5ea3675000 r--p 00000000 03:40 83                         /opt/vrte/lib/librb-ara-exec.so
    Size:                 20 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  20 kB
    Pss:                   6 kB
    Shared_Clean:         20 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           20 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3675000-7f5ea3678000 r-xp 00005000 03:40 83                         /opt/vrte/lib/librb-ara-exec.so
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                   3 kB
    Shared_Clean:         12 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           12 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea3678000-7f5ea367b000 r--p 00008000 03:40 83                         /opt/vrte/lib/librb-ara-exec.so
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                   3 kB
    Shared_Clean:         12 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           12 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea367b000-7f5ea367c000 r--p 0000a000 03:40 83                         /opt/vrte/lib/librb-ara-exec.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea367c000-7f5ea367d000 rw-p 0000b000 03:40 83                         /opt/vrte/lib/librb-ara-exec.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea367d000-7f5ea3682000 r--p 00000000 03:40 81                         /opt/vrte/lib/libpipc.so
    Size:                 20 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  20 kB
    Pss:                  10 kB
    Shared_Clean:         20 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           20 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3682000-7f5ea3689000 r-xp 00005000 03:40 81                         /opt/vrte/lib/libpipc.so
    Size:                 28 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  28 kB
    Pss:                  14 kB
    Shared_Clean:         28 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           28 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea3689000-7f5ea368b000 r--p 0000c000 03:40 81                         /opt/vrte/lib/libpipc.so
    Size:                  8 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   4 kB
    Shared_Clean:          8 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            8 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea368b000-7f5ea368c000 ---p 0000e000 03:40 81                         /opt/vrte/lib/libpipc.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me 
    7f5ea368c000-7f5ea368d000 r--p 0000e000 03:40 81                         /opt/vrte/lib/libpipc.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea368d000-7f5ea3691000 rw-p 0000f000 03:40 81                         /opt/vrte/lib/libpipc.so
    Size:                 16 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  16 kB
    Pss:                  12 kB
    Shared_Clean:          8 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:           16 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea3691000-7f5ea3698000 rw-p 00000000 00:00 0 
    Size:                 28 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  28 kB
    Pss:                  28 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        28 kB
    Referenced:           28 kB
    Anonymous:            28 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea3698000-7f5ea369f000 r--p 00000000 03:00 327                        /lib/libpthread-2.31.so
    Size:                 28 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  28 kB
    Pss:                   1 kB
    Shared_Clean:         28 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           28 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea369f000-7f5ea36ae000 r-xp 00007000 03:00 327                        /lib/libpthread-2.31.so
    Size:                 60 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  60 kB
    Pss:                   3 kB
    Shared_Clean:         60 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           60 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea36ae000-7f5ea36b3000 r--p 00016000 03:00 327                        /lib/libpthread-2.31.so
    Size:                 20 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  20 kB
    Pss:                   6 kB
    Shared_Clean:         20 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           20 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea36b3000-7f5ea36b4000 r--p 0001a000 03:00 327                        /lib/libpthread-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea36b4000-7f5ea36b5000 rw-p 0001b000 03:00 327                        /lib/libpthread-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea36b5000-7f5ea36b9000 rw-p 00000000 00:00 0 
    Size:                 16 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea36b9000-7f5ea36c8000 r--p 00000000 03:40 80                         /opt/vrte/lib/libflatcfg.so
    Size:                 60 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  60 kB
    Pss:                  19 kB
    Shared_Clean:         60 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           60 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea36c8000-7f5ea36e0000 r-xp 0000f000 03:40 80                         /opt/vrte/lib/libflatcfg.so
    Size:                 96 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  96 kB
    Pss:                  37 kB
    Shared_Clean:         96 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           96 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea36e0000-7f5ea36e6000 r--p 00027000 03:40 80                         /opt/vrte/lib/libflatcfg.so
    Size:                 24 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  24 kB
    Pss:                   7 kB
    Shared_Clean:         24 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           24 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea36e6000-7f5ea36e8000 r--p 0002c000 03:40 80                         /opt/vrte/lib/libflatcfg.so
    Size:                  8 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea36e8000-7f5ea36e9000 rw-p 0002e000 03:40 80                         /opt/vrte/lib/libflatcfg.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea36e9000-7f5ea36f1000 r--p 00000000 03:40 85                         /opt/vrte/lib/librb-aralog-if.so
    Size:                 32 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  32 kB
    Pss:                  16 kB
    Shared_Clean:         32 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           32 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea36f1000-7f5ea36f6000 r-xp 00008000 03:40 85                         /opt/vrte/lib/librb-aralog-if.so
    Size:                 20 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  20 kB
    Pss:                  10 kB
    Shared_Clean:         20 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           20 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea36f6000-7f5ea36f9000 r--p 0000d000 03:40 85                         /opt/vrte/lib/librb-aralog-if.so
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                   6 kB
    Shared_Clean:         12 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           12 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea36f9000-7f5ea36fa000 r--p 0000f000 03:40 85                         /opt/vrte/lib/librb-aralog-if.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea36fa000-7f5ea36fb000 rw-p 00010000 03:40 85                         /opt/vrte/lib/librb-aralog-if.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea36fb000-7f5ea372f000 r--p 00000000 03:40 74                         /opt/vrte/lib/libcom-communication-manager.so
    Size:                208 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 208 kB
    Pss:                 104 kB
    Shared_Clean:        208 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          208 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea372f000-7f5ea377d000 r-xp 00034000 03:40 74                         /opt/vrte/lib/libcom-communication-manager.so
    Size:                312 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 312 kB
    Pss:                 156 kB
    Shared_Clean:        312 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          312 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea377d000-7f5ea3794000 r--p 00082000 03:40 74                         /opt/vrte/lib/libcom-communication-manager.so
    Size:                 92 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  60 kB
    Pss:                  30 kB
    Shared_Clean:         60 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           60 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea3794000-7f5ea3795000 ---p 00099000 03:40 74                         /opt/vrte/lib/libcom-communication-manager.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me 
    7f5ea3795000-7f5ea3799000 r--p 00099000 03:40 74                         /opt/vrte/lib/libcom-communication-manager.so
    Size:                 16 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  16 kB
    Pss:                  16 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        16 kB
    Referenced:           16 kB
    Anonymous:            16 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea3799000-7f5ea379a000 rw-p 0009d000 03:40 74                         /opt/vrte/lib/libcom-communication-manager.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea379a000-7f5ea37a9000 r--p 00000000 03:40 82                         /opt/vrte/lib/librb-ara-exec-state-client.so
    Size:                 60 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  60 kB
    Pss:                  60 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:        60 kB
    Private_Dirty:         0 kB
    Referenced:           60 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea37a9000-7f5ea37b7000 r-xp 0000f000 03:40 82                         /opt/vrte/lib/librb-ara-exec-state-client.so
    Size:                 56 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  56 kB
    Pss:                  56 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:        56 kB
    Private_Dirty:         0 kB
    Referenced:           56 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea37b7000-7f5ea37be000 r--p 0001d000 03:40 82                         /opt/vrte/lib/librb-ara-exec-state-client.so
    Size:                 28 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea37be000-7f5ea37c0000 r--p 00023000 03:40 82                         /opt/vrte/lib/librb-ara-exec-state-client.so
    Size:                  8 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea37c0000-7f5ea37c1000 rw-p 00025000 03:40 82                         /opt/vrte/lib/librb-ara-exec-state-client.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea37c1000-7f5ea37c5000 rw-p 00000000 00:00 0 
    Size:                 16 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  16 kB
    Pss:                  16 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        16 kB
    Referenced:           16 kB
    Anonymous:            16 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea37c5000-7f5ea37c8000 r--p 00000000 03:00 331                        /lib/librt-2.31.so
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  12 kB
    Pss:                   0 kB
    Shared_Clean:         12 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           12 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea37c8000-7f5ea37cc000 r-xp 00003000 03:00 331                        /lib/librt-2.31.so
    Size:                 16 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  16 kB
    Pss:                   1 kB
    Shared_Clean:         16 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           16 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me 
    7f5ea37cc000-7f5ea37cd000 r--p 00007000 03:00 331                        /lib/librt-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me 
    7f5ea37cd000-7f5ea37ce000 ---p 00008000 03:00 331                        /lib/librt-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: mr mw me 
    7f5ea37ce000-7f5ea37cf000 r--p 00008000 03:00 331                        /lib/librt-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me ac 
    7f5ea37cf000-7f5ea37d0000 rw-p 00009000 03:00 331                        /lib/librt-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea37d0000-7f5ea37d2000 rw-p 00000000 00:00 0 
    Size:                  8 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   8 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         8 kB
    Referenced:            8 kB
    Anonymous:             8 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7f5ea37d2000-7f5ea37d4000 r--p 00000000 03:00 285                        /lib/ld-2.31.so
    Size:                  8 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   8 kB
    Pss:                   0 kB
    Shared_Clean:          8 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            8 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me dw 
    7f5ea37d4000-7f5ea37f3000 r-xp 00002000 03:00 285                        /lib/ld-2.31.so
    Size:                124 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                 124 kB
    Pss:                   5 kB
    Shared_Clean:        124 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:          124 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me dw 
    7f5ea37f3000-7f5ea37fb000 r--p 00021000 03:00 285                        /lib/ld-2.31.so
    Size:                 32 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  32 kB
    Pss:                   1 kB
    Shared_Clean:         32 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:           32 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me dw 
    7f5ea37fc000-7f5ea37fd000 r--p 00029000 03:00 285                        /lib/ld-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr mw me dw ac 
    7f5ea37fd000-7f5ea37fe000 rw-p 0002a000 03:00 285                        /lib/ld-2.31.so
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me dw ac 
    7f5ea37fe000-7f5ea37ff000 rw-p 00000000 00:00 0 
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   4 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         4 kB
    Referenced:            4 kB
    Anonymous:             4 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me ac 
    7fffa6735000-7fffa6756000 rw-p 00000000 00:00 0                          [stack]
    Size:                132 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                  32 kB
    Pss:                  32 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:        32 kB
    Referenced:           32 kB
    Anonymous:            32 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd wr mr mw me gd ac 
    7fffa67e3000-7fffa67e6000 r--p 00000000 00:00 0                          [vvar]
    Size:                 12 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd mr pf io de dd 
    7fffa67e6000-7fffa67e7000 r-xp 00000000 00:00 0                          [vdso]
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   4 kB
    Pss:                   0 kB
    Shared_Clean:          4 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            4 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: rd ex mr mw me de 
    ffffffffff600000-ffffffffff601000 --xp 00000000 00:00 0                  [vsyscall]
    Size:                  4 kB
    KernelPageSize:        4 kB
    MMUPageSize:           4 kB
    Rss:                   0 kB
    Pss:                   0 kB
    Shared_Clean:          0 kB
    Shared_Dirty:          0 kB
    Private_Clean:         0 kB
    Private_Dirty:         0 kB
    Referenced:            0 kB
    Anonymous:             0 kB
    LazyFree:              0 kB
    AnonHugePages:         0 kB
    ShmemPmdMapped:        0 kB
    FilePmdMapped:        0 kB
    Shared_Hugetlb:        0 kB
    Private_Hugetlb:       0 kB
    Swap:                  0 kB
    SwapPss:               0 kB
    Locked:                0 kB
    THPeligible:		0
    VmFlags: ex 

.. raw:: html

   </details>
   </br>


For any smaps entry we always consider the `RSS` value. We explicitly did not take the `PSS` value for a shared library or shared memory as this may change depending on the deployment and a similar metric is not available for QNX.
`PSS` would only account a proportional size to the process, depending on how many other processes are using the same shared memory region.
Rationale for this approach is that we do not measure multiple processes (adding those measurements would yield too big results in case of `RSS`), but we are only interested in a single process.

Memory is accounted to the `Lib` if the path of a smaps entry matches the pattern "\*.so".

Memory is accounted to the `Heap` if the path of a smaps entry matches "[heap]".

Memory is accounted to the `Stack` if the path of a smaps entry matches "[stack]".

Memory is accounted to the `Shmem` if the path of a smaps entry matches "/dev/shm*".

Memory is accounted to the `Code` if the path of a smaps entry matches the executable path and the memory region is marked as executable and readable or if it is marked readonly-private (constant data).

Memory is accounted to the `Data` if the path of a smaps entry matches the executable path and the memory region has read/write permissions.

The `Other` category is for mappings with path "[vvar]", "[vdso]", [vsyscall] as well as anonymous memory mappings which do not have any path and cannot be assigned to any other category.


Startup Time
------------

The startup time is measured by the program under test itself by taking a timestamp at start of `main()` and after initialization is complete.
The resulting time is printed via a DLT log. We are not running the Execution Manager during binary tests / stress test, otherwise measurement from Execution Management would be preferred.

Sample Results
==============

The format of the results is identical for Linux and QNX.

CPU Utilization
---------------

.. csv-table:: CPU Utilization
   :header: Timestamp(ms),CpuUtil(%)

    25516,0.4589063600782779
    26560,0.49800670498084293
    27575,0.46164571428571427
    28590,0.3820983251231527
    29605,0.4104461083743842
    30621,0.41189222440944884
    31636,0.43466118226600986
    33506,0.7001558823529411
    34524,0.4667393909626719

Memory Utilization
------------------

.. csv-table:: Memory Utilization
   :header: Timestamp(ms),Lib(kB),Heap(kB),Stack(kB),Shmem(kB),Other(kB),Code(kB),Data(kB),Total(kB)

    24494,3560,356,44,96,0,388,16,4460
    25516,3560,356,44,96,0,388,16,4460
    26560,3560,356,44,96,0,388,16,4460
    27575,3560,356,44,96,0,388,16,4460
    28590,3560,356,44,96,0,388,16,4460
    29605,3560,356,44,96,0,388,16,4460
    30621,3560,356,44,96,0,388,16,4460
    31636,3560,356,44,96,0,388,16,4460
    33506,3560,356,44,96,0,388,16,4460
    34524,3560,356,44,96,0,388,16,4460

Configuration Size
------------------

.. csv-table:: Configuration Size
   :header: ConfigurationFile,Size(kB)

    log_rb_phmd__PhmTestFrameworkBase_flatcfg.bin,1
    phm__PhmTestFrameworkA_flatcfg.bin,36


Startup Time
------------

.. code-block::

    182 2023/02/02 08:21:35.097335 23.7317 3 ECU1 PHM Fcty 436209920 log debug verbose 3 Phm Daemon: Initialization took 165 ms

References
==========

.. [proc] Specification of proc filesystem: https://man7.org/linux/man-pages/man5/proc.5.html
.. [qnx_cpu] QNX knowledge base, calculating CPU util: http://www.qnx.com/support/knowledgebase.html?id=50130000000P9b5
.. [qnx_proc] QNX proc filesystem https://www.qnx.com/developers/docs/7.1/#com.qnx.doc.neutrino.prog/topic/process_proc_filesystem.html
.. [qnx_threadinfo] debug_thread_t reference https://www.qnx.com/developers/docs/7.1/#com.qnx.doc.neutrino.prog/topic/process_Thread_info.html
.. [qnx_devctl] http://www.qnx.com/developers/docs/qnxcar2/index.jsp?topic=%2Fcom.qnx.doc.neutrino.prog%2Ftopic%2Fprocess_DCMD_PROC_TIDSTATUS.html
.. [qnx_mem] QNX Pmap documentation: https://blackberry-bts--c.na156.content.force.com/servlet/servlet.FileDownloadPkb?file=00P5Y000025RRL7&orgId=00D30000000Wj3O&pPid=5011O000001OLMP
.. [sys_measures] Sys4 script https://dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/ecu-test-workspace-sys4?path=/UserPyModules/dynamic_mem_res.py&_a=contents&version=GBdevelop-vrte
.. [mem_categories] Different memory categories explained https://mcuoneclipse.com/2013/04/14/text-data-and-bss-code-and-data-size-explained/