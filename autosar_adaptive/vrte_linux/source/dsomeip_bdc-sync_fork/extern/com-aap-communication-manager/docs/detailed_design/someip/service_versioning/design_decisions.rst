Service Versioning
**********************************

Introduction
=============

This document describes about the design of Service Versioning.
This design is based on AUTOSAR AR21-11 specification.

Scope
=====

This section describes what this document covers and what not.

* This architecture covers Service Versioning for SOMEIP.
  Service Versioning for IPC will be developed in the future, once we have an IPC-Deployment.

Concept
=======

Service Versioning allows to change and enhance ServiceInterfaces without
affection of existing consumers. For this, the majorVersion and minorVersion
are used.

* The majorVersion indicates backwardsincompatible service changes.
* The minorVersion indicates backwardscompatible service changes.

For example,
at first, Server and Client is communicate by using the same majorVersion
and minorVersion as below.

* Provided Service

    * majorVersion = 1
    * minorVersion = 0

* Required Service

    * majorVersion = 1
    * minorVersion = 0

When Provided Service is updated but the update is compatible with older clients,
the minorVersion of Provided Service is updated (not update majorVersion).

* Provided Service

    * majorVersion = 1
    * minorVersion = 1

* Required Service

    * majorVersion = 1
    * minorVersion = 0

After that, if Provided Service is updated and Server and Client can not communicate,
the majorVersion of Provided Service is updated for not communicating.

* Provided Service

    * majorVersion = 2
    * minorVersion = 1

* Required Service

    * majorVersion = 1
    * minorVersion = 0

Use-Cases
=========

Which further use cases will we support?

* Skeleton

  * Different major versions (for same ServiceInterface) within same process

    * Not supported (refer to below Q2.1)

  * Different minor versions (for same ServiceInterface) within same process

    * Not supported (refer to below Q2.1)

  * Different minor versions (for same ServiceID, InstanceID, Major) for all processes

    * Not supported (constr_1723 requires this)  (refer to below Q3)
    * Only the case of one VLAN is considered.

  * Different major versions for different processes

    * Supported

  * Different minor versions for different processes with different InstanceIDs

    * Supported

* Proxy

  * Different major versions (for same ServiceInterface) within same process

    * Not supported (refer to below Q2.1)

  * Different minor versions within one process

    * Different minor versions generated to Proxy code (refer to below Q2.1)

      * Not supported (code-gen argument as in other cases)

    * Different minor versions of Skeletons used as communication partner

      * Supported

  * Different major versions in different processes

    * Supported

  * Different minor versions in different processes

    * Supported
    * Consistent Configuration (no differences configuration of SecOC, E2E, ...)

Sequence
========

The following figure indicates the sequence for Service Versioning.

OfferService sequence is the following.

.. uml:: sequence_service_versioning_offer.puml

StartFindService sequence is the following.

But, there is 2 pattern design.
First one is that GW process checks the minor versions found by using blacklists etc.

.. uml:: sequence_service_versioning_start_find_gw_check.puml

Second one is that Client process checks the minor versions found by using blacklists etc.

.. uml:: sequence_service_versioning_start_find_aa_check.puml

* Pros of checking in GW process

  * The message size between Client and GW is reduced

    * Do not need to send versionDrivenFindBehavior from Client process to GW process
    * Do not need to send MinorVersion found from GW process to Client process

* Pros of checking in Client process

  * IPC-daemon process does not need to read EcuCfg when supporting IPC-deployment in the future
  * Client process can find different blacklists for each Client process (for same ServiceID, InstanceID, Major, Minor)

* Other thing

  * Security is covered by IAM, so there is no problem with either.

**Design decision: Filtering of minor versions is implemented in the application and not in the GW.**

* Main reasons

  * Not requiring a configuration in the IPC-daemon for a future IPC-deployment which will have service versioning.
  * Less implementation effort.
  * No big effort to change later when new information might come up.

* Minor reasons

  * Far future point: minor versions are available in the application and might be presented to the user.
  * The reduced message size in case of filtering in the GW is not large.

Questions
==========

From more fundamental to details.

**Q1.1: Both of ServiceInterface and SomeipServiceInterfaceDeployment have major and minor version from TPS Manifest.
Which do you use the version of ServiceInterface or SomeipServiceInterfaceDeployment?**

