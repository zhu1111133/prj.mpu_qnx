.. include:: common_includes.txt

.. _swad-section-architectural-design:

Architectural design
====================

.. Tip::

    Defines the SW structure by converting software characteristics like
    e.g. flexibility, scalability, availability, reliability,
    reusability, security and safety into a structured solution that
    meets the technical and the business expectations. Identifies the
    fundamental subsystems, components and their relationships.

.. _swad-section-analyzed-alternatives:

Analyzed alternatives
---------------------

.. Tip::

    Significant architectural decisions shall be documented in a comprehensible way.
    Different architectural alternatives need to be evaluated before selecting
    the preferred one. Explain the problem, the different solutions and
    their consequences considering

    - Constraints (:ref:`swad-section-constraints`),
    - Requirements and use-cases (:ref:`swad-section-requirements-and-use-cases`),
    - Quality attributes (:ref:`swad-quality-attributes`),
    - Risks (:ref:`swad-architectural-risks`),
    - Evaluation criteria (:ref:`swad-sw-architecture-evaluation-criteria`)

    Notice:
    In preparation of new SW Generations often Decision Templates of
    alternative architectures or Concept Slides are created. If
    available, those documents shall be referenced here. A useful
    decision template is provided here:
    `Ref_decision_template`_.

This Software architecture reuse architecture design from WIN project, and 
work out some architectural alternatives after DDD(Design Decision Document) 
analysis, the detailed output refers to  `Ref_DDDs`_.

.. _swad-definition-of-SW-domains:

Definition of SW domains
------------------------

.. Tip::

    The architecture model is organized by logical SW domains. A SW domain is
    an independent area that generally has its own methods,
    collaboration model, tools, vocabulary and often processes.

.. Tip::

    The logical SW domain architecture defines all large-scale SW pieces to
    construct the project. It is important to know that functionality,
    which is typically deployed to one SW domain, cannot be ported easily
    to another SW domain when the processes, collaboration models, methods
    and tools differ. Therefore, for architecture decisions, like
    functional deployment, also this aspect needs to be taken into
    account. In this section the concrete SW domains used in the project
    are described. The following chapter gives an inside to each SW domain.

Below picture describes the overall software architecture, which is designed 
based on Horizon J6E software baseline. It lists the most important modules with 
different colors meaning the work division between different organizations, and 
the modules are deployed in the domains based on the chosen architecture design 
strategy.

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/203332667/SW_Diagram.png

It is known that the J6E is a chip with two CPU, one is R core and the other is 
A Core, meaning that the software system consists of three domain, MCU 
Domain, Main Domain and Secure Domain.

MCU Domain
~~~~~~~~~~
MCU domain is also called vehicle domain, follows AUTomotive Open System 
Architecure(AUTOSAR), which is responsible for:

 - Secure boot the whole system.
 - Managing the power state of the whole system.
 - Transceiving vehicle information data which comes from CAN/CANFD.
 - Monitoring power on/off and reset of Main Domain.
 - Life cycle management of the system.
 - Monitoring the functional safety fault then taking defensive action.
 - Themal management.
 - system time synchronization.

This architecture document mainly focuses on subsystem and components 
with blue color in the above overview diagram of the software architecture.

Secure Domain
~~~~~~~~~~~~~
Security Domain holds the functionalities concerning security 
leveraging, security support provided by the hardware and is located
on the J6E A core, follows ARM trustZone architecture(secure world + 
non-secure world). This includes basic functionalities like digital 
signature and its verification, encryption and decryption, but also 
higher-level services like secure storage for secret keys or the 
verification of digital certificates for identification of communication 
partners.

According to Bosch's internal rules, the runtime environment for this domain 
has to be based on API definitions done by Global Platform team. SUch an 
environment is a very simple environment. It does not have a scheduler but 
can host trusted applications that are scheduled by another domain using the 
secure. For the Jetour D01 project, this environment for J6E chip is delivered 
by Horizon and called Optee.

The update of this domain has to be embedded into Software update process for 
the whole system.

This architecture document mainly focuses on subsystem and components 
with blue color in the above overview diagram of the software architecture.

Main Domain
~~~~~~~~~~~
This domain is also deployed in A core of the J6M chip, compared to Secure Domain, 
it is non-secure world. The system is started from U-Boot, then boot up the QNX 
which is a time-tested real-time operating system, BSP and related device drivers 
are also deployed based on QNX OS. The sub-Domain called Adaptive AUTOSAR 
provides an running environment for Base-Tech software such as software update, 
Diagnostics, Processes Health Management , etc. The sub-Domain called AOS provides 
the running environment for deploying Midtrim Driver Assistance System applications. 
Here we only focus on the base tech software including BSP, Adaptive AUTOSAR and 
some middleware gateway in AOS world.

This architecture document mainly focuses on subsystem and components 
with blue color in the above overview diagram of the software architecture.

.. _swad-cross-domain-functionality:

Cross domain functionality
--------------------------

