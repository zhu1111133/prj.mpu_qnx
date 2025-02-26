..
   (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

Software Architecture Overview
==============================

State Diagram
-------------

ISO-14229-1_2020-02 describes the processing of all security levels in one state machine.
Internally in the DiagnosticManager there is one separate state machine for each security level.
In case more than one security level is configured in one diagnostic session, the SecurityManager
takes care that all the separate state machines will be synchronized. Therefore from 'outside' it
looks like one state machine.

The following diagram shows the diagram of the internal state machine for one separate security level.

.. uml:: ../model/statechart-SecurityLevel.plantuml
   :caption: Routines State Diagram

Dynamic View
------------

Security Access with Multiple Security Levels per Session
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The following sequence chart shows the synchronization of multiple state machines for separate
security levels via the SecurityManager in an example.

.. uml:: ../model/sequence_dia_coreplugin_security_SF01-SF03-SF02.plantuml
   :caption: Security access with multiple SecLevels per session

Cancellation
~~~~~~~~~~~~

.. uml:: ../model/sequence_dia_coreplugin_security_cancel_process.plantuml
   :caption: Security Cancellation

Save Failed Attempts
~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_dia_coreplugin_security_save_failed_attempts.plantuml
   :caption: Security Save

Load Failed Attempts
~~~~~~~~~~~~~~~~~~~~

.. uml:: ../model/sequence_dia_coreplugin_security_load_failed_attempts.plantuml
   :caption: Security Load