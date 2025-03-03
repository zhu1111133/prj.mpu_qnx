'''
(C) 2020-2022 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''

import sys, os, subprocess
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
import conanfile_daemon_requirements

PROJECT_PATH = str(Path(__file__).resolve().parent.parent.parent)

class StmProjectDaemon(conanfile_daemon_requirements.ConanFileStm):
    name = "stm-project-daemon-qt"

    def build(self):
        # Copy _bin/ to _qt/_bin/
        cwd = os.getcwd()
        if os.path.isdir(cwd + '/_bin'):
            if not os.path.isdir(cwd + '/_qt'):
                os.mkdir(cwd + '/_qt')
            command = 'cp -rf {0}/_bin {0}/_qt'.format(cwd)
            self.output.info(command)
            os.system(command)
        if not os.path.isdir(cwd + '/_qt/_bin'):
            self.output.error(cwd + '/_qt/_bin does not exist')
            sys.exit(1)  # Exit with error code 1

        key_azure_token = 'AZURE_DEVOPS_EXT_PAT'
        azure_token = os.getenv(key_azure_token)
        if azure_token != None:
            # Do setup steps for QTs.
            variant_id = os.environ['VARIANT_ID']
            domain = os.environ['DOMAIN']
            if 'VARIANTDATAPACKAGENAME' in os.environ:
                variant_data_package_name = os.environ['VARIANTDATAPACKAGENAME']
            else:
                variant_data_package_name = "_sys_variants"
        else:
            # support to run CT locally
            variant_id = self.options['MachineManifest'].variant
            domain = self.options['MachineManifest'].domain
            if 'VARIANTDATAPACKAGENAME' in os.environ:
                variant_data_package_name = os.environ['VARIANTDATAPACKAGENAME'] + "/.data"
            else:
                variant_data_package_name = "_sys_variants/.data"

        # usage of sys.executable instead of python3 is required here to make sure the proper python is used
        # some packages (e.g. yocto-sdk) introduce an own python that is used due to the activate.sh script and
        # is then missing the pip packages or having the wrong version
        # using sys.executable the same binary is used for subprocess calls as this script was called
        self.output.info(f'running qt_setup.py with {sys.executable} for variant {variant_id} and domain {domain} and variant_data_package_name {variant_data_package_name}')
        self.run(f'{sys.executable} -u {PROJECT_PATH}/tests/VRTE_QT/scripts/qt_setup.py install -v {variant_id} -d {domain} -p {variant_data_package_name} --debug')

        # generate testing flatcfg binaries
        generate_flatcfg_script = f'{PROJECT_PATH}/tests/VRTE_QT/scripts/do_generate_flatcfg.sh ' + domain + ' ' + PROJECT_PATH
        subprocess.call(generate_flatcfg_script, shell=True)

        self.run(f'{sys.executable} -u {PROJECT_PATH}/tests/VRTE_QT/scripts/qt_setup.py image+assembly -v {variant_id} -d {domain} -p {variant_data_package_name} --debug')

    def _is_pipeline_build(self):
        """
        Check if the variable  environment `AZURE_DEVOPS_EXT_PAT` isn't empty.
        In that case the build environment is on Azure pipeline.
        Otherwise the build environment is locally.
        """

        return os.getenv('AZURE_DEVOPS_EXT_PAT') != None
