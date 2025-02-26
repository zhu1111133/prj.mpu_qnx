####################################
Local Identity and Access Management
####################################

****
Goal
****

Enable user to restrict access to dynamic files which are created by phm-daemon or phm libraries.
Access restriction is based on configured process identity (uid/gid) and `Access Control Lists`_.

.. uml:: acl_based_permission.puml

***********
Assumptions
***********

#. Access permission will only be given to a specific user (uid) not a group (gid)
#. Security configuration checks are out of scope:

   - Boundary values for uid 0-65533 (`UID-GID usage`_)
   - Consistency check (do all processes have a uid configured?)
   - Duplicate check (do processes have the same uid configured?)

#. Security configuration is optional

   - The PHM daemon and interfaces shall also work if no security configuration is given e.g. uid's

#. PHM configuration files (flatcfg) are out of scope (not dynamic generated files)
#. Watchdog device file / resource manager is out of scope (phm-daemon does not own/create the file)
#. Interface SupervisedEntity and underlying IPC channel is in scope
#. Interface RecoveryAction and underlying IPC channel is in scope
#. Report access violation is in scope (e.g. SWS_PHM_01339 AUTOSAR AP R22-11, R23-11)

***************************
Approach - SupervisedEntity
***************************

| Underlying IPC channel: `PIPC-SA`_
| `PIPC-SA`_ provides `Access Control Lists`_ support.

Configuration - Deployment
==========================

None specific, feature gets active based upon uid provided in EXM process config.
Configuration of gid is irrelevant for PHM, as the access permission shall only be given to a specific user 
not a group.

.. note::
   PHM daemon uid doesn't need to be known the access permission of the owner can be given via ACL_USER_OBJ
   and ACL_GROUP_OBJ, which does not required uid.

Implementation - Configuration
==============================

| Container PhmSupervisedEntityInterface gets extended by permitted uid attribute (default: -1).
| Container PhmSupervisedEntityInterface is already process dependent.

Implementation - Factory
========================

| Apply ACL restrictions only if valid uid is read from configuration (value: 0-65533)
| Get file descriptor via posix interface shm_open()
| Apply default ACL settings:

   - ACL_USER_OBJ: rw- (owner)
   - ACL_GROUP_OBJ: ---
   - ACL_OTHER: ---

| Add specific permission for uid dependent on process configuration:

   - ACL_USER: rw- (permitted uid)

| Group will not get any access permissions.

Implementation - PHM Library
============================

To be done:

   - Identify access denied - Report: SEV_ACCESSVIOLATION_PHM_CHECKPOINT
   - Only possible from library, is this ok for security?

***************************
Approach - RecoveryAction
***************************

To be done.

**********
References
**********

.. target-notes::

.. _`Access Control Lists` : https://man7.org/linux/man-pages/man5/acl.5.html
.. _`UID-GID usage`: https://dev.azure.com/bosch-denso-common/VRTE-Security/_wiki/wikis/VRTE-Security.wiki/10899/UID-GID-used-in-PRP#
.. _`PIPC-SA` : https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Communication/pipc-sa/latest/index.html
