..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Public Interfaces
-----------------

.. pub_if:: dia::doip::CommChannelDoIP
    :id: PUB_dia_doip_CommChannelDoIP
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`dia::doip::CommChannelDoIP` DoIP Channel interfaces.

.. pub_if:: dia::doip::dia_DoIPThread
    :id: PUB_dia_doip_dia_DoIPThread
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`dia::doip::dia_DoIPThread` DoIP Thread Class interfaces

.. pub_if:: dia::doip::DoIPServer
    :id: PUB_dia_doip_DoIPServer
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`dia::doip::DoIPServer` DoIP Server Class interfaces

.. pub_if:: dia::doip::DoIPChannelFactory
    :id: PUB_dia_doip_DoIPChannelFactory
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`dia::doip::DoIPChannelFactory` Factory to create DoIP-channel on request form DoIP-stack

.. pub_if:: dia::doip::DoIP
    :id: PUB_dia_doip_DoIP
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`dia::doip::DoIP` DoIP Class interfaces

.. pub_if:: DoIP_Channel
    :id: PUB_DoIP_Channel
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`DoIP_Channel` Communication pipe between a DoIP tester entity and one node in the sub-network.

.. pub_if:: DoIP_Connection
    :id: PUB_DoIP_Connection
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`DoIP_Connection` Manages the connection of the host and the DoIP tester.

.. pub_if:: DoIP_Factory
    :id: PUB_DoIP_Factory
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`DoIP_Factory` Factory base-class to create various doip-objects.

.. pub_if:: DoIP_Protocol
    :id: PUB_DoIP_Protocol
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`DoIP_Protocol` Protocol handler which implements the UDP part of DoIP and handles TCP connection requests.

.. pub_if:: DoIP_Server
    :id: PUB_DoIP_Server
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`DoIP_Server` DoIP_Server is a specific channel that routes to API applications.

.. pub_if:: DoIP_Socket
    :id: PUB_DoIP_Socket
    :status: accepted
    :realized_by: SC_dia_coreplugin_doip

    The :cpp:class:`DoIP_Socket` Socket-implementation for DoIP.
