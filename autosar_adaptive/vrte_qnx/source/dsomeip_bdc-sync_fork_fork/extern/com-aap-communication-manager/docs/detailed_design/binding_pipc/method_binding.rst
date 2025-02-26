Method Binding Detailed Design
##############################

The method binding provides **Method Caller** classes for handling the client side in the proxy,
and **Method Server** classes for the server side in the skeletons.

Each of this class comes in four flavors out of the combination of these properties:

- Method calls with a response or without (aka fire-and-forget)
- Serialized or unserialized data transfer
- void input and/or void output arguments

.. TODO: Check this note.
.. note:: Currently, only the serialized versions are used.

These classes are the glue code for using the pipc::rpc components for ara::com method calls.

Method Caller
*************

Overview of method caller classes:

.. uml:: methodcaller.puml

In addition to the variants on class level, each class has internal specializations to support void input and output arguments.

Dead Method Caller (IAM)
************************

On method registration to arapipcd, the IAM lib is used to check if the component has required configured grant.
A grantDenied flag is set in the pipc::rte layer which is checked on any method call:

.. uml:: iam_method_sequence.puml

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

To ensure that selection of a method mode as per Adaptive AUTOSAR works, we introduce a MethodQueue.
This class ensures that incoming method calls are queued and can be dispatched to the method caller according to the user-requested method mode, i.e. in
- polling mode (kPoll)
- event driven via callback, but single-threaded (kEventSingleThread)
- event driven via callback (kEvent)

.. doxygenclass:: com::binding::MethodQueue
   :project: VRTE
   :members:



Method Server
************************************
.. uml:: methodexecuter.puml
.. doxygenclass:: com::binding_pipc::MethodServerFireForget
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::MethodServerBase
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::MethodServer
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::MethodServerFireForgetSerialized
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::MethodServerSerializedBase
   :project: VRTE
   :members:
.. doxygenclass:: com::binding_pipc::MethodServerSerialized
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
