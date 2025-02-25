
Security  Overview
***************************

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220471645/Security%20Block%20Overview.png
   :alt: Security Overview
   :align: center
   :width: 9.0in

The above picture lists some basic Security modules. In different Domain,
some modules are deployed to complete the protection of Security Access,
Secure Boot, encrypt and decrypt implementation.



Security Architecture Overview
*******************************
.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220471645/Security%20communication.png
   :alt: QTee Overview
   :align: center
   :width: 9.0in

This diagram shows how the different domains APPs works with HSM.
Security Domain subset inside Acore is called Trusted Excecution Environment (TEE).
This is the standard method for a Security domain provided by ARM cores.

In different domains we have driver module to provide interface for up-layer calling.