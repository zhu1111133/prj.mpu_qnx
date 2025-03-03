**************************************************************
Safe Allocator v/s QNX heap manager - Performance Measurements
**************************************************************

Concerns when using an alternative to the general heap manager might be reduced performance and/or reduced memory efficiency.
In order to quantify how the safe allocator compares to the QNX heap manager, several tests were performed.
The analysis was only limited to the QNX heap manager since it is the official Safety variant for the xAAP platform, which consequently excludes Linux.

Allocation speed tests
======================

Performance tests were run on RCAR H3 starter kit boards running QNX 7.1. All allocators were tested via the ``memory_resource`` interface.

The following memory resources were tested:

============================= =======================================================================================
Name                          Description
============================= =======================================================================================
Noop resource                 Does nothing, used to measure overhead of calling allocate/deallocate
New delete memory resource    Calls new/delete to allocate/deallocate
Safe memory resource          Uses TLSF algorithm. Gets memory for its memory pool by calling malloc. Not thread safe
Safe memory resource on stack Same as above, but memory pool is allocated on stack
Global memory pool            Thread safe singleton wrapper around safe memory resource
============================= =======================================================================================

In each test, a given allocation scheme was performed. There, the required time for each single allocation was measured once
in terms of the number of executed instructions and once in terms of CPU cycles.

The following test sets were performed:

============================================================================ ============================================================================================================================================================
Name of test set                                                             Description
============================================================================ ============================================================================================================================================================
Alternating allocations and deallocations for block of size 32 bytes         In a loop, alternatingly allocate and deallocate a memory block 10000 times
Allocate 10000 blocks of size 32 bytes, then deallocate in same order        First allocate all memory blocks, then deallocate in the same order as they were allocated
Allocate 10000 blocks of size 32 bytes, then deallocate in alternating order First allocate all memory blocks, then deallocate every second block, then deallocate the remaining blocks
                                                                             in the order in which they were allocated
Random allocation/deallocation for blocks from size 32 to 262144 bytes       Performs a Monte Carlo simulation in which blocks are randomly allocated and deallocated with random sizes.
                                                                             Supposed to mimic real-world memory usage
============================================================================ ============================================================================================================================================================

The results in `Speed test results`_ show that

1. The non-threadsafe allocator is always faster than the QNX heap manager, while the threadsafe version is approximately equally as fast
2. All versions of the safe allocator have a bounded worst-case allocation and deallocation time, in contrast to the QNX heap manager

I.e. under most conditions, the safe allocator should be faster than the heap manager. On the other hand, all dynamic memory has to be allocated
beforehand, and the program will abort should the safe allocator be unable to fulfill an allocation request.

Memory efficiency tests
=======================

To be able to compare the memory efficiency of both allocators, it helps to have some knowledge of the basic working principles of the
QNX heap manager. Depending on the size of the allocation request, QNX will use either the small block allocator (for requests <= 128 bytes)
or the large block allocator.

Small block allocator
---------------------

Upon start of the program, the small block allocator will pre-allocate some pages of memory and divide each of those into chunks of the same
size, e.g. one page of 16 byte blocks, one page of 32 byte blocks etc. up to 128 byte blocks - these are the so-called "bands" (if desired, it is possible
modify the band sizes and number of blocks via the ``MALLOC_BAND_CONFIG_STR`` environment variable). Small allocation requests will then be fulfilled
by returning a block from the smallest band containing larger blocks. This apporach ensures that, as long as small requests can be fulfilled
from this pool, no external memory fragmentation will occur. The internal memory fragmentation will at most be 15 bytes.

If there is no pre-allocated small block available which is large enough to hold the requested size, the allocation request will be fulfilled by
the large block allocator instead.

Large block allocator
---------------------

Upon start of the program, a block of memory is mapped for the large block allocator to use. From this it will carve out chunks of memory
as needed to serve allocation requests. If the allocator does not have a contiguous free memory large enough to fulfill a request, ``mmap`` is called.

The large block allocator uses a good-fit approach to find a free memory area for an allocation request, and it will immediately merge neighboring free
memory blocks. In this sense, it works identically to the TLSF algorithm implemented for the safe allocator. This means that the degree of
external fragmentation should be the same for both allocators. Regarding the degree of internal fragmentation, however, significant differences
can be found. This can be seen when creating a Safe memory resource with the same amount of memory as is free on the heap and comparing how
many blocks of a given size can be allocated.

.. image:: ../../_test_reports/ct_reports/consecutive_allocations.png

We see that except for the case where only 16 byte blocks are allocated, the safe allocator seems to be more memory efficient than the general
heap manager, since it can fulfill more allocation requests with the same amount of memory.

