.. _sca-reference-label:

********************
Static Code Analysis
********************

For the static code analysis the xAAP runs the tool **Astrée** from `AbsInt <https://www.absint.com/astree/index.htm>`_.

The document **a3c.pdf** contains the user documentation of *Astrée*. You can find and download the document from here :

   - https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/astree?path=/astree/help/a3c.pdf

In chapter **10.14 Rule Checks** you can find the description of the *Astrée* warnings which might be thrown during an SCA run.

Here are some examples of *Astrée* warnings. Please take a look into the above mentioned chapter **"Rule Checks"** to get a clue how to solve them.

    - check_underlying_signedness_conversion
    - check_array_argument_to_pointer_decay
    - check_cast_zero_to_null_pointer
    - check_function_return_unused
    - check_stdlib_use
    - check_union_object
    - check_max_parameters

With each build the CI pipeline automatically performs an SCA analysis of the source code files which are considered to be analyzed.

Which source code files are considered for the SCA analysis is configured via the **SCAIncludes** option located in the repository specific :ref:`CI pipeline file<build_configuration_files-reference-label>`.

------------------------------
Local SCA analysis via console
------------------------------

To perform a local SCA analysis the *Makefile* of the STM repositories offers SCA specific **build targets** which can be invoked via this pattern.

   .. code::

      > make <build target>

The following table shows the SCA specific build targets for each of the STM repositories. 

.. list-table:: Build targets to perform a local SCA analysis
   :widths: auto
   :header-rows: 1

   * - Action
     - stm-aap-state-manager
     - stm-aap-state-manager-project-shared-platform
     - stm-project-shared-platform-if
     - stm-aap-example-apps-shared-platform
   * - re-install dependencies, generate Makefiles, build and run SCA analysis (w/o GUI)
     - qnx_sca
     - qnx-sca
     - `-`
     - `-`
   * - generate Makefiles, build and run SCA analysis (w/o GUI)
     - qnx_sca_incremental
     - qnx-sca-incremental
     - `-`
     - `-`
   * - print syntax to run the SCA analysis from the console
     - sca-help
     - sca-help
     - `-`
     - `-`

You can find the reports of the SCA analysis in the folder **"_test_qnx_aarch64"** of the local repository.

This folder in turn contains these files via which you can lookup the detected SCA warnings (called **"alarms"**).

    - vrte_astree_report_alarms-by-category.csv
    - vrte_astree_report_alarms-by-file.csv
    - vrte_astree_report_alarms-by-file.html

Also see this link for a more detailed description to run the SCA analysis via the console (e.g. additional options and GUI mode).

    - `Run-SCA-Locally`_

.. _Run-SCA-Locally: https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_wiki/wikis/VRTE-StateManagement.wiki/11917/Run-SCA-Locally#

------------------------------------
Local SCA analysis via VSCode plugin
------------------------------------

There is also solution which allows to run a local SCA analysis via a VSCode plugin.

See this documentation which explains how to setup and use the VSCode plugin to either run an SCA analysis for all configured files or only for the file which is currently in focus.

    - `Static-Code-Analysis-Wrapper`_

.. _Static-Code-Analysis-Wrapper: https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/sca-wrapper?path=/README.md&_a=preview

The VSCode plugin for the SCA analysis allows short **detection** and **solving** cycles as both phases are easily handled via the VSCode GUI.

The console output of the SCA analysis appears under the **TERMINAL** tab while the reports of the SCA analysis appear under the **PROBLEMS** tab.

The SCA warnings which are shown under the **PROBLEMS** tab are linked with the source code which allows to directly jump to the line which causes the issue by left-clicking.

After left-clicking and while hovering over the issue a pop-up window will appear which again shows the *Astrée* specific SCA warning.

----

Click :ref:`here<test-reference-label>` to continue with the next chapter **Test**.
