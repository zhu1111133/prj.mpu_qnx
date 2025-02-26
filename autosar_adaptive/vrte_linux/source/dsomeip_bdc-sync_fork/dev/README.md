# Docker-based build and test

## Host prerequisites

Please check all lines in the build scripts that you use (e.g. for UTs `dev/ut/build/ut_build_21-11.sh`) marked with `# host prerequisite` for the full list of host prerequisites.

### Files

The current list of needed files and directories includes:
* .netrc (for pip authentication)
* .gitconfig
* .git-credentials
* .qnx (for QNX SDK license)

The `.netrc` file should have the following structure:

```
machine pkgs.dev.azure.com
    login first.second@organization.com
    password Your_Azure_Token_Here
``` 

### Environment variables

The current list of needed environment variables for launching the Docker containers includes:
* `REUSE_CONAN_CACHE` - reuse the host's Conan cache if `true` (default)
* `CONAN_LOGIN_USERNAME` - Conan credentials
* `CONAN_PASSWORD`
* `LM_LICENSE_FILE` - CTC license server `port@ip-address`
* `QNXLM_LICENSE_FILE` - QNX license server `port@ip-address`
* `HTTP_PROXY` - if used in your setup
* `HTTPS_PROXY` - if used in your setup
* `http_proxy` - if used in your setup
* `https_proxy` - if used in your setup

The following environment variables are also needed to enable changing the infrastructure from the Common one to a company-specific one:

**Bosch**

```
export PIP_INDEX_URL="https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common%40Local/pypi/simple/"
export PIP_EXTRA_INDEX_URL="https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/"
export UT_BUILD_DOCKER_IMAGE="cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5"
export UT_RUN_DOCKER_IMAGE="cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5"
export BT_BUILD_DOCKER_IMAGE="cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5"
export BT_RUN_DOCKER_IMAGE="cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5"
export CONAN_CONFIG_REPO="https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/conan-config"
export CONAN_CONFIG_REPO_BRANCH="develop-vrte"
```

### Docker images

In addition, please check in the corresponding sections below the test type-specific environment variables that set the Docker image to be used for the building and running of the different types of tests (UT/CT/BT).

Finally, there is also the option to build your own local Docker image if needed for debugging purposes (e.g. including additional tools).

```
./dev/build_docker_image.sh
```

This also implies adjusting the `container_settings.sh` scripts to point to your locally built image.


## Build and run UTs in Docker

## Additional host prequisites for UTs

**Bosch**

```
export UT_BUILD_DOCKER_IMAGE="cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5"
export UT_RUN_DOCKER_IMAGE="cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5"
```

The options are:
* to reuse or not the host's Conan cache: `REUSE_CONAN_CACHE` environment variable.
* to build for QNX or Linux: parameter to `./dev/ut/build/ut_build.sh`

Typical commands for unit tests:

```
./dev/build_docker_image.sh
REUSE_CONAN_CACHE=(true|false) ./dev/ut/build/start_container.sh
./dev/ut/build/enter_container.sh
user@16737141a11a:/_ws$ ./dev/ut/build/ut_build.sh (linux|qnx)
./dev/ut/build/stop_container.sh
./dev/ut/run/start_container.sh
./dev/ut/run/enter_container.sh
user@362b2bba0ee8:/_ut$ ./dev/ut/run/ut_run.sh
./dev/ut/run/stop_container.sh
```

Instead of `ut_build.sh`, one can use explicit Conan commands to build.

## Build and run BTs in Docker

**Bosch**

```
export BT_BUILD_DOCKER_IMAGE="cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5"
export BT_RUN_DOCKER_IMAGE="cloudia5customerdtr.azurecr.io/vrte-build-images/ubuntu2004-extended:2.0.5"
```

The options are:
* to reuse or not the host's Conan cache: `REUSE_CONAN_CACHE` environment variable.

Typical commands for binary tests:

```
REUSE_CONAN_CACHE=(true|false) ./dev/bt/build/start_container.sh
./dev/bt/build/enter_container.sh
user@16737141a11b:/_ws$ ./dev/bt/build/bt_build.sh (linux|qnx)
./dev/bt/build/stop_container.sh
./dev/bt/run/start_container.sh
./dev/bt/run/enter_container.sh
user@362b2bba0ee9:/_bt$ pytest -c pytest_bt_scapy.ini # for Scapy BTs
./dev/ut/run/stop_container.sh
```

Instead of `*_build.sh` scripts, one can use explicit Conan/CMake commands to build.

## Build and deploy package inside UT container

```
./dev/ut/build/enter_container.sh
.user@16737141a11b: ./dev/pipeline/build.sh (linux|qnx)
```
