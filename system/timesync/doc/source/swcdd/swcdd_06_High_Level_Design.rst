.. include:: common_includes.txt

.. _swcdd-high-level-design:

High Level Design
=================

.. _swcdd-static-software-architecture-and-deployment-to-SW-domains:

Static Software Architecture and Deployment to SW Domains
---------------------------------------------------------

.. image:: ../img/timesync_swarch.png

This section defines in accordance to the predefined level either

(a) the component model and layers of a **subsystem** including
deployment to the functional SW domains of the generic SW architecture and
introduces the significant parts of the design model and shows the
dependencies on other subsystems and system parts or

(b) a single **component** and their relationships and interdependencies
with other components to satisfy the requirements.

.. _swcdd-analyzed-alternatives:

Analyzed alternatives
---------------------

No alternatives are analyzed 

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
