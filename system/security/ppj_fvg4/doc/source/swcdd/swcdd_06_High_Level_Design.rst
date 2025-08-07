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

This section defines in accordance to the predefined level either

(a) the component model and layers of a **subsystem** including
deployment to the functional SW domains of the generic SW architecture and
introduces the significant parts of the design model and shows the
dependencies on other subsystems and system parts or

(b) a single **component** and their relationships and interdependencies
with other components to satisfy the requirements.

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262


    :red:`Note:` (addressing
    ISO 26262:2018-6:7.4.1 to 7.4.4,
    ISO 26262:2018-6:7.4.6,
    ISO 26262:2018-6:7.4.8 to 7.4.9,
    ISO 26262:2018-6:7.4.12 to 7.4.14)

    For subsystems or components that comprise safety-related (ASIL critical) parts, it is
    mandatory to ensure that the component design is compliant to the rules defined in the
    SW design checklist (<<Ref_SW_design_checklist>>). This shall be checked in the reviews
    of this document that will be performed.

    :red:`Note:` addressing
    ISO 26262:2018-6:7.4.5 a

    For subsystems or components that comprise safety-related (ASIL critical) parts it is
    mandatory to document:

    * SW structure including its hierarchical levels
    * Data types and their characteristics: *<link>* (insert link to a file that describes all data types
      used in the SW component / project)
    * Global variables (name, purpose, range)
    * Constraints including the scope of the architecture and external dependencies

Security  Overview
~~~~~~~~~~~~~~~~~~

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220471645/Security%20Block%20Overview.png
   :alt: Security Overview
   :align: center
   :width: 9.0in

Security Architecture Overview
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220471645/Security%20communication.png
   :alt: QTee Overview
   :align: center
   :width: 9.0in

.. _swcdd-key-injection-static-design:

Key Injection
~~~~~~~~~~~~~
.. include:: swcdd_key_injection_02_Static_Design_on_High_Level_Design.rst

.. _swcdd-secure-update-static-design:

Secure Update
~~~~~~~~~~~~~
.. include:: swcdd_secure_update_02_Static_Design_on_High_Level_Design.rst

.. _swcdd-efuse-static-design:

Efuse Configuration and Provision
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. include:: swcdd_efuse_02_Static_on_High_Level_Design.rst

.. _swcdd-sec-comi-option-static-design:

Secure Compiler Option
~~~~~~~~~~~~~~~~~~~~~~
.. include:: swcdd_secure_compiler_option_02_Static_Design_on_High_Level_Design.rst

Secure Access
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. include:: swcdd_secure_access_02_Static_Design_on_High_Level_Design.rst

.. _swcdd-secure-access-static-design:


.. _swcdd-kms-tool-mcu-static-design:

kms tool on mcu side
~~~~~~~~~~~~~~~~~~~~
.. include:: swcdd_kms_tool_mcu_02_Static_Design_on_High_Level_Design.rst

.. _swcdd-jtag-protection-static-design:

Jtag protection
~~~~~~~~~~~~~~~
.. include:: swcdd_jtag_protection_02_Static_Design_on_High_Level_Design.rst

.. _swcdd-iso-26262-reused-pre-existing-sw-architectural-elements:


.. _swcdd-secure-lifecycle-static-design:

secure lifecycle
~~~~~~~~~~~~~~~
.. include:: swcdd_secure_lifecycle_02_Static_Design_on_High_Level_Design.rst


.. _swcdd-iso-26262-reused-pre-existing-sw-architectural-elements:

[ISO 26262] Reused pre-existing SW architectural elements
---------------------------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262:2018-6:7.4.7)

    The subsystem may include reused pre-existing SW architectural elements that are used without modification
    to meet assigned safety requirements. These elements shall be listed here with required information.
    If one of these SW architectural elements was not developed according to the ISO 26262 it must have been qualified.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - Name of pre-existing SW element
       |br| (+ link to documentation)
     - ASIL
     - Reuse with or without modification?
     - Argumentation for reuse
       |br| (+ link to SW Qualification Report if the SW element
       |br| was not developed according to the ISO 26262)
   * -
     -
     -
     -

.. _swcdd-iso-26262-configuration-and-calibration-data:

[ISO 26262] Configuration and calibration data
----------------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262:2018-6 Annex C)

    *This section has to be filled for safety-relevant
    subsystems or components that handle safety-relevant configuration or calibration data.*

.. TIP::
    Configuration data is used during the build process; calibration data is applied as
    SW parameter values after the build process

For configuration and calibration data of the subsystem the following information shall be provided:

- Description of the data (incl. is it configuration or calibration data, allocated ASIL-which is the highest ASIL
  of all SW elements using this data)
- Intent and usage \– what is the purpose of the data; for what is it used; how is it used
- Valid ranges (incl. scaling and units)
- Location where the data is stored
- how it is determined if values are corrupt, how checks shall be performed
- interdependencies (within the configuration data set itself as well as with other SW elements using the same
  configuration data)

.. _swcdd-analyzed-alternatives:

Analyzed alternatives
---------------------