.. Tip::

    This section describes or refers to software functions that are not
    covered by a single SW domain and influences multiple subsystems like a
    startup concept.

According to the overall software architecture, below functionalities belong to 
cross-domain functionalities:

 - Overall system software update.
 - All domains log Management.
 - Event Management.
 - Functional safety.
 - Inter node communication.
 - Diagnostics Management.

.. _swad-functional-partitioning:

Functional partitioning
-----------------------

.. Tip::

    Gives an inside to each SW domain described in the last section
    including the subsystems, components and functions deployed to it.

The MCU domain can be divided to HSM, Secure boot, CUBAS OS, CUBAS Service,
MCAL, CDDs, Base Service Layer, RTE and SWC sub-domains. HSM and Secure boot takes 
the responsibility for R core and A core Secure boot, CUBAS OS&Service and DADDY 
RTE provides an AUTOSAR software framework realization, CDDs provides provides 
complex devices drivers for supporting the customer requirements.

The Secure domain is only including the sub-domain called Security Monitor, which 
is almost reusing the Security framework and Bosch extends a trust app for supporting 
customer requirements.

The Main domain can be divided to U-boot, BSP&Driver, Hobot Library&Service, 
Vendor&System Library, Adaptive AUTOSAR, AOS and ASW sub-domains. U-boot 
is for booting the normal QNX operating system, once QNX starts up, it will 
replace U-boot to take A core CPU control authority, and related BSP components 
and drivers complete their initialization. Hobot Library&Service and Vendor&System Library 
are infrasturture software modules provided by Horizon base line. Adaptive AUTOSAR 
provides a software enviromnent for running base tech software processes such as 
Software update, Life Cycle Management, etc. AOS provides a software environment 
for running Midtrim Driver Assistance System applications. ASW means the Midtrim 
Driver Assistance System applications deployed in AOS.

.. _swad-subsystem-and-components:

Subsystem and components
------------------------

.. Tip::

    Describe the major parts of the system. In UML, a sub-system is an
    organization of software. A large component that contains
    subcomponents doing the actual work of the subsystem. In UML, a
    component is a replaceable part of the system. Typically, components
    use a component framework for loading and unloading components,
    component identification, and so on. This section defines the static
    model and layers. It introduces the significant parts of the SW
    architecture, e.g. packages, subsystems and/or essential components.
    Give here a rough overview. Details shall be described in the
    respective SWCDDs.

.. include:: subsystem/timesync.rst
.. include:: subsystem/security_design.rst
.. include:: subsystem/security_overview.rst
.. include:: subsystem/thermal_management.rst
.. include:: subsystem/Diagnostics.rst
.. include:: subsystem/EvM.rst
.. include:: subsystem/persistence.rst
.. include:: subsystem/lifecycle_management.rst
.. include:: subsystem/ethernet.rst
.. include:: subsystem/ethernet_overview.rst
.. include:: subsystem/update.rst
.. include:: subsystem/Calibration.rst
.. include:: subsystem/camera.rst
.. include:: subsystem/netcom.rst
.. include:: subsystem/ParameterGateway.rst

.. _swad-inter-domain-communication:

Inter-domain communication
--------------------------

.. Tip::

    This section describes the way SW domains interact with each other
    including distribution patterns (such as Publish/Subscribe, Broker,
    etc.) and communication protocols. Describe deviations from the
    common communication pattern for special purpose in the respective
    SWCDDs.

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/311510244/Communication_Overview.png

Above picture describes system level communication view, from the low 
communication layer view the inter-domain communication includes: 
ethernet communication and share memory communication based IPC, SPI, PCIe. 

 - Ethernet communication follows the standard ethernet protocol.
 - Share memory communication based IPC mechanism is provided by Horizon software baseline.
 - SPI and PCIe are both standard bus protocol realized by hardware for interaction with peripherals.

From application communication layer view the communication includes: 
inter node communication(INC), Netcom, SomeIP.

A special communication mechanism between Main Domain and Secure Domain is already 
supported when reuse of ARM trustZone security architecture from Horizon software baseline.

INC
~~~

INC is an application layer protocol for R core communicating with A core 
Adaptive AUTOSAR sub-domain applications and quick-start subdomain applications.

For more detail design information, please refer to  SWCDD_MidTrim_EInc_.

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/223349760/INC.png?version=5&api=v2

Above picture describes the overview of INC solution, the INC communication protocol between 
R core and A core is fully reused from WIN project. Below the communication protocol there 
is an INC HAL for hiding low communication layer such as ethernet or share memory communication based IPC.
Aove INC communication protocol, an INC server deployed in A core Adaptive AUTOSAR sub-domain 
for forwarding information to processes in the same domain, an INC Wrapper deployed in R core CDDs 
sub-domain is responsible for interface encapsulattion to support INC in classic AUTOSAR upper layer.

Netcom
~~~~~~

Netcom is an private application layer protocol for R core communicating with A core 
AOS subdomain gateway which provides vehicle data to Midtrim Driver Assistance System applications.

SomeIP
~~~~~~

SomeIP is an IP based, Scalable, Service-Oriented, and Middleware protocol which is 
deployed in application layer of the communication model. It's functionalities include:

 - Data serialization and deserialization.
 - Service Discovery.
 - Service publishing and subscription.
 - Remote procedure call.

SomeIP (refs to SWCDD_MidTrim_SomeIP_) in this system is responsible for Midtrim Driver Assistance System applications 
communicating with other ECU such as ICC. 

.. _inter-process-communication:

Inter-process communication
---------------------------

.. Tip::

    This section describes the way components of a SW domain interact with
    each other including distribution patterns (such as
    Publish/Subscribe, Broker, etc.) and communication protocols.
    Describe deviations from the common communication pattern for
    special purpose in the respective SWCDDs.

Because MCU domain is using classic AUTOSAR architecture, independent process context 
is not supported, so the communication between different tasks is realized 
by function call and shared variables. The task concurrency in multiple R cores is 
supported by spinlock. Also inter-runnable communication mechanism is supported by 
CUBAS architecture.

In Main Domain, below methods is supported for inter-process communication:

 - POSIX inter-process communication mechanism like message queue, semaphore and shared memory.
 - Unix domain socket(UDS).
 - QNX system supported message passing.
 - Adaptive AUTOSAR standard supported aracom.
 - Pipe communication mechanism.
 - Open source IceOrxy which is supported in AOS sub-domain.

.. _swad-safety:

Safety
------

.. Tip::

    This section describes or refers to proper documents (e.g. SWCDD’s)
    how the system is designed with respect to the ISO26262.

.. _swad-security:

Security
--------

.. Tip::

    This section describes or references the security concept(s) to
    ensure security (including cybersecurity) aspects like
    confidentiality, integrity, availability and authenticity via all
    SW domains and functionalities.

.. include:: subsystem/swad_security.rst

.. _swad-computer-resources-target-values:

Computer resources target values
--------------------------------

.. Tip::

    Specify the target values and budget values the SW architecture shall achieve.
    The requirements shall define the major dimensioning characteristics of the
    software that influence the architectural design as well as the target performance
    constraints of the SW architecture.
    This section includes in detail resource requirements for

    - memory,
    - data overhead,
    - timing constraints,
    - side effects to overall system,
    - performance and a reserve (e.g. 30% spare) to cover critical computer resources,
    - other critical and non-critical computer resources

   and the budgeting of the computer resources towards the major SW components or building blocks.
   Additional guidance can be found using the critical computer resource estimation sheet (see `Ref_CCR_template`_).

Available Memory
~~~~~~~~~~~~~~~~~

.. list-table:: 
   :widths: 25 25 45
   :header-rows: 1

   * - MSOC
     - Flash Size
     - RAM Size
   * - J6E
     - Total 64GB, about 55GB is available
     - 12 GB

Estimation Storage and Memory
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. list-table:: DDR Memory
   :widths: 25 25 45
   :header-rows: 1

   * - Sub-Domain
     - Purpose
     - Size
   * - OS kernel + BSP Drivers + infrastucture Modules
     - Horizon baseline
     - 200MB
   * - Adaptive AUTOSAR
     - Execution and shared memory for communication
     - 800MB
   * - Gateways in AOS
     - Execution of Camera Service, SomeIP Gateway, Netcom Gateway
     - 200MB

.. list-table:: Nor-flash Storage
   :widths: 25 45
   :header-rows: 1

   * - Sub-Domain
     - Size
   * - Horizon baseline
     - 12.5MB
   * - MCU
     - 13MB
   * - PBCA_DMC for requirement from factory
     - 256KB
   * - NVM
     - 4096KB
   * - KDS for storing board ID
     - 256KB

.. list-table:: UFS Storage
   :widths: 25 45
   :header-rows: 1

   * - Sub-Domain
     - Size
   * - Horizon baseline
     - 3.6GB
   * - BSW
     - 2GB
   * - ASW + AOS
     - 9GB
   * - sys parameter data
     - 512MB
   * - Ethernet switch firmware
     - 40MB
   * - Persist Data
     - 256MB
   * - OTA Package
     - 13GB
   * - backhaul
     - 3GB
   * - userdata
     - 1GB
   * - calib data
     - 256MB
   * - hpa
     - 5GB
   * - map
     - 12GB
   * - log
     - 3GB


Performance Estimation
~~~~~~~~~~~~~~~~~~~~~~~

.. list-table:: 
   :widths: 25 25 45
   :header-rows: 1

   * - Sub-Domain
     - AVG CPU Load (Percent of one A78AE core)
     - MAX CPU Load (Percent of one A78AE core)
   * - OS kernel + BSP Drivers + infrastucture Modules
     - 50%
     - 70%
   * - Adaptive AUTOSAR
     - 30%
     - 40%
   * - Netcom Gateway + SomeIP Gateway + Camera Service(only data provider part) + Parameter Gateway
     - 64%
     - 80%

