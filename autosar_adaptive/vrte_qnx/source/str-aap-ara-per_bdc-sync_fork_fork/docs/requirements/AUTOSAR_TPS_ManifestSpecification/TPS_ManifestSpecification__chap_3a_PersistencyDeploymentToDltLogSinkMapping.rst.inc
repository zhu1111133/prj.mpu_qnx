PersistencyDeploymentToDltLogSinkMapping
========================================

.. sw_req:: Semantics of PersistencyDeploymentToDltLogSinkMapping
   :id: PER_TPS_MANI_03276
   :status: rejected
   :reject_reason: This will be handled by DLT functional cluster, but is kept here since it refers to persistency.
   :safety_level: QM
   :securityrelevant: False

   The meta-class :ref:`PersistencyDeploymentToDltLogSinkMapping<ARMetaClass_PersistencyDeploymentToDltLogSinkMapping>`
   provides an anchor for the specification of interaction between the Persistency FunctionalCluster and Log & Trace and
   is used to map a :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` defined in Persistency to a
   ``DltLogSink<ARMetaClass_DltLogSink>`` defined in the
   ``LogAndTraceInstantiation<ARMetaClass_LogAndTraceInstantiation>``.

   (`RS_MANI_00023`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03276

      <Verification criteria text>


.. _Table__AR_MetaModel_PersistencyDeploymentToDltLogSinkMapping:

   +------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                | **PersistencyDeploymentToDltLogSinkMapping**\ _`ARMetaClass_PersistencyDeploymentToDltLogSinkMapping`                                                             |
   +==========================================================================================+===================================================================================================================================================================+
   | **Package**                                                                              | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::LogAndTrace                                                                                     |
   +------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                 | This meta-class represents the ability to define a mapping between the PersistencyDeployment and a DltLogSink.                                                    |
   |                                                                                          |                                                                                                                                                                   |
   |                                                                                          | **Tags:**                                                                                                                                                         |
   |                                                                                          |                                                                                                                                                                   |
   |                                                                                          | atp.Status=draft                                                                                                                                                  |
   |                                                                                          |                                                                                                                                                                   |
   |                                                                                          | atp.recommendedPackage=FCInteractions                                                                                                                             |
   +------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                 | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,      ``Identifiable<ARMetaClass_Identifiable>``                                                |
   |                                                                                          | MultilanguageReferrable,      ``PackageableElement<ARMetaClass_PackageableElement>``                                                                              |
   |                                                                                          | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                         |
   |                                                                                          |                                                                                                                                                                   |
   |                                                                                          | ``ARElement<ARMetaClass_ARElement>`` ARObject, CollectableElement,                                                                                                |
   |                                                                                          | :ref:`FunctionalClusterInteractsWithFunctionalClusterMapping<ARMetaClass_FunctionalClusterInteractsWithFunctionalClusterMapping>`,                                |
   |                                                                                          | ``Identifiable<ARMetaClass_Identifiable>`` MultilanguageReferrable,                                                                                               |
   |                                                                                          | ``PackageableElement<ARMetaClass_PackageableElement>`` :ref:`Referrable<ARMetaClass_Referrable>`,                                                                 |
   |                                                                                          | ``UploadablePackageElement<ARMetaClass_UploadablePackageElement>``                                                                                                |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------+
   | **Attribute**                                                                            | **Type**                                                        | **Mult.** | **Kind** | **Note**                                                                 |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------+
   | dltContext\ _`PersistencyDeploymentToDltLogSinkMapping.dltContext`                       | ``DltContext<ARMetaClass_DltContext>``                          | 0..1      | ref      | Reference to the DltContext to which this mapping belongs.               |
   |                                                                                          |                                                                 |           |          |                                                                          |
   |                                                                                          |                                                                 |           |          | **Tags:**\ atp.Status=draft                                              |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------+
   | logSink\ _`PersistencyDeploymentToDltLogSinkMapping.logSink`                             | ``DltLogSink<ARMetaClass_DltLogSink>``                          | 0..1      | ref      | Reference to the DltLogSink to which the PersistencyDeployment is mapped |
   |                                                                                          |                                                                 |           |          |                                                                          |
   |                                                                                          |                                                                 |           |          | **Tags:**\ atp.Status=draft                                              |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------+
   | persistencyDeployment\ _`PersistencyDeploymentToDltLogSinkMapping.persistencyDeployment` | :ref:`PersistencyDeployment<ARMetaClass_PersistencyDeployment>` | 0..1      | ref      | This reference represents the mapped PersistencyDeployment.              |
   |                                                                                          |                                                                 |           |          |                                                                          |
   |                                                                                          |                                                                 |           |          | **Tags:**\ atp.Status=draft                                              |
   +------------------------------------------------------------------------------------------+-----------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------+

.. .. _`Mapping of PersistencyDeployment to DltLogSink`:

.. .. figure:: img/AR_Metamodel_DOC_PersistencyDeploymentToDltLogSinkMapping.png

..    Mapping of PersistencyDeployment to DltLogSink