.. TIP::

    Different design alternatives need to be evaluated before selecting
    the preferred one. Explain the problem, the different solutions and
    their consequences. If the alternatives are evaluated and the final
    architecture is selected in meetings, a reference to the meeting
    minutes/documentation and short description is enough.
    The evaluation criteria to be considered are defined in SWAD Chapter 3
    "Software architecture evaluation criteria" (`Ref_swad_template`_)

    Notice:
    In preparation of new SW Generations often Decision Templates of
    alternative architectures or Concept Slides are created. If
    available, those documents shall be referenced here. A useful
    decision template is provided here:
    `Ref_decision_template`_.

In this section different design alternatives are provided.

.. _swcdd-iso-26262-freedom-from-interference:

[ISO 26262] Freedom from Interference
-------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` addressing

    - ISO 26262:2018-6:7.4.9a to c
    - ISO 26262:2018-6:7.4.11

For subsystems or components that comprise safety-related (ASIL critical) parts it is mandatory
to describe in this section how SW partitioning is ensured. The following aspects must be analyzed and proven
in this section:

- One SW partition cannot change code or data of another software partition nor command non-shared resources of other SW partitions
- Shared resources are used in a way that freedom from interference is ensured
  Examples: values stored twice in memory \– one data instance inverted \-> checked against each other; program flow check; there are none or very restricted interfaces from QM to ASIL e.g. monitoring QM results
- Part of the SW that implements the SW partitioning is developed in compliance to the highest ASIL level of the SW requirements assigned to the subsystem
- Sufficient amount of execution time is reserved for safety-related functions; interrupt and scheduling policy for functional safety

For subsystems or components that comprise safety-related (ASIL critical) parts and have SW Safety Requirements which ask
for freedom from interference, it is mandatory to perform a Dependent Failure Analysis
(see :ref:`swcdd-iso-26262-performing-a-sw-safety-analysis-a-dependent-failure-analysis`).

.. _swcdd-provided-interfaces-user-handbook:

Provided Interfaces / User Handbook
-----------------------------------

.. TIP::

    This section shall include a reference to an external interface
    description and user handbook, which describes all provided
    interfaces of the SW module, the semantic and how to configure and
    integrate it. It should include ideally links to IDL-, or header
    files or documents generated from them. The interface description
    describes what other developers need to know to correctly use this
    SW (e.g. the building block), its functions or services. The
    handbook describes how to integrate the SW and how to configure it
    for projects.

    This includes for interfaces:

    -  data types,

    -  message catalogues,

    -  functional interfaces.

    As described in :ref:`swcdd-purpose-of-this-document`, the
    architecture process is iterative. In early phases rough
    descriptions are normal to be finalized with concrete definition in
    IDL/header files in later phases.

    It also includes for integration purposes:

    -  which configuration options are available

    -  what is the reference configuration

    -  how configuration can be done

    -  information required for the integration into an image (e.g.
       dependencies to other building blocks / packages)

    -  information how successful integration can be tested / reference
       to according SW integration tests.


.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` (addressing ISO 26262:2018-6:7.4.5 a)

    For subsystems that comprise safety-related (ASIL critical) parts it is mandatory to provide interface descriptions for internal and external interfaces of the SW and SW components. The linked interface descriptions must include the distinction between input and output, data types, data size and data range.

    - Link(s) to external interfaces of the SW component; description file(s): *<link>*
    - Link(s) to external interfaces of the embedded SW; description file(s): *<link>*

.. include:: swcdd_key_injection_03_provide_interface.rst
.. include:: swcdd_secure_update_03_provide_interface.rst
.. include:: swcdd_efuse_03_provide_interface.rst
.. include:: swcdd_secure_compiler_option_03_provide_interface.rst
.. include:: swcdd_secure_access_03_provide_interface.rst
.. include:: swcdd_kms_tool_mcu_03_provide_interface.rst
.. include:: swcdd_jtag_protection_03_provide_interface.rst


.. _swcdd-dynamic-design-on-high-level:

Dynamic Design on High Level
----------------------------

.. TIP::

    The behavior within the subsystem is described in section
    :ref:`swcdd-dynamic-design-on-detail-level` if needed. The author can
    decide if it is sensible to split the dynamics into a high level and
    detailed design, or if one of both chapters can be removed. Sequence
    charts, state charts and activity diagrams are useful to explain
    these dynamics. The charts of the high level and detailed design
    together shall cover all use cases described in chapter
    :ref:`swcdd-use-cases` including standard, error and critical
    behavior. Explain or reference Design Patterns if used and already
    known in concept phase.

This section describes the dynamic interactions between components or
subsystems.

.. include:: swcdd_key_injection_04_Dynamic_Design_on_High_Level.rst
.. include:: swcdd_secure_update_04_Dynamic_Design_on_High_Level.rst
.. include:: swcdd_efuse_04_Dynamic_Design_on_High_Level.rst
.. include:: swcdd_secure_compiler_option_04_Dynamic_Design_on_High_Level.rst
.. include:: swcdd_secure_access_04_Dynamic_Design_on_High_Level.rst
.. include:: swcdd_kms_tool_mcu_04_Dynamic_Design_on_High_Level.rst
.. include:: swcdd_jtag_protection_04_Dynamic_Design_on_High_Level.rst
.. include:: swcdd_secure_lifecycle_04_Dynamic_Design_on_High_Level.rst
