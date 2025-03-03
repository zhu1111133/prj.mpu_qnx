..
   @copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
   @copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Remove own Thread implementation
   :id: DD_dia_coreplugin_doip_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_doip

   Due to the decision this plugin no longer needs to be able to build as a standalone library,
   we will use the Thread implementation of µCore itself.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Using same size for request and response message buffer.
   :id: DD_dia_coreplugin_doip_02
   :status: accepted
   :relates_to: SC_dia_coreplugin_doip

   To keep the configuration simpler, we decided to use the same configuration value for
   request and response message buffer size.
   Additionally, we can keep the size of MetaInfo added to each message object smaller.
   We use same value stored within "MaximumMessageLength" for request and response message
   buffer size.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

.. des_dec:: Store the static VIN and a factory method name, which determines a dynamic VIN, in the configuration file. Use the default VIN, if nothing is configured.
   :id: DD_dia_coreplugin_doip_03
   :status: accepted
   :relates_to: SC_dia_coreplugin_doip

   As all other configuration values, also the static VIN is stored in the configuration file.
   Additionally, under key "DynamicVinFactoryMethodName", the name of a function which can be used to determine
   the dynamic VIN is stored in the configuration file. If this configuration entry exists, the function is
   registered in the factory method repository of the ukernel.
   This flexible approach is based on the design decision :need:`DD_dia_ukernel_03`.
   Please find a discussion of advantages and disadvantages there.

   The function implementation of dynamicVinFactoryMethodName is out of scope of the diagnostics core.
   If both values (static VIN and factory method name) are missing, a default VIN value will be used.
   If the AUTOSAR configuration entry representsVIN is true, the factory method which is configured under "DynamicVinFactoryMethodName"
   is expected to provide a valid dynamic VIN or a default VIN, if it ran into an internal error.
   If the factory method cannot be found in the factory method repository (because it has not been registered)
   or if an error occurred (e.g. because the factory method had been deleted or overwritten with another signature), the static VIN is used.

.. des_dec:: For each configured tester reserve an own socket and use the number of configured testers as Max concurrent TCP_DATA sockets in the DoIP entity status response.
   :id: DD_dia_coreplugin_doip_04
   :status: accepted
   :relates_to: SC_dia_coreplugin_doip

   To simplify the handling of sockets and connections, we do not use an extra configuration parameter like MaxTcpConnections
   to explicitly specify the number of concurrent TCP data sockets. Such a configuration parameter
   is only needed for classic AUTOSAR where micro controllers are not capable of supporting a larger number of sockets.
   In adaptive AUTOSAR with micro processors however, we are able to support a large number of sockets, such that this configuration
   parameter is not needed.
   Instead, the maximum number of sockets is set to the number of configured testers. This simplifies the handling of sockets and
   connections, because we do not need to apply alive checks over all registered sockets when the limit of sockets is reached,
   because for each tester there will be a socket available.

   Considered alternatives
   -----------------------

      Use an extra configuration parameter like MaxTcpConnections to configure the maximum number of concurrent TCP data sockets.
      This would mean that we might run out of free sockets, if there are more testers than configured sockets. This would mean that we had to support
      alive checks over all sockets as defined by DoIP-094 in ISO 13400:2. This would require a complex state machine handling, because we had to
      observe which alive checks are already performed and which are still missing. Also in case of a second new tester, we again had to apply
      an alive check which might interfere with the previous alive check. This is complex, prone to errors and inefficient. Since it is not
      really needed for adaptive AUTOSAR, this alternative was rejected.

.. des_dec:: Priority Access at DoIP stack
   :id: DD_dia_coreplugin_doip_05
   :status: accepted
   :relates_to: SC_dia_coreplugin_doip

   Priority Access Control is enabled at DoIP layer itself for wave 3 project. DoIP in general 
   accepts n number socket connection and creates connections for them, priority is handled
   further for each conversation by UDS Engine which is implemented as per 'Priroitization' of Diagnostic Autosar spec.
   Priority control at DoIP layer will enable only one connection at a time, new connection will be handled as per their priorities.