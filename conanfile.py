import os
from conans import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, cmake_layout

class Mpc4MpuConan(ConanFile):
    name = "mpc4_mpu"
    author = "<Put your name here> <And your email here>"
    license = "Copyright (C) 2025 Robert Bosch GmbH"
    url = "https://github.boschdevcloud.com/mpc4/prj.mpu_qnx"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps", "cmake_paths"
    options = {
        "buildVariant":  ["variant_a", "variant_b"],
        "unittest": [True, False],
        "coverage": [True, False],
        }

    default_options = {
        "buildVariant": "variant_a",
        "unittest": False,
        "coverage": False,
        }
    
    def layout(self):
        self.build_variant = self.options.buildVariant
                
        self.output.info(f"Build variant is set to {self.build_variant}")
        
        self.folders.generators = os.path.join(os.path.dirname(os.path.abspath(__file__)), "build", str(self.options.buildVariant))
        
        self.folders.build = os.path.join(os.path.dirname(os.path.abspath(__file__)), "build", str(self.options.buildVariant))

        self.folders.imports = os.path.dirname(os.path.abspath(__file__))
                    
    def requirements(self):
        if self.options.unittest == "True" or self.options.coverage == "True":
            self.requires("sofa_quality/0.0.2@sofa/testing")
            
    def imports(self):
        if self.options.unittest == "True" or self.options.coverage == "True":
            self.copy("configs/*", root_package="sofa_quality", folder=True)

    def generate(self):
        tc = CMakeToolchain(self)
        
        if self.options.unittest == "True":
            tc.variables["ENABLE_UNITTEST"] = "ON"
        
        tc.generate()
        CMakeDeps(self).generate()