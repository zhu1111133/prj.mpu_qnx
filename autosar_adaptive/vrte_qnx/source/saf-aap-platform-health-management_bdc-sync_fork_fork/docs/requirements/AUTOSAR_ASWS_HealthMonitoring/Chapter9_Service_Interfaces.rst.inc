******************
Service Interfaces
******************


Type definitions
================

.. sw_req:: HealthIndicator type definition
   :id: ASWS_HM_00511
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Name**         | HealthIndicator                                                                                                 |
   +------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Kind**         | STRUCTURE                                                                                                       |
   +------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Subelements**  | HealthIndicatorID uint8_t                                                                                       |
   |                  |                                                                                                                 |
   |                  | Timestamp uint32_t (optional)                                                                                   |
   |                  |                                                                                                                 |
   |                  | Performance int16_t (optional)                                                                                  |
   |                  |                                                                                                                 |
   |                  | Reliability int16_t (optional)                                                                                  |
   |                  |                                                                                                                 |
   |                  | SubsystemState enum [uint8_t] (optional)                                                                        |
   +------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Derived from** | -                                                                                                               |
   +------------------+-----------------------------------------------------------------------------------------------------------------+
   | **Description**  | Health Indicator provides an evaluation metric of current system performance with regard to safety requirements |
   +------------------+-----------------------------------------------------------------------------------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify HealthIndicator type definition
      :id: VC_ASWS_HM_00511
      
      - Verify the type by using every parameter in test code
   
.. sw_req:: HealthInfo type definition
   :id: ASWS_HM_00515
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +------------------+----------------------------------------------------------------------------+
   | **Name**         | HealthInfo                                                                 |
   +------------------+----------------------------------------------------------------------------+
   | **Kind**         | STRUCTURE                                                                  |
   +------------------+----------------------------------------------------------------------------+
   | **Subelements**  | GlobalSupervisionInfoVector (optional)                                     |
   |                  |                                                                            |
   |                  | HealthChannelInfoVector (optional)                                         |
   |                  |                                                                            |
   |                  | FunctionGroupInfoVector (optional)                                         |
   |                  |                                                                            |
   |                  | LocalSupervisionInfoVector (optional)                                      |
   |                  |                                                                            |
   |                  | BswMModeName string (optional)                                             |
   +------------------+----------------------------------------------------------------------------+
   | **Derived from** | -                                                                          |
   +------------------+----------------------------------------------------------------------------+
   | **Description**  | Structure containing different Health Information pairs [Shortname+Value]. |
   +------------------+----------------------------------------------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify healthInfo type definition
      :id: VC_ASWS_HM_00515
      
      - Verify the type by using every parameter in test code
   
.. sw_req:: GlobalSupervisionInfo type definition
   :id: ASWS_HM_00516
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +------------------+-------------------------------------------------------------+
   | **Name**         | GlobalSupervisionInfo                                       |
   +------------------+-------------------------------------------------------------+
   | **Kind**         | STRUCTURE                                                   |
   +------------------+-------------------------------------------------------------+
   | **Subelements**  | Name string                                                 |
   |                  |                                                             |
   |                  | Status enum[uint8_t]                                        |
   +------------------+-------------------------------------------------------------+
   | **Derived from** | -                                                           |
   +------------------+-------------------------------------------------------------+
   | **Description**  | Structure containing Global Supervision Status information. |
   +------------------+-------------------------------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify GlobalSupervisionInfo type definition
      :id: VC_ASWS_HM_00516
      
      - Verify the type by using every parameter in test code
   
.. sw_req:: GlobalSupervisionInfoVector type definition
   :id: ASWS_HM_00517
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +------------------+-------------------------------------------------+
   | **Name**         | GlobalSupervisionInfoVector                     |
   +------------------+-------------------------------------------------+
   | **Kind**         | VECTOR                                          |
   +------------------+-------------------------------------------------+
   | **Subelements**  | GlobalSupervisionInfo                           |
   +------------------+-------------------------------------------------+
   | **Derived from** | -                                               |
   +------------------+-------------------------------------------------+
   | **Description**  | A list of Global Supervision Status Information |
   +------------------+-------------------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify GlobalSupervisionInfoVector type definition
      :id: VC_ASWS_HM_00517
       
      - Verify the type by using every parameter in test code
   
