#####################
Product Documentation
#####################

************
Introduction
************

The Secure Onboard Communication (SecOC) feature is embedded into the Adaptive Communication Management.
The behavioral aspects of the SecOC protocol are specified in the PRS_SecOcProtocolSpecification.
One major goal is to achieve interoperability with the AUTOSAR Classic Platform
SecOC functionality. This is especially applicable to the usage of UDP multicast messages
(where SecOC is currently the only protocol supported) and secured signalbased
communication with AUTOSAR Classic Platfrom through the signal-based network
binding.

The SecOC secure channel may provide authenticity and integrity.

.. image:: Image/SecOCEmbeddedInCom.png
  :width: 400

In order to achieve interoperability with the AUTOSAR Classic Platform the SecOC
should be applied identically also in Adaptive Communication Management. The authentication
information comprises of an Authenticator (e.g. Message Authentication
Code) and optionally a Freshness Value.

The SOME/IP Message Header divided into two parts: Part
I containing the Message ID and the Length and Part II containing Request ID, Protocol
Version, Interface Version, Message Type and Return Code.

.. image:: Image/SOMEIPHeaderStructure.png
  :width: 400

In PayloadCoveredBySecocSomeIP Iamge the handling of the SOME/IP payload, the SecOC part, and the SOME/IP
Message Header are illustrated. This setup is defined by the AUTOSAR Classic platform.
In order to achieve interoperability the Communication Management shall implement
an identical behavior. It is essential that the Part I of the SOME/IP Message
header is NOT covered by the SecOC calculation.

.. image:: Image/PayloadCoveredBySecocSomeIP.png
  :width: 400

To keep the interoperability with the AUTOSAR Classic Platfrom and provide the optional
Freshhness Value Management functionality the Adaptive Communication Management
will rely on a pluggable Freshness Value Management Library.

.. image:: Image/FVMPluggableLibrary.png
  :width: 400


***********
Interaction
***********


********
Features
********

.. uml:: ../../docs/architecture/swcomp_overview.puml
	
.. uml:: ../../docs/architecture/class_diagram.plantuml

.. uml:: ../../docs/architecture/secoc_sequence.plantuml

********
API List
********

Refer to “8 API specification” of AUTOSAR Spec R20-11.
   
*****************************
Configuration and Integration
*****************************

.. uml:: ../../docs/architecture/binary_dependencies.puml

===========
FVM Library
===========

By default, SecOC is built with a dummy implementation of a FVM. This dummy shall only be used for development purpose and must be replaced by a functional implementation for any real project.

In order to integrate a custom FVM library, the following steps are necessary:

- Provide a FVM implementation. Base shall be a file ``fvm/FVMImpl.hpp`` containing a class ``FVMImpl``, mirroring the AUTOSAR FVM class (see ``include/ara/com/secoc/fvm.h``).
- Sources of the FMV implementation shall be part of the repository.
- Configure CMake to build a library based on your FVM implementation
- Make sure, that your FVM CMake target has set the ``INTERFACE_INCLUDE_DIRECTORIES`` properties correctly to include all required header file locations.
- Disable the option ``USE_DUMMY_FVM_LIB``
- Populate the ``FVM_LIBRARIES`` CMake variable with your FVM CMake targets.

=============
SecOC logging
=============

SecOC lib generates log messages using the ara-log APIs.
SecOC logs must are visible under the Application ID of the client application. Under this Application ID, shared lib context ID (``"SECO"``) will show up

.. image:: Image/AraLogMessageExample.png
  :width: 400


*****************
Known Limitations
*****************
**Known Limitations**: :doc:`KnownLimitations`

******
HowTos
******
 
*************
Miscellaneous
*************
===========================
ara::log integration design
===========================

.. uml:: Uml/interaction.puml
   :caption: Figure: SecOC Logger Interaction Diagram

``logging_dlt`` is an object library containing a wrapper for ``ara::log::Logger`` objects which are provided by the ara-log libraries. 
The Logging Framework is configured using the AUTOSAR Authoring tools. (refer to the product documentation of ``log-framework-if`` conan package for more information about configuration of the log framework)

.. image:: Image/LoggingFrameworkCfg.png
  :width: 400

These are the configuration parameters of the logging sink: 

.. image:: Image/DltSinkConfiguration.png
  :width: 400

SecOCLogger calls CreateLogger to register ``SECO``, as the context ID to be Used by SecOC library.

CreateLogger:

There are 2 CreateLogger functions with signatures slightly varying compared to SWS specification.

Logger& CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription) noexcept;
  - Uses the default log level from the configuration (ARXML/flatcfg) if the configuration exists or it will set the log level to ``kWarn``.

Logger& CreateLogger(ara::core::StringView ctxId, ara::core::StringView ctxDescription, LogLevel ctxDefLogLevel) noexcept;
  - Will ignore the configuration and set the given log level.

For SecOC we want the arxml configured parameter to always take priority. So we don't hardcode the LogLevel.
Therefore, the first version of the CreateLogger function will be used, which relies on the configuration for the log level.

By modifying the log level in the configuration, messages of lower severity level will be filtered out.

.. image:: Image/AraLogFilterMessagesExample.png
  :width: 400


********
Glossary
********
