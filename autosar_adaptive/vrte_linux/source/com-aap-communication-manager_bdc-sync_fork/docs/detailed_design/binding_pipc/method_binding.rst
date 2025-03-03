Method Binding Detailed Design
########################################

The method binding provides **Method Caller** classes for handling the client side in the proxy,
and **Method Executer** classes for the server side in the skeletons.

Each of this class comes in four flavors out of the combination of these properties:

- Method calls with a response or without (aka fire-and-forget)
- Serialized or unserialized data transfer
- void input and/or void output arguments

.. TODO: Check this note.
.. note:: Currently, only the serialized versions are used.

These classes are the glue code for using the pipc::rpc components for ara::com method calls.

Method Caller
************************************

Overview of method caller classes:

.. uml:: methodcaller.puml

In addition to the variants on class level, each class has internal specializations to support void input and output arguments.

Code documentation
^^^^^^^^^^^^^^^^^^

.. doxygenclass:: com::binding_pipc::MethodClientFireForget
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::MethodClient
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::MethodClientFireForgetSerialized
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::MethodClientSerialized
   :project: VRTE
   :members:


ServiceSkeleton Method Modes
*************************************

To ensure that selection of a method mode as per Adaptive AUTOSAR works, we introduce a MethodQueue and a MethodThreadPool.
Theses classes ensure that incoming method calls are queued and can be dispatched to the method caller according to the user-requested method mode, i.e. in
- polling mode (kPoll)
- event driven via callback, but single-threaded (kEventSingleThread)
- event driven via callback (kEvent)
The following diagram illustrates the static setup, as well as interaction of the new classes within a ServiceSkeleton.

.. uml:: methodmodes.puml
.. doxygenclass:: com::binding::MethodQueue
   :project: VRTE
   :members:
.. doxygenclass:: com::binding::MethodThreadPool
   :project: VRTE
   :members:



Method Executer
************************************
.. uml:: methodexecuter.puml
.. doxygenclass:: com::binding::MethodExecuterBindingFireForget
   :project: VRTE
   :members:
.. doxygenclass:: com::binding::MethodExecuterBinding
   :project: VRTE
   :members:
.. doxygenclass:: com::binding::MethodExecuterBindingFireForgetSerialized
   :project: VRTE
   :members:
.. doxygenclass:: com::binding::MethodExecuterBindingSerialized
   :project: VRTE
   :members:

Method with E2E
************************************
The following diagram illustrates the creation sequence of End-to-end protected method classes.

.. uml:: e2e_method_sequence.puml

The following diagram illustrates the settings of End-to-end protected methods.

.. uml:: e2e_method_config_example.puml

The following diagram illustrates the sequence of End-to-end protected method at the proxy side.

.. uml:: e2e_method_sequence_proxy.puml

The following diagram illustrates the sequence of End-to-end protected method at the skeleton side.

.. uml:: e2e_method_sequence_skeleton.puml
