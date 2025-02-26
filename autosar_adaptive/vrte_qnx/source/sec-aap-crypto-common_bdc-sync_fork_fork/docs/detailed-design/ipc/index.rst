IPC detailed design
===================

**Overview**
-------------------

.. uml:: OverviewIpc.plantuml
..   :scale: 100 %

**Class Diagrams**
-------------------

.. uml:: ClassIpcUdsShm.plantuml
..   :scale: 100 %

**Sequence Diagrams**
---------------------

Linux
^^^^^

.. uml:: SequenceIpcClientServer.plantuml
..   :scale: 100 %

QNX
^^^

.. uml:: qnx-ipc.plantuml
..   :scale: 100 %

**Components**
----------------

ACL
`````
.. doxygenclass:: ara::crypto::ipc::udsshm::Acl
   :project: sec-aap-crypto-common
   :members:
   :private-members:
