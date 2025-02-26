=================
Custom Allocators
=================

The library uses the ``ara::core::pmr::polymorphic_allocator`` for
**internal** container components such as ``ara::core::String`` or
``ara::core::Vector``, all public interfaces still return values using the
default allocator.
This means that memory is pre-allocated during the initialization phase of
``ara::per``, so in the case that the needed memory size cannot be allocated
the program will call ``ara::core::Abort`` and terminate.

----------
Details
----------

The current design of ``KeyValueStorage`` is such that all data is loaded into
memory when opened.
Due to this KeyValueStorage is stored in memory without custom allocators.

------------
Memory Pools
------------

There are multiple fixed size memory pools defined of the following sizes:

================================================ ===========
 Component                                        Size (kB)
================================================ ===========
Global memory pool                                     1672
:cpp:class:`update_and_install::BackupInfo`            1684
:cpp:class:`persistency::PersistencyStorageInfo`       1708
``pipeline``                                            480
================================================ ===========


^^^^^^^^^^^^^^^^^^^^^^^
Memory Usage Estimation
^^^^^^^^^^^^^^^^^^^^^^^

Each components memory usage was calculated with the following assumptions were
made when calculating the size of the memory pool:

===================== ==============
 Object                Size (bytes) 
===================== ==============
Path String                    4096
Version String                 4096
Instance Specifier             4096
Files in File Storage            50
Persistency Storages             50
===================== ==============

**Note**: Components related to KeyValueStorage do not use pmr variables.
