***************************
Platform Module Development
***************************

IAM configuration
=================

The definition of the deployment for the *Identity and Access Manager* represents the creation of actual grants, as opposed to the definition of grants on design level.

One important aspect of the modeling on deployment level is that it is not intended to include a large portion of the design model. The goal is to keep the deployment part as self-contained as possible.

While this approach represents a significant benefit for the size of deployment models it also creates some sort of disconnect between design and deployment. In other words, the connection of the modeling of a specific **Grant** to the respective intent in the design model is not immediately obvious.

To mitigate this issue, AUTOSAR introduced the :ref:`GrantDesign<ARMetaClass_GrantDesign>` that in turn allows for the identification of the corresponding intent modeling. When loading the design model and deployment model together into a suitable tool it would still be possible to run an analysis in terms of completeness of the overall IAM configuration.

The enforcement of access restrictions is not mandatory for a :ref:`Machine<ARMetaClass_Machine>`. Therefore, the existence of a **Grant** by itself is not sufficient to activate the IAM mechanisms.

.. _`Modeling of the IamModuleInstantiation`:

.. figure:: img/AR_MetaModel_DOC_IamModuleinstantiation.png
   
   Modeling of the :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`
   
.. stake_req:: Semantics of a Grant depends on the existence of IamModuleInstantiation
   :id: STK_CONSTR_1695
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED

   .. note:: High Priority
   
   The existence of **Grant**\ s shall only be enforced if in the context of the enclosing :ref:`Machine<ARMetaClass_Machine>` an :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` has been defined and is referencing the **Grant**.

.. stake_req:: ComGrants referencing DDS Service Instances
   :id: STK_CONSTR_3677
   :status: rejected
   :safety_level: QM
   :securityrelevant: false
   :reject_reason: Delegated to STUDIO
   :tags: DELEGATED

   .. note:: Low Priority, DDS is not supported 
   
   :ref:`ComGrant<ARMetaClass_ComGrant>`\ s associated with :ref:`DdsProvidedServiceInstance<ARMetaClass_DdsProvidedServiceInstance>`\ s or :ref:`DdsRequiredServiceInstance<ARMetaClass_DdsRequiredServiceInstance>`\ s via the **ComGrant.serviceInstance** attribute shall not be referenced by :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>`.\ **IamModuleInstantiation.grant**, since access control in the DDS Network Binding is delegated to DDS Security.

Further information about DDS Security can be found in section **Secure Communication over DDS**.


Com Grant Deployment
--------------------

.. stake_req:: Semantics of meta-class ComFieldGrant
   :id: STK_TPS_MANI_01237
   :status: accepted
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Only implemented for UserDefinedService (IPC)
   
   Meta-class :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` shall be used to award access to a given **ServiceInterface.field** (identified by means of the reference to meta-class :ref:`ServiceFieldDeployment<ARMetaClass_ServiceFieldDeployment>` in the role `ComFieldGrant.serviceDeployment`_\ ) in the context of a given :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` referenced in the role **ComGrant.serviceInstance**.
   
   (**RS_MANI_00060**)

In other words, if a given :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` and the respective :ref:`ServiceFieldDeployment<ARMetaClass_ServiceFieldDeployment>` are not referenced from a :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` and an :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` exists **then this specific communication shall be suppressed**.


.. _Table__AR_MetaModel_ComFieldGrant:
   
   +-------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                             | **ComFieldGrant**\ _`ARMetaClass_ComFieldGrant`                                                                                                                                                                                                                                                                             |
   +=======================================================+=============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                           | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::IdentityAccessManagement                                                                                                                                                                                                                                  |
   +-------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                              | This meta-class represents the ability to grant access to a ServiceInterface.field.                                                                                                                                                                                                                                         |
   |                                                       |                                                                                                                                                                                                                                                                                                                             |
   |                                                       | **Tags:**                                                                                                                                                                                                                                                                                                                   |
   |                                                       |                                                                                                                                                                                                                                                                                                                             |
   |                                                       | atp.Status=draft                                                                                                                                                                                                                                                                                                            |
   |                                                       |                                                                                                                                                                                                                                                                                                                             |
   |                                                       | atp.recommendedPackage=Grants                                                                                                                                                                                                                                                                                               |
   +-------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                              | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                      |
   |                                                       |                                                                                                                                                                                                                                                                                                                             |
   |                                                       | **ARElement**, ARObject, CollectableElement, :ref:`ComGrant<ARMetaClass_ComGrant>`, **Grant**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                    |
   +-------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                         | **Type**                                                                                                                                                 | **Mult.** | **Kind** | **Note**                                                                                                                                  |
   +-------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | design\ _`ComFieldGrant.design`                       | :ref:`ComFieldGrantDesign<ARMetaClass_ComFieldGrantDesign>`                                                                                              | 0..1      | ref      | This reference identifies the ComFieldGrantDesign that the enclosing ComFieldGrant was created from.                                      |
   |                                                       |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                       |                                                                                                                                                          |           |          | **Stereotypes:** atpUriDef                                                                                                                |
   |                                                       |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                       |                                                                                                                                                          |           |          | \ **Tags:**\ atp.Status=draft                                                                                                             |
   +-------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | role\ _`ComFieldGrant.role`                           | :ref:`FieldAccessEnum<ARMetaClass_FieldAccessEnum>`                                                                                                      | 1         | attr     | This attribute provides the ability to further specify the access to the ServiceInterface.field.                                          |
   |                                                       |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                       |                                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                                                                               |
   +-------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | serviceDeployment\ _`ComFieldGrant.serviceDeployment` | :ref:`ServiceFieldDeployment<ARMetaClass_ServiceFieldDeployment>`                                                                                        | 1         | ref      | This reference identifies the applicable deployment within the context of an AdaptivePlatformServiceInstance for which the grant applies. |
   |                                                       |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                       |                                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                                                                               |
   +-------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+

.. _`Modeling of the ComFieldGrant`:

.. figure:: img/AR_MetaModel_DOC_ComGrantFieldDeployment.png
   
   Modeling of the :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`
   
.. stake_req:: Semantics of meta-class ComMethodGrant
   :id: STK_TPS_MANI_01238
   :status: accepted
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Only implemented for UserDefinedService (IPC)
   
   Meta-class :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>` shall be used to clear the call of a given **ServiceInterface.method** (identified by means of the reference to meta-class :ref:`ServiceMethodDeployment<ARMetaClass_ServiceMethodDeployment>` in the role `ComMethodGrant.serviceDeployment`_\ ) in the context of a given :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` referenced in the role **ComGrant.serviceInstance**.
   
   (**RS_MANI_00060**)

In other words, if a given :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` and the respective :ref:`ServiceMethodDeployment<ARMetaClass_ServiceMethodDeployment>` are not referenced from a :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>` and an :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` exists **then this specific communication shall be suppressed**.


