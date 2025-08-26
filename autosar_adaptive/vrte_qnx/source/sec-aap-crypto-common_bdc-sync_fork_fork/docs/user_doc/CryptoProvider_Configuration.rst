.. User Document: Configuration of CryptoProvider

################################
Configuration of CryptoProvider
################################

********
Purpose
********
The purpose of this document is to provide a brief on how to built and generate CryptoProvider Configuration

**************************************
Build CryptoProvider Configuration
**************************************

-----------------
Create a Project
-----------------
   1) Launch VRTE Adaptive Studio
   2) Click on File -> New -> Autosar Project
   3) Provide the "Project Name" (ex:cryptoproviderconf) and click on "Finish"

*******************
Application Design
*******************

---------------------
Create an ARXML File
---------------------
   1) Right-click on the created Project Name
   2) Click on File -> New -> AUTOSAR File
   3) Provide the ARXML file name under "File name:" path(ex: CryptoQTApp_Design.arxml)
   4) Click "Finish"

---------------------------------
Create a CryptoProviderInterface
---------------------------------
   1) Click on "New AR element" in xAAP Editor
   2) Select "CryptoProviderInterface" in "Element Type"
   3) Provide the package path(ex: RB/VRTE)
   4) Select the created arxml file name(ex: CryptoQTApp_Design.arxml) in "FileName".
   5) Click "OK"
.. image:: Images_CP/cryptoproviderinterface.png
   :align: center


**Attributes for CryptoProviderInterface**

   - Crypto Provider Interface - Provide short name for CryptoProviderInterface(Ex: CPI_CryptoQTApp)
   - Category - To organize and group similar CryptoProviderInterface together for easier management and navigation. It provides a way to classify CryptoProviderInterface based on their functionality or purpose
   - IsService - This property is a boolean, it indicates whether the CryptoProviderInterface represents a service
   - ServiceKind - If "IsService" is true, ”ServiceKind” property might specify the type or category of service the CryptoProviderInterface represents

.. image:: Images_CP/setCryptoproviderinterfaceAttr.png
   :align: center

----------------------------------------------
Create a Adaptive ApplicationSwCompontentType
----------------------------------------------
   1) Click on "New AR element" in xAAP Editor
   2) Select "AdaptiveApplicationSwComponentType" in "Element Type"
   3) Click "OK"
.. image:: Images_CP/NewArElementAASwComponentType.png
   :align: center


**Attributes for Adaptive Application Sw Compontent Type**

   - Adaptive Application Sw Compontent Type - Provide the short name of Adaptive ApplicationSwCompontentType(Ex: SWC_CryptoQTApp)
   - Category - To organize and group similar CryptoProviderInterface together for easier management and navigation. It provides a way to classify CryptoProviderInterface based on their functionality or purpose
   - Sw Mapping Constraints - Reference to the Constraints that are valid for the SwComponent
   - Unit Groups - Allows for the specification of which Unit Groups are relevant in the context of referring SwComponenttype
.. image:: Images_CP/SetSWcTypeShortName.png
   :align: center


-------------------------
Create a RPort Prototype
-------------------------
   1) Right-click on the Adaptive ApplicationSwComponentType(SWC_CryptoQTApp)
   2) Select New Child -> Ports -> RPort Prototype
.. image:: Images_CP/CreatedRPortPrototype.png
   :align: center

**Attributes for RPort Prototype**

   - RPort Prototype - Provide the short name (ex. "RPortPrototype")
   - Atp Classifier - 
   - Category - To organize and group similar CryptoProviderInterface together for easier management and navigation. It provides a way to classify CryptoProviderInterface based on their functionality or purpose
   - Log and Trace Message Collection Set - 
   - May Be Unconneceted - 
   - Required Interface - Select required interafce as "CryptoProviderInterface" (ex. "CPI_CryptoQTApp")
.. image:: Images_CP/SetRPShortNamewithRequiredInterface.png
   :align: center

*****************
Machine Manifest
*****************
---------------------
Create an ARXML File 
---------------------
   1) Right-click on the Project Name(ex: cryptoproviderconf)
   2) Click on New -> AUTOSAR File
   3) Provide the ARXML file name in "File name:" Ex: Machine_Manifest.arxml
   4) Change ARPackage Shortname(ex:RB) 
   5) Click "Finish"
.. image:: Images_CP/CreateMachineManifest.png
   :align: center

--------------------------------------------
Configure Machine In Machine Manifest ARXML
--------------------------------------------
   1) Click on "New AR element" in xAAP Editor
   2) Select "Machine" in "Element Type"
   3) Provide the package path(ex: RB/VRTE/Machines)
   4) Select "Machine_Manifest.arxml" in "File Name"
   5) Click "OK"
.. image:: Images_CP/CreateMachine.png
   :align: center

**Attributes for Machine**

   - Machine - Provide the short name (ex: "Flexiblesafty")
   - ARPackage - Path
   - Atp Classifier - 
   - Category - To organize and group similar CryptoProviderInterface together for easier management and navigation. It provides a way to classify CryptoProviderInterface based on their functionality or purpose
   - Machine Design -  if “Machine Design” is created then click on browse option (…) and select “Machine Design”.
   - Trusted Platform Executable Launch Behavior - Set as "monitorMode"
