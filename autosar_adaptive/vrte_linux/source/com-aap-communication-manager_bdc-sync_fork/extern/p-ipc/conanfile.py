from conans import ConanFile, tools # pylint: disable=import-error
import shutil

class ComPipc(ConanFile):
    name = "pipc"
    description = "<Dummy>"
    license = "<Dummy>"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Communication/_git/p-ipc"
    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"

    options = {
        "PIPC_BUILD_STANDALONE" : ["ON", "OFF"],
        "PIPC_ENABLE_COVERAGE_CTC" : ["ON", "OFF"],
        "PIPC_ENABLE_VRTE_PIPELINE_BUILD" : ["ON", "OFF"]
    }

    # We need some workarounds to enable PIPC builds in the pipeline
    # We automatically assume conan build == pipeline build.
    # This treats also local conan builds as "pipeline" builds.
    # If we need to rectify later, take a look into this:
    # https://docs.microsoft.com/en-us/azure/devops/pipelines/build/variables?view=azure-devops&tabs=yaml#build-variables-devops-services

    default_options = {
        "PIPC_BUILD_STANDALONE" : "OFF",
        "PIPC_ENABLE_COVERAGE_CTC" : "ON",
        "PIPC_ENABLE_VRTE_PIPELINE_BUILD" : "ON"
    }

    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"


    def build_requirements(self):
        self.build_requires(f"googletest-vrte/1.11-latest@vrte-ci/baselines", force_host_context=True)

    def source(self):
        super().source()
        git = tools.Git()
        git.checkout(self._vrte_branch, 'recursive')

    def build(self):
        super().build({
            "PIPC_BUILD_STANDALONE": self.options.PIPC_BUILD_STANDALONE,
            "PIPC_ENABLE_COVERAGE_CTC": self.options.PIPC_ENABLE_COVERAGE_CTC,
            "PIPC_ENABLE_VRTE_PIPELINE_BUILD": self.options.PIPC_ENABLE_VRTE_PIPELINE_BUILD
        })

    def package(self):
        # We release an empty package, the related pipeline is only for running tests and releasing stable documentation
        # self.copy("*", src=self._bin_dir, excludes=('**/test/*', '**/tests/*', 'test/*'))
        # self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
        pass

    def generate(self):
        # Poor man's toolchain "generator": Copy the VRTE file to conan_toolchain.cmake
        shutil.copyfile(self.env["CONAN_CMAKE_TOOLCHAIN_FILE"], "conan_toolchain.cmake")
