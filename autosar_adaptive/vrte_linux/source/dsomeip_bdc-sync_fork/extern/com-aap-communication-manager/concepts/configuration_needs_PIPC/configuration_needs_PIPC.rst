
Configuration Needs for PIPC
****************************

Changes that have to be rolled out to the users/where the users have to be informed and changes in configuration handling without user experience are collected together (conclusion for users below).

High-Level-Points
=================
 - ECUCFG and JSON-Config stays the same, both in content and functionality (exception: size parameter for delegates)
 - Data size needs configuration in some cases (see below)
 - Number of chunks stays hardcoded for this release (see argumentation below) but will be configurable in the future for 0-copy use-cases
 - Service-names and component-names are hashed for the IPC use-case
 - ServiceInstanceNames are now only numbers, so we only have InstanceIDs on IPC; we still support the old string-based interface if the strings given are numeric
 - For SomeIP: ServiceIDs, InstanceIDs and EventID/MethodIDs get their deployment numbers on the IPC-part (no longer strings)
 
User Checklist
==============

Do I use data sizes close to or above 10 KB (as an event or all method arguments together)? If no then no size configuration is needed.

Do I use strings which contain not only a number as InstanceIdentifier? If no then no change is required.

TODO: are there further points which users have to consider?


Number of Chunks for Events and Methods
=======================================
A look into the ProxyFactory.hpp and the SkeletonFactory.hpp shows that the cache sizes are hardcoded to 10 entries (11 for the SOMEIP-case) for serialized event/field subscribers and to 1 for serialized event publishers (also used in fields). After the PIPC-integration we will still only support the serialized transport case. 

All used samples are stored in local caches for the serialized event. Within one pub/sub system there is only one publisher which can use at most one chunk at a time (during the process of copying the data from the local cache into the PIPC SHM). A subscriber can also only use one chunk at a time (during copying data from SHM to the local cache). Another subscriber which wants to fill its entire cache with the latest event could only use up to 11 of those. Hence there is an upper limit of chunks that are useful for pub/sub right now obve which the users will not notice any difference. This number is the sum of the 11 latest plus the number of copy operations taking place at the same time. *Outdated* references at the subscriber (chunk references 1-11 received via the PIMP socket, but the publisher has already written 12 or more samples) should be handled by the loan management. Hence a fixed number of 20 chunks seems to be a big enough choice for the serializes pu/sub case as such a high number of parallel copy operations (9) is already highly unlikely. 

In case of 0-copy there is no upper limit for the number of useful chunks. When this is supported in the future there will be also a need to make the number of chunks in a pub/sub relationship configurable.

The RPC use case is different. One chunk contains the arguments as well as the reply. Hence it is in use for one method call from the first arument copied into SHM from the caller until the last byte of the reply is copied out of SHM by the caller. Hence there is no upper limit on the number of useful chunks as the user might build a very slow method execution function but call it with a very high rate during some time intervals. Then each queued method call blocks one chunk. Also each method call that is currently executed by the server blocks one chunk. Hence we have to limit the user here by telling a maximal number of method calls which can be in flight (which means the call is done but the respective future is not ready yet). First suggestion here is to use 10 as limit for now and document it. In the future this number should be made configurable.



Chunk Sizes for Events and Methods
==================================
With the removal of Iceoryx we step away fom the one central SHM which contains chunks of different sizes which could be allocated as needed (a proof that the number of chunks for certain sizes is never exhausted seems very difficult). In PIPC we have one SHM per method client or pub/sub relation which will not contain chunks of different sizes. Hence we have to think about how to configure these chunk sizes. We have two ways, one for the first rollout and one long-term solution.

TOOL introduced a functionality to optionally annotate events, methods and fields with a number for the PIPC rollout. For the first rollout of PIPC we intend the following two cases:

1. No annotation is provided by the user (this is always the case until now), then we will use chunks with 10 KB payload size.
2. The user provides an annotation, then we will use chunks with that payload size.

.. code-block::
    :caption: Example on how to use annotations in .hadl

    package com.annotation.example {
        struct Data100KB {
            Data of vector<uint8_t>
        }

        struct Data5KB {
            Data of vector<uint8_t>
        }

        interface AnnotationExample namespace com.annotation.example {
            @size("103000")
            event LargeEvent of Data100KB
            @size("103000")
            method LargeMethod (in LargeIn of Data100KB, LargeOut of Data100KB)

            event SmallEvent of Data5KB
            method SmallMethod (in SmallIn of Data5KB, SmallOut of Data5KB)
        }

        component app1 {
            require rp_app1_AnnotationExample id single for AnnotationExample
        }
        
        component app2 {
            provide pp_app2_AnnotationExamplen id single for AnnotationExample
        }
    }

We assume that most of the current usecasesare supported with case 1 and therefore the adaption effort on user-side is limited. We also plan to provide meaningful error messages in case our runtime-check finds out that the provided data does not fit into the chunk. So during testing users can easily adapt their size settings if needed. In fact it is difficult for users to compute the needed size for their payload as this size is influenced by serialization (can lower or increase size) and the serializer settings. Unfortunately we will not be able to provide a solution for the user in the first rollout, so users might need to pinpoint the size needed up to an accuracy they are willing to tolerate (RAM is wasted by a too large setting).

For the long-term solution we will have more cases:

1. No annotation is provided by the user, but the datatype has a size which can be determined at runtime, then we will use the size needed.
2. No annotation is provided by the user, and the datatype has dynamic components. In this case there could be limit annotations of the dynamic components which enable us to compute an upper limit to the size (needs discussion with TOOL). Then we will use the upper limit.
3. No annotation is provided by the user, and we are not able to compute an upper limit, then we will use a default size (10 KB for example).
4. The user provides an annotation, then we will use chunks with that payload size.

So the long-term solution offers some automatism/help for the user regarding the size calculation. Unfortunately we will not be able to spend the effort for this solution until the first rollout.


ServiceInstanceNames become Numbers
===================================
Currently users are able to use arbitrary strings as InstanceIdentifier in the IPC use-case (most of them use number strings like "1" or "2"). These can be as long as 100 chars (64 if methods are used). We will no longer support this, but we will still support the current interfaces. Hence if a string is provided as an InstanceIdentifier we will convert it into an unsigned integer (TODO: should we convert non-number strings into a certain number?). Also a found InstanceIdentifier can still be converted to a string but this string will of course be an integer as all internal InstanceIdentifier handling will be based on integers. This handling of InstanceIdentifiers should work without issues for the SomeIP usecase.

The long-term solution of this will be determined when working on the IPC-deployment definition. Until then the adaption effort for the users should be kept small, but we also want to have an efficient ServiceInstance registry.

Note that due to the hashing conversion in IPC deployments, the string representation of an InstanceId created by the User **is not equal** to the string representation returned by (Start-)FindService. For the comparison of InstanceIds, the InstanceId's comparison operator shall be used instead of comparing two IntanceIds via ToString().
