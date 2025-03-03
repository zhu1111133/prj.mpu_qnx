.. User Document: Configuration of CryptoKeys.

##########################
Configuration of Keyslot
##########################

********
Purpose
********
The purpose of this document is to provide a brief on how to built and generate Keyslot Configuration

**************************************
Build CryptoKeySlot Configuration
**************************************

-----------------
Create a Project
-----------------
   1) Launch VRTE Adaptive Studio
   2) Click on File -> New -> Autosar Project
   3) Provide the "Project Name" (ex:keyconf) and click on "Finish"

******************
Application Design
******************

---------------------
Create an ARXML File
---------------------
   1) Right-click on the created Project Name
   2) Click on File -> New -> AUTOSAR File
   3) Provide the ARXML file name under "File name:" path(ex: CryptoQTApp_Design.arxml)
   4) Click "Finish"

--------------------------------
Create a CryptoKeySlotInterface
--------------------------------
   1) Click on "New AR element" in xAAP Editor
   2) Select "CryptoKeySlotInterface" in "Element Type"
   3) Provide the package path(ex: RB/VRTE)
   4) Select the created arxml file name(ex: CryptoQTApp_Design.arxml) in "FileName".
   5) Click "OK"
.. image:: Images_KC/cryptokeyslotinterface.png
   :align: center


**Attributes for CryptoKeySlotInterface**

   - Crypto Keyslot Interface - Provide the short name of CryptoKeySlotInterface(Ex: KSI_CryptoQTApp)
   - Category - To organize and group similar CryptoKeySlotInterface together for easier management and navigation. It provides a way to classify CryptoKeySlotInterface based on their functionality or purpose
   - Crypto Alg Id - To define the crypto algorithm restriction
   - Crypto Object Type - To define type of object that can be stored in the keyslot
   - IsService - This property is a boolean, it indicates whether the CryptoKeySlotInterface represents a service
   - ServiceKind - If "IsService" is true, ”ServiceKind” property might specify the type or category of service the CryptoKeySlotInterface represents

.. image:: Images_KC/setCryptokeyslotinterfaceAttr.png
   :align: center


----------------------------------------------
Create a Adaptive ApplicationSwCompontentType
----------------------------------------------
   1) Click on "New AR element" in xAAP Editor
   2) Select "AdaptiveApplicationSwComponentType" in "Element Type"
   3) Click "OK"
.. image:: Images_KC/NewArElementAASwComponentType.png
   :align: center


**Attributes for Adaptive Application Sw Compontent Type**

   - Adaptive Application Sw Compontent Type - Provide the short name of Adaptive ApplicationSwCompontentType(Ex: SWC_CryptoQTApp)
   - Category - To organize and group similar CryptoKeySlotInterface together for easier management and navigation. It provides a way to classify CryptoKeySlotInterface based on their functionality or purpose
   - Sw Mapping Constraints - Reference to the Constraints that are valid for the SwComponent
   - Unit Groups - Allows for the specification of which Unit Groups are relevant in the context of referring SwComponenttype
.. image:: Images_KC/SetSWcTypeShortName.png
   :align: center


-------------------------
Create a RPort Prototype
-------------------------
   1) Right-click on the Adaptive ApplicationSwComponentType(SWC_CryptoQTApp)
   2) Select New Child -> Ports -> RPort Prototype
.. image:: Images_KC/CreatedRPortPrototype.png
   :align: center


**Attributes for RPort Prototype**

   - RPort Prototype - Provide the short name (ex. "RPortPrototype")
   - Atp Classifier - 
   - Category - To organize and group similar CryptoKeySlotInterface together for easier management and navigation. It provides a way to classify CryptoKeySlotInterface based on their functionality or purpose
   - Log and Trace Message Collection Set - 
   - May Be Unconneceted - 
   - Required Interface - Select required interafce as "CryptoKeySlotInterface" (ex. "CCI_CryptoQTApp")
.. image:: Images_KC/SetRPShortNamewithRequiredInterface.png
   :align: center


*****************
Machine Manifest
*****************
---------------------
Create an ARXML File 
---------------------
   1) Right-click on the Project Name(ex: keyconf)
   2) Click on New -> AUTOSAR File
   3) Provide the ARXML file name in "File name:" path
   4) Change ARPackage Shortname(ex:RB) 
   5) Click "Finish"
