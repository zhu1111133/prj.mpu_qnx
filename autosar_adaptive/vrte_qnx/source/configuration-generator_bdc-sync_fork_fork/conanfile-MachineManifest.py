from conans import ConanFile


class EcucfgHeadersConan(ConanFile):
    name = "MachineManifest"
    description = "<Dummy>"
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

    def build_requirements(self):
        if self.options.ARA_VERSION == 'ar-20-11':
            self.build_requires("vrte_fs_processor_cli/3.0.0-r22-06-rc4@vrte-ci/tools")
        elif self.options.ARA_VERSION == 'ar-21-11':
            self.build_requires("vrte_fs_processor_cli/10.18.5@vrte-ci/stable")

        
        if self.options.variant == 'prp_class1_qnx_qemu_x86_sec' or self.options.variant == 'xc_eco_prj10_x86-64_qnx':
            self.build_requires("qnx-sdk/7.1.0-platform-20210215-v1@vrte-ci/tools")
        elif self.options.variant == 'prp_class1_qnx_qemu_x86_qos':
            self.build_requires("qnx-sdp/2024.1.1@vrte-ci/tools")

    def build(self):
        self.run("rm -rf _bin_gen")
        self.run("rm -rf _gen")
        self.run("rm -rf _variant_info")

        self.run("chmod +x ./copy_arxml_to_variant_folder.sh")
        # For QNX QOS Variants, the same configurations folder of QNX Standard variant is used
        # at variant_mapping.yml file level. No other changes needed here.
        self.run(["./copy_arxml_to_variant_folder.sh", str(self.options.variant), str(self.options.domain)])

        #self.run("mkdir -p _variant_info/studioartifacts")
        #self.create_flatcfg(config_dir=Path("_variant_info"))

        self.run("chmod +x ./do_generate.sh")
        self.run(["./do_generate.sh" ,"MachineManifest", str(self.options.ARA_VERSION)])

        if self.options.variant == 'prp_class1_qnx_qemu_x86_sec' or self.options.variant == 'prp_class1_qnx_qemu_x86_qos' or self.options.variant == 'xc_eco_prj10_x86-64_qnx':
            self.run("rm -rf _bin_gen/security-configuration")
            self.run("mkdir -p _bin_gen/security-configuration")
            self.output.success("======================================================")
            cmd ="secpolcompile -m security-configuration/secpol.txt -o _bin_gen/security-configuration/secpol.bin"
            self.output.success(cmd)
            self.run(cmd)
            self.output.success("======================================================")
            self.output.success("End of Execution")
            self.output.success("======================================================")

    def package(self):
        artifacts_folder = "_bin_gen"
        self.copy("*", src=artifacts_folder)
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)

    def package_info(self):
        self.env_info.VRTE_MACHINEMANIFEST = self.package_folder