This can be seen more clearly when plotting the number of bytes used to fulfill an allocation request vs. the number of bytes that was actually
requested:

.. image:: ../../_test_reports/ct_reports/actual_vs_requested.png

For certain ranges of small allocations, the heap manager needs no overhead, but for most, it will allocate a significant amount of overhead,
at least for the first allocation.

In order to investigate the merging behavior, we performed the following scheme: For different block sizes, the memory was filled as much as possible.
Then two consecutive memory blocks were deallocated and it was measured how large the largest block is that can now be allocated. In an ideal allocator,
this would be exactly twice the size of a single allocation (if there were no allocation overhead).

.. image:: ../../_test_reports/ct_reports/max_possible_alloc.png

For all tested allocation sizes, the safe allocator allows a smaller allocation after deallocation of two blocks, meaning that the overhead of one block
is smaller. Also, for both allocators the possible allocation size is more than twice that of a single initially allocated block, indicating that free
blocks are merged whenever possible.

Speed test results
==================

Noop resource
-------------

==================================================================== =============================== =================================
Alternating allocations and deallocations for block of size 32 bytes Number of executed instructions  CPU cycles
==================================================================== =============================== =================================
Allocation time                                                      Average: 14.486 Min: 1 Max: 32  Average: 8.0825 Min: 8 Max: 358
Deallocation time                                                    Average: 16.4553 Min: 1 Max: 48 Average: 37.8419 Min: 8 Max: 940
==================================================================== =============================== =================================

===================================================================== =============================== ================================
Allocate 10000 blocks of size 32 bytes, then deallocate in same order Number of executed instructions CPU cycles
===================================================================== =============================== ================================
Allocation time                                                       Average: 16.4673 Min: 1 Max: 47 Average: 23.3922 Min: 8 Max: 932
Deallocation time                                                     Average: 15.8618 Min: 1 Max: 45 Average: 23.3389 Min: 8 Max: 889
===================================================================== =============================== ================================

============================================================================ =============================== =================================
Allocate 10000 blocks of size 32 bytes, then deallocate in alternating order Number of executed instructions CPU cycles
============================================================================ =============================== =================================
Allocation time                                                              Average: 16.5234 Min: 1 Max: 48 Average: 22.8756 Min: 8 Max: 1050
Deallocation time                                                            Average: 16.4693 Min: 1 Max: 45 Average: 24.114 Min: 8 Max: 1031
============================================================================ =============================== =================================

============================================================================ =============================== =================================
Random allocation/deallocation for blocks from size 32 to 65536              Number of executed instructions CPU cycles
============================================================================ =============================== =================================
Allocation time                                                              Average: 15.0578 Min: 1 Max: 44 Average: 8.86664 Min: 8 Max: 444
Deallocation time                                                            Average: 15.7443 Min: 1 Max: 48 Average: 11.0772 Min: 8 Max: 829
============================================================================ =============================== =================================

New delete memory resource
--------------------------

==================================================================== ================================== ====================================
Alternating allocations and deallocations for block of size 32 bytes Number of executed instructions     CPU cycles
==================================================================== ================================== ====================================
Allocation time                                                      Average: 394.924 Min: 329 Max: 405  Average: 289.898 Min: 236 Max: 1355
Deallocation time                                                    Average: 337.458 Min: 266 Max: 352  Average: 282.502 Min: 208 Max: 1156
==================================================================== ================================== ====================================

================================================================ ==================================== ====================================
Allocate 10000 blocks of size 32 bytes, deallocate in same order Number of executed instructions      CPU cycles
================================================================ ==================================== ====================================
Allocation time                                                  Average: 444.575 Min: 331 Max: 34479 Average: 469.504 Min: 248 Max: 97174
Deallocation time                                                Average: 318.358 Min: 244 Max: 17621 Average: 337.467 Min: 201 Max: 43529
================================================================ ==================================== ====================================

======================================================================= ==================================== ====================================
Allocate 10000 blocks of size 32 bytes, deallocate in alternating order Number of executed instructions      CPU cycles
======================================================================= ==================================== ====================================
Allocation time                                                         Average: 444.173 Min: 329 Max: 32646 Average: 485.845 Min: 230 Max: 89769
Deallocation time                                                       Average: 318.491 Min: 275 Max: 17852 Average: 411.182 Min: 200 Max: 37300
======================================================================= ==================================== ====================================

