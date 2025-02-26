#############################
Current implementation Status
#############################

******
Status
******

SynchronizedTimeBaseProvider Class
==================================

Currently available functionality
---------------------------------

- ``UpdateTime()`` API

  - Update the current time of a timebase resource

    - Time will be transmitted when transmission interval expires

- ``SetTime()`` API

  - Update the current time of a timebase resource

    - Transmission is triggered immediately

- ``SetUserData()`` API

  - Writes the userdata bytes to be transmitted together with the current time to shared memory

- ``GetUserData()`` API

  - Returns the userdata bytes

- ``GetCurrentTime()`` API [**partial**]

  - Returns the current time
  - Safe to use **only** with the assumption that the user is aware of whether the time has ever been set before

Missing functionality for users
-------------------------------

- ``GetCurrentTime()`` API

  - The return value is not wrapped in the `core::Result` type

    - Wrapping the return value seems desirable for the case in which the current time has never been set
    - Would require an API change

- ``SetRateCorrection()``
- ``GetRateDeviation()```
- ``RegisterTimeValidationNotification()``
- ``UnregisterTimeValidationNotification()``


SynchronizedTimeBaseConsumer Class
==================================

Currently available functionality
---------------------------------

- ``GetCurrentTime()`` API [**partial**]

  - Returns the current time

- ``GetTimeWithStatus()`` API [**partial**]

  - Returns a snapshot of the current state of the clock

Missing functionality for users
-------------------------------

- ``GetCurrentTime()`` API

  - ``SyncStatus`` is currently not considered
  - The return value is not wrapped in the ``core::Result`` type

    - Wrapping the return value seems desirable for the case in which timebase updates have never been received
    - Would require an API change

- ``GetTimeWithStatus()`` API

  - The sync status is currently never updated!
  - Wrapping the return value in the ``core::Result`` type would better communicate success/error scenarios

    - Would require an API change

- ``GetRateDeviation()``
- ``RegisterStatusChangeNotifier()``
- ``UnregisterStatusChangeNotifier()``
- ``RegisterSynchronizationStateChangeNotifier()``
- ``UnregisterSynchronizationStateChangeNotifier()``
- ``RegisterTimeLeapNotifier()``
- ``UnregisterTimeLeapNotifier()``
- ``UnregisterTimeValidationNotification()``
- ``RegisterTimePrecisionMeasurementNotifier()``


*******************************************
Gaps in the "fundamental" TSYNC feature-set
*******************************************

SynchronizationStatus data
==========================

- The missing vital feature is handling of the ``SynchronizationStatus`` data.
- This feature is needed on the consumer end, for users to validate whether the current time of a timebase is usable.

.. code-block:: cpp
    :linenos:

    enum class SynchronizationStatus : std::uint32_t {
        /// @brief The TB is not synchronized until startup (initial state)
        kNotSynchronizedUntilStartup = 0,

        /// @brief The TB was not synchronized within a certain time frame
        kTimeOut = 0x1,

        /// @brief The TB is in sync with the time master
        kSynchronized = 0x2,

        /// @brief The TB is in sync with the gateway
        kSynchToGateway = 0x3,
    };

- The original idea was to have the ``tsync-ptp-daemon`` be in charge of updating this status.

  - ``tsync-ptp-daemon`` handles the (state of) the communication channel, with respect to the states above -

    - ``kNotSynchronizedUntilStartup`` would be set by the ``tsync-daemon`` when setting up shared memory
    - ``kTimeOut`` could be handled by the receiving thread in ``tsync-ptp-daemon``
    - ``kSynchronized`` could be handled by the receiving thread in ``tsync-ptp-daemon``
    - ``kSynchToGateway`` is currently out of scope

GetCurrentTime() API
====================

- All the missing implementations detailed in the chapters above.

GetTimeWithStatus() API
=======================

- All the missing implementations detailed in the chapters above.

.. note::
    Due to its Open Source (OSS) nature, the ``tsync-ptp-daemon`` module is currently used for test/demonstration scenarios.


************
Quality Gaps
************

Target
======

- ASIL-B (**Freedom From Interference only**, no safety functional requirements)

  - :need:`SB_TSYNC_LIB`

- QM

  - :need:`SB_TSYNC_DAEMON`
  - TSYNC PTP library (``tsync-ptp-lib``)

- QM Open-Source component

  - tsync-ptp-daemon (``ptpd``)


Current Status
==============

- Both :need:`SB_TSYNC_LIB` and :need:`SB_TSYNC_DAEMON` achieve 95/95% code-coverage with unit-tests.
- Qualification/Binary Tests available for all implemented requirements.
- End-to-End & Demonstration tests for the Adaptive TSYNC layer have been introduced.


Gaps to be addressed
====================

- **~1000** open ASIL-relevant Static-Code-Analysis findings that need fixing
- Reach 100/100% code coverage for :need:`SB_TSYNC_LIB`
- Introduction of Safe Allocator into :need:`SB_TSYNC_LIB` for core-types that dynamically allocate on the heap
- Gaps in Freedom From Interference (FFI) validation for :need:`SB_TSYNC_LIB` need to be addressed
- Integration/Component tests for SWE.5 ASPICE area are required
- Test-Specification and User Documentation improvements
