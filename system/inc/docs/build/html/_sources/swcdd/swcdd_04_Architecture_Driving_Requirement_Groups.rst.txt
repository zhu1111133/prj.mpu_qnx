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


SW safety requirements for INC:
  - `Outgoing message safety requirements <https://rb-alm-13-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-4147106800294823-O-1991-14b330004d4a0>`_.
  - `Incoming message safety requirements <https://rb-alm-13-p-dwa.de.bosch.com:8443/dwa/rm/urn:rational::1-4147106800294823-O-1990-14b330004d4a0>`_.

.. CAUTION::
     .. image:: /img/iso_26262.jpg
       :width: 200
       :alt: ISO 26262

    A link to the respective DOORS module describing all SW safety requirements for the safety-related
    (ASIL critical) parts of the subsystem shall be added here.

    Furthermore, these requirements shall be refined and allocated to the respective SW elements
    throughout the hierarchical structure down to SW units. The traceability to SW unit level
    shall be realized in the low-level design. Bidirectional traceability must be ensured.

    :red:`Note: (addressing ISO26262:2018-6:7.4.8)`

    Please note: The individual ASIL can be applied instead, if it can be proven that freedom
    from interference can be ensured between affected parts.
    Please provide your reasons and refer to the Subsection “Freedom from interference”
    (see <<iso-26262-freedom-from-interference>>).
