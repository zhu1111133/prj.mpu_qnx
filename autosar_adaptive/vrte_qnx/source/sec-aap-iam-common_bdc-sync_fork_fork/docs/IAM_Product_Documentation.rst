#########################
IAM Product Documentation
#########################

************
Introduction
************

Identity and Access Management ensures that only the right authorized identities can access the right resources. 
In the context of AUTOSAR AP, identities would refer to Adaptive Applications, or their hosts, 
and resources to any functionality supported and exposed by Functional Clusters APIs within AP.

.. image:: docs/images/IAM_Overview.png

IAM is developed using AR 22-11.

***********
Interaction
***********

.. image:: docs/images/Interaction.png

The objective of IAM in AUTOSAR AP is essentially to prevent a malfunctioning or
compromised Adaptive Application from accessing services or resources that were not
intended to be accessed by the application’s designer and the integrator.

*******************************
Features / Main Functionalities
*******************************

IAM act as Policy Decision Point(PDP) and is used by COM which act as Policy Enforcement Point(PEP).
When a request is made to COM (Offer/Find Service,Method,Event,Field) , it check with IAM module if the Grant is deployed for that request.
IAM module checks the Configuration and if a valid Grant is found for that request,it updates the COM that the request can be granted.

********
API List
********
API list is added as part of FC Documentation.

*****************************
Configuration and Integration
*****************************

.. toctree::
    FC_doumentation/integration_hints.rst

*****************
Known Limitations
*****************

Known limitations are added as part of FC Documentation.

*************
Miscellaneous
*************
To be added later

********
Glossary
********
To be added later