from conans import ConanFile
import configparser
from pathlib import Path
import ast
import shutil
import os

# # Parse conan information
# global conanbuildinfo
# conanbuildinfo = configparser.ConfigParser(allow_no_value=True)
# if not conanbuildinfo.read('conanbuildinfo.txt'):
#     raise RuntimeError('Could not load conanbuildinfo.txt!')

class EcucfgHeadersConan(ConanFile):
    name = "flatcfg-configuration"
    description = "Generates the flatcfg files for platform configuration"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/configuration-generator"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = None
    options = {
            "variant" : "ANY",
            "domain" : "ANY",
            "ARA_VERSION" : ['ar-20-11', 'ar-21-11']
    }

    default_options = { 'ARA_VERSION' : 'ar-21-11' }

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.8.1@vrte-ci/stable"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    def create_flatcfg(self, config_dir: Path ):
        # Parse conan information
        global conanbuildinfo
        conanbuildinfo = configparser.ConfigParser(allow_no_value=True)
        if not conanbuildinfo.read('conanbuildinfo.txt'):
            raise RuntimeError('Could not load conanbuildinfo.txt!')
        flatcfg_gen_dir=Path(config_dir/'studioartifacts')

        # Dict of dependency packages and corresponding DSL FC names (needed for fallback)
        dependency_dsl_fc_mapping = {
            'com-communication-manager',
            'crypto-api',
            'dia-diagnostic-manager',
            'exm-executionclient-lib',
            #'idsm-lib',
            'log-ecucfg-adaptor',
            'nm-network-manager',
            'per-lib',
            'phm-lib',
            'stm-project-daemon',
            #'ucms-platform-if',
        }

        dsls = []

        for dependency_package_name in dependency_dsl_fc_mapping:
            dependency_dsls = conanbuildinfo[f'USER_{dependency_package_name}'].get('dsls')
            if dependency_dsls is None:
                raise RuntimeError(f'"{dependency_package_name}" did not provide \'dsls\' in its user_info section of the conan package!')
            else:
                dsls.extend(ast.literal_eval(dependency_dsls))

            for f_path in dsls:
                print(f"copy {f_path}")
                shutil.copy(Path(f_path),flatcfg_gen_dir)

        m2m_dst_dir = Path(os.path.join(config_dir,"m2m"))

        # Copy DIA Model2Model script
        m2m_dst_dir_dia = Path(os.path.join(m2m_dst_dir, "src/generator/dia"))
        m2m_dst_dir_dia.mkdir(parents=True, exist_ok=True)
        dia_config_generators = ast.literal_eval(conanbuildinfo['USER_dia-diagnostic-manager'].get('configuration_generators'))
        for dia_config_generator in dia_config_generators:
            m2m_dst_file_dia = shutil.copy(Path(dia_config_generator), m2m_dst_dir_dia)
            print(f"Copied DIA M2M config-generator file: {dia_config_generator} -> {m2m_dst_file_dia}")

        # Copy PHM Model2Model script
        m2m_dst_dir_phm = Path(os.path.join(m2m_dst_dir, "src/xaap/phm"))
        m2m_dst_dir_phm.mkdir(parents=True, exist_ok=True)
        m2m_src_file_phm = conanbuildinfo['USER_phm-daemon'].get('m2m_file')
        m2m_dst_file_phm = shutil.copy(Path(m2m_src_file_phm), m2m_dst_dir_phm)
        print(f"Copied PHM M2M file: {m2m_src_file_phm} -> {m2m_dst_file_phm}")

    def requirements(self):
        self.requires("flatbuffers-lib/4.5.5@vrte-ci-prj10/stable")

    def build_requirements(self):
        self.build_requires("flatbuffers/4.2.1@vrte-ci-prj10/stable")

        fc_list = [
            "com-communication-manager/11.3.3@vrte-ci-prj10/stable",
            "crypto-api/9.4.3@vrte-ci-prj10/stable",
            "dia-diagnostic-manager/13.1.1@vrte-ci-prj10/stable",
            "exm-executionclient-lib/8.2.2@vrte-ci-prj10/stable",
            #"idsm-lib/[^8.0.0]@vrte-ci-prj10/stable",
            "log-ecucfg-adaptor/4.1.15@vrte-ci-prj10/stable",
            "nm-network-manager/5.14.4@vrte-ci-prj10/stable",
            "per-lib/6.4.4@vrte-ci-prj10/stable",
            "phm-lib/12.3.2@vrte-ci-prj10/stable",
            "phm-daemon/12.3.2@vrte-ci-prj10/stable",
            "stm-project-daemon/13.3.3@vrte-ci-prj10/stable", 
            #"ucms-platform-if/[^3.0.0]@vrte-ci/stable",
        ]

        for fc in fc_list:
            self.build_requires(fc, force_host_context=True)

        # NOTE: This self.build_requires has no effect in the build process!!! 
        #       Only environment.sh.env value affect the used vrte-fs, so why it's here?
        if self.options.ARA_VERSION == 'ar-21-11':
            self.build_requires("vrte_fs_processor_cli/10.18.5@vrte-ci/stable")
        
    def build(self):
        self.run("rm -rf _bin_gen")
        self.run("rm -rf _gen")
        self.run("rm -rf _variant_info")

        self.run("chmod +x ./copy_arxml_to_variant_folder.sh")
        # For QNX QOS Variants, the same configurations folder of QNX Standard variant is used
        # at variant_mapping.yml file level. No other changes needed here.
        self.run(["./copy_arxml_to_variant_folder.sh", str(self.options.variant), str(self.options.domain)])

        self.run("mkdir -p _variant_info/studioartifacts")
        self.create_flatcfg(config_dir=Path("_variant_info"))

        self.run("chmod +x ./do_generate.sh")
        self.run(["./do_generate.sh", "flatcfg-configuration", str(self.options.ARA_VERSION)])

        #WI-73075: create UCMS scratch folder
        self.run("mkdir -p _bin_gen/ucm-pkgmanager/data")
        self.run("echo \"UCMS scratch folder\" > _bin_gen/ucm-pkgmanager/data/keepme.txt")

    def package(self):
        artifacts_folder = "_bin_gen"
        self.copy("*", src=artifacts_folder)
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

    def package_info(self):
        self.env_info.VRTE_GENERATE_FLATCFG = self.package_folder
