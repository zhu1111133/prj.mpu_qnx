..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Public Interfaces
-----------------

.. pub_if:: dia::ecureset::EcuResetManager
   :id: PUB_dia_ecureset_EcuResetManager
   :status: accepted
   :realized_by: SC_dia_coreplugin_ecureset

   The :cpp:class:`dia::ecureset::EcuResetManager` Manager will handle Reset Strategies.

.. pub_if:: dia::ecureset::EcuResetStrategy
   :id: PUB_dia_ecureset_EcuResetStrategy
   :status: accepted
   :realized_by: SC_dia_coreplugin_ecureset

   The :cpp:class:`dia::ecureset::EcuResetStrategy` ECU Reset Strategy Interfaces.

.. pub_if:: dia::ecureset::EcuResetStrategyImmediate
   :id: PUB_dia_ecureset_EcuResetStrategyImmediate
   :status: accepted
   :realized_by: SC_dia_coreplugin_ecureset

   The :cpp:class:`dia::ecureset::EcuResetStrategyImmediate` ECU Reset Strategy Immediate Interfaces.

.. pub_if:: dia::ecureset::ServiceHandlerGenericECUReset
   :id: PUB_dia_ecureset_ServiceHandlerGenericECUReset
   :status: accepted
   :realized_by: SC_dia_coreplugin_ecureset

   The :cpp:class:`dia::ecureset::ServiceHandlerGenericECUReset` Generic service handler to reset the ECU.
