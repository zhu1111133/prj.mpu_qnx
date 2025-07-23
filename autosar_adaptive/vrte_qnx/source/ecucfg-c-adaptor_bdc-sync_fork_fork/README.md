# Introduction 
TODO: Give a short introduction of your project. Let this section explain the objectives or the motivation behind this project. 

# Getting Started
TODO: Guide users through getting your code up and running on their own system. In this section you can talk about:
1.	Installation process
2.	Software dependencies
3.	Latest releases
4.	API references

# Build and Test
TODO: Describe and show how to build your code and run the tests. The up to date config is always in the [pipeline config yml](./azure-pipelines-dsls-tests.yml).

# Test Execution using `ara-dev` Commands

Install pytatoo and all additional required packages into the `pytatoo_venv`.
```bash
$ . ~/pytatoo_venv/bin/activate
$ pip3 install -r requirements.txt # requirements.txt is generated from requirements-top-level.txt to provide the pinned versions of all the dependencies
```

## Installation

Install a specific version of `ara-dev`:

```bash
ara-dev variants install --version [^2.0.0]@vrte-ci/stable

## Build and Setup Test Environment

### QNX Variant

```bash
ara-dev setup -b ./ara-dev-config.yaml -v prp_class1_qnx_qemu_x86 -d VRTEonQNX

### LINUX Variant

```bash
$ ara-dev setup -b ./ara-dev-config.yaml -v prp_class1_linux_qemu_x86 -d VRTEonLinux

## Test Execution

### Unit Test

Install software dependencies:

```bash
ara-dev install-deps --dependency-type unittest

Build, compile, and run unit tests:

```bash
ara-dev build -t unit --install
ara-dev run-tests --test-type unit

### Binary Test

Install software dependencies:

```bash
ara-dev install-deps --dependency-type binarytest

Build, compile, and run binary tests:

```bash
ara-dev build -t binary --install
ara-dev run-tests --test-type binary

### Component Test

Install software dependencies:

```bash
ara-dev install-deps --dependency-type componenttest

Build, compile, and run component tests:

```bash
ara-dev build -t component --install
ara-dev run-tests --test-type component

## DSL test

1. Create the test environment with `vrte_fs`` in the `PATH`.
``` bash
conan install tests/studioartifacts/conanfile.txt --update
. activate.sh
```

2. Execute the test (same as in the pipeline).
```
python3 -u tests/studioartifacts/dsls/test_dsl_log.py
```

3. (opt) Update the expected results files.
```
python3 -u tests/studioartifacts/dsls/test_dsl_log.py --overwrite
```

# Contribute
TODO: Explain how other users and developers can contribute to make your code better. 

If you want to learn more about creating good readme files then refer the following [guidelines](https://docs.microsoft.com/en-us/azure/devops/repos/git/create-a-readme?view=azure-devops). You can also seek inspiration from the below readme files:
- [ASP.NET Core](https://github.com/aspnet/Home)
- [Visual Studio Code](https://github.com/Microsoft/vscode)
- [Chakra Core](https://github.com/Microsoft/ChakraCore)
