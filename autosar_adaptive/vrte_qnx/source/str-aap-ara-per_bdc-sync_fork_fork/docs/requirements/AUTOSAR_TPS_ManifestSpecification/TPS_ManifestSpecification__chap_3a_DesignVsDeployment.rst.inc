Design vs. Deployment
=====================


.. _chap_3a_DesignDeploymentOverview:

Overview
--------

Despite the name, this document contains the description of model elements that are clearly bound to a *design*
workflow **and** model elements that have a strong relation to the *deployment* aspect.

Model elements discussed in this document are either related to *design* or *deployment*, there is no overlap between
the two groups.

Model elements that are related to *deployment* will be used in models that are uploaded to a target platform, see
[:need:`PER_TPS_MANI_01000`]. These model elements are mainly described in sections of this document where the term
\`\`Manifest'' is part of the section title.


Relation between Design and Deployment Models
---------------------------------------------

Please note that in many cases the part of the meta-model related to *deployment* reflects a similar modeling in the
*design* domain, e.g. the definition of E2E profile parameters.

There is currently no clearly defined preference about how the relation between *design* and *deployment* may impact a
concrete development project. The following scenarios for the example of *E2E properties* might occur:

- An OEM delivers the description of ``AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>``\ s
  including the definition of *E2E properties*.

  It is safe to assume that subsequent processing of the model shall take the *E2E properties* as granted and develop the
  software with respect to the given properties.
- Software exists that has defined *E2E properties* by means of *ComSpec*\ s. For various reasons, it may happen that the
  software cannot be updated and therefore takes the \`\`lead'' in terms of the definition of *E2E properties*.

  The definition of ``AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>``\ s may then have
  to respect the existing modeling on the software side.

- It could also happen that existing definitions can be **partly** overwritten by engineers who **really** know what they
  are doing.

In addition, it should be noted that some model elements are used in both design and deployment steps of the workflow,
which is another indication that the border between design and deployment is not as easily defined as on the *AUTOSAR
classic platform*.

In contrast, other model elements described in this document that are part of the content that gets uploaded to the
target platform have direct counterparts on the design level.

One example for such a relation is the definition of ``ProcessDesign<ARMetaClass_ProcessDesign>`` and
:ref:`Process<ARMetaClass_Process>`. In these cases it would be easier to draw the line between design and deployment
aspects of the model.

A consequence of the (at least intended) separation between design and deployment model elements is that content that
is primarily related to design objects needs to be duplicated on the deployment level as a measure to keep the actual
manifest content as lean as possible.

For example, if a deployment element needs to refer to a :ref:`PortPrototype<ARMetaClass_PortPrototype>` and
information from e.g. the *ComSpec* attached to the :ref:`PortPrototype<ARMetaClass_PortPrototype>` is required in the
manifest to properly define the intended semantics, then the owner of the
:ref:`PortPrototype<ARMetaClass_PortPrototype>` (i.e. a `SwComponentPrototype<ARMetaClass_SwComponentPrototype>`
typed by an ``SwComponentType<ARMetaClass_SwComponentType>`` ) would also have to appear in the manifest.

It is obvious that, this way, the entire software model would make it into the manifest and inflate the manifest
content unnecessarily.

However, in such a situation, there is a tendency to duplicate model content from the design domain in the deployment
to at least keep the manifest content as compact as possible.

There are cases, however, where the mere existence of a reference into the design model is already representing
valuable information. References that expose this capability are decorated with the stereotype «atpUriDef».

Specifically, it is possible for the software on the platform to derive the value of an *InstanceSpecifier* from the
content of an *instanceRef* decorated with «atpUriDef». This is a very important mechanism for the platform software to
interact with the application layer.

Another example is the definition of the ``phmcheckpoint.checkpointid`` in the context of the configuration of the
Platform Health Manager.

The modeling of the PHM interaction on the application layer involves the definition of the value of the
``PhmCheckpoint<ARMetaClass_PhmCheckpoint>.phmcheckpoint.checkpointid`` and the PortPrototype where a specific
``PhmCheckpoint<ARMetaClass_PhmCheckpoint>.phmcheckpoint.checkpointid`` is used is identified by means of a
reference stereotyped as «atpUriDef».

And because the target of the reference is not necessarily existing on the platform, the
``SupervisionCheckpoint<ARMetaClass_SupervisionCheckpoint>.supervisioncheckpoint.checkpointid`` is replicated
in the manifest model so that the platform software has access to this important piece of information (this aspect is
also explained in Figure ``Example how IDs have to be in sync``\ ).


Structure of the document
-------------------------

The structure of the document maps to the division between *design* and *deployment* such that the *design* aspect is
mostly described in sections `Application Design`_, ``Diagnostic Design``, ``System Design``, ``Sub-System Design``, and
most of ``Signal-based communication``.

In contrast, chapters :ref:`Machine Manifest<chap_3a_MachineManifest>`, ``Execution Manifest<chap_3a_executionManifest>``\ ,
`Platform Module Development`_, ``Service Instance Manifest<chap_3a_ServiceInstanceManifest>``\ , ``Signal-based Deployment``\ , `Cross-FunctionalCluster interaction`_,
and ``Software Distribution<chap_3a_SoftwareDistribution>`` focus on *deployment*\ -related content.

