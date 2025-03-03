..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

Plugin Configuration
====================

To adjust this plugin to your needs, a configuration tree managed by the Configuration Manager class has to be used.

Therefore :code:`ConfigurationItems` (tree based configuration structure) have to be added to
the :code:`ConfigurationManager` which is provided and maintained by :code:`uKernel`.

This Section clarifies which parameters are supported by this plugin during setup step.

High-Level Configuration Tree
-----------------------------

Here you can see a high-level view of the configuration tree used by this plugin.

The identifier **name** used in normal tip brackets (`<name>`) **must** be used within the configuration.

The identifier **name** used in special tip brackets (`<!name!>`) can be freely selected.

The structure of the configuration tree used for communication channel configuration looks like:

.. code-block:: none
   :caption: configuration tree structure

   ROOT_Config
   +-- TPLayer
   +-- CommChannels
      +-- <ConcreteChannel> (e.g. "CommChannelDoIP")
      +-- TransportProtocol (string attribute, e.g. "DoIP")
      +-- InstanceIdentifier (string attribute, e.g. "COMMCHANNEL_UDS_ENGINE")

The instance identifier identifies the client to be connected to the communication channel. The instance identifier
can be defined within the project factory or can be retrieved from a configuration file (e.g. DEXT file used for 
Adaptive AUTOSAR diagnostic applications. A unique instance identifier is assigned to every engine instance during 
construction phase. The engine instances will use this identifier to query for their associated communication channel
in order to establish the connection.

As attributes string values are used to avoid referencing concrete data types. If required a hash value is generated
for a given string to retrieve an unique number that can be used for comparisons instead of string comparisons.

A sample code section for setting up the configuration tree is given below. This code can be part of the project factory
or can be located in the parser which is parsing a project specific configuration file.

.. code-block:: none
   :caption: example of setting up a configuration tree

   std::string const configName{ "ROOT_Config" };
   std::unique_ptr<ukernel::Configuration> config{ std::make_unique<ukernel::Configuration>( configName ) };

   // configuration for the transport layer
   std::unique_ptr<ukernel::ConfigurationItem> configItem_RootTPLayer{ std::make_unique<ukernel::ConfigurationItem>( "TPLayer" ) };
   if ( nullptr != configItem_RootTPLayer )
   {
      // we assume that a transport layer encompasses multiple communication channels like DoIP, INC between uC and uP, ...
      std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannels{ std::make_unique<ukernel::ConfigurationItem>( "CommChannels" ) };
      if ( nullptr != configItem_CommChannels )
      {
         std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannelDoIP{ std::make_unique<ukernel::ConfigurationItem>( "CommChannelDoIP" ) };
         if ( nullptr != configItem_CommChannelDoIP )
         {
            configItem_CommChannelDoIP->setAttributeByID( "TransportProtocol", std::string("DoIP") );
            configItem_CommChannelDoIP->setAttributeByID( "InstanceIdentifier", std::string("COMMCHANNEL_UDS_ENGINE") );
            configItem_CommChannels->addChild(configItem_CommChannelDoIP);
         }
         else
         {
            DIA_TR_WRN("Unable to create configItem \"CommChannelDoIP\"");
         }
         configItem_RootTPLayer->addChild(configItem_CommChannels);
      }
      else
      {
         DIA_TR_WRN("Unable to create configItem \"CommChannels\"");
      }
      config->addConfigItem( configItem_RootTPLayer );
   }
   else
   {
      DIA_TR_WRN("Unable to create configItem \"TPLayer\"");
   }


Detailed Configuration Tree Nodes
---------------------------------

TPLayer
~~~~~~~

Root node which contains the configuraton for all available communication channels (e.g. UDS via DoIP, UDS via ISO-TP, etc.)

CommChannels
~~~~~~~~~~~~

Container node which contains all available communication channel configuration items. 

<ConcreteCommChannel> (PlaceHolder)
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Configuration item used to configure one commication channel setup. The configuration item must provide the string attributes
"TransportProtocol" (name of the transport protocol implemented by the communication channel, e.g. "DoIP") and "InstanceIdentifier"
(unique name of an engine instance identifier)

