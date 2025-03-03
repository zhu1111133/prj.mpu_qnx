.. include:: common_includes.txt

.. _uds-introduction:

Introduction
============
.. Hint::
    **1 Usage of this template**

    This template shall be used to document inner structure of a SW component, 
    but the template is scalable also for larger building-block (package) documentations.
    As the template is used in different project phases (from design, implementation, unit test
    up to maintenance phase) the document is created iteratively.

    It is mandatory, that the |UDS| is reviewed and released during concept phase before SW implementation starts,
    to prevent rework effort and align implementation task with the architecture task.

    Each version underlies a revision process, which shall be documented in the cover page

    a) Changes between revisions (milestones) are managed by peer review, e.g. a gerrit review
    b) Releases for revision requires approval

    **Notes:**

    A |UDS| focuses on white box design of a SW component (or a building block)
    while the SW Concept Documentation Document (SWCDD) focuses on a subsystem (function)
    and does not necessarily look inside a SW component.
    It is advisable to split the detail design into a generic part inside SWCDD chapter 7
    and detailed technical design inside this |UDS|.

    - composition of a SW subsystem into SW components shall be documented in SWCDD
    - composition of a SW component into Sw units shall be documented in |UDS|
  
    Additional references is documented in the construction process `Ref_sw_construction_process_stages`_

    **2 Tailoring for complex/simple SW components/building-blocks**

    This template includes all sections needed to document the analysis
    and design results of a complex SW component or SW building block.
    For less complex or uncritical targets some sections may not be applicable
    and can be skipped with a short explanation why.
    In the concept phase, the sections :ref:`uds-detail-design`,
    :ref:`uds-integration-and-configuration` and 
    :ref:`uds-requirements` can be skipped and -if needed- added in the later design
    phase depending on the available detail design information in the SWCDD.
    The SW Project Architect can decide if (beside the mandatory SWCDD) a |UDS| is required and
    which chapters are applicable.

    **3 Best practice to maintain architecture documentation**

    Architecture documents are “living documents” starting with the
    concept phase, resulting in a detailed design and updated on every
    significant change. A good practice is to update the document
    with every decision/change and review together with the source code
    using the mechanisms of the version management system e.g. a gerrit peer review.
    Major changes or releases for revision shall be reviewed and approved according the
    review process.

The document shows how the SW part will be arranged to satisfy the
requirements and guide the developers for the implementation and
maintenance phases. It provides also an understanding, which kinds of
requirements are related to which design entities.


.. _uds-definitions-acronyms-and-abbreviations:

Definitions, acronyms and abbreviations
---------------------------------------
.. hint::
    This section shall list definitions for terms, acronyms and abbreviations which are applied in this document.

======= =======================================
Acronym Description
======= =======================================
UDS     Unit Design Specification.
        The inner design and specification of SW units building a SW component
SWCDD   Software Concept and Design Description.
        The inner design of a SW subsystem realized by SW components
\
======= =======================================

.. _uds-references:

References
----------
.. hint::
    This section shall contain references to related documents.

.. list-table::
   :widths: auto
   :header-rows: 1
   :align: left

   * - **No**
     - **Title / Scope**
     - **Reference Link**
   * - `[001] <SWCDD_XYZ_>`_
     - SWCDD of subsystem XYZ
     - `SWCDD_XYZ`_
   * - `[002] <Ref_sw_construction_process_stages_>`_
     - SW Construction process in Stages
     - `Ref_sw_construction_process_stages`_
   * - `[003] <Ref_sw_coding_rules_>`_
     - Coding Rules and SCA
     - `Ref_sw_coding_rules`_
  

.. _uds-architectural-and-functional-overview:

Architectural and functional overview
-------------------------------------

This document contains the detailed design and specification for the SW component <XYZ>.
The context and the functional use cases how this component or building block is utilized are documented in the 
SWCDD `SWCDD_XYZ`_.

.. hint::
    This chapter shall give a brief overview about the capabilities of the SW component (brief summary from SWCDD)
    and which SW units are realizing this SW component. The intention is to give users and
    integrators an overview and understanding of those software units.
    Also a context diagram can  be helpful to show how the SW component
    is embedded into the subsystem. 
    Static architecture will be documented in chapter
    :ref:`uds-detail-design`,
    in this introduction only a rough overview shall be given to help
    the reader understanding the context.

    Class diagrams or component diagrams using PlantUML are recommended choices. Units should be represented as 
    classes or objects to distinguish from UML SW components.
    Examples of such diagrams:

.. uml::
    :caption: Example class diagram showing SW units with interfaces

    skinparam monochrome true

    class "Sample SW Unit" as sample_unit
    class "Unit XY" as unit_xy
    () "sample SW Unit If" as sample_if
    () "Unit XY IF" as xy_if

    sample_if - sample_unit
    sample_unit -( xy_if
    xy_if - unit_xy

.. uml::
    :caption: Example component diagram showing inner classes/units with relations and an exposed component interface

    skinparam monochrome true
    allow_mixing

    () "Data Access" as DA
    component sample_component {
        class "Boundary" as Boundary
        class "Main" as Main
        class "Data" as Data
        class "Algo" as Algo
        port DataIf
    }

    DA - DataIf
    Boundary ..> DataIf
    Boundary <- Main
    Boundary -> Data
    Main -> Algo
    Algo -> Data


Constraints
~~~~~~~~~~~
.. hint::
   This section shall describe which infrastructure is required to
   utilize this SW component. It covers hard- and software infrastructure,
   applied technologies (operating systems, middleware, databases, programming languages …).

================= ========================================================================
**Hardware Constraints**
------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= ========================================================================

================= ========================================================================
**Software Constraints**
------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= ========================================================================

================= ========================================================================
**Operating System Constraints**
------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= ========================================================================

================= ========================================================================
**Programming Constraints**
------------------------------------------------------------------------------------------
<id>                <insert constraint here>
<id>                <insert constraint here>
================= ========================================================================

Dependencies to other SW components and SW units
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
.. hint::
    This section shall describe which other software components or units are mandatory for the integration
    and usage of this software component e.g. for linkage or compilation.

* "Example: 'Other_Unit_name' is needed for performing 'operation_name' using 'Other_Unit_api_name'."

