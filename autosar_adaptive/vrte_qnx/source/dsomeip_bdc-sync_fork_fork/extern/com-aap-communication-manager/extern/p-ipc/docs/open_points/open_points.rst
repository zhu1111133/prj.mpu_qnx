Open Points
###########

Temporary place to store open points, which have not yet been assigned to a certain topic or cannot be assigned...

zero-copy in the field case still to be clarified (the getter/setter part)
    ?
Publisher starting - size of message: should it be calculated (also in the static case) or other solution?
    ?
Memory Management: PIPC Daemon vs. EXM vs. processes-managed
    crg2fe: Don't remember why the EXM should do this, process-managed is not a good idea as it imposes security threats.
FindService (ARA) is an open point
    ?
Open question regarding shutdown mechanism
    ?
Test code refactoring
    We need to adapt the Test FW to support tests with a daemon. Also the Barriers need to get clear ownership, tests might fail if a barrier is still in shmem due to a
    previous test shutting down ungracefully.


Test cases
**********

Some points, which should be verified in tests w.r.t. the protocol layers & endpoints:

Pub/Sub:

- publisher connect: Also initialize SubscriberPublicState to kNotSubscribed
- publisher disconnect: Clear the bit in activeSubscribers (and set SubscriberPublicState to kNotsubscribed?)
- publisher disconnect with zero-copy: Additionally reclaim all samples
- subscriber connect: Initialize SubscriberPublicState to kNotSubscribed (or whatever might have been requested already)
- subscriber connect with zero-copy: Also initialize the SamplePool
- subscriber disconnect: Clear the samples in storage?


RPC:

- server connect with zero-copy: Also initialize the SamplePool
- server disconnect: Clear pending client requests
- server disconnect with zero-copy: Also close the SamplePool


How to handle invalid messages in general? Ignore, critical error, reinitialize?


RPC
***

Why not support variadic input arguments directly in the middleware?
Potential to save one copy? Example with 10 input args...

- without variadic support: Copy 10 args into tuple, copy tuple into message
- with variadic support: Copy 10 args directly into message

Self-contained RPC calls don't have that much payload anyway, though.



System Integration
******************

Pimp Queue: 

- What to do in case the E2E checks fails for ``head_and_free_cnt_``, ``tail_and_read_cnt_`` and ``turn`` ? Can we indefinitely return kQueueStateCorrupt ? Or should we have a different mechanism like resetting the entire queue, or to notify somehow all the applications, that are using the pimp socket, to reset it.
