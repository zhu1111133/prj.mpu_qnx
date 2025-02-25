.. _uds-requirements:
.. _uds-component-requirements:

Component requirements
======================
.. hint::
   This section is intended to bridge the UDS to the SWRS. As this is a tool break between docs-as-code and DOORS,
   it is required to trace back from UDS to SWRS.
   Traceability to SWCDD is achieved by name-and-structure.

   Please insert all requirements to the SW component here by
    * Links to DOORS SWRS, or
    * DOORS UUID, or
    * import / sync SWRS (recommended)
   
   The components requirements are used for further refinement and elicitation into unit requirements in the following chapter.
   For traceability, the unit requirements shall be linked to the component requirements either by SPHINX-NEEDS or by ID

.. _uds-unit-requirements:

Unit requirements
=================
.. hint::
   This page shall describe the specification of the detailed requirements the SW units shall implement, the integration requirements
   which need to be fulfilled when integrating the SW units, enable traceability to SW requirements in SWRS etc.
   SPHINX-NEEDS is the recommended tool and syntax for documenting the unit requirements here.

   The following subchapters can be split into parts for each SW unit or each requirement shall specify which SW unit is implementing the requirement.


Refined unit requirements
-------------------------
.. hint::
   This section shall be used to specify the requirements of the SW unit.
   Linkage to section :ref:`uds-component-requirements` shall indicate why a requirement is necessary.

Key functionality 1
~~~~~~~~~~~~~~~~~~~
.. hint::
    The requirements shall be sorted by key functionalities.

Key functionality 2
~~~~~~~~~~~~~~~~~~~
.. hint::
    If there is no second key functionality, this sub-section shall be removed.


Operating modes
~~~~~~~~~~~~~~~
.. hint::
   This section shall be used to specify general requirements related to operating modes.

   * Behavior during start-up
   * Behavior during shutdown
   * Behavior during sleep/low power mode
   * ...

Exception/Error handling and detection
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. hint::
   This section shall be used to specify how the SW unit shall behave in error conditions
   and what mechanisms are applied to detect the error conditions.

Tracing, logging and diagnostic ability
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. hint::
   This section shall be used to specify requirements regarding failure logging and provision of diagnostic data.
   Commonly, platform components do not report directly to the (project specific) fault memory. The reason is that the required diagnostic trouble codes (DTC) and diagnostic implementations differ between different OEMs.
   Thus, the API calls shall be configurable in order to make it possible to report either to a project specific diagnostic event manager (DEM) or to an internal logger such as the FatalErrorLogger or ErrMem.

   For instance:

   * Are there conditions in which information about the error memory shall be reported (e.g. via callouts)?
   * Are there internal states which need to be read via diagnostic services or an internal debugging framework?

Timing/Performance requirements
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. hint::
   This section shall specify requirements regarding signal propagation, reaction, duration, etc.

Design constraints
~~~~~~~~~~~~~~~~~~
.. hint::
   This section shall be used to specify design constraints due to the existing platform architecture, supplied components, hardware/software limitations, standards, testing, etc.

Integration requirements
------------------------
.. hint::
   This section shall be used to specify what is required to integrate the SW unit properly into a project.
   The requirements are marked as "integration requirements" and won't be implemented in the platform scope.

   Examples:

   * The main function shall be called from a cyclic 10ms task.
   * The initialization shall be done after the communication controller is power supplied.
   * Memory section XVZ shall be protected against corruption through non ASIL B software.

Configuration
~~~~~~~~~~~~~
.. hint::
   This section shall contain requirements for setting the configuration parameters.
   This can include specification of implementations (e.g. callout functions) which has to be implemented in project scope.

Initialization
~~~~~~~~~~~~~~
.. hint::
   This section shall specify requirements for the initialization of the SW unit.
   For instance:

   * Are there other SW units which need to be initialized before?
   * Are there peripherals which need to be power supplied before?

Main function(s)
~~~~~~~~~~~~~~~~
.. hint::
   This section shall specify when and how main functions shall be invoked.

   * How frequently main functions shall be invoked?
   * In which modes main functions shall be invoked?
   * Are there dependencies to other main functions?
   * When and howto spawn/fork the threads (if applicable)
   * Critical Sections / Mutexes
 

Memory protection
~~~~~~~~~~~~~~~~~
.. hint::
   This section shall specify about the sections being mapped to special memory locations.
   For instance:

   * Are there variables which need to be mapped to protected memory regions?
   * Are there safety requirements which require the protection of memory against corruption?
   * Are there security requirements which require access or execution protection of memory?

