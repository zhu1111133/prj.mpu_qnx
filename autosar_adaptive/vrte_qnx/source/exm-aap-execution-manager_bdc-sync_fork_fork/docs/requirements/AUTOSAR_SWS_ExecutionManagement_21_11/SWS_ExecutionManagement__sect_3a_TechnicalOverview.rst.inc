Technical Overview
==================

This chapter presents a short summary of the relationship between `Application`_, `Executable`_, and `Modelled Process`_.


.. _chap_3a_Appion__17ad7937:

Application
-----------

`Application`_ are developed to resolve a set of coherent functional requirements. An `Application`_ consists of executable software units, additional execution related items (e.g. data or parameter files), and descriptive information used for integration and execution (e.g. a formal model description based on the AUTOSAR meta model, test cases, etc.).

`Application`_ `Executable`_ can be located on user level above the middleware or can implement functional clusters of the `AUTOSAR Adaptive Platform`_ (located on the level of the middleware), see [constr_1605] in `DOC_TPS_2d_ManifestSpecification`_.

In general, an `Application`_, whether user-level or platform-level, is treated the same by `Execution Management`_ and can use all mechanisms and APIs provided by the Operating System and other functional clusters of the `AUTOSAR Adaptive Platform`_. However in doing so it potentially restricts its portability to other implementations of the `AUTOSAR Adaptive Platform`_.


.. _chap_3a_Adaive_Appion__96bf3a71:

Adaptive Application
--------------------

An `Adaptive Application`_ is a specific type of `Application`_. The implementation of an `Adaptive Application`_ fully complies with the AUTOSAR specification, i.e. it is restricted to the use of APIs standardized by AUTOSAR and needs to follow specific coding guidelines to allow reallocation between different implementations of the `AUTOSAR Adaptive Platform`_.

`Adaptive Application`_ are always located above the middleware. To allow portability and reuse, user level `Application`_ should be `Adaptive Application`_ whenever technically possible.

Figure `Types of Applications`_ shows the different types of Applications.

.. _`Types of Applications`:

.. figure:: img/Applications.png
   
   Types of Applications
   
An `Adaptive Application`_ is the result of functional development and is the unit of delivery for `Machine`_ specific configuration and integration. Some contracts (e.g. concerning used libraries) and `Service Interface`_ to interact with other `Adaptive Application`_ need to be agreed on beforehand. For details see `DOC_TR_2d_AdaptiveMethodology`_.


.. _chap_3a_Exeble__5404ed7d:

Executable
----------

An `Executable`_ is a software unit which is part of an `Application`_. It has exactly one entry point (main function) [SWS_OSI_01001]. An `Application`_ can be implemented in one or more `Executable`_ [TPS_MANI_01010].

The lifecycle of `Executable`_ usually consists of:


.. _table_3a_Executable_20_Lifecycle:
   
   +-----------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **process Step**            | **Software**                                                                                                                                               | **Meta Information**                                                                                                                                                                          |
   +-----------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Development and Integration | Linked, configured and calibrated binary for deployment onto the target `Machine`_. The binary might contain code which was generated at integration time. | `Execution Manifest`_, see :ref:`Execution Manifest<sect_3a_ExecutionManifest>` and `DOC_TPS_2d_ManifestSpecification`_, and `Service Instance Manifest`_ (not used by Execution Management). |
   +-----------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Deployment and Removal      | Binary installed on the target `Machine`_. Previous version (if any) removed.                                                                              | Processed Manifests, stored in a platform-specific format which is efficiently readable at `Machine`_ startup.                                                                                |
   +-----------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | Execution                   | `process`_ started as instance of the binary.                                                                                                              | The Execution Management uses contents of the processed Manifests to start up and configure each `process`_ individually.                                                                     |
   +-----------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

`Executable`_ which belong to the same `Adaptive Application`_ might need to be deployed to different `Machine`_, e.g. to one high performance `Machine`_ and one high safety `Machine`_.

Figure `Executable Lifecycle from deployment to execution`_ shows the lifecycle of an `Executable`_ from deployment to execution.

.. _`Executable Lifecycle from deployment to execution`:

.. figure:: img/ExecutableLifecycle.png
   
   Executable Lifecycle from deployment to execution
   

.. _chap_3a_Modled_Proess__133e804e:

Modelled Process
----------------

A `Modelled Process`_ is an instance of an `Executable`_. On the `AUTOSAR Adaptive Platform`_, a `Modelled Process`_ is realized at run-time as an OS process. For details on how `Execution Management`_ starts and stops `process`_ see `Process Lifecycle Management`_.

`Execution Management`_ treats all `Executable`_ and the derived `Modelled Process`_ the same way, independent of `Application`_ boundaries.

**Remark:** In this release of this document it is mostly assumed that `process`_ are self-contained, i.e. that they take care of controlling thread creation and scheduling by calling APIs of the Operating System Interface from within the code. `Execution Management`_ only starts and terminates the `process`_ and while the `process`_ are running, `Execution Management`_ only interacts with the `process`_ by providing `State Management`_ mechanisms (see :ref:`State Management<sect_3a_EMMachineStateManagement>`\ ) or APIs to support Deterministic Execution (see :ref:`Cyclic Deterministic Execution<sec_3a_DetExeCyclicDetExe>`\ ).


.. _sect_3a_ExecutionManifest:

Execution Manifest
------------------

An `Execution Manifest`_ is created together with a `Service Instance Manifest`_ (not used by Execution Management) at design time and deployed onto a `Machine`_ together with the `Executable`_ it is attached to.

The `Execution Manifest`_ specifies the deployment related information of an :ref:`Executable<ARMetaClass_Executable>` and describes in a standardized way the machine-specific configuration of `Modelled Process`_ properties (startup parameters, resource group assignment, scheduling priorities etc.).

The `Execution Manifest`_ is bundled with the actual executable code in order to support the deployment of the executable code onto the `Machine`_.

Each instance of an `Executable`_ binary, i.e. each started `process`_, is individually configurable, with the option to use a different configuration set per `Machine State`_ or per `Function Group State`_ (see Section :ref:`State Management<sect_3a_EMMachineStateManagement>` and [TPS_MANI_01012], [TPS_MANI_01013], [TPS_MANI_01014], [TPS_MANI_01015], [TPS_MANI_01059], [TPS_MANI_01017] and [TPS_MANI_01041]).

To perform its necessary actions, `Execution Management`_ imposes a number of requirements on the content of the `Execution Manifest`_.

For more information regarding the `Execution Manifest`_ specification please see `DOC_TPS_2d_ManifestSpecification`_.


.. _chap_3a_Macine_Manest__69aa49be:

Machine Manifest
----------------

The `Machine Manifest`_ is also created at integration time for a specific `Machine`_ and is deployed like `Execution Manifest`_ whenever its contents change. The `Machine Manifest`_ holds all configuration information which cannot be assigned to a specific `Executable`_ or its instances (the `Modelled Process`_\ ), i.e. which is not already covered by an `Execution Manifest`_ or a `Service Instance Manifest`_.

The contents of a `Machine Manifest`_ includes the configuration of `Machine`_ properties and features (resources, safety, security, etc.). For details see `DOC_TPS_2d_ManifestSpecification`_.


Manifest Format
---------------

The `Execution Manifest`_ and the `Machine Manifest`_ can be transformed from the original standardized ARXML into a platform-specific format (called processed Manifest), which is efficiently readable at `Machine`_ startup. The format transformation can be done either off board at integration time or at deployment time, or on the `Machine`_ (by Update and Configuration Management) at installation time.

