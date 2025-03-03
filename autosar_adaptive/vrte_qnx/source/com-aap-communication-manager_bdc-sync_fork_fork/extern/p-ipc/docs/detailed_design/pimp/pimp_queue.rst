   
Queue Safety Analysis
*********************

The queue's main intent is to provide a fast IPC transport mechanism while being able to detect errors due to queue corruption. The following safety requirements have been identified, which need to be addressed:

.. list-table:: Mixed ASIL Safety Requirements
   :header-rows: 1

   * - Fault Root
     - Requirement
     - How To
   * - Non-trusted Proc writes into wrong queue
     - FFI between different procs
     - Dedicated queues per Proc tuple, no access permission for others
   * - Non-trusted Proc breaks queue payload
     - Fault detection: Wrong message content
     - CRC or redundant inverse storage of payload
   * - Non-trusted Proc breaks head or tail of queue
     - Fault detection: Head or tail corrupted (wrong message no.)
     - CRC or redundant inverse storage of head & tail
   * - Non-trusted Proc breaks lock variables of queue
     - Fault prevention: Queue implementation shall be lock-free
     - All accesses to queue variables (head, tail, sequence no.) shall happen with lock-free atomics
   * - Non-trusted Proc breaks queue size information
     - Fault prevention: Queue access OOB
     - Wrap-around with hard-coded queue size or queue size info not in shared memory

This analysis will focus on the Queue ``try_emplace(Args&&... args)`` and ``try_pop(T& v)``. The rest of the functions will be made private (only available for testing), because the previously two mentioned functions will be sufficient for users. The Queue will be used indirectly by users, through the pimp::Socket class, and it will be placed in a Shared Memory Region - so multiple processes can have access to it. It is designed to support multiple producers and just one consumer. Basically, ``try_emplace(Args&&... args)`` will support multiple thread access, while ``try_pop(T& v)`` will support only one thread access - trying to use ``try_pop(T& v)`` from multiple threads will have undefined behavior.

**Queue Restrictions**

    * Queue value types must be multiple of 8 bytes - to have a better performance for ``try_emplace`` and ``try_pop``

    * Queue size (N) must be a power of two with values between 4 and 32768 ( 4 <= N <= 32768 )

    * Only one thread must access ``try_pop(T& v)``

**Queue Functionality**

The Queue is composed of two instances of SeqAndCnt (``head_and_free_cnt_`` and ``tail_``) and an array of internal::Slot with size N.

`SeqAndCnt`

To ensure that lock free atomic operations can be performed, the size in bytes of this class is restricted to 8. 4 bytes will store the Sequence and Counter values, and the other 4 will store the inverse of Sequence and Counter values. The high 2 bytes from the storage represents the Sequence value and the low 2 bytes represents the Count value. The inverse is used to compare against the actual storage, to have some kind of End 2 End protection in case of storage corruption. However, this E2E is not sufficient for all cases, the storage can be corrupted in such a way that the current E2E will not be able to detect it.

`head_and_free_cnt_`

Because it is used in ``try_emplace`` and ``try_pop``, and because it can potentially be accessed at the same time by different treads, it is placed into a std::atomic. The Sequence value is used to calculate the index in the ``slots_`` array ( using the formula `Sequence value` % `N`). To ensure that the index is calculated correctly some restrictions are added to the Queue size(N). The Count value is used to determine how many slots are still free. Initially the Sequence is initialized with 0 and Count with N. With each ``next_head`` the Sequence value is incremented and the Count value is decremented. If the Count reaches 0, it will check for the current position of the head & tail sequence values and update the free count. If the free count remains 0, it means that the Queue is full and ReturnCode::kQueueFull will be returned. The Sequence value is allowed to overflow, as it will not affect the Count value because of the position inside the SeqAndCnt storage.

`tail_`

The tail is also placed into a std::atomic, because it gets read in ``try_emplace`` and it needs to ensure that ``try_pop`` is finished loading the slot data before the slot gets overridden again. The Sequence value is used to calculate the index in the ``slots_`` array ( using the formula `Sequence value` % `N`). To ensure that the index is calculated correctly some restrictions are added to the Queue size(N). The Count value is used to determine how many slots were read until now. Initially the Sequence is initialized with 0. With each ``next_tail`` the Sequence value is incremented. The Sequence value is allowed to overflow, as it will not affect the Count value because of the position inside the SeqAndCnt storage.

`slots_[N]`

Array of N elements. Each slot is composed of a ``turn``, a ``storage`` and a ``payloadCnt``. The turn is protected with the inverse content. The ``storage`` is used to actually store the values of the Queue. ``Turn`` is placed into a std::atomic, and it is used as a synchronization mechanism between ``try_emplace`` and ``try_pop``. In ``try_emplace`` the ``turn`` will store the Sequence Value of ``head_and_free_cnt_``, and in ``try_pop`` we will load the ``turn`` value. A comparison between the ``turn`` value and ``tail_`` Sequence Value will be made in ``try_pop``, to ensure that we copy the correct ``storage``. Also, due to imposed restriction on the Queue size, it is ensured that every time the ``turn`` value will be different. Example:

Let's assume that N is 256

    * On the first iteration slots_[0].turn will store the Sequence value 0
 
    * On the second iteration slots_[0].turn will store the Sequence value 256

    * On the third iteration slots_[0].turn will store the Sequence value 512

Now let's assume that N is the maximum number allowed 32768

    * On the first iteration slots_[0].turn will store the Sequence value 0

    * On the second iteration slots_[0].turn will store the Sequence value 32768

    * On the third iteration slots_[0].turn will store the Sequence value 0

`try_emplace(Args&&... args)`

To be thread safe, we will need to acquire a unique ``head`` per thread. To achieve this, a while loop with `head_and_free_cnt_.compare_exchange_weak` is used util each thread has a unique ``head``. Also, if we want to change ``head_and_free_cnt_`` from ``try_pop`` thread, it should also be done through a `compare_exchange_weak` while loop. Each ``head`` is checked for corruption (although this check may not be sufficient) and if it can be used. If the ``head`` cannot be used the function can return ReturnCode::kQueueStateCorrupt or ReturnCode::kQueueFull. After the while loop, a unique and usable ``head`` is obtained, and the Sequence value from it can be used to calculate a slot index. After the ``args`` are constructed at that specific slot index, ``slot.turn`` must store the Sequence value using std::memory_order_release. std::memory_order_release is used because the ``try_pop`` thread must observe the ``args`` construction and ``slot.turn`` store in the correct order.

The `compare_exchange_weak` is done using std::memory_order_acq_rel for the success parameter, and std::memory_order_relaxed for the fail parameter. Only in case of successful `compare_exchange_weak` we will need to observe the correct order from other threads. Investigation has been done to see if the memory order can be changed to std::memory_order_relaxed for success parameter also. There is a specific scenario which could cause problems. If the queue is full, and a ``try_pop`` and ``try_emplace`` is done at the same time, the same slot index will be accessed. Because of this, ``try_emplace`` thread must observe the changes from ``try_pop`` in order (slot.copy must be before `head_and_free_cnt_` update).

Example of this specific issue:

    * N = 4

    * Pop Sequence Value is 0

    * Push 4 values

    * Then, at the same time Push the 5th value and Pop the first value. Both threads could perform operations on the same slot index if the ``try_emplace`` thread does not observe the changes from the ``try_pop`` thread in the correct order (slot.copy must be before `head_and_free_cnt_` update). This will maybe cause the ``try_pop`` to return an incorrect value.  


`try_pop(T& v)`

On every function call, the current ``tail_`` is taken and it's checked for corruption (this check may not be sufficient). If the check fails kQueueStateCorrupt is returned. If the check succeeds, a slot index can be calculated and a ``slot.turn`` load with std::memory_order_acquire should be performed at that specific index. After the ``turn`` is loaded, it is checked for corruption (this check may not be sufficient). If the ``turn`` check fails kQueueStateCorrupt is returned. If it succeeds, a comparison between the ``turn`` value and ``tail_`` Sequence value is done. If the comparison fails it could mean several things(currently kQueueEmpty is returned):

    * the Queue is empty

    * there is a corruption of ``tail_`` that was not detected by E2E

    * there is a corruption of ``turn`` that was not detected by E2E

If the ``turn`` comparison succeeds, we can copy the ``storage`` from the slot index into ``v``. The copy into ``v`` could also fail in case the ``payloadCnt`` is out of bounds, and kQueuePayloadCorrupt is returned (in this case tail is still incremented to next_tail). After the storage copy, the tail is incremented to the next_tail. The store operation of the ``tail_`` has to happen with memory order release, to make sure previous loads related to copying the slot are finished. Otherwise there is a risk of a thread in ``try_emplace`` overriding a part of the slot, before it is copied.

Also, investigation was done to see if ``slot.turn`` can be loaded with std::memory_order_relaxed, but there is a situation where it is required that the ``try_pop`` thread must observe the operations in the correct order from the ``try_emplace`` thread. This issue occurs every time the Queue is empty(``tail_`` Sequence Value == ``head_and_free_cnt_`` Sequence Value ), and a ``try_emplace`` and a ``try_pop`` are done at the same time which will cause the same slot index to be used

**Possible issues**

    * Although there are E2E checks for ``head_and_free_cnt_``, ``tail_`` and ``turn``, the values can be corrupted in such a way that the checks still return true

    * Wrong error can be returned from ``try_pop`` if the `slot.turn.load().get() == tail_and_read_cnt.seq()` is not true. This can be a sign that there is a corruption with the counters, and not an empty Queue.

**Mitigate ``head_and_free_cnt_``, ``tail_`` and ``turn`` corruptions that are not detected by E2E**

