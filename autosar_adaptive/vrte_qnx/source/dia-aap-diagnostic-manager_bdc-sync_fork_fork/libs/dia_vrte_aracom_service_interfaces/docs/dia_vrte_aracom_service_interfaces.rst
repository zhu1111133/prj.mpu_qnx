..
   @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrte_aracom_service_interfaces
==================================

.. sw_comp:: dia_vrte_aracom_service_interfaces
   :id: SC_dia_vrte_aracom_service_interfaces
   :status: accepted

   The component dia_vrte_aracom_service_interfaces collects the ara::com interfaces.

Design Decisions
----------------

.. des_dec:: dia_vrte_aracom_service_interfaces provides ara::com interfaces
   :id: DD_dia_vrte_aracom_service_interfaces_01
   :status: accepted
   :relates_to: SC_dia_vrte_aracom_service_interfaces

   The component :need:`SC_dia_vrte_aracom_service_interfaces` provides ``ara::com`` interfaces which are used by ``rb-dm``.
   The ara::com interfaces are aggregated into a common component instead of putting them to the individual plugins in order to reduce the memory footprint and have a separate tracking about the resources consumed by the ``ara::com`` interfaces and the linkage to the ``ara::com`` static library.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.
