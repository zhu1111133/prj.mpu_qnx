5.1 Static Block Diagram
########################

+---------------------------+----------------------------------------------------------------------------+
| Responsible Team          | SW Architecture                                                            |
+---------------------------+----------------------------------------------------------------------------+
| Responsible Name          | Sai Dutt Dundigala                                                         |
+---------------------------+----------------------------------------------------------------------------+
| Stakeholders              | SWARCH team                                                                |
+---------------------------+----------------------------------------------------------------------------+
| Contact (optional)        | NA                                                                         |
+---------------------------+----------------------------------------------------------------------------+
| Version                   | V1.0                                                                       |
+---------------------------+----------------------------------------------------------------------------+
| Date                      | 28.10.2025                                                                 |
+---------------------------+----------------------------------------------------------------------------+
| Decision Maker            | NA                                                                         |
+---------------------------+----------------------------------------------------------------------------+
| Status                    | Approved                                                                   |
+---------------------------+----------------------------------------------------------------------------+



Static Block Diagram
--------------------

.. image:: drawio_designs/staticacrchitectureblockdiagram.drawio.png
    :height: 700px
    :width: 900px

Contained Software Domains and Subdomains
-----------------------------------------

- **BSW APP (Base Software Application) sw domain contains following SW modules**

    - Memstack  : Memory Stack .
    - Comstack  : Communication Stack .
    - Mcal      : Microcontroller Abstraction Layer .
    - CDD       : Complex Device Drivers .
    - TIME&SYNC : contains services as Time Synchronization and Clock&Time base Management.

- **BSW Adaptive Gateway contains following SW modules**

    - DOIP   : Diagnostic Communication Over Internet Protocol (RPU-APU communication).
    - PDM    : Persistent Data Management.
    - SomeIP : Scalable service-Oriented MiddlewarE over IP.
    - SAFETY : contains services as Safe API for Hardware Accelerators.

- **Midleware sw domain contains following subdomains**

    - AOS       : Automotive Operative System
    - Daddy     : Driver Assistance Data Delivery middleware communication framework enables asynchronous and queued communication, supporting systems that require concurrency and parallelism.
    - RTA-VRTE  : Real-Time Applications - Vehicle Runtime Environment is an AUTOSAR-compliant middleware. It provides a standardized execution environment for Adaptive AUTOSAR applications, enabling dynamic deployment, high-performance computing, and service-oriented communication in modern vehicles. RTA-VRTE supports features such as over-the-air updates, safety, and security,

- **OS:** 

	- QNX    :  is a RTOS that provides a microkernel architecture, supporting POSIX APIs, and ensuring high reliability and fault tolerance for safety-critical applications.
	- RTA-OS :  is a hard real time OS optimized for hard performance specially on MCU.

- **HW Abstraction Layers:** 

    - MCAL  :  MCU Abstraction Layer.
    - BSP   :  Board Support Package.

- **Adaptive Autosar:** Adaptive AUTOSAR supports flexible, service-oriented architectures and advanced features such as over-the-air updates, high-bandwidth communication, and complex data processing.


Service Domain::
----------------

.. image:: drawio_designs/Servicedomainblockdiagramv1.drawio.png
    :height: 500px
    :width: 600px

- **Service domain contains following modules**

    - PDM  : contains memeory services as Persistency Data.
    - DIA  : contains UDS services as Diagnostics.
    - EVM  : contains fault services as Event Manager.
	
Customer Domain::
-----------------

.. image:: drawio_designs/Customerdomainblockdiagramv1.drawio.png
    :height: 400px
    :width: 600px
	

- **BSW (Standard AUTOSAR) sw domain contains following subdomains**

    - OV_DIA  : contains customer specific UDS services as Open Varation Diagnostics.
    - OV_EVM  : contains customer specific fault services as Open Varation Event Manager.
    - OV_PDM  : contains customer specific memeory services as Open Varation Persistency Data.

Absraction Domain::
-------------------

.. image:: drawio_designs/Abstractiondomainblockdiagramv1.drawio.png
    :height: 300px
    :width: 400px
	


