'''
(C) 2020-2022 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''

from conans import CMake
import sys
import os
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
import conanfile_generic_requirements
from os import environ

class StmAapStateManagerConan(conanfile_generic_requirements.ConanFileStm):
    name = "stm-generic-lib-ut"

    def requirements(self):
        self.requires(conanfile_generic_requirements.core_types)
        self.requires(conanfile_generic_requirements.exm_executionclient_lib)

    def build_requirements(self):
        self.build_requires(conanfile_generic_requirements.googletest_vrte, force_host_context=True)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        # Use the root folder as source folder
        cmake.configure(source_folder="../../", build_folder=self._build_dir)
        return cmake

    def build(self):
        if self.settings.os == "Linux":
            cmake = self._configure_cmake(definitions={"USE_EXM_THREADS":"OFF"})
        else:
            cmake = self._configure_cmake(definitions={"DO_COVERAGE": environ.get('DO_COVERAGE', default="ON")})
        cmake.build(target='stm-ut')

        key_azure_token = 'AZURE_DEVOPS_EXT_PAT'
        azure_token = os.getenv(key_azure_token)
        if azure_token != None:
            # Do setup steps for UTs.
            variant_id = os.environ['VARIANT_ID']
            domain = os.environ['DOMAIN']
            variant_data_package_name = os.environ['VARIANTDATAPACKAGENAME']
        else:
            # support to run UT locally
            variant_id = self.options['MachineManifest'].variant
            domain = self.options['MachineManifest'].domain
            variant_data_package_name = os.environ['VARIANTDATAPACKAGENAME'] + "/.data"

        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        print(f'running ut_setup.py with {sys.executable} for variant {variant_id} and domain {domain} and variant_data_package_name {variant_data_package_name}')
        self.run(f'{sys.executable} -u tests/VRTE_UT/scripts/ut_setup.py -v {variant_id} -d {domain} -p {variant_data_package_name} --debug')

    options = {}
    default_options = {}
