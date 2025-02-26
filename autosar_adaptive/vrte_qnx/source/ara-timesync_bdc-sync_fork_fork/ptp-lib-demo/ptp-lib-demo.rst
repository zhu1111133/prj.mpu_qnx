
***********************
TSYNC Demonstration App
***********************

============
Introduction
============

- The ptpdemo application is designed to provide insight into the collaboration of the different `Actors`_ in the TSYNC realm.
- It is self-contained, meaning its complete setup is hardcoded. (see `Hardcoded Setup`_)
- It does have some dependencies on other binary artifacts, which are listed in `Dependencies`_
- The ptpdemo applicaton mimics the following roles:

  - **tsync daemon:** Manages the shared memory regions which hold timebase data
  - **ptp daemon:** Implements the Precision Time Protocol and updates timebases using the tsync-ptp-lib
  - **tsync consumer:** Reads timestamps using the SynchronizedTimeBaseConsumer interface

============
Dependencies
============

The ptp-demo application depends on the following shared objects:

- libcore-types.so
- librb-ara-exec.so
- librb-tsync.so
- librb-tsync-ptp.so

===============
Hardcoded Setup
===============

- The application operates on a single timebase. For ara-timesync, this timebase is identified by an instance specifier.
- This instance specifier is named "ptpdemo" and an accordingly named shared memory region is created for it.
- The ptp daemon has no notion of instance specifiers. For this reason, a mapping has to created between instance specifiers
  and timebase ids, which the ptp daemon can address.
- This timebase id comes into play when working with the tsync-ptp-lib.
- The timebase identifier for the timebase with the instance specifier "ptpdemo" has been set to be 12.
- This mapping is stored in a shared memory region used exclusively for this purpose, named "tsync_id_mappings".

======
Actors
======

- main
  - Initializes ara core and sets up signal handlers.
  - Creates the timebase mappings.
  - Creates the shared memory region for timebase data.
  - Spawns the ptpd thread which updates timebase data.
  - Spawns the consumer thread which reads timebase data.

- ptp thread
  - This thread uses the tsync-ptp-lib to update timebase information like the tsync-ptp-daemon (``ptpd``) would

- consumer thread
  - This thread reads timebase information using the SynchronizedTimeBaseConsumer interface like a tsync client would

The timebase information written and read is printed to ``stdout``.

=========
Sequences
=========

--------------
Initialization
--------------

.. uml:: diagrams/seq_ptpdemo_init.puml

----------------------
Updating timebase data
----------------------

.. uml:: diagrams/seq_ptpdemo_update.puml

---------------------
Reading timebase data
---------------------

.. uml:: diagrams/seq_ptpdemo_read.puml
