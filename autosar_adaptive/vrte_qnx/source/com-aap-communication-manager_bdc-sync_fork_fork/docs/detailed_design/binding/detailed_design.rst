###########################
Detailed Design for Binding
###########################

This is a collection of classes usable for bindings.
They shall all be *independent* of any particular binding (e.g. pipc / someip).

Most notably, these are the Field binding classes, as they can be used in a generic fashion for any binding.


Fields
**********************************
.. uml:: fields.puml
.. doxygenclass:: com::binding::FieldPublisher
   :project: VRTE
   :members:
.. doxygenclass:: com::binding::FieldSubscriber
   :project: VRTE
   :members:
