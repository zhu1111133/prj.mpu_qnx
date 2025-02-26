from conans import CMake, ConanFile, tools # pylint: disable=import-error
from conanfile_base_com import ComCommunicationManagerBase
import os


class ComCommunicationManagerConan(ComCommunicationManagerBase):
    name = "com-communication-manager.bintest"
    description = "Binarytest package of the VRTE Adative AUTOSAR Communication Management implementation"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/com-aap-communication-manager"
    revision = "auto"
    author = "COM"

    options = {
        "ARA_VERSION" : ["ar-21-11"],
        "variant": "ANY",
        "domain": "ANY"
        }

    default_options = {
        "ARA_VERSION" : "ar-21-11",
        "variant": "NA",
        "domain": "NA"
    }

    def requirements(self):
        for requiredpackage in self.binarytest_requirements:
            self.requires(requiredpackage)

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        cmake = CMake(self)
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        cmake.build(target="BTs")

        # Install the BTs
        self.run('cmake --install ' + self._build_dir + ' --component COM_TEST_BT')
        # Install the daemons
        self.run('cmake --install ' + self._build_dir + ' --component daemon.runtime')
        # Install the libs
        self.run('cmake --install ' + self._build_dir + ' --component lib.runtime')
        # TODO: BTs fail if the following line is removed. We should clean this up.
        self.run('cmake --install ' + self._build_dir + ' --component lib.dev')

    def package(self):
        """ Package all artifacts. """
        # Hack to copy the test binaries for SYS.4 if the _bin dir is not copied
        # TODO: remove this once this is fixed in the swe-aap-exttemplate
        self.copy(pattern="app*/*", excludes=("*.o*","*make","*.txt", "*.tx","*Makefile", "*.ts", "*.marks"),dst="share/tests/VRTE_BT/BT_IPC_Explicit/bin/FS1", src="_build/tests/VRTE_BT/BT_IPC_Explicit", keep_path=False)
        self.copy(pattern="app*/*", excludes=("*.o*","*make","*.txt", "*.tx","*Makefile", "*.ts", "*.marks"),dst="share/tests/VRTE_BT/BT_IPC_Implicit/bin/FS1", src="_build/tests/VRTE_BT/BT_IPC_Implicit", keep_path=False)
        self.copy(pattern="*", excludes=("*.json"),dst="share/tests/VRTE_BT/BT_IPC_Explicit/flatcfg/", src="_build/tests/VRTE_BT/BT_IPC_Explicit/_gen/flatcfg", keep_path=True)
        self.copy(pattern="log_generic_process__SWCL_flatcfg.bin",dst="share/tests/VRTE_BT/BT_IPC_Explicit/flatcfg/", src="_build/tests/common/flatcfg/swcl", keep_path=True)
        self.copy(pattern="log_generic_process__SWCL_flatcfg.bin",dst="share/tests/VRTE_BT/BT_IPC_Implicit/flatcfg/", src="_build/tests/common/flatcfg/swcl", keep_path=True)

        # Copy test binaries for SYS.4 
        self.copy(os.path.join("share", "tests","VRTE_BT", "BT_IPC_Explicit","*"), src=self._bin_dir)
        self.copy(os.path.join("share", "tests","VRTE_BT", "BT_IPC_Implicit","*"), src=self._bin_dir)
        
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
