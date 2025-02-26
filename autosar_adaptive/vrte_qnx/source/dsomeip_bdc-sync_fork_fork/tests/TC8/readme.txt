********************************

How to create dut environment

********************************

This is instruction of creating dut environment.


precondition
============

The virtual environment which contains com repository.


Put IT_TC8 to com repository
============================

Copy IT_TC8 directory and put it to com repository.

 1. Copy and paste IT_TC8 directory to com_aap_communication_manager/tests/BTs.

 2. Add IT_TC8 to tests/BTs/CMakeLists.txt to build


Build binaries of all LengthField
=================================

Binaries of LengthField 32, 16, 8, 0 are required for the external company test.
Change the configure file to build the binary of the certain LengthField.

 1. Modify IT_TC8/cfg/CMakeLists.txt to build the binary of the certain LengthField:

set(ARXML_FILES
    "${SW_CLUSTER_DUMMY_ARXML}"
    "${ARA_HEADER}/IT_TC8_ServiceManifest.arxml"
    "${ARA_HEADER}/IT_TC8_TransformationProps_32.arxml" # change this file name to the LengthField you need
    "${ARA_HEADER}/Machine_IT_TC8_FS1.arxml"
    "${ARA_HEADER}/Machine_IT_TC8_FS2.arxml"
    "${ARA_HEADER}/project_ServiceInstanceManifest.arxml")

 2. Open terminal and enter this commands:
    - 'cd [com repository path]'
    - 'conan build .'

 3. Copy IT_TC8_app2 from _bin/share/tests/BTs/IT_TC8/bin/FS2 to Length_xx(the number is the value of LengthField you created) directory in /home/shared_folder/FS2


Create shared_folder
====================

create /home/shared_folder and put binaries and the script.

 1. Open terminal and enter this command:
    - 'mkdir shared_folder'

 2. Put files in shared_folder as following:

.
├── FS2
│   ├── Length_0
│   │       └── IT_TC8_app2
│   ├── Length_16
│   │       └── IT_TC8_app2
│   ├── Length_32
│   │       └── IT_TC8_app2
│   ├── Length_8
│   │       └── IT_TC8_app2
│   └── config
│           ├── Machine_IT_TC8_FS2_MultiEntry_sd.json
│           └── Machine_IT_TC8_FS2_someip.json
└── FS2_test.sh

 - How to make Machine_IT_TC8_FS2_MultiEntry_sd.json
   - Copy Machine_IT_TC8_FS2_someip.json from _bin/share/tests/BTs/IT_TC8/bin/FS2/config to /home/shared_folder/FS2/config and rename it to Machine_IT_TC8_FS2_MultiEntry_sd.json
   - Modify the value of sd_collection_timeout to "0.2" in Machine_IT_TC8_FS2_MultiEntry_sd.json


Remove all unnecessary files
============================

Remove all unnecessary files from home directory, especially user name and password.
Use 'grep -r' to search them.



********************************

How to start and to stop the dut

********************************

This is the instruction of starting and stopping the dut.


precondition
============

The virtual environment which contains the docker container for the dut application is running.


Start
=====

 1. Open terminal and enter this command:
   - 'docker start -i test2'

 2. If you need to run the test app on different virtual environment from the dut's on just one local machine, you need to enter this command on another terminal for connecting the internal network:
   - 'sudo brctl addif br0 enp0s8'

 3. Execute FS_test.sh in the docker container running:
   - 'cd /opt/shared_folder'
   - './FS2_test.sh'


 - How to change LengthField:
   Using -L option to change LengthField when executing FS2_test.sh.

   For example:
    - './FS2_test.sh –L 16'

      You can use 0, 8, 16, 32 for -L option. The default value is 32.

Stop
====

You can stop it in several ways.

 - Open another terminal and enter this command
   - 'docker stop test2'

 - Enter "Ctrl + c" on the terminal running the docker container


*******************************

How to replace dut environment

*******************************

This is the instruction of replacing docker container for external company.


precondition
============

For export:
    The virtual environment which contains com repository. Refer to "Put IT_TC8 to com repository" of "How to create dut environment" and do accordingly.

For import:
    The virtual environment which contains dut environment


Export
======

Create docker image and container, export it.

 1. Open terminal and enter this commands to build app and create docker image and container:
    - 'conan build .'
    - './do_test_linux-conan.sh createImage'
    - './do_test_linux-conan.sh IT_TC8'

 2. Open another terminal and enter this command:
    - 'docker ps'
    - Copy the process ID
    - 'docker export [process ID] > container.tar

 3. Stop the docker runnning


Import
======

This is the instruction for external company. Please explain it to extenal company when dut is updated.

 1. Put the docker file to home directory.

 2. Open terminal and enter this commands:
    - 'docker rm test2'
    - 'docker image rm com_test'
    - 'docker import < container.tar - com_test:latest'
    - 'docker create --name test2 -v ~/shared_folder:/opt/shared_folder --env SHARE_FOLDER=/opt/shared_folder  --entrypoint /bin/bash --shm-size=500000000 --network=com-test-net --ip="192.168.111.11" --ulimit msgqueue=50000000:50000000 --sysctl fs.mqueue.msgsize_max=131072 --cap-add=NET_ADMIN --cap-add=IPC_LOCK -it com_test -c 'source /env.sh; /bin/bash''
