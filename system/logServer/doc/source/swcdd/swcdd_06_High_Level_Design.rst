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


.. image:: ../img/log_trace_architecture.drawio.png

.. _swcdd-analyzed-alternatives:

Analyzed alternatives
---------------------

No alternatives are analyzed 


.. _swcdd-dynamic-design-on-high-level:

Dynamic Design on High Level
----------------------------

This section describes the dynamic interactions between components or
subsystems.
