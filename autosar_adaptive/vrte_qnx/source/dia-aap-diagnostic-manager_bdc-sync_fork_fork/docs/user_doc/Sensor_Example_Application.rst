..
   @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

.. _diagnostic_sensor_example_application:

Diagnostic Sensor Example Application
=====================================

Purpose
-------

This application is provided to the user to get an introduction on how to develop Diagnostic Applications.
The application is named "SensorApp" and provides implementation of some diagnostic interfaces using the ara::diag C++ APIs.

Development Workflow
--------------------

A diagnostic application typically comprises of the following:

* Application Manifest files
   * Diagnostic PortInterface definition and instantiation
   * Execution Manifest

* C++ code where the APIs are implemented
* Application build infrastructure files, such as:
   * CMakeLists.txt
   * conanfile.txt

  This depends solely on the build infrastructure being used in the project.

Application Manifest files
^^^^^^^^^^^^^^^^^^^^^^^^^^

* Diagnostic Port definition:
  The application developer creates a description of the AdaptiveApplicationSwComponentTypes contained (instantiated) in the executable. This description contains the interfaces required and provided by the components. The easiest way to do this is to write the description into an ``.hadl`` file using the Harmony Application Design Language (HADL).

  In our example we instantiated DataIdentifier interfaces (``DiagnosticDataIdentifierInterface`` and ``DiagnosticDataIdentifierGenericInterface ``) and a Monitor interface (``DiagnosticMonitorInterface``) in the ``SensorApp.hadl`` file and created a component called ``CpuLoad``.

     .. literalinclude:: ../../example/SensorApp/arxml/SensorApp.hadl
      :encoding: utf-8

* Execution Manifest:
  It consists of an executable definition and a process referring the executable.

  The application developer creates an executable which describes the executable binary (in our case the "SensorApp") and the ProcessDesign which describes to the integrator how to start a process for that binary (in our case the "SensorApp_PD") and link it to the executable that was created just before.

  An arxml file is created as soon as the hadl file is saved in the Adaptive Studio. This file is used to generate the C++ APIs using the ``vrte_fs`` tool. These APIs are in turn implemented by the application as explained in the next section.

C++ code where the APIs are implemented
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

AUTOSAR specifies different C++ APIs according to the Diagnostic Interface. See chapter :ref:`sect:diag_api_list`.

In this example we create a class ``CpuLoadComponent`` which implements DataIdentifiers to read the current CPU load and threshold (read and write) and a Monitor to periodically check that the CPU load does not exceed the threshold.

Based on the interface definition provided in ``SensorApp.hadl``, the tool (vrte_fs) generates a class ``DataIdentifier_CpuLoad`` containing a pure virtual function ``Read`` which is implemented by the application developer.
On the contrary, the tool does not generate any class for the interfaces ``DataIdentifier_CpuLoadThreshold`` and ``Monitor_CpuLoad``, since they are generic interfaces and their C++ implementation is provided in the ara::diag library headers and it is directly implemented by the developer.

Here is an overview of the implemented classes.

   .. doxygennamespace:: bosch::vrte::dia::example::sensorapp
       :project: VRTE
       :members:

   * A note on ``InstanceSpecifier``: We explain below, how an instance specifier is derived from the arxml model.

     The ``InstanceSpecifier`` specifies a ``PortPrototype`` of a diagnostic interface, in this case ``DataIdentifier_CpuLoad`` interface for  ``DiagnosticDataIdentifierInterface``.

     A ``PortPrototype`` is declared in the component description (``pCpuLoad``) of ``AdaptiveApplicationSwComponentType``. This ``AdaptiveApplicationSwComponentType`` is referred by the ``RootSwComponentPrototype`` which is aggregated by the ``Executable``.
     The complete ``InstanceSpecifier`` is built by concatenating the path from the ``Executable`` till the ``PortPrototype``.

     In this case, the shortName of ``Executable`` is "SensorExecutable".

     The shortName of ``RootSwComponentPrototype`` is "RootSwComponent_Sensor".

     The ``PortPrototype`` is "pCpuLoad".

     Therefore the complete ``InstanceSpecifier`` is:

     **"SensorExecutable/RootSwComponent_Sensor/pCpuLoad" for the ``DataIdentifier_CpuLoad``.**

     The ``InstanceSpecifier`` for a provided (or required) interface is known during application development phase through the executable and component definition.
     During integration, the integrator does a mapping of the ``PortPrototypes`` using the applicable ``DiagnosticSwMapping``. Refer :ref:`sect:diagnostic_mapping`.


