##################################################
PIPC-SA (Standalone) SWS Requirements for Security
##################################################


ACL API Specification
=====================

.. sw_req:: Public addPermissionEntry method
   :id: SWS_PIPC_SA_00060
   :status: verified
   :satisfied_by: SC_PIPC_PSX
   :safety_level: ASIL-B
   :securityrelevant: false

   A User Application shall provide a method which allows to add a new
   permission entry. The following method specification shall be fulfilled:

   .. _tab_parameters_SWS_PIPC_SA_00060:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | addPermissionEntry                                                         |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::psx                                                               |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to add a new permission entry to      |
   |                   | the Access Control List.                                                   |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                       |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | **tag**                                                                    |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **Description**   | The type of the tag. Supported tag types are ACL_USER  |
   |                   |                   | and ACL_GROUP.                                         |
   |                   |                   +--------------------------------------------------------+
   |                   | **Type**          | acl_tag_t                                              |
   |                   |                   +--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **permission**                                                             |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **Description**   | The parameter permission contains the read/write       |
   |                   |                   | permissions according to :need:`SWS_PIPC_SA_00043`.    |
   |                   |                   +--------------------------------------------------------+
   |                   | **Type**          | utils::Permission                                      |
   |                   |                   +--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **id**                                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **Description**   | The user id for which the permissions shall the set.   |
   |                   |                   +--------------------------------------------------------+
   |                   | **Type**          | uid_t                                                  |
   |                   |                   +--------------------------------------------------------+
   |                   |                   | IN                                                     |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **validateId**                                                             |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **Description**   | The parameter validateId contains if a validation      |
   |                   |                   | should be performed on the id. The validation works    |
   |                   |                   | only in case if the parameter contains                 |
   |                   |                   | tag == USER or tag == GROUP.                           |
   |                   |                   +--------------------------------------------------------+
   |                   | **Type**          | bool                                                   |
   |                   |                   +--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk If the create was successful                               |
   |                   +----------------------------------------------------------------------------+
   |                   | ReturnCode according to :need:`SWS_PIPC_SA_00001` otherwise.               |
   +-------------------+----------------------------------------------------------------------------+

   (:need:`SWS_PIPC_SA_00043`, :need:`SWS_PIPC_SA_00001`)

   .. verify:: Adding a new permissions entry is possible
      :id: VC_SWS_PIPC_SA_00060
      
      A User Application creates a PSX Access Control List successfully. Afterwards
      it is possible to add a new permissions entry to the PSX Access Control List.
      Here, it is recommended to test different variations of the parameters.
      See table `tab_parameters_SWS_PIPC_SA_00060`_.


.. sw_req:: Public setFd method
   :id: SWS_PIPC_SA_00061
   :status: verified
   :satisfied_by: SC_PIPC_PSX
   :safety_level: ASIL-B
   :securityrelevant: false

   A User Application shall provide a set method which allows to overwrite 
   the current used file descriptor. The following method specification shall be used:

   .. _tab_parameters_SWS_PIPC_SA_00061:

   +-------------------+----------------------------------------------------------------------------+
   | **Name**          | setFd                                                                      |
   +-------------------+----------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::psx                                                               |
   +-------------------+----------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to overwrite the used file            |
   |                   | descriptor.                                                                |
   +-------------------+----------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                       |
   +-------------------+----------------------------------------------------------------------------+
   | **Parameter**     | fileDescriptor                                                             |
   |                   +-------------------+--------------------------------------------------------+
   |                   | **Description**   | The parameter containing the new file descriptor.      |
   |                   |                   +--------------------------------------------------------+
   |                   | **Type**          | int32_t                                                |
   |                   |                   +--------------------------------------------------------+
   |                   |                   | IN                                                     |
   +-------------------+-------------------+--------------------------------------------------------+
   | **Return Type**   | void                                                                       |
   +-------------------+----------------------------------------------------------------------------+

   .. verify:: Overwriting of used file descriptor is possible
      :id: VC_SWS_PIPC_SA_00061
      
      A User Application creates a PSX Access Control List successfully. Afterwards
      it is possible to overwrite the current used file descriptor.
      See table `tab_parameters_SWS_PIPC_SA_00061`_.


.. sw_req:: Public writePermissionToFile method
   :id: SWS_PIPC_SA_00041
   :status: verified
   :satisfied_by: SC_PIPC_PSX
   :safety_level: ASIL-B
   :securityrelevant: false

   A User Application shall provide a method to write a permission entries to the set file. The following method specification shall be used:

   .. _tab_parameters_SWS_PIPC_SA_00041:

   +-------------------+------------------------------------------------------------------------+
   | **Name**          | writePermissionsToFile                                                 |
   +-------------------+------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::psx                                                           |
   +-------------------+------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to write the permission entries   |
   |                   | to a file.                                                             |
   +-------------------+------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                   |
   +-------------------+------------------------------------------------------------------------+
   | **Return Type**   | ReturnCode::kOk If the create was successful                           |
   |                   +------------------------------------------------------------------------+
   |                   | ReturnCode according to :need:`SWS_PIPC_SA_00001` otherwise.           |
   +-------------------+------------------------------------------------------------------------+

   .. verify:: Writing of the permission entries in file was possible
      :id: VC_SWS_PIPC_SA_00041
      
      A User Application creates a PSX Access Control List successfully. Afterwards
      add new permissions. Then it is possible to write the permission entries to
      a file. See table `tab_parameters_SWS_PIPC_SA_00041`_.


.. sw_req:: Public resetPermissions method
   :id: SWS_PIPC_SA_00042
   :status: verified
   :satisfied_by: SC_PIPC_PSX
   :safety_level: ASIL-B
   :securityrelevant: false

   A User Application shall provide a clearing method which allows to remove all internal
   permission entries. The function shall not reset the ACL of the file the file descriptor is pointing to. 
   To reset the ACL entries of the file, again writePermissionsToFile has to be called (see :need:`SWS_PIPC_SA_00041`). 
   The following method specification shall be used.

   .. _tab_parameters_SWS_PIPC_SA_00042:

   +-------------------+------------------------------------------------------------------------+
   | **Name**          | resetPermissions                                                       |
   +-------------------+------------------------------------------------------------------------+
   | **NameSpace**     | pipc_sa::psx                                                           |
   +-------------------+------------------------------------------------------------------------+
   | **Description**   | This method provides a functionality to remove all permission entries. |
   +-------------------+------------------------------------------------------------------------+
   | **Noexcept**      | true                                                                   |
   +-------------------+------------------------------------------------------------------------+
   | **Return Type**   | void                                                                   |
   +-------------------+------------------------------------------------------------------------+

   (:need:`SWS_PIPC_SA_00001`)

   .. verify:: Writing of the permission entries in file was possible
      :id: VC_SWS_PIPC_SA_00042
      
      A User Application creates a PSX Access Control List successfully. Afterwards
      add new permissions. Then it is possible to remove all permission entries. 
      See table `tab_parameters_SWS_PIPC_SA_00042`_.


.. sw_req:: Access permissions
   :id: SWS_PIPC_SA_00043
   :status: verified
   :satisfied_by: SC_PIPC_PSX
   :safety_level: ASIL-B
   :securityrelevant: false
   
   ACL shall provide different access permissions, as follows:

   .. _tab_parameters_SWS_PIPC_SA_00043:

   +------------------------+-------------------------+
   | **Kind of permission** |     **Description**     |
   +========================+=========================+
   | kNone                  | Do nothing              |
   +------------------------+-------------------------+
   | kRead                  | Read permission         |
   +------------------------+-------------------------+
   | kWrite                 | Write permission        |
   +------------------------+-------------------------+
   | kReadWrite             | Read & Write permission |
   +------------------------+-------------------------+

   .. verify:: The permission are defined
      :id: VC_SWS_PIPC_SA_00043
      
      The permissions are defined according to table `tab_parameters_SWS_PIPC_SA_00043`_.


Handling of Read/Write/Execute Permissions (File Modes)
-------------------------------------------------------

.. sw_req:: The POSIX standard's *mode_t* datatype shall be used
   :id: SWS_PIPC_SA_00048
   :status: verified
   :satisfied_by: SC_PIPC_PSX
   :safety_level: ASIL-B
   :securityrelevant: false

   To express the mode of a file (read/write/execute permissions), the *mode_t* datatype shall be used according to the POSIX standard (:need:`SWS_PIPC_SA_00047`).

   .. verify:: File Mode Permission check
      :id: VC_SWS_PIPC_SA_00048

      Set the File Mode using *mode_t* and check that it's correctly set.


Maintaining Permissions
=======================

.. sw_req:: Definition and maintenance of permissions 
   :id: SWS_PIPC_SA_00019
   :status: verified
   :satisfied_by: SC_PIPC_PSX
   :safety_level: ASIL-B
   :securityrelevant: false

   It shall be possible to define the owner and the access rights of the user/group of a shmem file (:need:`SWS_PIPC_SA_00047`).

   .. verify:: Permission definition is possible
      :id: VC_SWS_PIPC_SA_00019
      
      It is possible to define and maintain access permissions for shmem files.


.. sw_req:: Prevention of implicitly copying permission
   :id: SWS_PIPC_SA_00065
   :status: verified
   :satisfied_by: SC_PIPC_PSX
   :safety_level: ASIL-B
   :securityrelevant: false

   Permissions shall be defined explicitly. It shall not be possible to copy permissions implicitly. Therefore copy constructor and assignment operator shall be deleted.

   .. verify:: Implicit copying not possible
      :id: VC_SWS_PIPC_SA_00065
      
      It is not possible to implicitly copy permissions from an old instance to a new instance. 
