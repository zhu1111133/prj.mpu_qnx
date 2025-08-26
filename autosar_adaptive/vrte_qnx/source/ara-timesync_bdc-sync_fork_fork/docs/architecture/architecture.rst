#####################
Software Architecture
#####################

.. needflow:: Architectural Overview
   :filter: is_need and (type == "sw_bin" or type == "pub_if")
   :link_types: includes
   :show_link_names:
   :scale: 80%
   :config: lefttoright


The relationships between Build Packages, Software Binaries, Public Interfaces and Software Components are described below:

.. uml:: comp_arch_tsync.puml


**************
Safety Domains
**************

The TSync software stack is comprised of different safety domains. The PTP daemon is an open source component that has been adapted
for testing purposes to interface with the rest of the tsync stack. It is currently not part of the official delivery and will be
considered as a test component for the purpose of the following diagram.

.. uml:: comp_safety.puml

.. important::
   The feature of timebase propagation via ethernet will not be available to clients without providing their own implementation
   of the precision time protocol and interfacing with the rest of the TSync stack, using the ``tsync-ptp-lib`` module.


********
Binaries
********

.. sw_bin:: librb-tsync.so
   :id: SB_TSYNC_LIB
   :status: accepted
   :bin_type: shared_lib
   :safety_level: QM
   :includes: SC_TSYNC, PUB_TSYNC_TIMEBASE_INTERFACE, PUB_TSYNC_TIMESTAMP_INTERFACE, PUB_TSYNC_TIMEBASESTATUS_INTERFACE, PUB_TSYNC_SYNCHRONIZEDTIMEBASECONSUMER_INTERFACE, PUB_TSYNC_SYNCHRONIZEDTIMEBASEPROVIDER_INTERFACE

   The tsync client library implements all interfaces for users, as specified in the AUTOSAR standard for time synchronization.


.. sw_bin:: rb-tsyncd
   :id: SB_TSYNC_DAEMON
   :status: accepted
   :bin_type: executable
   :safety_level: QM
   :includes: SC_TSYNC, SC_TSYNC_DAEMON, PUB_TSYNC_TIMEBASE_INTERFACE, PUB_TSYNC_TIMESTAMP_INTERFACE, PUB_TSYNC_TIMEBASESTATUS_INTERFACE, PUB_TSYNC_SYNCHRONIZEDTIMEBASECONSUMER_INTERFACE, PUB_TSYNC_SYNCHRONIZEDTIMEBASEPROVIDER_INTERFACE

   The tsync-daemon manages the shared memory regions containing the configured timebases.


.. sw_bin:: librb-tsync-ptp.so
   :id: SB_LIBRB_TSYNC_PTP
   :status: accepted
   :includes: SC_TSYNC_PTP_LIBRARY
   :bin_type: shared_lib
   :safety_level: QM
   :tags: lib_tsync_ptp

   The tsync ptp library implements the required interfaces for any time provider module to access the shared time-bases
   and update their values using time signal data received from the lower layers.


*******************
Software Components
*******************

========
Overview
========

.. uml:: overview.puml

.. sw_comp:: ara::tsync TSync Daemon
   :id: SC_TSYNC_DAEMON
   :status: accepted

   | The TSync Daemon has the following responsibilities within the 
   | adaptive timesynchronisation software stack:

   - Reading and processing of the tsync configuration
   - Setting up and managing the lifetimes of shared memory files for the configured timebase resources
   - Timeout management for locally configured timebase consumers

.. sw_comp:: ara::tsync TSync API
   :id: SC_TSYNC
   :status: accepted

   | TSync Framework API according to the AUTOSAR specification.
   | The adapter provides the interface classes:

   - SynchronizedTimeBaseConsumer (synchronized_time_base_consumer.h)
   - SynchronizedTimeBaseProvider (synchronized_time_base_provider.h)
   - TimeBase (timestamp.h)
   - Timestamp (timestamp.h)
   - SynchronizedTimeBaseStatus (synchronized_time_base_status.h)

   .. uml:: sc-tsync.puml

   **Detailed Design:**
   :cpp:class:`ara::tsync::SynchronizedTimeBaseConsumer`
   :cpp:class:`ara::tsync::SynchronizedTimeBaseProvider`
   :cpp:type:`ara::tsync::TimeBase`
   :cpp:type:`ara::tsync::Timestamp`
   :cpp:class:`ara::tsync::SynchronizedTimeBaseStatus`

.. sw_comp:: TSync PTP library
   :id: SC_TSYNC_PTP_LIBRARY
   :status: accepted

   | The TSYNC PTP SW Component is a logical modelling of the TSYNC PTP Library, which enables time sharing between the communication protocol daemon(PTPd)
   | and AUTOSAR TSync Framework.
   | The AUTOSAR TSync Framework can use this library to exchange the time messages.The library provides following features:

   - Send Time from AUTOSAR TSync Framework to PTPd
   - Receive Time from PTPd and provide it to AUTOSAR TSync Framework

   | The library uses shared memory as the communication medium between PTPd and AUTOSAR TSync Framework.
   | It provides set of APIs that can be leveraged in a specific way to achieve the features stated above.

   | Due to its simplistic design and minimal complexity, there is a 1:1 mapping between the modelled library and SW Component elements.

