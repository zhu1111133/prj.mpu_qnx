################
UpdateAndInstall
################

.. sw_comp:: SW component UpdateAndInstall
   :id: SC_PER_UPDATE_INSTALL
   :status: accepted

   The `update_and_install` Software Component provides support to `Persistency` component for performing update and
   install related activities.
   It updates the persistent data for `Persistency` component via its provided interfaces and also create,restore and remove backup as required
   by `Persistency` component.

   .. uml:: component_diagram.puml

   **Detailed Design**: :doc:`detailed_design`


*****************
Design  Decisions
*****************

.. .. des_dec:: Create UpdateAndInstall component
..    :id: DD_CREATE_SC_PER_UPDATE_INSTALL
..    :status: accepted
..    :relates_to: SC_PER_UPDATE_INSTALL

..    TODO!

.. des_dec:: Create Backup before update
   :id: DD_UPDATE_INSTALL_CREATE_BACKUP
   :status: accepted
   :relates_to: SC_PER_UPDATE_INSTALL

   | Adaptive application can update the Persistency by calling **ara::per::OpenFileStorage**, **ara::per::OpenKeyValueStorage** or **ara::per::UpdatePersistency**.
   | Backup is created during an update if SoftwareCluster.version in manifest is greater than the stored version(version stored by PersistencyStorageInfo).
   | Current storages on disk will be copied under defined backup dir path(**/opt/vrte/FC_Deployment_name/var/backup/appName**).
   | backed up storages' info will be stored in a **backups.csv** file located in (**/opt/vrte/FC_Deployment_name/var/backup/appName/backups.csv**)

   | Backup shall be created for the storages or Ports given in updated manifest.
   | If there exists a port which is removed from updated manifest, no Backup shall be created for such ports,
   | during restore operation if such ports reoccur it would be reinstalled with its initial contents.
   | It is done so because even if backup of such port is stored it will not be restored as during the update
   | PersistencyStorageInfo will not store info such port which are not present in new or updated manifest
   | and during restore phase persistency will compare every port with the port stored in PersistencyStorageInfo
   | and if a port doesn't exists it performs installation on it.

   +--------------------------------------+----------------------------------------+--------------+----------------+
   |PersistencyDeployment.version manifest|    PersistencyDeployment.version stored|     Status   |    Action      |
   +======================================+========================================+==============+================+
   |   1.0.0-0                            |          1.0.0-0                       |    equal     |  remove Backup |
   +--------------------------------------+----------------------------------------+--------------+----------------+
   |   1.0.1-0                            |          1.0.0-0                       |    higher    | create Backup  |
   +--------------------------------------+----------------------------------------+--------------+----------------+
   |   1.0.0-0                            |          1.0.1-0                       |    lower     | restore Backup |
   +--------------------------------------+----------------------------------------+--------------+----------------+

   .. uml::

      title Backup Folder Structure

      package Backup as "/opt/vrte/FC_Deployment_name/var/backup"{
         card application{
         [backups.csv]
         [Storage]
         }
      }

   .. uml::

      title Create Backup

      participant Persistency
      participant "UpdateAndInstall" as UI #99FF99
      database Backup #f5e642

      Persistency -> UI: createBackup()
      UI -> Backup: create a backups.csv file
      UI -> Backup: store backup Info to backups.csv file
      UI -> Backup: copy stored storages to backup


.. des_dec:: Restore Backup in update.
   :id: DD_UPDATE_INSTALL_RESTORE_BACKUP
   :status: accepted
   :relates_to: SC_PER_UPDATE_INSTALL

   | Adaptive application can update the Persistency by calling **ara::per::OpenFileStorage**, **ara::per::OpenKeyValueStorage** or **ara::per::UpdatePersistency**.
   | A backup created during update can be restored for following cases
   |   - update to higher version fails
   |   - SoftwareCluster.version in manifest is lower than stored version and equal to version stored in backup

   .. uml::

      participant Persistency
      participant "UpdateAndInstall" as UI #99FF99
      database Backup #f5e642

      Persistency -> UI: restoreBackup()
      UI -> Backup: check if backup exists
      UI -> Backup: restore the backup


.. des_dec:: Remove Backup.
   :id: DD_UPDATE_INSTALL_REMOVE_BACKUP
   :status: accepted
   :relates_to: SC_PER_UPDATE_INSTALL

   Persistency will remove the backup if in second call of **ara::per::OpenFileStorage** or **ara::per::OpenKeyValueStorage** the
   SoftwareCluster.version in manifest is equal to stored version.

   .. uml::

      participant Persistency
      participant "UpdateAndInstall" as UI #99FF99
      database Backup #f5e642

      Persistency -> UI: removeBackup()
      UI -> Backup: check if backup exists
      UI -> Backup: remove the backup

.. des_dec:: Create backup info file.
   :id: DD_UPDATE_INSTALL_CREATE_BACKUPINFO_FILE
   :status: accepted
   :relates_to: SC_PER_UPDATE_INSTALL

   Persitency shall store backup storage related info in separate file located at (**/opt/vrte/str-aap-ara-per/var/appName/backups.csv**).
   The file(backups.csv) shall store below information:

      - SoftwareCluster.version
      - Port Name
      - uri(storage path as given in manifest)
      - backup path of the storage

   The file shall contain above details for each storage whose backup is created in a csv format.
   e.g.(**"1.0.0-0,File_R_Port,/opt/vrte/str-aap-ara-per/var/backup/appName/FS,/opt/vrte/share/demo/str-aap-ara-per/updateAndInstall/FS"**)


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
