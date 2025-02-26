Some information about the test_runner component..


GENERAL INFORMATION:

This framework provides python functionalities to assemble tests on the target.
It consists of several 'building blocks', which can be put together as required.

It has the following sub-folders with python code:

- lib: All building blocks are inside of here
- com: com-specific implementation on top of the building blocks



TODOs:

- Some more documentation in the future
-> use adocs and pumls 
- rename test_runner to test_framework, once it is a complete framework

---------------------------------
pip3 install -r requirments.txt   // install paramiko

in case of having errors while execution call the following and try again:
pip3 install --upgrade pip
pip3 install -r


---------------------------------
Test Configuration:

instrumenting the test to use the testframework:

set(TESTING_RUNNER_CMD python3 "${CMAKE_SOURCE_DIR}/tools/test_runner/test_runner.py")
add_test(${THIS_TEST_NAME} ${TESTING_RUNNER_CMD})   #each test should be added so to be able to use the testFramework python script

You can configure your test.json.in
configure_file(test.json.in test.json @ONLY)

Example for a json file:
// ipc
{
    "template" : "IntegrationTest_Ipc",
    "name": "IT_IPC",
    "machines":
    [
        {
            "mode": "attach",   // for "mode": "attach" the qemu machines should be up and running
            "name": "M0",
            "ip": "192.168.111.10",
            "files": [          //optional: needed files to be copied for the test
                {"includeFilesFromJSON" : "/home/usr2go/0/com-aap-communication-manager/_build/tests/common/common_files.json"}
            ],
            "apps": [
                {"name": "app1", "srcPath": "app1/IT_IPC_main_test_exe_VRTE_INT", "gtest": "true"},  // if "gtest": "true" is specified, then app will be started with --gtest_output flag
                {"name": "app3", "srcPath": "app3/IT_IPC_app3_VRTE_INT"}
            ]
        }
    ]
}


Example for com specific tests


//VVC example
{
    "template" : "IntegrationTest_SomeIp",
    "name": "IT_TCP",
    "outputDir": "/home/usr2go/0/com-aap-communication-manager/_testing",  // optional to specify the output dir for the test log, default is "${test_path}/_test"
    "machines":
    [
        {
            "mode": "vvc",
            "name": "M0",       // mandatory param if "mode": "vvc"
            "ip": "localhost",  // mandatory param if "mode": "vvc"
            "port": "2210",     // mandatory param with this value for "M0" if "mode": "vvc"
            "username":"root",  // mandatory param if "mode": "vvc"
            "password":"root",  // mandatory param if "mode": "vvc"
            "files": [          // each file should have "srcPath" & "tgtPath"
                {"srcPath": "_gen/Machine_IT_TCP_FS1_gw.json", "tgtPath": "${tgtTestDir}"},
                {"srcPath": "_gen/Machine_IT_TCP_FS1_sd.json", "tgtPath": "${tgtTestDir}"},
                {"srcPath": "_gen/COM_nodeData.ecucfg", "tgtPath": "${tgtEcuCfgDir}"},

                {"includeFilesFromJSON" : "/home/usr2go/0/com-aap-communication-manager/_build/tests/common/common_files.json"}
            ],
            "apps": [
                {"name": "app1", "srcPath": "app1/IT_TCP_main_test_exe_VRTE_INT", "gtest": "true"} // gtest xml output: baseDir/_testing/xml/
            ]
        },
        {
            "mode": "vvc",
            "name": "M1",
            "ip": "localhost",
            "port":"2211",      // this value for "M1" if "mode": "vvc"
            "username":"root",
            "password":"root",
            "files": [
                {"srcPath": "_gen/Machine_IT_TCP_FS2_gw.json", "tgtPath": "${tgtTestDir}"},
                {"srcPath": "_gen/Machine_IT_TCP_FS2_sd.json", "tgtPath": "${tgtTestDir}"},
                {"srcPath": "_gen/COM_nodeData.ecucfg", "tgtPath": "${tgtEcuCfgDir}"},

                {"includeFilesFromJSON" : "/home/usr2go/0/com-aap-communication-manager/_build/tests/common/common_files.json"}

            ],
            "apps": [
                {"name": "app2", "srcPath": "app3/IT_TCP_app3_VRTE_INT"}
            ]
        }
    ],  // "machineManager" must be defined so if machines "mode": "vvc"
    "machineManager": { "type": "vvc" , "baseDir" : "/home/usr2go/0/com-aap-communication-manager", "qnxSDKPath" : "/home/usr2go/.depdl/qnx-sdk-7.1.0-platform-20210215-v1" }
}



//use Com VM example
{
    "template" : "IntegrationTest_SomeIp",      // other option is IntegrationTest_Ipc
    "name": "IT_TCP",
    "machines":
    [
        {
            "mode": "attachcomvm",              // could be "attach" or "vvc"
            "name": "M0",
            "ip": "192.168.111.10",             // IP of machine M0
            "files": [                          // needed files to be copied for the test
                {"srcPath": "_gen/Machine_IT_TCP_FS1_gw.json", "tgtPath": "${tgtTestDir}"},
                {"srcPath": "_gen/Machine_IT_TCP_FS1_sd.json", "tgtPath": "${tgtTestDir}"},
                {"srcPath": "_gen/COM_nodeData.ecucfg", "tgtPath": "${tgtEcuCfgDir}"},

                // an option to include json file with the common needed files (e.g. libs, RouDi, ..) which are needed for all tests
                {"includeFilesFromJSON" : "/home/usr2go/0/com-aap-communication-manager/_build/tests/common/common_files.json"}
            ],
            "apps": [                           // all apps that will run on machine 0 (app with "name": "app1" will always be started latest)
                {"name": "app1", "srcPath": "app1/IT_TCP_main_test_exe_VRTE_INT", "gtest": "true"}
            ]
        },
        {
            "mode": "attachcomvm",
            "name": "M1",
            "ip": "192.168.111.11",
            "files": [
                {"srcPath": "_gen/Machine_IT_TCP_FS2_gw.json", "tgtPath": "${tgtTestDir}"},
                {"srcPath": "_gen/Machine_IT_TCP_FS2_sd.json", "tgtPath": "${tgtTestDir}"},
                {"srcPath": "_gen/COM_nodeData.ecucfg", "tgtPath": "${tgtEcuCfgDir}"},

                {"includeFilesFromJSON" : "@CMAKE_BINARY_DIR@/tests/common/common_files.json"}

            ],
            "apps": [
                {"name": "app2", "srcPath": "app3/IT_TCP_app3_VRTE_INT", "args": "-Dblahblah --var=/opt/vrte/hello.xml"} // optional param is to define args to call while launching the app
            ]
        }
    ],
    "machineManager": { "type": "comvm", "baseDir": "/home/usr2go/0/com-aap-communication-manager" }      // must be configured so if machine "mode": "attachcomvm"
}


----------------------
to execute tests
in your "_build" folder run:
ctest -F -T Test -R IT_ --verbose -O CTestConsole.log       //this will execute all tests that matches "IT_" regular Expression, output log -> CTestConsole.log

example for vscode tasks can be found in "/.vscodetemplates"