Possible issues:

    * A. Only ``head_and_free_cnt_`` Sequence value is corrupted, ``tail_`` is Ok

    * B. Only ``head_and_free_cnt_`` Counter value is corrupted, ``tail_`` is Ok

    * C. Both ``head_and_free_cnt_`` Sequence and Counter are corrupted, ``tail_`` is Ok

    * D. Only ``tail_`` Sequence value is corrupted, ``head_and_free_cnt_`` is OK

    * E. Only ``tail_`` Counter value is corrupted, ``head_and_free_cnt_`` is OK`

    * F. Both ``tail_`` Sequence and Counter are corrupted, ``head_and_free_cnt_`` is Ok`

    * G. One of ``head_and_free_cnt_`` Sequence or Counter is corrupted, of ``tail_`` Sequence is corrupted

    * H. Both ``head_and_free_cnt_`` Sequence and Counter are corrupted,  ``tail_`` Sequence is corrupted`

Some of the above issues can be detected with the below formula:

(static_cast<uint16_t>(head Sequence - tail Sequence) <= N) && ((head Sequence - tail Sequence) + head Counter + tail Counter == N) && (tail Sequence % (N / 4) == tail Counter)

The formula can be applied only in ``try_pop``, and it should always return turn if the values are not corrupted (no matter of the loaded head - it doesn't matter if in the meantime there was a ``try_emplace`` that modified the head). The formula can fully detect issues A, B, D, E and G, and it will partially detect issues C, F and H. In the case of C, F and H the head and tail could still be corrupted in such a way that it simulates next heads or previous heads, and next tails or previous tails.

Example:

Let's assume N is 64, and there are 30 ``try_emplace`` followed by 17 ``try_pop``. In the end the values will look like this:

+--------+----------+---------+
|        | Sequence | Counter |
+========+==========+=========+
| head   |    30    |    50   |
+--------+----------+---------+
| tail   |    17    |    1    |
+--------+----------+---------+

In the normal case (Nothing is corrupted) the formula is true: (static_cast<uint16_t>(30 - 17) <= 64) && ((30 - 17) + 50 + 1 == 64) && (17 % (64 / 4) == 1)

To simulate case A. let's assume head Sequence changed from 30 to 31, in this case the formula will be false because of ((31 - 17) + 50 + 1 == 64)

To simulate case B. let's assume head Counter changed from 50 to 49, in this case the formula will be false because of ((30 - 17) + 49 + 1 == 64)

To simulate case D. let's assume tail Sequence change from 17 to 16, in this case the formula will be false because of ((30 - 16) + 50 + 1 == 64)

To simulate case E. let's assume tail Counter changed from 1 to 3, in this case the formula will be false because of ((30 - 17) + 50 + 3 == 64)

To simulate case G. let's assume head Sequence changed from 30 to 29 and tail Sequence changed from 17 to 16, in this case the formula will be false because of (16 % (64 / 4) == 1) . Another example is in case the head Counter changed from 50 to 51 and tail Counter changed from 1 to 0, again it will be false because (17 % (64 / 4) == 0).

Example of C. that cannot be detected by using the formula. Assume head Sequence changed from 30 to 31 and Counter changed from 50 to 49. If this case cannot be detected, ``try_emplace`` will overwrite some slots that were not popped (cannot go behind the tail sequence because it will be detected by the formula), so some data will be lost, or it could skip some slots. If ``try_pop`` reaches a slot that was skipped it will always return kQueueEmpty (some check could be done here, if tail sequence != head sequence it means that the queue is not actually empty, but instead a corruption occurred).

Example of F. that cannot be detected by using the formula. Assume tail Sequence changed from 17 to 18 and Counter changed from 1 to 2. If this case cannot be detected, ``try_pop`` can pop the same slots again or it could jump several slots forward (but not past the head sequence because it will be detected by the formula) and some data will be lost. I think with some changes to the ``slot.turn`` this can be detected. By changing the slot.turn to a uint32_t, we could have a reserved value for unused slots. After we pop a slot, we can mark it as unused, and in case the tail jumps backwards, we can see that the slot is marked as unused - which could mean either kQueueEmpty or corruption, but as stated previously if tail sequence != head sequence it actually means corruption. If the tail jumps forward, we can detect it when the head will reach the slots that were not popped, because they will not be marked as unused slots.

Example of H. that cannot be detected by using the formula. Assume that there is a combination between C. and F.

There are still some C, F and H cases that can be still be detected by using the formula. Assume that head Sequence changed from 30 to 31 and Counter changed from 50 to 51, in this case the formula will be false because ((31 - 17) + 51 + 1 == 64). Another example is in case head Sequence changed from 30 to 16 and head Counter changed from 50 to 64, in this case the formula will be false because (static_cast<uint16_t>(16 - 17) <= 64)


**Further options for additional checks**

In case more validation checks are desired or needed, one could also do a cross-check between the sequence counters of head and tail and the slots' turns they point to.
They should always be equal to exactly the head or tail value or the value reduced by N.

| The formula would be as follows:
| (slots[idx(head|tail seq)].turn == head|tail seq) || (slots[idx(head|tail seq)].turn == head|tail seq - N)

If the queue is sufficiently big, this check can be done outside of the context of any queue operations and would be an option for cyclic health checks.


**External documentation**

    * std::atomic - https://en.cppreference.com/w/cpp/atomic/atomic

    * compare_exchange_weak - https://en.cppreference.com/w/cpp/atomic/atomic/compare_exchange

    * std::memory_order - https://en.cppreference.com/w/cpp/atomic/memory_order
