.. _IPC_DEPLOYMENT_SECOC_SERVICES:

IPC deployment for COM SecOc Services
*************************************

Because of the migration to explicit ipc deployment of the COM SecOc Services, the following steps must be done in order for the COM Gateway to work and for the Users to use the SecOc Services:

- COM must provide arxmls which contains SecOc configuration
- COM gateway will require additional flatbuffer in order to work.
- Users which want to use the SecOc Services in their app must do additional configuration.
- Users which want to apply IAM for the SecOc Services must do additional configuration.

Arxmls provided by COM
----------------------

COM will provide the following arxmls:

- com-communication-manager-verification_status_interfaces.arxml
- com-communication-manager-secoc_deployment.arxml

The arxmls will be part of the COM package, and the Users can use the cmake variable ${com-communication-manager_SECOC_ARXMLS} to get their location.

com-communication-manager-verification_status_interfaces.arxml contains the following:

- Service Interface /ara/com/secoc/VerificationStatus.
- Service Interface /ara/com/secoc/VerificationStatusConfigurationByDataId.
- Service Interface /ara/com/secoc/VerificationStatusConfigurationByFreshnessId.
- AdaptiveApplicationSwComponentType /ara/com/secoc/SecOCAppProvider with provider ports: pp_VerificationStatus, pp_VerificationStatusConfigurationByDataId and pp_VerificationStatusConfigurationByFreshnessId.
- AdaptiveApplicationSwComponentType /ara/com/secoc/SecOCAppRequired with required ports: rp_VerificationStatus, rp_VerificationStatusConfigurationByDataId and rp_VerificationStatusConfigurationByFreshnessId.

com-communication-manager-secoc_deployment.arxml contains the following:

- User defined deployment /ara/com/secoc/deployments/verification_status_deployment with service id 65504.
- User defined deployment /ara/com/secoc/deployments/verification_status_configuration_by_dataId_deployment with service id 65505.
- User defined deployment /ara/com/secoc/deployments/verification_status_configuration_by_freshnessId_deployment with service id 65506.
- Provided User defined instance /ara/com/secoc/instances/ProvidedVerificationStatus with instance id 1.
- Provided User defined instance /ara/com/secoc/instances/ProvidedVerificationStatusConfigurationByDataId with instance id 1.
- Provided User defined instance /ara/com/secoc/instances/ProvidedVerificationStatusConfigurationByFreshnessId with instance id 1.
- Required User defined instance /ara/com/secoc/instances/RequiredVerificationStatus with instance id 1.
- Required User defined instance /ara/com/secoc/instances/RequiredVerificationStatusConfigurationByDataId with instance id 1.
- Required User defined instance /ara/com/secoc/instances/RequiredVerificationStatusConfigurationByFreshnessId with instance id 1.


Additional COM gateway flatbuffer
---------------------------------

The COM gateway will required an additional flatbuffer. The COM package will contain the flatbuffer at the location rb-com/bin/flatcfg/comclient_com_sipgateway__SWCL_1_flatcfg.bin which must be copied at the location pointed by ECUCFG_ENV_VAR_ROOTFOLDER. This flatbuffer can be used if the Users are ok with the default deployment IDs.

If the User want to change any Id in the deployment arxml, they will also need regenerate the comclient_com_sipgateway__SWCL_1_flatcfg.bin. To keep in mind that flatbuffer must be able to resolve the following InstanceSpecifiers required by the COM gateway:

- com_sipgateway/com_sipgateway_RootSwComponent/pp_VerificationStatus
- com_sipgateway/com_sipgateway_RootSwComponent/pp_VerificationStatusConfigurationByDataId
- com_sipgateway/com_sipgateway_RootSwComponent/pp_VerificationStatusConfigurationByFreshnessId

Additional configuration required for User Apps
-----------------------------------------------

In order for the User Apps to use the SecOc services, the Users will need to add additional configuration:

- Create required ports in their AdaptiveApplicationSwComponentType which points to the SecOc Service Interfaces, or the Users could use the already available required ports from com-communication-manager-verification_status_interfaces.arxml. If the Users wishes to use the existing required ports, then they will need to use composition. The Executable must point to the composition instead of the AdaptiveApplicationSwComponentType in that case. Example:

.. code-block:: xml

    <AR-PACKAGE>
      <SHORT-NAME>SwComponentTypes</SHORT-NAME>
      <ELEMENTS>
        <COMPOSITION-SW-COMPONENT-TYPE>
          <SHORT-NAME>comp</SHORT-NAME>
          <COMPONENTS>
            <SW-COMPONENT-PROTOTYPE>
              <SHORT-NAME>sw_comp_1</SHORT-NAME>
              <TYPE-TREF DEST="ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE">/ara/com/example/UserApp</TYPE-TREF>
            </SW-COMPONENT-PROTOTYPE>
            <SW-COMPONENT-PROTOTYPE>
              <SHORT-NAME>sw_comp_2</SHORT-NAME>
              <TYPE-TREF DEST="ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE">/ara/com/secoc/SecOCAppRequired</TYPE-TREF>
            </SW-COMPONENT-PROTOTYPE>
          </COMPONENTS>
        </COMPOSITION-SW-COMPONENT-TYPE>
      </ELEMENTS>
    </AR-PACKAGE>

    <EXECUTABLE>
      <SHORT-NAME>UserExecutable</SHORT-NAME>
      <ROOT-SW-COMPONENT-PROTOTYPE>
        <SHORT-NAME>app1_RootSwComponent</SHORT-NAME>
        <APPLICATION-TYPE-TREF DEST="COMPOSITION-SW-COMPONENT-TYPE">/SwComponentTypes/comp</APPLICATION-TYPE-TREF>
      </ROOT-SW-COMPONENT-PROTOTYPE>
    </EXECUTABLE>

