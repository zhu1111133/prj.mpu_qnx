.. User Document: Configuration of CryptoCertificate.

###################################
Configuration of CryptoCertificate
###################################

*******
Purpose
*******
The purpose of this document is to provide a brief on how CryptoCertificate Configuration can be built and generated.

*********************************************
Overview of CryptoCertificates Configuration
*********************************************
.. image:: Image/OverviewOfConfiguration.png
   :align: center


*************************************
Build CryptoCertificate Configuration
*************************************

----------------
Create a Project
----------------
   * Launch VRTE Adaptive Studio
   * Click on the "File" and "New" and "Autosar Project" option
   * Provide the "Project Name" and Click "Finish" option
.. image:: Image/NewProject.png
   :align: center

******************
Application Design
******************

-------------------
Create a ARXML File
-------------------
   * Right-click on the created Project Name
   * Click on the "File", "New", "AUTOSAR File" option
   * Provide the ARXML file name in "File name:" path(ex: CryptoQTApp_Design.arxml)
   * Click "Finish" option
.. image:: Image/AutosarFile.png
   :align: center

-----------------------------------
Create a CryptoCertificateInterface
-----------------------------------
   * 1 - Click on "New AR element" in xAAP Editor
   * 2 - Select "CryptoCertificateInterface" in "Element Type"
   * 3 - Provide the package path(ex: RB/VRTE)
   * 4 - Select the created arxml file name(ex: CryptoQTApp_Design.arxml) in "FileName".
   * 5 - Click on the "OK" button
.. image:: Image/cryptocertificateinterface.png
   :align: center

**Attributes for CryptoCertificateInterface**

   - "Crypto Certificate Interface" - Provide the short name of CryptoCertificateInterface(Ex: CCI_CryptoQTApp)
   - "Category" - To organize and group similar CryptoCertificateInterface together for easier management and navigation. It provides a way to classify CryptoCertificateInterface based on their functionality or purpose
   - "Is Private" - It controls the possibility to access the content of the CryptoCertificateSlot
   - “IsService” - This property is a boolean, it indicates whether the CryptoCertificateInterface represents a service
   - "ServiceKind" - If "IsService" is true, ”ServiceKind” property might specify the type or category of service the CryptoCertificateInterface represents
   - “ShortNamePattern” = This property could define a specific pattern or format that the short name should adhere to.
   - “Writeaccess” -  This attribute defines whether the application has write-access to the CryptoCertificate (true) or only read-access (false)
.. image:: Image/SetCryptoCertificateInterfaceAttr.png
   :align: center

---------------------------------------------
Create a Adaptive ApplicationSwCompontentType
---------------------------------------------
   * 1 - Click on "New AR element" in xAAP Editor
   * 2 - Select "AdaptiveApplicationSwComponentType" in "Element Type"
   * 3 - Click on the "OK" button
.. image:: Image/NewArElementAASwComponentType.png
   :align: center

**Attributes for Adaptive Application Sw Compontent Type**

   - "Adaptive Application Sw Compontent Type*" - Provide the short name of Adaptive ApplicationSwCompontentType(Ex: SWC_CryptoQTApp)
   - "Category" - To organize and group similar CryptoCertificateInterface together for easier management and navigation. It provides a way to classify CryptoCertificateInterface based on their functionality or purpose
   - "Sw Mapping Constraints" - 
   -  "Unit Groups" - 
.. image:: Image/SetSWcTypeShortName.png
   :align: center

------------------------
Create a RPort Prototype
------------------------
   * Right-click on the Adaptive ApplicationSwComponentType(SWC_CryptoQTApp)
   * Select "New Child", "Ports", "RPort Prototype"
.. image:: Image/CreatedRPortPrototype.png
   :align: center

**Attributes for RPort Prototype**

   -  "RPort Prototype" - Provide the short name (ex. "RPortPrototype")
   - "Atp Classifier" - 
   - "Category" - To organize and group similar CryptoCertificateInterface together for easier management and navigation. It provides a way to classify CryptoCertificateInterface based on their functionality or purpose
   - "Log and Trace Message Collection Set:" - 
   - "May Be Unconneceted" - 
   - "Required Interface" - Select required interafce as "CryptoCertificateInterface" (ex. "CCI_CryptoQTApp")
.. image:: Image/SetRPShortNamewithRequiredInterface.png
   :align: center

