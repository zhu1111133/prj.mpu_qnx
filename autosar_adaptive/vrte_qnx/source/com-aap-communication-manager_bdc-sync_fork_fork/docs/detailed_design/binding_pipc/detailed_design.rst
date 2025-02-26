################################
Detailed Design for Binding_pipc
################################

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


Hashing algorithm for implicit IPC deployments
**********************************************

For development use cases and backwards compability, the implicit IPC deployment (meaning no deployment configuration) is kept.
Therefore the Service ID usually part of the deployment configuration has to be generated in this case.
As strings are not supported to be used as Service IDs, we need to hash the service interface name to use as Service ID for implicit IPC deployments.
The Instance ID for implicit IPC deployment is set to 0 by default.

Note that we can't use std::hash, as it's not guaranteed to give reproducible results.
Also CRC algorithms (some available in vrte_crc_lib) are not a good fit for hashing use cases.
For this use case a hash algorithm "FNV1A" is used from com utils.


Name -> ProviderId resolution for Implicit, IPC & SOME/IP deployments
*********************************************************************

Pub/Sub & RPC entities in PIPC are identified through ProviderIds.
Each ProviderId contains a General Purpose Unique Identifier consisting of 16 Byte data and additionally a 1 Byte context.
The context can be used to provide different namespaces for these IDs and also customize the specific format used within it.

The default format for the Unique Identifier used in PIPC is composed of 3 numbers: Service Id, Service Instance Id and Component Id (Event/Method Id).

Depending on the deployment type, different other ProviderId formats are used:

Implicit IPC deployment (using the default PIPC ProviderId format):

ServiceId: 8 Byte
    Hash of the full name of the Service Interface including namespaces
InstanceId: 4 Byte
    Numerical value provided by the user
ComponentId: 2 Byte
    Incrementing counter during code generation
Context: 1 Byte
    Use ``ara::com::NetworkBindingEnum::IMPLICIT (1)``


Explicit IPC deployment:

InstanceId: 4 Byte
    Relates to the instance id of the configuration
ServiceId: 2 Byte
    Relates to the service id of the configuration
ComponentId: 2 Byte
    Relates to the event or method id of configuration (events have the MSB set like in the protocol)
padding: 2 Byte
    Padding bytes
MajorVersion: 1 Byte
    Relates to the major version of the configuration
Context: 1 Byte
    Use ``ara::com::NetworkBindingEnum::IPC (2)``


SOME/IP deployment:

InstanceId: 4 Byte
    Relates to the instance id of the configuration
ServiceId: 2 Byte
    Relates to the service id of the configuration
ComponentId: 2 Byte
    Relates to the event or method id of configuration (events have the MSB set like in the protocol)
padding: 2 Byte
    Padding bytes
MajorVersion: 1 Byte
    Relates to the major version of the configuration
Context: 1 Byte
    Use ``ara::com::NetworkBindingEnum::SOME_IP (3)``


Mapping from service deployment config to a PIPC binding
********************************************************

Event & Method IDs are available for SOME/IP and explicit IPC deployments.
For implicit IPC deployment the generated configuration containers include Event & Method IDs as incrementing counters.

Config containers for implicit IPC deployment:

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


PIPC Binding classes
********************

The full ProviderId needs to be assembled from the deployment context configuration and the componentId found in the EventCfg*/MethodCfg* structs.

To encapsulate the details, ``generate`` functions are factored out into the ``ProviderIdGenerator`` class, which is used by all binding classes which need a pipc provider Id.

The generator functions apply the following:

- To prevent Id collisions between events & methods apply the following convention (similar to Some/Ip protocol):

  - Method Ids are taken as-is
  - Event Ids get the highest bit set to 1 (EventId | 0x8000UL)

-  Context of the ProviderId is set properly, depending on the type of the configuration input (i.e. either IMPLICIT, IPC or SOME/IP).


The instance identifer, which is embedded in the deployment context, needs certain properties for the providerId generation to work.
This is further described in :doc:`../ara_com/detailed_design`.


Risks and limitations
*********************

ComponentId mapping for implicit IPC deployment
-----------------------------------------------

Incrementing counter vs. order of Events, Methods & Fields:

The order in which we process the lists should not matter, as both proxy & skeleton FTLs refer
to the mapping FTL for the effective configuration. Also the order is sorted and therefore reproducible (made sure by the tooling).

Rebuilding only Proxy or only Skeleton part after configuration change:

As the Component Ids of Events, Methods & Fields will change with a configuration update, rebuilding only the proxy or skeleton part of the service is not possible.


Hash collisions
---------------

Worst case scenario for a hash collision lies within a collision in the ServiceId for the implicit IPC deployment:
We would try to connect two completely unrelated services and their components with each other.
As risk mitigation we use a 64-bit integer for the ServiceId hash.

No matter what hash algorithm we use, we cannot guarantee that no hash collisions will occur.
We should be able to report hash collisions on the target, so the
affected service can be renamed. For the PIPC registry ReturnCode::kSdAlreadyRegistered exists,
we will need the same mechanism for the ARA SD Registry.

This mechanism is still not 100% safe, there is at least one undetectable situation:
Let there be two services A & B with identical hash. If only A is offered and a proxy comes up wanting to connect to B,
we will not be able to detect this kind of collision.


Sub-component details
*********************

.. toctree::
    :maxdepth: 1

    event_binding.rst
    method_binding.rst
    detailed_design_methods.rst
    detailed_design_fields.rst
    detailed_design_s2s.rst
