.. include:: common_includes.txt

.. _swcdd-detailed-design:

Detailed Design
===============

.. TIP::

    Decisions taken in the development phase shall be documented too.
    Either as an update within this document, or in case of minor
    decision directly within the code to guideline the maintainers of
    the source code.

    Notes: This whole chapter can be skipped in the concept phase of the
    SW module or subsystem and described in a later revision of the
    document. Object models (attributes and set of operations) can be
    helpful, as well as class level state charts and pseudo code where
    applicable. Explain or reference Design Patterns if used.

This section contains details to a level needed that all important
architectural decisions are taken and the development can be started.
Within these given boundaries, the developer is free to make own
decisions.

.. _swcdd-static-design-on-detail-level:

Static Design on Detail Level
-----------------------------

.. TIP::

    This section can be used to show a more detailed static design.
    Optional section, but needed when Section
    :ref:`swcdd-static-software-architecture-and-deployment-to-SW-domains` in
    the high level design chapter is not detailed enough.

.. NOTE::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.5 a)

*For subsystems it is mandatory to document:*

-  *the significant parts of the design model and*

-  *the dependencies between the components as part of the subsystem*

Inc_Protocol Detail Design
~~~~~~~~~~~~~~~~~~~~~~~~~~~

Component Dependency Diagram
^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. figure:: /img/Inc_protocol_detail_design.drawio.png
  :align: center
  :name: Component Dependency Diagram

  **Component Dependency Diagram**


Class Diagram
^^^^^^^^^^^^^

.. figure:: /img/Inc_protocol_class_diagram.drawio.png
  :align: center
  :name: Class Diagram of Inc_protocol

  **Class Diagram**

INC Frame
^^^^^^^^^

.. figure:: /img/Inc_protocol_frame_format.drawio.png
  :align: center
  :name: Inc protocol frame format

  ***Frame format**

E2E Head
""""""""
(1) E2E profile 4 is used as E2E head in the front position of an INC frame.

(2) E2E length indicates the length of the whole INC frame, including itself.

(3) E2E Counter is used for count INC frame in sequence.

(4) Data ID is filled with 0xaa55aa55 in asynchronous transmission, and with 0xbb55bb55 in synchronous transmission.

INC Head
""""""""

Frame Type
**********

.. list-table:: INC Frame Type
   :widths: 10 30 30 30 30 40
   :header-rows: 1
   :align: left

   * - Type ID
     - Type Name
     - TFN
     - SFN
     - Sign
     - payload
   * - 0x01
     - Handshake
     - 1
     - 0
     - 0
     - 7 bytes version information with type char
  
       payload 0~3: EINC

       payload 4: V

       payload 5:  main version
       
       payload 6: sub version

       ex, ''E''I''N''C''V''1''0'

       Existing version : V10
   * - 0x02
     - Heartbeat
     - 1
     - 0
     - 0
     - 4 bytes payload of Heartbeat counter with value from 0 ~ (2 ^32 - 1) , high byte first.

       1st heartbeat has counter value 0.

       If counter value = 2^32, reset it to 0.
   * - 0x04
     - Single-frame Data
     - 1
     - 0
     - 0
     - 1 <= paylaod <= 1400
   * - 0x05
     - Multi-frame Data
     - 2 or 3
     - 1 or 2 or 3
     - 0 - 255
     - 1 <= paylaod <= 1400
   * - 0x06
     - Ack
     - 1
     - 0
     - 0
     - Length = 3 bytes

       payload 0: high byte of the E2E counter in the received Single frame

       payload 1: low byte of the E2E counter in the received Single frame

       payload 2: check result of the received Single frame，0 - OK， 1 - NOK

INC Channel
***********

* CHAN_ID_INVALID      = 0x00;
* CHAN_ID_SYSTEM_STATE = 0x01;
* CHAN_ID_VEHICLE_DATA = 0x02;
* CHAN_ID_VEHICLE_SET  = 0x03;
* CHAN_ID_MCU_LOG      = 0x04;
* CHAN_ID_DIAGNOSTIC   = 0x05;
* CHAN_ID_FM           = 0x06;
* CHAN_ID_SW_UPDATE    = 0x07;
* CHAN_ID_SAFETY       = 0x08;
* CHAN_ID_LIFE_CYCLE   = 0x09;
* CHAN_ID_THERMAL      = 0x0a;
* CHAN_ID_SYSTEM_INFO  = 0x0b;
* CHAN_ID_CAMERA_CTRL  = 0x0c;
* CHAN_ID_TIMING_SYNC  = 0x0d;
* CHAN_ID_FCT          = 0x22;
* CHAN_ID_MAP_LOC      = 0x23;
* CHAN_ID_PARKING_SIT  = 0x24;
* CHAN_ID_PLANNING     = 0x25;
* CHAN_ID_SHADOW       = 0x26;
* CHAN_ID_LIPER        = 0x27;
* CHAN_ID_RADAR        = 0x28;
* CHAN_ID_AVM          = 0x29;
* CHAN_ID_DADDY        = 0x2A;
* CHAN_ID_CAN          = 0x2B;
* CHAN_ID_PDC          = 0x30;
* CHAN_ID_LOOPBACK_TEST= 0x51;
* CHAN_ID_INC_INTERNAL = 0x52;

INC Multi-frame Fields
**********************

The fields Totoal Frame Num, Sub Frame Num and Sign are called multi-frame fields.

For an INC single-frame, these 3 fields shall be filled in 0.

For and INC multi-frame, these 3 fields shall be meaningful.

Mulit-frame is only supported by asynchronous transmission mode.

INC communication supports up to 3 sub-frames in a multi-frame, with each sub-frames having a payload up to 1400 bytes.

Restricted by the designed transmission capacity, it is just supported that maximum 4K bytes data can be carried  by an INC multi-frame.

INC Paylaod
***********
Userdata is filled in this Payload field, which length is from 1 to 1400 bytes.


INC Protocol Configuration File
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

:ref:`swcdd-iso-26262-configuration-and-calibration-data`

.. _swcdd-sw-elements-under-copyright:

SW elements under copyright
~~~~~~~~~~~~~~~~~~~~~~~~~~~

*This section shall be used to list SW elements that are proprietary and
affected by IP regulations or copyright issues that forbid or restrict
the reuse in other BOSCH projects.*

*In case this chapter is not applicable because all SW elements are
re-useable without IP regulations or copyright, a proper comment shall
be added here.*

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - SW element
     - IP Owner
       |br| (e.g. customer name, BOSCH, ...)
     - IP regulation / License information
     - Reuse in other BOSCH projects allowed?
       |br| other restrictions for reuse at BOSCH?
   * - Inc_Protocol
     - BOSCH
     - all rights belong to BOSCH
     - reuse in other BOSCH projects allowed


.. _swcdd-used-open-source-sw:

Used Open Source Software (OSS) components
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

*This section shall contain **a link to the SW BOM of the SW subsystem /
component**.*

.. TIP::

    The SW BOM contains all used OSS components of the SW subsystem /
    component. For details please refer to the Vulnerability and
    Incident Management (part of the Security Engineering process; see
    `Ref_vulnerability_incident_process`_).

*For OSS components, which have not been in the Whitelist, **links to
exported PDF approval requests** from CompAOSS (see
`Ref_CompAOSS`_) must be added here (these shall include the
evaluation of alternatives).*

.. TIP::

    OSS components, that are used,

    a) must either be part of the XC-CP Whitelist
    (`Ref_CompAOSS`_) in CompAOSS or

    b) be evaluated and approved via CompAOSS (see OSS process:
    `Ref_OSS_process`_).

===================== ==============================
OSS components        version
===================== ==============================
openssl               1.1.1w
===================== ==============================

.. _swcdd-detail-analyzed-alternatives:

Analyzed Alternatives
---------------------

.. TIP::

    If different design alternatives or algorithms are evaluated on
    class level (static design) or thread level. Explain the problem,
    the different solutions and their consequences. One of the
    alternatives need to be selected and highlighted as decided.
    Optional section.

.. _swcdd-mechanisms-and-algorithms:

Mechanisms and Algorithms
-------------------------

.. TIP::

    Optional section to describe general mechanisms, algorithms or
    similar of the subsystem.

.. _swcdd-iso-26262-mechanisms-for-error-detection:

[ISO 26262] Mechanisms for Error Detection
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.12 [incl. Note 2])

    Error detection mechanisms should be chosen according to the ASIL of the subsystem
    and the case of application. Safety-related parts must have been identified or
    confirmed in a previously performed Safety Analysis (see
    <<iso-26262-performing-a-sw-safety-analysis-a-dependent-failure-analysis>>)
    on software architectural level.

    ISO 26262 proposes a variety of alternative error handling mechanisms:

    - Range checks of input and output data (mandatory for all ASILs)
    - Plausibility check (mandatory for ASIL D, but could be necessary also for lower ASILs depending on the safety concept)
      \– e.g. using a reference model of the desired behavior, assertion checks, or comparing signals from different sources;
      often used to meet requirements for diagnostic coverage of random HW faults
    - Detection of data errors \– e.g. detecting codes and multiple data storage
    - External monitoring facility (state of the art from ASIL B) \– e.g. an ASIC or other software element performing watchdog function
    - Temporal monitoring of program execution
    - Diverse redundancy in the software design
    - Access violation control mechanisms (in HW or SW) for granting or denying access to safety-related shared resources

.. image:: /img/act_error_handling.drawio.png

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.10)

    The SW Safety Analysis (see <<iso-26262-performing-a-sw-safety-analysis-a-dependent-failure-analysis>>)
    has identified needs for safety mechanisms regarding error detection \– these mechanisms
    defined due to this analysis are summarized in this subsection.

.. _swcdd-iso-26262-mechanisms-for-error-handling:

[ISO 26262] Mechanisms for Error Handling
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.12 [incl. Note 3])

    Error handling is only needed if the system has to remain active even with a safety-critical fault or if error handling is needed
    to reach the safe state. If error handling is not needed this subsection can be omitted.

    In case error handling is needed this subsection shall contain the description which error handling mechanisms are used for the
    identified ASIL critical / safety-related parts of the subsystem in the SW architecture and why these mechanisms where chosen.
    ISO 26262 proposes a variety of alternative error handling mechanisms:

    - Deactivation to achieve and maintain a safe state
    - Static recovery mechanism \– e.g. recovery blocks, backward recovery, forward recovery and recovery through repetition
    - Graceful degradation \– e.g. prioritizing functions to minimize the adverse effects of potential failures on functional safety
    - Homogeneous redundancy in the SW design to control effects of transient or random HW faults (e.g. temporal redundant execution of SW)
    - diverse redundancy in the SW design \– i.e. dissimilar software in each parallel path (purpose: prevention or control of systematic faults)
    - Correcting codes for data
    - Access permission management (in HW or SW) for granting or denying access to safety-related shared resources

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.10)

    Error handling mechanisms should be chosen according to the applied ASIL and the case of application. Safety-related parts must
    have been identified or confirmed in a previously performed Safety Analysis (see
    <<iso-26262-performing-a-sw-safety-analysis-a-dependent-failure-analysis>>) on software architectural level.

.. image:: /img/act_handle_safety_issue.drawio.png

.. image:: /img/act_report_safety_error_detailed.drawio.png

.. _swcdd-dynamic-design-on-detail-level:

Dynamic Design on Detail Level
------------------------------

.. TIP::

    Sequence charts, state charts and activity diagrams are useful to
    explain these dynamics. The charts of the high level and detailed
    design together shall cover all use cases described in chapter
    :ref:`swcdd-use-cases` including standard, error and critical
    behavior. Explain or reference Design Patterns if used.

This section describes the dynamic interactions on detail level. This
chapter can be skipped if the description in
:ref:`swcdd-dynamic-design-on-high-level` is detailed enough.


Initialization Sequence Diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. uml:: /uml/seq_detail_init.puml


Send Async Data Sequence Diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. uml:: /uml/seq_detail_send_async_data.puml


Send Sync Data Sequence Diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. uml:: /uml/seq_detail_send_sync_data.puml


Recv Sync Data Sequence Diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. uml:: /uml/seq_detail_recv_sync_data.puml


Recv Async Data Sequence Diagram
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. uml:: /uml/seq_detail_recv_async_data.puml

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.5b)

    For subsystems or components that comprise ASIL critical / safety-related parts it is mandatory to document:

    - Functional chain of events and behavior
    - Logical sequence of data processing
    - Temporal constraints

    Different operating states (e.g. power-up, shut-down, normal operation …) shall be considered to determine the
    respective dynamic behavior (e.g. tasks, time slices and interrupts). Communication relationships and the corresponding
    allocation to system HW (e.g. CPU and communication channels) shall be specified.


.. _swcdd-secure-update-dynamic-design-on-detail-level:


[ISO 26262] Data and Control Flow
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.5b)

    For subsystems or components that comprise ASIL critical / safety-related parts it is mandatory to document additionally:

    - The control flow and concurrency of processes
    - The data flow through interfaces and global variables (classify I/O, frequency of data, trigger by which event)

.. _swcdd-concurrency-threading-model:

Concurrency / Threading Model
-----------------------------

.. TIP::

    A single threaded model also needs to be documented since there are
    specific techniques (e.g. message queues) that are typically
    implemented to achieve a pseudo-concurrency for single-threaded
    implementations. For multi-threaded scenarios, any concurrency
    issues must be identified and addressed – including any software or
    hardware interrupts that may have direct influence.

This section describes the threading model for the SW components. In
addition, a distinction is shown which threads are started within the
current process space and which processes are started separately (e.g.
via fork, spawn), if any.


================================= ======================= ======================= =============================================================
Thread                            Process space           Started by              Description incl. concurrency issues
================================= ======================= ======================= =============================================================
RbLogControl                      Log Out                 1(main thread)          Support concurrency
UDP_Recv_ASYNC                    Receive ASync data      1(main thread)          Does not support concurrency
UDP_Recv_SYNC                     Receive Sync data       1(main thread)          Does not support concurrency
loopHeartbeat                     Heartbeat handle        1(main thread)          Send/Recevie Heartbeat
EincTask::taskLoop                Offer ara::com service  1(main thread)          Offer ara::com service and broadcast channel status
ara_com_conn_thread_channel_0     ara::com                EincTask::taskLoop      vrte ara::com communication
.                                 .                       .                       .
.                                 .                       .                       .
.                                 .                       .                       .
Recv timeout monitor thread async multi-frame recevie     UDP_Recv_ASYNC          Monitor the validity of receiving multiple packets of data
Recv timeout monitor thread sync  multi-frame recevie     UDP_Recv_SYNC           Monitor the validity of receiving multiple packets of data
================================= ======================= ======================= =============================================================

.. _swcdd-data-model-view:

Data Model View
---------------

This section describes the used storage mechanism (e.g. SQLite DB,
datapool, …) as well as the concrete files incl. path used by the SW
components. It also describes how data integrity is secured and data can
be set back to factory defaults.

.. _swcdd-storage-mechanism:

Storage Mechanism
~~~~~~~~~~~~~~~~~

This section describes the persistence mechanisms used by the subsystem
incl. the error handling (e.g. incompatible data found).

.. TIP::

    If an already available framework is used (e.g. SQLite DB, datapool,
    …), add a reference and short description to prevent redundant
    documentations. The following table is sufficient if standard
    mechanisms are used. If proprietary mechanisms are implemented, the
    table needs to be replaced by a detailed description. Proprietary
    mechanisms shall only be used, if standard mechanisms cannot be
    used, in which case, the background reason has to be described here.

============================= =================================================
SW Component                  Used Storage Mechanism
============================= =================================================
inc_protocol                  file (/opt/app/lib/libinc.so)
inc_protocol_example          file (/opt/app/inc/bin/inc_so_examlpe)
inc_protocol_example_cfg_file file (/opt/app/inc/bin/inc_config.json)
Exe_EincServer                file (/opt/app/einc/bin/Exe_EincServer)
Einc_Config_file              file (/opt/app/einc/etc/inc_cfg/einc_config.json)
Vrte file of EincServer       file (/opt/app/einc/etc/ecu-cfg/*)
============================= =================================================

.. _swcdd-migration-of-data-structures-error-handling:

Migration of Data Structures / Error Handling
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. Tip::

    If a std. storage mechanism is used, add reference to prevent
    redundancy.

When a system is started data structures may be incompatible due to a
file system corruption (bit flips) or structure change (SW update). How
this expected behavior is handled by the storage mechanism is described
here.

.. _swcdd-set-to-delivery-state:

Set to Delivery State
^^^^^^^^^^^^^^^^^^^^^

.. TIP::

    If a standard mechanism is used (e.g. diagLib), add a reference and
    short description to prevent redundant documentations.

While production test several amounts of data will be written. At the
end of production, a “Set to delivery” function is called. This section
describes how the subsystem, or SW component get the trigger of “set to
delivery” and which data will be reset.

.. _swcdd-data-list:

Data List
~~~~~~~~~

Persistent data that is in ownership of the subsystem is listed here.
Some hints how the table below can be filled:

-  **Short description** contains a brief description.
-  **Used persistence mechanism** is a reference to the respective entry
   in section :ref:`swcdd-storage-mechanism`.
-  **Max size** could be a static value or a formula if it is dependent
   on other values defined in the requirements. The **Max size** is a
   prediction at design time and shall be measured after implementation
   to check the correctness (see section
   :ref:`swcdd-computer-resources-critical-and-non-critical`).
-  **When read and written** defines if the data is written on every
   change or e.g. only while shut down, etc.
-  **Default value** explains which values are written during creation
   or Set to Delivery state.
-  **File system rights** are the minimum needed access rights (e.g. for
   concurrent usage).
-  **Deletion while SW update** describes the behavior, when a SW Update
   is executed (e.g. file is deleted during update or not; if not, data
   needs to be converted by owner at next startup if needed).

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - Location in flash
     - Short description
     - Used persistence mechanism
       |br| (see :ref:`swcdd-storage-mechanism`)
     - Max Size
     - When read and written?
     - Default value
     - File system rights
     - Deletion while SW update?
       |br| [yes/no]
   * - /opt/app/inc/bin/inc_so_examlpe
     - An example of dynamic library encapsulating the INC protocol
     - file
     - 186560 Bytes
     - Read : None
       |br|Write : None
     - Md5sum : 431acb14628e6d81b1d19a226bd3a6a0
     - -rwxr-xr-x
     - no
   * - /opt/app/lib/libinc.so
     - A dynamic library encapsulating the INC protocol
     - file
     - 7255888 Bytes
     - Read : Exe_EincServer start and Some fast-launch applications during startup(AVM/PDC)
     - Md5sum : 3b6292ca175d2bf846b7fbd310745bcb
     - -rw-r--r--
     - no
   * - /opt/app/inc/bin/inc_config.json
     - Config file of inc_so_examlpe
     - file
     - 257 Bytes
     - Read : inc_so_examlpe start
     - Md5sum : 899fd166d63eeae8e310d6fd05573bfe
     - -rw-r--r--
     - no
   * - /opt/app/einc/bin/Exe_EincServer
     - Bin of Einc_server
     - file
     - 8431816 Bytes
     - Read : Exe_EincServer start
     - Md5sum : 7d8b6b44116b5c41cd6d28fb338a4eac
     - -rw-r--r--
     - no
   * - /opt/app/einc/etc/inc_cfg/einc_config.json
     - Config file of Exe_EincServer
     - file
     - 257 Bytes
     - Read : Exe_EincServer start
     - Md5sum : 899fd166d63eeae8e310d6fd05573bfe
     - -rw-r--r--
     - no



.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.13b)

    For safety-related parts, the upper estimation of storage space is mandatory and shall be documented in this
    section. Examples of storage space estimations are the measurement of the subsystem program size and
    non-volatile data.

.. _swcdd-configuration:

Configuration
~~~~~~~~~~~~~

.. TIP::

    If an external documentation is available then add a reference to it
    here. “Configuration Mechanism” describes the used mechanism like
    KDS, runtime detection, registry, build configuration, etc…). If no
    central mechanism like KDS is used, also the location of the
    configuration file shall be mentioned.

This section describes

-  the **configurable features/functions** of the SW components
-  and explains the standard **configuration mechanism** used
-  and the concrete values for configuring the variant.
-  In column **Key/Value range** the key (e.g. address of KDS value) and the possible values are documented.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - Configurable feature/functions
     - Configuration mechanism
     - Key / Value range
     - Concrete location
       |br| (Flash, KDS, <file>, …)
   * -
     -
     -
     -

:ref:`swcdd-iso-26262-configuration-and-calibration-data` 

.. _swcdd-computer-resources-critical-and-non-critical:

Computer Resources (critical and non-critical)
----------------------------------------------

.. TIP::

    In this section is a summary of computer resources needs, e.g. Flash (size, data
    throughput and write frequency) and RAM of the subsystem listed.
    It shall refer to the target values and budgeting specified by the SWAD chapter 5 "Computer resources target values"
    and show that the resources are in boundary to the requirements specified in the SWAD.
    If relevant also performance needs and non-critical resources can be mentioned.
    Note:

    -  RAM estimation shall include beside heap and stack also files
       stored in TMP-FS (RAM-Disc).

    For complex subsystems with significant CCR needs, details shall be
    analyzed and documented with help of the separate CCR analysis
    template and referenced here. The CCR template shall be reviewed by
    the SW-PArc. A template can be found here (optional):
    `Ref_CCR_template`_.

This section describes the prediction of the computer resources needs, Flash and RAM of
the Subsystem (table content to be adapted to the resources specified in SWAD chapter 5 "Computer resources target values").

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - SW component
     - CPU
       |br| [% of one ARM 9 core]
     - Flash
       |br| (see Data List)
     - Max RAM
       |br| [MB]
     - GPU Memory
       |br| [MB]
   * - Exe_EincServer
     - 13.9
     - 8431816 Bytes
     - ? (To test)
     - 0

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.13c)

    For safety-related parts, in addition, the upper estimation of communication
    resources is mandatory, e.g. bandwidth of communication channels.

.. _swcdd-iso-26262-time-consideration-for-reaching-safe-states:

[ISO 26262] Time Consideration for Reaching Safe States
-------------------------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262-6:2018:7.4.13a)

    For safety-related parts, the upper estimation (worst case timing) of the execution times shall be
    documented in this section to decide if safe states are reached by the subsystem in case of failures
    within the fault-tolerant time. Especially execution times concerning critical use cases /
    safety mechanisms must be captured to estimate if e.g. error detection and handling are sufficiently
    performant.

.. _swcdd-install-view:

Install View
------------

.. TIP::

    Files which are created during runtime shall not be mentioned in
    this chapter.

This section describes where the files (executables, libraries, data) of
the SW component are stored in the flash file system or at other
locations.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - File
     - Directory
     - Description
   * - libinc.so
     - /opt/app/lib/
     - A dynamic library encapsulating the INC protocol
   * - inc_so_examlpe
     - /opt/app/inc/bin/
     - An example of dynamic library encapsulating the INC protocol
   * - inc_config.json
     - /opt/app/inc/bin/
     - Config file of inc_so_examlpe
   * - Exe_EincServer
     - /opt/app/einc/bin/
     - A service that provides inter-chip communication
   * - einc_config.json
     - /opt/app/einc/etc/inc_cfg/
     - Config file of Exe_EincServer


.. _swcdd-security-user-and-groups:

Security User and Groups
------------------------

All needed users and groups to implement the Multi-User-Security-Concept
are listed here.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - Process
     - User
     - Needed groups
   * - ?
     - ?
     - ?

.. _swcdd-abnormal-abort-handling:

Abnormal abort handling
-----------------------

.. TIP::

    Describe the use cases and conditions for which calling an abort is
    intended and the last resort. Aborts shall not be used in ‘normal’
    cases where a proper exception handling can be implemented. Do not
    call an abort in case an unexpected value is received and e.g. not
    caught in any switch case path (but default path). Such exits are
    often used during development, but shall never get released and
    shall be limited to debug mode. In release mode a proper error
    handling shall be implemented to react according to the use case in
    progress. Only in case no proper error handling is possible like
    missing resources, communication channels etc. an explicit abort is
    allowed, but an descriptive entry to the error memory is mandatory
    in such cases. Developer shall not make use of an abort mechanism
    except for the conditions described here. Further guidelines can be
    found at `Ref_wiki_abnormal_abort_handling`_.

Required conditions to terminate the process/program abnormally. Usually
caused by std::abort (or std::terminate) in case of an unexpected system
behavior which can’t be handled properly. Also throwing exceptions that
are never caught by intention causes an abnormal abort and shall be
described in this paragraph.

.. image:: /img/act_abnormal_abort_handling.drawio.png

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    In case of functional safety related functionality, it has to be ensured that an abnormal abort always
    brings the system to a safe state. Please provide a link to the safety concept here.
