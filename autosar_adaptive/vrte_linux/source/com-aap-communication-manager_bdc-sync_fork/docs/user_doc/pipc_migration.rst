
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


Data Sizes for Events and Methods
----------------------------------

For the sake of safety & security requirements, with the removal of iceoryx we step away fom one central Shared Memory Pool.
The central Memory Pool was able to provide chunks of different sizes, which could be allocated on demand.

In pipc we have one dedicated Shared Memory Pool for each Skeleton Event / Proxy Method. These Memory Pools are created once upon Skeleton/Proxy creation,
their size needs to be known *before* chunks are allocated. Hence the chunk sizes have to be configured properly.

TOOL introduced a functionality to optionally annotate events, methods and fields with such a configuration for the PIPC rollout.
We support the following two use cases to minimize migration effort:

1. No annotation is provided by the user (this is always the case until now), then we will use chunks with 10 kB payload size.
2. The user provides an annotation, then we will use chunks with the annotated payload size.

We introduced case 1 because we assume that most of the current use cases are supported by this mechanism, thus targetting to minimize the adaption effort on user side.

Example for providing data size annotations:

.. code-block::
    :caption: Example on how to use annotations in .hadl

    package com.annotation.example {
        struct Data200KB {
            Data of vector<uint8_t>
        }

        struct Data100KB {
            Data of vector<uint8_t>
        }

        struct Data5KB {
            Data of vector<uint8_t>
        }

        interface AnnotationExample namespace com.annotation.example {
            event SmallEvent of Data5KB
            method SmallMethod (in SmallIn of Data5KB, SmallOut of Data5KB)
            
            @size("103000")
            event LargeEvent of Data100KB
            
            @size("103000")
            method LargeMethod (in LargeIn of Data100KB, LargeOut of Data100KB)

            @size("206000")
            method VeryLargeMethod (in LargeIn of Data200KB, LargeOut of Data100KB)
        }

        component app1 {
            require rp_app1_AnnotationExample id single for AnnotationExample
        }
        
        component app2 {
            provide pp_app2_AnnotationExamplen id single for AnnotationExample
        }
    }


Please note that for Methods only one annotated size value is used, which means that you need to set it to max(MethodArgs, MethodOutput).
The annotation will be applied for both data elements *separately*.
This means for VeryLargeMethod of the above example that for method arguments 206000 Bytes are reserved and for the method output 206000 Bytes are reserved.

There is one caveat for the size annotation:

In fact the annotation refers to the *serialized size* of the data to be sent and received.
Unfortunately there is no mechanism to derive an upper bound of the serialized data size from the data size annotation and the serializer configuration.
Users are kindly requested to consider a buffer of e.g. 10%.

If in any case the annotated size values are not sufficient, COM will log error messages at runtime.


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
  - Slots are freed again once the Subscriber calls GetNEwSamples() to move the data from the SHM to its internal storage

- Max. slots per RPC client: 20

  - Leads to total RAM consumption per Proxy Method of 20 * 2 * annotated data size
  - This means a Method Client is able to call a method up to 20 times at once
  - Slots are freed once a reply has been received & processed
