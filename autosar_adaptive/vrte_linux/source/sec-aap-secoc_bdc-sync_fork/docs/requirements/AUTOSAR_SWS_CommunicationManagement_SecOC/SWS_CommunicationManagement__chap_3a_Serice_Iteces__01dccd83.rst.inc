Service Iterfaces
=================

.. sw_req:: SWS_CM_11280
   :id: SWS_CM_11280_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_SECOC,SC_SECOC
   
   +---------------+----------------------------------------------+
   | **Name**      | VerificationStatus\ _`VerificationStatus`    |
   +---------------+----------------------------------------------+
   | **NameSpace** | ara::com::secoc                              |
   +---------------+----------------------------------------------+

   
   +------------+---------------------------------+
   | **Events** | VerificationStatus              |
   +------------+---------------------------------+
   | **Type**   | ``VerificationStatusContainer`` |
   +------------+---------------------------------+

   
   (`RS_SEC_04001`_, `RS_SEC_04002`_, `RS_SEC_04003`_, `RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11280
      
      Verify by review whether VerificationStatus event of type VerificationStatusContainer exists
   
.. sw_req:: SWS_CM_11282
   :id: SWS_CM_11282_impl
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: PUB_SECOC,SC_SECOC
   
   +---------------+----------------------------------------------------------------------------------------+
   | **Name**      | VerificationStatusConfigurationByDataId\ _`VerificationStatusConfigurationByDataId`    |
   +---------------+----------------------------------------------------------------------------------------+
   | **NameSpace** | ara::com::secoc                                                                        |
   +---------------+----------------------------------------------------------------------------------------+

   
   +-------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Method**        | VerifyStatusOverride\ _`VerificationStatusConfigurationByDataId.VerifyStatusOverride`                                                  |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Description**   | This service method provides the ability to force specific behavior of SecOc: accept or drop a message with or without                 |
   |                   | performing the verification of authenticator or independent of the authenticator verification result, and to force a                   |
   |                   | specific result for VerificationStatusResult allowing additional fault handling in the application.                                    |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **FireAndForget** | false                                                                                                                                  |
   +-------------------+----------------------------------------------------------------------------------------------------------------------------------------+
   | **Parameter**     | dataID\ _`VerificationStatusConfigurationByDataId.VerifyStatusOverride.dataID`                                                         |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Description** | Data ID for which the override operation shall happen                                                                |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Type**        | ``uint16_t``                                                                                                         |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Variation**   |                                                                                                                      |
   |                   |                 | .. code-block::                                                                                                      |
   |                   |                 |                                                                                                                      |
   |                   |                 |                                                                                                                      |
   |                   |                 |                                                                                                                      |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Direction**   | IN                                                                                                                   |
   +-------------------+-----------------+----------------------------------------------------------------------------------------------------------------------+
   | **Parameter**     | overrideStatus\ _`VerificationStatusConfigurationByDataId.VerifyStatusOverride.overrideStatus`                                         |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Description** | The override status enum that defines whether verification is executed and whether the message is passed on, and for |
   |                   |                 | how long the override is active                                                                                      |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Type**        | ``OverrideStatus``                                                                                                   |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Variation**   |                                                                                                                      |
   |                   |                 | .. code-block::                                                                                                      |
   |                   |                 |                                                                                                                      |
   |                   |                 |                                                                                                                      |
   |                   |                 |                                                                                                                      |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Direction**   | IN                                                                                                                   |
   +-------------------+-----------------+----------------------------------------------------------------------------------------------------------------------+
   | **Parameter**     | numberOfMessagesToOverride\ _`VerificationStatusConfigurationByDataId.VerifyStatusOverride.numberOfMessagesToOverride`                 |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Description** | Number of sequential VerifyStatus to override when using a specific counter for authentication verification. This is |
   |                   |                 | only considered when OverrideStatus is equal to kSecOcOverrideDropUntilLimit, kSecOcOverrideSkipUntilLimit or        |
   |                   |                 | kSecOcOverridePassUntilLimit.                                                                                        |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Type**        | ``uint8_t``                                                                                                          |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Variation**   |                                                                                                                      |
   |                   |                 | .. code-block::                                                                                                      |
   |                   |                 |                                                                                                                      |
   |                   |                 |                                                                                                                      |
   |                   |                 |                                                                                                                      |
   +                   +-----------------+----------------------------------------------------------------------------------------------------------------------+
   |                   | **Direction**   | IN                                                                                                                   |
   +-------------------+-----------------+----------------------------------------------------------------------------------------------------------------------+

   
   (`RS_SEC_04001`_, `RS_SEC_04002`_, `RS_SEC_04003`_, `RS_SEC_04004`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CM_11282
      
      Verify whether VerifyStatusOverride exists which takes dataID as a parameter

    .. note:
      COM  implements the service interface.
      SecOC implements an API and Logic which the service interface will provide. 
   