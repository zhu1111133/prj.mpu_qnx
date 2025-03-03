Requirements
=====================================================

.. warning::
  TODO: We need to rework these

The following p-ipc top-level requirements shall serve as **mindset shapers** for further breakdown.
The majority of these requirements are known implicitly. However, stating the requirements explicitly semi-formalized shall:

1. Create a baseline to outline goals for customer acquisitions. The non-functional requirements implicitly outline the product strategy to:

  * reduce the effort when using p-ipc in a safety-relevant context
  * use p-ipc in many different customer projects as "software as a product"

2. Create a rationale where design desicions and safety manual assumptions can be anchored.
3. Develop a common mindset among p-ipc developers and users.

.. need:: p-ipc shall be developed as a Safety-element-out-of-Context (SEooC) / safety platform.
  :id: PIPC_REQ_0001
  :status: agreed
  :tags: driver;ASIL;non-functional

  An appropriate design as a SEooC simplifies the use of p-ipc in different customer projects. It sets a clear context and avoids feature creep.

.. need:: Safety assessment effort of p-ipc for individual projects shall be reduced to a minimum.
  :id: PIPC_REQ_0002
  :status: agreed
  :tags: driver;ASIL;non-functional

  The middleware platform as a SEooC shall be assessed for the assumed use cases and safety goals once.

.. need:: p-ipc shall be usable in a highly automated and autonomous driving (SAE L3+) context with safety-related availability (SaRA) requirements.
  :id: PIPC_REQ_0003
  :status: agreed
  :tags: driver;ASIL;non-functional

  Fail-operational requirements have implications on the middleware. 
  Single-point-of-failures (SPoFs) due to central low integrity components may violate SaRA requirements. 
  Decomposition is not always a valid option and often interferes with performance requirements.

.. need:: p-ipc shall be developed according to an ASIL D compliant development process.
  :id: PIPC_REQ_0004
  :status: agreed
  :tags: driver;ASIL;non-functional

  Highest safety integrity is a unique-selling-point. It simplifies the integration of p-ipc in safety-relevant context having highest safety integrity requirements.
  Highest safety integrity by fault prevention and avoidance is the primary step for p-ipc.

.. need:: p-ipc shall enable highest performance data exchange within security and safety boundaries for use cases such as highly automated driving.
  :id: PIPC_REQ_0005
  :status: agreed
  :tags: driver;non-functional

.. need:: p-ipc shall support the 1:1 and 1:n communication pattern.
  :id: PIPC_REQ_0006
  :status: agreed
  :tags: driver;functional

  1:1 and 1:n are typical communication patterns for event sample distribution: One sender provides event samples to one or multiple consumers.

.. need:: p-ipc shall support a n:1 communication pattern.
  :id: PIPC_REQ_0009
  :status: agreed
  :tags: driver;functional

  This functional requirement is stated to be able to build features such as remote procedure calls (RPC) or error reporting on top of p-ipc.

.. need:: p-ipc shall support a 1:1:1 communication pattern.
  :id: PIPC_REQ_0010
  :status: agreed
  :tags: driver;functional

  The 1:1:1 communication pattern is used for use cases such as updating a small part of a large structure & "pass on the write permission".

.. need:: p-ipc shall support runtime configuration of resources.
  :id: PIPC_REQ_0011
  :status: agreed
  :tags: driver;functional

.. need:: p-ipc shall support the following target operating systems: Linux, QNX.
  :id: PIPC_REQ_0007
  :status: agreed
  :tags: driver;functional

  QNX is the main operating system for the use of p-ipc in productive, safety-related context up to highest safety integrity level.
  p-ipc under Linux shall be used for prototyping feature development & recompute.
  If Linux as an OS is used in productive embedded, safety-related context, appropriate Assumptions of Use will need to be stated in the safety manual of p-ipc.

