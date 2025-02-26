#####################
Software Architecture
#####################

The relation between Software Components, Public Interfaces, Design Decisions, Software Binaries and Build Packages is described here.

.. uml:: comp_arch_tsync.puml


**************
Safety domains
**************
The TSync software stack is comprised of different safety domains. The PTP daemon is an open source component that has been adapted
for testing purposes to interface with the rest of the tsync stack. It is currently not part of the official delivery and will be
considered as a test component for the purpose of the following diagram.

-------
Remarks
-------
It is important to note that the feature of timebase propagation via ethernet will not be available to clients without providing their own
implementation of the precision time protocol and interfacing with the rest of the TSync stack with the help of *tsync-ptp-lib*.

.. uml:: comp_safety.puml

**************
Build Packages
**************

.. needflow:: Package overview
    :filter: is_need and (type == "package" or type == "sw_bin")
    :link_types: includes
    :show_link_names:
    :scale: 70%


.. package:: tsync-lib
   :id: BP_TSYNC_LIB
   :status: accepted
   :includes: SB_TSYNC_LIB

      ``tsync-lib`` Conan Package.

      Here are the provided binaries:

      .. needflow::
               :filter: ('BP_TSYNC_LIB' in id) or ('BP_TSYNC_LIB' in includes_back)
               :link_types: includes
               :show_link_names:
               :scale: 70%

   TSync client library package.

.. package:: tsync-daemon
   :id: BP_TSYNC_DAEMON
   :status: accepted
   :includes: SB_TSYNC_DAEMON

      ``tsync-daemon`` Conan Package.

      Here are the provided binaries:

      .. needflow::
               :filter: ('BP_TSYNC_DAEMON' in id) or ('BP_TSYNC_DAEMON' in includes_back)
               :link_types: includes
               :show_link_names:
               :scale: 70%

   TSync daemon package.

********
Binaries
********

.. sw_bin:: librb-tsync.so
   :id: SB_TSYNC_LIB
   :status: accepted
   :includes: SC_TSYNC, PUB_TSYNC_TIMEBASE_INTERFACE, PUB_TSYNC_TIMESTAMP_INTERFACE, PUB_TSYNC_TIMEBASESTATUS_INTERFACE, PUB_TSYNC_SYNCHRONIZEDTIMEBASECONSUMER_INTERFACE, PUB_TSYNC_SYNCHRONIZEDTIMEBASEPROVIDER_INTERFACE
   :bin_type: shared_lib
   :safety_level: QM
   :tags: lib_tsync

   The tsync client library implements all interfaces specified in the AUTOSAR standard for time synchronization.

.. sw_bin:: rb-tsyncd
   :id: SB_TSYNC_DAEMON
   :status: accepted
   :includes: SC_TSYNC, PUB_TSYNC_TIMEBASE_INTERFACE, PUB_TSYNC_TIMESTAMP_INTERFACE, PUB_TSYNC_TIMEBASESTATUS_INTERFACE, PUB_TSYNC_SYNCHRONIZEDTIMEBASECONSUMER_INTERFACE, PUB_TSYNC_SYNCHRONIZEDTIMEBASEPROVIDER_INTERFACE
   :bin_type: executable
   :safety_level: QM
   :tags: daemon_tsync

   The tsync daemon manages the shared memory regions for the configures timesync timebases.

*******************
Software Components
*******************

**Overview**

.. uml:: overview.puml

.. sw_comp:: ara::tsync TSync API
   :id: SC_TSYNC
   :status: accepted

   | TSync Framework API according to the AUTOSAR specification.
   The adapter provides the interface classes

   - SynchronizedTimeBaseConsumer (synchronized_time_base_consumer.h)
   - SynchronizedTimeBaseProvider (synchronized_time_base_provider.h)
   - TimeBase (timestamp.h)
   - Timestamp (timestamp.h)
   - SynchronizedTimeBaseStatus (synchronized_time_base_status.h)


   .. uml:: sc-tsync.puml

   **Detailed Design**:
                           :cpp:class:`ara::tsync::SynchronizedTimeBaseConsumer`
                           :cpp:class:`ara::tsync::SynchronizedTimeBaseProvider`
                           :cpp:type:`ara::tsync::TimeBase`
                           :cpp:type:`ara::tsync::Timestamp`
                           :cpp:class:`ara::tsync::SynchronizedTimeBaseStatus`


*******************
Required Interfaces
*******************

   .. note:: modelled in accordance with Explanation of Adaptive Platform Software Architecture AUTOSAR AP R21-11

=============
TSync library
=============

   .. uml:: required-interfaces-tsynclib.puml

=============
TSync daemon
=============

   .. uml:: required-interfaces-tsyncd.puml


*******************
Binary Dependencies
*******************

   .. note:: modelled in accordance with Explanation of Adaptive Platform Software Architecture AUTOSAR AP R21-11

=============
TSync library
=============

   .. uml::  binary-dependencies-tsynclib.puml

=============
TSync daemon
=============

   .. uml::  binary-dependencies-tsyncd.puml


*******************
Provided interfaces
*******************

