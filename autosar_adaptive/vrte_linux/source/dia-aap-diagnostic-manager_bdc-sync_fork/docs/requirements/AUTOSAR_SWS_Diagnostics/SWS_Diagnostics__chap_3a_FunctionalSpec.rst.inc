************************
Functional specification
************************

The functionality of `DM`_ is split into two layers: the UDS Transport Layer and the Application Layer. On the UDS
Transport Layer, `DM`_ handles connections to `Diagnostic Client`_ via standardized or user defined UDS Transport
Protocols, see section `UDS Transport Layer`_ for details. The subcomponent of `DM`_ implementing a particular
Transport Protocol is called a `Transport Protocol Handler`_.

On the Application Layer, `DM`_ implements the two main building blocks of diagnostics: `Diagnostic Event Management`_
and `Diagnostic Communication Management`_, both according to `UDS`_ ISO 14229-1\ `DOC_ISO_2d_14229_2d_1_2d_2013`_. On
AUTOSAR adaptive platform the Application Layer can be split into multiple `SoftwareCluster`_, each with its own
diagnostic address. Accordingly, `DM`_ instantiates for each `SoftwareCluster`_ a Diagnostic Server that implements
diagnostics with scope given by this `SoftwareCluster`_, see section :ref:`Diagnostic Server<sec_3a_DiagnosticServer>`.

The link between the UDS Transport Layer and the Application Layer is implemented by the `Transport Protocol Manager`_
( see `ssec_3a_UdsTransportProtocolMgrClass`_.), which dispatches UDS messages in both directions: UDS requests from
Diagnostic Clients are forwarded to the respective responsible `Diagnostic Server instance`_, and UDS responses created
by `Diagnostic Server instance`_ are dispatched towards the respective `Transport Protocol Handler`_ (
see `ssec_3a_UdsTransportProtocolHandlerClass`_.) that handles the connection to the `Diagnostic Client`_.

A broad subcomponent view on `DM`_ is given as follows:

.. _`Component view on Diagnostic Management`:

.. figure:: img/dm_component_view.png
   
   Component view on Diagnostic Management
   

.. include:: SWS_Diagnostics__sec_3a__20_FunctionalClusterLifeCycle.rst.inc


.. include:: SWS_Diagnostics__sec_3a_Startup.rst.inc


.. include:: SWS_Diagnostics__sec_3a_Shutdown.rst.inc


.. include:: SWS_Diagnostics__sec_3a_TransportLayer.rst.inc


.. include:: SWS_Diagnostics__sec_3a_DiagnosticServer.rst.inc

