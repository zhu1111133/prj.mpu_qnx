.. _uds-interfaces:

Interfaces
==========

.. hint::
    This chapter shall contain the API documentation of the SW units and the mapping to the exposed interfaces of
    the SW component as specified in the SWCDD.
    For the SW unit interfaces, it is recommended to use Doxygen for automatically creating the API documentation
    and embedding the output here (e.g. via Sphinx-Breathe).

Mapping to SW component interfaces
------------------------------------------
.. hint::
    This table shall contain all mappings from SW component interfaces specified in SWCDD
    to (public) technical interfaces exposed by SW units realizing this component interface.

=================================== ==========================================================================
Component Interface from SWCDD      Technical Interface implemented by SW unit
=================================== ==========================================================================
\ setFanSpeed                       void FanControl_setSpeed(uint8 rpm)
\                                   \
=================================== ==========================================================================

.. _uds-sw-unit-interfaces:

SW unit interfaces
-------------------

.. hint::
    Insert all (auto-generated) interfaces of the SW units here.
    Recommended is the usage of Doxygen using Sphinx-Breathe.
    For exposed (public) interfaces, which are used as SW component interfaces, the interfaces shall match chapter :ref:`uds-interfaces`
    
