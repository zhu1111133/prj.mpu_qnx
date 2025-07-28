#####################
Product Documentation
#####################

.. contents:: Contents

************
Introduction
************

- Time Synchronization between different applications and/or ECUs is of paramount importance when correlation
  of different events across a distributed system is needed, either to be able to track such events in time or
  to trigger them at an accurate point in time.
- For this reason, a Time Synchronization API is offered to user applications, so they can retrieve the time information
  synchronized with other entities / ECUs. This API is implemented by the tsync client library.
- Apart from this library, the tsync daemon is required by a system relying on time synchronization. Its responsibilty is
  the management of shared resources required and provided by the Time Synchronization (TSYNC) FC.


***************
xAAP DISCLAIMER
***************

.. important::
    The current TSYNC functionality offered by the xAAP stack is minimal. A detailed list of the available & incomplete
    functionalities is described below.

.. toctree::
   :maxdepth: 1

   implementation_status.rst


******************
Assumptions of Use
******************

The following use cases have been identified for the TSYNC component.

#. Time Synchronization among different participating nodes i.e.

   #. Between sensor ECU and processing ECU

   #. Among connected sensor ECUs e.g. between front 3 radars front-left, center, front-right and front camera

   #. Inter-soc time synchronization i.e. between uC and uP or between any other custom chip on the SoC, usually done by hardware synchronization

   #. Between ECUs

#. Timebase resource consumption from inside the platform

   #. Idsm needs synchronized time to add timestamp to security events

   #. Synchronized time is used in log and trace messages for timestamps


*****************************
Configuration and Integration
*****************************

The TSync FC will only be functional with a valid ECU configuration. The ECU configuration holds information
about the provided and consumed timebase resources of the ECU as well as parameters relevant for the operation
of each timebase resource. The configuration is consumed by tsync-daemon, that creates the shared memory
regions for each configured timebase and set up their default state.

============
tsync daemon
============

- :need:`SB_TSYNC_DAEMON` is now configurable via arxml/flatbuffers files.
- A sample configuration arxml file is showcased below.

.. literalinclude:: ../../model/config_ar-21-11.arxml
   :language: xml
   :linenos:

.. note::
    If the configuration is unavailable or inaccessible to tsync-daemon, it will fail to launch. This has consequences
    for all processes providing or consuming timebase resources. Without tsync-daemon having created the shared memory
    files that hold the timebase data for timebase resources, **these processes will be aborted** when trying to access
    timebase resources via the *SynchronizedTimeBaseProvider* or the *SynchronizedTimeBaseConsumer* interfaces. The same
    applies if these kinds of processes lack the required permissions to access the tsync shared memory files.

-------
Remarks
-------

- For each configured timebase resource, an instance of the ptp daemon must be launched, since it is responsible for
  handling the bus transmissions for a timebase resource.
- It is currently unclear how this will be handled, but it is usually in the responsibilty of execution management to
  launch processes.
- In order for this to work, EXM must somehow be made aware of the TSYNC ECU configuration.

=============================
AUTOSAR Sub-TLV Configuration
=============================

AUTOSAR has specified extensions to the IEEE802.1AS protocol, the AUTOSAR Sub-TLVs are part of these extensions. 
They allow for adding additional protocol data to the gPTP ethernet frames. Examples of this are UserData (-secured) 
and Status (-secured). The secured versions of these Sub-TLVs have a CRC value attached to them that allows for performing 
basic data integrity checks. All of these protocol extensions must be configured correctly for seamless operation. The relevant
configuration items are described in this section.

-----------
Time Domain
-----------

.. list-table::
   :widths: 20 20 60 
   :header-rows: 1

   * - Configuration Item	
     - Type
     - Description
   * - ``EthGlobalTimeDomainProps::messageCompliance``
     - ``EthGlobalTimeMessageFormatEnum``
     - | This item enables or disables AUTOSAR protocol extensions for a time domain. With extensions disabled, 
       | all Sub-TLV related configuration items take no effect and consumers discard messages containing these extensions.
   * - ``EthGlobalTimeDomainProps::fupDataIDList``
     - byte array [0..16]
     - | With AUTOSAR extensions enabled, the values in this array are used for CRC calculation and verification.
       | The array must be configured with exactly 16 elements in this case. **Failing to do so will lead to rb-tsyncd aborting.**

--------
Consumer
--------

The following table describes the handling of follow-up messages on consumer side for all possible permutations
of the relevant configuration items.

.. list-table::
   :widths: 20 20 60 
   :header-rows: 1

   * - GlobalTimeEthSlave::crcValidated	
     - EthGlobalTimeDomainProps::messageCompliance
     - Description
   * - ``GlobalTimeCrcValidationEnum::crcValidated``
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS_AUTOSAR``
     - | Follow-up messages with invalid CRC values are discarded.
       | Follow-up messages without the CRC protocol extension are discarded.
   * - ``GlobalTimeCrcValidationEnum::crcNotValidated``
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS_AUTOSAR``
     - Follow-up messages with CRCs are discarded.
   * - ``GlobalTimeCrcValidationEnum::crcIgnored``
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS_AUTOSAR``
     - CRCs within follow-up messages are ignored.
   * - ``GlobalTimeCrcValidationEnum::crcOptional``
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS_AUTOSAR``
     - Follow-up messages with invalid CRC values are discarded.
   * - ``GlobalTimeCrcValidationEnum::crcValidated``
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS``
     - Follow-up messages with AUTOSAR protocol extensions are discarded
   * - ``GlobalTimeCrcValidationEnum::crcNotValidated``
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS``
     - Follow-up messages with AUTOSAR protocol extensions are discarded
   * - ``GlobalTimeCrcValidationEnum::crcIgnored``
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS``
     - Follow-up messages with AUTOSAR protocol extensions are discarded
   * - ``GlobalTimeCrcValidationEnum::crcOptional``
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS``
     - Follow-up messages with AUTOSAR protocol extensions are discarded

--------
Provider
--------

The following tables describe the handling of follow-up messages on provider side for all possible permutations
of the relevant configuration items.

.. list-table::
   :widths: 20 20 60 
   :header-rows: 1

   * - GlobalTimeEthMaster::crcSecured:	
     - EthGlobalTimeDomainProps::messageCompliance
     - Description
   * - ``GlobalTimeCrcSupportEnum::crcSupported``	
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS``
     - CRC secured Sub-TLVs are not supported
   * - ``GlobalTimeCrcSupportEnum::crcSupported``	
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS_AUTOSAR``
     - CRC secured Sub-TLVs are supported
   * - ``GlobalTimeCrcSupportEnum::crcNotSupported``	
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS``
     - CRC secured Sub-TLVs are not supported
   * - ``GlobalTimeCrcSupportEnum::crcNotSupported``	
     - ``EthGlobalTimeMessageFormatEnum::IEEE802_1AS_AUTOSAR``
     - CRC secured Sub-TLVs are not supported

If CRC Sub-TLVs are supported according to the previous table, the following configuration items determine which
CRC protected Sub-TLV fields are to be included.

.. note::
    As of AUTOSAR 21-11, this part of the Sub-TLV configuration is missing from the TPS Manifest Specification. It is
    implemented with the help of SDGs.

.. list-table::
   :widths: 20 20 20 60 
   :header-rows: 1

   * - Configuration Item	
     - Type
     - Value
     - Description
   * - GlobalTimeEthMaster::subTlvConfig::statusSubTlv
     - bool
     - true
     - The CRC protected status Sub-TLV field currently not supported.
   * - GlobalTimeEthMaster::subTlvConfig::statusSubTlv
     - bool
     - false
     - The CRC protected status Sub-TLV field currently not supported.
   * - GlobalTimeEthMaster::subTlvConfig::timeSubTlv
     - bool
     - true
     - The CRC protected time Sub-TLV field is included in follow-up messages.
   * - GlobalTimeEthMaster::subTlvConfig::timeSubTlv
     - bool
     - false
     - The CRC protected time Sub-TLV field is not included in follow-up messages.
   * - GlobalTimeEthMaster::subTlvConfig::userDataSubTlv
     - bool
     - true
     - The CRC protected user data Sub-TLV field is included in follow-up messages.
   * - GlobalTimeEthMaster::subTlvConfig::userDataSubTlv
     - bool
     - false
     - The CRC protected user data Sub-TLV field is not included in follow-up messages.


.. note::
    Since offset timebases are in the process of being removed from the AUTOSAR Timesync Specification, the OFS Sub-TLV will not be supported by 
    our implementation. STATUS Sub-TLVs are tied to gateway usecases, which are currently out of scope for the Adaptive Timesync Specification. These
    may be supported at some point in the future.

******
Safety
******

- There are **NO** Functional and/or non functional ASIL requirements defined for TSYNC, as stated in the Safety Manual.
- Process wise, the verification criteria and code coverage specific to ASIL B will be applied to the tsync library -
  since it can be included with the process context of a safety-relevant application.

============================
Notes on using the TSYNC API
============================

**SynchronizedTimeBaseConsumer**

The return values of the methods of this class are not wrapped using the *ara::core::Result* type, meaning that no
error states can be reported via this API. This applies to the following methods:

| *Timestamp GetCurrentTime() const noexcept*
| *double GetRateDeviation() const noexcept*
| *SynchronizedTimeBaseStatus GetTimeWithStatus() const noexcept*

When it comes to the validity of timestamps returned by *GetCurrentTime*, this can only be determined in conjunction
with the current *SynchronizationStatus*. The status can be accessed via the *GetTimeWithStatus* API or by registering a callback using
the *RegisterStatusChangeNotifier* API.  The following states are defined:

| *kNotSynchronizedUntilStartup*
| No update for this timebase resource was ever received, rendering other return values of the above APIs invalid.
| *kTimeOut*
| The timebase resource has received updates, the last update was however longer ago then the defined timeout period.
| The current time that is returned is valid as it will be extrapolated from the last update received. If the kTimeOut
| state persists, the current time returned will become less accurate over time and deviate further for the timemaster's time.
| *kSynchronized*
| The timebase resource is synchronized with the timemaster. The return values of the above APIs shall be considered to be accurate.
| *kSynchToGateway*
| This state is currently not considered by this TSYNC implementation.

The design of the SynchronizedTimeBaseConsumer API can be considered to be at least a little problematic, as retrieving the
current time is not really an atomic operation due to it being decoupled from SynchronizationStatus.

**SynchronizedTimeBaseProvider**

This class is a mixed bag when it comes to the return values of its methods. Some are wrapped using *ara::core::Result*, others
are not. Here we're looking at the methods returning plain values. These are:

| *ara::tsync::Timestamp GetCurrentTime() const noexcept*
| *double GetRateDeviation()  const noexcept*
| *ara::core::Span<const ara::core::Byte> GetUserData() const noexcept*

As opposed to the SynchronizedTimeBaseConsumer class, SynchronizedTimeBaseProvider has no status attached to it. Since the process
using this API is in charge of e.g. updating the current time, it can at least be assumed that it is known whether valid *timestamps*
or *userdata* were ever set. This does, however, not take into account other errors that may occur.

.. warning::
  - Do not rely on the accuracy or validity of a synchronized time base
  - synchronized time bases shall not be used in safety-critical context

=========
Operation
=========

**Providers:**

Processes intending to act as a provider for a configured timebase resource must pull in the tsync library and
instantiate either the SynchronizedTimeBaseProvider type or the OffsetTimeBaseProvider type parametrized with an
instance specifier found in the ECU configuration. The interfaces of these types allow the process to update timebase
information of a timebase resource.

**Consumers:**

Processes intending to consume timebase information of a configured timebase resource must pull in the tsync library and
instantiate SynchronizedTimeBaseComsumer type with an instance specifier found in the ECU configuration. The interfaces of
this type allow the process to obtain information about the current time according to the timebase resource and more.

-------
Remarks
-------

- The tsync library is the only part of the tsync stack that will be ASIL certified, for Freedom From Interference - there
  are no functional safety requirements for TSYNC.
- This will allow processes of the same and lower certification levels to use this library in production.


***********
Interaction
***********

tsync daemon depends on the following AUTOSAR Adaptive (ARA) Function Clusters:

- core-types
- Execution Manager
- flatcfg-lib

The tsync client library depends on:

- core-types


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
      - constructor, instantiates a time consumer instance linked to a specific timebase in shared memory
    * - SynchronizedTimeBaseConsumer(SynchronizedTimeBaseConsumer&& stbc) noexcept
      - move constructor
    * - ~SynchronizedTimeBaseConsumer() noexcept
      - constructor
    * - SynchronizedTimeBaseConsumer& operator=(SynchronizedTimeBaseConsumer&& stbc) & noexcept
      - move assignment operator
    * - Timestamp GetCurrentTime() const noexcept
      - Retrieves the current timestamp value located in the shared timebase

-------
Remarks
-------

- The instance specifier passed to the constructor uniquely identifies the timebase the ``SynchronizedTimeBaseConsumer``
  instance is supposed to work with.
- The ``GetCurrentTime()`` implementation returns an extrapolated timestamp value based on the last timestamp provided by
  the PTP daemon and the age of said timestamp.


********
API List
********

.. toctree::
   :maxdepth: 1

   api_list.rst


*****************
Known Limitations
*****************

.. toctree::
   :maxdepth: 1

   ../delivery_notes/known_limitations.rst


*******************************
Demonstration/Test Applications
*******************************

.. toctree::
   :maxdepth: 2

   ../../ptp-lib-demo/ptp-lib-demo.rst
   ../../e2e-test/e2e-test.rst