.. image:: Images_KC/CreateMachineManifest.png
   :align: center


--------------------------------------------
Configure Machine In Machine Manifest ARXML
--------------------------------------------
   1) Click on "New AR element" in xAAP Editor
   2) Select "Machine" in "Element Type"
   3) Provide the package path(ex: RB/VRTE/Machines)
   4) Select "Machine_Manifest.arxml" in "File Name"
   5) Click "OK"
.. image:: Images_KC/CreateMachine.png
   :align: center


**Attributes for Machine**

   - Machine - Provide the short name (ex: "Flexiblesafty")
   - ARPackage - Path
   - Atp Classifier - 
   - Category - To organize and group similar CryptoKeySlotInterface together for easier management and navigation. It provides a way to classify CryptoKeySlotInterface based on their functionality or purpose
   - Machine Design -  if “Machine Design” is created then click on browse option (…) and select “Machine Design”.
   - Trusted Platform Executable Launch Behavior - Set as "monitorMode"
.. image:: Images_KC/SetMachineAttribute.png
   :align: center


-----------------------------------
Create a CryptoModuleInstantiation
-----------------------------------
   1) Right-click on the created Machine("Flexiblesafty")
   2) Select New Child -> Module Instantiations -> Crypto Module Instantiation
.. image:: Images_KC/SelectCryptoModuleInstantiation.png
   :align: center


**Attributes for CryptoModuleInstantiation**
   - CryptoModuleInstantiation - Provide the Name(Ex:"CryptoModuleInstantiation_PrpClass1")
   - Category - To organize and group similar CryptoKeySlotInterface together for easier management and navigation. It provides a way to classify CryptoKeySlotInterface based on their functionality or purpose
.. image:: Images_KC/SetShortNameForCryptoModuleInstantiation.png
   :align: center


===========================================================
Configure CryptoKeySlotInterface In Machine Manifest ARXML
===========================================================

------------------------
Create a CryptoProvider
------------------------
   1) Right-click on the created CryptoModuleInstantiation(CryptoModuleInstantiation_PrpClass1)
   2) Select New Child -> Crypto Provider -> Crypto Provider
.. image:: Images_KC/CreateCryptoprovider.png
   :align: center


------------------------
Create a Crypto Keyslot
------------------------
   1) Right-click on the created CryptoProvider
   2) Select New Child -> Key Slots -> Crypto Key Slot
.. image:: Images_KC/Createkeyslot.png
   :align: center


**Attributes for Crypto Keyslot**

   - Crypto Key Slot - Provide the Name(Ex:"AccessCheckCorrectAccess")
   - Category - To organize and group similar CryptoKeySlotInterface together for easier management and navigation. It provides a way to classify CryptoKeySlotInterface based on their functionality or purpose
   - Crypto Alg Id - To define the crypto algorithm restriction
   - Crypto Object Type - To define type of object that can be stored in the keyslot
   - Slot Capacity - Capacity of slot in bytes
   - Slot Type - Defines whether keyslot is exclusivley used by application or by stack services 
   - "Is Private" - This attribute controls the possibility to access the content of the CryptoKeySlot by Find() interfaces of the Crypto Provider. Set "Is Private" as true/false
                 
.. image:: Images_KC/AttributesforKeyslot.png
   :align: center


======================================
Configuration of Non-AUTOSAR parameter
======================================

------------------
Create “AdminData”
------------------
   1) Right-click on the created Crypto Keyslot(AccessCheckCorrectAccess)
   2) Select New Child -> AdminData

.. image:: Images_KC/AdminData.png
   :align: center


-----------------------------------------
Create admin data under adminData feature
-----------------------------------------

Create "Sdg":
   1) Right-click on the "AdminData"
   2) Select New Child -> Sdgs -> Sdg
   3) Provide the "Gid" value(ex."RB:VRTE")
.. image:: Images_KC/sdg_image.png
   :align: center

Create “SdgContents” under “Sdg”
   1) ight-click on the "Sdg"
   2) Select New Child -> Sdg Contents Type -> Sdg Contents
.. image:: Images_KC/sdg_contents_image.png
   :align: center

