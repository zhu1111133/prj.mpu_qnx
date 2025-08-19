..
    ==================================================================================
    C O P Y R I G H T
    ----------------------------------------------------------------------------------
    © 2023 ETAS GmbH
    
    The reproduction, distribution and utilization of this file as
    well as the communication of its contents to others without express
    authorization is prohibited. Offenders will be held liable for the
    payment of damages. All rights reserved in the event of the grant
    of a patent, utility model or design.


***************
Access Control
***************

.. toctree::
   :maxdepth: 1

1. Abstract overview
=====================

 - Use of ara::crypto stack by any process in the Adaptive platform, involves access to cryptographic resources.

 - There is process seperation between crypto user process and crypto service to conceal the key material from the user.

 - When multiple processes are using crypto services, they are connected to crypto daemon using an IPC channel.

 - The user processes are not accessing the resources directly but through the daemon.

 - There are possibilities of user processes accessing a resource belonging to other user process.

 - Such wrong /cross access may be used to subvert the goals of security.

 - Crypto daemon must therefore,take care that resources meant (configured) to be used by a user process must not be accessed by another.

 - Crypto daemon must determine the Identity of the user processes.

 - Keys and x509 certificates are subject to access control as per the AUTOSAR.

 - Resources in both persistent and volatile form are subject to acess control.



2. Terminology and concepts
===========================

    **Access**

     - At a fundamental level, it is nothing but read or write operation.

    **Identity**

     - TBD!

    **Access Control**

     - Operation of granting only the authorized users to access a resource not any other.


3. Access Control of keyslot
============================

**Design considerations**
**Access control for LoadKeyStorageProvider() vs LoadKeySlot() API calls**

- When an application process makes a crypto API call LoadKeyStorageProvider(), No access check is done at this stage
  Resources are allocated for KeyStorageProvider. However when LoadKeySlot() is called the access check is done.
  It is not essential to have access check at this stage, because the key material is not actually loaded into the volatile
  memory at this stage and hence the access check is not very useful.

- When an application process makes a crypto API call LoadKeyslot(), On Daemon side keyslot contexts
  are not created if a requesting application process is not configured to use a keyslot.
  Associated resource are not alloted and the error kAccessViolation is returned to the API side.
  This prevents loading of any key material and potential access right violation of keys.


**Sequence Diagrams:**
----------------------

LoadKeySlot
^^^^^^^^^^^
.. uml:: LoadKSAccessControl.plantuml
..   :scale: 100 %

