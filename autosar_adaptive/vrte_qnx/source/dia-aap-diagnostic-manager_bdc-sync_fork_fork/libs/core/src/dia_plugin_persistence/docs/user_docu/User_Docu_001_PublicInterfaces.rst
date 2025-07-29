..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Public Interfaces
-----------------


.. pub_if:: dia::persistence::IPersistenceModule
   :id: PUB_dia_persistence_IPersistenceModule
   :status: accepted
   :realized_by: SC_dia_plugin_persistence

   The :cpp:class:`dia::persistence::IPersistenceModule` is the interface for persistence modules.

.. pub_if:: dia::persistence::IPersistentObject
   :id: PUB_dia_persistence_IPersistentObject
   :status: accepted
   :realized_by: SC_dia_plugin_persistence

   The :cpp:class:`dia::persistence::IPersistentObject` is the interface to get a class into a persistent object.

.. pub_if:: dia::persistence::PersistenceManager
   :id: PUB_dia_persistence_PersistenceManager
   :status: accepted
   :realized_by: SC_dia_plugin_persistence

   The :cpp:class:`dia::persistence::PersistenceManager` is the singleton to handle all persistence tasks.

.. pub_if:: dia::persistence::PersistenceModuleFile
   :id: PUB_dia_persistence_PersistenceModuleFile
   :status: accepted
   :realized_by: SC_dia_plugin_persistence

   The :cpp:class:`dia::persistence::PersistenceModuleFile` is the interface to interact with files.
