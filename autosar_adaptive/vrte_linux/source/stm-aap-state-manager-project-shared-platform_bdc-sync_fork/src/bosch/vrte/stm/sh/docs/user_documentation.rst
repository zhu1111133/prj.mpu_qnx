******************
User Documentation 
******************

============
Introduction
============

The Supervision-Handler is the container for all kinds of STM internal supervisions.

Supported supervisions are.

.. list-table:: Supervisions
   :widths: auto
   :header-rows: 1

   * - Name
     - Supervised entity
     - Periodicity
     - Comments
   * - Alive
     - Execution reliability
     - Cyclic
     -
   * - Deadline
     - Timing constraints
     - Non-Cyclic
     - Implementation currently located outside the Supervision-Handler
   * - Logical
     - Execution sequences
     - Non-Cyclic
     - Implementation currently located outside the Supervision-Handler

=================
Component diagram
=================

.. uml:: component_diagram.puml

=============
Class diagram
=============

.. _supervision_handler_class_diagram-reference-label:

.. uml:: class_diagram.puml

============
Supervisions
============

.. toctree::
    :maxdepth: 1

    ./alive_supervision.rst