.. pub_if:: TSyncTimeBaseInterface
   :id: PUB_TSYNC_TIMEBASE_INTERFACE
   :status: accepted
   :realized_by: SC_TSYNC

   | TimeBase class. The class TimeBase is a pseudo-clock that is used as the first template argument to std::chrono::time_point to indicate that the time point represents local time with respect of a not-yet-specified timeBaseResource.

   **Detailed Design**: :cpp:type:`ara::tsync::TimeBase`

.. pub_if:: TSyncTimestampInterface
   :id: PUB_TSYNC_TIMESTAMP_INTERFACE
   :status: accepted
   :realized_by: SC_TSYNC

   | Standard timestamp type as a representation of a generic time_point.

   **Detailed Design**: :cpp:type:`ara::tsync::Timestamp`

.. pub_if:: TSyncTimeBaseStatusInterface
   :id: PUB_TSYNC_TIMEBASESTATUS_INTERFACE
   :status: accepted
   :realized_by: SC_TSYNC

   | Represents a snapshot of a time point including his states.

   **Detailed Design**: :cpp:class:`ara::tsync::SynchronizedTimeBaseStatus`

.. pub_if:: TSyncSynchronizedTimeBaseConsumerInterface
   :id: PUB_TSYNC_SYNCHRONIZEDTIMEBASECONSUMER_INTERFACE
   :status: accepted
   :realized_by: SC_TSYNC

   | Provides access to the synchronized timebase referenced by the InstanceSpecifier.

   **Detailed Design**: :cpp:class:`ara::tsync::SynchronizedTimeBaseConsumer`

.. pub_if:: TSyncSynchronizedTimeBaseProviderInterface
   :id: PUB_TSYNC_SYNCHRONIZEDTIMEBASEPROVIDER_INTERFACE
   :status: accepted
   :realized_by: SC_TSYNC

   | Provides access to the synchronized timebase referenced by the InstanceSpecifier.

   **Detailed Design**: :cpp:class:`ara::tsync::SynchronizedTimeBaseProvider`


====================
TSync client library
====================

The TSync client library provides the interfaces used by TSync clients to access timebase
data. In its current state, the library holds a minimal implementation of the SynchronizedTimeBaseConsumer
interface.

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
TSync daemon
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

****************
Design Decisions
****************

.. des_dec:: optional stand alone build
   :id: DD_STAND_ALONE_BUILD_OPTION
   :status: accepted
   :relates_to: SC_TSYNC

   .. note::
         It's important to note that the development of design decisions is an iterative process, so it's possible that there may be future changes.

   To ensure quick and easy development, the inclusion of transitive dependencies is to
   be made optional. The stand-alone build option shall be realised via a CMake option.
   To ensure integrability into the AUTOSAR stack, a stand-alone library of ara-log
   and ara-per shall be provided, which provides the minimum required functionality or
   empty function implementations.

   | **ara-log** stand-alone library shall realise the Logger interface:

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

   LogStream shall be aliased with std::ostream.

   | **ara-per** stand-alone library shall realise the KeyValueStorage interface:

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

   *Explanation*: This approach does not affect the software architecture in any way. It only allows to control the dependencies to other functional clusters.
   The need is justified for the following reason:

   | FCs consuming synchronized time bases are the following:

   | "->" : requires

   | Log And Trace -> Time Synchronisation
   | Execution Managemen -> Time Synchronization
   | Persistency -> Time Synchronisation
   | Adaptive Intrusion Detection System -> Time Synchronisation

   | Since TimeSynchronization requires Log and Trace and Persistency at least the following circular dependencies are present.

   | A) Log -> TSync -> Log
   | B) Per -> TSync -> Per also Per -> Log -> TSync -> Per

   | See AUTOSAR_EXP_SWArchitecture.pdf R21-11

   | *Pros:* Stand-alone demo and build-bootstrapping capabilities
   | *Cons:* none

   .. des_dec:: Userdata size
   :id: DD_USERDATA_SIZE
   :status: draft
   :relates_to: SC_TSYNC

   | User data can be associated with timebase instances via the synchronized/offset timebase provider interfaces.
     As per the specified interfaces, user data is a span of arbitrary bytes without any imposed limits regarding size.
     The association of user data with a timebase is a concept also known from the Classic AUTOSAR world. There, the limit
     for the maximum number of user data bytes is specified to be 3. The same limit is imposed for user data in the Adaptive timesync stack.
     If a span of more than 3 user data bytes is passed to one of the setter-interfaces

     * :ref:`SynchronizedTimeBaseProvider::SetTime<SWS_TS_01107.ara::tsync::SynchronizedTimeBaseProvider::SetTime>`
     * :ref:`SynchronizedTimeBaseProvider::UpdateTime<SWS_TS_01108.ara::tsync::SynchronizedTimeBaseProvider::UpdateTime>`
     * :ref:`SynchronizedTimeBaseProvider::SetUserData<SWS_TS_01112.ara::tsync::SynchronizedTimeBaseProvider::SetUserData>`
     * :ref:`OffsetTimeBaseProvider::SetOffsetTime<SWS_TS_01207.ara::tsync::OffsetTimeBaseProvider::SetOffsetTime>`
     * :ref:`OffsetTimeBaseProvider::SetUserData<SWS_TS_01211.ara::tsync::OffsetTimeBaseProvider::SetUserData>`


   | all the extra bytes will be silently dropped.
