# Important note

This document is only for internal purposes!

It describes the manual generation of the Flatbuffer-files and (partly) the generation of the ARXML-files with Adaptive Studio.

# Useful

Link to docu https://inside-docupedia.bosch.com/confluence/display/VRTE/VRTE+Adaptive+Tools+R21-08+Documentation

# Input files

Always needed if you want to run Adaptive Studio:

- Adaptive_PlatformTypes.arxml
- Platform_Types_AdaptiveExtension.arxml

One set of inputs for a configuration

- persistency_deployment1.arxml
- persistency_application_design1.arxml
- execution_manifest.arxml
- machine_manifest.arxml
- software_cluster_install.arxml
- persistency_application_design1.hadl (only for Adaptive Studio) ????

# Workflow

## With GUI

Magic files -> Adaptive Studio -> fbs + json -> flatc -> .h + .bin

## With CLI

various arxml -> vrte_fs -> fbs + json -> flatc -> .h + .bin

## Workflow details

### VRTE Adaptive Studio

Documentation for r22-01 available here: https://docs.platform.ara.bosch-cloudia.com/release/r22-01/VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-hadl.html

Roughly the following steps are necessary:

- Start GUI
- Create new AUTOSAR project
- create folder arxml
- Create Datatypes-file
  Right click on root -> Configure -> VRTE Tool Configuration
  Leave defaults and click ok
- ARXML: Copy files into arxml-folder (incl. 1 hadl)

TODO: Generating flatbuffers-files is not yet possible

### flatc

``` shell
# generate the header file
flatc -c -o <outdir> <path_to_fbs>

# generate the binary file containing the configuration
flatc -b -o <outdir> <path_to_fbs> <path_to_json>
```

Example (only working on my machine)

``` shell
generator $> ~/.conan/data/flatbuffers/0.0.1/vrte-ci/tools/package/1171d012feb65490a5b28b6d3532648da111a479/bin/flatc -b -c -o output intermediate/DataNodeStructure4STR_flatbuffers.fbs intermediate/STR_3.1__SWCL_1_dataNode.ecucfg_flatbuffers.json
```

### vrte_fs

Old ecucfg generator:

``` shell
vrte_fs ecucfgdsl -i <input_file> -fc <function_cluster> -sc <software_cluster> -o <outdir>
#or
vrte_fs ecucfgdsl -b <base_folder_for_search> -fp "<input_file_pattern>" -fc <function_cluster> -sc <software_cluster> -o <outdir>
```

flatbuffers generator:

``` shell
vrte_fs -b <base_folder_for_search> -fp "<input_file_pattern>" flatbuffers -fc <function_cluster> -sc <software_cluster> -o <outdir>
```

Example (only working on my machine)

```
# Generate fbs
generator $> ~/.conan/data/vrte_fs_processor_cli/2.1.0-SNAPSHOT/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/vrte_fs -b input -fp "*.arxml" flatbuffers -fc STR -sc SWCL_1 -o output
```

### Complete example workflow

Root-Dir is the directory where this README is located

1. run `vrte_fs`

    ``` shell
    $> ~/.conan/data/vrte_fs_processor_cli/2.1.0-SNAPSHOT/vrte-ci/tools/package/cb054d0b3e1ca595dc66bc2339d40f1f8f04ab31/vrte_fs -b input -fp "*.arxml" flatbuffers -fc STR -sc SWCL_1 -o intermediate
    ```

    Expected:

    ``` shell
    $> tree intermediate
    intermediate
    ├── str_flatcfg.fbs
    └── swcl_1
        └── str_persistency_demo__SWCL_1_flatcfg.json
    ```

2. run `flatc`

    ```shell
    $> ~/.conan/data/flatbuffers/0.0.1/vrte-ci/tools/package/1171d012feb65490a5b28b6d3532648da111a479/bin/flatc -b -c -o output intermediate/str_flatcfg.fbs intermediate/swcl_1/str_persistency_demo__SWCL_1_flatcfg.json
    ```

    Expected:

    ```shell
    $> tree output
    output
    ├── str_flatcfg_generated.h
    └── str_persistency_demo__SWCL_1_flatcfg.fbstr
    ```

### Useful

Switch to virtualenv to be able to use the programs without the long path (gets the paths from conan)

``` shell
source ./activate.sh
```
