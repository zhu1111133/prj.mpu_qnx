.. include:: /swad/common_includes.txt

Security  Overview
***************************

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220471645/Security_Block_Overview.png
   :alt: Security Overview
   :align: center
   :width: 9.0in

The above picture lists some basic Security modules. In different Domain,
some modules are deployed to complete the protection of Security Access,
Secure Boot, encrypt and decrypt implementation.

For more information, please ref SWCDD_MidTrim_Security_.



Security Architecture Overview
*******************************
.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220471645/Security_communication.png
   :alt: QTee Overview
   :align: center
   :width: 9.0in

This diagram shows how the different domains APPs works with HSM.
Security Domain subset inside Acore is called Trusted Excecution Environment (TEE).
This is the standard method for a Security domain provided by ARM cores.

In different domains we have driver module to provide interface for up-layer calling.