***************************
Constraints and assumptions
***************************

Known limitations
=================

- `Daisy chaining`_ (i.e. forwarding Supervision Status, `Checkpoint`_ or `Health Channel`_ information to an entity
  external to PHM or another PHM instance) is currently not supported in this document release.
- Interface with the Diagnostic Manager is not specified in this release.
- A change in the value of Supervision (Alive/Deadline/Logical) configuration parameters between two `Function Group`_
  states wherein the process being supervised continues to execute on switching between these states is not considered.
  The Supervision continues as per configuration in the Supervision Mode corresponding to old `Function Group`_ state.
- `Health Channel`_ (HealthChannelExternalStatus) are set to obsolete. They are expected to be introduced at State
  Management in the next release.
- The configuration attribute for the alive notification cycle time (with respect to PHM sending AliveNotification to
  watchdog interface) is not specified for this release.


Applicability to car domains
============================

No restriction

