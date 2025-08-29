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

- Any error while building .devcontainer, please do run following to install required packages

    ```bash
    bash .devcontainer/setup_sphinx_env.sh
    ```
