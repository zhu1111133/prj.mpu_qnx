.. _reset_request-sequences-reference-label:

************************************
ECUReset
************************************

.. warning:: The ECUReset is not yet integrated in the StateMachine approach. The integration is planned for releases newer as r24-04.

=========
Overview
=========
ECUReset on STM side consists of three commands that can be received from the DiagnosticManager(DM). 

1. **RequestReset**

   - Check that the STM is in a state where a diagnostic reset is possible.

2. **ExecuteReset**

   - Has to be called in time (supervised by diag::EcuResetRequest class) after RequestReset has been called and was successful
   - requests SpecialEventHandler, which implements project specific logic to fulfill the project specific requirements for certain resets
   - has no result, shall just be carried out
   
3. **EnableRapidShutdown**

   - OSM should consider an afterrun timeout when no more reasons are available to keep the machine up. 
     This afterrun timeout shall be reduced when EnableRapidShutdown was called with value set to "True"
     When EnableRapidShutdown is called with value set to "False" the afterrun timeout shall be set to default.
     ! The RapidPowerShutdown is NOT to be persisted to survive a power cycle !
   

===================
Example Use Cases
===================


Diagnostic configuration
-------------------------------

- When RequestReset is called and grants the right to execute the reset, Diagnostics may deploy new configuration data
- Dignostics calls ExecuteReset to "activate" the new configuration data. (How, will be described by project specific requirements)


EOL Diagnostics
-------------------------------

- EnableRapidShutdown(true) => reduced shutdown time => reduced production time



=========================================
STM expectations about Reset Request
=========================================

1. RequestReset and ExecuteReset have to be called by Diagnostics within a short timeframe, thus the conditions considered 
   in ResetRequest have not "expired" and the ExecuteReset is still possible. Diagnostics has to ensure the timeframe


=====================
Sequence Diagrams
=====================



RequestReset
------------

.. uml:: 01_RequestReset.puml

ExecuteReset
--------------

.. uml:: 02_ExecuteReset.puml

EnableRapidShutdown
-------------------

.. uml:: 03_EnableRapidShutdown.puml

