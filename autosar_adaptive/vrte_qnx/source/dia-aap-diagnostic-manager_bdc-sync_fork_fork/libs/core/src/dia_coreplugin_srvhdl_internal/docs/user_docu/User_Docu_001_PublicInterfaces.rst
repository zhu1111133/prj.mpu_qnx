..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Public Interfaces
-----------------

.. pub_if:: dia::srvhdl_internal::ServiceHandlerInternalSetTraceContext
   :id: PUB_dia_srvhdl_internal_ServiceHandlerInternalSetTraceContext
   :status: deprecated
   :realized_by: SC_dia_coreplugin_srvhdl_internal

   The :cpp:class:`dia::srvhdl_internal::ServiceHandlerInternalSetTraceContext` is deprecated and mapped to the new type
   :cpp:class:`dia::srvhdl_internal::ServiceHandlerInternalLogAndTrace` to ensure backward compatibility.

.. pub_if:: dia::srvhdl_internal::ServiceHandlerInternalLogAndTrace
   :id: PUB_dia_srvhdl_internal_ServiceHandlerInternalLogAndTrace
   :status: accepted
   :realized_by: SC_dia_coreplugin_srvhdl_internal

   The :cpp:class:`dia::srvhdl_internal::ServiceHandlerInternalLogAndTrace` A generic internal service handler to adjust
   the trace settings of the application.

.. pub_if:: dia::srvhdl_internal::ServiceHandlerInternalUtilities
   :id: PUB_dia_srvhdl_internal_ServiceHandlerInternalUtilities
   :status: accepted
   :realized_by: SC_dia_coreplugin_srvhdl_internal

   The :cpp:class:`dia::srvhdl_internal::ServiceHandlerInternalUtilities` A generic service handler to address the internal
   diagnostic Request to engineering utilities.
