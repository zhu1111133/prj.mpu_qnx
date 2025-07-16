.. _CONCEPT_ROLLOUT_IPC_DEPLOYMENT:

IPC deployment: Changes and Rollout-Plan
****************************************

This file is meant as summary for the changes that will be part of the rollout of the IPC-deployment and the file-based config. At the bottom of the document also the current status of the rollout plan is sketched. This file should summarize all changes. Dependent on the summary change-information shall be given to customers, other clusters and other stakeholders.

Summary of Changes
==================
- InstanceIdentifier changes to be able to identify deployments. See :ref:`INSTANCE_IDENTIFIER_DESIGN`.
- InstanceIdentifier::Any is no longer provided.
- Default argument InstanceIdentifier::Any has been removed from Proxy::FindService() and Proxy::StartFindService().
- User-Library needs a configuration-file for SOMEIP-deployment and the new IPC-deployment
- The implicit deployment (the old "IPC"-deployment) will remain mainly unchanged, especially there is no need for a configuration file. Some functionality (local IAM, switching deployment after compilation-time) will only be available after users stop using the implicit deployment. Open question below.
- Additional arxml configuration is needed for SOMEIP as mentioned in :ref:`COM_CLIENT_FLATBUFFER_ROLLOUT`. Some users may already have this configuration.
- Explicit IPC deployment. See :ref:`IPC_DEPLOYMENT_ROLLOUT`.

Summary of Benefits of the Changes
==================================
- Prerequisite for local IAM (planned for PI-1-2024)
- Deployment changes possible after application compile time, especially switches between IPC-deployment and SOMEIP-deployment
- The same generated interface can be used with different deployments
- In case several processes are created from the same executable, different deployments for the same interface in different processes
- Several small limitations lifted (ResolveInstanceIDs works immediately, InstanceIdentifiers form a total order)

Changes to the InstanceIdentifier
=================================

See :ref:`INSTANCE_IDENTIFIER_DESIGN`.

Changes to the Target-Deployment (needed Files)
===============================================

See :ref:`COM_CLIENT_FLATBUFFER_ROLLOUT` and :ref:`COM_CLIENT_FLATBUFFER_DEPLOYMENT`.


Smaller Changes
===============
- SecOC: The service instances for VerificationStatus and VerificationStatusConfigurationByDataId and VerificationStatusConfigurationByFreshnessId change:

    - VerificationStatus instace Id has been set to 1

    - VerificationStatusConfigurationByDataId instace Id has been set to 2

    - VerificationStatusConfigurationByFreshnessId instace Id has been set to 3

- new dsls will be available on user side ``COMCLIENT.ecucfgdsl``.

- cmake variable ``com-communication-manager_DSLS`` has been changed to ``com-communication-manager_DSLS_DIR``, ``com-communication-manager_COM_DSLS`` and ``com-communication-manager_COMCLIENT_DSLS``:

    - ``com-communication-manager_DSLS_DIR`` points to the dir where all dsls are stored.

    - ``com-communication-manager_COM_DSLS`` points to gateway dsls file.

    - ``com-communication-manager_COMCLIENT_DSLS`` points to the client dsls file.

- new cmake function provided by COM to generate client flatbuffers ``add_vrte_com_proc_flatcfg_config``.


Open Points for local IAM
=========================

How to handle the implicit deployment/ missing configuration file for the user-lib
----------------------------------------------------------------------------------

- The implicit deployment should work out of the box without the need of configuration files.
- The integrator needs to be able to switch the IPC-deployment off for all processes to enforce local IAM.

Proposal:

- The usage of the implicit deployment needs no configuration file.
- Users need to change the constructors for the IPC-deployment when using the PI5-release to clarify what they are doing. (the current implementation even omits that and implicit deployment can be used without changes, this is the other option)
- The arapipcd has a setting for disabling the implicit deployment (automatically trigerred when local IAM is switched on). This setting needs to be discussed.
- Application-code receives errors if there is no configuration file and the implicit deployment is turned off in the arapipcd, otherwise the configuration with implicit deployment InstanceIdentifiers works.
- Non implicit deployment InstanceIdentifiers and InstanceSpecifiers always result in an error when the user-lib does not find a configuration file.

Local usage of SOMEIP-deployment
--------------------------------
- What does that mean for local IAM?
- How to configure the respective grants?

IAM-details
-----------
- Not part of this file.


Intended Rollout-Plan
=====================

- PI-4-2023: 
    - Corrected InstanceSpecifier
    - Detailed information about the immediate need to fit to the changes after IPC-deployment
    - Rough information about the longer plan, including local IAM, and other functionality not available with the implicit deployment
    
- PI-5-2023
    - IPC-Deployment and file-based config
    - Information about local IAM configuration needs
    - Detailed switching-instructions for users from implicit deployment to the IPC-deployment

- PI-1-2024
    - Local IAM changes
    - Detailed instructions how to configure local IAM 
    - Good point in time to switch to the real IPC-deployment and also configure the local IAM grants.
