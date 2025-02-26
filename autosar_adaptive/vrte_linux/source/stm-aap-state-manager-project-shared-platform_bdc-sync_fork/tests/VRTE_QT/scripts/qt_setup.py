""" binary test setup """
# precondition: primary packages are build with conan
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ********************************************************************************************************************

import argparse
import logging
import glob
import shutil
import os
import sys
from pathlib import Path
from typing import List
from pytatoo.target_test_image import TargetTestImage
from pytatoo.util import Util
from pytatoo.variant_management import VariantManagement
sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_daemon_requirements

LOGGER: logging.Logger = logging.getLogger(__name__)
PROJECT_PATH = Path(__file__).resolve().parent.parent.parent.parent

#
# list all conan runtime dependencies needed on the target
conan_runtime_dependencies: List[str] = [
    conanfile_daemon_requirements.core_types,
    conanfile_daemon_requirements.com_communication_manager,
    conanfile_daemon_requirements.log_framework_if,
    conanfile_daemon_requirements.log_dlt_lib,
    conanfile_daemon_requirements.dia_diagnostic_manager,
    conanfile_daemon_requirements.exm_executionclient_lib,
    conanfile_daemon_requirements.exm_stateclient_lib,
    conanfile_daemon_requirements.execution_manager_configuration,
    conanfile_daemon_requirements.exm_daemon,
    conanfile_daemon_requirements.phm_lib,
    conanfile_daemon_requirements.phm_recovery_lib,
    conanfile_daemon_requirements.phm_daemon,
    conanfile_daemon_requirements.per_lib,
    conanfile_daemon_requirements.log_dlt_daemon,
    conanfile_daemon_requirements.stm_test_prp_apps,
    conanfile_daemon_requirements.flatcfg_lib,
    conanfile_daemon_requirements.flatcfg_configuration,
    conanfile_daemon_requirements.log_ecucfg_adaptor,
]

def get_files_via_pattern( f_Dir ):
    files = glob.glob(str(f_Dir))
    filesFilter = []
    for file in files:
        filesFilter.append(file)
    return filesFilter

