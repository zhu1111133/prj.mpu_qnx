*****************************
Setup development environment
*****************************

The basis for the STM development environment (like for all other xAAP function clusters) is an **Ubuntu** Linux distribution with version **20.04 LTS**.

It's your personal choice to either have an **Ubuntu 20.04 LTS** running natively or virtualized on e.g. Oracle VirtualBox or Windows WSL2 (Windows Subsystem for Linux).

To have all tools available which are required for the STM development some additional packages need to be installed on top of the plain Ubuntu installation.

Also some personalized configurations are required to authorize the access to source code (git) or binary repositories (Conan Artifactoy) and to acquire the licences for the usage of some tools.

Please find a brief summary of the installations and configurations which need to be applied on top of the plain **Ubuntu 20.04 LTS** installation.

* Install QNX SW center and setup license keys
* Install Azure CLI tool and setup account for login
* Install Python virtual environment (required for Conan)
* Install Conan tool and configure API keys to access the Conan artifactory repositories
* Install Python module for Pytatoo
* Install Docker tool
* Install QEMU tool
* Install and configure VRTE specific git-hooks for pre-commit
* Install clang-format-8 tool (used for STM specific style guide check)
* Configure git to use the "personal access tokens" of Azure as credentials to access the repositories

.. note::
   The above list describes the additional steps to setup the development environment just very **briefly**.

   A detailed instruction for each of the steps is **not** given in this documentation.

----

Click :ref:`here<repositories-reference-label>` to continue with the next chapter **Repositories**.
