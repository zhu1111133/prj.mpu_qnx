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

.. _swcdd-sw-elements-under-copyright:

EvM collect all Events from soc and mcu , do the debounce and recieve reaction list from MCU every 10ms 
then send to FCT module in ASW.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - process domain
     - handler
     - service management
     - comment
   * - main domain
     - eventHandle
     - receive events
     - main domain process
   * - main domain
     - fidHandle
     - send fid
     - main domain process
   * - mcu domain
     - evmEventHandler
     - receive events
     - mcu domain process
   * - mcu domain
     - evmFidHandler
     - process fid logic
     - mcu domain process
  

.. uml:: ../uml/mcuSideStaticlevel.puml

.. image:: ../img/mcudomainstatic.drawio.png

.. uml:: ../uml/socSideStaticlevel.puml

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

.. _swcdd-detail-analyzed-alternatives:

Analyzed Alternatives
---------------------

.. TIP::

    If different design alternatives or algorithms are evaluated on
    class level (static design) or thread level. Explain the problem,
    the different solutions and their consequences. One of the
    alternatives need to be selected and highlighted as decided.
    Optional section.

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
:ref:`swcdd-dynamic-design-high-level-design` is detailed enough.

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

.. _swcdd-iso-26262-data-and-control-flow:

Mcu Domain
~~~~~~~~~~~

EvM PreInit
^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/evmpreinit.puml

EvM Init
^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/evminit.puml

Events Report from mcu side
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/evmreportfrommcumonitors.puml

Events Report from soc and fusa side
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/eventreportfromsoc.puml

Events List Insert
^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/eventlistinsert.puml

Events Set trigger
^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/eventlistSettrigger.puml

Events list process
^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/eventlistProcess.puml

Events list trigger for setting pass
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/eventlistTriggerforsettingPass.puml

Events list process for setting pass
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/eventlistprocessforsettingpass.puml

Events list deinit and pullback
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/eventlistdeinitandpullback.puml

Itc list cyclic sending
^^^^^^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/itclistcyclicsending.puml

Fid list sending
^^^^^^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/fidlistsending.puml

SOC Domain
~~~~~~~~~~~
EvM is responsible for recieving events reporting from each components and notify the reaction list to ASW FCT module.

Two diff ways for BSW and ASW to report events status

BSW will do the debounce by monitors themselves, call the method setEventStatus to report events status when the events status is changed. 
This use the interface Svi_SocEventData.

  .. code-block:: c++
    :caption: interface for BSW report events
    :linenos:
    
    enum class EventID_type:uint16_t 
    {
      FAULT_FRONT_WIDE_STG = 0U, 
      FAULT_FRONT_WIDE_STB, 
      FAULT_FRONT_WIDE_PMIC_ERROR , 
      FAULT_FRONT_WIDE_SENSOR_ERROR , 
      FAULT_FRONT_WIDE_SERIALIZER_ERROR , 
      FAULT_FRONT_WIDE_IMAGE_UNAVAILABE, 
      FAULT_FRONT_WIDE_VOLTAGE_HIGH, 
      FAULT_FRONT_WIDE_VOLTAGE_LOW 
    };

    enum class EventStatus_type:uint8_t 
    {
      FAULT_STATUS_PASSED, 
      FAULT_STATUS_FAILED, 
      FAULT_STATUS_PREPASSED, 
      FAULT_STATUS_PREFAILED, 
      FAULT_STATUS_MAXVALUE
    };
    
    using OutputsetEventStatus = struct OutputsetEventStatus {
    uint8_t err_code;
    };

    using EventListItem = struct EventListItem {
                         EventID_type EVENT_ID;
                         EventStatus_type EVENT_STATUS;
                       };
    using Vector_EventListItem = ara::core::Vector<EventListItem>;

    ara::core::Future<OutputsetEventStatus> setEventStatus(const EventID_type input0, const EventStatus_type input1);
    void setEventStatusVector(const Vector_EventListItem input0);

ASW will be catogoried by functions, each function defines the eventid in the monitor itself. Each function will report all of the events of itself every 10ms.
This use the interface mwgw_event_interface.

  .. code-block:: c++
    :caption: interface for asw report events
    :linenos:

    enum class EFaultEventId:uint16_t 
    {
      FAULT_PAS_SYSTEM_STATE_ALL, 
      FAULT_PAS_SYSTEM_STATE_FRONT, 
      FAULT_PAS_SYSTEM_STATE_REAR
    };

    enum class EFaultEventStatus:uint8_t 
    {
      FAULT_STATUS_PASSED = 0U, 
      FAULT_STATUS_FAILED, 
      FAULT_STATUS_PREPASSED, 
      FAULT_STATUS_PREFAILED, 
      FAULT_STATUS_INVALID
    };

    struct FaultEventListItem 
    {
      EFaultEventId FAULTEVENT_ID;
      EFaultEventStatus FAULTEVENT_STATUS;
    };
 
    using vector_FaultEventListItem = ara::core::Vector<FaultEventListItem>;

    using Eventdata = ara::com::ProxyEvent<vector_FaultEventListItem>;

    events::Eventdata eventdata{}; 

For reaction list notify , use the interface

  .. code-block:: c++
    :caption: interface for reaction list notify
    :linenos:

    using ReactionIdListItem = struct ReactionIdListItem {
                              ara::core::Vector<uint8_t> REACTION_ID_STATUS;
                              EReactionIdComStatus REACTION_ID_COM_STATUS;
                              EReactionIdEnableCondition REACTION_ID_ENABLE_CONDITON;
                            };
 
    using ReactionIdList_Data = ara::com::SkeletonEvent<ReactionIdListItem>;

    events::ReactionIdList_Data ReactionIdList_Data{}; 

soc report events
^^^^^^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/eventreportinSoc.puml

soc fid distribute
^^^^^^^^^^^^^^^^^^^^^^^^
Sequence diagrams

.. uml:: ../uml/fid_distribute.puml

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


======================= ======================= ======================= ==================================================
Thread                  Process space           Started by              Description incl. concurrency issues
======================= ======================= ======================= ==================================================
\                       \                       \                       \
\                       \                       \                       \
======================= ======================= ======================= ==================================================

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
\                              \
\                              \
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
   * -
     -
     -
     -
     -
     -
     -
     -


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
   * -
     -
     -
     -
     -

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
   * -
     -
     -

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
   * -
     -
     -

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

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    In case of functional safety related functionality, it has to be ensured that an abnormal abort always
    brings the system to a safe state. Please provide a link to the safety concept here.
