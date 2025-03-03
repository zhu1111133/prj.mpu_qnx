***********************************
Cross-FunctionalCluster interaction
***********************************

.. sw_req:: Semantics of FunctionalClusterInteractsWithFunctionalClusterMapping
   :id: PER_TPS_MANI_03268
   :status: in clarification
   :safety_level: QM
   :securityrelevant: True
   :satisfied_by: SC_PER_ARA_PER

   Abstract meta-class
   :ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`
   provides an anchor for the specification of interaction between two functional clusters.

   The identification of the interaction use case towards the functional cluster implementation is done by using an
   *InstanceSpecifier* of the concrete subclass of
   :ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`
   that is used to define the concrete interaction.

   (`RS_MANI_00023`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03268

      <Verification criteria text>

.. _`FunctionalClusterInteractsWithFunctionalClusterMapping Overview`:

.. .. figure:: img/AR_Metamodel_DOC_FunctionalClusterInteractsWithFunctionalClusterMapping.png

..    FunctionalClusterInteractsWithFunctionalClusterMapping Overview


.. _Table__AR_MetaModel_FunctionalClusterInteractsWithFunctionalClusterMapping:

   +----------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Class**      | **FunctionalClusterInteractsWithFunctionalClusterMapping**\                                                                |
   |                | _`ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping` (abstract)                                           |
   +================+============================================================================================================================+
   | **Package**    | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::CryptoDeployment                                         |
   +----------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Note**       | This meta-class identifies a relation between functional clusters on the adaptive platform such one functional cluster     |
   |                | can call APIs of the other functional cluster.                                                                             |
   |                |                                                                                                                            |
   |                | **Tags:**\ atp.Status=draft                                                                                                |
   +----------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Base**       | ``ARElement<ARMetaClass_ARElement>``, ARObject, CollectableElement,  ``Identifiable<ARMetaClass_Identifiable>``,           |
   |                | MultilanguageReferrable,    ``PackageableElement<ARMetaClass_PackageableElement>``,                                        |
   |                | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                  |
   |                |                                                                                                                            |
   |                | ``ARElement<ARMetaClass_ARElement>``, ARObject, CollectableElement,  ``Identifiable<ARMetaClass_Identifiable>``,           |
   |                | MultilanguageReferrable,    ``PackageableElement<ARMetaClass_PackageableElement>``,                                        |
   |                | :ref:`Referrable<ARMetaClass_Referrable>`, ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``              |
   +----------------+----------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses** |                                                                                                                            |
   |                |                                                                                                                            |
   |                | ``ArtifactChecksumToCryptoProviderMapping<ARMetaClass_ArtifactChecksumToCryptoProviderMapping>``\ ,                        |
   |                | ``ComCertificateToCryptoCertificateMapping<ARMetaClass_ComCertificateToCryptoCertificateMapping>``\ ,                      |
   |                | ``ComKeyToCryptoKeySlotMapping<ARMetaClass_ComKeyToCryptoKeySlotMapping>``\ ,                                              |
   |                | ``ComSecOcToCryptoKeySlotMapping<ARMetaClass_ComSecOcToCryptoKeySlotMapping>``\ ,                                          |
   |                | :ref:`PersistencyDeploymentElementToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentElementToCryptoKeySlotMapping>`, |
   |                | :ref:`PersistencyDeploymentToCryptoKeySlotMapping<ARMetaClass_PersistencyDeploymentToCryptoKeySlotMapping>`,               |
   |                | :ref:`PersistencyDeploymentToDltLogSinkMapping<ARMetaClass_PersistencyDeploymentToDltLogSinkMapping>`,                     |
   |                | ``TimeBaseProviderToPersistencyMapping<ARMetaClass_TimeBaseProviderToPersistencyMapping>``                                 |
   +----------------+------------------------------------------------------------------------------------------+-----------+----------+----------+
   | **Attribute**  | **Type**                                                                                 | **Mult.** | **Kind** | **Note** |
   +----------------+------------------------------------------------------------------------------------------+-----------+----------+----------+
   | --             | --                                                                                       | --        | --       | --       |
   +----------------+------------------------------------------------------------------------------------------+-----------+----------+----------+

.. _`Example for the usage of FunctionalClusterInteractsWithFunctionalClusterMapping`:

.. .. figure:: img/AR_Metamodel_DOC_FCInteraction_SecOCExample.png

.. Example for the usage of :ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`

In case of an application the model-path to an :ref:`PortPrototype<ARMetaClass_PortPrototype>` that is referencing a
specific ``PortInterface<ARMetaClass_PortInterface>`` defines the *InstanceSpecifier* that is used as identification
towards the functional cluster implementation.

In case of a FunctionalCluster interaction the :ref:`PortPrototype<ARMetaClass_PortPrototype>` is not available.
Therefore the path to a mapping element that is derived from
:ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`
is used to define the *InstanceSpecifier* that is used in the API call.

The following figure shows the supported
:ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`
subclasses that are available in the model.

The following `Example for the usage of FunctionalClusterInteractsWithFunctionalClusterMapping`_ shows an example for
the usage of
:ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`.
In this example, the Service Instance Manifest describes a configuration for a
`ProvidedSomeipServiceInstance<ARMetaClass_ProvidedSomeipServiceInstance>` that contains an *Event* that is
protected by SecOC.

Inside of the Service Instance Manifest the \`\`RadarServiceBrakeEventKeyId'' represents the
:ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`
that is located in the ``ARPackage<ARMetaClass_ARPackage>`` \`\`FCInteractions''.

These two elements in the manifest define the *InstanceSpecifier* \`\`\ FCInteractions\ RadarServiceBrakeEventKeyId''
that is used in the Crypto API call from the Communication Management. This *InstanceSpecifier* is resolved to a
concrete :ref:`CryptoKeySlot<ARMetaClass_CryptoKeySlot>` with the information that is available in the Crypto
Deployment.

.. include:: TPS_ManifestSpecification__chap_3a_PersistencyDeploymentToCryptoKeySlotMapping.rst.inc


.. include:: TPS_ManifestSpecification__chap_3a_PersistencyDeploymentElementToCryptoKeySlotMapping.rst.inc


.. include:: TPS_ManifestSpecification__chap_3a_PersistencyDeploymentToDltLogSinkMapping.rst.inc