def assemble_test_image_fs_extra_directory(test_image_fs_extra_directory, domain):
    cwd = Path.cwd()

    # copy rb-stm with libs, configurations and test app stm to test_image_fs_extra_directory
    source_bin    = cwd/'_qt'/'_bin'
    source_tools  = cwd/'_qt_tools'
    source_flatcfg = cwd/'_qt_flatcfg'
    source_bin_STM = source_bin/'stm-project'
    source_test_apps = source_tools/'stm-test-prp-apps'/'share'/'stm-test-apps'
    source_flatcfg_test_apps = source_flatcfg/'_gen_bin'/'stm-test-apps'/'etc'/'ecu-cfg'
    source_flatcfg_dlt = source_flatcfg/'_gen_bin'/'dev-aap-dlt'/'etc'/'ecu-cfg'
    source_flatcfg_com = source_flatcfg/'_gen_bin'/'rb-com'/'etc'/'ecu-cfg'
    source_flatcfg_someip = source_flatcfg/'_gen_cfg'
    source_flatcfg_phm = source_flatcfg/'_gen_bin'/'saf-aap-platform-health-management'/'etc'/'ecu-cfg'

    dest_STM = test_image_fs_extra_directory/'stm-project'
    dest_EXM = test_image_fs_extra_directory/'exm-aap-execution-manager'
    dest_dummy_app = test_image_fs_extra_directory/'share'/'dummy-fg-app'
    dest_test_apps = test_image_fs_extra_directory/'share'/'test'/'stm-app-example-apps'
    dest_DLT = test_image_fs_extra_directory/'dev-aap-dlt'
    dest_COM = test_image_fs_extra_directory/'rb-com'
    dest_PHM = test_image_fs_extra_directory/'saf-aap-platform-health-management'
    dest_str_per = Path(test_image_fs_extra_directory/'str-aap-ara-per'/'var'/'backup'/'rb_stm')
    dest_str_per.mkdir(parents=True, exist_ok=True)

    # rb-stm
    Util.copy(source_bin_STM/'bin'/'rb-stm', dest_STM/'bin')
    Util.copy(source_bin_STM/'bin'/'rb-stm-shutdown-os', dest_STM/'bin')

    #rb-stm-dummy-fg-app
    Util.copy(source_bin/'share'/'dummy-fg-app'/'bin'/'rb-stm-dummy-fg-app', dest_dummy_app/'bin')

    shutil.copytree(str(source_test_apps/'bin'), dest_test_apps/'bin')
    # rb-stm libs
    Util.copy(
        source_bin_STM /'lib',
        dest_STM/'lib',
         ['librb-sm-plugin-cm-examplecomponent.so',
         'librb-sm-plugin-cm-lookupdefault.so',
         'librb-sm-plugin-fgm-defaultfg.so',
         'librb-sm-plugin-fgm-machinefg.so',
         'librb-sm-plugin-fgm-platformfg.so',
         'librb-sm-plugin-fgm-updatefg.so',
         'librb-sm-plugin-if-compstate-request.so',
         'librb-sm-plugin-if-compstate-status.so',
         'librb-sm-plugin-if-diagconversation.so',
         'librb-sm-plugin-if-diagmonitor.so',
         'librb-sm-plugin-if-ecureset-request.so',
         'librb-sm-plugin-if-fg-defaultfg.so',
         'librb-sm-plugin-if-fg-machinefg.so',
         'librb-sm-plugin-if-fg-updatefg.so',
         'librb-sm-plugin-if-osmstatenotifier.so',
         'librb-sm-plugin-if-triggerin-generic.so',
         'librb-sm-plugin-if-update-request.so',
         'librb-sm-plugin-osm-fsm.so',
         'librb-sm-plugin-phmrecoveryaction.so',
         'librb-sm-plugin-phmreporter.so',
         'librb-sm-plugin-seh-ecureset-request.so',
         'librb-sm-plugin-if-network-state.so']
    )

    # Remove STM specific configuration parameters
    Util.copy(PROJECT_PATH/'tests'/'VRTE_QT'/'VRTE_STM_Load_Configuration'/'config'/domain/'stm__prp_class1_SWCL_flatcfg_no_config_parameters.bin',
                test_image_fs_extra_directory/'share'/'test'/'stm'/'qt_stm_configuration')

    dest_exm_flatcfg = dest_EXM/'etc'/'ecu-cfg'
    dest_stm_flatcfg = dest_STM/'etc'/'ecu-cfg'
    Util.copy(source_flatcfg/'_gen_bin'/'exm-aap-execution-manager'/'etc'/'ecu-cfg'/'exm__prp_class1_SWCL_flatcfg.bin', dest_exm_flatcfg)
    Util.copy(source_flatcfg/'_gen_bin'/'exm-aap-execution-manager'/'etc'/'ecu-cfg'/'log_rb_exmd__prp_class1_SWCL_flatcfg.bin', dest_exm_flatcfg)
    Util.copy(source_flatcfg/'_gen_bin'/'stm-project'/'etc'/'ecu-cfg'/'log_rb_stm__prp_class1_SWCL_flatcfg.bin', dest_stm_flatcfg)
    Util.copy(source_flatcfg/'_gen_bin'/'stm-project'/'etc'/'ecu-cfg'/'libaradiag_rb_stm__prp_class1_SWCL_flatcfg.bin', dest_stm_flatcfg)
    Util.copy(source_flatcfg/'_gen_bin'/'stm-project'/'etc'/'ecu-cfg'/'phm_rb_stm__prp_class1_SWCL_flatcfg.bin', dest_stm_flatcfg)
    Util.copy(source_flatcfg/'_gen_bin'/'stm-project'/'etc'/'ecu-cfg'/'stm__prp_class1_SWCL_flatcfg.bin', dest_stm_flatcfg)
    Util.copy(source_flatcfg/'_gen_bin'/'stm-project'/'etc'/'ecu-cfg'/'str_rb_stm__prp_class1_SWCL_flatcfg.bin', dest_stm_flatcfg)

    Util.copy(source_flatcfg_test_apps/'log_ara_exampleapp__prp_class1_SWCL_flatcfg.bin', dest_test_apps/'etc'/'ecu-cfg'/'ara_exampleapp')
    Util.copy(source_flatcfg_test_apps/'log_ara_urproxyapp__prp_class1_SWCL_flatcfg.bin', dest_test_apps/'etc'/'ecu-cfg'/'ara_urproxyapp')
    Util.copy(source_flatcfg_test_apps/'log_ara_diagapp__prp_class1_SWCL_flatcfg.bin', dest_test_apps/'etc'/'ecu-cfg'/'ara_diagapp')
    Util.copy(source_flatcfg_test_apps/'log_ara_diagmonapp__prp_class1_SWCL_flatcfg.bin', dest_test_apps/'etc'/'ecu-cfg'/'ara_diagmonapp')
    Util.copy(source_flatcfg_test_apps/'log_ara_phmapp__prp_class1_SWCL_flatcfg.bin', dest_test_apps/'etc'/'ecu-cfg'/'ara_phmapp')
    Util.copy(source_flatcfg_test_apps/'log_ara_ecureqapp__prp_class1_SWCL_flatcfg.bin', dest_test_apps/'etc'/'ecu-cfg'/'ara_ecureqapp')

    # Update LOG configuration as since LOG v3.0.0
    # 1. Remove out of date configuration
    outdate_config_file = Path(source_tools/'flatcfg-configuration'/'dev-aap-dlt'/'etc'/'ecu-cfg'/'log__prp_class1_SWCL_flatcfg.bin')
    if os.path.isfile(outdate_config_file):
        os.remove(outdate_config_file)
    else:
        print("Error: %s file not found" % outdate_config_file)
    # 2. Replace with latest configuration
    Util.copy(source_flatcfg_dlt/'dltd__FlexibleSafety_flatcfg.bin', dest_DLT/'etc'/'ecu-cfg')
    Util.copy(source_flatcfg_dlt/'log_dltd__prp_class1_SWCL_flatcfg.bin', dest_DLT/'etc'/'ecu-cfg')

    # Update COM configuration
    Util.copy(source_flatcfg_com/'com__SWCL_1_flatcfg.bin', dest_COM/'etc'/'ecu-cfg')
    Util.copy(source_flatcfg_someip/'FlexibleSafety_MD_someip.json', dest_COM/'etc')

    # Update PHM configuration
    Util.copy(source_flatcfg_phm/'log_rb_phmd__prp_class1_SWCL_flatcfg.bin', dest_PHM/'etc'/'ecu-cfg')
    Util.copy(source_flatcfg_phm/'phm__prp_class1_SWCL_flatcfg.bin', dest_PHM/'etc'/'ecu-cfg')