- Create Required User Defined instances which uses the defined deployment, or the Users could use the already available instances from com-communication-manager-secoc_deployment.arxml. Example:

.. code-block:: xml

    <REQUIRED-USER-DEFINED-SERVICE-INSTANCE>
      <SHORT-NAME>RequiredVerificationStatus</SHORT-NAME>
      <ADMIN-DATA>
        <SDGS>
          <SDG GID="VRTE">
            <SD GID="Service-Instance-Id">1</SD>
          </SDG>
        </SDGS>
      </ADMIN-DATA>
      <SERVICE-INTERFACE-DEPLOYMENT-REF DEST="USER-DEFINED-SERVICE-INTERFACE-DEPLOYMENT">/ara/com/secoc/deployments/verification_status_deployment</SERVICE-INTERFACE-DEPLOYMENT-REF>
    </REQUIRED-USER-DEFINED-SERVICE-INSTANCE>

- Map the Required User Service Instances to the Process and to the Required port. Example: 

.. code-block:: xml

    <SERVICE-INSTANCE-TO-PORT-PROTOTYPE-MAPPING>
      <SHORT-NAME>RequiredVerificationStatusMapping</SHORT-NAME>
      <PORT-PROTOTYPE-IREF>
        <CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF DEST="ROOT-SW-COMPONENT-PROTOTYPE">/ara/com/example/UserExecutable/app1_RootSwComponent</CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF>
        <CONTEXT-COMPONENT-PROTOTYPE-REF DEST="SW-COMPONENT-PROTOTYPE">/SwComponentTypes/comp/sw_comp_2</CONTEXT-COMPONENT-PROTOTYPE-REF>
        <TARGET-PORT-PROTOTYPE-REF DEST="R-PORT-PROTOTYPE">/ara/com/secoc/SecOCAppRequired/rp_VerificationStatus</TARGET-PORT-PROTOTYPE-REF>
      </PORT-PROTOTYPE-IREF>
      <PROCESS-REF DEST="PROCESS">/ara/com/example/UserProcess</PROCESS-REF>
      <SERVICE-INSTANCE-REF DEST="REQUIRED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/RequiredVerificationStatus</SERVICE-INSTANCE-REF>
    </SERVICE-INSTANCE-TO-PORT-PROTOTYPE-MAPPING>

Inside of the User App, he can use InstanceIdentifier 1 to create the proxies (given that default configuration is used), or he can use InstanceSpecifiers. The string for InstanceSpecifiers depends on how the configuration was made. An example for InstanceSpecifiers could be: UserExecutable/app1_RootSwComponent/sw_comp_2/rp_VerificationStatus

Additional configuration for IAM
--------------------------------

In order to use IAM with the SecOC Service, the following additional configuration is needed:

- Map the Provided User defined instance from com-communication-manager-secoc_deployment.arxml to the User definition of the COM Gateway Process and to the Provided Ports from the com-communication-manager-verification_status_interfaces.arxml. Example:

.. code-block:: xml

    <SERVICE-INSTANCE-TO-PORT-PROTOTYPE-MAPPING>
      <SHORT-NAME>ProvidedVerificationStatusMapping</SHORT-NAME>
      <PORT-PROTOTYPE-IREF>
        <CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF DEST="ROOT-SW-COMPONENT-PROTOTYPE">/ara/Executables/com_sipgateway/com_sipgateway_RootSwComponent</CONTEXT-ROOT-SW-COMPONENT-PROTOTYPE-REF>
        <TARGET-PORT-PROTOTYPE-REF DEST="P-PORT-PROTOTYPE">/ara/com/secoc/SecOCAppProvider/pp_VerificationStatus</TARGET-PORT-PROTOTYPE-REF>
      </PORT-PROTOTYPE-IREF>
      <PROCESS-REF DEST="PROCESS">/ara/Processes/com_sipgateway</PROCESS-REF>
      <SERVICE-INSTANCE-REF DEST="PROVIDED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/ProvidedVerificationStatus</SERVICE-INSTANCE-REF>
    </SERVICE-INSTANCE-TO-PORT-PROTOTYPE-MAPPING>

- Map all the SecOC Services to the Machine. Example:

.. code-block:: xml

    <USER-DEFINED-SERVICE-INSTANCE-TO-MACHINE-MAPPING>
    <SHORT-NAME>SecOCServicesMappingToMachine</SHORT-NAME>
    <COMMUNICATION-CONNECTOR-REF DEST="ETHERNET-COMMUNICATION-CONNECTOR">/MachineDesigns/EthernetCommunicationConnector</COMMUNICATION-CONNECTOR-REF>
    <SERVICE-INSTANCE-REFS>
        <SERVICE-INSTANCE-REF DEST="PROVIDED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/ProvidedVerificationStatusConfigurationByDataId</SERVICE-INSTANCE-REF>
        <SERVICE-INSTANCE-REF DEST="REQUIRED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/RequiredVerificationStatusConfigurationByDataId</SERVICE-INSTANCE-REF>
        <SERVICE-INSTANCE-REF DEST="PROVIDED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/ProvidedVerificationStatus</SERVICE-INSTANCE-REF>
        <SERVICE-INSTANCE-REF DEST="PROVIDED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/ProvidedVerificationStatusConfigurationByFreshnessId</SERVICE-INSTANCE-REF>
        <SERVICE-INSTANCE-REF DEST="REQUIRED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/RequiredVerificationStatusConfigurationByFreshnessId</SERVICE-INSTANCE-REF>
        <SERVICE-INSTANCE-REF DEST="REQUIRED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/RequiredVerificationStatus</SERVICE-INSTANCE-REF>
    </SERVICE-INSTANCE-REFS>
    </USER-DEFINED-SERVICE-INSTANCE-TO-MACHINE-MAPPING>

- Create all grants. Example:

.. code-block:: xml

    <ELEMENTS>
        <COM-OFFER-SERVICE-GRANT>
          <SHORT-NAME>ComOfferServiceGrant</SHORT-NAME>
          <SERVICE-INSTANCE-REF DEST="PROVIDED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/ProvidedVerificationStatus</SERVICE-INSTANCE-REF>
        </COM-OFFER-SERVICE-GRANT>
        <COM-FIND-SERVICE-GRANT>
          <SHORT-NAME>ComFindServiceGrant</SHORT-NAME>
          <SERVICE-INSTANCE-REF DEST="REQUIRED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/RequiredVerificationStatus</SERVICE-INSTANCE-REF>
        </COM-FIND-SERVICE-GRANT>
        <COM-EVENT-GRANT>
          <SHORT-NAME>ComEventGrant</SHORT-NAME>
          <SERVICE-INSTANCE-REF DEST="REQUIRED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/RequiredVerificationStatus</SERVICE-INSTANCE-REF>
          <SERVICE-DEPLOYMENT-REF DEST="USER-DEFINED-EVENT-DEPLOYMENT">/ara/com/secoc/deployments/verification_status_deployment/VerificationStatus</SERVICE-DEPLOYMENT-REF>
        </COM-EVENT-GRANT>
        <COM-METHOD-GRANT>
          <SHORT-NAME>ComMethodGrant</SHORT-NAME>
          <SERVICE-INSTANCE-REF DEST="REQUIRED-USER-DEFINED-SERVICE-INSTANCE">/ara/com/secoc/instances/RequiredVerificationStatusConfigurationByDataId</SERVICE-INSTANCE-REF>
          <SERVICE-DEPLOYMENT-REF DEST="USER-DEFINED-METHOD-DEPLOYMENT">/ara/com/secoc/deployments/verification_status_configuration_by_dataId_deployment/VerifyStatusOverride</SERVICE-DEPLOYMENT-REF>
        </COM-METHOD-GRANT>
    </ELEMENTS>

- Add all grants to the IAM Module Instantiations under the Machine.

.. code-block:: xml

    <MODULE-INSTANTIATIONS>
        <IAM-MODULE-INSTANTIATION>
            <SHORT-NAME>IamModuleInstantiation_0</SHORT-NAME>
            <GRANT-REFS>
            <GRANT-REF DEST="COM-OFFER-SERVICE-GRANT">/com/grant/ComOfferServiceGrant</GRANT-REF>
            <GRANT-REF DEST="COM-FIND-SERVICE-GRANT">/com/grant/ComFindServiceGrant</GRANT-REF>
            <GRANT-REF DEST="COM-EVENT-GRANT">/com/grant/ComEventGrant</GRANT-REF>
            <GRANT-REF DEST="COM-METHOD-GRANT">/com/grant/ComMethodGrant</GRANT-REF>
            </GRANT-REFS>
            <LOCAL-COM-ACCESS-CONTROL-ENABLED>true</LOCAL-COM-ACCESS-CONTROL-ENABLED>
            <REMOTE-ACCESS-CONTROL-ENABLED>false</REMOTE-ACCESS-CONTROL-ENABLED>
        </IAM-MODULE-INSTANTIATION>
    </MODULE-INSTANTIATIONS>

- Add the IAM Module Instantiation to the SOFTWARE-CLUSTER

.. code-block:: xml

    <SOFTWARE-CLUSTER>
        <MODULE-INSTANTIATION-REFS>
            <MODULE-INSTANTIATION-REF DEST="IAM-MODULE-INSTANTIATION">/Machine_FS1/IamModuleInstantiation_0</MODULE-INSTANTIATION-REF>
        </MODULE-INSTANTIATION-REFS>
    </SOFTWARE-CLUSTER>
