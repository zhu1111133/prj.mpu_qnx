   
Notifier Safety Analysis
************************

The safety aspect of the notifier is mainly about checking:

- if / how a Low ASIL Process can corrupt a semaphore,
- whether this can be detected and
- if such a corruption can impact a High ASIL Process

Basic Structure
===============

The underlying struct found on QNX 7.1 is a _sync, which has the following contents::

  struct _sync {
      union {                              \
          unsigned __count;   /* Count for recursive mutexs and semaphores */
          int      __fd;      /* File descriptor for a named-semaphore */
          int      __clockid; /* Clock for timed condvar wait */
      } __u;
      unsigned  __owner;      /* Thread id (valid for mutex only) */
  }

One can see two values being involved for the definition, __u and __owner.
Also there is a difference between unnamed and named semaphores, one using a count value directly and the other one using a fd to refer to it.
Furthermore the second value suggests it is only used for mutexes, while experiments show that it has some kind of generic semaphore ID, which is the same for all semaphores
but must not be changed.


Performance Considerations
==========================

On QNX a Semaphore does not have a user-space optimization and always enters the kernel in case of an API call.
This is different to how Linux handles semaphores; a user-space optimization checks whether the semaphore's count value
is greater than 0 during a sem_wait operation and only enters the kernel if the thread has to block.


Named Semaphores
================

Named semaphores are a bit trickier to set up since we have to go through the indirection of using a path.
This indirection seems to protect the actual semaphore's state through a file descriptor, though.

While a named semaphore protects the semaphore's internal state from direct access by processes on QNX,
it leads to challenges when trying to restrict access to them:
They only support the default access permission set owner/group/others, they do not seem to support ACLs.

No way could be determined to restrict access to named semaphores in a way we need:
ACLs don't work and sharing the underlying file descriptor is also not possible
(there is a new way to share fds in QNX 7.1 called "secure buffers", but it only seems to apply to shared memory files).

Unnamed Semaphores
==================

Unnamed semaphores are easy to set up for IPC if they are part of a shared memory, which both
processes have access to. Access control for SAF & SEC concerns can be handled through the ACL of the shared memory segment.

In Mixed Criticality Situations care needs to be taken that both processes access the same memory, a Low ASIL Process could corrupt the semaphore variable.

Findings
--------

**Count value corruption:**

- Decrementing the semaphore's count value will lead to missed signals.
- Incrementing the count value will lead to more signals than intended. 
- | Incrementing it during wait will lead to it not being decremented properly.
  | Example: If count was 0 on wait, it would be 0 again after it has been posted and unblocked.
    Instead if it was set to 1, it will be 2 after a post instead of 1. However, a waiting thread is still woken up.


**Second value corruption:**

- Corrupting the second value will lead to subsequent API calls reporting errors.
- However, when a thread is already waiting on a semaphore and it is corrupted during that time, it cannot be posted anymore.

It still seems to be possible to unblock the thread by destroying the corrupted semaphore.
In this case the sem_destroy call returns EINVAL and the thread unblocks, also with EINVAL.

Conclusion
==========

Using Named Semaphores in QNX would reduce a lot of trouble w.r.t. corrupted memory of the semaphore variable, as the semaphore is accessed indirectly via a file descriptor and effectively only usable via the provided API calls.
However, QNX does not provide a way to enforce access restrictions similar to Posix ACLs in shared memory.

This leaves Unnamed Semaphores as the only alternative, since they can be used together with Posix ACLs. This comes at the cost of higher complexity for detecting possible corruptions by the Low ASIL Process. If it is fully possible to cover all errors sufficiently is yet to be analyzed and proven.

Handling corrupted counts
-------------------------

In general, corruptions of the count value could lead to more or less signals observed than intended. The implementation needs to take care that too many signals can be handled gracefully, while too few signals could impose a problem in the context of notifiers in PIMP sockets: Some messages would not be received or received later than expected, because they would be associated with a later signal.

In practice, we could get around this problem by implementing a plausibilization logic for the count value.

Furthermore we should consider the impact of using a separate count value to get rid of redundant kernel calls. We should also consider the possibility of spurious wakeups without receiving a message from the socket due to the Multi Producer nature of the socket: It is a valid scenario that a producer thread reserves a slot and gets blocked before finishing its write operation, while a second producer reserves the next slot and triggers the semaphore while finishing first.

**Plausibilization logic:**

The plausibilization logic would require two inputs for signals, which can be compared against each other: The semaphore's count value and the effective no. of received messages. A diff counter would keep track of the difference between signals and messages. A certain threshold, e.g. 5, in the diff counter would trigger an error report. Note that a threshold must be given due to the Multi Producer nature of the queue.

| Description for an algorithm idea:
| When a signal is received, the first message is taken out of the socket. If there is no message (= potential corruption), the diff counter is decremented by 1.
| Subsequent messages are taken out of the queue with sem_trywait() until the count value gets reduced to 0. Afterwards more messages are tried to be taken from the socket, until it responds with kQueueEmpty. For every additional message received the diff counter gets incremented by 1.


**Separate count value:**

We should also consider a separate count value, with an IntegralWrapper for E2E protection.
Using a separate count value enables a user-space optimization which gets rid of unnecessary kernel calls, in case the semaphore's count is greater than 0 on a sem_wait operation. A similar implementation without the IntegralWrapper already exists, see src/include/utils/FastSemaphore.hpp.

If we have sufficient trust in the E2E protection, this mechanism additionally allows us to simplify the plausibilization of the count value: The original semaphore count would always be 0 or 1, this we can check against easily before calling sem_wait.

Handling corrupted second values
--------------------------------

The second value has only two options: It is either exactly the expected value or it is different, which would mean it is corrupted.
Corruptions of this value are reported correctly in case the corruption happens before an API call. 

**Plausibilization logic:**

The plausibilization logic for the second value is straightforward: The second value must match the value, which QNX uses to identify a Semaphore.

**Waking up blocked threads:**

Corruptions occuring after having entered a blocking wait can lead to issues:
Calling sem_post on a corrupted semaphore returns an error EINVAL and does not wake up a waiting thread.

When using unnamed semaphores, we need to find a reliable way to wake up any thread, which is waiting on the corrupted semaphore. There are 3 possible options to do this, which need to be compared against each other:

- using pthread_cancel, preferably in deferred mode
    
    - preferred option; works in a test and we got feedback from QNX, that this should always work

- Using sem_destroy seems to work somehow, returning EINVAL but also returning from sem_wait with EINVAL
    
    - not preferred; feels like UB

- Using sem_timedwait
    
    - Should also work on both QNX & Linux
    - not preferred; requires additional runtime for setting up the timespec everytime


TODOs
=====

The following Open Points have been identified:

- Write a PIMP Notifier prototype and tests, which demonstrate the intended error detection

