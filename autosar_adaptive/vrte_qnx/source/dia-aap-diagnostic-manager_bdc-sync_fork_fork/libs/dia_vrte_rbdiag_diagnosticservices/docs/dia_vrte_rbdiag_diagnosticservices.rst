..
   @copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrte_rbdiag_diagnosticservices
==================================

.. sw_comp:: dia_vrte_rbdiag_diagnosticservices
   :id: SC_dia_vrte_rbdiag_diagnosticservices
   :status: accepted

Design Decisions
----------------

.. des_dec:: dia_vrte_rbdiag_diagnosticservices provides general UDS service interface
   :id: DD_dia_vrte_rbdiag_diagnosticservices_01
   :status: accepted
   :relates_to: SC_dia_vrte_rbdiag_diagnosticservices

   The component :need:`SC_dia_vrte_rbdiag_diagnosticservices` handles the forwarding of UDS services that need to be handled by the application software to the responsible application process.
   This component encapsulates IPC mechanism for middleware and uses ``ara::com ServiceHandlerProxy`` to forward the service request to the service application.

   ``ServiceHandlerProxy`` class acting as service proxy and is used for language binding. This acts as local facade for ``AraComUdsServiceHandlerWrapper`` to propogate the service request to remote implementation i.e. ``AraUdsServiceHandler`` which acts as service skeleton to connect to service application using subclass.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

Detailed Design dia_vrte_rbdiag_diagnosticservices
--------------------------------------------------

.. toctree::
   :maxdepth: 2

   DataIdentifierProxy
   DataElementProxy
