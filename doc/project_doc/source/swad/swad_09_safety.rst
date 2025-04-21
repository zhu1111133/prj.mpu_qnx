.. include:: common_includes.txt

.. _swad-safety-architectural-design:

Safety
====================

.. Tip::

    Defines the safety by converting software characteristics like
    e.g. flexibility, scalability, availability, reliability,
    reusability, security and safety into a structured solution that
    meets the technical and the business expectations. Identifies the
    fundamental subsystems, components and their relationships.

.. Tip::

    TODO

Monitoring
------------------

SW supervision
~~~~~~~~~~~~~~~~~~~

 (1) Alive supervision
 (2) deadline supervision
 (3) logical supervision
 (4) Process integrity check

Peripherals Monitoring
~~~~~~~~~~~~~~~~~~~~~~~

Image chain
**************

POC PMIC
^^^^^^^^^^^^^^^

Deserilizer 
^^^^^^^^^^^^^^^

Camera Head
^^^^^^^^^^^^^^^

Communication
^^^^^^^^^^^^^^^



Power Supplier
*****************

Thermal
*****************

DDR
*****************

eMMC/UFS
*****************

NOR Flash
*****************

Time Sync
***************

A-Core IP
~~~~~~~~~~~~~~~~~~~~~~~

**J6 Safety Platform**

- Concept

The J6X chip provides high-performance computing capabilities based on the Journey 6X architecture and can be used to build advanced driver assistance systems (ADAS) applications that require powerful heterogeneous computing performance to achieve competitive system safety solutions in specific ODDs (such as highways, urban highways, and some urban roads).

The goal of the Safetylib software is to achieve the safety requirements described in the J6X safety manual, mainly including the safety requirements in the J6X SOC safety concept.


By integrating a rich and functional safety-compliant deep learning engine, general-purpose computing processor, image signal processor, dedicated hardware accelerator (for computer vision), graphics processing unit and real-time processor, the J6X device can support various processing of ADAS data streams, including perception, positioning, decision-making, planning, control and 3D rendering for human-machine interface (HMI), and driver monitoring system (DMS). The highly integrated architecture enables scalability and low cost for advanced automotive platforms. J6X integrates a new generation of BPU Nash (Brain Processing Unit) AI engine. In addition to improving the performance of mainstream convolutional neural networks, the BPU Nash architecture is also optimized for advanced transformer neural networks to achieve higher perception and fusion performance. The integrated Arm® Cortex® -A78 CPU core and enhanced DSP provide powerful general-purpose computing capabilities. The new generation of high-performance CPE (Camera Processing Engine) enhances image processing capabilities and achieves high resolution, high image quality and low processing latency. The integrated Arm® Mali-G78AE GPU core provides dynamic 3D rendering for ADAS-related HMIs, such as 3D surround view, and can also be used as a general-purpose computing resource. In addition, the device integrates an ASIL-D MCU with rich dedicated resources, including real-time computing, on-chip SRAM, peripherals, and IOs for the deployment of real-time and safety-related applications such as decision making, control, and safety monitoring.


.. image:: safety/safety_mechanism.png


The usage assumptions described in the J6X safety manual. The chip's FUSA errors are divided into two categories, critical faults and non-critical faults. All J6X SOC IP FUSA errors can be configured by software as CF errors or NCF errors in FCHM. A-FCHM is used to collect and process Acore's NCF errors, and R-FCHM is used to collect and process MCU's NCF errors, Acore's CF errors, and MCU's CF errors. For FCHM configured as CF errors, regardless of Main Domain or MCU Domain, the FCHM FUSA error signal is directly reported to the R-FCHM on the J6X built-in MCU side, and the MCU Domain performs error processing and. For NCF errors in the MCU domain, the FUSA error will also be reported to the FCHM of the domain subsystem on the MCU Domain, and then reported to the R-FCHM, and finally an Rcore interrupt will be generated, and the IP STL module in the MCU safetylib will perform corresponding interrupt processing and error reporting. The external PMIC can monitor the software and hardware CF errors on the built-in MCU through the error indication pin and the external watchdog cycle feeding method.

- J6X FuSa L3SS

The usage assumptions described in the J6X safety manual. The chip's FUSA errors are divided into two categories, critical faults and non-critical faults. All J6X SOC IP FUSA errors can be configured by software as CF errors or NCF errors in FCHM. A-FCHM is used to collect and process Acore's NCF errors, and R-FCHM is used to collect and process MCU's NCF errors, Acore's CF errors, and MCU's CF errors. For FCHM configured as CF errors, regardless of Main Domain or MCU Domain, the FCHM FUSA error signal is directly reported to the R-FCHM on the J6X built-in MCU side, and the MCU Domain performs error processing and. For NCF errors in the MCU domain, the FUSA error will also be reported to the FCHM of the domain subsystem on the MCU Domain, and then reported to the R-FCHM, and finally an Rcore interrupt will be generated, and the IP STL module in the MCU safetylib will perform corresponding interrupt processing and error reporting. The external PMIC can monitor the software and hardware CF errors on the built-in MCU through the error indication pin and the external watchdog cycle feeding method.

.. image:: safety/FuSa_L3SS.png

L1SS monitoring: responsible for fault detection and diagnosis in Linux OS kernel and user states. It consists of two parts: a fault diagnosis service running in user state and a fault diagnosis driver running in kernel state;

L2SS monitoring: running on the MCU safety island with built-in Lockstep, responsible for the overall status monitoring and diagnosis of the main domain Linux OS; responsible for fatal hardware fault detection and error recovery of the entire SoC, as well as summarizing all software and hardware diagnostic errors on the SoC, and supporting voltage and temperature monitoring;

L3SS monitoring: supports recovery of fatal errors by restarting the SoC, and supports external watchdogs to monitor the software running status on the built-in MCU safety island;


Monitoring Scope
*****************
Below J6 IP provide the HW monitoring, deliver the fault event to R-Core to handle.

**Internal Clock**

**Thermal**

**DMA**

**BPU**

**DDRCTL**

**GPU**

**ISP**

**MMU**

**MIPI**

**PVT**

**eMMC**

**VDSP**

**RTC**

R-Core IP
~~~~~~~~~~~~~~~~~~~~~~~

Freedom from Interference
-------------------------------

**SW unit deployment**

**Memory**
 (1) SMMU & MMU
 (2) MPU
 (3) Stack
 (4) Heap
 (5) Share memory
 (6) DMA
 (7) Task context

**Schedule prority**

Comunication & Data Protection
---------------------------------

CAN E2E
~~~~~~~~~~~~~~~~~~~~~~~

Eth E2E
~~~~~~~~~~~~~~~~~~~~~~~

Communication between A-Core and R-Core
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Peripheral E2E
~~~~~~~~~~~~~~~~~~~~~~~

Critical Data Storage
~~~~~~~~~~~~~~~~~~~~~~~


BIST
---------

A-Core BIST
~~~~~~~~~~~~~~

R-Core BIST
~~~~~~~~~~~~~~

Peripheral BIST
~~~~~~~~~~~~~~~~~


Fault event & error handle
---------------------------

J6x FuSa diagnostic framework
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/239581416/3-2-1-FuSaDiagnoseSWFrame.jpg

The J6X FuSa fault diagnosis driver module is a functional safety executor, which cooperates with the functional safety hardware to ensure the functional safety goals of the J6X SOC. The J6X FuSa software mainly includes: Acore functional safety software, MCU functional safety software and IP Safety Testlib Lib (hereinafter referred to as STL). Their descriptions are as follows:

(1) Acore functional safety software: as the functional safety hub of Acore, it implements the Acore functional safety framework function;

(2) MCU domain functional safety software: as the safety island of the J6X SOC;

(3) IP STL: as the software execution unit of the FuSa function of the IP module.

MCU SafetyLib
~~~~~~~~~~~~~~

**Overview**

MCU SafetyLib is the functional safety center of J6X. Together with Acore FuSa software, it realizes the functional safety goals of the entire J6X SOC. MCU SafetyLib mainly consists of the following parts:
(1) StlFreamwork: StlFreamwork is the core component of MCU SafetyLib. Together with FCHM driver and StlLib, it realizes the MCU domain FCHM error detection, collection and processing functions;
(2) MCU FCHM driver;
(3) MCU StlLib: FuSa specific error execution unit;
(4) Monitor: mainly includes Acore-MCU heartbeat module, collects Acore sent Event and other functions;
(5) Middleware Layer: provides customized function framework according to customer needs;

.. image:: safety/MCU_SafetyLib_Architecture.png


Acore FuSa
~~~~~~~~~~~~~~

**Overview**

Acore functional safety software is the functional safety core of Acore. It cooperates with IP STL to achieve Acore functional safety goals. Acore functional safety software mainly consists of the following five parts:
(1) Diagnostic driver: cooperates with IP STL to implement the IP FuSa function of the driver layer;
(2) STL service: user layer STL service program cooperates with user layer IP STL to implement FuSa function;
(3) AFCHM driver: composed of A_FCHM and L2_FCHM drivers, it is the J6X Acore hardware IP FuSa error signal collection module;
(4) Acore heartbeat driver: Acore-MCU heartbeat module, used to monitor the stability of Acore software system;
(5) IP STL: IP Safety Testlib Lib, the execution unit of IP FuSa software function.

.. image:: safety/3-4-1-AcoreFuSa.jpg

Reaction for Fail-Indicate
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Reaction for Fail-Silent
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Reaction for Latent Fault
~~~~~~~~~~~~~~~~~~~~~~~~~~~~

ARR
--------

QNX
~~~~~~~~

Linux
~~~~~~~~

Processing
------------

.. tip:: 

    TOD