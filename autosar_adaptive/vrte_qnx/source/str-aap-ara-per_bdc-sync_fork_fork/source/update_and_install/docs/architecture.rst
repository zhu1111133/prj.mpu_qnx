################
UpdateAndInstall
################

.. sw_comp:: SW component UpdateAndInstall
   :id: SC_PER_UPDATE_INSTALL
   :status: accepted

   The `update_and_install` Software Component provides support to `Persistency` component for performing update and
   install related activities. It updates the persistent data for `Persistency` component via its provided interfaces
   and also create,restore and remove backup as required by `Persistency` component.

   .. uml:: component_diagram.puml

   **Detailed Design**: :doc:`detailed_design`


*****************
Design  Decisions
*****************

.. des_dec:: Use a 3 level class hierarchy for update strategies
   :id: DD_3_LEVEL_CLASSH_UPDATE_STRATEGY
   :status: accepted
   :relates_to: SC_PER_UPDATE_INSTALL

   A 3 level class hierarchy shall be used for update strategies : the top level abstract class is a general update
   strategy interface class containing methods with signatures that are independent of the storage type.
   The second level is also a storage type independent class containing the implementations of the methods declared in the
   aforementioned abstract interface class, plus private methods.
   The third level consists of 2 classes, one for file storages and one for key/value storages, these contain declarations
   and definitions of other storage type specific methods and members.


.. des_dec:: Create backup
   :id: DD_UPDATE_INSTALL_CREATE_BACKUP
   :status: accepted
   :relates_to: SC_PER_UPDATE_INSTALL

   When calling ``createBackup()``, the current storage on disk will be copied under a defined backup directory path
   (**<STORAGE_URI>/backup**). The backed up storages' info will be stored in a **backups.csv** file located in
   (**<CENTRAL_STORAGE_URI>/<APP_NAME>/backups.csv**).

   .. uml::

      title Create Backup

      participant Caller
      participant "UpdateAndInstall" as UI #99FF99
      database Backup #f5e642

      Caller -> UI: createBackup()
      UI -> Backup: create a backups.csv file
      UI -> Backup: store backup info to backups.csv file
      UI -> Backup: copy stored storages to backup


.. des_dec:: Restore backup
   :id: DD_UPDATE_INSTALL_RESTORE_BACKUP
   :status: accepted
   :relates_to: SC_PER_UPDATE_INSTALL

   When calling ``restoreBackup()``, if a backup exists, the storage is restored by overwriting the current storage data with
   the data from the backup directory.

   .. uml::

      participant Caller
      participant "UpdateAndInstall" as UI #99FF99
      database Backup #f5e642

      Caller -> UI: restoreBackup()
      UI -> Backup: check if backup exists
      UI -> Backup: restore the backup


.. des_dec:: Remove backup
   :id: DD_UPDATE_INSTALL_REMOVE_BACKUP
   :status: accepted
   :relates_to: SC_PER_UPDATE_INSTALL

   When calling ``removeBackup()``, if the backup exists, the backup directory is removed from disk.

   .. uml::

      participant Caller
      participant "UpdateAndInstall" as UI #99FF99
      database Backup #f5e642

      Caller -> UI: removeBackup()
      UI -> Backup: check if backup exists
      UI -> Backup: remove the backup


.. des_dec:: Create backup info file
   :id: DD_UPDATE_INSTALL_CREATE_BACKUPINFO_FILE
   :status: accepted
   :relates_to: SC_PER_UPDATE_INSTALL

   The update and install component shall store backup storage related info in separate file located at
   (**<CENTRAL_STORAGE_URI>/<APP_NAME>/backups.csv**). The file shall store below information:

      - instance specifier
      - storage version
      - uri(storage path as given in manifest)

   The file shall contain above details for each storage whose backup is created in a csv format.
   e.g. (**"FileStorage1,1.0.0-0,/opt/vrte/FileStorage1"**).

   The file shall also calculate and store a CRC value for each line in order to ensure validity. This value can then
   be used to verify the data when reading from the file.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_UPDATE_INSTALL" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_UPDATE_INSTALL" in tests
   :style: table
   :columns: id;status
