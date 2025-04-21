.. include:: common_includes.txt

.. _swcdd-high-level-design:

High Level Design
=================

.. _swcdd-static-software-architecture-and-deployment-to-SW-domains:

Static Software Architecture and Deployment to SW Domains
---------------------------------------------------------

.. TIP::

    The dependencies are also needed for architecture topics like system
    startup or runtime optimization. Generic (reusable) and project
    specific parts shall be separated. Additionally to the diagram(s),
    each named SW module or component shall be described with its clear
    responsibility. Together with the detailed design in later chapters,
    it is the aim, that the reader gets the needed knowledge to
    understand which kind of requirements will be implemented in which
    SW part.

This section defines in accordance to the predefined level either

(a) the component model and layers of a **subsystem** including
deployment to the functional SW domains of the generic SW architecture and
introduces the significant parts of the design model and shows the
dependencies on other subsystems and system parts or

(b) a single **component** and their relationships and interdependencies
with other components to satisfy the requirements.

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262


    :red:`Note:` (addressing
    ISO 26262:2018-6:7.4.1 to 7.4.4,
    ISO 26262:2018-6:7.4.6,
    ISO 26262:2018-6:7.4.8 to 7.4.9,
    ISO 26262:2018-6:7.4.12 to 7.4.14)

    For subsystems or components that comprise safety-related (ASIL critical) parts, it is
    mandatory to ensure that the component design is compliant to the rules defined in the
    SW design checklist (<<Ref_SW_design_checklist>>). This shall be checked in the reviews
    of this document that will be performed.

    :red:`Note:` addressing
    ISO 26262:2018-6:7.4.5 a

    For subsystems or components that comprise safety-related (ASIL critical) parts it is
    mandatory to document:

    * SW structure including its hierarchical levels
    * Data types and their characteristics: *<link>* (insert link to a file that describes all data types
      used in the SW component / project)
    * Global variables (name, purpose, range)
    * Constraints including the scope of the architecture and external dependencies

INC Architecture Overview
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. image:: /img/comp_eincserver_highlevel.drawio.png
   :alt: INC Overview
   :align: center
   :width: 9.0in

[ISO 26262] Reused pre-existing SW architectural elements
---------------------------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262:2018-6:7.4.7)

    The subsystem may include reused pre-existing SW architectural elements that are used without modification
    to meet assigned safety requirements. These elements shall be listed here with required information.
    If one of these SW architectural elements was not developed according to the ISO 26262 it must have been qualified.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - Name of pre-existing SW element
       |br| (+ link to documentation)
     - ASIL
     - Reuse with or without modification?
     - Argumentation for reuse
       |br| (+ link to SW Qualification Report if the SW element
       |br| was not developed according to the ISO 26262)
   * - None
     - None
     - None
     - None

.. _swcdd-iso-26262-configuration-and-calibration-data:

[ISO 26262] Configuration and calibration data
----------------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262:2018-6 Annex C)

    *This section has to be filled for safety-relevant
    subsystems or components that handle safety-relevant configuration or calibration data.*

.. TIP::
    Configuration data is used during the build process; calibration data is applied as
    SW parameter values after the build process

For configuration and calibration data of the subsystem the following information shall be provided:

- Description of the data (incl. is it configuration or calibration data, allocated ASIL-which is the highest ASIL
  of all SW elements using this data)
- Intent and usage \– what is the purpose of the data; for what is it used; how is it used
- Valid ranges (incl. scaling and units)
- Location where the data is stored
- how it is determined if values are corrupt, how checks shall be performed
- interdependencies (within the configuration data set itself as well as with other SW elements using the same
  configuration data)


**Configuration Template Of Inc_protocol**

.. code-block:: json

   {
       "UserName": "INC",
       "INC_TYPE" : "UDP",
       "MASTER_SOC": {
           "IP": "10.43.0.28",
           "AsyncPort": 34505,
           "SyncPort": 34507
       },
       "MASTER_MCU": {
           "IP": "10.43.0.147",
           "AsyncPort": 34506,
           "SyncPort": 34508
       }
   }