.. sw_req:: FunctionGroupInfo type definition 
   :id: ASWS_HM_00518
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +------------------+----------------------------------------------+
   | **Name**         | FunctionGroupInfo                            |
   +------------------+----------------------------------------------+
   | **Kind**         | STRUCTURE                                    |
   +------------------+----------------------------------------------+
   | **Subelements**  | Name string                                  |
   |                  |                                              |
   |                  | State string                                 |
   +------------------+----------------------------------------------+
   | **Derived from** | -                                            |
   +------------------+----------------------------------------------+
   | **Description**  | Structure containing a Function Group State. |
   +------------------+----------------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify FunctionGroupInfo type definition 
      :id: VC_ASWS_HM_00518
      
      - Verify the type by using every parameter in test code
   
.. sw_req:: FunctionGroupInfoVector type definition 
   :id: ASWS_HM_00519
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +------------------+--------------------------------------------+
   | **Name**         | FunctionGroupInfoVector                    |
   +------------------+--------------------------------------------+
   | **Kind**         | VECTOR                                     |
   +------------------+--------------------------------------------+
   | **Subelements**  | FunctionGroupInfo                          |
   +------------------+--------------------------------------------+
   | **Derived from** | -                                          |
   +------------------+--------------------------------------------+
   | **Description**  | A list of Function Group State Information |
   +------------------+--------------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify FunctionGroupInfoVector type definition 
      :id: VC_ASWS_HM_00519
      
      - Verify the type by using every parameter in test code
   
.. sw_req:: HealthChannelInfo type definition 
   :id: ASWS_HM_00520
   :status: rejected
   :reject_reason: HealthChannel is obsoleted in all PHM spec's
   
   +------------------+-------------------------------------------------------------+
   | **Name**         | HealthChannelInfo                                           |
   +------------------+-------------------------------------------------------------+
   | **Kind**         | STRUCTURE                                                   |
   +------------------+-------------------------------------------------------------+
   | **Subelements**  | Name string                                                 |
   |                  |                                                             |
   |                  | Status string                                               |
   +------------------+-------------------------------------------------------------+
   | **Derived from** | -                                                           |
   +------------------+-------------------------------------------------------------+
   | **Description**  | A structure containing a Health Channel Status information. |
   +------------------+-------------------------------------------------------------+

   
   (`RS_HM_09303`_)

   
.. sw_req:: HealthChannelInfoVector type definition
   :id: ASWS_HM_00521
   :status: rejected
   :reject_reason: HealthChannel is obsoleted in all PHM spec's
   
   +------------------+----------------------------------------------+
   | **Name**         | HealthChannelInfoVector                      |
   +------------------+----------------------------------------------+
   | **Kind**         | VECTOR                                       |
   +------------------+----------------------------------------------+
   | **Subelements**  | HealthChannelInfo                            |
   +------------------+----------------------------------------------+
   | **Derived from** | -                                            |
   +------------------+----------------------------------------------+
   | **Description**  | A list of Health Channel Status information. |
   +------------------+----------------------------------------------+

   
   (`RS_HM_09303`_)

   
.. sw_req:: LocalSupervisionInfo type definition
   :id: ASWS_HM_00522
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +------------------+-------------------------------------------------+
   | **Name**         | LocalSupervisionInfo                            |
   +------------------+-------------------------------------------------+
   | **Kind**         | STRUCTURE                                       |
   +------------------+-------------------------------------------------+
   | **Subelements**  | Name string                                     |
   |                  |                                                 |
   |                  | Status enum[uint8_t]                            |
   +------------------+-------------------------------------------------+
   | **Derived from** | -                                               |
   +------------------+-------------------------------------------------+
   | **Description**  | Structure containing a Local Supervision Status |
   +------------------+-------------------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify LocalSupervisionInfo type definition 
      :id: VC_ASWS_HM_00522
      
      - Verify the type by using every parameter in test code
   
.. sw_req:: LocalSupervisionInfoVector type definition
   :id: ASWS_HM_00523
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +------------------+------------------------------------------------+
   | **Name**         | LocalSupervisionInfoVector                     |
   +------------------+------------------------------------------------+
   | **Kind**         | VECTOR                                         |
   +------------------+------------------------------------------------+
   | **Subelements**  | LocalSupervisionInfo                           |
   +------------------+------------------------------------------------+
   | **Derived from** | -                                              |
   +------------------+------------------------------------------------+
   | **Description**  | A list of Local Supervision Status Information |
   +------------------+------------------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify LocalSupervisionInfoVector type definition
      :id: VC_ASWS_HM_00523
      
      - Verify the type by using it in test code
   
Note: Following Health Information are supported in Adaptive Platform:

- GlobalSupervisionInfo
- HealthChannelInfo
- FunctionGroupInfo

Following Health Information are supported in Classic Platform:

- GlobalSupervisionInfo
- LocalSupervisionInfo
- BswMModeName


Provided Service Interfaces
===========================


HealthIndicator
---------------

`HealthIndicatorInterface`_ Port

.. sw_req:: HealthIndicatorInterface Interface definition
   :id: ASWS_HM_00510
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +-----------------+-----------------------------------------------------+
   | **Name**        | HealthIndicatorInterface                            |
   +-----------------+--------------+-----------+--------------------------+
   | **Kind**        | ProvidedPort | Interface | HealthIndicatorInterface |
   +-----------------+--------------+-----------+--------------------------+
   | **Description** | Report HealthIndicator                              |
   +-----------------+-----------------------------------------------------+
   | **Variation**   |                                                     |
   +-----------------+-----------------------------------------------------+

   
   (`RS_HM_09300`_, `RS_HM_09303`_)
   
   .. verify:: Verify HealthIndicatorInterface Interface definition
      :id: VC_ASWS_HM_00510
      
      - Verify the interface by using it in test code.
   
Service Interface

.. sw_req:: HealthIndicator Interface definition
   :id: ASWS_HM_00512
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +-----------------+--------------------------------------+
   | **Name**        | HealthIndicator                      |
   +-----------------+--------------------------------------+
   | **Events**      | HealthIndicatorEvent                 |
   +-----------------+--------------------------------------+
   | **Description** | The reported Health Indicator.       |
   +-----------------+--------------------------------------+
   | **Type**        | HealthIndicator                      |
   +-----------------+--------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify HealthIndicator Interface definition
      :id: VC_ASWS_HM_00512
      
      - Verify the interface by using it in test code.
   

HealthInfo
----------

_`HealthInfoInterface` Port

.. sw_req:: HealthInfoInterface Interface definition
   :id: ASWS_HM_00513
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +-----------------+------------------------------------------------+
   | **Name**        | HealthInfoInterface                            |
   +-----------------+--------------+-----------+---------------------+
   | **Kind**        | ProvidedPort | Interface | HealthInfoInterface |
   +-----------------+--------------+-----------+---------------------+
   | **Description** | Report HealthInfo                              |
   +-----------------+------------------------------------------------+
   | **Variation**   |                                                |
   +-----------------+------------------------------------------------+

   
   (`RS_HM_09301`_, `RS_HM_09303`_)
   
   .. verify:: Verify HealthInfoInterface Interface definition
      :id: VC_ASWS_HM_00513
      
      - Verify the interface by using it in test code.
   
Service Interface

.. sw_req:: HealthInfo Interface definition
   :id: ASWS_HM_00514
   :status: in clarification
   :safety_level: ASIL-B
   :securityrelevant: False
   
   +-----------------+---------------------------------------+
   | **Name**        | HealthInfo                            |
   +-----------------+---------------------------------------+
   | **Events**      | HealthInfoEvent                       |
   +-----------------+---------------------------------------+
   | **Description** | The reported Health Information       |
   +-----------------+---------------------------------------+
   | **Type**        | HealthInfo                            |
   +-----------------+---------------------------------------+

   
   (`RS_HM_09303`_)
   
   .. verify:: Verify HealthInfo Interface definition
      :id: VC_ASWS_HM_00514
      
      - Verify the interface by using it in test code.
   
