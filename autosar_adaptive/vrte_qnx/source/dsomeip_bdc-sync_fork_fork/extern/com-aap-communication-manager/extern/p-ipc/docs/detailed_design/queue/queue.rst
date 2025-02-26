queue
######

The queue provides the following queue types:

- PIMP Queue 
- Single Producer Single Consumer Queue (SpScQueue)
- Multiple Producer Single Consumer Queue  (MpScQueue)
- Multiple Producer Multiple Consumer Queue  (MpMcQueue)
- Multiple Producer Multiple Consumer Queue Heap  (MpMcQueueHeap)
- Single Producer Single Consumer Override Queue  (SpScOvQueue) [DeferredWriter uses it]

MpMcQueue & MpScQueue is based on Erik Rigtorp's MpMcQueue

They provide the following APIs:

- try_emplace
- try_push
- try_pop
- empty
- full

Classes
***************

**Classes of the queue:**

.. uml:: Queue_Classes.puml


Sequence Diagrams
********************

A scenario for a provider pushes to the queue and a consumer pops from it

The bellow diagram shows the SpScQueue interaction to push and pop.

.. uml:: Queue_SpScQueueInteraction.puml


API (doxygen)
**************

- `Link to PIMP Queue doxygen page <../../../doxygen/html/classpipc_1_1pimp_1_1Queue.html>`_.

- `Link to SpScQueue doxygen page <../../../doxygen/html/classpipc_1_1queue_1_1SpScQueue.html>`_.
- `Link to SpScOvQueue doxygen page <../../../doxygen/html/classpipc_1_1queue_1_1SpScOvQueue.html>`_.
- `Link to MpScQueue doxygen page <../../../doxygen/html/classpipc_1_1queue_1_1MpScQueue.html>`_.
- `Link to MpMcQueue doxygen page <../../../doxygen/html/classpipc_1_1queue_1_1MpMcQueue.html>`_.
- `Link to MpMcHeapQueue doxygen page <../../../doxygen/html/classpipc_1_1queue_1_1MpMcQueueHeap.html>`_.
- `Link to DeferredWriter doxygen page <../../../doxygen/html/classpipc_1_1queue_1_1DeferredWriter.html>`_.
