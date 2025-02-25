.. _swcdd-architecture-driving-requirement-groups:

Architecture Driving Requirement Groups
=======================================

.. Tip::

    Subsystems have often many requirements which are already stored in
    a requirement management system. Hence, requirements shall not be
    redundantly described here. But to secure that the SW architecture
    fulfills all the architecture driving requirements, they shall be
    reflected and documented within relevant groups. This groups shall
    be reflected in Use-Cases and the detailed design later. The aim is
    that the reader understands what the reasons for this architecture
    are and which parts of the SW are responsible to implement it.
    Additional to the functional requirements also non functional
    requirements (e.g. central architecture, security and safety
    requirements) are important. During review it shall be checked that
    all requirements are reflected within this document.

.. Note::
    - The RM process secures the linking between requirements and
      needed verification criteria, so verification criteria are not part
      of this template.
    - The reference to the requirement management
      system shall include the baseline version and the filter information.

This section refers to the architecture driving requirements (functional
and non-functional) inside the requirement management system and groups
them in a way sensible from architecture perspective (not necessarily
equal to the requirement groups). Based on these architecture driving
requirements, use cases are derived which are relevant for the design
and will be reflected in the related chapters of the detailed design.

LogServer Overview
*********************
Log trace system need to collect all domains' logs and restore them into flash.
Also online log tool is also supported to collect real-time log and filter expected logs.
The function Overview concept as below:

.. image:: ../img/log_trace_overview.drawio.png