def _is_pipeline_build():
    return os.getenv('AZURE_DEVOPS_EXT_PAT') != None

def main():
    """ main """
    args: argparse.Namespace = Util.parse_arguments()
    # read variant data
    variant_management: VariantManagement = VariantManagement(Path(args.profiles_path), args.variant, args.domain)

    cwd = Path.cwd()

    # create folder containing extra files that shall be stored on the target
    test_image_fs_extra_directory: Path = cwd/'_qt_fs_extra'
    Util.create_directory(test_image_fs_extra_directory)

    if args.domain == "VRTEonQNX":
        conan_runtime_dependencies.append(conanfile_daemon_requirements.prp_os_addons)

    # construct target test image object
    target_test_image: TargetTestImage = TargetTestImage(
        variant_data=variant_management.variant_data,
        build_artifact_directory=cwd/'_qt_image',
        filesystem_extra_directory=test_image_fs_extra_directory,
        additional_packages=conan_runtime_dependencies,
        tool_base_directory=cwd/'_qt_tools'
    )

    if args.command in ['all', 'install']:
        # install tooling
        LOGGER.info('install tooling')
        target_test_image.install()

    if args.command in ['all', 'image', 'image+assembly']:
        # Build the target test image. Everything which needs to
        # be on the qemu target image has to be copied to the
        # test_image_fs_extra_directory after that target_test_image.create()
        # can be called.
        LOGGER.info('build target test image')

        # create rb-stm-dummy-platformfg-app by cloning from rb-sls tm-dummy-fg-app
        assemble_test_image_fs_extra_directory(test_image_fs_extra_directory, args.domain)

        dummy_app_path = Path(cwd/'_qt_fs_extra'/'share'/'dummy-fg-app'/'bin')
        shutil.copyfile(dummy_app_path/'rb-stm-dummy-fg-app', dummy_app_path/'rb-stm-dummy-platformfg-app')
        os.system("chmod 755 " + str(dummy_app_path)+"/rb-stm-dummy-platformfg-app")

        target_test_image.create()

    if args.command in ['all', 'assembly', 'image+assembly']:
        # Assemble all artifacts needed for the test execution in bt_dir folder.
        # The bt_dir folder can be mounted in the bt docker-image for
        # manual execution of tests.
        LOGGER.info('assemble test artifacts')

        qt_dir = cwd/'_qt'
        Util.create_directory(qt_dir)

        # store variant data for later use in bt_run.py
        variant_management.store(qt_dir)

        # extract the images produced by JSPL to bt_dir
        target_test_image.copy_target_image_files(qt_dir)

        # qemu_config-01.json for QEMU startup
        Util.copy(PROJECT_PATH/'tests'/'VRTE_QT'/'config'/'qemu-config.json', qt_dir)
        Util.copy(PROJECT_PATH/'tests'/'VRTE_QT'/'config'/'pytest.ini', qt_dir)

        # qemu_config.json for QEMU startup
        Util.copy(PROJECT_PATH/'tests'/'VRTE_QT'/'scripts'/'start_qemu.py', qt_dir)
        Util.copy(PROJECT_PATH/'tests'/'VRTE_QT'/'scripts'/'utils.py', qt_dir)
        Util.copy(PROJECT_PATH/'tests'/'VRTE_QT'/'scripts'/'conftest.py', qt_dir)

        command = "find %s/tests/VRTE_QT/ -type f -name '*STM_*' ! -name '*.inc' -exec cp {} %s \;" %(str(PROJECT_PATH), str(qt_dir))
        result = os.system(command)
        print("%s returned value: %s" %(command,result))

        variant_management = os.getcwd() + "/_qt/domain_profile.txt"
        file = open(variant_management, "w")
        file.write(args.domain)
        file.close()

if __name__ == '__main__':
    main()