* main.cpp
   This file implements the ``main`` function, the entry point to the application.

   * Before using any xAAP service, the xAAP framework should be initialized. This is done with a call to ``ara::core::Initialize()``.

   * After the xAAP framework is initialized, create object of the class which has implemented the diagnostic C++ API. Pass the ``InstanceSpecifier`` as a parameter to the constructor.

   * Offer the interface.

   * For a clean exit of the application, the xAAP framework should be de-initialized. This is done with a call to ``ara::core::Deinitialize()``.

      .. literalinclude:: ../../example/SensorApp/src/main.cpp
       :language: c++
       :lines: 10-


Application build infrastructure files
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* conanfile.txt

   We use here the conan framework to include the external dependencies.
     .. literalinclude:: ../../example/conanfile.py
      :encoding: utf-8

* CMakeLists.txt

   .. literalinclude:: ../../example/SensorApp/CMakeLists.txt
      :lines: 11-
      :encoding: utf-8

   Refer to the documentation of add_vrte_diagapi_library (:ref:`sect:generation_of_typed_interfaces`) for its details.

Implementation of Diagnostic interfaces
---------------------------------------

In the previous section we saw the general architecture and workflow of a Diagnostic Adaptive Application. In this section, we will detail the implementation of diagnostic interfaces using C++ APIs.
The C++ APIs are specified by AUTOSAR (see API Reference). The C++ interface classes are defined by AUTOSAR which represents the definition of a ``DiagnosticPortInterface``.
In this section we will explain the C++ interface classes as well as their relationship to the concrete ``DiagnosticPortInterfaces`` and to the UDS service(s).


Data Transmission Unit (ReadDataByIdentifier and WriteDataByIdentifier)
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Following interfaces are available to implement the UDS services ReadDataByIdentifier(0x22) and WriteDataByIdentifier (0x2E).

1. DiagnosticDataIdentifierGenericInterface: This is the generic interface. This implies that the complete DataIdentifier is accessed using only a bytestream. The application developer has to take care about serializing and deserializing the data.
In our example the CpuThresholdReaderWriter class implements a DataIdentifier using this interface. We implement the Read and Write function as shown in the snippet here :cpp:class:`bosch::vrte::dia::example::sensorapp::CpuLoadComponent::CpuThresholdReaderWriter`.

2. DiagnosticDataIdentifierInterface: This is a typed interface. This requires that the interface is individually specified for a DataIdentifier according to its structure. In our example, we have a DataIdentifier which comprises of one unsigned byte element.
The interface is tailored according to this type. For typed interfaces, a class definition is generated by the vrte_fs tool which takes the interface definition as input. The Application developer inherits from this class, and provides implementation to the Read and/or Write method.
See here :cpp:class:`bosch::vrte::dia::example::sensorapp::CpuLoadComponent::CpuLoadReader`.


Event Management (Monitor)
^^^^^^^^^^^^^^^^^^^^^^^^^^

A Monitor is a routine running inside an Adaptive Application which periodically check the functionality of a component and reports its current state to the Diagnostic Manager. The Monitor starts reporting the state to the Diagnostic Manager as soon as the ECU is powered and initialized.
Three types of debouncing are available for a Monitor:
* Monitor internal debouncing
* Counter Based debouncing
* Time-based debouncing (not supported in VRTE yet)
To use the Monitor, the DiagnosticMonitorInterface has to be declared in the hadl file.
Notice that one DiagnosticMonitorInterface can be associated to just one single Diagnostic Event.

In the SensorApp example the CpuLoadMonitor class implements a routine to monitor the active CPU usage. It does so by cyclically fetching the current CPU load (every second). In this case the Monitor with internal debouncing is instantiated.
When ``CpuLoadMonitor`` constructor is called, the ``ara::diag::Monitor`` for the CPU load is created and then a thread is started.
Depending on the current CPU load value the ``CpuLoadMonitor`` reports two different actions: ``ara::diag::MonitorAction::kFailed`` in case the CPU load is exceeding the preset CPU load threshold and ``ara::diag::MonitorAction::kPassed`` otherwise using the ``ara::diag::Monitor::ReportMonitorAction`` API.
See :cpp:class:`bosch::vrte::dia::example::sensorapp::CpuLoadComponent::CpuLoadMonitor`.