============================================================================ ===================================== =======================================
Random allocation/deallocation for blocks from size 32 to 65536              Number of executed instructions       CPU cycles
============================================================================ ===================================== =======================================
Allocation time                                                              Average: 3626.02 Min: 310 Max: 346481 Average: 7707.64 Min: 237 Max: 796800
Deallocation time                                                            Average: 2026.02 Min: 228 Max: 53981  Average: 3786.61 Min: 152 Max: 2078140
============================================================================ ===================================== =======================================

Safe memory resource
--------------------

==================================================================== ================================== ====================================
Alternating allocations and deallocations for block of size 32 bytes Number of executed instructions     CPU cycles
==================================================================== ================================== ====================================
Allocation time                                                      Average: 236.983 Min: 203 Max: 263  Average: 135.321 Min: 115 Max: 2462
Deallocation time                                                    Average: 221.992 Min: 183 Max: 242  Average: 137.169 Min: 125 Max: 1072
==================================================================== ================================== ====================================

================================================================ ==================================== ====================================
Allocate 10000 blocks of size 32 bytes, deallocate in same order Number of executed instructions      CPU cycles
================================================================ ==================================== ====================================
Allocation time                                                  Average: 235.03 Min: 203 Max: 255    Average: 136.067 Min: 117 Max: 1809
Deallocation time                                                Average: 209.985 Min: 117 Max: 283   Average: 213.821 Min: 119 Max: 1468
================================================================ ==================================== ====================================

======================================================================= ==================================== ====================================
Allocate 10000 blocks of size 32 bytes, deallocate in alternating order Number of executed instructions      CPU cycles
======================================================================= ==================================== ====================================
Allocation time                                                         Average: 235.05 Min: 203 Max: 255    Average: 137.212 Min: 117 Max: 2706
Deallocation time                                                       Average: 196.812 Min: 59 Max: 303    Average: 218.241 Min: 58 Max: 1816
======================================================================= ==================================== ====================================

============================================================================ ===================================== =======================================
Random allocation/deallocation for blocks from size 32 to 65536              Number of executed instructions       CPU cycles
============================================================================ ===================================== =======================================
Allocation time                                                              Average: 205.429 Min: 82 Max: 323     Average: 331.423 Min: 65 Max: 1485
Deallocation time                                                            Average: 170.463 Min: 61 Max: 337     Average: 172.007 Min: 52 Max: 1550
============================================================================ ===================================== =======================================

Safe memory resource on stack
-----------------------------

==================================================================== ================================== ====================================
Alternating allocations and deallocations for block of size 32 bytes Number of executed instructions     CPU cycles
==================================================================== ================================== ====================================
Allocation time                                                      Average: 234.961 Min: 198 Max: 245  Average: 138.125 Min: 120 Max: 1645
Deallocation time                                                    Average: 229.982 Min: 193 Max: 260  Average: 139.044 Min: 128 Max: 1016
==================================================================== ================================== ====================================

Global memory pool
------------------

==================================================================== ================================== ====================================
Alternating allocations and deallocations for block of size 32 bytes Number of executed instructions     CPU cycles
==================================================================== ================================== ====================================
Allocation time                                                      Average: 375.965 Min: 321 Max: 392  Average: 232.795 Min: 199 Max: 2107
Deallocation time                                                    Average: 348.985 Min: 298 Max: 366  Average: 272.109 Min: 219 Max: 1557
==================================================================== ================================== ====================================

================================================================ ==================================== ====================================
Allocate 10000 blocks of size 32 bytes, deallocate in same order Number of executed instructions      CPU cycles
================================================================ ==================================== ====================================
Allocation time                                                  Average: 382.881 Min: 327 Max: 406   Average: 270.901 Min: 226 Max: 2308
Deallocation time                                                Average: 358.509 Min: 221 Max: 433   Average: 334.138 Min: 217 Max: 2914
================================================================ ==================================== ====================================

======================================================================= ==================================== ====================================
Allocate 10000 blocks of size 32 bytes, deallocate in alternating order Number of executed instructions      CPU cycles
======================================================================= ==================================== ====================================
Allocation time                                                         Average: 382.926 Min: 334 Max: 393   Average: 271.785 Min: 238 Max: 2814
Deallocation time                                                       Average: 322.536 Min: 197 Max: 444   Average: 377.867 Min: 168 Max: 1857
======================================================================= ==================================== ====================================

============================================================================ ===================================== =======================================
Random allocation/deallocation for blocks from size 32 to 65536              Number of executed instructions       CPU cycles
============================================================================ ===================================== =======================================
Allocation time                                                              Average: 350.261 Min: 207 Max: 464    Average: 441.313 Min: 152 Max: 2408
Deallocation time                                                            Average: 296.124 Min: 194 Max: 480    Average: 306.126 Min: 148 Max: 1436
============================================================================ ===================================== =======================================
