.. _chap_3a_MachineManifest:

****************
Machine Manifest
****************

The :ref:`Machine<ARMetaClass_Machine>` meta-class defines the entity on which one *Adaptive AUTOSAR Software Stack* is
running with an operating system. The :ref:`Machine<ARMetaClass_Machine>` may be physical or virtual.

Some aspects of the actual :ref:`Machine<ARMetaClass_Machine>` are already available from the System Design (see
chapter `Specification of Communication System Structure`_\ ) at the :ref:`MachineDesign<ARMetaClass_MachineDesign>`.
The information defined at the :ref:`MachineDesign<ARMetaClass_MachineDesign>` is available to the
:ref:`Machine<ARMetaClass_Machine>` as well since :ref:`Machine<ARMetaClass_Machine>` has a reference to the
:ref:`MachineDesign<ARMetaClass_MachineDesign>` in the role `Machine.machineDesign`_ (see figure `MachineDesign`_\ ).

The :ref:`Machine<ARMetaClass_Machine>` is able to aggregate one or several :ref:`Processor<ARMetaClass_Processor>`\ s.
And each :ref:`Processor<ARMetaClass_Processor>` consists of one or several
:ref:`ProcessorCore<ARMetaClass_ProcessorCore>`\ s.

Meta-class :ref:`ProcessorCore<ARMetaClass_ProcessorCore>` provides attribute `ProcessorCore.coreId`_ that can be used
e.g. in a bitmask to better control the utilization of processing resources.

.. sw_req:: Value of ProcessorCore.ProcessorCore.coreId
   :id: CONSTR_1549
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The value of :ref:`ProcessorCore<ARMetaClass_ProcessorCore>`.\ `ProcessorCore.coreId`_ shall be unique in the context
   of the enclosing :ref:`Processor<ARMetaClass_Processor>`.

   .. verify:: <VC Head>
      :id: VC_CONSTR_1549

      <Verification criteria text>

An overview of the :ref:`Machine<ARMetaClass_Machine>` meta-class is sketched in `Overview about the content of the
Machine configuration`_.

.. _`Overview about the content of the Machine configuration`:

.. figure:: img/AR_Metamodel_DOC_MachineOverview.png

   Overview about the content of the Machine configuration

