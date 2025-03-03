#################
Known Limitations
#################

**************************
Incomplete Functionalities
**************************

Role attribute in ComFieldGrant is not considered in IAM.
=========================================================
**ID**: 68973
**Status:** New
**Detailed Description:** Mandatory Role attribute in ComFieldGrant is not considered in IAM.Affected SWS- SWS_CM_90001,SWS_CM_90002 and SWS_CM_90003.
**Problem Context:** Grants configured for COM fields with filed notifier attribute set, but IAM DSL is not reading the attribute
**Impact:** No Impact
**Possible Workarounds:** Role is currently hardcoded in DSL
**Fix planned for:** PI_2024-V

Only Local IAM supported
========================
**ID**: 68973
**Status:** New
**Detailed Description:** Only Local IAM is supported. Service Instances using SOME/IP are not protected.Affected SWS-SWS_CM_10495 ,SWS_CM_10496.
**Problem Context:** Service requested between ECU , where remote IAM is not supported.
**Impact:** If an attacker, who gets control of a remote ECU can make unathorised access to service in remote ECU.
**Possible Workarounds:** No work around possibe.
**Fix planned for:** PI_2025-II(19172)

*********************
Permanent Limitations
*********************

IAM relies on the User IDs of the processes
===========================================
**Detailed Description:** IAM relies on the User IDs of the processes (OS security dependent).  Process are not identified but User Identifiers. 
Hence, if an User Id is allowed to use a Service interface, then all the processes with this User Id can access the Service Interface.
**Problem Context:** Multiple process are launched with same UID.
**Impact:** If multiple process are launched with same UID, then same  access right will be granted for both process.
For eg:- Process A and Process B launched with same UID, then all services whihc is granted for Process A will be allowed for Process B also.
**Possible Workarounds:** EXM and user ensure that no two process can launch with same UID.

Grants are mandatory and need to be referenced in IAMModuleInstantiation 
========================================================================
**Detailed Description:** If IAM is active then all events, fields and methods accesses need the corresponding grants to be defined and
need to be referenced in IAMModuleInstantiation .
**Problem Context:** IAM is enabled and processes request for COM service.
**Impact:** Proceses having valid grants configured and those grants referenced in IAMModuleInstantiation will have access granted.
if no grants configured or referenced n IAMModuleInstantiation ,then access to service will not be granted.
**Possible Workarounds:** No workaround, as this the intended IAM functionality.

IAM library does not authenticate the grants
============================================
**Detailed Description:** IAM completely trusts the grant deployment, the parser does not authenticate nor check for duplicate grants or
grants that are inconsistent. 
**Problem Context:** Wrong grants or duplicate grants configure for process.
**Impact:**If a grant is wrongly assigned by an SW cluster to allow an unauthorized communication, the IAM library cannot detect it.
Example: The configuration of SW-Cluster A could define grants for instances of SW-Cluser B.
**Possible Workarounds:** Integrator should ensure the configuration of right grants to right process.

Different software-components belonging to the same process cannot be distinguished.
====================================================================================
**Detailed Description:** If multiple software-components belongs to same process(same UID),
their identity cant be distinguished as the UID of process determines the permissions(grants) to access service interface.
**Problem Context:** Autosar meta-model definition for Grants.
**Impact:** Software-components with different access permissions to service interfaces cannot run in same processes.
**Possible Workarounds:** If software-components have different access permissions to service interfaces they must run in seperate processes(seperate UID).

IAM library does not read the updated confguration on run time
==============================================================
**Detailed Description:** IAM library reads the configuration on  initalistaion and if there is any update/change in configuration,
it will not be read by IAM library untill next initalistaion.
**Problem Context:** Configuration updated on runtime.
**Impact:** IAM continues to work with older configuration and access is granted based on same.
**Possible Workarounds:** COM has to be restarted if any configuration is changed.

Implicit PIPC cannot be protected with IAM.
===========================================
**Detailed Description:** Local IAM currently protects only explicit PIPC. Implicit PIPC cannot be protected.
**Problem Context:** Application or FC uses implicit PIPC.
**Impact:** If any application or FC uses implicit PIPC which doesnt have the grant configuration, all request will be granted.
**Possible Workarounds:** No work around possibe.