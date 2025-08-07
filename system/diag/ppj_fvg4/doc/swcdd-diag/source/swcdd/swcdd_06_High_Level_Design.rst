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

Diagnostic entry is in main domain which deployed rb-dm with doip-stack. Diagnostic module is deployed in each domain, including mcu domain, main domain. After receiving diag request, rb-dm will process doip and uds message, then will be forward to ap application diag Service (diag Service in main domian) if condition check pass.

Diag Service will process all the diag req firstly. A req could be processed by diag service itself or be forwarded to diag module in other domain via different com path. Diag Service will send resp to rb-dm after collecting resp form main domain or diag module of other domain.

The following is the high-level design of Diagnostics

.. uml:: ../uml/diaghighleveldesign.puml

----------------------------------------
Main Domain Diag Components Introduction
----------------------------------------

.. image:: ../img/maindomaincompents.drawio.png

Diag Service has 5 components:

==========
Dispatcher
==========

Dispatcher component communication between diag module. The Dispatcher component is responsible for sending requests to and collect response of corresponding domains. 
This component could be a platform component and has very little difference depending on different customers.

======
rbDiag
======

In rbDiag component, DiagServer is responsible for receiving UDS requests from rb-dm, and process the did/rid/base diagnostic service. 
rbDiagHandlers is responsible for handling UDS requests which are non customer requirements. For example: Production Test cases. 
Dv Test cases etc. In this module, the implementation is divided by module type such as Camera, power LCM etc. 
This component could be a platform component and very little difference depending on different customers.

========
custDiag
========

CustDiag is responsible for handling UDS requests which are based on customer requirements. 
For example: Calibration, DoIP Update, Versions etc. In this component, the implementation is divided by module type such as Camera, SW/HW Version etc. 
This component could be remarkedly variable between different customers SW.

=======
SecDiag
=======

SecDiag is responsible for handling UDS 27 requests in different sessions.

===========
DiagClients
===========

DiagClientscomponent mainly responsible for interacting with other processes within the main domain, obtaining relevant information and triggering related functions, 
mainly at the interface layer, isolating external dependencies of internal modules. After the interface platform is implemented, this module can be adapted to the platform.

----------------------------------
MCU Domain Components Introduction
----------------------------------

.. image:: ../img/mcudomaincompents.drawio.png

==================
CAN stack
==================

Can Communication Stack:
1.recevie diagnostic request from can.
2.Transmit diagnostic response to can.

==============
Doip stack
==============

DoIP communication stack:

1.Receive diagnostic request from ETH.
2.Transmit diagnostic response to ETH.

=====================================
EINC stack
=====================================

Route diag messages between mcu and SOC

==============================
PDUR
==============================

1.Route diagnostic request from CAN/DoIP/Cdd_Diag_Proxy to DCM
2.Route diagnostic response from DCM to CAN/DoIP/Cdd_Diag_Proxy

======================================
DCM(Diagnostic Communication Manager)
======================================

	
AUTOSAR DCM:

1.Manages diagnostic data flow.

2.session control.

3.Security access state control.

4.Service permission check(Session, Security level, preconditon..).

5.Involve relevant SW to handle the command and return response.

=================================
DEM(Diagnostics Event Manager)
=================================

AUTOSAR DEM:

1.Process and store Diagnostic Trouble Codes

2.API to Set DTC status

3.API to DCM to read out fault information

4.API to DCM to Clear fault information

5.Make use of NvM API to store DTCs

=====
NVM
=====
	
AUTOSAR NvM
Save the diag information to DFlash, data can also be saved after power off.

=================================
diagServiceHandler
=================================

Overall dispatcher of inc diag request/response

1.Implement Cdd_Diag_Proxy:
Receive diagnostic request from SOC then forward to PDUR
Transmit diagnostic response delivered by PDUR.
2.Receive diag request(read/write did/rid) from diag app swc and translate  to inc message, then send by inc wrapper.
3.Process DID/RID service by platform interface.

=================================
diagCubasCallouts
=================================

Diagnostic callback for CUBAS AUTOSAR

==============
diagHandler
==============

	
1.Implement the services that provide the diagnostic data or execute the routine requested.

2.Will be involved by diagServiceHandler

3.Interface with other components to get information or set operation.

==============
diagDLTHandler
==============

Diagnostic DLT log wrapper

.. _swcdd-dynamic-design-high-level-design:

Dynamic Design on High Level
------------------------------

This section describes the dynamic interactions between components or
subsystems.

-------------------------------
Main Domain Diag Dynamic Design
-------------------------------

.. uml:: /uml/maindomainDynamicDesign.puml

------------------------------
Mcu Domain Diag Dynamic Design
------------------------------

.. uml:: /uml/mcudomainDynamicDesign.puml
