.. include:: common_includes.txt

.. _swad-section-introduction:

Introduction
============

.. _swad-purpose:

Purpose
-------

The Software Architecture Document provides a comprehensive overview
of the architecture of the software system and its individual
components. It communicates the architectural software design to all
project team member and stakeholder. It shows how the SW system is
broken into parts to satisfy the software requirements. It forms the
base for further analysis and design activities and documents the
results. The SW architecture is a set of strategic design decisions
that affect the structure, behavior and functionality of the SW
system.
The SWAD enables the reader to map software requirements to a SW
subsystem. The design of a SW subsystem is defined in a SW Concept and
Design Description referred by the SWAD.

.. _swad-scope:

Scope
-----

.. Tip::

    This section identifies the scope of the SW system to be designed or
    modified. The reader shall be able to decide here whether this is
    the document he is looking for.

.. _swad-list-of-terms:

List of terms and abbreviations
-------------------------------
.. list-table::
   :widths: 20 40
   :header-rows: 1

   * - Term
     - Description
   * - AD
     - Automated Driving
   * - ADAM
     - Activity Decentralized Activation Management
   * - ADTF
     - Automotive Data and Time triggered Framework
   * - AHB
     - Advanced High-performance Bus
   * - AOS
     - Automotive Operation System
   * - APB
     - Advanced Peripheral Bus
   * - API
     - Application Programming Interface
   * - ARA
     - AUTOSAR Runtime for Adaptive applications
   * - ASIL
     - Autonomous Safety Integrity Level
   * - AUTOSAR
     - Automotive Open System Architecture
   * - AXI
     - Advanced eXtensible Interface
   * - ara::sm
     - AUTOSAR Adaptive state management
   * - ara::tsync
     - AUTOSAR Adaptive time sync
   * - ara::phm
     - AUTOSAR Adaptive platform health management
   * - ara::com
     - AUTOSAR Adaptive communication	
   * - ara::exec
     - AUTOSAR Adaptive execution management
   * - ara::per
     - AUTOSAR Adaptive persistency
   * - ara::diag
     - AUTOSAR Adaptive diagnostics
   * - ara::log
     - AUTOSAR Adaptive log and trace
   * - ara::iam
     - AUTOSAR Adaptive identify and access management
   * - ara::crypto
     - AUTOSAR Adaptive cryptography
   * - ara::ucm
     - AUTOSAR Adaptive update and config management
   * - ara::nm
     - AUTOSAR Adaptive network management
   * - CAN
     - Controller Area Network
   * - CARMA
     - Car Middleware Api
   * - CMM
     - Clock Monitor Module
   * - CMU
     - Clock Management Unit
   * - CUBAS
     - Common UBK BAsic Software. A BOSCH solution for AUTOSAR Classic Platform, provided by XC-ECO
   * - CUDA
     - Compute Unified Device Architecture
   * - CS
     - Chip Select
   * - DADDY
     - Driver Assistance Data DeliverY
   * - DCM
     - Diagnostic Communication Manager
   * - DDS
     - Data Distribution Service
   * - DEM
     - Diagnostic Event Manager
   * - DiagService
     - A-core: Diagnostic service
   * - DiagServiceHandler
     - R-core: receive diagnostic message from A-core
   * - DiagAppHdlr
     - R-core: Diagnostic module
   * - DLC
     - Data Length Code (part of CAN message describes the SDU length).
   * - DMA
     - Direct Memory Access
   * - DOIP
     - Diagnostics Over Internet Protocol
   * - DoL
     - Deterministic open Loop
   * - DRaIN
     - Data Record and Ingest
   * - E2E
     - End to End
   * - EADM
     - Enterprise Automotive Data Management
   * - EAP
     - Early Access Program
   * - EB
     - Externally buffered channels. Buffers containing data to transfer are outside the SPI Handler/Driver.
   * - EC
     - Ethernet Controller
   * - ECU
     - Electric Control Unit
   * - EDR
     - Event data record
   * - EINC
     - Ethernet Internal Node Communication
   * - Esme
     - Execution and State Management
   * - Eth
     - Ethernet
   * - EthIf
     - Ethernet Interface
   * - EthTrcv
     - Ethernet Transceiver
   * - EvM
     - Event Management
   * - FCHM
     - HR module: collecting hardware error
   * - FDM
     - Functional Decision Maker
   * - FDTI
     - Fault Detection Time Interval
   * - FHTI
     - Fault Handling Time Interval
   * - FIM
     - Function Inhibition Manager
   * - FRTI
     - Fault Reaction Time Interval
   * - FSM
     - Functional State Machine
   * - FTTI
     - Fault Tolerant Time Interval
   * - Fusa
     - Function safety
   * - GETK
     - Giga Emulations-Tast-Kopf
   * - GPS
     - Global Positioning System
   * - gPTP
     - precision time protocol, extension of PTP Protocol
   * - GPT
     - General Purpose Timer
   * - HAD
     - Highly Automated Driving
   * - HMI
     - Human Machine Interface
   * - HSM
     - Hardware Security Module
   * - IB
     - IB Internally buffered channels. Buffers containing data to transfer are inside the SPI Handler/Driver.
   * - ID
     - Identifier
   * - INC
     - Internal Node Communication
   * - IPC
     - Inter Process Communication
   * - ISP
     - Image Signal Processing
   * - JTV
     - Joined Test Version
   * - LSB
     - Least Significant Bit
   * - L-PDU
     - Data Link Layer Protocol Data Unit. Consists of Identifier, Data Length and Data (SDU)
   * - L-SDU
     - Data Link Layer Service Data Unit. Data that is transported inside the L-PDU
   * - MCAL
     - Microcontroller Abstraction Layer
   * - MCU
     - Microcontroller Unit
   * - MCMT-CNN
     - Multi-Camera Multi-Task Convolution Neural Network
   * - MII
     - Media Independent Interface (standardized Interface provided by Ethernet controllers to access Ethernet transceivers)
   * - MISO
     - Master Input Slave Output
   * - MOSI
     - Master Output Slave Input
   * - MMU
     - Memory Management Unit
   * - MSB
     - Most Significant Bit
   * - MTA
     - Measurement Adapter
   * - MWALA
     - Middleware abstract layer
   * - NIC
     - Network Interface Card
   * - NMEA
     - National Marine Electronics Association
   * - NRCS
     - Near Range Camera System
   * - NTP
     - Network Time Protocol
   * - OMG
     - Object Management Group
   * - OSD
     - Open Source Desktop
   * - PD
     - Process Detector
   * - PDA
     - Permanent Data Access
   * - PDM
     - Persistent Data Management
   * - PduR
     - PDU Router
   * - PHC
     - PTP hardware clock
   * - PMIC
     - Power Management Integrated Circuit
   * - PMU
     - Power Management Unit
   * - POSH
     - Posix Shared memory inter-process communication
   * - POSIX
     - Portable Operating System Interface
   * - PPS
     - Pulse Per Second
   * - PTP
     - precision time protocol
   * - PVT
     - Process Voltage Temperature
   * - QoS
     - Quality of Service
   * - RAM
     - Random Access Memory
   * - RECAPP
     - Recompute Environment for Carma based APPlications
   * - ROS
     - Robot Operating System
   * - ROUDI
     - Routing and Discovery
   * - RTC
     - Real Time Clock
   * - SEooC
     - Safety Element out of Context
   * - SOA
     - Service Oriented Architecture
   * - SOME/IP
     - Scalable service-Oriented MiddlewareE over IP
   * - SoC
     - System on Chip
   * - SPI
     - Serial Peripheral Interface
   * - SVS
     - Surround View System
   * - SW
     - SoftWare
   * - SWAD
     - SoftWare Architecture Document
   * - SWCDD
     - SoftWare Concept and Design Description
   * - SW domain
     - Please refer to the EPL glossary `Ref_epl_glossary`_ for a detailed definition.
   * - SW-PSQAP
     - SoftWare Project Specific Quality Assurance Plan
   * - TCP
     - Transmission Control Protocol
   * - TS
     - Temperature Sensor
   * - UART
     - Universal Asynchronous Receiver/Transmitter
   * - UDP
     - User Datagram Protocol
   * - USS
     - Ultra-Sonic Sensor
   * - VFC
     - Vision Foundation Classes
   * - VGETK
     - Virtual Giga Emulations-Tast-Kopf
   * - VM
     - Voltage Monitor
   * - VRTE
     - Vehicle Runtime Environment
   * - WDG
     - Watchdog Driver
   * - YAAA
     - YAml As Architecture
   * - YAAAC
     - YAml As Architecture Code Generator
   * - YAAA-VIS
     - YAml As Architecture - Visualization

