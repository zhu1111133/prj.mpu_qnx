Modeling Approach
=================

The *AUTOSAR adaptive platform* has been introduced when the *AUTOSAR classic platform* was already a stable and
well-established standard in the automotive domain.

And yet, the *AUTOSAR adaptive platform* is no successor of the *AUTOSAR classic platform*. Both platforms complement
each other for specific use cases that can be better implemented by one or the other platform.

In this situation, two possible approaches for modeling on the *AUTOSAR adaptive platform* could have been taken:

- The *AUTOSAR adaptive platform* is based on different principles than the *AUTOSAR classic platform*, and hence the
  modeling approach could also **decouple from the canon of the AUTOSAR classic platform as much as possible** to
  advertise the fact that the two platforms have different purposes.

  Consequentially, even if specific model elements have clear counterparts in the respective other platform, use a
  different terminology to not confuse the users of both platforms.
- Despite the undeniable differences between the two platforms, there is still a significant number of striking
  similarities that strongly encourage the **usage of existing modeling concepts** from the *AUTOSAR classic platform*,
  especially from the specification of the AUTOSAR Software-Component Template `DOC_TPS_2d_SoftwareComponentTemplate`_,
  as much as possible.

  Consequentially, the conclusion is to use the identical meta-classes for similar purposes on both platforms. It will
  then be necessary to extend some of the affected meta-classes platform specific where applicable and add constraints
  that clarify the platform-specific usage of the mentioned extensions.

Without further ado, the modeling approach for the *AUTOSAR adaptive platform* follows the second alternative.

This means, for example, that a piece of application software on the *AUTOSAR adaptive platform* shall be represented
by an ``SwComponentType<ARMetaClass_SwComponentType>``. This includes the definition of
``CompositionSwComponentType<ARMetaClass_CompositionSwComponentType>``\ s that in turn aggregate
``SwComponentPrototype<ARMetaClass_SwComponentPrototype>``\ s typed by e.g. (in case of the *AUTOSAR adaptive
platform*\ ) :ref:`AdaptiveApplicationSwComponentType<ARMetaClass_AdaptiveApplicationSwComponentType>`\ s.

The reuse of existing model-elements for the definition of the meta-model for the *AUTOSAR adaptive platform* has the
side effect that the descriptions of existing model elements may contain references to technical details that only make
sense on the *AUTOSAR classic platform*.

After all, the model elements were created when only the *AUTOSAR classic platform* existed.

These references shall be taken with a grain of salt. It is expected that readers can abstract from those details and
extract the aspects of these model elements that create relevance for the description of the *AUTOSAR adaptive
platform*.