.. _Table__AR_MetaModel_ComMethodGrant:
   
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                              | **ComMethodGrant**\ _`ARMetaClass_ComMethodGrant`                                                                                                                                                                                                                                                                           |
   +========================================================+=============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                            | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::IdentityAccessManagement                                                                                                                                                                                                                                  |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                               | This meta-class represents the ability to grant access to a ServiceInterface.method.                                                                                                                                                                                                                                        |
   |                                                        |                                                                                                                                                                                                                                                                                                                             |
   |                                                        | **Tags:**                                                                                                                                                                                                                                                                                                                   |
   |                                                        |                                                                                                                                                                                                                                                                                                                             |
   |                                                        | atp.Status=draft                                                                                                                                                                                                                                                                                                            |
   |                                                        |                                                                                                                                                                                                                                                                                                                             |
   |                                                        | atp.recommendedPackage=Grants                                                                                                                                                                                                                                                                                               |
   +--------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                               | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                      |
   |                                                        |                                                                                                                                                                                                                                                                                                                             |
   |                                                        | **ARElement**, ARObject, CollectableElement, :ref:`ComGrant<ARMetaClass_ComGrant>`, **Grant**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                    |
   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                          | **Type**                                                                                                                                                 | **Mult.** | **Kind** | **Note**                                                                                                                                  |
   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | design\ _`ComMethodGrant.design`                       | :ref:`ComMethodGrantDesign<ARMetaClass_ComMethodGrantDesign>`                                                                                            | 0..1      | ref      | This reference identifies the ComMethodGrantDesign that the enclosing ComMethodGrant was created from.                                    |
   |                                                        |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                        |                                                                                                                                                          |           |          | **Stereotypes:** atpUriDef                                                                                                                |
   |                                                        |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                        |                                                                                                                                                          |           |          | \ **Tags:**\ atp.Status=draft                                                                                                             |
   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | serviceDeployment\ _`ComMethodGrant.serviceDeployment` | :ref:`ServiceMethodDeployment<ARMetaClass_ServiceMethodDeployment>`                                                                                      | 1         | ref      | This reference identifies the applicable deployment within the context of an AdaptivePlatformServiceInstance for which the grant applies. |
   |                                                        |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                        |                                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                                                                               |
   +--------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+

.. _`Modeling of the ComMethodGrant`:

.. figure:: img/AR_MetaModel_DOC_ComGrantMethodDeployment.png
   
   Modeling of the :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>`
   
.. stake_req:: Semantics of meta-class ComEventGrant
   :id: STK_TPS_MANI_01239
   :status: accepted
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Only implemented for UserDefinedService (IPC)
   
   Meta-class :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` shall be used to award access to a given **ServiceInterface.event** or **ServiceInterface.trigger** (identified by means of the reference to meta-class :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` in the role `ComEventGrant.serviceDeployment`_\ ) in the context of a given :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` referenced in the role **ComGrant.serviceInstance**.
   
   (**RS_MANI_00060**)

In other words, if a given :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` and the respective :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>` are not referenced from a :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` and an :ref:`IamModuleInstantiation<ARMetaClass_IamModuleInstantiation>` exists **then this specific communication shall be suppressed**.

.. _`Modeling of the ComEventGrant`:

.. figure:: img/AR_MetaModel_DOC_ComGrantEventDeployment.png
   
   Modeling of the :ref:`ComEventGrant<ARMetaClass_ComEventGrant>`
   

.. _Table__AR_MetaModel_ComEventGrant:
   
   +-------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                             | **ComEventGrant**\ _`ARMetaClass_ComEventGrant`                                                                                                                                                                                                                                                                             |
   +=======================================================+=============================================================================================================================================================================================================================================================================================================================+
   | **Package**                                           | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::IdentityAccessManagement                                                                                                                                                                                                                                  |
   +-------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                              | This meta-class represents the ability to grant access to a ServiceInterface.event.                                                                                                                                                                                                                                         |
   |                                                       |                                                                                                                                                                                                                                                                                                                             |
   |                                                       | **Tags:**                                                                                                                                                                                                                                                                                                                   |
   |                                                       |                                                                                                                                                                                                                                                                                                                             |
   |                                                       | atp.Status=draft                                                                                                                                                                                                                                                                                                            |
   |                                                       |                                                                                                                                                                                                                                                                                                                             |
   |                                                       | atp.recommendedPackage=Grants                                                                                                                                                                                                                                                                                               |
   +-------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                              | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                      |
   |                                                       |                                                                                                                                                                                                                                                                                                                             |
   |                                                       | **ARElement**, ARObject, CollectableElement, :ref:`ComGrant<ARMetaClass_ComGrant>`, **Grant**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                    |
   +-------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                         | **Type**                                                                                                                                                 | **Mult.** | **Kind** | **Note**                                                                                                                                  |
   +-------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | design\ _`ComEventGrant.design`                       | :ref:`ComEventGrantDesign<ARMetaClass_ComEventGrantDesign>`                                                                                              | 0..1      | ref      | This reference identifies the ComEventGrantDesign that the enclosing ComEventGrant was created from.                                      |
   |                                                       |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                       |                                                                                                                                                          |           |          | **Stereotypes:** atpUriDef                                                                                                                |
   |                                                       |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                       |                                                                                                                                                          |           |          | \ **Tags:**\ atp.Status=draft                                                                                                             |
   +-------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+
   | serviceDeployment\ _`ComEventGrant.serviceDeployment` | :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>`                                                                                        | 1         | ref      | This reference identifies the applicable deployment within the context of an AdaptivePlatformServiceInstance for which the grant applies. |
   |                                                       |                                                                                                                                                          |           |          |                                                                                                                                           |
   |                                                       |                                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                                                                               |
   +-------------------------------------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------------------+

The enforcement of service discovery rights is modeled by means of meta-classes :ref:`ComOfferServiceGrant<ARMetaClass_ComOfferServiceGrant>` and :ref:`ComFindServiceGrant<ARMetaClass_ComFindServiceGrant>`.

.. stake_req:: Semantics of meta-class ComOfferServiceGrant
   :id: STK_TPS_MANI_01240
   :status: accepted
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Only implemented for UserDefinedService (IPC)
   
   Meta-class :ref:`ComOfferServiceGrant<ARMetaClass_ComOfferServiceGrant>` shall be used to award the right to offer the referenced :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>`.
   
   (**RS_MANI_00060**)


.. _Table__AR_MetaModel_ComOfferServiceGrant:
   
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                | **ComOfferServiceGrant**\ _`ARMetaClass_ComOfferServiceGrant`                                                                                                                                                                                                                        |
   +==========================================================+======================================================================================================================================================================================================================================================================================+
   | **Package**                                              | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::IdentityAccessManagement                                                                                                                                                                                           |
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                 | This meta-class represents the ability to grant the offering of a service.                                                                                                                                                                                                           |
   |                                                          |                                                                                                                                                                                                                                                                                      |
   |                                                          | **Tags:**                                                                                                                                                                                                                                                                            |
   |                                                          |                                                                                                                                                                                                                                                                                      |
   |                                                          | atp.Status=draft                                                                                                                                                                                                                                                                     |
   |                                                          |                                                                                                                                                                                                                                                                                      |
   |                                                          | atp.recommendedPackage=Grants                                                                                                                                                                                                                                                        |
   +----------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                 | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                               |
   |                                                          |                                                                                                                                                                                                                                                                                      |
   |                                                          | **ARElement**, ARObject, CollectableElement, **Grant**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                    |
   +----------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                            | **Type**                                                                                                                                 | **Mult.** | **Kind** | **Note**                                                                                                           |
   +----------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | design\ _`ComOfferServiceGrant.design`                   | :ref:`ComOfferServiceGrantDesign<ARMetaClass_ComOfferServiceGrantDesign>`                                                                | 0..1      | ref      | This reference identifies the ComOfferServiceGrantDesign that the enclosing ComOfferServiceGrant was created from. |
   |                                                          |                                                                                                                                          |           |          |                                                                                                                    |
   |                                                          |                                                                                                                                          |           |          | **Stereotypes:** atpUriDef                                                                                         |
   |                                                          |                                                                                                                                          |           |          |                                                                                                                    |
   |                                                          |                                                                                                                                          |           |          | \ **Tags:**\ atp.Status=draft                                                                                      |
   +----------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+
   | serviceInstance\ _`ComOfferServiceGrant.serviceInstance` | :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>`                                                      | 1         | ref      | This reference identifies the AdaptivePlatformServiceInstances for which the grant applies.                        |
   |                                                          |                                                                                                                                          |           |          |                                                                                                                    |
   |                                                          |                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                                                        |
   +----------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+--------------------------------------------------------------------------------------------------------------------+

.. stake_req:: Semantics of meta-class ComFindServiceGrant
   :id: STK_TPS_MANI_01241
   :status: accepted
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Only implemented for UserDefinedService (IPC)
   
   Meta-class :ref:`ComFindServiceGrant<ARMetaClass_ComFindServiceGrant>` shall be used to award the right to start a find of the referenced :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>`.
   
   (**RS_MANI_00060**)


.. _Table__AR_MetaModel_ComFindServiceGrant:
   
   +---------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                               | **ComFindServiceGrant**\ _`ARMetaClass_ComFindServiceGrant`                                                                                                                                                                                                                          |
   +=========================================================+======================================================================================================================================================================================================================================================================================+
   | **Package**                                             | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::IdentityAccessManagement                                                                                                                                                                                           |
   +---------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                | This meta-class represents the ability to grant the finding a service.                                                                                                                                                                                                               |
   |                                                         |                                                                                                                                                                                                                                                                                      |
   |                                                         | **Tags:**                                                                                                                                                                                                                                                                            |
   |                                                         |                                                                                                                                                                                                                                                                                      |
   |                                                         | atp.Status=draft                                                                                                                                                                                                                                                                     |
   |                                                         |                                                                                                                                                                                                                                                                                      |
   |                                                         | atp.recommendedPackage=Grants                                                                                                                                                                                                                                                        |
   +---------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                               |
   |                                                         |                                                                                                                                                                                                                                                                                      |
   |                                                         | **ARElement**, ARObject, CollectableElement, **Grant**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                    |
   +---------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                           | **Type**                                                                                                                                   | **Mult.** | **Kind** | **Note**                                                                                                         |
   +---------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | design\ _`ComFindServiceGrant.design`                   | :ref:`ComFindServiceGrantDesign<ARMetaClass_ComFindServiceGrantDesign>`                                                                    | 0..1      | ref      | This reference identifies the ComFindServiceGrantDesign that the enclosing ComFindServiceGrant was created from. |
   |                                                         |                                                                                                                                            |           |          |                                                                                                                  |
   |                                                         |                                                                                                                                            |           |          | **Stereotypes:** atpUriDef                                                                                       |
   |                                                         |                                                                                                                                            |           |          |                                                                                                                  |
   |                                                         |                                                                                                                                            |           |          | \ **Tags:**\ atp.Status=draft                                                                                    |
   +---------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+
   | serviceInstance\ _`ComFindServiceGrant.serviceInstance` | :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>`                                                        | 0..1      | ref      | This reference identifies the AdaptivePlatformServiceInstances for which the grant applies.                      |
   |                                                         |                                                                                                                                            |           |          |                                                                                                                  |
   |                                                         |                                                                                                                                            |           |          | **Tags:**\ atp.Status=draft                                                                                      |
   +---------------------------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+------------------------------------------------------------------------------------------------------------------+


Grant Deployment for Raw Streaming Data
---------------------------------------

The definition of abstract meta-class :ref:`RawDataStreamGrant<ARMetaClass_RawDataStreamGrant>` on the level of deployment complements the existence of :ref:`RawDataStreamGrantDesign<ARMetaClass_RawDataStreamGrantDesign>` on design level.

.. _`Modeling of the RawDataStreamGrant`:

.. figure:: img/AR_MetaModel_DOC_RawDataStreamGrantDeployment.png
   
   Modeling of the :ref:`RawDataStreamGrant<ARMetaClass_RawDataStreamGrant>`
   
.. stake_req:: Semantics of meta-class EthernetRawDataStreamGrant
   :id: STK_TPS_MANI_01307
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Not implemented
   
   Meta-class :ref:`EthernetRawDataStreamGrant<ARMetaClass_EthernetRawDataStreamGrant>` provides the deployment-level IAM semantics for raw data streams that run on TCP/IP sockets. For this purpose, the reference in the role `EthernetRawDataStreamGrant.ethernetRawDataStreamMapping`_ to meta-class :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>` exists.
   
   (**RS_MANI_00060**, **RS_MANI_00067**)


.. _Table__AR_MetaModel_RawDataStreamGrant:
   
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                            | **RawDataStreamGrant**\ _`ARMetaClass_RawDataStreamGrant` (abstract)                                                                                                                                                                                                                 |
   +======================================+======================================================================================================================================================================================================================================================================================+
   | **Package**                          | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::IdentityAccessManagement                                                                                                                                                                                           |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                             | This abstract meta-class represents the ability to define the IAM configuration for a RawDataStream on deployment level.                                                                                                                                                             |
   |                                      |                                                                                                                                                                                                                                                                                      |
   |                                      | **Tags:**\ atp.Status=draft                                                                                                                                                                                                                                                          |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                             | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                               |
   |                                      |                                                                                                                                                                                                                                                                                      |
   |                                      | **ARElement**, ARObject, CollectableElement, **Grant**, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                    |
   +--------------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Subclasses**                       |                                                                                                                                                                                                                                                                                      |
   |                                      |                                                                                                                                                                                                                                                                                      |
   |                                      | :ref:`EthernetRawDataStreamGrant<ARMetaClass_EthernetRawDataStreamGrant>`                                                                                                                                                                                                            |
   +--------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                        | **Type**                                                                                                                                | **Mult.** | **Kind** | **Note**                                                                                                            |
   +--------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | design\ _`RawDataStreamGrant.design` | :ref:`RawDataStreamGrantDesign<ARMetaClass_RawDataStreamGrantDesign>`                                                                   | 0..1      | ref      | This reference identifies the RawDataStreamGrantDesign that the enclosing RawDataStreamEventGrant was created from. |
   |                                      |                                                                                                                                         |           |          |                                                                                                                     |
   |                                      |                                                                                                                                         |           |          | **Stereotypes:** atpUriDef                                                                                          |
   |                                      |                                                                                                                                         |           |          |                                                                                                                     |
   |                                      |                                                                                                                                         |           |          | \ **Tags:**\ atp.Status=draft                                                                                       |
   +--------------------------------------+-----------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_EthernetRawDataStreamGrant:
   
   +------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                | **EthernetRawDataStreamGrant**\ _`ARMetaClass_EthernetRawDataStreamGrant`                                                                                                                                                                                                                                                                       |
   +==========================================================================================+=================================================================================================================================================================================================================================================================================================================================================+
   | **Package**                                                                              | M2::AUTOSARTemplates::AdaptivePlatform::PlatformModuleDeployment::IdentityAccessManagement                                                                                                                                                                                                                                                      |
   +------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                 | This meta-class represents the ability to define the IAM configuration for a EthernetRawDataStream on deployment level.                                                                                                                                                                                                                         |
   |                                                                                          |                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                          | **Tags:**                                                                                                                                                                                                                                                                                                                                       |
   |                                                                                          |                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                          | atp.Status=draft                                                                                                                                                                                                                                                                                                                                |
   |                                                                                          |                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                          | atp.recommendedPackage=Grants                                                                                                                                                                                                                                                                                                                   |
   +------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                 | **ARElement**, ARObject, CollectableElement, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                          |
   |                                                                                          |                                                                                                                                                                                                                                                                                                                                                 |
   |                                                                                          | **ARElement**, ARObject, CollectableElement, Grant, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable, **PackageableElement**, :ref:`RawDataStreamGrant<ARMetaClass_RawDataStreamGrant>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                        |
   +------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                            | **Type**                                                                                                                                                                                 | **Mult.** | **Kind** | **Note**                                                                                                                      |
   +------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------+
   | ethernetRawDataStreamMapping\ _`EthernetRawDataStreamGrant.ethernetRawDataStreamMapping` | :ref:`EthernetRawDataStreamMapping<ARMetaClass_EthernetRawDataStreamMapping>`                                                                                                            | 0..1      | ref      | This reference identifies the applicable EthernetRawDataStream to which the enclosing EthernetRawDataStreamGrant shall apply. |
   |                                                                                          |                                                                                                                                                                                          |           |          |                                                                                                                               |
   |                                                                                          |                                                                                                                                                                                          |           |          | **Tags:**\ atp.Status=draft                                                                                                   |
   +------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-----------+----------+-------------------------------------------------------------------------------------------------------------------------------+


.. _sec_3a_remoteAccessControl:

Remote access control
---------------------

The overview of the remote access control was already introduced in chapter :ref:`Remote access control<sec_3a_remoteAccessControlDesign>`. Please note that for the modeling of :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`\ s the same approach is used in the Design and in the Deployment. So if :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`\ s were defined during the design phase they can be taken over into the deployment.

This chapter defines how :ref:`ComGrant<ARMetaClass_ComGrant>`\ s with a defined **ComGrant.remoteSubject**\ s shall be interpreted.

.. stake_req:: Definition of ComMethodGrant.ComGrant.remoteSubjects on server side
   :id: STK_TPS_MANI_03245
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Not implemented
   
   If the :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>` references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role **ComGrant.serviceInstance** then the :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>`.\ **ComGrant.remoteSubject** reference defines the **ComGrant.remoteSubject**\ s that are allowed to call the defined **ServiceMethodDeployment.method** that is referenced by the :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>` in the role `ComMethodGrant.serviceDeployment`_.
   
   (**RS_MANI_00060**)

.. stake_req:: Definition of ComMethodGrant.ComGrant.remoteSubjects on client side
   :id: STK_TPS_MANI_03246
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Not implemented
   
   If the :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>` references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role **ComGrant.serviceInstance** then the :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>`.\ **ComGrant.remoteSubject** reference defines the **ComGrant.remoteSubject**\ s to which a :ref:`ServiceMethodDeployment<ARMetaClass_ServiceMethodDeployment>`.\ **ServiceMethodDeployment.method** call is allowed to be sent.
   
   (**RS_MANI_00060**)

.. stake_req:: Definition of ComEventGrant.ComGrant.remoteSubjects on provider side
   :id: STK_TPS_MANI_03247
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Not implemented
   
   If the :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role **ComGrant.serviceInstance** then the :ref:`ComEventGrant<ARMetaClass_ComEventGrant>`.\ **ComGrant.remoteSubject** reference defines the **ComGrant.remoteSubject**\ s to which an :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>`.\ **ServiceEventDeployment.event** is allowed to be sent.
   
   (**RS_MANI_00060**)

.. stake_req:: Definition of ComEventGrant.ComGrant.remoteSubjects on receiver side
   :id: STK_TPS_MANI_03248
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Not implemented
   
   If the :ref:`ComEventGrant<ARMetaClass_ComEventGrant>` references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role **ComGrant.serviceInstance** then the :ref:`ComEventGrant<ARMetaClass_ComEventGrant>`.\ **ComGrant.remoteSubject** reference defines the **ComGrant.remoteSubject**\ s from which an :ref:`ServiceEventDeployment<ARMetaClass_ServiceEventDeployment>`.\ **ServiceEventDeployment.event** is allowed to be received.
   
   (**RS_MANI_00060**)

.. stake_req:: Definition of ComFieldGrant.ComGrant.remoteSubjects on provider side
   :id: STK_TPS_MANI_03249
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Not implemented
   
   If the :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` references a :ref:`ProvidedApServiceInstance<ARMetaClass_ProvidedApServiceInstance>` in the role **ComGrant.serviceInstance** then the :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ **ComGrant.remoteSubject** reference defines the **ComGrant.remoteSubject**\ s that are allowed to access the :ref:`Field<ARMetaClass_Field>` that is referenced by the :ref:`ServiceFieldDeployment<ARMetaClass_ServiceFieldDeployment>` that in turn is referenced by the :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` in the role `ComFieldGrant.serviceDeployment`_. This allows the following communication between the local :ref:`Machine<ARMetaClass_Machine>` and the :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`:
   
   - the :ref:`Field<ARMetaClass_Field>` notifier is allowed to be sent to **ComGrant.remoteSubject**\ s,
   - if :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ equals **FieldAccessEnum.setter** or **FieldAccessEnum.getterSetter**, then the setter call is allowed to be received from the **ComGrant.remoteSubject**\ s,
   - if :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ equals **FieldAccessEnum.setter** or **FieldAccessEnum.getterSetter**, then the setter return is allowed to be sent to **ComGrant.remoteSubject**\ s,
   - if :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ equals **FieldAccessEnum.getter** or **FieldAccessEnum.getterSetter**, then the getter call is allowed to be received from the **ComGrant.remoteSubject**\ s,
   - if :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ equals **FieldAccessEnum.getter** or **FieldAccessEnum.getterSetter**, then the getter return is allowed to be sent to **ComGrant.remoteSubject**\ s.

   (**RS_MANI_00060**)

.. stake_req:: Definition of ComFieldGrant.ComGrant.remoteSubjects on client side
   :id: STK_TPS_MANI_03250
   :status: new/changed
   :safety_level: QM
   :securityrelevant: false
   :satisfied_by:

   .. note:: Not implemented
   
   If the :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` references a :ref:`RequiredApServiceInstance<ARMetaClass_RequiredApServiceInstance>` in the role **ComGrant.serviceInstance** then the :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ **ComGrant.remoteSubject** reference defines the **ComGrant.remoteSubject**\ s that are allowed to provide the :ref:`Field<ARMetaClass_Field>` for access that is referenced by the :ref:`ServiceFieldDeployment<ARMetaClass_ServiceFieldDeployment>` that in turn is referenced by the :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>` in the role `ComFieldGrant.serviceDeployment`_. This will allow the following communication between the local :ref:`Machine<ARMetaClass_Machine>` and the :ref:`AbstractIamRemoteSubject<ARMetaClass_AbstractIamRemoteSubject>`:
   
   - the :ref:`Field<ARMetaClass_Field>` notifier is allowed to be received from **ComGrant.remoteSubject**\ s,
   - if :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ equals **FieldAccessEnum.setter** or **FieldAccessEnum.getterSetter**, then the setter call is allowed to be sent to the **ComGrant.remoteSubject**\ s,
   - if :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ equals **FieldAccessEnum.setter** or **FieldAccessEnum.getterSetter**, then the setter return is allowed to be received from **ComGrant.remoteSubject**\ s,
   - if :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ equals **FieldAccessEnum.getter** or **FieldAccessEnum.getterSetter**, the getter call is allowed to be sent to the **ComGrant.remoteSubject**\ s,
   - if :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.role`_ equals **FieldAccessEnum.getter** or **FieldAccessEnum.getterSetter**, the getter return is allowed to be received from **ComGrant.remoteSubject**\ s.

   (**RS_MANI_00060**)

Please note that a :ref:`ComGrant<ARMetaClass_ComGrant>` with the **ComGrant.remoteSubject** reference defines that a remote access control for this :ref:`ComGrant<ARMetaClass_ComGrant>` will be performed. Such a :ref:`ComGrant<ARMetaClass_ComGrant>` with the **ComGrant.remoteSubject** reference does not enforce any :ref:`Machine<ARMetaClass_Machine>` local access restrictions.

To enforce local access restrictions for the same :ref:`ServiceInterface<ARMetaClass_ServiceInterface>` element of the same :ref:`AdaptivePlatformServiceInstance<ARMetaClass_AdaptivePlatformServiceInstance>` an additional :ref:`ComGrant<ARMetaClass_ComGrant>` needs to be defined that points to the same **ComGrant.serviceInstance** and to the same :ref:`ComFieldGrant<ARMetaClass_ComFieldGrant>`.\ `ComFieldGrant.serviceDeployment`_ or :ref:`ComEventGrant<ARMetaClass_ComEventGrant>`.\ `ComEventGrant.serviceDeployment`_ or :ref:`ComMethodGrant<ARMetaClass_ComMethodGrant>`.\ `ComMethodGrant.serviceDeployment`_ but does not contain the **ComGrant.remoteSubject** reference.

