ExM_uid_gid_QT
=================================================

.. test_spec:: ExM_uid_gid_QT
   :id: TS_QT_EXM_UID_GID
   :status: accepted
   :tests: SWS_EM_EXT_175211, SWS_EM_EXT_184463

    This test shall check that the user ID and group ID for an application are set correctly by the Execution Manager

    **Test Case Design**

    The test shall use two applications for which the Execution Manager shall set the user/group ID:

        * by name:

    The user and group names shall be passed as arguments to the application instance Using the POSIX interfaces “getpwnam()” / “getgrnam()” inside the application, the respective user/group ID related to the user/group name shall be checked against the actual UID/GID of the application

        * by UID/GID values directly​

    Inside the application, the UID/GID values shall be read by using the POSIX interfaces “getuid()” / “getgid()” These values shall be identical to the ones used in the ExM configuration The values used by the application and the ExMConfig shall be taken from a common header file:

        * APPLICATION_UID
        * APPLICATION_GID

   **Test Steps**

        1. The application shall use the POSIX command “getpwnam()” to get the user data structure containing the UID for the user name

        **Expected Result:**

        The user data structure shall not be a null pointer

        2. The application shall use the POSIX command “getgrnam()” to get the group data structure containing the GID for the group name

        **Expected Result:**

        The group data structure shall not be a null pointer

        3. The application shall use the POSIX command “getuid()” to get the actual uid of the application

        **Expected Result:**

        The actual UID is equal to the UID inside the user data structure

        4. The application shall use the POSIX command “getgid()” to get the actual uid of the application

        **Expected Result:**

        The actual GID is equal to the GID inside the group data structure

        5. The application shall use the POSIX command “getuid()” to get the actual uid of the application

        **Expected Result:**

        The actual UID is equal to the value of APPLICATION_UID defined in the common header file

        6. The application shall use the POSIX command “getgid()” to get the actual uid of the application

        **Expected Result:**

        The actual GID is equal to the value of APPLICATION_GID defined in the common header file

