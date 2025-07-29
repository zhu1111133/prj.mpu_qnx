.. _documentation-reference-label:

*************
Documentation
*************

The xAAP follows the so called **docs-as-code** approach where the documentation is treated as part of the codebase and applying software development practices to the creation and maintenance of documentation.

Means all the documentation is stored in the source code repository in a human-readable format.

The xAAP *docs-as-code* toolchain uses `Sphinx <https://www.sphinx-doc.org/en/master/index.html>`_ as the documentation generator while supporting the document formats of `reStructuredText <https://www.sphinx-doc.org/en/master/usage/restructuredtext/index.html>`_ for plain text as well as `PlantUML <https://plantuml.com/en/>`_ for UML diagrams.

Please see these chapters of the **Process-Work-Instructions** how to get prepared for the generation of the documentation via the *docs-as-code* approach.

     - `Local Developer Setup <https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Infrastructure/process-work-instructions/4.0.0/docs/Local-developer-setup.html>`_
     - `Getting my repo ready <https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Infrastructure/process-work-instructions/4.0.0/docs/Getting_my_repo_ready.html>`_

------------------------------
Install docs-as-code toolchain
------------------------------

The **docs-as-code** toolchain comes with a Docker image which must be installed prior to the generation of the HTML based documentation.

To install the Docker image with the latest version of the toolchain please execute the following commands.

.. code::

   > docker pull cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:2.2.0

   > docker images

   REPOSITORY                                                          TAG       IMAGE ID       CREATED         SIZE
   cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds        2.2.0     2d2c9929fe8e   4 months ago    2.14GB
   cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds        1.2.1     c59b4ace6b1b   21 months ago   2.64GB

You can check for the latest available version of the Sphinx Docker image by looking into the `Cloudia Docker Registry <https://portal.azure.com/#view/Microsoft_Azure_ContainerRegistries/RepositoryBlade/id/%2Fsubscriptions%2F026e4857-923d-43e9-bd6a-f8f92c7911f0%2FresourceGroups%2Fcloudia5-rg%2Fproviders%2FMicrosoft.ContainerRegistry%2Fregistries%2Fcloudia5customerdtr/repository/vrte-build-images%2Fsphinxneeds>`_.

If you have trouble with "permission denied" messages in "docker pull", please try the following:

.. code::

    sudo chmod 666 /var/run/docker.sock

Before you can use the Sphinx Docker image to generate your documentation you also need to install the **vrte-process-bundle** Conan package via the following commands.

.. code::

   > source ~/venv/bin/activate
   > conan install "vrte-process-bundle/5.0.0@vrte-ci/stable"

The above example installs version 5.0.0 of the *vrte-process-bundle*.

You can lookup the latest available version of it by executing the following commands.

.. code::

   > source ~/venv/bin/activate
   > conan search vrte-process-bundle -r all | grep stable

With the installation of the *vrte-process-bundle* the following folders along with some mandatory files for the generation of the documentation will be created in your local git repository.

.. code::

	_tools
	└── process
		├── docs-conf
		├── docs-theme
		└── reports

---------------
Mandatory files
---------------

There are the mandatory files **conf.py** and **index.rst** the Sphinx toolchain needs for the generation of the documentation.

These files must be located in the root folder of the respective git repository.

.. list-table:: Mandatory files of the Sphinx toolchain and their purposes
   :widths: auto
   :header-rows: 1

   * - Filename
     - Purpose
   * - conf.py
     - Configuration file of the Python based Sphinx toolchain
   * - index.rst
     - Root file of the documentation

------------------------
Documentation guidelines
------------------------

Please see this chapter of the **Process-Work-Instructions** which shows some guidelines for the structure of the documentation each function cluster shall follow.

     - `Documentation guidelines <https://docs.platform.ara.bosch-cloudia.com/stable/VRTE-Infrastructure/process-work-instructions/4.0.0/docs/misc/documentation/documentation.html#product-documentation>`_

The main part of the documentation shall reside in a folder **/docs** which is located in the root of the git repository.

This central **/docs** folder forms the layout of the documentation and considers the following aspects :

	- non-functional documentation
	- high level design
	- design decisions
	- public interface specifications

One of the proven practices of the **docs-as-code** approach is to store the documentation as close as possible to the code it documents.

To follow this practice each root folder of the **Software Component's** source code consists of a subfolder **/docs** which contains the documentation of the :

	- detailed design

Please see this exemplary folder structure with the mandatory files **conf.py** and **index.rst** as well as the **/docs** folders which contain the documentation.

.. code::

    conf.py
    index.rst

    ├── docs                                     ┐
    │   ├── <file-1>.rst                         ├── Central Documentation
    │   ├── <file-2>.puml                        │
    │   ├── <folder-1>                           │
    │   └── <folder-n>                           ┘
    └── src
        └── bosch
            └── vrte
                └── stm
                    ├── cm
                    │   └── docs                 ┐
                    │       ├── <file-1>.rst     ├── Detailed Design
                    │       ├── <file-2>.puml    │
                    │       ├── <folder-1>       │
                    │       └── <folder-n>       ┘
                    ├── sh
                    │   └── docs                 ┐
                    │       ├── <file-1>.rst     ├── Detailed Design
                    │       ├── <file-2>.puml    │
                    │       ├── <folder-1>       │
                    │       └── <folder-n>       ┘
                    ├── ...
                    │
                    ...

----------------------
Generate documentation
----------------------

For the generation of the documentation the Sphinx Docker container must be started while referencing the local folder **_tools/process/docs-conf**.

To generate the documentation via the **Sphinx** toolchain please execute the following command from the root folder of the local git repository.

.. code::

   > docker run --rm -it -v $(pwd)/_tools/process/docs-conf:/conf -v $(pwd):/sphinxneeds cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds:2.2.0 sphinx-build -b html . build

The above command generates the documentation in HTML format and stores the output in the folder **build** of the local git repository.

The **build** folder in turn contains a file **index.html** which you can double-click to view the documentation in a Browser.
