#######################
Detailed Design for IAM
#######################

User-Register-Check
===================

The pipc::daemon::DaemonBase has a pure virtual method checkRegisterUserRequestGranted that is implemented in the
AraOnPipcDaemon. The AraOnPipcDaemon uses the information about the format of the providerId to extract the needed
information for the IAM grant check: ServiceId, InstanceId, ComponentId. The SubjectId (UID) is obtained from the
socket.

.. uml:: sequence_user_register_check.puml

The components' behaviour in case of failed IAM grant is described in :doc:`../binding_pipc/detailed_design`

Provider-Register-Check
=======================

Similarly to user register check, the pipcd has a pure virtual method checkRegisterUserRequestGranted that is implemented 
in the arapipcd. Contrary to user check, the scenario for iam grant fail can only happen when some malicious process 
offers the component, as the skeleton construction throws in case of failed iam grant, so no components should register.
On register check, the service offer grant is checked instead of the component one.

.. uml:: sequence_provider_register_check.puml

API (doxygen)
=============

**IAM interface**

.. doxygenclass:: com::iam::Iam
   :project: VRTE
   :members:

**IAM implementation**

.. doxygenclass:: com::iam::IamImpl
   :project: VRTE
   :members:

**IAM dummy implementation**

.. doxygenclass:: com::iam::DummyIam
   :project: VRTE
   :members:
