***********
OS Security
***********

Developer Hints
===============

List of Binaries
----------------

.. list-table::
   :widths: 50 50
   :header-rows: 1

   * - Component
     - List of binaries
   * - ara-timesync
     - :need:`SB_TSYNC_DAEMON`, :need:`SB_TSYNC_LIB`, tsync-ptp-lib, tsync-ptp-daemon

Resources accessed by Applications
----------------------------------

.. list-table::
   :widths: 30 40 20
   :header-rows: 1

   * - Resource
     - Location
     - Permission
   * - librb-tsync.so
     - /opt/vrte/lib/
     - read
   * - librb-tsync-ptp.so
     - /opt/vrte/lib/
     - read
   * - timebase resource shared memory files, 1 per configured timebase
     - /dev/shmem
     - write (for providers), read (for consumers)
   * - named semaphore, 1 per configured provider timebase
     - /dev/sem
     - write
   * - flatcfg bin file (tsync__Machine_flatcfg.bin)
     - set by the user in their execution manifest (ECUCFG_ENV_VAR_ROOTFOLDER)
     - read

.. note:: Special Note
    Relation between provider and consumer: 1..n, for a single provider, there can be multiple consumers. In case of single provider and 0..n consumers, there will be a single time base resource, meaning a single shm area.
    The ratio is: one shared memory region per one time base resource.

Resources accessed by tsync-daemon
----------------------------------

.. list-table::
   :widths: 30 30 40
   :header-rows: 1

   * - Resource
     - Location
     - Permission
   * - librb-tsync.so
     - /opt/vrte/lib/
     - read
   * - librb-tsync-ptp.so
     - /opt/vrte/lib/
     - read
   * - flatcfg bin file (tsync__Machine_flatcfg.bin)
     - set by the user in their execution manifest (ECUCFG_ENV_VAR_ROOTFOLDER)
     - read
   * - timebase resource shared memory files, 1 per configured timebase
     - /dev/shmem
     - create, write

Resources accessed by tsync-ptp-daemon
--------------------------------------

.. note::
   One running instance of tsync-ptp-daemon is required per each configured
   timebase resource.

.. list-table::
   :widths: 30 30 40
   :header-rows: 1

   * - Resource
     - Location
     - Permission
   * - librb-tsync-ptp.so
     - /opt/vrte/lib/
     - read
   * - timebase resource shared memory files, 1 per configured timebase
     - /dev/shmem
     - read (for providers), write (for consumers)
   * - named semaphore, 1 per configured provider timebase
     - /dev/sem
     - write
   * - PTP event message port
     - Port = 319
     - write
   * - PTP message port
     - Port = 320
     - write


Permission Model
----------------

    .. uml:: images/diagrams/tsync.puml

FHS Permissions
---------------

- Timebase resources (``/dev/shmem/<timebase name>``)

  - This permission is defined as "0660".
  - The shared memory files are created by :need:`SB_TSYNC_DAEMON`
  - tsync-ptp-daemon acting as a timebase provider requires read permissions
  - tsync-ptp-daemon acting as a timebase consumer requires write permissions
  - Adaptive applications acting as timebase providers require write permissions
  - Adaptive applications acting as timebase consumers require read permissions

Integrator Hints
================

- Users of the TSYNC stack shall be put under the groups of TSYNC Daemon (:need:`SB_TSYNC_DAEMON` process)
- tsync-ptp-daemon must be run in the context of the root user
    - It creates UDP sockets on privileged ports

An example test configuration is provided below, for reference:

.. list-table::
   :widths: 20 10 10 10
   :header-rows: 1

   * - Process Name
     - UID
     - GID
     - SGID
   * - :need:`SB_TSYNC_DAEMON` process
     - 2010
     - 2010
     - 500
   * - tsync-ptp-daemon (Consumer)
     - root
     - root
     - 500
   * - tsync-ptp-daemon (Provider)
     - root
     - root
     - 500
   * - TSYNC Consumer Test Application
     - any
     - 2010
     - 500
   * - TSYNC Provider Test Application
     - any
     - 2010
     - 500
