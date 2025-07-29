Detailed Design for binding_pipc
########################################

The following chapters describe the design of FTLs, service_deployment and binding_pipc components
in order to support ARA on PIPC.


Thread safety of the binding classes
*************************************

The PIPC binding classes adhere to the thread safety concept of the PIPC classes, which is described in the PIPC documentation.
All bindings take care of their initialization and deinitializtation as well as calling doRegistration and
doUnregistration in their init and deinit methods.

The PIPC SD Runtime's threadSync method needs to be called after a binding's call to deinit and before its destruction.
Note that this call is out of scope for the bindings and taken care of by the Proxy/Skeleton base classes, which also call the
init and deinit methods.


Hashing algorithm for IPC deployments
*************************************

As strings are not supported to be used as service identifiers, we need to hash ServiceId & InstanceId for IPC deployments.
Note that we can't use std::hash, as it's not guaranteed to give reproducible results.
Also CRC algorithms (some available in vrte_crc_lib) are not a good fit for hashing use cases.

It would be nice to have the hashed values directly generated and stored into the configuration.
However, we also need a hashing algorithm to be available on target (due to InstanceId hashing).
For this use case a hash algorithm "FNV1A" is used from com utils.


Name -> ProviderId resolution for IPC & SOME/IP deployments
***********************************************************

HINT: Proxies and skeletons are known to be only IPC or only Some/Ip at generation time.

Pub/Sub & RPC entities in PIPC are identified through ProviderIds.
Each ProviderId contains a General Purpose Unique Identifier consisting of 16 Byte data and additionally a 1 Byte context.
The context can be used to provide different namespaces for these IDs and also customize the specific format used within it.
The default format used in PIPC is composed of 3 numbers: Service Id, Instance Id and Component Id.

We use this default format for IPC deployments:

ServiceId: 8 Byte
    Hash of the name string of the Service
InstanceId: 4 Byte
    Hash of the name string provided by the user
ComponentId: 2 Byte
    Incrementing counter during code generation
Context: 1 Byte
    Use ``DeploymentType::IPC (1)``


For SOME/IP deployments a custom format is defined, which fits the SOME/IP Protocol more closely:

ServiceId: 2 Byte
    Relates to the service id of the configuration
InstanceId: 2 Byte
    Relates to the instance id of the configuration
ComponentId: 2 Byte
    Relates to the event or method id of configuration (events have the MSB set like in the protocol)
MajorVersion: 1 Byte
    Relates to the major version of the configuration
MinorVersion: 4 Byte
    Relates to the minor version of the configuration
Context: 1 Byte
    Use ``DeploymentType::SOME_IP (2)``


Mapping from service deployment config to a PIPC binding:
=========================================================

Event & Method IDs are already available for SOME/IP deployments.
The generated configuration containers are extended to include Event & Method IDs also for IPC deployments,
this way we get one step closer to "real" IPC deployments in the future.

Config containers for IPC deployment:

- Methods: Add additional initialization param with list index for methodId, e.g. ${method?index}
- Events: Add additional initialization param with list index for eventId, e.g. ${event?index}
- Fields: Use a special encoding for Id mapping with collision prevention for Method & Event Ids assigned previously
  
  - baseId is index shifted by one and second-last bit set: ${field?index * 2 + 2^14}
  - Event notifierId is the same: baseId
  - Method getterId is the same: baseId
  - Method setterId is incremented: (baseId + 1)


Note that we could also increment Event & Method IDs from the last ID used for Methods & Events before,
but this would be more complex to handle in the FTLs.
As a bonus we see in the ProviderId whether a component is coming from a Field deployment or not.


**PIPC Binding classes:**

The full ProviderId needs to be assembled from the deployment context configuration and the componentId found in the EventCfg*/MethodCfg* structs.

To encapsulate the details, ``generate`` functions are factored out into the ``ProviderIdGenerator`` class, which is used by all binding classes which need a pipc provider Id.

The generator functions apply the following:

- To prevent Id collisions between events & methods apply the following convention (similar to Some/Ip protocol):

  - Method Ids are taken as-is
  - Event Ids get the highest bit set to 1 (EventId | 0x8000UL)

- TypeId is set properly, depending on the type of the configuration input (i.e. either IPC or SOME/IP).


The instance identifer, which is embedded in the deployment context, needs certain properties for the providerId generation to work.
This is further described in :doc:`../../detailed_design/ara_com/detailed-design`.


Risks and limitations:
======================

**ComponentId mapping:**

Incrementing counter vs. order of Events, Methods & Fields:

The order in which we process the lists should not matter, as both proxy & skeleton FTLs refer
to the mapping FTL for the effective configuration. Also the order is sorted and therefore reproducible (made sure by the tooling).

Rebuilding only Proxy or only Skeleton part after configuration change:

As the Component Ids of Events, Methods & Fields will change with a configuration update, rebuilding only the proxy or skeleton part of the service is not possible.
This will only become possible after we introduce true IPC deployments and support for Service Versioning.


**Hash collisions:**

Worst case scenario for a hash collision lies within a collision in the ServiceId:
We would try to connect two completely unrelated services and their components with each other.
As risk mitigation we use a 64-bit integer for the ServiceId hash.

No matter what hash algorithm we use, we cannot guarantee that no hash collisions will occur.
We should be able to report hash collisions on the target, so the
affected service can be renamed. For the PIPC registry ReturnCode::kSdAlreadyRegistered exists,
we will need the same mechanism for the ARA SD Registry.

This mechanism is still not 100% safe, there is at least one undetectable situation:
Let there be two services A & B with identical hash. If only A is offered and a proxy comes up wanting to connect to B,
we will not be able to detect this kind of collision.

The only clean & feasible way to resolve all such implications is by introducing a true IPC deployment
(then we can also reduce the id sizes again).


Sub-component details
======================

.. toctree::
    :maxdepth: 1

    method_binding.rst
    detailed_design_methods.rst
    detailed_design_fields.rst
    detailed_design_s2s.rst