*****************
Public Interfaces
*****************

.. pub_if:: TSyncTimeBaseInterface
   :id: PUB_TSYNC_TIMEBASE_INTERFACE
   :status: accepted
   :safety_level: QM
   :realized_by: SC_TSYNC

   | TimeBase class. The class TimeBase is a pseudo-clock that is used as the first template argument to ``std::chrono::time_point``
   | to indicate that the time point represents local time with respect of a not-yet-specified timeBaseResource.

   **Detailed Design:**
   :cpp:type:`ara::tsync::TimeBase`


.. pub_if:: TSyncTimestampInterface
   :id: PUB_TSYNC_TIMESTAMP_INTERFACE
   :status: accepted
   :safety_level: QM
   :realized_by: SC_TSYNC

   | Standard timestamp type as a representation of a generic time_point.

   **Detailed Design:**
   :cpp:type:`ara::tsync::Timestamp`


.. pub_if:: TSyncTimeBaseStatusInterface
   :id: PUB_TSYNC_TIMEBASESTATUS_INTERFACE
   :status: accepted
   :safety_level: QM
   :realized_by: SC_TSYNC

   | Represents a snapshot of a time point including his states.

   **Detailed Design:**
   :cpp:class:`ara::tsync::SynchronizedTimeBaseStatus`


.. pub_if:: TSyncSynchronizedTimeBaseConsumerInterface
   :id: PUB_TSYNC_SYNCHRONIZEDTIMEBASECONSUMER_INTERFACE
   :status: accepted
   :safety_level: QM
   :realized_by: SC_TSYNC

   | Provides access to the synchronized timebase referenced by the InstanceSpecifier.

   **Detailed Design:**
   :cpp:class:`ara::tsync::SynchronizedTimeBaseConsumer`


.. pub_if:: TSyncSynchronizedTimeBaseProviderInterface
   :id: PUB_TSYNC_SYNCHRONIZEDTIMEBASEPROVIDER_INTERFACE
   :status: accepted
   :safety_level: QM
   :realized_by: SC_TSYNC

   | Provides access to the synchronized timebase referenced by the InstanceSpecifier.

   **Detailed Design:**
   :cpp:class:`ara::tsync::SynchronizedTimeBaseProvider`


====================
TSync client library
====================

The TSync client library provides the interfaces used by TSync clients to access timebase data.
In its current state, the library holds a minimal implementation of the ``SynchronizedTimeBaseConsumer`` interface.

-------------
Static design
-------------

.. uml:: cls_tsynclib.puml

--------------
Initialization
--------------

.. uml:: seq_tsync_client_init.puml

--------------
GetCurrentTime
--------------

.. uml:: seq_tsync_client_getcurrenttime.puml


============
TSync Daemon
============

The TSync daemon creates and manages the shared memory regions used by the timesync
component to propagate timestamp values through the involved software layers. The
lifecycle of these shared memory regions is tied directly to the lifecycle of the
TSync daemon.

---------------------------
Static design (preliminary)
---------------------------

.. uml:: cls_tsyncd.puml

--------------
Initialization
--------------

.. uml:: seq_tsyncd_init.puml


*******************
Required Interfaces
*******************

   .. note:: modelled in accordance with Explanation of Adaptive Platform Software Architecture AUTOSAR AP R21-11

=============
TSync Library
=============

   .. uml:: required-interfaces-tsynclib.puml

============
TSync Daemon
============

   .. uml:: required-interfaces-tsyncd.puml


*******************
Binary Dependencies
*******************

   .. note:: modelled in accordance with Explanation of Adaptive Platform Software Architecture AUTOSAR AP R21-11

=============
TSync Library
=============

   .. uml::  binary-dependencies-tsynclib.puml

============
TSync Daemon
============

   .. uml::  binary-dependencies-tsyncd.puml


****************
Design Decisions
****************

