# Setting up your Windows Development Environment

This should guide you through setting up your WSL/Docker/QNX development environment on Windows.

The code snippets start with `NT$` or `WSL$` to indicate that the command should be run in a Windows or WSL terminal.
This prefix is not part of the command itself.

If you get stuck at any point, feel free to ask for help from any of your team members. Your line manager and IT can
also assist you with any IdM role or permissions issues.

If you encounter an issue, please update this documentation to reflect how you resolved your issue.


## Table of Contents
<!--ts-->
- [Setting up your Windows Development Environment](#setting-up-your-windows-development-environment)
  - [Table of Contents](#table-of-contents)
  - [IdM Roles](#idm-roles)
  - [Proxy](#proxy)
  - [WSL](#wsl)
    - [Notes for both WSL1 and WSL2](#notes-for-both-wsl1-and-wsl2)
    - [Notes for WSL2](#notes-for-wsl2)
    - [Post-installation](#post-installation)
    - [Post-installation for WSL2 only](#post-installation-for-wsl2-only)
  - [SSH (optional)](#ssh-optional)
  - [Conan](#conan)
  - [Docker](#docker)
  - [Azure](#azure)
  - [VSCode](#vscode)
  - [QNX](#qnx)
<!--te-->


## IdM Roles

All IdM roles required here fall under the IT Application `cloudIA`.
The first two are required for general VRTE development:
- `cloudia_common_vrte_contributor`
- `cloudia_common_vrte_reader`

The last one is only required for doc-as-code container (sphinx-needs) to generate documentation:
- `cloudia_bdc_customerdtr_reader`

The roles can be requested by going to your homepage (in the browser), clicking on the `MyWork` tab in the upper left,
and then clicking on `IdM - Identity Management`.

In the top left, click on the `User Self Service` tab. You should now see a list of IT Applications on the left,
and above it a dropdown to add more. If `cloudIA` is not in your list, find it using the dropdown and add it.

Click on the `cloudIA` IT Application in your list, and select the `Find access rights` tab. Enter the names of
any roles you don't have in the `Access right name/description` field (one at a time), and add them to the cart.
You can then check out the cart, and they should be approved within 1-2 business days.


## Proxy


Setup PX proxy by following the instructions laid out [here](https://inside-docupedia.bosch.com/confluence/display/DEVCORNER/Local+Proxy).


## WSL

Historically, we have used WSL1 to avoid issues with VPN, but now need to use WSL2 to enable us to use the Astree IDE for SCA.
Some of the instructions in this document are for WSL1 or WSL2 only. Please ensure you're not mixing them up, as this could break some of the tooling.

[WSL1 Instructions](https://inside-docupedia.bosch.com/confluence/display/DEVCORNER/WSL1)

[WSL2 Instructions](https://inside-docupedia.bosch.com/confluence/display/DEVCORNER/WSL2)

### Notes for both WSL1 and WSL2

You don't need to download a linux distribution (step 3); the commands here will do that for you.

After enabling WSL, on Windows terminal run:

```shell
NT$ wsl --set-default-version 2    # 1 for WSL1
NT$ wsl --list --online
NT$ wsl --install -d Ubuntu-20.04  # latest Ubuntu version shown by previous command
```

### Notes for WSL2

- In step 4.2.1, choose the last option on the list of installing the VPNkit tool.
- In step 4.3 when configuring `cntlm`, the domain is "DE" for Germany, and "EMEA" for the UK.
  - You can check your domain for example in your login screen on your machine (for example a login could be EMEA/KYA1YOK2).
- Step 5 "Advanced configuration" is optional.

### Post-installation

After being downloaded, your distribution should now open a WSL terminal window, prompting you to create an account.
It is **STRONGLY** recommended that you name your account the same as your Windows username (although changing upper-case
letters to lower-case and vice-versa should be fine), e.g. ABC1DEF2 (Windows) -> abc1def2 (WSL).

Once your account is set up, configure a proxy for `apt` by creating the file `/etc/apt/apt.conf.d/20proxy.conf` in WSL
with the contents:
```shell
Acquire::http::proxy  "http://127.0.0.1:3128";
Acquire::https::proxy "http://127.0.0.1:3128";
```

You should then globally export the proxy environment variables by adding the following lines to the end of `~/.bashrc`
(or your shell's equivalent) in WSL:
```shell
export http_proxy="http://127.0.0.1:3128"
export https_proxy="http://127.0.0.1:3128"
```

You can now update your WSL packages by running the following in your WSL terminal:
```shell
WSL$ sudo apt update
WSL$ sudo apt -y upgrade
WSL$ sudo apt -y autoremove
WSL$ sudo apt -y install python3-pip  # unfortunately not provided by default in Ubuntu 20.04
WSL$ sudo apt -y install python3-sphinx  # not 100% sure this is necessary, but no harm done
```

The next step is needed as Docker expects a Windows path to be `/<drive>/<folder>` and not `/mnt/<drive>/<folder>`.
To not have to add special handling to the scripts, we will change the location where the Windows drives are mapped to
from `/mnt` to `/`.

To do this, add the following lines to the end of `/etc/wsl.conf` in WSL (you may need to create the file):
```shell
[automount]
root = /
options = "metadata"
```

The line `options = "metadata"` is optional, but it will fix folder and file permissions on WSL mounts so everything 
isn't 777 all the time within the WSL mounts

After saving the file, the PC has to be restarted, as otherwise the settings are not activated.

### Post-installation for WSL2 only

We need `docker` running for `wsl-vpnkit`, and `cntlm` for the company proxy. We'll want to have these two running at all times.
These next steps have likely already been done for `cntlm` in the WSL2 setup above, but are listed here anyway just in case.

Add the following lines at the end of `~/.profile` to start the `docker` and `cntlm` services on terminal open:

```shell
sudo /usr/sbin/service cntlm start
sudo /usr/sbin/service docker start
```

To prevent having to type your password in every time a new terminal is opened, type in the following to open your sudoers file:

```shell
WSL$ sudo visudo
```

And add the following lines into the opened sudoers file (replacing <username> with your Ubuntu username):

```shell
<username> ALL=(ALL) NOPASSWD:SETENV: /usr/sbin/service cntlm*
<username> ALL=(ALL) NOPASSWD:SETENV: /usr/sbin/service docker*
```

## SSH (optional)

Note: This section was only written with WSL1 in mind, and has not been verified to be suitable for WSL2.

This step is not necessary. It is provided as a workaround in case your IDE does not support WSL well enough to provide
a better way of developing with WSL.

Make sure that `ssh-server` is installed by running this in WSL terminal:
```shell
WSL$ sudo apt install openssh-server
```

Change the following lines in `/etc/ssh/sshd_config` in WSL (you don't need the comments, denoted by `#`):
```shell
# new version               # old version (, reason)
Port 2022                   # Port 22, changed since this could interfere with Windows 10's SSH server
PermitRootLogin no          # PermitRootLogin prohibit-password
PasswordAuthentication yes  # PasswordAuthentication no
```

Restart the server in WSL terminal:
```shell
WSL$ sudo service ssh --full-restart
```

Run this on a Windows terminal on the same machine to ensure the above steps worked:
```shell
NT$ ssh -l <wsl-user> -p 2022 localhost
```
You should be prompted to (possibly trust a key,) enter your password, and then be signed in.

Note: the WSL SSH server might not automatically start on WSL startup. It can be manually started by running the following
in the WSL terminal:
```shell
WSL$ sudo service ssh start
```


## Conan

Setup Conan by following the instructions laid out [here](https://inside-docupedia.bosch.com/confluence/display/VRTE/How+to+setup+Conan+for+VRTE+usage).
Make sure that you run these in a WSL terminal rather than in a Windows terminal.


## Docker

Install Docker Desktop for Windows from [here](https://docs.docker.com/desktop/windows/install/).
You will need a license, but this can be sorted out later (you won't need to sign in). Ask your line manager about
obtaining a Docker Desktop license.

Enable the `Expose daemon on tcp://localhost:2375 without TLS` option, and enable the `Use the WSL 2 based engine` option
in Docker Desktop settings if using WSL2.

More instructions on installing Docker can be found [here](https://inside-docupedia.bosch.com/confluence/display/DEVCORNER/Docker+for+Windows).
You will also need to set up the proxy (Settings->Resources->Proxies), instructions for which can also be found in that link.

Install the following on WSL terminal:
```shell
WSL$ sudo apt install docker
WSL$ sudo apt install docker.io
```

If using WSL1, you will also need to add this line to the end of `~/.bashrc` (or your shell's equivalent):
```shell
export DOCKER_HOST="tcp://localhost:2375"
```

Once everything is set up, run the following in WSL to ensure everything works as expected:
```shell
WSL$ docker run hello-world
```

When working with cloned repositories (or any local files), if you want to mount them in Docker (so that your container
can access them), you will need to place them in a Windows location. Docker cannot mount paths not on the Windows
filesystem (at least with WSL1). 
You will also need to add the folder path to Settings->Resources->File Sharing in Docker Desktop.


## Azure

You will need to install the Azure client on WSL:
```shell
WSL$ sudo apt install azure-cli
```

Instructions for how to log into Azure, and pull the latest docker image from the Azure Docker Repository can be found
[here](https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/process-work-instructions/docs/Local-developer-setup.html).
You only need to follow the instructions for pulling the image from the command line, i.e. from `az login` to `docker pull ...`,
and these commands **MUST** be run in WSL terminal.
You will need to restart your machine after doing this.

The remaining instructions go through commands that are included in `.vscode/tasks.json` in all our repositories, so you
don't need to run them manually here.


## VSCode

Clone the repository you wish to work with (does not need to be done in VSCode). You will need to use a Personal Access
Token (found in Azure) as your password. You should clone it to a location in Windows (not in WSL).

In Docker Desktop, add the folder containing your cloned repository to Settings->Resources->File Sharing (this step is
required even if you don't use VSCode).

Open the folder in VSCode, go to the `Extensions` tab, and make sure the `Remote - WSL` extension is installed. Then type
`Ctrl-Shift-P` and run the `Remote-WSL: Reopen folder in WSL` command.

After running this command, VSCode should display `WSL: <your WSL distribution>` in the bottom left corner (in the green area).
VSCode will then prompt you (in the bottom right corner) to install the recommended extensions; install all of them.
If it doesn't prompt you, go to the Extensions tab on the left, search `@recommended`, and install everything.

Navigate to the Explorer (first tab on the top left). There should be some views labelled `outline`, `timeline`, and
`task explorer`. If `task explorer` is not present, go to the Extensions tab, and install the `Tasks Explorer` extension.

As there is a known problem (files/folders cannot be deleted) with VSCode and WSL with watching files (detect new files,
changes, ...) you have to switch to polling mode. Go to Settings in VSCode and search for `remote.WSL.fileWatcher.polling`
and set it to `enabled`.

**Warning**: VSCode may change the line endings from `LF` to `CRLF`, which may break some tasks. If you have a task that is
giving an unusual error (e.g. `docker run failed: invalid option`), this is a possible culprit. There is button in the
bottom right to switch between `LF` and `CRLF`. A more permanent fix is explained [here](https://blog.boot.dev/clean-code/line-breaks-vs-code-lf-vs-crlf/).


## QNX

Create a QNX account with your Bosch email (`<user>@bosch.com`) [here](https://blackberry.qnx.com/en).
Once you're logged in, install the QNX Software Center for Windows.

Request a license (actually permission to use the license) by following Step 2 from [here](https://inside-docupedia.bosch.com/confluence/display/VRTE/HowTo+-+Get+QNX+Development+Tools)
(from the webpage, not from the PDF).
You should select the license for `Adaptive AUTOSAR / VRTE development`, which at the time of writing is `LR_XC-ECO_QNX-Floating-License-Pool`.
Ask a member of your team if you have any doubts here.

Once you have your license, follow the instructions in Step 2 and 3 on the PDF in Step 1 from the last link to set up the 
QNX development tools.
You can ignore step 3.1 if you followed the instructions about naming your WSL user in the WSL section of this document.

**Note:** don't skip Step 3 on the PDF just because you're on Windows and Step 3 is for Linux. Make sure you run the 
instructions in Step 3 in your WSL terminal. QNX will not work without the `~/.flexlmrc` file storing the license file URL.

The first time you launch QNX Software Center, it will complain that it cannot connect to the server. In the dialogue box
there is an option to enter proxy settings.
Enter custom proxy settings (not system ones), like so: `localhost:3128` (do not include `http://`).

You do not need to install QNX Momentics (QNX's IDE), nor do you need to follow steps regarding it.

Use the license for QNX 7.1, you don't need 7.0 (it's outdated).

You will need to symlink (or copy) `%USERPROFILE%/.qnx` (Windows) to `~/.qnx` (WSL), both being directories.
The command to do this in the WSL terminal is:
```shell
WSL$ ln -s /c/Users/<NT-user>/.qnx ~/.qnx
```

If you have issues running QNX tasks after this, and everything else works correctly, ensure that the symlink worked 
correctly and linked the above directories as specified. You can check the symlink by running the following command in
a WSL terminal:
```shell
WSL$ cd ~ && ls -la ~/.qnx
```
which should give the following output:
```shell
lrwxrwxrwx 1 <wsl-user> <wsl-user> <date> <time> /home/<wsl-user>/.qnx -> /c/Users/<NT-user>/.qnx
```

The compiler itself will be downloaded/installed during the call of `conan install`.

Please add the following environment variable to `~/.bashrc` script to getrid of the license error while building the ara-per, flatcfg, etc. It is a temporary fix and at some point of time it will be removed.
`export TESTWELLD_LICENSE_FILE=1714@rb-lic-testwelld-rbei.de.bosch.com`