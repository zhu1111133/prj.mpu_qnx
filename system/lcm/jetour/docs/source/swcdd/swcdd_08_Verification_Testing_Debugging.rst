.. _swcdd-verification-testing-debugging:

Verification, Testing & Debugging
=================================

.. TIP::

    Involve test team for review.

    Notes:

    -  Verification criteria are defined in the RM process outside this
       template (if relevant they can be listed in
       :ref:`swcdd-architecture-driving-requirement-groups`). Also the
       test specification is a separate document.

    List interfaces to read out runtime information for subsystem
    analysis (e.g. also Traces-Classes for used trace tool incl.
    description)

Test features (e.g. automated tests, unit tests, etc.) and special test
equipment needed for testing and debugging.

.. _swcdd-iso-26262-performing-a-sw-safety-analysis-a-dependent-failure-analysis:

[ISO 26262] Performing a SW Safety Analysis / a Dependent Failure Analysis
--------------------------------------------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` addressing

    - ISO 26262-6:2018:7.4.10
    - ISO 26262-6:2018:7.4.11

    A SW Safety Analysis that identifies or confirms safety-related SW parts and supports specification and
    verifies efficiency of safety mechanisms (SW failures). Please provide a link to the results of both here.

    - Link to results of SW Safety Analysis: **<link>**
    - Link to results of Dependent Failure Analysis: **<link>**

    If new hazards have been introduced by the SW architectural design and are not covered by existing safety
    goals, they shall be documented here and evaluated in an additional hazard analysis and risk assessment
    (provide the link if H&R was updated). Furthermore, a new H&R confirmation review must be performed.

.. _swcdd-iso-26262-verification-results-of-the-sw-architectural-design-for-specific-aspects:

[ISO 26262] Verification results of the SW Architectural Design for specific aspects
------------------------------------------------------------------------------------

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    :red:`Note:` addressing

    - ISO 26262-6:2018:7.4.14
    - ISO 26262-6:2018:7.4.9d

    Add links here referencing verification results and eventual additional analysis documents that were
    created for the verification of the SW architecture, e.g. when control and data flow analyses are performed
    to prove the suitability of the dynamic design for safety-relevant functions.

    Note: Verification report for the inspection review of this document shall not be added here.
    This section is intended to collect verification reports of specific aspects of the architectural design
    only. The final release of the architecture will be based on this document as well as the partial
    verification reports linked here.

    - Link to verification results of SW Architectural Design: **<link>**
