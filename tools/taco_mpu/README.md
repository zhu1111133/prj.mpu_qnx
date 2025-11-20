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

### Export environment variable

In your command prompt where you are executing Taco, please run the following:

```
export KAFKA_FILE=/home/<user>/mnt/ws/tools/taco_mpu/kafka_local.yaml
```

To get your absolute path, right click the file -> "Copy Path"

## Manual Tests

In order to run local manual tests please execute "Before Testing" and "Local Kafka Upload" first.
These steps will generate all necessary files for Taco.

Once setup, run the following command to update all Test Outcomes for Test Cases containing "4".

```
taco manual -f "{\"query\": \"id.str.contains('4')\"}"
```

```
taco manual -tp test/test_management/test_selections/example/example.tp.yaml
```

Please note that only Test Cases with ":automation: Manual testing" will be considered valid for manual testing.

To update Test Outcomes for arbitrary Test Cases please use

```
taco update -f "{\"query\": \"id.str.contains('4')\"}"
```


## How to test

There is an end to end test which does read test-cases from an rst file, filters the test cases and print the resulting dictionaries.

Run the end to end tests this way:

```
taco gtest -p ut_gcc_example_Release
```

```
/opt/python/py312/bin/python /home/had2st/mnt/ws/tools/taco_mpu/examples/fast_example.py

/opt/python/py312/bin/python /home/had2st/mnt/ws/tools/taco_mpu/examples/gtest_example.py
```


## Troubleshooting

### Local Kafka Upload fails

Please rebuild Taco:

```
uv pip install --no-deps --no-build-isolation --offline --editable "./tools/taco_mpu"
```

Please redo the local .keytab file creation from the steps above.

If there are still errors please run the manual workflow till the first prompt, then execute in a second command prompt to see if the files `local.keytab` and `kafka_local.yaml` are present.

```
ls /tmp/
```

## Main Taco Documentation

Main Documentation of the taco core can be found here:
[Taco Documentation](https://pages.github.boschdevcloud.com/docs-as-code/taco/master/)
