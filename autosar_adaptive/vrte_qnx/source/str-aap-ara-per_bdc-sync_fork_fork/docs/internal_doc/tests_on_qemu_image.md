# Running tests on a Qemu image

## Pre-setup

Add the following to `~/.netrc`:

```shell
machine pkgs.dev.azure.com
login <USERNAME>@bosch.com
password <PERSONAL ACCESS TOKEN>
```

**NOTE:** Make sure that your Personal Access Token scope is set to "Full access" in Azure

In order to be able to ssh into the generated virtual machine more than just once, we need to add the following to `~/.ssh/config`:

```shell
NoHostAuthenticationForLocalhost yes
```

Install qemu on your machine:

```shell
sudo apt install qemu qemu-utils qemu-system-x86-64
```

**NOTE:** In order to run these tests, their binaries will need to be built first. If you have not successfully ran the build locally in your repository, please ensure that you do so before continuing.

## Qemu virtual machine

Note that the instructions here are for a binary test image and tests.

Some of the steps described here can be executed with Visual Studio Code tasks found in `str-aap-ara-per/vscode/test/`. However, it is recommended to go through the steps listed here for further understanding of how the tasks function.

### Install virtual environment

Enter python3 virtual environment and install the dev requirements in the repo of your choice.

```shell
cd <YOUR WORKSPACE DIRECTORY>
python3 -m venv env && source env/bin/activate
python3 -m pip install -r requirements-dev.txt
```

Note that the requirements installation will generate some errors, but unless if there's an error message at the end, you can ignore them.

### Setup test image (BT/UT/SCT)

Next, we can run the setup for the virtual machine. For example to set up for binary tests, run:

```shell
python3 tests/scripts/setup.py -p _sys_variants -d VRTEonQNX -v prp_class1_qnx_qemu_x86 -t bt
```

With the parameter `-t` the type of the image can be given. Allowed options:

- bt: Create BT image
- ut: Create UT image
- ct: Create SCT image
- all: Create all images
- [none]: Create all images

This sets up a Qemu image containing the binary tests for the repository. This may take a few minutes.

#### Troubleshooting

##### Missing requirements

In some cases, errors have been seen in this step due to missing requirements in the virtual environment. Installing the following in the virtual environment fixed the issue:

```shell
pip3 install six
sudo apt install qemu-utils
```

##### Permission denied

Permission issues have been seen when the repositories are located outside the `C:\Users\<userId>\` directory. If a permission denied error is encountered, please move your local repositories to `C:\Users\<userId>\...`.

### Start the test container (BT/UT/SCT)

Start the virtual machine:

```shell
# BT
(cd _bt; python bt_run.py --wait)

# SCT
(cd _ct; python ct_run.py --wait)

# UT
(cd _ut; python ut_run.py --wait)
```

This runs the binary/component/unit tests and generates test logs at the end. The `--wait` flag leaves the virtual machine running after the execution is finished.

With the virtual machine running, you can now ssh into it (password = root):

```shell
ssh localhost -l root -p 2210
```

### Running other binaries on the VM

With the virtual machine still active, we can run other locally built binaries, such as updated tests in it.

We will have to copy the extra binaries in the virtual machine's filesystem in order to run them:

```shell
scp -P 2210 <PATH TO BINARY> root@localhost:/
```

You should now be able to execute the binary.

Note that the image may not contain all the necessary libraries, so if there's an error about not being able to load a certain library, copy it from your local build into e.g. `/lib/` or `/usr/lib/` on the virtual machine.

#### Unit test coverage reports

**NOTE:** Not yet tested

If you've run unit tests on the virtual machine, you can get the coverage report by following these steps.

Copy the `MON.txt` file from the image onto your local machine:

```shell
scp -P 2210 root@localhost:/MON.txt ./
```

Run the following commands on the local machine:

```shell
. ./activate.sh
ctc2dat -i MON.txt -o MON.dat -s
ctcpost -fd ../../ALL.sym MON.dat -nf "*/VRTE_UT/*" -nf "*test*/include/*" -p - | ctc2html -t 80
```

This should generate an output folder `CTCHTML` in the current directory, which contains the CTC++ Coverage Report in the `index.html` file.
