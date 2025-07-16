ExM_cwd_QT
=================================================

.. test_spec:: ExM_cwd_QT
   :id: TS_QT_EXM_CWD
   :status: accepted
   :tests: SWS_EM_EXT_182552

    **Test Case Design**

    There shall be at least three Processes which shall be installed in various directories. The expected working directory of these applications shall be the one they were respectively installed in. This is the folder structure in which the applications shall be installed in:

        ExM_cwd_QT/
        ├── libExMConfig.so
        ├── root_app
        ├── root_app_absoluteCWDpath
        ├── sub_dir_integration_test
        ├── subfolder_1
        │   ├── subfolder_1_app
        │   └── subsubfolder_2
        │       └── subsubfolder_2_app
        └── test_info.txt


   **Test Steps**

        1. Start each Process via execution manager. nside each application, the expected current working directory is defined and checked against the actual current working directory (using the POSIX call getcwd()).

        **Expected Result:**

            * The expected current working directory is equal to the actual current working directory.

        