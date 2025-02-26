..
   (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Feature Toggles
===============

For this plugin we have several feature toggles defined. The default value for all the toggles is false if
they are not activated via cmake build command or configuration file.

.. list-table:: Feature Toggle Variables
   :widths: 10 45 40
   :header-rows: 1

   * - MAPNAME
     - KEY
     - Description
   * - DEFINES
     - :code:`DEFINE_FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE`
     - Name of the Ethernet interface as string.
   * - DEFINES
     - :code:`DEFINE_FEATURE_STATIC_TARGETSA_TO_ROUTING_ACTIVATION_TARGET`
     - If not defined we will use the new more flexible way of configuration tree.
   * - DEFINES
     - :code:`DEFINE_FEATURE_DOIP_AUTO_START`
     - Should the DoIP stack start automatically or shall the DoIP stack be initialized on a external trigger.