.. list-table:: Configuration Of Inc_protocol
   :widths: 15 60
   :header-rows: 1

   * - Configuration
     - Description
   * - UserName
     - User name of inc_protocol so, It is the user's unique identifier. 
     
       Inc_protocol will use it to generate sem and shared memory (Used to monitor the communication status of the INC.)

       /dev/shm/${UserName}_monitor_sem and /dev/shm/${UserName}_monitor_shm
       
       **value range** : ^[A-Za-z]{1,10}$
   * - INC_TYPE
     - The configuration properties corresponding to different transmission types are also different. 
      
       **value range** : UDP
   * - MASTER_SOC
     - SOC Node's transceiver config, when INC_TYPE is UDP, need configuration IP/AsyncPort/SyncPort
   * - MASTER_MCU
     - MCU Node's transceiver config, when INC_TYPE is UDP, need configuration IP/AsyncPort/SyncPort
   * - IP
     - IPV4 address
      
       **value range** : *10.43.0.28*
   * - AsyncPort
     - Port number used for transmitting asynchronous messages
      
       **value range** : 10000~51999

       einc_server *34501 ~ 34504*   AVM *34505 ~ 34508*    DVR *34509 ~ 34512*
   * - SyncPort
     - Port number used for transmitting synchronous messages
      
       **value range** : 10000~51999

       einc_server *34501 ~ 34504*   AVM *34505 ~ 34508*    DVR *34509 ~ 34512*

.. _swcdd-analyzed-alternatives:

Analyzed alternatives
---------------------

.. TIP::

    Different design alternatives need to be evaluated before selecting
    the preferred one. Explain the problem, the different solutions and
    their consequences. If the alternatives are evaluated and the final
    architecture is selected in meetings, a reference to the meeting
    minutes/documentation and short description is enough.
    The evaluation criteria to be considered are defined in SWAD Chapter 3
    "Software architecture evaluation criteria" (`Ref_swad_template`_)

    Notice:
    In preparation of new SW Generations often Decision Templates of
    alternative architectures or Concept Slides are created. If
    available, those documents shall be referenced here. A useful
    decision template is provided here:
    `Ref_decision_template`_.

In this section different design alternatives are provided.

Design A : Ethernet
Advantages: Lower cost, no dependence on special hardware platforms, good portability.

Design B : IPC(J6X Inter-Process Communication)
Advantages: Faster transmission speed.


**Design Decision Document**
`DDD - INC between A core and R core <https://inside-docupedia.bosch.com/confluence2/display/XCJ6EHW/DDD+-+INC+between+A+core+and+R+core>`_

.. _swcdd-iso-26262-freedom-from-interference:

[ISO 26262] Freedom from Interference
-------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` addressing

    - ISO 26262:2018-6:7.4.9a to c
    - ISO 26262:2018-6:7.4.11

For subsystems or components that comprise safety-related (ASIL critical) parts it is mandatory
to describe in this section how SW partitioning is ensured. The following aspects must be analyzed and proven
in this section:

- One SW partition cannot change code or data of another software partition nor command non-shared resources of other SW partitions
- Shared resources are used in a way that freedom from interference is ensured
  Examples: values stored twice in memory \– one data instance inverted \-> checked against each other; program flow check; there are none or very restricted interfaces from QM to ASIL e.g. monitoring QM results
- Part of the SW that implements the SW partitioning is developed in compliance to the highest ASIL level of the SW requirements assigned to the subsystem
- Sufficient amount of execution time is reserved for safety-related functions; interrupt and scheduling policy for functional safety

For subsystems or components that comprise safety-related (ASIL critical) parts and have SW Safety Requirements which ask
for freedom from interference, it is mandatory to perform a Dependent Failure Analysis
(see :ref:`swcdd-iso-26262-performing-a-sw-safety-analysis-a-dependent-failure-analysis`).

.. _swcdd-provided-interfaces-user-handbook:

Provided Interfaces / User Handbook
-----------------------------------

.. TIP::

    This section shall include a reference to an external interface
    description and user handbook, which describes all provided
    interfaces of the SW module, the semantic and how to configure and
    integrate it. It should include ideally links to IDL-, or header
    files or documents generated from them. The interface description
    describes what other developers need to know to correctly use this
    SW (e.g. the building block), its functions or services. The
    handbook describes how to integrate the SW and how to configure it
    for projects.

    This includes for interfaces:

    -  data types,

    -  message catalogues,

    -  functional interfaces.

    As described in :ref:`swcdd-purpose-of-this-document`, the
    architecture process is iterative. In early phases rough
    descriptions are normal to be finalized with concrete definition in
    IDL/header files in later phases.

    It also includes for integration purposes:

    -  which configuration options are available

    -  what is the reference configuration

    -  how configuration can be done

    -  information required for the integration into an image (e.g.
       dependencies to other building blocks / packages)

    -  information how successful integration can be tested / reference
       to according SW integration tests.


Interfaces of Einc_Server
~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: hadl

  import AUTOSAR.StdTypes.uint8_t
  import AUTOSAR.StdTypes.uint32_t
  import AUTOSAR.StdTypes.int32_t
  import AUTOSAR.StdTypes.stringpackage RB.EincInterfacePackage
  {
    typedef vector_uint8_t of vector<uint8_t>

    struct IncData {
      origin of uint8_t
      channel of string
      msg_status of int32_t
      msg_id of uint8_t
      msg_data of vector_uint8_t
    }
    
    struct IncStatus {
      inc_status of int32_t
    }
    
    struct IncStatusMasterMcuInd {
      status of int32_t
    }
    
    struct IncStatusSlaveMcuInd {
      status of int32_t
    }
    
    struct CyclicMsgTimeoutInd {
      origin_node_id of uint8_t
      msg_id of uint8_t
    }
    
    interface EincInterface namespace com.bosch.wave3.einc {
      event EventIncData of IncData
      event EventIncStatus of IncStatus
      event EventIncStatusMasterMcuInd of IncStatusMasterMcuInd
      event EventIncStatusSlaveMcuInd of IncStatusSlaveMcuInd
      event EventCyclicMsgTimeoutInd of CyclicMsgTimeoutInd
      method MethodSendIncDataAsync (in dest of uint8_t, in channel of string, in msg_id of uint8_t, in msg_data of vector_uint8_t)
      method MethodSendIncDataSync (in dest of uint8_t, in channel of string, in msg_id of uint8_t, in msg_data of vector_uint8_t, out res of int32_t)
    }
  }


Interfaces of Inc_Protocol
~~~~~~~~~~~~~~~~~~~~~~~~~~
**inc_logger**

.. code-block:: c++

   enum class LogLevel : uint8_t
   {
       LDebug = 0,
       LInfo,
       LWarn,
       LError
   };

   class inc_logger
   {   public:
       virtual ~inc_logger() {}
       // The implementation of this interface must support multi-threaded calls.
       virtual void logout(LogLevel level, std::string logstr) = 0;
   };

**inc_protocol**

.. code-block:: c++

    // Synchronous/Asynchronous : Synchronous
    // Useage                   : Get instance of inc_protocol
    inc_protocol::getInstance(); 
    // Param : config_file_path : in  ： the paht of config file
    // Param : inc_logger       : out :  used to record inc_protocol log
    // Param : receiver         : out :  used to receive data from other INC node. If use default value,  Data will be print to logger.
    // Useage                   : Parse config file and set up communication env.
    int32_t init(std::string& config_file_path, std::shared_ptr<inc_logger> logger, std::shared_ptr<inc_receiver> receiver = nullptr);
 
    // Synchronous/Asynchronous : Synchronous
    // Useage                   : Stop send and receive message, exit all thread, Release the occupied resources.
    void deinit();
 
    // Synchronous/Asynchronous : Synchronous
    // Param : node_id          : in ： The ID of Inc Node, define in config/inc_config.h
    // Param : ch_id            : in ： The ID of Inc channel, define in config/inc_config.h
    // Param : data_buffer      : in :  Data that needs to be sent
    // Param : data_size        : in :  size of data_buffer
    // Useage                   : Send data to mcu, but mcu will not send an ACK back
    int32_t sendAsync(uint8_t node_id, uint8_t ch_id, const void* data_buffer, uint32_t data_size);


    // Synchronous/Asynchronous : Synchronous
    // Param : node_id          : in ： The ID of Inc Node, define in config/inc_config.h
    // Param : ch_id            : in ： The ID of Inc channel, define in config/inc_config.h
    // Param : data_buffer      : in :  Data that needs to be sent
    // Param : data_size        : in :  size of data_buffer
    // Useage                   : Send data to mcu, mcu will send an ACK back
    int32_t sendSync(uint8_t node_id, uint8_t ch_id, const void* data_buffer, uint32_t data_size);

    // Synchronous/Asynchronous : Synchronous
    // Param : node_id          : in ： The ID of Inc Node, define in config/inc_config.h
    // Param : ch_id            : in ： The ID of Inc channel, define in config/inc_config.h
    // Param : trans_direction  : in :  UP: False : MCU -> SOC       Down : True : SOC->MCU
    // Param : data_size        : in :  size of data_buffer
    // Param : sync_status      : in :  Synchronous/Asynchronous
    // Param : fault            : in :  some fault define in error/error_code.h
    // Useage                   : Send data to mcu, mcu will send an ACK back
    void faultInject(uint8_t node_id, uint8_t ch_id, bool trans_direction, bool sync_status, int32_t fault);

**inc_receiver**

.. code-block:: cpp

  // @brief definition of EINC external error used to inform others
  const int32_t INC_EXT_ERR_NONE                =  0;
  const int32_t INC_EXT_ERR_E2E_COUNTER         = -1;
  const int32_t INC_EXT_ERR_E2E_CRC             = -2;
  const int32_t INC_EXT_ERR_LINK                = -3;
  const int32_t INC_EXT_ERR_TRX                 = -4;
  const int32_t INC_EXT_ERR_SYSTEM              = -5;

  class inc_receiver
  {
  public:
  // Useage                   : Constructor of inc_receiver
  inc_receiver();
  // Useage                   : Destructor of inc_receiver
  ~inc_receiver();

  // Synchronous/Asynchronous : Synchronous
  // Param : node_id          : in :  The ID of Inc Node, define in config/inc_config.h
  // Param : ch_id            : in ： The ID of Inc channel, define in config/inc_config.h
  // Param : data_status      : in ： data_status indicates whether the received data contains any errors.
  //         value range      : INC_EXT_ERR_NONE/INC_EXT_ERR_E2E_COUNTER/INC_EXT_ERR_E2E_CRC/INC_EXT_ERR_LINK/INC_EXT_ERR_TRX/INC_EXT_ERR_SYSTEM
  // Param : data_buffer      : in :  Data that needs to be sent
  // Param : data_size        : in :  size of data_buffer
  // Useage                   : Inc_protocl will call this function to recevie data from other INC node
  virtual void onReceive(uint8_t node_id, uint8_t ch_id, int32_t data_status, const void* data_buffer, uint32_t data_size);
  };

**error_code**

error code is defined in *error/error_code.h*

**configuration**

:ref:`swcdd-iso-26262-configuration-and-calibration-data`

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262:2018-6:7.4.5 a)

    For subsystems that comprise safety-related (ASIL critical) parts it is mandatory to provide interface descriptions for internal and external interfaces of the SW and SW components. The linked interface descriptions must include the distinction between input and output, data types, data size and data range.

    - Link(s) to external interfaces of the SW component; description file(s): *<link>*
    - Link(s) to external interfaces of the embedded SW; description file(s): *<link>*


.. _swcdd-dynamic-design-on-high-level:

Dynamic Design on High Level
----------------------------

.. TIP::

    The behavior within the subsystem is described in section
    :ref:`swcdd-dynamic-design-on-detail-level` if needed. The author can
    decide if it is sensible to split the dynamics into a high level and
    detailed design, or if one of both chapters can be removed. Sequence
    charts, state charts and activity diagrams are useful to explain
    these dynamics. The charts of the high level and detailed design
    together shall cover all use cases described in chapter
    :ref:`swcdd-use-cases` including standard, error and critical
    behavior. Explain or reference Design Patterns if used and already
    known in concept phase.

This section describes the dynamic interactions between components or
subsystems.