Create “Sdg<Sdgs>” under “SdgContents”
   1) Right-click on the "“SdgContents”"
   2) Select New Child -> Sdgs -> Sdg
   3) Provide the "Gid" value(ex: crypto)  
.. image:: Images_KC/Sdgs_Sdg_image.png
   :align: center

Create “SdgContents” under this “Sdg”
   1) Right-click on the "Sdg"
   2) Select New Child -> Sdg Contents Type -> Sdg Contents
.. image:: Images_KC/Sdgs_Sdg_contents_image.png
   :align: center

Create DeploymentDetails:
   1) Right-click on the "“SdgContents”"
   2) Select New Child -> Sds -> Sd
   3) Provide the "Gid" as deploymentDetails
   4) Provide the "Value" (ex: /opt/vrte/crypto_daemon/per/type2/aes128_1.bin)
.. image:: Images_KC/Setsds_Sd_deploymentDetails.png
   :align: center

Create DeploymentType:
   1) Right-click on the "“SdgContents”"
   2) Select "New Child", "Sds", "Sd"
   3) Provide the "Gid" as deploymentType
   4) Provide the "Value" (ex: SwKeyFile)   
.. image:: Images_KC/Setsds_Sd_deploymentType.png
   :align: center

Removed keySlotNum sdgContents
   - "Sds", "Sd" with "Gid", "keySlotNum", is removed from the “SdgContents”
   - It will not be used anymore and if configured, user can delete it

Create AssociatedProvider:
   1) Right-click on the "“SdgContents”"
   2) Select New Child -> Sds -> Sd
   3) Provide the "Gid" as associatedProvider
   4) Provide the "Value" (ex: 64)
.. image:: Images_KC/Setsds_Sd_associatedProvider.png
   :align: center

**************
Crypto Mapping
**************
---------------------
Create an ARXML File 
---------------------
   1) Right-click on the created Project Name(ex: keyconf)
   2) Click on New -> AUTOSAR File 
   3) Provide the ARXML file name in "File name:" path(Ex: CryptoQTApp_CryptoMapping.arxml)
   4) Change ARPackage Shortname(ex:RB) 
   5) Click "Finish"
.. image:: Images_KC/CreateArxmlForCryptoMapping.png
   :align: center


=========================================================================
Configure CryptoKeySlotToPortPrototypeMapping In Crypto Mapping ARXML
=========================================================================

------------------------------------------------
Create a CryptoKeySlotToPortPrototypeMapping
------------------------------------------------
   1) Click on "New AR element" in xAAP Editor
   2) Select "CryptoKeySlotToPortPrototypeMapping" in "Element Type"
   3) Select "CryptoQTApp_CryptoMapping.arxml" in "File Name"
   4) Click on "OK" 
.. image:: Images_KC/keyslotportprototypemapping.png
   :align: center

---------------------------------------------------------------------------------------------------------
Create “Port Prototype in InExecutable Instance Ref” under this “CryptoKeySlotToPortPrototypeMapping”
---------------------------------------------------------------------------------------------------------
   1) Right-click on the created Machine file(ex: KSMap_ed25519_privateKeyToPortPrototype)
   2) Select New Child -> Port Prototype -> Port Prototype in Executable Instance Ref
.. image:: Images_KC/SelectInExecutableInstanceRef.png
   :align: center


**Attributes for Port Prototype In Executable Instance Ref**

   - “context Root Sw Component Prototype” - It represents the top-level-composition of software components within an Executable. Set if “context Root Sw Component Prototype” is created then click on browse option (…) and select “context Root Sw Component Prototype”.
   - "TargetRPort Prototype" - It represents Component port requiring a certain port interface. Set “targetRPort Prototype” click on browse option (…) and select “targetRPort Prototype” (ex: KSMap_ed25519_privateKeyToPortPrototype).
   - "Base" - If it is created then click on browse option (…) and select “Base”. Note: “context Root Sw Component Prototype” and “Base” will be created in Execution Manifest ARXML.

.. image:: Images_KC/SetPortPrototypeInExecutableInstanceRef.png
   :align: center


******************
Reference Document
******************
   - AUTOSAR_TPS_ManifestSpecification.pdf
