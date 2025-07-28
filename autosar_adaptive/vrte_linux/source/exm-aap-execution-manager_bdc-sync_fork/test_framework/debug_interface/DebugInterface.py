# DebugInterface: Helps setting up a given component/unit test for debugging within VS Code

# Paths used in this script:
# - filePath : Path given by VS Code, e.g. /home/crg2fe/azure_bosch_denso/exm-aap-execution-manager/test/component/log/T_LOG.cpp
# - testPath : Path of the test folder, e.g. /home/crg2fe/azure_bosch_denso/exm-aap-execution-manager/test/component/log/
# - workspacePath : Path of the workspace, e.g. /home/crg2fe/azure_bosch_denso/exm-aap-execution-manager/
# - testRelPath : Test Path relative to the workspace's test folder, e.g. component/log/
# - testName : Name of the test, e.g. log

# TODO:
# - introduce '--setup' to write a setup file and give back a command to execute that file in gdb
# - during '--prepare', copy the .so files to /lib as a current workaround (think about how to get rid of this)

import argparse
import os
import re
import subprocess
import sys


def main(argv):
    # Parse ini file
    # TODO:
    # - Target address
    # - build command with options

    # Parse arguments
    parser = argparse.ArgumentParser(description="DebugInterface - Interface for debugging between EXM's test framework and VS Code")
    parser.add_argument("--get", help="Get method with possible args: test_exe (file path to gtest exe), upload_cmd (upload cmd for gdb).")
    parser.add_argument("--prepare", action="store_true", help="Prepare a target for debugging a given test")
    parser.add_argument("filePath", help="Path of the active cpp file")
    args = parser.parse_args(argv)
    getCmd = args.get
    filePath = args.filePath

    # Check whether we can find a valid test path
    match = re.match(r"(.*test/(component|unit)/\w+)/.*", filePath)
    if not match:
        print("Active folder not a valid component/unit test.")
        return 1
    
    # Get basic file paths ..
    # .. source-code related
    testPath = match.group(1)
    testName = os.path.basename(testPath)
    # .. deriving of other common paths
    workspacePath = os.path.dirname(os.path.dirname(os.path.dirname(testPath)))
    testRelPath = os.path.relpath(testPath, os.path.join(workspacePath, "test"))
    # .. install-relevant paths
    testInstallPath = os.path.join(workspacePath, os.path.join("_test_bin_qnx_x86_64/tests/", testRelPath))
    targetInstallPath = os.path.join("/tmp/test/", testRelPath)
    testExeName = "gtest_" + testName
    testExeFilePath = os.path.join(testInstallPath, testExeName)
    targetExeFilePath = os.path.join(targetInstallPath, testExeName)

    if(args.prepare):
        # Build the given test
        buildScriptFilePath = os.path.join(workspacePath, "do_exm_tests.sh")
        subprocess.run((buildScriptFilePath, "-A", "R1911", "-L", "PRINTF" ,"-B" ,"DEBUG", "-n", testName, "build"))
        
        # (Re-)start QEMU in a detached process
        # Workaround: As VS Code kills the task's children, QEMU currently has to be started separately, as an on-going task
        #subprocess.run(("pkill", "qemu"))
        #qemuRunFilePath = os.path.join(os.path.join(workspacePath, "test_framework"), "qemu-run.sh")
        #subprocess.Popen((qemuRunFilePath), shell=True) # Workaround: Needs to run in shell to work, not sure how to resolve this
        
        # Copy the test to the target
        print("\nCopying test files to the target...")
        subprocess.run(("ssh", "root@192.168.56.51", "rm -rf " + os.path.dirname(targetInstallPath), "mkdir -p"))
        subprocess.run(("ssh", "root@192.168.56.51", "mkdir -p " + targetInstallPath))
        subprocess.run(("scp", "-r", testInstallPath, "root@192.168.56.51:" + os.path.dirname(targetInstallPath)))
    elif (getCmd):
        if (getCmd == "cwd"):
            print(targetInstallPath)
        elif (getCmd == "test_exe"):
            print(testExeFilePath)
        elif (getCmd == "upload_cmd"):
            print(" ".join(("upload", testExeFilePath, targetExeFilePath)))
            


if __name__ == "__main__":
    main(sys.argv[1:])
