#####################
COM Dynamic Behaviour
#####################

This Chapter describes the dynamic behaviour of the COM System. It includes the binaries of COM arapipcd and the someip_domain_gateway as well as the COM User Lib linked into the users binaries.
The analysed situations are from a user point direction, a global view on COM's binaries and UserLib interaction.
Thereby, the focus is on a white box analysis of the COM code to describe the internal dynamic behaviour in detail.
A whole lifecycle of the main objects is always considered, e.g. a proxy is constructed and destructed.
Not in the scope of this chapter is the dynamic behaviour of specific COM's Software Components. Those are described in the Detailed Design chapter.

To keep the huge sequences readable and understandable, diagrams, tables and textural description are used.

The following questions are described in this chapter:

1. A User constructs and destructs a proxy with an IPC binding, how is the dynamic behaviour of the included binaries Users Adaptive Application, arapipcd and someip_domain_gateway?
   - what is the sequence in a good case?
   - what are possible errors and how does COM react?

.. toctree::
    :maxdepth: 1

    proxy_constructions_dynamic_behaviour_IPC_binding/proxy_constructions_dynamic_behaviour_IPC_binding.rst

2. A User constructs and desctructs a skeleton with an IPC binding, how is the dynamic behaviour of the included binaries Users Adaptive Application, arapipcd and someip_domain_gateway?
   - what is the sequence in a good case?
   - what are possible errors and how does COM react?
   
.. toctree::
    :maxdepth: 1

    skeleton_constructions_dynamic_behaviour_IPC_binding/skeleton_constructions_dynamic_behaviour_IPC_binding.rst

3. Possible failure modes when receiving an Event.
   - what is the sequence in a good case?
   - what are possible errors and how does COM react?

.. toctree::
    :maxdepth: 1

    receive_event_dynamic_behaviour_IPC_binding/receive_event_dynamic_behaviour_IPC_binding.rst
