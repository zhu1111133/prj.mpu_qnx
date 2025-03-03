.. _swcdd-purpose-of-this-document:

Purpose of this Document
========================

  .. Tip::

    **1 Usage of this Template**

    This template shall be used to document a concrete scope of a SW
    architecture, such like a SW component, but the template is scalable
    also for larger (Sub)-System architecture documentations. As the
    template is used over different project phases (from concept up to
    maintenance phase) the document is created iteratively. Each version
    underlies a revision process. At first the rough high level design
    is described and in subsequent revisions more and more detailed
    design information is added.

    Notes:

    a) A SWCDD concentrates on a concrete scope of the SW architecture,
    while the SW Architecture Document (SWAD) of the overall project
    should be read for understanding the whole system.

    b) It can make sense to split the documentation into a generic part
    with references to separate documents for project specifics or
    subsystem designs (using the same template).

    **2 Tailoring for complex/simple modules and concept/design**

    This template includes all sections needed to document the analysis
    and design results of a complex SW module or SW subsystem. For less
    complex or uncritical targets some sections may not be applicable
    and can be skipped with a short explanation why. For critical
    subsystems/SWCDD’s typically also more critical use cases described
    in the respective section than for uncritical SWCDD’s. As the use
    cases are reflected also in later sections of the template the
    content of the SWCDD increases with the criticality and number of
    use cases. For large teams with multiple SW modules it may be
    helpful to create multiple SWCDD’s for a subsystem. Then there shall
    be one SWCDD for the overall subsystem with references to the other
    documents instead of redundant descriptions. In the concept phase,
    the chapters / sections :ref:`swcdd-detailed-design`,
    :ref:`swcdd-computer-resources-critical-and-non-critical` and
    :ref:`swcdd-install-view` can be skipped and added in the later design
    phase.

    **3 Best practice to maintain architecture documentation**

    Architecture documents are “living documents” starting with the
    concept phase, resulting in a detailed design and updated on every
    significant change. To reduce the review efforts for every change,
    the Microsoft Word function “track changes” should be activated when
    a document is released. A good practice is to update the document
    with every decision/change. These changes will then be automatically
    highlighted by Word and show which parts are not reviewed &
    released. After some time (e.g. 1-3 months) but not later than the
    start of the implementation, the next review & release process of
    the highlighted parts will be executed.

    The primary responsibility of the Life Cycle Management (LCM) subsystem is to maintain the state 
    of the HW+ system from two perspectives: 

    •   Various stages of Startup, Shutdown, Sleep and Stable-State based on availability/loss of functionality during a power-cycle 
        called Power States.

    •   Different stages in Startup, Shutdown and Stable-State maintenance that are visibly identifiable by the user 
        (e.g. Update), called the System States.

    •   Also it monitors and considers operational conditions like voltage and temperature.
        It offers an interface to influence the system state and to check general system data.
        Also describes which supply voltages are to be switched under which timing conditions across the different ECU states.


.. CAUTION::
    .. image:: /img/iso_26262.jpg
        :width: 200
        :alt: ISO 26262

    For subsystems or components that have to fulfill one or more SW safety requirements, 
    it is mandatory to fill all sections in this document and additionally those marked with [ISO 26262].

.. IMPORTANT::
   The document will be reviewed stricter and with more intensity (e.g. inspection reviews) for safety-relevant parts.