****************
Machine Manifest
****************
-------------------
Create a ARXML File 
-------------------
   * Right-click on the Project Name(ex: certconf)
   * Click on the "New", "AUTOSAR File" option
   * Provide the ARXML file name in "File name:" path
   * Change ARPackage Shortname(ex:RB) 
.. image:: Image/CreateMachineManifest.png
   :align: center

-------------------------------------------
Configure Machine In Machine Manifest ARXML
-------------------------------------------
   * 1 - Click on "New AR element" in xAAP Editor
   * 2 - Select "Machine" in "Element Type"
   * 3 - Provide the package path(ex: RB/VRTE/Machines)
   * 4 - Select "Machine_Manifest.arxml" in "File Name"
   * 5 - Click on the "OK" button
.. image:: Image/CreateMachine.png
   :align: center

**Attributes for Machine**

   - "Machine" - Provide the short name (ex: "Flexiblesafty")
   - "ARPackage" - Path
   - "Atp Classifier" - 
   - "Category" - To organize and group similar CryptoCertificateInterface together for easier management and navigation. It provides a way to classify CryptoCertificateInterface based on their functionality or purpose
   - "Machine Design" -  if “Machine Design” is created then click on browse option (…) and select “Machine Design”.
   - “Trusted Platform Executable Launch Behavior” - Set as "monitorMode"
.. image:: Image/SetMachineAttribute.png
   :align: center

----------------------------------
Create a CryptoModuleInstantiation
----------------------------------
   * Right-click on the created Machine("Flexiblesafty")
   * Select "New Child", "Module Instantiations", "Crypto Module Instantiation"
.. image:: Image/SelectCryptoModuleInstantiation.png
   :align: center


**Attributes for CryptoModuleInstantiation**
   - "CryptoModuleInstantiation" - Provide the Name(Ex:"CryptoModuleInstantiation_PrpClass1")
   - "Category" - To organize and group similar CryptoCertificateInterface together for easier management and navigation. It provides a way to classify CryptoCertificateInterface based on their functionality or purpose

.. image:: Image/SetShortNameForCryptoModuleInstantiation.png
   :align: center

=====================================================
Configure CryptoCertificate In Machine Manifest ARXML
=====================================================

--------------------------
Create a CryptoCertificate
--------------------------
   * Right-click on the created CryptoModuleInstantiation("CryptoModuleInstantiation_PrpClass1")
   * Select "New Child", "Crypto Certificates", "Crypto Certificate"
.. image:: Image/CryptoCertificate.png
   :align: center


**Attributes for Crypto Certificate**

   - "Crypto Certificate" - Provide the Name(Ex:"TrustAnchorRootCertificate")
   - "Category" - To organize and group similar CryptoCertificateInterface together for easier management and navigation. It provides a way to classify CryptoCertificateInterface based on their functionality or purpose
   - "Is Private" - This attribute controls the possibility to access the content of the CryptoCertificateSlot by Find() interfaces of the X509 Provider. Set "Is Private" as true/false
                 
.. image:: Image/SetCryptoCertificateShortName.png
   :align: center

======================================
Configuration of Non-AUTOSAR parameter
======================================

------------------
Create “AdminData”
------------------
   * Right-click on the created Crypto Certificate("TrustAnchorRootCertificate")
   * Select "New Child", "AdminData"

.. image:: Image/AdminData.png
   :align: center

-----------------------------------------
Create admin data under adminData feature
-----------------------------------------

Create Sdg:
   - Right-click on the "AdminData"
   - Select "New Child", "Sdgs", "Sdg"
   - Provide the "Gid" value(ex."RB:VRTE")
   .. image:: Image/sdg_image.png
      :align: center


Create “SdgContents” under this “Sdg”
   - Right-click on the "Sdg"
   - Select "New Child", "Sdg Contents Type", "Sdg Contents"
   .. image:: Image/sdg_contents_image.png
      :align: center

Create “Sdg<Sdgs>” under this “SdgContents”
   - Right-click on the "“SdgContents”"
   - Select "New Child", "Sdgs", "Sdg"
   - Provide the "Gid" value(ex: crypto)  
   .. image:: Image/Sdgs_Sdg_image.png
      :align: center
 

Create “SdgContents” under this “Sdg”
   - Right-click on the "Sdg"
   - Select "New Child", "Sdg Contents Type", "Sdg Contents"
   .. image:: Image/Sdgs_Sdg_contents_image.png
   :align: center

