SecOc Service Interfaces detailed design
========================================

SecOc VerificationStatus detailed design 
----------------------------------------

The below diagram shows the detailed design for the Services Interfaces needed in the gateway to serve the event VerificationStatus and the method VerificationStatusConfigurationByFreshnessID.

Note that the design considers, on the participants names, both Iceorxy and PIPC implementation.

On the gateway, a skeleton is created which will serve both:

- The event VerificationStatus, which a proxy in the application side can subscribe to in order to get the SecOC status of the incoming message

- The method VerificationStatusConfigurationByFreshnessID. which a proxy app can call to in order to overwrite the Verification result provided by the VerificationStatus

.. uml:: SecOCVerificationStatusDD.puml

The VerificationStatus event response with a verificationStatusContainer, which design is shown below

.. uml:: SecOCVerificationStatusContainer.puml
