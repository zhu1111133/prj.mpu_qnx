###################################
Detailed Design for SOME/IP Gateway
###################################


API (doxygen)
=============

**SOME/IP Gateway**

.. doxygenstruct:: com::someip::PublisherSecOC
   :project: VRTE
   :members:

.. doxygenstruct:: com::someip::SubscriberSecOC
   :project: VRTE
   :members:

..
   there seems to be an issue with doxygen with "using" declarations (see https://github.com/sphinx-doc/sphinx/issues/2745).

.. cpp:type:: com::someip::EventPublisherDelegate = internal::PublisherDelegate<pipc::pub_sub::LoanPublisher<binding::SerializedSample>>

.. cpp:type:: com::someip::EventSubscriberDelegate = internal::SubscriberDelegate<pipc::pub_sub::LoanSubscriber<const binding::SerializedSample>>

.. cpp:type:: com::someip::FieldNotifierDelegate = internal::PublisherDelegate<pipc::field::LoanPublisher<binding::SerializedSample>>

.. cpp:type:: com::someip::FieldSubscriberDelegate = internal::SubscriberDelegate<pipc::field::LoanSubscriber<const binding::SerializedSample>>

.. doxygenclass:: com::someip::Gateway
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::MethodClientDelegate
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::MethodClientFireForgetDelegate
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::MethodClientFireForgetVoidDelegate
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::MethodServerDelegate
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::MethodServerFireForgetDelegate
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::MethodServerFireForgetVoidDelegate
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::ProxyDelegate
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::Runtime
   :project: VRTE
   :members:

.. doxygenstruct:: com::someip::ServiceDeployment
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::SkeletonDelegate
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::VerificationStatusConfigurationByDataId
   :project: VRTE
   :members:

.. doxygenclass:: com::someip::VerificationStatusConfigurationByFreshnessId
   :project: VRTE
   :members:
