'''
(C) 2020-2023 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''
import argparse
import logging
import json
import sys, os, configparser
from typing import List
from pathlib import Path
import shutil
from pytatoo import FsLocal, TargetImageBuilder,SetupBinaryTest,Util

sys.path.append(str(Path(__file__).resolve().parent.parent.parent.parent))
import conanfile_daemon_requirements
sys.path.append(str(Path(__file__).resolve().parent.parent.parent))
import stm_test_tools
sys.path.append(str(Path(__file__).resolve().parent))

LOGGER: logging.Logger = logging.getLogger(__name__)

#
# list all conan runtime dependencies needed on the target
#
conan_runtime_dependencies: List [str]= [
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
    conanfile_daemon_requirements.log_ecucfg_adaptor,
    conanfile_daemon_requirements.nm_network_manager,
    conanfile_daemon_requirements.stm_project_if
    
]

class StmSetupBinaryTests(SetupBinaryTest):
    """ Setup binary tests implementation. """

    PROJECT_PATH = Path(__file__).resolve().parent.parent.parent.parent

    # Base directory for BT artifacts
    root_path = Path('_bt')

    # Temp directory for image fs additions.
    fs_extra_path = root_path/'_fs_extra'

    # Directory to install the qemu image into
    image_path = root_path/'image'

    # Temp directory for downloaded dependencies
    tool_path = root_path/'_tools'

    # Temp directory for vrte_fs artifacts.
    vrte_fs_dir = root_path/'_vrte_fs'

    # BT configuration directory
    gen_config_dir = PROJECT_PATH/'tests'/'VRTE_BT'/'config'

    # build folder
    build_folder = ''

     # List of STM's dependencies
    dependencies_list = ['log-ecucfg-adaptor',
                        'exm-executionclient-lib',
                        'phm-lib',
                        'com-communication-manager',
                        'dia-diagnostic-manager',
                        'per-lib',
                        'stm-project-if'
                        ]

    def execute(self):
        """ Setup method """
        LOGGER.info('Setting up STM binary tests.')

        #Get environment information, also check if the run is local or in the pipeline
        domain,variant,self.build_folder = self._get_environment()
        LOGGER.info('Domain: ' + domain)
        LOGGER.info('Variant: ' + variant)
        LOGGER.info('Build folder: ' + self.build_folder)

        # construct target test image object
        target_image_builder: TargetImageBuilder = TargetImageBuilder(
            build_artifact_directory=self.image_path,
            filesystem_extra_directory=self.fs_extra_path,
            additional_packages=conan_runtime_dependencies,
            tool_base_directory=self.tool_path
        )

        # Download dependencies when self.tool_path is empty
        if not os.path.isdir(self.tool_path) or not os.listdir(self.tool_path):
            LOGGER.info('install tooling')
            target_image_builder.install()

        # Get and generate flatcfg from configuration sets
        configs = [ f.name for f in os.scandir(str(self.gen_config_dir)) if f.is_dir() ]
        for cfg in configs:
            self._generate_configuration(domain, cfg)

        self._add_binaries_to_image()
        target_image_builder.create()

        if(domain == 'VRTEonLinux'):
            # extract the images produced by JSPL to bt_dir. This is needed for qemu linux setup.
            target_image_builder.copy_target_image_files(self.root_path)

        self._create_qemu_config(domain, self.root_path/'qemu-config.json')
        self._create_test_config(self.root_path/'bt.json', domain,variant)

    def _custom_argument_handler(parser: argparse.ArgumentParser):
        '''
        Add additional command arguments to setup build folder
        '''
        parser.add_argument('-bf','--build_folder', help='Path to Bt build folder', default='')
        parser.add_argument('-nu','--no-update', help='No update Conan packages', action='store_true', default=False) # override no_update flag
        parser.add_argument('-lf','--lockfile', help='Path to backup conan lock file')                                # override lockfile argument

    def _get_environment(self):
        '''
        Check whether we are running on Azure or locally and return domain
        '''
        args: argparse.Namespace = Util.parse_arguments(StmSetupBinaryTests._custom_argument_handler)
        if os.getenv('AZURE_DEVOPS_EXT_PAT'):
            # Running on Azure
            variant = os.environ['VARIANT_ID']
            domain = os.environ['DOMAIN']
            build_folder = ''
            return domain, variant, build_folder
        else:
            # Running locally
            variant = args.variant
            domain = args.domain
            build_folder = args.build_folder
            return domain, variant, build_folder

    def _generate_configuration(self, domain, configset):
        '''
        Generate configuration for BTs
        '''
        LOGGER.info('Generate flatcfg configuration for ' + domain + ', with config_set:' + configset)
        # Parse conan information
        parser = configparser.ConfigParser(allow_no_value=True)
        # To preserve case sensitivity
        parser.optionxform = str
        if not parser.read(self.tool_path / 'conanbuildinfo.txt'):
            raise RuntimeError('Could not load conanbuildinfo.txt!')
        key_if, value_if = parser['rootpath_stm-project-if'].popitem()
        key_nm, value_nm = parser['rootpath_nm-network-manager'].popitem()
        key_phm, value_phm = parser['rootpath_phm-daemon'].popitem()

        communcation_deployment_generator_file = parser['USER_dia-diagnostic-manager'].get('configuration_generators')
        # Ensure communcation_deployment_generator_file is a string
        if communcation_deployment_generator_file is None:
            raise("Communication deployment generator file not found in conanbuildinfo.txt")
        communcation_deployment_generator_file = communcation_deployment_generator_file[2:-2]


        if domain == 'VRTEonLinux':
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/stm_project_if', ignore_errors=True)
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/nm_network_manger', ignore_errors=True)
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/saf-aap-platform-health-management/share', ignore_errors=True)
            shutil.copytree(Path(key_if.strip() + "/share/arxml"), self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/stm_project_if')
            shutil.copytree(Path(key_nm.strip() + "/share/arxml"), self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/nm_network_manger')
            os.remove(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/nm_network_manger/nm_config.arxml')
            shutil.copytree(Path(key_phm.strip() + "/share/arxml"), self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/saf-aap-platform-health-management'/'share')
            # workaround for PWI #67648
            os.remove(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/saf-aap-platform-health-management'/'share'/'phm-rb_phmd-executable.arxml')
        else:
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/stm_project_if', ignore_errors=True)
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/nm_network_manger', ignore_errors=True)
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/saf-aap-platform-health-management/share', ignore_errors=True)
            shutil.copytree(Path(key_if.strip() + "/share/arxml"), self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/stm_project_if')
            shutil.copytree(Path(key_nm.strip() + "/share/arxml"), self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/nm_network_manger')
            shutil.copytree(Path(key_phm.strip() + "/share/arxml"), self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/saf-aap-platform-health-management'/'share')
            # workaround for PWI #67648
            os.remove(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/saf-aap-platform-health-management'/'share'/'phm-rb_phmd-executable.arxml')
            os.remove(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/nm_network_manger/nm_config.arxml')

        arxml_dirs = {
            'VRTEonQNX': self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86',
            'VRTEonLinux': self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86'
        }

        # STM dsl location
        stm_dsl = self.PROJECT_PATH/'studioartifacts'/'dsls'/'ar-21-11'/'STM.ecucfgdsl'

        # Get DSL files from dependencies
        dsls = self._get_dsls_list()
        # Add STM's dsl to the list
        dsls.append(str(stm_dsl))

        # Set configuration path in target for each function cluster
        exm_cfg_path = self.fs_extra_path/'exm-aap-execution-manager'/'etc'/'ecu-cfg'/configset
        stm_cfg_path = self.fs_extra_path/'stm-project'/'etc'/'ecu-cfg'/configset
        dlt_cfg_path = self.fs_extra_path/'dev-aap-dlt'/'etc'/'ecu-cfg'/configset
        com_cfg_path = self.fs_extra_path/'rb-com'/'etc'/'ecu-cfg'/configset
        phm_cfg_path = self.fs_extra_path/'saf-aap-platform-health-management'/'etc'/'ecu-cfg'/configset
        stm_dummy_app_cfg_path = self.fs_extra_path/'share'/'dummy-fg-app'/'etc'/'ecu-cfg'/configset
        network_mockapp_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'rb-stm-network-state-mockapp'/configset
        sms_controller_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-smsproxy-controller'/configset
        sms_agent1_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-smsproxy-agent1'/configset
        sms_agent2_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-smsproxy-agent2'/configset
        sms_oneshot_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-smsproxyapp-oneshot'/configset
        sms_oneshot_a1_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-smsproxyapp-oneshot-agent1'/configset
        sms_oneshot_a2_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-smsproxyapp-oneshot-agent2'/configset
        triggerOut_one_shot_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-triggeroutsmproxyapp-oneshot'/configset
        triggerOut_one_shot_a1_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-triggeroutsmproxyapp-oneshot-agent1'/configset
        triggerOut_one_shot_a2_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-triggeroutsmproxyapp-oneshot-agent2'/configset
        triggerOut_controller_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-triggeroutproxy-controller'/configset
        triggerOut_agent1_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-triggeroutproxy-agent1'/configset
        triggerOut_agent2_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-triggeroutproxy-agent2'/configset
        update_allowed_proxy_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-updateallowed'/configset
        phmrecovery_mockapp_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara_phmapp'/configset
        diagmonitor_mockapp_cfg_path = self.fs_extra_path/'share'/'test'/'stm-app-example-apps'/'etc'/'ecu-cfg'/'ara-diagmonapp'/configset
        temp_cfg_path = self.fs_extra_path/configset

        # New vrte_fs flatc approach
        stm_test_tools.vrte_fs_m2m_diag(arxml_dirs[domain], arxml_dirs[domain], Path(communcation_deployment_generator_file).resolve(), dsls )
        stm_test_tools.vrte_fs_flatc(arxml_dirs[domain], temp_cfg_path, dsls)
        stm_test_tools.vrte_fs_dsomeip(arxml_dirs[domain], self.vrte_fs_dir)

        # Extract software cluster list
        swcls = self._get_swcls(configset)

        # Extract machine list
        machines = self._get_machines(configset)

        # Move generated bins to the right directories and subdirectories
        for swcl in swcls:
            LOGGER.info("Configuration from SWCL: " + swcl)
            # dev-aap-dlt
            dlt_cfg_path.mkdir(parents=True, exist_ok=True)
            shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'log_dltd__{swcl}_flatcfg.bin'), str(dlt_cfg_path))
            # exm-aap-execution-manager
            exm_cfg_path.mkdir(parents=True, exist_ok=True)
            shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'exm__{swcl}_flatcfg.bin'), str(exm_cfg_path))
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'log_dlt_daemon__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'log_dlt_daemon__{swcl}_flatcfg.bin'), str(exm_cfg_path))
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'phm_rb_exmd__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'phm_rb_exmd__{swcl}_flatcfg.bin'), str(exm_cfg_path))
            # saf-aap-platform-health-management
            phm_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'phm__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'phm__{swcl}_flatcfg.bin'), str(phm_cfg_path))
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'log_rb_phmd__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'log_rb_phmd__{swcl}_flatcfg.bin'), str(phm_cfg_path))
            # share
            stm_dummy_app_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'log_rb_stm_dummy_app__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'log_rb_stm_dummy_app__{swcl}_flatcfg.bin'), str(stm_dummy_app_cfg_path))
            # Network mock app
            network_mockapp_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'log_rb_stm_network_state_mockapp__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'log_rb_stm_network_state_mockapp__{swcl}_flatcfg.bin'), str(network_mockapp_cfg_path))

            # SMS proxy apps 
            sms_controller_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_controller_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_controller_proxy_process__{swcl}_flatcfg.bin'), str(sms_controller_proxy_cfg_path))
            sms_agent1_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_agent_01_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_agent_01_proxy_process__{swcl}_flatcfg.bin'), str(sms_agent1_proxy_cfg_path))
            sms_agent2_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_agent_02_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_agent_02_proxy_process__{swcl}_flatcfg.bin'), str(sms_agent2_proxy_cfg_path))
            
            # SMS one shot proxy apps 
            sms_oneshot_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_one_shot_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_one_shot_proxy_process__{swcl}_flatcfg.bin'), str(sms_oneshot_proxy_cfg_path))
            sms_oneshot_a1_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_one_shot_agent1_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_one_shot_agent1_proxy_process__{swcl}_flatcfg.bin'), str(sms_oneshot_a1_proxy_cfg_path))
            sms_oneshot_a2_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_one_shot_agent2_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_state_machine_one_shot_agent2_proxy_process__{swcl}_flatcfg.bin'), str(sms_oneshot_a2_proxy_cfg_path))

            # TriggerOut proxy apps
            triggerOut_controller_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_controller_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_controller_proxy_process__{swcl}_flatcfg.bin'), str(triggerOut_controller_proxy_cfg_path))
            triggerOut_agent1_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_agent_01_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_agent_01_proxy_process__{swcl}_flatcfg.bin'), str(triggerOut_agent1_proxy_cfg_path))
            triggerOut_agent2_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_agent_02_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_agent_02_proxy_process__{swcl}_flatcfg.bin'), str(triggerOut_agent2_proxy_cfg_path))

            # TriggerOut one shot proxy apps
            triggerOut_one_shot_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_one_shot_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_one_shot_proxy_process__{swcl}_flatcfg.bin'), str(triggerOut_one_shot_proxy_cfg_path))
            triggerOut_one_shot_a1_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_one_shot_agent1_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_one_shot_agent1_proxy_process__{swcl}_flatcfg.bin'), str(triggerOut_one_shot_a1_proxy_cfg_path))
            triggerOut_one_shot_a2_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_one_shot_agent2_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_triggerout_one_shot_agent2_proxy_process__{swcl}_flatcfg.bin'), str(triggerOut_one_shot_a2_proxy_cfg_path))
            
            #Update allowed proxy app
            update_allowed_proxy_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_update_allowed_proxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_update_allowed_proxy_process__{swcl}_flatcfg.bin'), str(update_allowed_proxy_cfg_path))
            
            # PHM Recovery mock app
            phmrecovery_mockapp_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_phmrecoveryactionproxy_process__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_phmrecoveryactionproxy_process__{swcl}_flatcfg.bin'), str(phmrecovery_mockapp_cfg_path))
            
            # stm-project
            stm_cfg_path.mkdir(parents=True, exist_ok=True)
            shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'stm__{swcl}_flatcfg.bin'), str(stm_cfg_path))
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'log_rb_stm__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'log_rb_stm__{swcl}_flatcfg.bin'), str(stm_cfg_path))
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'phm_rb_stm__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'phm_rb_stm__{swcl}_flatcfg.bin'), str(stm_cfg_path))
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'str_rb_stm__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'str_rb_stm__{swcl}_flatcfg.bin'), str(stm_cfg_path))
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'libaradiag_rb_stm__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'libaradiag_rb_stm__{swcl}_flatcfg.bin'), str(stm_cfg_path))
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_rb_stm__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_rb_stm__{swcl}_flatcfg.bin'), str(stm_cfg_path))

            # diag monitor 
            diagmonitor_mockapp_cfg_path.mkdir(parents=True, exist_ok=True)
            if os.path.exists(self.fs_extra_path/configset/swcl.lower()/f'comclient_rb_dm__{swcl}_flatcfg.bin'):
                shutil.move(str(self.fs_extra_path/configset/swcl.lower()/f'comclient_rb_dm__{swcl}_flatcfg.bin'), str(diagmonitor_mockapp_cfg_path))

        # rb-com
        com_cfg_path.mkdir(parents=True, exist_ok=True)
        shutil.move(str(self.fs_extra_path/configset/'com__SWCL_1_flatcfg.bin'), str(com_cfg_path))
        FsLocal.copy(str(self.tool_path/'com-communication-manager'/'rb-com'/'bin'/'flatcfg'/'comclient_com_sipgateway__SWCL_1_flatcfg.bin'), str(com_cfg_path))
        FsLocal.copy(self.vrte_fs_dir/'FlexibleSafety_MD_someip.json', f'{com_cfg_path}/../')
        # machines
        for machine in machines:
            LOGGER.info("Configuration from machine: " + machine)
            shutil.move(str(self.fs_extra_path/configset/machine.lower()/f'dltd__{machine}_flatcfg.bin'), str(dlt_cfg_path))
        
        # remove temporarily generated files from all locations
        shutil.rmtree(self.fs_extra_path/configset, ignore_errors=True)

        if domain == 'VRTEonLinux':
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/stm_project_if', ignore_errors=True)
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/nm_network_manger', ignore_errors=True)
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/saf-aap-platform-health-management/share', ignore_errors=True)
        else:
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/stm_project_if', ignore_errors=True)
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_qnx_qemu_x86/nm_network_manger', ignore_errors=True)
            shutil.rmtree(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/configset/domain/'prp_class1_linux_qemu_x86/saf-aap-platform-health-management/share', ignore_errors=True)

    def _add_binaries_to_image(self):
        '''
        Copy STM and ExampleApp binaries to the test image.
        '''

        # Copy STM binaries
        FsLocal.copy(self.PROJECT_PATH/'_bin'/'stm-project', self.fs_extra_path)
        FsLocal.copy(self.PROJECT_PATH/'_bin'/'share'/'dummy-fg-app', self.fs_extra_path/'share')

        shutil.copy2(self.fs_extra_path/'share'/'dummy-fg-app'/'bin'/'rb-stm-dummy-fg-app', self.fs_extra_path/'share'/'dummy-fg-app'/'bin'/'rb-stm-dummy-platformfg-app')

        # Copy example apps
        FsLocal.copy(self.tool_path/'stm-test-prp-apps'/'share'/'stm-test-apps'/'bin', self.fs_extra_path/'share'/'test'/'stm-app-example-apps')

        os.makedirs(self.fs_extra_path/'share'/'test'/'stm', exist_ok=True)

        # Copy startup script
        FsLocal.copy(self.PROJECT_PATH/'tests'/'VRTE_BT'/'config'/'startup_test.sh', self.fs_extra_path/'etc')

    def _create_qemu_config(self, domain, out_path):

        build_folder_path = Path(self.build_folder)
        kernel_rootfs_folder = f'{build_folder_path.joinpath(self.tool_path)}/bsp-os_img-qnx-qemu-x86_64/' if (domain == "VRTEonQNX") else f'{build_folder_path.joinpath(self.root_path)}/'

        with open(out_path, 'w') as file:
            config = {
                'qemu':{
                    'ram_size':1024,
                    'cpu_count':4,
                    'enable_kvm': os.path.exists('/dev/kvm'),
                    'kernel_rootfs_folder': kernel_rootfs_folder,
                    'disk_image':f'{build_folder_path.joinpath(self.root_path)}/qemu-disk-copy.qcow2',
                    'startup_timeout':90,
                    'logfile':f'{build_folder_path.joinpath(self.root_path)}/qemu.log',
                    'host_qemu_network':{
                        'subnet_address':'192.168.115',
                        'machine_address':'.20',
                        'mac_address':'52:54:00:12:34:10',
                        'port_forwarding':[
                            {
                                'description':'SSH',
                                'host_port':2210,
                                'target_port':22
                            },
                            {
                                'description':'DLT',
                                'host_port':3490,
                                'target_port':3490
                            },
                            {
                                'description':'QCONN',
                                'host_port':8010,
                                'target_port':8000
                            }
                        ]
                    },
                    'qemu_network': {}
                }
            }
            json.dump(config, file, indent=4, separators=(",", ": "))

    def _create_test_config(self, out_path, domain,variant):
        build_folder_path = Path(self.build_folder)

        with open(out_path, 'w') as file:
            config = {
                'domain':domain,
                'variant': variant,
                'image':f'{build_folder_path.joinpath(self.image_path)}/qemu-disk.qcow2'
            }
            json.dump(config, file, indent=4, separators=(", ", ": "))


    def _get_dsls_list(self):
        '''
        Get all ECUCFGDSL files from dependencies to pass to vrte_fs execution
        '''
        dsls = []
        for fc in self.dependencies_list:
            # Dependency packages will be downloaded into self.tool_path location via conan command
            for dsl in Path(f'{self.tool_path}/{fc}').rglob('*.ecucfgdsl'):
                dsls.append(str(dsl))
        return dsls

    def _get_swcls(self, config):
        '''
        Extract SWCL name via generated flatcfg STM bin files' name: stm__{SWCL}_flatcfg.bin. Each of .bin file shall be corresponding 1 SWCL
        '''
        swcls = [ f.name for f in Path(self.fs_extra_path/config).rglob('stm*.bin') ]
        return [ s[len('stm__'):-len('_flatcfg.bin')] for s in swcls ]

    def _get_machines(self, config):
        '''
        Extract machine name via generated flatcfg DLTD bin files' name: dltd__{machine}_flatcfg.bin. Each of .bin file shall be corresponding 1 machine
        '''
        machines = [ f.name for f in Path(self.fs_extra_path/config).rglob('dltd*.bin') ]
        return [ m[len('dltd__'):-len('_flatcfg.bin')] for m in machines ]

if __name__ == '__main__':
    StmSetupBinaryTests().ara_dev_execute()
