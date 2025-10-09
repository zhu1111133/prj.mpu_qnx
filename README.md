
MPC4 development environment
===============================

Refer below link for WSL2 setup and Linux configuration,

[Setup_Development_environment](https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/766664427/Onboarding#Onboarding-%F0%9F%8C%B1Developmentenvironment)


MPU SW compilation
=====================
Refer below link for MPU repo configuration and SW compilation,

[MPU_QNX_compilation](https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/766664427/Onboarding#Onboarding-MPUcompilation)

To build SW from root, Compile in devcontainer 

Build command: **./build.sh -P ppj_fvg4**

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
