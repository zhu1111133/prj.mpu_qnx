######################################
Detailed Design for Binding_pipc (S2S)
######################################

E2E protection for S2S events
*************************************

Apply E2E protection to S2S events. E2E protection is provided for each SignalGroup.
It is possible to map multiple SignalGroups to a single event.

Send S2S events protected by E2E.
=====================================

The following diagram illustrates sequence of S2S E2E events send.
The start position and length in the PDU of each SignalGroup obtained from the arxml are set in the S2SE2EProtector.
Using that S2SE2EProtector, perform E2E Protect processing for each SignalGroup.

.. uml:: s2se2esendevent.puml

Receive S2S events protected by E2E.
=====================================

The following diagram illustrates sequence of S2S E2E events receive.
The start position and length in the PDU of each SignalGroup obtained from the arxml are set in the S2SE2EChecker.
Using the S2SE2EChecker, the E2E check process is performed for each SignalGroup.

.. uml:: s2se2ereceiveevent.puml
