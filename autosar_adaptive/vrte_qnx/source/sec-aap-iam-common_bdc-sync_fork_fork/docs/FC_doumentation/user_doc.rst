.. User Document: IAM

###################################
IAM
###################################

*******
Purpose
*******
The purpose of this document is to provide a brief on how IAM works.
IAM focuses on providing means to limit access from Adaptive Applications to interfaces of the Adaptive Platform Foundation,
Service Interfaces, and well-defined resources related to Function Clusters.

.. _IAM Configuration:

*********************************************
Overview of IAM Configuration
*********************************************
   * If IamModuleInstantiation.LocalAccessControlEnabled is defined and set as  "true" or not be defined(null), then IAM functionality is enabled  and permission check is enabled.
   * If IamModuleInstantiation.Local AccessControlEnabled is defined and set to false , then IAM functionality is disabled ,no permsission check is done and always return true. 
.. image:: Image/IAMModInst.PNG
   :align: center


*************************************
Grant Configuration
*************************************
The Configuration of grants is done on two levels:
    1- Grant design, done by application designer.
    2- Grant deployment, done by the integrator.
	

----------------
1-Grant design
----------------
GrantDesigns are only hints from the implementer of the application to the integrator (they are not used by IAM library).

.. image:: Image/grant_design.PNG
   :align: center

------------------
2-Grant deployment
------------------
.. image:: Image/grant_deployment.PNG
   :align: center

---------------------------
3-Grant - Service Instance
---------------------------
Grants are linked to Service Instances.

.. image:: Image/COM_OfferServiceGrant.png
   :align: center

----------------------------------------
4-ServiceInstanceToPortPrototypeMapping
----------------------------------------
The service can be linked to a specific process through ServiceInstanceToPortPrototypeMapping.

.. image:: Image/ServiceInstanceToPortPrototypeMapping.png
   :align: center


*************************************************************************
IamModuleInstantiation reference if multiple Software Clusters exists
*************************************************************************
Customers normally do have more than one Software Cluster in their system. Single IamModuleInstantiation
will be there for a Machine and the same will be referenced by all Software Clusters.

.. image:: Image/MutipleSWCL.png
   :align: center


-----------------
User-Hints
-----------------
GenerateGrantRequestPIPC and GenerateGrantRequestSomeIP use make_shared which is a heap allocation.
Due to to usage of Dynamic memomry allocation, it is recommended to initialise IAM before RUN state.

********************************************
Steps for the FC's if they use explicit IPC:
********************************************
   * Tests to be performed with OS security enabled.
   * Define Grants for the Service Interfaces used. 
   * The grants must match the User IDs assigned by the OS security deployment.
   * IamModuleInstantiation.localComAccessControlEnabled is either not defined or set to true.


******************
Reference Document
******************
   - AUTOSAR_TPS_ManifestSpecification.pdf