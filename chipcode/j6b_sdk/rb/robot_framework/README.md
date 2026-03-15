# QNX Robotframework Tests

## What Is Robotframework
Have a look at this Docupedia page to get started with Robotframework: https://inside-docupedia.bosch.com/confluence/display/ACP/00_Robot+Framework

## Prerequisites
To run tests the robotframework and its ssh-library needs to be installed:
```
pip3 install -U robotframework robotframework-sshlibrary robotframework-jsonlibrary
```
or installed the required python packages from requirements.txt

The target board (HR J6B) should be accessible and running QNX.

## How To Run BSP Tests
### From Testbench:
* Pull the repository or copy the `robot_framework` folder to the PC, which is connected to the target.
* Run all the tests in sysTest.robot with this command: `robot --timestampoutputs --outputdir ../results sysTest.robot`
* Or to run the single test with this command: `robot --timestampoutputs --outputdir ../results --test "your_test_name" sysTest.robot`

### Test Results
After the tests are done, the test reports and the logged information from tests are generated in /results folder.

### From Remote (only required if the remote target is used for testing) 
#### Setup On Testbench and Host PC
Precondition: Please ensure the SSH Server is running on the Remote Testbench, on windows testbench OpenSSH can be used for that.
The keywords check for a variable (RUNNING_LOCAL, defaults to true) to do additional steps in the setup process. If the variable is set to false, it uses the SSH config to connect to the Testbench before running a test.
By default, SSH_JUMPHOST_USER is set to "True", means the ssh login is done by SSH config file, therefore the following entry is needed in this file on Host PC(`~/.ssh/config):
```
Host Testbench_LR
    HostName lr-c-003d6.lr.de.bosch.com
    User <user>
    IdentityFile ~/.ssh/testbench_lr
```
Keep in mind, to log into Testbench remotely per IdentityFile, one ssh key is required (e.g. ~/.ssh/testbench_lr) on the Host and the ssh public key has to be upload to the remote Testbench (usually ~/.ssh/authorized_keys) first.

#### Upload the test tools under /tools to Testbench
To run the HSW Tests, some tools e.g. iperf3 are required, so the files under /tools need to be upload to the Testbench, this can be done manually or with scp e.g.
```
scp -r ./tools/* Testbench_LR:C:\\workspaces\\hsw-tests\\
```

#### Run the Tests
Run the tests with this command to run all the tests in sysTest.robot:
```
robot --variable RUNNING_LOCAL:False --timestampoutputs --outputdir output sysTest.robot
```

### Hints
- The custom SSH implementation (`simple_ssh.py`) has been developed to work around QNX host key negotiation issues by using the following settings:
```python
disabled_algorithms={"pubkeys": ["rsa-sha2-256", "rsa-sha2-512"]}
```

- run 'mount -uw /' on target once get permission error.