A1: We use the version of SomeipServiceInterfaceDeployment.
This is because the version of OfferService and FindService packet are the version of
SomeipServiceInterfaceDeployment from [SWS_CM_00202], [SWS_CM_00203].
So, compatibility will be checked by using the version of SomeipServiceInterfaceDeployment.
(ECU of receiver side may not have the configuration information of opponent,
so does not know the version of ServiceInterface of opponent.)

**Q1.2: SomeipServiceInterfaceDeployment has major and minor version from TPS Manifest.
But, DdsServiceInterfaceDeployment and UserDefinedServiceInterfaceDeployment do not have major and minor version.
Is it OK ?**

A1.2: DDS uses ServiceInterface contract versions according to [SWS_CM_09004] etc.
UserDefinedServiceInterfaceDeployment can add major and minor version as custom attribute.
(For IPC-Deployment supported in the future, UserDefinedServiceInterfaceDeployment will be used.)

**Q2.1: Is it possible to offer and find the services that 
has different ServiceVersions and originates from the same ServiceInterface?**

A2.1: No.
This is not possible, even if there are several ServiceInterfaceDeployments of the same ServiceInterface,
the application programmers cannot refer to them individually
as the Skeleton and Proxy class use ServiceInterface.shortName according to [SWS_CM_00002] and [SWS_CM_00004].
And, the name of files outputed by tool determines according to ServiceInterface.shortName.
So, the multiple ServiceInterfaceDeployments should not be defined from one ServiceInterface.
(This is not possible regardless of Service Versioning.)
Forbidding it in the safety handbook.

.. uml::  service_versioning_qa.puml

But when different processes are built in different environments, running them on the same ECU is possible.

.. uml::  service_versioning_qa1.puml

**Q2.2: Is it possible to use RequiredServiceInstances that
has different requiredMinorVersions and same instanceIds,
and refers to the same ServiceInterfaceDeployment which originates from one ServiceInterface?**

A2.2: No.
This is not possible, even if there are several required service instances of the same ServiceInterface with
only different requiredMinorVersions,
COM of AA process can not distinguish requiredMinorVersions with same instanceId when AA process calls FindService.
This is because FindService should be uniquely determined by ServiceInterface.shortName and instanceId within one process.
Forbidding it in the safety handbook.

.. uml:: service_versioning_qa2.puml

**Q3: Does [constr_1723] of TPS Manifest mean that there is no ProvidedSomeipServiceInstance
where ServiceId, InstanceId and MajorVersion are the same and only minorVersion is different?**

A3: Yes.
TOOL occurs error in case of defining a service with a different minor version.
And, if re-offering a service with a different minor version, SOMEIP lib blocks re-offering with
a different minor version.

**Q4: When versionDrivenFindBehavior is minimumMinorVersion, 
should COM pass the minor version 0xFFFFFFFF to SOMEIP lib as an argument of FindService?**

A4: No. 
SOMEIP lib also needs the requiredMinorVersion to use the sdClientConfig corresponding the requiredMinorVersion.
And, for judging whether the minor verison of FindService packet is ANY or requiredMinorVersion,
SOMEIP lib needs the information of versionDrivenFindBehavior.

**Q5: In case that we found a different MinorVersion from RequiredSomeipServiceInstance.requiredMinorVersion by FindService,
which minor version should Application use for creating proxy?**

A5: Do not need.
This is because minor version is not used except for OfferService and FindService.
Minor version should not be relevant with instance selection for proxy creation.
This is no problem because forbidding the following in the safety handbook.
User should not define different configuration parameters (SecOC,E2E,etc.) on communications which differ only the minor version.

.. uml::  service_versioning_qa3-1.puml
.. uml::  service_versioning_qa3-2.puml
.. uml::  service_versioning_qa3-3.puml

**Q6: When FindService is called with InstanceId=ALL, which RequiredSomeipServiceInstance configurations
(requiredMinorVersion, versionDrivenFindBehavior, blacklistedVersion) to use?**

A6: COM use RequiredSomeipServiceInstance configuration with requiredServiceInstanceId set to ALL.
So, if user want to call FindService with InstanceId=ALL, user must define RequiredSomeipServiceInstance
with requiredServiceInstanceId set to ALL.

