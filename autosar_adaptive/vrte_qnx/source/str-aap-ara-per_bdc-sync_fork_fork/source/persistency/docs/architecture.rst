###########
Persistency
###########

.. sw_comp:: SW component Persistency
   :id: SC_PER_PERSISTENCY
   :status: accepted
   
   Contains the implementation for all public interfaces that are not part of KVS or FS and the init/deinit functionality
   
   The ``persistency`` software component was created to allow for both types of storages (FS and KVS) to use the same
   mechanisms for storage level management functionality (modifier operations, getting basic information, lock handling,
   config loading and initialisation/installation of storages) so that the same code can be used for both types of storages.

   **Detailed Design**: :doc:`detailed_design`
   
*****************
Design  Decisions
*****************

.. des_dec:: Use a 3 level class hierarchy for persistency storages
   :id: DD_3_LEVEL_CLASSH_PERSISTENCY_STORAGES
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

   A 3 level class hierarchy shall be used for persistency storages : the top level abstract class is a general
   persistency storage interface class containing methods with signatures that are independent of the storage type.
   The second level consists of 2 interface classes, one for file storages and one for key/value storages, these
   contain methods with signatures that are depending on the storage type.
   The third level consists of 2 classes, one for file storages and one for key/value storages, these contain the
   storage type specific implementations of the methods declared in the aforementioned 3 interface classes, plus the
   declarations and definitions of other storage type specific methods and members.


.. des_dec:: Use the factory pattern for creating file and key/value storages
   :id: DD_PERSISTENCY_FACTORY
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

   The factory pattern shall be used to create file and key/value storages. As described in the design decision
   DD_CONSTRUCTION_SUCCESS_CHECK, storage construction will stop if there is any error during the process. The
   factory methods shall check this and return a valid storage pointer only if construction was successful, and
   doing this without throwing exceptions. The usage of factory methods also increase readability of the code.
   Factory methods shall be declared in the storage specific interface classes and shall be implemented in the
   derived classes / mocked classes in case of testing.


.. des_dec:: Use a singleton container for all the file and key/value storages
   :id: DD_SINGLETON_CONTAINER
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

   One singleton container class shall be used for storing all the file and key/value storages. This way all the
   storages are stored in one place in an organized way instead of being stored independently. This makes it possible
   to provide a set of functions to manage the collection : add / remove storage, various options for search, etc.


.. des_dec:: Support lookup of storages using name, specifier, and configuration, to prevent having to do costly
             conversions to a single one of these types in the cases where only the other types are readily available
   :id: DD_3_DIFFERENT_GET_FUNCTIONS
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

   Storages shall be able to be looked up in the container class by 3 parameters : configuration, port name and
   instance specifier. This approach makes storage lookup more flexible, if the user has one of these 3 attributes
   of a storage, lookup can be done directly without being necessary to fetch additional information about the storage
   (for example if the lookup wouldn't not be possible based upon specifier, then the users would have to manually search
   all the storages to find one that has the same specifier, which would be a lot of work.) 3 different types of Get
   functions shall be provided for both file and key/value storages.


.. des_dec:: Use a Result type private member and a getter function in PersistencyFileStorage and PersistencyKvsStorage
             classes to check the successfulness of the storage construction
   :id: DD_CONSTRUCTION_SUCCESS_CHECK
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

   An ara::core::Result<void> type private member shall be used in PersistencyFileStorage and PersistencyKvsStorage
   classes for storing an error code occured during the execution of the constructor. A getter function shall be
   implemented so that it can give information about the successfulness of the storage construction. Using this
   function the caller can get confirmation about the success or failure of the storage construction.


.. des_dec:: Use locks on storages to ensure that no concurrent transactions are running on the same storage
   :id: DD_STORAGE_LOCKS
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

   It is necessary to be ensured that most operations are performed with the storage locked to block concurrent access
   for file and data integrity. In order to achieve this, locks shall be defined and used in file and key/value storages.
   Storages shall be able to acquire / release locks. At the beginning of an operation which requires locking the
   storage shall be locked, and at the end of the operation the acquired lock shall be released. Until a storage is
   locked, no other lock shall be enabled to be acquired.


.. des_dec:: Backup handling before update
   :id: DD_PERSISTENCY_BACKUP_HANDLING
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

   When an update happens, Persistency determines the action for backup handling based on the version in the updated
   manifest, and the version stored by the ``persistency::PersistencyStorageInfo`` class. The PersistencyStorageInfo
   class will not retain information about ports that are absent from the new or updated manifest.

   The actual creation of the backup is deferred to the ``update_and_install`` component by calling its functions.

   The actions taken for each comparison scenario is as follows:
   - Compared versions are equal

     - The persistency component shall call ``update_and_install::UpdateStrategyStorage::removeBackup()``

   - Manifest version is higher than the stored version

     - The persistency component shall call ``update_and_install::UpdateStrategyStorage::createBackup()``

   - Manifest version is lower than the stored version

     - The persistency component shall call ``update_and_install::UpdateStrategyStorage::restoreBackup()``

   - Port is removed in the manifest, but there is a stored version for the same port

     - No backup created

     - During the restoration process, if these previously omitted ports reappear, they will be reinstalled with their
       original contents.

     - The ``persistency`` component does not need to explicitly deal with this scenario, because the caller should 
       only construct an object for ``persistency::PersistencyContainer`` if it has been configured in the manifest.

   - There is no stored version, but there's a new port in the manifest

     - Storage is installed

   Examples of backup handling actions to be taken with different version combinations:
   +---------------------+----------------+----------+-------------------+
   | Version in manifest | Stored version | Status   | Action            |
   +=====================+================+==========+===================+
   | 1.0.0-0             | 1.0.0-0        | equal    | remove backup     |
   +---------------------+----------------+----------+-------------------+
   | 1.0.1-0             | 1.0.0-0        | higher   | create backup     |
   +---------------------+----------------+----------+-------------------+
   | 1.0.0-0             | 1.0.1-0        | lower    | restore backup    |
   +---------------------+----------------+----------+-------------------+
   | none                | 1.0.0-0        | removed  | no backup created |
   +---------------------+----------------+----------+-------------------+
   | 1.0.0-0             | none           | new      | install storage   |
   +---------------------+----------------+----------+-------------------+


.. des_dec:: Restore backup when update to higher version fails
   :id: DD_RESTORE_BACKUP_WHEN_UPDATE_FAILS
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

   If an update to a higher version fails, the persistency component shall restore from a stored backup by calling
   ``update_and_install::UpdateStrategyStorage::restoreBackup()``.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_PERSISTENCY" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_PERSISTENCY" in tests
   :style: table
   :columns: id;status
   