.. sw_req:: Content of the Machine configuration
   :id: TPS_MANI_03035
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   The purpose of the :ref:`Machine<ARMetaClass_Machine>` is to provide machine specific configuration settings.

   (`RS_MANI_00020`_, `RS_MANI_00021`_, `RS_MANI_00022`_, `RS_MANI_00023`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_03035

      <Verification criteria text>

.. sw_req:: Definition of environment variables in the scope of a Machine
   :id: TPS_MANI_01208
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   It is possible to define environment variables in the scope of the entire :ref:`Machine<ARMetaClass_Machine>`.

   For this purpose the aggregation of :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>` in the role
   :ref:`Machine<ARMetaClass_Machine>`.\ `Machine.environmentVariable`_ exists.

   The name of the environment variable shall be specified by means of the attribute
   :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`.\ `TagWithOptionalValue.key`_, the value can be modeled
   by means of :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`.\ `TagWithOptionalValue.value`_.

   This encloses the ability to define environment variables with empty values. For this purpose, the attribute
   :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`.\ `TagWithOptionalValue.value`_ shall simply be omitted.

   (`RS_MANI_00022`_, `RS_MANI_00023`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01208

      <Verification criteria text>

Please note that the aggregation :ref:`Machine<ARMetaClass_Machine>`.\ `Machine.environmentVariable`_ has been defined
with the stereotype «atpSplitable». The consequence of this modeling is that it is possible to contribute to the
definition of environment variables from **different sources**.

As an example, assume two partial models (sketched in Listing `Example for the definition of environmentVariable (file
1)`_ and `Example for the definition of environmentVariable (file 2)`_\ ) which both add a folder to the search path of
a machine running on an adaptive platform ECU.

.. _`Example for the definition of environmentVariable (file 1)`:


.. code-block::

   <MACHINE>
     <SHORT-NAME>Machine</SHORT-NAME>
     <ENVIRONMENT-VARIABLES>
       <TAG-WITH-OPTIONAL-VALUE>
         <KEY>PATH</KEY>
         <SEQUENCE-OFFSET>10</SEQUENCE-OFFSET>
         <VALUE>/usr/application-x/bin</VALUE>
       </TAG-WITH-OPTIONAL-VALUE>
     </ENVIRONMENT-VARIABLES>
   </MACHINE>


   Example for the definition of environmentVariable (file 1)

.. _`Example for the definition of environmentVariable (file 2)`:


.. code-block::

   <MACHINE>
     <SHORT-NAME>Machine</SHORT-NAME>
     <ENVIRONMENT-VARIABLES>
       <TAG-WITH-OPTIONAL-VALUE>
         <KEY>PATH</KEY>
         <SEQUENCE-OFFSET>20</SEQUENCE-OFFSET>
         <VALUE>/usr/application-y/bin</VALUE>
       </TAG-WITH-OPTIONAL-VALUE>
     </ENVIRONMENT-VARIABLES>
   </MACHINE>


   Example for the definition of environmentVariable (file 2)

Merging the splitable elements from the partial models results in the following content. Please note that the merged
model exists only internally in the AUTOSAR tool. The Listing `Example for the definition of environmentVariable
(merged)`_ is therefore shown **only for illustration**.

.. _`Example for the definition of environmentVariable (merged)`:


.. code-block::

   <MACHINE>
     <SHORT-NAME>Machine</SHORT-NAME>
     <ENVIRONMENT-VARIABLES>
       <TAG-WITH-OPTIONAL-VALUE>
         <KEY>PATH</KEY>
         <SEQUENCE-OFFSET>10</SEQUENCE-OFFSET>
         <VALUE>/usr/application-x/bin</VALUE>
       </TAG-WITH-OPTIONAL-VALUE>
       <TAG-WITH-OPTIONAL-VALUE>
         <KEY>PATH</KEY>
         <SEQUENCE-OFFSET>20</SEQUENCE-OFFSET>
         <VALUE>/usr/application-y/bin</VALUE>
       </TAG-WITH-OPTIONAL-VALUE>
     </ENVIRONMENT-VARIABLES>
   </MACHINE>


   Example for the definition of environmentVariable (merged)

The generator for the target machine configuration may use this information to create the following environment
variable:

*PATH=/usr/application-x/bin;/usr/application-y/bin;*

.. sw_req:: Support for trusted Platform
   :id: TPS_MANI_01273
   :status: new/changed
   :safety_level: ASIL-B
   :securityrelevant: False

   If attribute :ref:`Machine<ARMetaClass_Machine>`.\ `Machine.trustedPlatformExecutableLaunchBehavior`_ is set to a value
   that is different from `TrustedPlatformExecutableLaunchBehaviorEnum.noTrustedPlatformSupport`_ then features of the
   "trusted platform" are activated, depending on the concrete value of :ref:`Machine<ARMetaClass_Machine>`.\
   `Machine.trustedPlatformExecutableLaunchBehavior`_.

   (`RS_MANI_00022`_)

   .. verify:: <VC Head>
      :id: VC_TPS_MANI_01273

      <Verification criteria text>


.. _Table__AR_MetaModel_Machine:

   +---------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                                                                                   | **Machine**\ _`ARMetaClass_Machine`                                                                                                                                                                                                                        |
   +=============================================================================================+============================================================================================================================================================================================================================================================+
   | **Package**                                                                                 | M2::AUTOSARTemplates::AdaptivePlatform::MachineManifest                                                                                                                                                                                                    |
   +---------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                    | Machine that represents an Adaptive Autosar Software Stack.                                                                                                                                                                                                |
   |                                                                                             |                                                                                                                                                                                                                                                            |
   |                                                                                             | **Tags:**                                                                                                                                                                                                                                                  |
   |                                                                                             |                                                                                                                                                                                                                                                            |
   |                                                                                             | atp.Status=draft                                                                                                                                                                                                                                           |
   |                                                                                             |                                                                                                                                                                                                                                                            |
   |                                                                                             | atp.recommendedPackage=Machines                                                                                                                                                                                                                            |
   +---------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                                                                                    | :ref:`ARElement<ARMetaClass_ARElement>`, ARObject, AtpClassifier, AtpFeature, AtpStructureElement, CollectableElement,                                                                                                                                     |
   |                                                                                             | :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                                                                                                                                    |
   |                                                                                             | :ref:`PackageableElement<ARMetaClass_PackageableElement>`, :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                                                       |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                                                                               | **Type**                                                                                                    | **Mult.** | **Kind** | **Note**                                                                                                              |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | defaultApplicationTimeout\ _`Machine.defaultApplicationTimeout`                             | :ref:`EnterExitTimeout<ARMetaClass_EnterExitTimeout>`                                                       | 0..1      | aggr     | This aggration defines a default timeout in the context of a given Machine with respect to the launching and          |
   |                                                                                             |                                                                                                             |           |          | termination of applications.                                                                                          |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                           |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | environmentVariable\ _`Machine.environmentVariable`                                         | :ref:`TagWithOptionalValue<ARMetaClass_TagWithOptionalValue>`                                               | \*        | aggr     | This aggregation represents the collection of environment variables that shall be added to the environment defined on |
   |                                                                                             |                                                                                                             |           |          | the level of the enclosing Machine.                                                                                   |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | **Stereotypes:** atpSplitable                                                                                         |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | \ **Tags:**                                                                                                           |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | atp.Splitkey=environmentVariable, environmentVariable.variationPoint.shortLabel                                       |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | atp.Status=draft                                                                                                      |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | machineDesign\ _`Machine.machineDesign`                                                     | :ref:`MachineDesign<ARMetaClass_MachineDesign>`                                                             | 1         | ref      | Reference to the MachineDesign this Machine is implementing.                                                          |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                           |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | moduleInstantiation\ _`Machine.moduleInstantiation`                                         | :ref:`AdaptiveModuleInstantiation<ARMetaClass_AdaptiveModuleInstantiation>`                                 | \*        | aggr     | Configuration of Adaptive Autosar module instances that are running on the machine.                                   |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | **Stereotypes:** atpSplitable                                                                                         |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | \ **Tags:**                                                                                                           |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | atp.Splitkey=moduleInstantiation.shortName                                                                            |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | atp.Status=draft                                                                                                      |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | processor\ _`Machine.processor`                                                             | :ref:`Processor<ARMetaClass_Processor>`                                                                     | 1..\*     | aggr     | This represents the collection of processors owned by the enclosing machine.                                          |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                           |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | secureCommunicationDeployment\ _`Machine.secureCommunicationDeployment`                     | SecureCommunicationDeployment                                                                               | \*        | aggr     | Deployment of secure communication protocol configuration settings to crypto module entities.                         |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | **Stereotypes:** atpSplitable                                                                                         |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | \ **Tags:**                                                                                                           |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | atp.Splitkey=secureCommunicationDeployment.shortName                                                                  |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | atp.Status=draft                                                                                                      |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+
   | trustedPlatformExecutableLaunchBehavior\ _`Machine.trustedPlatformExecutableLaunchBehavior` | :ref:`TrustedPlatformExecutableLaunchBehaviorEnum<ARMetaClass_TrustedPlatformExecutableLaunchBehaviorEnum>` | 1         | attr     | This attribute controls the behavior of how authentication affects the ability to launch for each Executable.         |
   |                                                                                             |                                                                                                             |           |          |                                                                                                                       |
   |                                                                                             |                                                                                                             |           |          | **Tags:**\ atp.Status=draft                                                                                           |
   +---------------------------------------------------------------------------------------------+-------------------------------------------------------------------------------------------------------------+-----------+----------+-----------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_Processor:

   +-------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**               | **Processor**\ _`ARMetaClass_Processor`                                                                                                            |
   +=========================+====================================================================================================================================================+
   | **Package**             | M2::AUTOSARTemplates::AdaptivePlatform::MachineManifest                                                                                            |
   +-------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                | This represents a processor for the execution of an AUTOSAR adaptive platform                                                                      |
   |                         |                                                                                                                                                    |
   |                         | **Tags:**\ atp.Status=draft                                                                                                                        |
   +-------------------------+----------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                  |
   |                         | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                          |
   +-------------------------+-------------------------------------------------+-----------+----------+---------------------------------------------------------------------------+
   | **Attribute**           | **Type**                                        | **Mult.** | **Kind** | **Note**                                                                  |
   +-------------------------+-------------------------------------------------+-----------+----------+---------------------------------------------------------------------------+
   | core\ _`Processor.core` | :ref:`ProcessorCore<ARMetaClass_ProcessorCore>` | 1..\*     | aggr     | This represents the collection of cores owned by the enclosing processor. |
   |                         |                                                 |           |          |                                                                           |
   |                         |                                                 |           |          | **Tags:**\ atp.Status=draft                                               |
   +-------------------------+-------------------------------------------------+-----------+----------+---------------------------------------------------------------------------+


.. _Table__AR_MetaModel_ProcessorCore:

   +---------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Class**                       | **ProcessorCore**\ _`ARMetaClass_ProcessorCore`                                                                                                              |
   +=================================+==============================================================================================================================================================+
   | **Package**                     | M2::AUTOSARTemplates::AdaptivePlatform::MachineManifest                                                                                                      |
   +---------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Note**                        | This meta-class represents the ability to model a processor core for the execution of an AUTOSAR adaptive platform.                                          |
   |                                 |                                                                                                                                                              |
   |                                 | **Tags:**\ atp.Status=draft                                                                                                                                  |
   +---------------------------------+--------------------------------------------------------------------------------------------------------------------------------------------------------------+
   | **Base**                        | ARObject, :ref:`Identifiable<ARMetaClass_Identifiable>`, MultilanguageReferrable,                                                                            |
   |                                 | :ref:`Referrable<ARMetaClass_Referrable>`                                                                                                                    |
   +---------------------------------+-----------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | **Attribute**                   | **Type**        | **Mult.** | **Kind** | **Note**                                                                                                            |
   +---------------------------------+-----------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+
   | coreId\ _`ProcessorCore.coreId` | PositiveInteger | 1         | attr     | This attribute represents a numerical value assigned to the specific core. The value can be taken e.g. for use in a |
   |                                 |                 |           |          | bitmask.                                                                                                            |
   |                                 |                 |           |          |                                                                                                                     |
   |                                 |                 |           |          | **Tags:**\ atp.Status=draft                                                                                         |
   +---------------------------------+-----------------+-----------+----------+---------------------------------------------------------------------------------------------------------------------+


.. _Table__AR_MetaModel_TrustedPlatformExecutableLaunchBehaviorEnum:

   +---------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Enumeration**                                                                                   | **TrustedPlatformExecutableLaunchBehaviorEnum**\ _`ARMetaClass_TrustedPlatformExecutableLaunchBehaviorEnum`           |
   +===================================================================================================+=======================================================================================================================+
   | **Package**                                                                                       | M2::AUTOSARTemplates::AdaptivePlatform::MachineManifest                                                               |
   +---------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Note**                                                                                          | This enumeration provides options for controlling the behavior of how authentication affects the ability to launch an |
   |                                                                                                   | Executable.                                                                                                           |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | **Tags:**\ atp.Status=draft                                                                                           |
   +---------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | **Literal**                                                                                       | **Description**                                                                                                       |
   +---------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | monitorMode\ _`TrustedPlatformExecutableLaunchBehaviorEnum.monitorMode`                           | An Executable shall always launch, even if the corresponding authentication fails                                     |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | **Tags:**                                                                                                             |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | atp.EnumerationLiteralIndex=1                                                                                         |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | atp.Status=draft                                                                                                      |
   +---------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | noTrustedPlatformSupport\ _`TrustedPlatformExecutableLaunchBehaviorEnum.noTrustedPlatformSupport` | This value shall be used if there is no TrustedPlatform support on the Machine                                        |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | **Tags:**                                                                                                             |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | atp.EnumerationLiteralIndex=2                                                                                         |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | atp.Status=draft                                                                                                      |
   +---------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+
   | strictMode\ _`TrustedPlatformExecutableLaunchBehaviorEnum.strictMode`                             | An Executable shall not launch if the corresponding authentication fails.                                             |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | **Tags:**                                                                                                             |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | atp.EnumerationLiteralIndex=0                                                                                         |
   |                                                                                                   |                                                                                                                       |
   |                                                                                                   | atp.Status=draft                                                                                                      |
   +---------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------+


.. include:: TPS_ManifestSpecification__chap_3a_ProcessToMachineMapping.rst.inc

