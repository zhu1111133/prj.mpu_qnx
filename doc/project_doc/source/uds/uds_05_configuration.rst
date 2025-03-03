.. _uds-integration-and-configuration:

Integration and configuration
=============================
.. _uds-configuration:

Configuration
------------------
.. hint::
    This chapter is only applicable if not covered by the SWCDD.
    Some components offer configuration files. This page shall be used to describe what can be configured.
    One can make use of linkages here to point to other chapters, requirements or other documents.

.. TIP::

    If an external documentation is available then add a reference to it
    here e.g. to the SWCDD. “Unit Configuration” describes the used mechanism like
    KDS parameters, header files, runtime detection, registry, build configuration, etc…. 
    The location and name of the configuration file shall be mentioned.

This section describes

-  the **configurable features/functions** of the SW units
-  and the concrete values for configuring the variant.
-  In column **Key/Value range** the key and the possible values are documented.


.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - Configurable feature/functions
     - Configuration mechanism
     - Key / Value range
     - Concrete location
       |br| (Flash, <file>, …)
   * -
     -
     -
     -

.. _uds-integration:

Integration
-----------

This chapter describes howto integrate the component and the units into a project and give additional
information on integration constraints.
This might overlap with SWCDD and therefore should be described in either in UDS or in SWCDD.

.. hint::
    To successfully integrate software into a project, not only the interfaces are relevant.
    The chapter "Integration" should contain requirements and information about
    
    - Operating system configuration
    - Processes, tasks, threads, runnables and other execution environments
    - Performance parameter, e.g. priorities, locks, schedule times
    - Usage restriction, e.g. concerning interrupts/thread-safe conditions
    - Stack configuration
    - ...