.. image:: Images_CP/SetMachineAttribute.png
   :align: center

-----------------------------------
Create a CryptoModuleInstantiation
-----------------------------------
   1) Right-click on the created Machine("Flexiblesafty")
   2) Select New Child -> Module Instantiations -> Crypto Module Instantiation
.. image:: Images_CP/SelectCryptoModuleInstantiation.png
   :align: center

**Attributes for CryptoModuleInstantiation**
   - CryptoModuleInstantiation - Provide the Name(Ex:"CryptoModuleInstantiation_PrpClass1")
   - Category - To organize and group similar CryptoProviderInterface together for easier management and navigation. It provides a way to classify cryptoproviderinterface based on their functionality or purpose
.. image:: Images_CP/SetShortNameForCryptoModuleInstantiation.png
   :align: center

============================================================
Configure CryptoProviderInterface In Machine Manifest ARXML
============================================================

------------------------
Create a CryptoProvider
------------------------
   1) Right-click on the created CryptoModuleInstantiation(CryptoModuleInstantiation_PrpClass1)
   2) Select New Child -> Crypto Provider -> Crypto Provider
.. image:: Images_CP/CreateCryptoprovider.png
   :align: center

**Attributes for Crypto Provider**

   - Crypto Key Slot - Provide the Name(Ex:"WOLFCRYPT_PROVIDER")
   - Category - To organize and group similar CryptoProviderInterface together for easier management and navigation. It provides a way to classify CryptoProviderInterface based on their functionality or purpose                
.. image:: Images_CP/AttributesforCryptoProvider.png
   :align: center

------
Note
------
   * Keyslots are created after creating the Crypto Provider
   * Follow the below document if you want to create and configure keyslots. (Continue from step 'Create a keyslot')

CryptoKeySlot Configuration
``````````````````````````````````

.. toctree::
    :maxdepth: 1

    ../../user_doc/CryptoKeySlot_Configuration.rst

**************
Crypto Mapping
**************
---------------------
Create an ARXML File 
---------------------
   1) Right-click on the created Project Name(ex:cryptoproviderconf)
   2) Click on New -> AUTOSAR File 
   3) Provide the ARXML file name in "File name:" path(Ex: CryptoQTApp_CryptoMapping.arxml)
   4) Change ARPackage Shortname(ex:RB) 
   5) Click "Finish"
.. image:: Images_CP/CreateArxmlForCryptoMapping.png
   :align: center

=========================================================================
Configure CryptoProviderToPortPrototypeMapping In Crypto Mapping ARXML
=========================================================================

------------------------------------------------
Create a CryptoProviderToPortPrototypeMapping
------------------------------------------------
   1) Click on "New AR element" in xAAP Editor
   2) Select "CryptoProviderToPortPrototypeMapping" in "Element Type"
   3) Select "CryptoQTApp_CryptoMapping.arxml" in "File Name"
   4) Click on "OK" 
.. image:: Images_CP/cryptoproviderportprototypemapping.png
   :align: center

**Attributes for CryptoProviderToPortPrototypeMapping**

   - "Crypto Provider To Port Prototype Mapping" - Provide the name (Ex: CPIMap_Wolfcryptprovider)
   - "ARPackage" -  Package path
   - "Category" - To organize and group similar CryptoProviderInterface together for easier management and navigation. It provides a way to classify CryptoProviderInterface based on their functionality or purpose
   - "Crypto Provider" - It represents the mapped cryptoprovider. Set “Crypto Providere” click on browse option (…) and select 
   - "Process" -  It represents the process required as context for the mapping. Set if “Process” is created then click on browse option (…) and select “Process”.
.. image:: Images_CP/SetCryptoCertificateToPortPrototypeMappingAttr.png
   :align: center


---------------------------------------------------------------------------------------------------------
Create “Port Prototype in InExecutable Instance Ref” under this “CryptoProviderToPortPrototypeMapping”
---------------------------------------------------------------------------------------------------------
   1) Right-click on the created Machine file(ex: CPIMap_Wolfcryptprovider)
   2) Select New Child -> Port Prototype -> Port Prototype in Executable Instance Ref
.. image:: Images_CP/SelectInExecutableInstanceRef.png
   :align: center

**Attributes for Port Prototype In Executable Instance Ref**

   - “context Root Sw Component Prototype” - It represents the top-level-composition of software components within an Executable. Set if “context Root Sw Component Prototype” is created then click on browse option (…) and select “context Root Sw Component Prototype”.
   - "TargetRPort Prototype" - It represents Component port requiring a certain port interface. Set “targetRPort Prototype” click on browse option (…) and select “targetRPort Prototype”
   - "Base" - If it is created then click on browse option (…) and select “Base”. Note: “context Root Sw Component Prototype” and “Base” will be created in Execution Manifest ARXML.

.. image:: Images_CP/SetPortPrototypeInExecutableInstanceRef.png
   :align: center

******************
Reference Document
******************
   - AUTOSAR_TPS_ManifestSpecification.pdf