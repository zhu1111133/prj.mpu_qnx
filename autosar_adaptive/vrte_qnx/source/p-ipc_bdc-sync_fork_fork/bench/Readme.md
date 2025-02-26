# Benchmarks for PIPC

## Overview

These (micro) benchmarks test various performance aspects of the PIPC middlware
like queues, condvars, semaphores etc.

## Prerequisite
For iox benchmarks you will need to install libacl:
sudo apt install libacl1-dev
## TODO for benchmarks running on QNX

The tests build upon the library google benchmark. These benchmarks
have run on a RasPi 4B running Debian Linux up to now, where google benchmark was installed on the RasPi.

The google benchmark lib needs to be built and provided also for QNX, before we can execute
any of these benchmarks on QNX.


## Remarks and ideas for more benchmarks

### QNX_MP Benchmarks:
Test the latency and transmission speed of QNX message passing.

Basic Tests:

- Time to set up a connection?
- Time to send a message (with dummy response) depending on message frequency & payload size


### Shared Memory Benchmarks:

In case some aspect of PIPC involves frequent syscalls related to shmem usage:
We need to take care that the overhead inflicted by system calls stands in a healthy relation towards the copying of data itself.

System calls can happen during:
- Shared Memory Management (create, open, close)
- Mapping Shared Memory (mmap, munmap)
- Writing to Shared Memory (page faults)
- Reading from Shared Memory (page faults)

Basic Tests:

Producer-related:
- Time to create a shared memory
- Time to copy to the shared memory (first time)
-> HINT: Try prefaulting the memory

Consumer-related:
- Time to open a shared memory
- Time to read from a shared memory
