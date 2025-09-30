# To build SW from root

## ppj_fvg4
Compile in devcontainer 
./build.sh -P ppj_fvg4

## cpj_nissan
Compile in devcontainer 
./build.sh -P cpj_nissan



# How to getting started writing requirements in RST
1. Add new rst and write requirements in it
2. Include rst file into index.rst -> toctree

    ```index.rst
        .. toctree::
            :maxdepth: 2
            :caption: <Add your title here>

            /path/to/new/rst/file.rst
    ```

## Build documentation

- Run command to build documents

NOTE: Make sure .devcontainer is initialized successfully.

    ```bash
    bash ./tools/docs/generate_sphinx_doc.sh
    ```

- The output of the generated documentation should reside inside `.build` folder
