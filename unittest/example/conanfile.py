import os
from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, cmake_layout

class Mpc4MpuConan(ConanFile):
    name = "mpc4_mpu"
    author = "<Put your name here> <And your email here>"
    license = "Copyright (C) 2025 Robert Bosch GmbH"
    url = "https://github.boschdevcloud.com/mpc4/prj.mpu_qnx"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeToolchain", "CMakeDeps"
    # generators = "CMakeToolchain", "CMakeDeps", "cmake_paths"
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
        
        # Get the top-level project directory (two levels up from unittest/example)
        top_level_dir = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
        
        # Set source folder to the unittest/example directory (contains a CMakeLists.txt)
        self.folders.source = os.path.dirname(os.path.abspath(__file__))
        
        # Set generators to shared conan_install folder
        self.folders.generators = os.path.join(top_level_dir, "build", "conan_install")
        
        # Set build folders per variant in the top-level project's build directory
        self.folders.build = os.path.join(top_level_dir, "build", str(self.options.buildVariant))
        
        # Set imports to the top-level project directory
        self.folders.imports = top_level_dir
                    
    def requirements(self):
        if self.options.unittest == "True" or self.options.coverage == "True":
            self.requires("sofa_quality/0.0.3@sofa/testing")
            
    def imports(self):
        if self.options.unittest == "True" or self.options.coverage == "True":
            self.copy("configs/*", root_package="sofa_quality", folder=True)

    def generate(self):
        tc = CMakeToolchain(self)
        deps = CMakeDeps(self)
        
        # Get these profile settings in lowercase
        compiler = str(self.settings.compiler).lower()
        os_name = str(self.settings.os).lower()
        arch = str(self.settings.arch).lower()
        build_type = str(self.settings.build_type).lower()
        
        
        if compiler == "gcc" and os_name == "linux" and arch == "x86_64":
            tc.user_toolchain = os.path.dirname(os.path.abspath(__file__)) + "/gcc-linux-x86_64-toolchain-example.cmake"

        # if build_type == "release":
        #     tc.variables["CMAKE_BUILD_TYPE"] = "Release"
        # elif build_type == "debug":
        #     tc.variables["CMAKE_BUILD_TYPE"] = "Debug"            
        
        if self.options.unittest == "True":
            tc.variables["ENABLE_UNITTEST"] = "ON"
        
        
        deps.generate()
        tc.generate()
        
        # CMakeDeps(self).generate()
