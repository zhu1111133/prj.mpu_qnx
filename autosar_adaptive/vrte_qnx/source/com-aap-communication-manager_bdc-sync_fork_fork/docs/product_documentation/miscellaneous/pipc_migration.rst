
.. _PIPC_MIGRATION_NOTES:

PIPC Migration Notes
****************************

Notes about changed behavior and required adaptions for the migration of the IPC middleware from iceoryx to pipc are summarized here.

Summary
=======

 - Service data sizes need configuration in some cases
 - Service names and InstanceIdentifiers are hashed for the IPC deployments
 - Behavior of the PIPC middleware wrt. Memory Pool slots


User Checklist
==============

This checklist summarizes the two most important points for the migration, further info and more details is provided below.

Do I use data sizes above 10 KB for events/fields/methods?

- If no, then no size configuration is needed
- If yes, the size configuration needs to be added to the hadl files


Do I use InstanceIdentifier::ToString() methods?

- If no, then no change is required
- If yes, make sure to use the comparison operator for comparing manually created InstanceIdentifiers with ones
  returned by (Start-)FindService invocations (refer to example below)


Do I run tests where I start the com daemons manually?

- If yes, please note that 'RouDi' will no longer be available and you'll need to start 'arapipcd' instead
- If you only require services based on IPC deployments, you do not have to start the 'someip_domain_gateway' anymore


Hashing of Services and InstanceIdentifiers for IPC deployments
----------------------------------------------------------------

This section applies only to IPC deployments, Some/Ip deployments are not affected.

Iceoryx supports to use arbitrary strings as ServiceName & InstanceIdentifier for IPC deployments. These can be as long as 100 chars (64 if methods are used).
Pipc uses integer hashes for those: 64-bit for ServiceNames, 32-bit for InstanceIdentifiers.

This means:

If an InstanceIdentifier for an IPC Service is given to the middleware, it will be internally converted to a 32-bit hash and then forwarded to the pipc facilities.
Any string representation of an InstanceIdentifier returned via (Start-)FindService contained in the ServiceHandles will return a **different** output from what the
user has given.

Code example:

:: code-block::
    :caption: Example on the usage of InstanceIdentifiers

    ara::com::InstanceIdentifier myInstanceId{"1"};
    std::cout << myInstanceId.ToString(); // Will print "1"
    auto serviceHandle = ServiceProxy::FindService(myInstanceId).Value();
    std::cout << serviceHandle.GetInstanceId().ToString(); // Will print some hash like "56871234"
    bool same = (myInstanceId == serviceHandle.GetInstanceId()); // Will be true


As you can see in the example, InstanceIdentifier comparisons still work as expected. Thus if you need to compare InstanceIdentifiers, make sure to use
the comparison operator of InstanceIdentifier directly instead of comparing two InstanceIdentifiers with InstanceIdentifier::ToString().


Further information (no user changes required)
==============================================

No. of concurrent slots for Events & Methods
---------------------------------------------

With the dedicated Memory Pools per Skeleton Event and Proxy Method, also the no. of concurrently allocated slots needs to be specified.
The no. of slots of each of the Memory Pools result in certain limitations of how much data can be handled concurrently.

These settings are *not* configurable. They are designed to provide sufficient slots for "normal" usage.
There is a more thorough description of this below which you can check for more details. The description takes into account, that
in the current COM implementation Events & Methods are always serialized (which was also the case before PIPC integration).

- Max. slots per Skeleton Event: 20

  - Leads to total RAM consumption per Skeleton Event of 20 * annotated data size
  - This means a Skeleton Event is able to send up to 20 samples at once
  - Slots are freed once all Proxy Events call GetNewSamples() to move the data from the SHM to their internal storage

- Max. slots per Proxy Event: 10

  - This leads to a Proxy Event being able to buffer up to 10 samples
  - Slots are freed again once the Subscriber calls GetNewSamples() to move the data from the SHM to its internal storage

- Max. slots per RPC client: 20

  - Leads to total RAM consumption per Proxy Method of 20 * 2 * annotated data size
  - This means a Method Client is able to call a method up to 20 times at once
  - Slots are freed once a reply has been received & processed

- Max. slots per RPC server: 64

  - This leads to a Skeleton Method being able to buffer up to 64 requests
  - Slots are freed once a request has been received & processed

No. of concurrent processes & services
----------------------------------------

- Max. processes managed by 'arapipcd': 255

  - This means that there can be 255 processes using COM in the same machine
  - Processes using COM include 'someip_domain_gateway'

- Max. process connections managed by 'arapipcd': 1024

  - This means that the total number of connections between processes using COM in the same machine is 1024

- Max. service elements handled by 'arapipcd': 512

  - This means that the total number of Event, Method, Field Notifier, Field Getter and Field Setter defined in the same machine is 512
  - 'someip_domain_gateway' always uses 3 service elements for internal communication and SecOC service

- Max. Proxy Events per Skeleton Event: 64

  - This means a Skeleton Event is able to send samples to up to 64 Proxy Events in the same machine

- Max. RPC clients per RPC server: 16

  - This means a RPC server is able to receive requests from up to 16 RPC clients in the same machine