.. _swad-annotations:

Annotations
-----------

+----------------+-----------------------------------------------------------+
| Annotation     | Description                                               |
+================+===========================================================+
| @ASSUMPTION    | This annotation at the beginning of a sentence, paragraph |
|                | or statement marks the following description as something |
|                | that the author assumed as true, although it is not (yet) |
|                | proven.                                                   |
+----------------+-----------------------------------------------------------+
| @PRELIMINARY   | This annotation at the beginning of a sentence, paragraph |
|                | or statement marks the following description as something |
|                | that is true at time of writing, but might change in the  |
|                | (near) future or still need clarification.                |
+----------------+-----------------------------------------------------------+
| @TODO          | This annotation at the beginning of a sentence, paragraph |
|                | or statement marks something that needs to be described.  |
|                | Used by the author to mark open topics.                   |
+----------------+-----------------------------------------------------------+

*Table: Annotations used in this document*

.. Tip::

    For functional safety related parts none of the annotations is
    allowed at time of release. Please, ensure to clarify all system
    behavior before request release of the SWAD.

.. _swad-explanation-of-functionalities:

Explanation of "Functionalities"
--------------------------------

.. Tip::

    Usually the SW architecture is structured in certain
    functionalities. Typical elements of this structuring are Driver,
    Vehicle, Housekeeping, Comfort, Connectivity, Security and Consumer
    functionalities. The terms to name the structures that are used must
    be explained beforehand.