.. need:: p-ipc shall support the exchange of data between applications of different safety integrity level (mixed criticality) with minimal effort.
  :id: PIPC_REQ_0008
  :links: PIPC_REQ_0002
  :status: agreed
  :tags: driver;ASIL;non-functional

  This non-functional requirement is stated that explicitly to achieve the following goals:

    1. low process effort to realize mixed-criticality
    2. low computing resource usage when deploying mixed-criticality SW with p-ipc
    3. make sure that the mixed-criticality use case is considered directly in the architecture and design phase of p-ipc.

extract from the Excel table
----------------------------
.. need:: Prevent access to other address space
  :id: DR_0001
  :status: open
  :tags: driver;ASIL
       
  An application process accesses data outside it's own address space. The application process is terminated.

.. need:: Access to sinks and sourcess
  :id: DR_0002
  :status: open
  :tags: driver, security
       
  Processes can only read data from sources or write data to sinks which they are authorized for.

.. sw_req:: Throughput
  :id: DR_0003
  :status: new
  :tags: driver;performance
  :satisfied_by: SC_PIPC_PUB_SUB
 
  Intended use for the middleware are applications that send huge messages of up to > 100MB per message. Message latency shall not depend on the message size.
  
  .. verify:: PIPC measurements show on embedded hardware that messages >100MB per message can be sent with a frequency of >10/ms.
    :id: VC_PIPC_0003
  
    PIPC measurements show on embedded hardware that messages >100MB per message can be sent with a frequency of >10/ms.

.. sw_req:: Latency
  :id: DR_0004
  :status: new
  :tags: driver;performance
  :satisfied_by: SC_PIPC_PUB_SUB

  Intended use for the middleware are applications sending many messages (>10/ms). >50msg per ms shall be processed in total on a Pegasus board (QNX).

  .. verify:: PIPC measurements show on embedded hardware that >10/ms messages can be sent.
    :id: VC_PIPC_0004
  
    PIPC measurements show on embedded hardware that >10/ms messages can be sent.

.. need:: mixed ASIL latency
  :id: DR_0005
  :status: open
  :tags: driver;performance

  Intended use for the middleware are applications implemented by inhomogenous integrity levels (mixed ASIL). Communication latency shall not depend on integrity rating of communication endpoints.

.. need:: available buffers
  :id: DR_0006
  :status: open
  :tags: driver;robustness

 
  An application needs to send a specified message. Unless the application itself has a defect, or there is a configuration error, the application can always acquire a TX shared payload buffer. (no other process can starve the application from buffers)

.. need:: terminated application
  :id: DR_0007
  :status: open
  :tags: driver;robustness


  An application process malfunctions. The middleware shall stop all defective communication relations. Non-defective communication shall continue unhindered. Buffers in use by the malfunctioning process shall be returned. Buffers originating from the terminated process and in use by a subscriber shall stay valid. Buffers shall be reused after the process is restarted and shall not leak.
  This is about 2 partitions: The defective one is as large as necessary (but as small as possible) The non defective one is as large as possible and operates as normal.

.. need:: rouge sender
  :id: DR_0008
  :status: open
  :tags: driver;robustness

  A sender processes writes data after it sent it. The application segfaults.

Free floating requirements
----------------------------
.. sw_req:: Facilitate the implementation of ara::com style (AUTOSAR Adaptive) events with pipc
  :id: PIPC_REQ_0100
  :status: new
  :tags: product_required
  :satisfied_by: SC_PIPC_PUB_SUB

  Make sure that pipc implements a pub_sub communication pattern such that ara::com style events of
  AUTOSAR Adaptive can be easily implemented on top of pipc.

  .. verify:: In context of ara::com, an event as a piece of data can be sent to multiple subscribers using the pipc pub_sub style communication pattern.
    :id: VC_PIPC_0100
  
    An event as a piece of data can be sent to multiple subscribers using the pipc pub_sub style communication pattern in the context of
    ara::com verified by code review.
