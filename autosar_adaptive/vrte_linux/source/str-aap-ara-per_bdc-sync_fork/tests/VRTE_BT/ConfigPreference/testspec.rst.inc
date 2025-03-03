.. test_spec:: ConfigPreference
   :id: TS_BINARY_CFG_PREFERENCE
   :tags: needs_rework
   :status: accepted
   :tests: SWS_PER_00251, SWS_PER_00267, SWS_PER_00378, SWS_PER_00379, SWS_PER_00380


   **Test Design**

      This test checks if the data from deployment data takes precedence over the data from application design.

      The following usage scenarios have been identified and will be tested:

         - Scenario 1: Only application design available -> use application design
         - Scenario 2: Application design and deployment data available -> use deployment data
         - Scenario 3: Update strategy in application design and deployment data available -> use the one defined in deployment data
         - Scenario 4: Update strategy in single key/file and KVS/FS available -> use the one defined for key/file

      All Scenarios have to be tested for KVS (KeyValueStorage and Key-Value-Pairs) and FS (FileStorage and Files).
      This is done in two test scenarios: one for KVS and one for FS to keep the manifest overhead small.

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Config preference for KVS

         #. Preparation

            **Description**

               Create manifest with following content:

               Base path for location: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``

               SoftwareCluster.version = 1.0.0-0

               +---------------------------------+-------------------------------------------+
               |                                 | AppDesign                                 |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS          | Key  | Location  | UpdateStrategy | UpdateStrategy | Initial |
               |              |      |           | (Storage)      | (Key)          | content |
               +==============+======+===========+================+================+=========+
               | KVS_R_Port1  | Key1 | KVS1      | KEEP_EXISTING  | OVERWRITE      |  1      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port1  | Key2 | KVS1      | KEEP_EXISTING  | OVERWRITE      |  2      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port1  | Key3 | KVS1      | KEEP_EXISTING  | OVERWRITE      |  3      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port1  | Key4 | KVS1      | KEEP_EXISTING  | OVERWRITE      |  4      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port2  | Key1 | KVS2      | KEEP_EXISTING  | OVERWRITE      |  5      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port2  | Key2 | KVS2      | KEEP_EXISTING  | OVERWRITE      |  6      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port2  | Key3 | KVS2      | KEEP_EXISTING  | OVERWRITE      |  7      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port2  | Key4 | KVS2      | KEEP_EXISTING  | OVERWRITE      |  8      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port3  | Key1 | KVS3      | KEEP_EXISTING  | OVERWRITE      |  9      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port3  | Key2 | KVS3      | KEEP_EXISTING  | OVERWRITE      | 10      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port3  | Key3 | KVS3      | KEEP_EXISTING  | OVERWRITE      | 11      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port3  | Key4 | KVS3      | KEEP_EXISTING  | OVERWRITE      | 12      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port4  | Key1 | KVS4      | KEEP_EXISTING  | OVERWRITE      | 13      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port4  | Key2 | KVS4      | KEEP_EXISTING  | OVERWRITE      | 14      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port4  | Key3 | KVS4      | KEEP_EXISTING  | OVERWRITE      | 15      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port4  | Key4 | KVS4      | KEEP_EXISTING  | OVERWRITE      | 16      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port5  | Key1 | KVS5      | KEEP_EXISTING  | OVERWRITE      | 17      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port5  | Key2 | KVS5      | KEEP_EXISTING  | OVERWRITE      | 18      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port5  | Key3 | KVS5      | KEEP_EXISTING  | OVERWRITE      | 19      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port5  | Key4 | KVS5      | KEEP_EXISTING  | OVERWRITE      | 20      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port6  | Key1 | KVS6      | KEEP_EXISTING  | OVERWRITE      | 21      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port6  | Key2 | KVS6      | KEEP_EXISTING  | OVERWRITE      | 22      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port6  | Key3 | KVS6      | KEEP_EXISTING  | OVERWRITE      | 23      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port6  | Key4 | KVS6      | KEEP_EXISTING  | OVERWRITE      | 24      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port7  | Key1 | KVS7      | KEEP_EXISTING  | OVERWRITE      | 25      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port8  | Key1 | KVS8      | KEEP_EXISTING  | OVERWRITE      | 26      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port9  | Key1 | KVS9      | KEEP_EXISTING  | OVERWRITE      | 27      |
               +--------------+------+-----------+----------------+----------------+---------+
               | KVS_R_Port10 | Key1 | KVS10     | KEEP_EXISTING  | OVERWRITE      | 28      |
               +--------------+------+-----------+----------------+----------------+---------+

            **Expected Result**

               Manifest exists


         #. Set Executable version

            **Description**

               Set Executable.version to 1.0.0-0

            **Expected Result**

               \-


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/update-install``

            **Expected Result**

               No data is stored for the application


         #. Open KVS_R_Port1

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port1")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS1/master``:

                  - Key: ``Key1`` Value: ``1``
                  - Key: ``Key2`` Value: ``2``
                  - Key: ``Key3`` Value: ``3``
                  - Key: ``Key4`` Value: ``4``


         #. Open KVS_R_Port2

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port2")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS2/master``:
               -
                  - Key: ``Key1`` Value: ``5``
                  - Key: ``Key2`` Value: ``6``
                  - Key: ``Key3`` Value: ``7``
                  - Key: ``Key4`` Value: ``8``


         #. Open KVS_R_Port3

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port3")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS3/master``:

                  - Key: ``Key1`` Value: ``9``
                  - Key: ``Key2`` Value: ``10``
                  - Key: ``Key3`` Value: ``11``
                  - Key: ``Key4`` Value: ``12``


         #. Open KVS_R_Port4

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port4")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS4/master``:

                  - Key: ``Key1`` Value: ``13``
                  - Key: ``Key2`` Value: ``14``
                  - Key: ``Key3`` Value: ``15``
                  - Key: ``Key4`` Value: ``16``


         #. Open KVS_R_Port5

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port5")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS5/master``:

                  - Key: ``Key1`` Value: ``17``
                  - Key: ``Key2`` Value: ``18``
                  - Key: ``Key3`` Value: ``19``
                  - Key: ``Key4`` Value: ``20``


         #. Open KVS_R_Port6

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port6")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS6/master``:

                  - Key: ``Key1`` Value: ``21``
                  - Key: ``Key2`` Value: ``22``
                  - Key: ``Key3`` Value: ``23``
                  - Key: ``Key4`` Value: ``24``


         #. Open KVS_R_Port7

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port7")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS7/master``:

                  - Key: ``Key1`` Value: ``25``


         #. Open KVS_R_Port8

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port8")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS8/master``:

                  - Key: ``Key1`` Value: ``26``


         #. Open KVS_R_Port9

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port9")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS10/master``:

                  - Key: ``Key1`` Value: ``27``


         #. Open KVS_R_Port10

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port10")``

            **Expected Result**

               Initial data for all KVS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS10/master``:

                  - Key: ``Key1`` Value: ``28``


         #. Close application

            **Description**

               Close the application.

            **Expected Result**

               Application ended


         #. Update the manifest

            **Description**

               Create manifest with following content and replace the first with it

               Base path for location: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``

               SoftwareCluster.version = 1.0.1-0

               +---------------------------------+-------------------------------------------+-------------------------------------------+
               |                                 | AppDesign                                 | Deployment Data                           |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS          | Key  | Location  | UpdateStrategy | UpdateStrategy | Initial | UpdateStrategy | UpdateStrategy | Initial |
               |              |      |           | (Storage)      | (Key)          | content | (Storage)      | (Key)          | content |
               +==============+======+===========+================+================+=========+================+================+=========+
               | KVS_R_Port1  | Key1 | KVS1      | DELETE         | DELETE         | 101     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port1  | Key2 | KVS1      | DELETE         | KEEP_EXISTING  | 102     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port1  | Key3 | KVS1      | DELETE         | OVERWRITE      | 103     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port1  | Key4 | KVS1      | DELETE         | n/a            | 104     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port2  | Key1 | KVS2      | KEEP_EXISTING  | DELETE         | 105     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port2  | Key2 | KVS2      | KEEP_EXISTING  | KEEP_EXISTING  | 106     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port2  | Key3 | KVS2      | KEEP_EXISTING  | OVERWRITE      | 107     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port2  | Key4 | KVS2      | KEEP_EXISTING  | n/a            | 108     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port3  | Key1 | KVS3      | n/a            | DELETE         | 109     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port3  | Key2 | KVS3      | n/a            | KEEP_EXISTING  | 110     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port3  | Key3 | KVS3      | n/a            | OVERWRITE      | 111     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port3  | Key4 | KVS3      | n/a            | n/a            | 112     | n/a            | n/a            | n/a     |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port4  | Key1 | KVS4      | n/a            | n/a            | n/a     | DELETE         | DELETE         | 1013    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port4  | Key2 | KVS4      | n/a            | n/a            | n/a     | DELETE         | KEEP_EXISTING  | 1014    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port4  | Key3 | KVS4      | n/a            | n/a            | n/a     | DELETE         | OVERWRITE      | 1015    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port4  | Key4 | KVS4      | n/a            | n/a            | n/a     | DELETE         | n/a            | 1016    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port5  | Key1 | KVS5      | n/a            | n/a            | n/a     | KEEP_EXISTING  | DELETE         | 1017    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port5  | Key2 | KVS5      | n/a            | n/a            | n/a     | KEEP_EXISTING  | KEEP_EXISTING  | 1018    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port5  | Key3 | KVS5      | n/a            | n/a            | n/a     | KEEP_EXISTING  | OVERWRITE      | 1019    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port5  | Key4 | KVS5      | n/a            | n/a            | n/a     | KEEP_EXISTING  | n/a            | 1020    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port6  | Key1 | KVS6      | n/a            | n/a            | n/a     | n/a            | DELETE         | 1021    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port6  | Key2 | KVS6      | n/a            | n/a            | n/a     | n/a            | KEEP_EXISTING  | 1022    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port6  | Key3 | KVS6      | n/a            | n/a            | n/a     | n/a            | OVERWRITE      | 1023    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port6  | Key4 | KVS6      | n/a            | n/a            | n/a     | n/a            | n/a            | 1024    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port7  | Key1 | KVS7      | KEEP_EXISTING  | n/a            | 125     | KEEP_EXISTING  | n/a            | 1025    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port8  | Key1 | KVS8      | KEEP_EXISTING  | n/a            | 126     | DELETE         | n/a            | 1026    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port9  | Key1 | KVS9      | KEEP_EXISTING  | n/a            | 127     | n/a            | n/a            | 1027    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+
               | KVS_R_Port10 | Key1 | KVS10     | KEEP_EXISTING  | DELETE         | 128     | DELETE         | OVERWRITE      | 1028    |
               +--------------+------+-----------+----------------+----------------+---------+----------------+----------------+---------+

            **Expected Result**

               New Manifest exists


         #. Update Executable version

            **Description**

               Set Executable.version to 1.0.1-0

            **Expected Result**

               \-


         #. Trigger update routine

            **Description**

               Call ``UpdatePersistency()``

            **Expected Result**

               The data for all KVS in the manifest was updated.


         #. Open KVS_R_Port1

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port1")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS1/master``:

                  - Key: ``Key2`` Value: ``2``
                  - Key: ``Key3`` Value: ``103``


         #. Open KVS_R_Port2

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port2")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS2/master``:

                  - Key: ``Key2`` Value: ``6``
                  - Key: ``Key3`` Value: ``107``
                  - Key: ``Key4`` Value: ``8``


         #. Open KVS_R_Port3

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port3")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS3/master``:

                  - Key: ``Key2`` Value: ``10``
                  - Key: ``Key3`` Value: ``111``
                  - Key: ``Key4`` Value: ``12``

               .. note::
                  ``Key4`` configuration is a corner case and the behaviour is not defined in the Autosar documentation.

                  The Current behaviour is that the content before ``UpdatePersistency()`` call is retained.


         #. Open KVS_R_Port4

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port4")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS4/master``:

                  - Key: ``Key2`` Value: ``14``
                  - Key: ``Key3`` Value: ``1015``


         #. Open KVS_R_Port5

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port5")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS5/master``:

                  - Key: ``Key2`` Value: ``18``
                  - Key: ``Key3`` Value: ``1019``
                  - Key: ``Key4`` Value: ``20``


         #. Open KVS_R_Port6

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port6")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS6/master``:

                  - Key: ``Key2`` Value: ``22``
                  - Key: ``Key3`` Value: ``1023``
                  - Key: ``Key4`` Value: ``24``

               .. note::
                  ``Key4`` configuration is a corner case and the behaviour is not defined in the Autosar documentation.

                  The Current behaviour is that the content before ``UpdatePersistency()`` call is retained.

         #. Open KVS_R_Port7

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port7")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS7/master``:

                  - Key: ``Key1`` Value: ``25``


         #. Open KVS_R_Port8

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port8")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS8/master``:

                  - No keys are present


         #. Open KVS_R_Port9

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port9")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS10/master``:

                  - Key: ``Key1`` Value: ``27``


         #. Open KVS_R_Port10

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port10")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``KVS10/master``:

                 - Key: ``Key1`` Value: ``1028``


      - Config preference for FS

         #. Preparation

            **Description**

               Create manifest with following content:

               Base path for initial content: ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/``

               Base path for location: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``

               SoftwareCluster.version = 1.0.0-0

               +--------------------------------+-------------------------------------------+
               |                                | AppDesign                                 |
               +-------------+-------+----------+----------------+----------------+---------+
               | FileStorage | File  | Location | UpdateStrategy | UpdateStrategy | Initial |
               |             |       |          | (Storage)      | (File)         | content |
               +=============+=======+==========+================+================+=========+
               | FS_R_Port1  | File1 | fs1      | KEEP_EXISTING  | OVERWRITE      | file1   |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port1  | File2 | fs1      | KEEP_EXISTING  | OVERWRITE      | file2   |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port1  | File3 | fs1      | KEEP_EXISTING  | OVERWRITE      | file3   |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port1  | File4 | fs1      | KEEP_EXISTING  | OVERWRITE      | file4   |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port2  | File1 | fs2      | KEEP_EXISTING  | OVERWRITE      | file5   |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port2  | File2 | fs2      | KEEP_EXISTING  | OVERWRITE      | file6   |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port2  | File3 | fs2      | KEEP_EXISTING  | OVERWRITE      | file7   |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port2  | File4 | fs2      | KEEP_EXISTING  | OVERWRITE      | file8   |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port3  | File1 | fs3      | KEEP_EXISTING  | OVERWRITE      | file9   |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port3  | File2 | fs3      | KEEP_EXISTING  | OVERWRITE      | file10  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port3  | File3 | fs3      | KEEP_EXISTING  | OVERWRITE      | file11  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port3  | File4 | fs3      | KEEP_EXISTING  | OVERWRITE      | file12  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port4  | File1 | fs4      | KEEP_EXISTING  | OVERWRITE      | file13  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port4  | File2 | fs4      | KEEP_EXISTING  | OVERWRITE      | file14  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port4  | File3 | fs4      | KEEP_EXISTING  | OVERWRITE      | file15  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port4  | File4 | fs4      | KEEP_EXISTING  | OVERWRITE      | file16  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port5  | File1 | fs5      | KEEP_EXISTING  | OVERWRITE      | file17  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port5  | File2 | fs5      | KEEP_EXISTING  | OVERWRITE      | file18  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port5  | File3 | fs5      | KEEP_EXISTING  | OVERWRITE      | file19  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port5  | File4 | fs5      | KEEP_EXISTING  | OVERWRITE      | file20  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port6  | File1 | fs6      | KEEP_EXISTING  | OVERWRITE      | file21  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port6  | File2 | fs6      | KEEP_EXISTING  | OVERWRITE      | file22  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port6  | File3 | fs6      | KEEP_EXISTING  | OVERWRITE      | file23  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port6  | File4 | fs6      | KEEP_EXISTING  | OVERWRITE      | file24  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port7  | File1 | fs7      | KEEP_EXISTING  | OVERWRITE      | file25  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port8  | File1 | fs8      | KEEP_EXISTING  | OVERWRITE      | file26  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port9  | File1 | fs9      | KEEP_EXISTING  | OVERWRITE      | file27  |
               +-------------+-------+----------+----------------+----------------+---------+
               | FS_R_Port10 | File1 | fs10     | KEEP_EXISTING  | OVERWRITE      | file28  |
               +-------------+-------+----------+----------------+----------------+---------+

            **Expected Result**

               Manifest exists


         #. Set Executable version

            **Description**

               Set Executable.version to 1.0.0-0

            **Expected Result**

               \-


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/update-install``

            **Expected Result**

               No data is stored for the application


         #. Open FS_R_Port1

            **Description**

               Call ``OpenFileStorage("FS_R_Port1")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs1/File1``: Content is identical to ``initFiles/file1``
               - ``fs1/File2``: Content is identical to ``initFiles/file2``
               - ``fs1/File3``: Content is identical to ``initFiles/file3``
               - ``fs1/File4``: Content is identical to ``initFiles/file4``


         #. Open FS_R_Port2

            **Description**

               Call ``OpenFileStorage("FS_R_Port2")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs2/File1``: Content is identical to ``initFiles/file5``
               - ``fs2/File2``: Content is identical to ``initFiles/file6``
               - ``fs2/File3``: Content is identical to ``initFiles/file7``
               - ``fs2/File4``: Content is identical to ``initFiles/file8``


         #. Open FS_R_Port3

            **Description**

               Call ``OpenFileStorage("FS_R_Port3")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs3/File1``: Content is identical to ``initFiles/file9``
               - ``fs3/File2``: Content is identical to ``initFiles/file10``
               - ``fs3/File3``: Content is identical to ``initFiles/file11``
               - ``fs3/File4``: Content is identical to ``initFiles/file12``


         #. Open FS_R_Port4

            **Description**

               Call ``OpenFileStorage("FS_R_Port4")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs4/File1``: Content is identical to ``initFiles/file13``
               - ``fs4/File2``: Content is identical to ``initFiles/file14``
               - ``fs4/File3``: Content is identical to ``initFiles/file15``
               - ``fs4/File4``: Content is identical to ``initFiles/file16``


         #. Open FS_R_Port5

            **Description**

               Call ``OpenFileStorage("FS_R_Port5")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs5/File1``: Content is identical to ``initFiles/file17``
               - ``fs5/File2``: Content is identical to ``initFiles/file18``
               - ``fs5/File3``: Content is identical to ``initFiles/file19``
               - ``fs5/File4``: Content is identical to ``initFiles/file20``


         #. Open FS_R_Port6

            **Description**

               Call ``OpenFileStorage("FS_R_Port6")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs6/File1``: Content is identical to ``initFiles/file21``
               - ``fs6/File2``: Content is identical to ``initFiles/file22``
               - ``fs6/File3``: Content is identical to ``initFiles/file23``
               - ``fs6/File4``: Content is identical to ``initFiles/file24``


         #. Open FS_R_Port7

            **Description**

               Call ``OpenFileStorage("FS_R_Port7")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs7/File1``: Content is identical to ``initFiles/file25``


         #. Open FS_R_Port8

            **Description**

               Call ``OpenFileStorage("FS_R_Port8")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs8/File1``: Content is identical to ``initFiles/file26``


         #. Open FS_R_Port9

            **Description**

               Call ``OpenFileStorage("FS_R_Port9")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs9/File1``: Content is identical to ``initFiles/file27``


         #. Open FS_R_Port10

            **Description**

               Call ``OpenFileStorage("FS_R_Port10")``

            **Expected Result**

               Initial data for FS in the manifest is installed.

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs10/File1``: Content is identical to ``initFiles/file28``


         #. Close application

            **Description**

               Close the application.

            **Expected Result**

               Application ended


         #. Update the manifest

            **Description**

               Create manifest with following content and replace the first with it

               Initial content path: ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/``

               Base path for location: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``

               SoftwareCluster.version = 1.0.1-0

               +--------------------------------+-------------------------------------------+--------------------------------------------+
               |                                | AppDesign                                 | DeploymentData                             |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FileStorage | File  | Location | UpdateStrategy | UpdateStrategy | Initial | UpdateStrategy | UpdateStrategy | Initial  |
               |             |       |          | (Storage)      | (File)         | content | (Storage)      | (File)         | content  |
               +=============+=======+==========+================+================+=========+================+================+==========+
               | FS_R_Port1  | File1 | fs1      | DELETE         | DELETE         | file101 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port1  | File1 | fs1      | DELETE         | DELETE         | file101 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port1  | File1 | fs1      | DELETE         | DELETE         | file101 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port1  | File2 | fs1      | DELETE         | KEEP_EXISTING  | file102 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port1  | File3 | fs1      | DELETE         | OVERWRITE      | file103 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port1  | File4 | fs1      | DELETE         | n/a            | file104 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port2  | File1 | fs2      | KEEP_EXISTING  | DELETE         | file105 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port2  | File2 | fs2      | KEEP_EXISTING  | KEEP_EXISTING  | file106 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port2  | File3 | fs2      | KEEP_EXISTING  | OVERWRITE      | file107 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port2  | File4 | fs2      | KEEP_EXISTING  | n/a            | file108 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port3  | File1 | fs3      | n/a            | DELETE         | file109 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port3  | File2 | fs3      | n/a            | KEEP_EXISTING  | file110 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port3  | File3 | fs3      | n/a            | OVERWRITE      | file111 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port3  | File4 | fs3      | n/a            | n/a            | file112 | n/a            | n/a            | n/a      |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port4  | File1 | fs4      | n/a            | n/a            | n/a     | DELETE         | DELETE         | file1013 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port4  | File2 | fs4      | n/a            | n/a            | n/a     | DELETE         | KEEP_EXISTING  | file1014 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port4  | File3 | fs4      | n/a            | n/a            | n/a     | DELETE         | OVERWRITE      | file1015 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port4  | File4 | fs4      | n/a            | n/a            | n/a     | DELETE         | n/a            | file1016 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port5  | File1 | fs5      | n/a            | n/a            | n/a     | KEEP_EXISTING  | DELETE         | file1017 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port5  | File2 | fs5      | n/a            | n/a            | n/a     | KEEP_EXISTING  | KEEP_EXISTING  | file1018 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port5  | File3 | fs5      | n/a            | n/a            | n/a     | KEEP_EXISTING  | OVERWRITE      | file1019 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port5  | File4 | fs5      | n/a            | n/a            | n/a     | KEEP_EXISTING  | n/a            | file1020 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port6  | File1 | fs6      | n/a            | n/a            | n/a     | n/a            | DELETE         | file1021 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port6  | File2 | fs6      | n/a            | n/a            | n/a     | n/a            | KEEP_EXISTING  | file1022 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port6  | File3 | fs6      | n/a            | n/a            | n/a     | n/a            | OVERWRITE      | file1023 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port6  | File4 | fs6      | n/a            | n/a            | n/a     | n/a            | n/a            | file1024 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port7  | File1 | fs7      | KEEP_EXISTING  | n/a            | file125 | KEEP_EXISTING  | n/a            | file1025 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port8  | File1 | fs8      | KEEP_EXISTING  | n/a            | file126 | DELETE         | n/a            | file1026 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port9  | File1 | fs9      | KEEP_EXISTING  | n/a            | file127 | n/a            | n/a            | file1027 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+
               | FS_R_Port10 | File1 | fs10     | KEEP_EXISTING  | DELETE         | file128 | DELETE         | OVERWRITE      | file1028 |
               +-------------+-------+----------+----------------+----------------+---------+----------------+----------------+----------+

            **Expected Result**

               New Manifest exists


         #. Update Executable version

            **Description**

               Set Executable.version to 1.0.1-0

            **Expected Result**

               \-


         #. Trigger update routine

            **Description**

               Call ``UpdatePersistency()``

            **Expected Result**

               The data for all KVS in the manifest was updated.


         #. Open FS_R_Port1

            **Description**

               Call ``OpenFileStorage("FS_R_Port1")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs1/File2``: Content is identical to ``initFiles/file2``
               - ``fs1/File3``: Content is identical to ``initFiles/file103``



         #. Open FS_R_Port2

            **Description**

               Call ``OpenFileStorage("FS_R_Port2")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs2/File2``: Content is identical to ``initFiles/file6``
               - ``fs2/File3``: Content is identical to ``initFiles/file107``
               - ``fs2/File4``: Content is identical to ``initFiles/file8``


         #. Open FS_R_Port3

            **Description**

               Call ``OpenFileStorage("FS_R_Port3")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs3/File2``: Content is identical to ``initFiles/file10``
               - ``fs3/File3``: Content is identical to ``initFiles/file111``
               - ``fs3/File4``: Content is identical to ``initFiles/file12``

               .. note::
                  ``File4`` configuration is a corner case and the behaviour is not defined in the Autosar documentation.

                  The Current behaviour is that the content before ``UpdatePersistency()`` call is retained.


         #. Open FS_R_Port4

            **Description**

               Call ``OpenFileStorage("FS_R_Port4")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs4/File2``: Content is identical to ``initFiles/file14``
               - ``fs4/File3``: Content is identical to ``initFiles/file1015``


         #. Open FS_R_Port5

            **Description**

               Call ``OpenFileStorage("FS_R_Port5")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs5/File2``: Content is identical to ``initFiles/file18``
               - ``fs5/File3``: Content is identical to ``initFiles/file1019``
               - ``fs5/File4``: Content is identical to ``initFiles/file20``


         #. Open FS_R_Port6

            **Description**

               Call ``OpenFileStorage("FS_R_Port6")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs6/File2``: Content is identical to ``initFiles/file22``
               - ``fs6/File3``: Content is identical to ``initFiles/file1023``
               - ``fs6/File4``: Content is identical to ``initFiles/file24``

               .. note::
                  ``File4`` configuration is a corner case and the behaviour is not defined in the Autosar documentation.

                  The Current behaviour is that the content before ``UpdatePersistency()`` call is retained.


         #. Open FS_R_Port7

            **Description**

               Call ``OpenFileStorage("FS_R_Port7")``

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs7/File1``: Content is identical to ``initFiles/file25``


         #. Open FS_R_Port8

            **Description**

               Call ``OpenFileStorage("FS_R_Port8")``

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs8/File1``: File is not present


         #. Open FS_R_Port9

            **Description**

               Call ``OpenFileStorage("FS_R_Port9")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs9/File1``: Content is identical to ``initFiles/file27``


         #. Open FS_R_Port10

            **Description**

               Call ``OpenFileStorage("FS_R_Port10")``

            **Expected Result**

               Content of ``/opt/vrte/share/demo/str-aap-ara-per/update-install/``:

               - ``fs10/File1``: Content is identical to ``initFiles/file1028``


   **Test Execution**

      #. **Description**

            Prepare the environment for running the test.

            Run from root folder of the git repo ``str-aap-ara-per``:

            - Windows: ``.\tools\vvc_ws\docker-str-run.bat``
            - Linux: ``.\tools\vvc_ws\docker-str-run.sh``

         **Expected Result**

            The docker is started with the required files preloaded into the image.


      #. **Description**

            Connect to the QNX image through SSH using ``ssh root@localhost -p 2210``

         **Expected Result**

            Connection is established and a shell inside the QNX-Image is open


      #. **Description**

            Run the test ``/tmp/qnx_test.sh test 1 EQU installation_cfg_preference_SWQT``

         **Expected Result**

            .. code::

               Test Case:   Installation_cfg_preference_SWQT_UC1.Part1  Passed
               Test Case:   Installation_cfg_preference_SWQT_UC1.Part2  Passed
               Test Case:   Installation_cfg_preference_SWQT_UC1.Part3  Passed
               Test Case:   Installation_cfg_preference_SWQT_UC1.Part4  Passed
