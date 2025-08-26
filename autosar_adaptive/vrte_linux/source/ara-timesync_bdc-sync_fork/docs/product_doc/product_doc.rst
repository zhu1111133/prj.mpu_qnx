Product Documentation
#####################

************
Introduction
************
Time Synchronization between different applications and/or ECUs is of paramount importance when correlation
of different events across a distributed system is needed, either to be able to track such events in time or
to trigger them at an accurate point in time.
For this reason, a Time Synchronization API is offered to the Application, so it can
retrieve the time information synchronized with other entities / ECUs. This API is implemented by the tsync
client library. Apart from this library, the tsync daemon is required by a system relying on time
synchronization. Its responsibilty is the management of shared resources required and provided by the
Time Synchronization FC.

******************
Assumptions of use
******************

The following use cases have been identified for the tsync component.

#. Time Synchronization among different participating nodes i.e.

   #. Between sensor ECU and processing ECU

   #. Among connected sensor ECUs e.g. between front 3 radars front-left, center, front-right and front camera

   #. Inter-soc time synchronization i.e. between uC and uP or between any other custom chip on the SoC, usually done by hardware synchronization

   #. Between ECUs

#. Timebase resource consumption from inside the platform

   #. Idsm needs synchronized time to add timestamp to security events

   #. Synchronized time is used in log and trace messages for timestamps


=============
Configuration
=============
The TSync FC will only be functional with a valid ECU configuration. The ECU configuration holds information
about the provided and consumed timebase resources of the ECU as well as parameters relevant for the operation
of each timebase resource. The configuration is consumed by tsync-daemon, who will create the shared memory
regions for each configured timebase and set up their default state.

-------
Remarks
-------
For each configured timebase resource, an instance of the ptp daemon must be launched. The ptpd is responsible for
handling the bus transmissions for a timebase resource. It is currently unclear how this will be handled. It is usually
up to execution management to launch processes. In order for this to work, exm must somehow be made aware of The
tsync ECU configuration.

******
Safety
******
- There are NO Functional and/or non functional ASIL RQ defined for TSYNC (except for process) as stated in the Safety Manual
- Process wise, the verification criteria and code coverage specific to ASIL B will be applied to the tsync library.

**Notes for tsync users**

.. warning::
  - Do not rely on the accuracy or validity of a synchronized time base
  - synchronized time bases shall not be used in safety-critical context

=========
Operation
=========
**Providers**

Processes intending to act as a provider for a configured timebase resource must pull in the tsync library and
instantiate either the SynchronizedTimeBaseProvider type or the OffsetTimeBaseProvider type parametrized with an
instance specifier found in the ECU configuration. The interfaces of these types allow the process to update timebase
information of a timebase resource.

**Consumers**

Processes intending to consume timebase information of a configured timebase resource must pull in the tsync library and
instantiate SynchronizedTimeBaseComsumer type with an instance specifier found in the ECU configuration. The interfaces of
this type allow the process to obtain information about the current time according to the timebase resource and more.

-------
Remarks
-------
The tsync library is the only part of the tsync stack that will be ASIL-B certified. This will allow processes of the
same and lower certification levels to use this library in production.


***********
Interaction
***********
tsync daemon depends on the following FCs

- Core Types
- Execution Manager
- Ecucfg

The tsync client library depends on

- CoreTypes

********
Features
********

The following functionalities are available at present:

============================
SynchronizedTimeBaseConsumer
============================

.. list-table:: Implemented functionalities
    :widths: 25 50
    :header-rows: 1

    * - Name
      - Description
    * - SynchronizedTimeBaseConsumer(const ara::core::InstanceSpecifier& specifier) noexcept
      - ctor
    * - SynchronizedTimeBaseConsumer(SynchronizedTimeBaseConsumer&& stbc) noexcept
      - move ctor
    * - ~SynchronizedTimeBaseConsumer() noexcept
      - dtor
    * - SynchronizedTimeBaseConsumer& operator=(SynchronizedTimeBaseConsumer&& stbc) & noexcept
      - move assignment operator
    * - Timestamp GetCurrentTime() const noexcept
      - get current time


-------
Remarks
-------

The instance specifier passed to the ctor uniquely identifies the timebase the SynchronizedTimeBaseConsumer instance
is supposed to work with.

The GetCurrentTime implementation returns an extrapolated timestamp value based on the last timestamp provided by
the PTP daemon and the age of said timestamp.

*****************************
Configuration and Integration
*****************************

============
tysnc daemon
============

In its current state, ara-timesync is not using ecucfg to obtain configuration values. It is possible to launch
the tsync daemon with a json configuration file using the "-c" option. An example configuration file comes with
the tsync daemon package. This json file allows for the setup of a list of timebases. A timebase has a name and
a type string associated with it. The type is meaningless at this point. It will be read but ignored. The name
of the timebase is used by the tsync daemon to create shared memory objects which are used to hold timebase data.
The "-c" option will eventually be removed once tsync daemon uses ecucfg to obtain its configuration.

==============
tsync-ptp-demo
==============

------------
Introduction
------------

The ptpdemo application is supposed to give a bit of an insight into the collaboration of the
different :ref:`Actors` in the tsync realm. It is self-contained, meaning its complete :ref:`setup<Hardcoded setup>` is hardcoded.
It does have some dependencies on other binary artifacts, which are listed in :ref:`Dependencies`.
The ptpdemo applicaton mimics the following roles:

1. tsync daemon\
    Manages the shared memory regions which hold timebase data
2. ptp daemon\
    Implements the Precision Time Protocol and updates timebases using\
    the tsync-ptp-lib
3. tsync consumer\
    Reads timestamps using the SynchronizedTimeBaseConsumer interface

------------
Dependencies
------------

The ptpdemo application depends on the following shared objects

- libcore-types.so
- librb-ara-exec.so
- librb-tsync.so
- librb-tsync-ptp.so

---------------
Hardcoded setup
---------------

The application operates on a single timebase. For ara-timesync, this timebase is identified
by an instance specifier. This instance specifier is named "ptpdemo" and an accordingly named
shared memory region is created for it. The ptp daemon has no notion of instance specifiers.
For this reason, a mapping has to created between instance specifiers and timebase ids,
which the ptp daemon can address. This timebase id comes into play when working with the
tsync-ptp-lib. The timebase identifier for the timebase with the instance specifier "ptpdemo"
has been set to be 42. This mapping is stored in a shared memory region used exclusively for this purpose.
It is named "tsync_id_mappings".

------
Actors
------

- main\
    Initializes ara core and sets up signal handlers.\
    Creates the timebase mappings.\
    Creates the shared memory region for timebase data.\
    Spawns the ptpd thread which updates timebase data.\
    Spawns the consumer thread which reads timebase data.
- ptp thread\
    This thread uses the tsync-ptp-lib to update timebase information like the ptp daemon would.
- consumer thread\
    This thread reads timebase information using the SynchronizedTimeBaseConsumer interface like a tsync client would

The timebase information written and read is printed to stdout.

---------
Sequences
---------

^^^^^^^^^^^^^^
Initialization
^^^^^^^^^^^^^^

.. uml:: seq_ptpdemo_init.puml

^^^^^^^^^^^^^^^^^^^^^^
Updating timebase data
^^^^^^^^^^^^^^^^^^^^^^

.. uml:: seq_ptpdemo_update.puml

^^^^^^^^^^^^^^^^^^^^^
Reading timebase data
^^^^^^^^^^^^^^^^^^^^^

.. uml:: seq_ptpdemo_read.puml
