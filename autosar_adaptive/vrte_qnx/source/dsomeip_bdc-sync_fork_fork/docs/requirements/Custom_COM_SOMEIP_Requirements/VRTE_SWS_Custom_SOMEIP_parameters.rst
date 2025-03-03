.. _VRTE_SWS_Custom_SOMEIP_parameters:

################################################
Custom SOMEIP Parameters
################################################

*************************************
Configuring custom SOMEIP parameters
*************************************

Custom parameters are configured as Special Data elements (``Sd``) inside specific Special Data Groups (``Sdg``) inside ``AdminData`` elements attached to specific standard model elements.

For each custom parameter, we specify:
   1. the standard model element where the ``AdminData`` containing the custom parameter has to be present
   2. the path through ``Sdg`` elements, given by their ``gid``, values to the custom parameter ``Sd``
   3. the ``gid`` of the custom parameter ``Sd``
   4. the type of the custom parameter value (e.g. numerical, string)
   5. the acceptable values for the custom parameter (e.g. valid ranges for numerical parameters)
   6. the default value of the parameter, if any, or default related behavior in case of no default value
   7. the unit of the custom parameter value (e.g. seconds, bytes)

For example, specifying a custom parameter for ``method_response_timeout``, which is a ``Machine``-wide parameter entails the following information:

   +----------------------+-----------------------------+
   | **AdminData parent** | ``MachineDesign``           |
   +----------------------+-----------------------------+
   | **Sdg gid path**     | ``DSOMEIP-CONFIG``          |
   +----------------------+-----------------------------+
   | **Sd gid**           | ``method_response_timeout`` |
   +----------------------+-----------------------------+
   | **Type**             | ``uint32_t``                |
   +----------------------+-----------------------------+
   | **Valid values**     | ``1..4294967295``           |
   +----------------------+-----------------------------+
   | **Default value**    | ``1000``                    |
   +----------------------+-----------------------------+
   | **Unit**             | seconds                     |
   +----------------------+-----------------------------+


How to configure Custom parameters using Adaptive Studio
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

Open xAAP Editor and set the value of the custom parameter as below:

   .. image:: images/AdaptiveStudio_AddCustomParameter.png


Configuring the ``method_response_timeout`` parameter in ARXML would result in something like:

.. code-block::

   <MACHINE-DESIGN>
      <SHORTNAME>MA1_DESIGN</SHORTNAME>
      <ADMIN-DATA>
         <SDGS>
            <SDG GID="DSOMEIP-CONFIG">
               <SD GID="method_response_timeout">1000</SD>
               <!-- potentially other configured Sd elements -->
            </SDG>
            <!-- potentially other Sdgs -->
         </SDGS>
      </ADMIN-DATA>
      <!-- other MachineDesign attributes or features -->
   </MACHINE-DESIGN>

**Note:** please see :doc:`detailed documentation about SOME/IP-TP-related parameters <../../user_doc/TP_messages>`, both custom and standard.

***************************************
Custom SOMEIP parameters specification
***************************************

method_response_timeout
-----------------------

.. sw_req:: CUSTOM_PARAM_SOMEIP_00001
   :id: CUSTOM_PARAM_SOMEIP_00001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface

   The software will wait for method response at least up to the computed value of ``method_response_timeout`` in seconds.
   The computed parameter value is: the configured value, if present and valid, otherwise the defined default value.

   .. verify:: Ensure that SOME/IP will wait for method responses up to the method_response_timeout value
      :id: VC_CUSTOM_PARAM_SOMEIP_00001

      SOME/IP will wait as little as possible beyond the computed value.

      If receiving the method response takes longer than the timeout, the method response should be ignored.

.. _table_001_CUSTOM_PARAM_SOMEIP_00001:
   
   +----------------------+-----------------------------+
   | **AdminData parent** | ``MachineDesign``           |
   +----------------------+-----------------------------+
   | **Sdg gid path**     | ``DSOMEIP-CONFIG``          |
   +----------------------+-----------------------------+
   | **Sd gid**           | ``method_response_timeout`` |
   +----------------------+-----------------------------+
   | **Type**             | ``uint32_t``                |
   +----------------------+-----------------------------+
   | **Valid values**     | ``1..4294967295``           |
   +----------------------+-----------------------------+
   | **Default value**    | ``1000``                    |
   +----------------------+-----------------------------+
   | **Unit**             | seconds                     |
   +----------------------+-----------------------------+

socket_polling_timeout_sd
-------------------------

.. sw_req:: CUSTOM_PARAM_SOMEIP_00002
   :id: CUSTOM_PARAM_SOMEIP_00002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface

   The software will wait for SOME/IP SD socket creation at least up to the socket_polling_timeout_sd value (ms).
   The first attempt to create the socket is always made, regardless of configured timeout.
   The computed parameter value is: the configured value, if present and valid, otherwise the defined default value.

   .. verify:: Ensure that the software will wait for SOME/IP SD socket creation up to the socket_polling_timeout_sd value
      :id: VC_CUSTOM_PARAM_SOMEIP_00002

      The software will wait as little as possible beyond the computed value.
      If socket creation takes longer than the timeout, the socket creation will fail.

.. _table_001_CUSTOM_PARAM_SOMEIP_00002:

   +----------------------+--------------------------------------+
   | **AdminData parent** | ``MachineDesign``                    |
   +----------------------+--------------------------------------+
   | **Sdg gid path**     | ``DSOMEIP-CONFIG/socket_polling_sd`` |
   +----------------------+--------------------------------------+
   | **Sd gid**           | ``socket_polling_timeout_sd``        |
   +----------------------+--------------------------------------+
   | **Type**             | ``uint32_t``                         |
   +----------------------+--------------------------------------+
   | **Valid values**     | ``0..4294967295``                    |
   +----------------------+--------------------------------------+
   | **Default value**    | ``0``                                |
   +----------------------+--------------------------------------+
   | **Unit**             | milliseconds                         |
   +----------------------+--------------------------------------+

socket_polling_period_sd
------------------------

.. sw_req:: CUSTOM_PARAM_SOMEIP_00003
   :id: CUSTOM_PARAM_SOMEIP_00003
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface

   The software will retry previously failed SOME/IP SD socket creation after each socket_polling_period_sd (ms) interval up to the timeout.
   The computed parameter value is: the configured value, if present and valid, otherwise the defined default value.

   .. verify:: Ensure that the software will wait for socket_polling_period_sd value between SOME/IP SD socket creation retries
      :id: VC_CUSTOM_PARAM_SOMEIP_00003

      The software will wait as as close as possible to the specified period between SOME/IP SD socket creation retries.

.. _table_001_CUSTOM_PARAM_SOMEIP_00003:

   +----------------------+--------------------------------------+
   | **AdminData parent** | ``MachineDesign``                    |
   +----------------------+--------------------------------------+
   | **Sdg gid path**     | ``DSOMEIP-CONFIG/socket_polling_sd`` |
   +----------------------+--------------------------------------+
   | **Sd gid**           | ``socket_polling_period_sd``         |
   +----------------------+--------------------------------------+
   | **Type**             | ``uint32_t``                         |
   +----------------------+--------------------------------------+
   | **Valid values**     | ``0..4294967295``                    |
   +----------------------+--------------------------------------+
   | **Default value**    | ``100``                              |
   +----------------------+--------------------------------------+
   | **Unit**             | milliseconds                         |
   +----------------------+--------------------------------------+

socket_polling_timeout_aa
-------------------------

.. sw_req:: CUSTOM_PARAM_SOMEIP_00004
   :id: CUSTOM_PARAM_SOMEIP_00004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface

   The software will wait for SOME/IP (non-SD) socket creation at least up to the socket_polling_timeout_aa value (ms).
   The first attempt to create the socket is always made, regardless of configured timeout.
   The computed parameter value is: the configured value, if present and valid, otherwise the defined default value.

   .. verify:: Ensure that the software will wait for SOME/IP socket creation up to the socket_polling_timeout_aa value
      :id: VC_CUSTOM_PARAM_SOMEIP_00004

      The software will wait as little as possible for SOME/IP (non-SD) socket creation beyond the computed value.
      If socket creation takes longer than the timeout, the socket creation will fail.

.. _table_001_CUSTOM_PARAM_SOMEIP_00004:

   +----------------------+--------------------------------------+
   | **AdminData parent** | ``MachineDesign``                    |
   +----------------------+--------------------------------------+
   | **Sdg gid path**     | ``DSOMEIP-CONFIG/socket_polling_aa`` |
   +----------------------+--------------------------------------+
   | **Sd gid**           | ``socket_polling_timeout_aa``        |
   +----------------------+--------------------------------------+
   | **Type**             | ``uint32_t``                         |
   +----------------------+--------------------------------------+
   | **Valid values**     | ``0..4294967295``                    |
   +----------------------+--------------------------------------+
   | **Default value**    | ``0``                                |
   +----------------------+--------------------------------------+
   | **Unit**             | milliseconds                         |
   +----------------------+--------------------------------------+

socket_polling_period_aa
------------------------

.. sw_req:: CUSTOM_PARAM_SOMEIP_00005
   :id: CUSTOM_PARAM_SOMEIP_00005
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_DSOMEIP_SD_LIB, PUB_SOMEIP_Interface

   The software will retry previously failed SOME/IP socket creation after each socket_polling_period_aa (ms) interval up to the timeout.
   The computed parameter value is: the configured value, if present and valid, otherwise the defined default value.

   .. verify:: Ensure that the software will wait for socket_polling_period_aa value between SOME/IP socket creation retries
      :id: VC_CUSTOM_PARAM_SOMEIP_00005

      The software will wait as as close as possible to the specified period between SOME/IP socket creation retries.

.. _table_001_CUSTOM_PARAM_SOMEIP_00005:

   +----------------------+--------------------------------------+
   | **AdminData parent** | ``MachineDesign``                    |
   +----------------------+--------------------------------------+
   | **Sdg gid path**     | ``DSOMEIP-CONFIG/socket_polling_aa`` |
   +----------------------+--------------------------------------+
   | **Sd gid**           | ``socket_polling_period_aa``         |
   +----------------------+--------------------------------------+
   | **Type**             | ``uint32_t``                         |
   +----------------------+--------------------------------------+
   | **Valid values**     | ``0..4294967295``                    |
   +----------------------+--------------------------------------+
   | **Default value**    | ``100``                              |
   +----------------------+--------------------------------------+
   | **Unit**             | milliseconds                         |
   +----------------------+--------------------------------------+
