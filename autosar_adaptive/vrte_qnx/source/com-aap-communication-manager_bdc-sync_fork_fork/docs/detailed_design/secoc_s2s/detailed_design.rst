###############################
Detailed Design for SecOc + S2S
###############################

SecOc + S2S Implementation
----------------------------------------------------

The below diagram shows the PDU Info flow from the EventSender in the Sender Application all the way to the EventReceiver in the Receiving Application.
Once the data has been sent to the gateway, the ConfigReader contains the SecOC configuration, PDUTriggering information and whether or not the event has S2S.

.. uml:: SecOCS2SImplementation.puml

Input for Signal Based SecOC Config
----------------------------------------------------

The below diagram shows the required input for SecOC Configuration while having S2S Implementation

.. uml:: SecOCS2SInputConfig.puml

Parsing EcuCfg SecOc S2S detailed design
----------------------------------------------------

Collecting the SecOc configuration, including the S2S configuration from EcuCfg file is done as shown in the implementation diagram below.

.. uml:: SecOCS2SParseConfigDD.puml

The EcuCfg S2S structure is shown below.

.. uml:: SecOCS2SDSLStructure.puml
