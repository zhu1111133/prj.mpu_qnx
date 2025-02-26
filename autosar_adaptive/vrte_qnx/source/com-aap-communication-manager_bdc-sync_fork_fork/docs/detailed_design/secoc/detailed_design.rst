#########################
Detailed Design for SecOc
#########################

Parsing EcuCfg SecOc detailed design
----------------------------------------------------

Collecting the SecOc configuration from EcuCfg file is done as shown in the implementation diagram below.

.. uml:: SecOcParseConfigDD.puml

The EcuCfg SecOc structure is shown below.

.. uml:: SecOCStructureECUCFG.puml

The Service Definition structure is shown below.

.. uml:: SecOCStructureServiceDefVector.puml

Creating SecOc Authenticate and Verify objects
----------------------------------------------------

.. uml:: CreateSecOCObjectsDD.puml

Event SecOc detailed design
----------------------------------------------------

The protection of a event with SecOc takes place in GenericEventGatewayPOSH2SOMEIP::ReceiveHandler, and the check takes place in GenericEventGatewaySOMEIP2POSH::NewDataAvailable. The implementation is done as shown in the diagram below.

.. uml:: SecOCEventSendDD.puml

.. uml:: SecOCEventReceiveDD.puml

Method SecOc detailed design
----------------------------------------------------

Method SecOc has been postponed and it will be added later.
