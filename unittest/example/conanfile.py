import os
from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, cmake_layout

class Mpc4MpuConan(ConanFile):
    name = "mpc4_mpu"
    author = "<Put your name here> <And your email here>"
    license = "Copyright (C) 2025 Robert Bosch GmbH"
    url = "https://github.boschdevcloud.com/mpc4/prj.mpu_qnx"
    settings = "os", "compiler", "build_type", "arch"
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
    
    # This package from ra6 is needed for preset name customization
    # only needed if intent to use sofa-cli with preset option
    python_requires = "rabbit_conan/0.3.4@ra/__"
    python_requires_extend = "rabbit_conan.ConanFileBase"
    
    def layout(self):
        self.build_variant = self.options.buildVariant
                
        self.output.info(f"Build variant is set to {self.build_variant}")
                
        # Get the top-level project directory (two levels up from unittest/example)
        top_level_dir = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
        
        # Set source folder to the unittest/example directory (contains a CMakeLists.txt)
        self.folders.source = os.path.dirname(os.path.abspath(__file__)) # current directory
        
        # Set generators to shared conan_install folder
        self.folders.generators = os.path.join(top_level_dir, "build", str(self.options.buildVariant), "conan_install")
        
        # Set build folders per variant in the top-level project's build directory
        self.folders.build = os.path.join(top_level_dir, "build", str(self.options.buildVariant))
                    
    def requirements(self):
        if self.options.unittest == "True" or self.options.coverage == "True":
            self.requires("sofa_quality/1.0.0@sofa/testing")

    def generate(self):
        tc = CMakeToolchain(self)
        deps = CMakeDeps(self)
        
        tc.presets_prefix = str(self.options.buildVariant).lower()
        
        # Get these profile settings in lowercase
        compiler = str(self.settings.compiler).lower()
        os_name = str(self.settings.os).lower()
        arch = str(self.settings.arch).lower()
        build_type = str(self.settings.build_type).lower()
        
        if compiler == "gcc" and os_name == "linux" and arch == "x86_64":
            tc.user_toolchain = os.path.dirname(os.path.abspath(__file__)) + "/gcc-linux-x86_64-toolchain-example.cmake"

        if self.options.unittest == "True":
            tc.variables["ENABLE_UNITTEST"] = "ON"
            
        tc.cache_variables["VARIANT"] = str(self.options.buildVariant).lower()
            
        tc.generate()
            
        self.rabbit_generate_cmake_presets(alias=str(self.options.buildVariant).lower())

        deps.generate()