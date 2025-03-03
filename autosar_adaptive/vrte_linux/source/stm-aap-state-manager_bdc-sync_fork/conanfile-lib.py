'''
(C) 2020-2021 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''

from conans import CMake
import conanfile_generic_requirements

class StmAapStateManagerConan(conanfile_generic_requirements.ConanFileStm):
    name = "stm-generic-lib"
    description = "State Management Service for AUTOSAR Adaptive Platform - Generic Library"

    def requirements(self):
        self.requires(conanfile_generic_requirements.core_types)
        self.requires(conanfile_generic_requirements.exm_executionclient_lib)

    def build_requirements(self):
        self.build_requires(conanfile_generic_requirements.googletest_vrte, force_host_context=True)
        self.build_requires(conanfile_generic_requirements.vrte_docs_conf)
        self.build_requires(conanfile_generic_requirements.docs_as_code_theme)

    def _configure_cmake(self, definitions:dict={}):
        cmake = CMake(self)
        cmake.definitions.update(definitions)
        self.output.info(cmake.definitions)
        cmake.verbose = True
        cmake.configure(source_folder=".", build_folder=self._build_dir)
        return cmake

    def build(self):
        if self.settings.os == "Linux":
            cmake = self._configure_cmake(definitions={"USE_EXM_THREADS": "OFF" })
        else:
            cmake = self._configure_cmake()
        cmake.build(target='stm-generic')
        cmake.install()

    def package(self):
        """ Conan package method. """
        super().package()
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src="integration", keep_path=False)