.. des_dec:: Optional stand alone build
   :id: DD_STAND_ALONE_BUILD_OPTION
   :status: accepted
   :relates_to: SC_TSYNC, SC_TSYNC_DAEMON

   To ensure quick and easy development, the inclusion of transitive dependencies is to
   be made optional. The stand-alone build option shall be realized via a CMake option.
   To ensure integrability into the AUTOSAR stack, a stand-alone library of ara-log
   and ara-per shall be provided, which provides the minimum required functionality or
   empty function implementations.

   | **ara-log** stand-alone library shall realize the Logger interface:

   .. uml::

      interface ara::log::Logger {
      +bool IsEnabled()
      +void Log(MsgId, Params)
      +LogStream LogDebug()
      +LogStream LogError()
      +LogStream LogFatal()
      +LogStream LogInfo()
      +LogStream LogVerbose()
      +LogStream LogWarn()
      +LogStream WithLevel()
      }

   LogStream shall be aliased with ``std::ostream``.

   | **ara-per** stand-alone library shall realize the KeyValueStorage interface:

   .. uml::

      interface ara::per:::KeyValueStorage {
      +ara::core::Result<void> DiscardPendingChanges()
      +ara::core::Result<ara::core::Vector<ara::core::String> > GetAllKeys()
      +ara::core::Result<T> GetValue()
      +ara::core::Result<bool> KeyExists()
      +ara::core::Result<void> RecoverKey()
      +ara::core::Result<void> RemoveAllKeys()
      +ara::core::Result<void> RemoveKey()
      +ara::core::Result<void>  ResetKey()
      +ara::core::Result<void> SetValue()
      +ara::core::Result<void> SyncToStorage()
      }

   | The stand-alone library version of **ara-log** and **ara-per** shall be replaceable with the respective stack version of the library.

   **Explanation:**

   This approach does not affect the software architecture in any way. It only allows to control the dependencies to other functional clusters.
   The need is justified for the following reasons:

   FCs consuming synchronized time bases are the following:

   | "->" : requires

   | Log And Trace -> Time Synchronization
   | Execution Management -> Time Synchronization
   | Persistency -> Time Synchronization
   | Adaptive Intrusion Detection System -> Time Synchronization

   Since TimeSynchronization requires Log and Trace and Persistency, at least the following circular dependencies are present:

   | A) Log -> TSync -> Log
   | B) Per -> TSync -> Per also Per -> Log -> TSync -> Per

   | See **AUTOSAR_EXP_SWArchitecture.pdf** for AR21-11 release.

   **Pros:** Stand-alone demo and build-bootstrapping capabilities
   **Cons:** None

.. des_dec:: Timeout monitoring for consumed timebase resources
   :id: DD_TIMEOUT_MONITORING
   :status: accepted
   :relates_to: SC_TSYNC_DAEMON

   | The TimeSynchronization Daemon (*tsync-daemon*) shall monitor the timout status of timebase resourecs that are consumed by
     applications running one the ECU. This centralized approach to timeout monitoring relieves each application using
     the :cpp:class:`ara::tsync::SynchronizedTimeBaseConsumer` type of spawning an extra thread for this purpose.

.. des_dec:: Userdata size
   :id: DD_USERDATA_SIZE
   :status: draft
   :relates_to: SC_TSYNC

   | User data can be associated with timebase instances via the synchronized/offset timebase provider interfaces.
     As per the specified interfaces, user data is a span of arbitrary bytes without any imposed limits regarding size.
     The association of user data with a timebase is a concept also known from the Classic AUTOSAR world. There, the limit
     for the maximum number of user data bytes is specified to be 3. The same limit is imposed for user data in the Adaptive TSync stack.
     If a span of more than 3 user data bytes is passed to one of the setter-interfaces

     * :ref:`SynchronizedTimeBaseProvider::SetTime<SWS_TS_01107.ara::tsync::SynchronizedTimeBaseProvider::SetTime>`
     * :ref:`SynchronizedTimeBaseProvider::UpdateTime<SWS_TS_01108.ara::tsync::SynchronizedTimeBaseProvider::UpdateTime>`
     * :ref:`SynchronizedTimeBaseProvider::SetUserData<SWS_TS_01112.ara::tsync::SynchronizedTimeBaseProvider::SetUserData>`
     * :ref:`OffsetTimeBaseProvider::SetOffsetTime<SWS_TS_01207.ara::tsync::OffsetTimeBaseProvider::SetOffsetTime>`
     * :ref:`OffsetTimeBaseProvider::SetUserData<SWS_TS_01211.ara::tsync::OffsetTimeBaseProvider::SetUserData>`

   | All the extra bytes will be silently dropped.

.. des_dec:: Callback registration interface
   :id: DD_CALLBACK_REGISTRATION_INTERFACE
   :status: accepted
   :relates_to: SC_TSYNC_PTP_LIBRARY

   The TimeSynchronization PTP Daemon (*ptpd*) module does not provide a callable interface that allows clients to interact
   with it. To work around this, :need:`SB_LIBRB_TSYNC_PTP` provides interfaces that allow *ptpd* to register callbacks when
   required and interfaces that allows TSYNC to use the registered callbacks.

   *ptpd* and an application using time synchronization are different processes. A time base provider application needs to
   be able to trigger actions inside the process of *ptpd*. That being, an IPC mechanism is needed to facilitate signalling
   between *ptpd* and *tsync*.

   A named semaphore can be used as signal transmitter between processes. The name of a time base can be used as the name
   for the semaphore.