Create DeploymentDetails:
   - Right-click on the "“SdgContents”"
   - Select "New Child", "Sds", "Sd"
   - Provide the "Gid" as deploymentDetails
   - Provide the "Value" (ex: certstore/trustanchorootcertificate.bin)
   .. image:: Image/Setsds_Sd_deploymentDetails.png
      :align: center

Create DeploymentType:
   - Right-click on the "“SdgContents”"
   - Select "New Child", "Sds", "Sd"
   - Provide the "Gid" as deploymentType
   - Provide the "Value" (ex: SwCertFile)   
   .. image:: Image/Setsds_Sd_deploymentType.png
      :align: center

Create AssociatedProvider:
   - Right-click on the "“SdgContents”"
   - Select "New Child", "Sds", "Sd"
   - Provide the "Gid" as associatedProvider
   - Provide the "Value" (ex: WOLFCRYPT_PROVIDER)
   .. image:: Image/Setsds_Sd_associatedProvider.png
      :align: center

**************
Crypto Mapping
**************
-------------------
Create a ARXML File 
-------------------
   * 1 - Right-click on the created Project Name(ex: certconf)
   * 2 - Click on the "New", "AUTOSAR File" option
   * 3 - Provide the ARXML file name in "File name:" path(Ex: CryptoQTApp_CryptoMapping.arxml)
   * 4 - Change ARPackage Shortname(ex:RB) 
   * 5 - Click "Finish" option
.. image:: Image/CreateArxmlForCryptoMapping.png
   :align: center

=========================================================================
Configure CryptoCertificateToPortPrototypeMapping In Crypto Mapping ARXML
=========================================================================

------------------------------------------------
Create a CryptoCertificateToPortPrototypeMapping
------------------------------------------------
   * 1 - Click on "New AR element" in xAAP Editor
   * 2 - Select "CryptoCertificateToPortPrototypeMapping" in "Element Type"
   * 3 - Select "CryptoQTApp_CryptoMapping.arxml" in "File Name"
   * 4 - Click on the "OK" button
.. image:: Image/SelectCryptoCertificateToPortPrototypeMapping.png
   :align: center

**Attributes for CryptoCertificateToPortPrototypeMapping**

   - "Crypto Key Slot To Port Prototype Mapping" - Provide the name (Ex: CCMap_TrustAnchorRootCertificate)
   - "ARPackage" -  Package path
   - "Category" - To organize and group similar CryptoCertificateInterface together for easier management and navigation. It provides a way to classify CryptoCertificateInterface based on their functionality or purpose
   - "Crypto Certificate" - It represents the mapped cryptoCertificate. Set “Crypto Certificate” click on browse option (…) and select “Crypto Certificate” (ex.TrustAnchorRootCertificate).
   - "Process" -  It represents the process required as context for the mapping. Set if “Process” is created then click on browse option (…) and select “Process”.
   - "Write Access" - This attribute defines whether the application has write-access to the CryptoCertificate (true) or only read-access (false). Set “Writeaccess” as “true/false”.

.. image:: Image/SetCryptoCertificateToPortPrototypeMappingAttr.png
   :align: center

---------------------------------------------------------------------------------------------------------
Create “Port Prototype in InExecutable Instance Ref” under this “CryptoCertificateToPortPrototypeMapping”
---------------------------------------------------------------------------------------------------------
   * 1 - Right-click on the created Machine file(ex: CCMap_TrustAnchorRootCertificate)
   * 2 - Select "New Child", "Port Prototype" and "Port Prototype in Executable Instance Ref"
.. image:: Image/SelectInExecutableInstanceRef.png
   :align: center

**Attributes for Port Prototype In Executable Instance Ref**

   - “context Root Sw Component Prototype” - It represents the top-level-composition of software components within an Executable. Set if “context Root Sw Component Prototype” is created then click on browse option (…) and select “context Root Sw Component Prototype”.
   - "TargetRPort Prototype" - It represents Component port requiring a certain port interface. Set “targetRPort Prototype” click on browse option (…) and select “targetRPort Prototype” (ex. RP_TrustAnchorRootCertificate).
   - "Base" - If it is created then click on browse option (…) and select “Base”. Note: “context Root Sw Component Prototype” and “Base” will be created in Execution Manifest ARXML.

.. image:: Image/SetPortPrototypeInExecutableInstanceRef.png
   :align: center

******************
Reference Document
******************
   - AUTOSAR_TPS_ManifestSpecification.pdf