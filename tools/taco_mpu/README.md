# Test as Code Orchestrator (Taco) MPC4 implementation

Taco is a custom Python tool that aims to streamline the process of test documentation and execution. It provides users
with the ability to input test documentation in various formats such as .rst and .json, offering flexibility and ease of
use. The core Python package contains general functions, while project-specific interfaces require custom
implementation.

This is the project-specific implementation for MPC4.

## Before testing

Before executing taco please make sure the documentation has been built and the `needs.json` file is present.

```
./tools/docs/generate_sphinx_doc.sh
```

The conan example project/binary also has to be built, and the tests executed

```
./tools/taco_mpu/examples/variant_example/build.sh example
```

## How to test

There is an end to end test which does read test-cases from an rst file, filters the test cases and print the resulting dictionaries.

Run the end to end tests this way:

```
/opt/python/py312/bin/python ./tools/taco_mpu/examples/fast_example.py

/opt/python/py312/bin/python ./tools/taco_mpu/examples/gtest_example.py
```

## Local Kafka Upload

For a local kafka upload, some prerequisits needs to be satisfied:

- Create local .keytab file
- Adapt kafka_local.yaml file

### Create local .keytab file

In order to create a .keytab file please run the following:

```
ktutil
```

A new command prompt will open, please adapt and copy over.
Your ntuser and location needs to be in caps, e.g. HAD2ST@DE.BOSCH.COM

```
add_entry -password -p <NTUSER>@<DE/EMEA/APAC/US>.BOSCH.COM -k 1 -e aes256-cts-hmac-sha1-96 -f
wkt local.keytab
exit
```

### Adapt kafka_local.yaml

Please open the file "tools/taco_mpu/kafka_local.yaml" and adapt the "sasl.kerberos.principal:" to your ntuser and location in all caps

## Main Taco Documentation

Main Documentation of the taco core can be found here:
[Taco Documentation](https://pages.github.boschdevcloud.com/docs-as-code/taco/master/)
