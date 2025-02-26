from conans import ConanFile
from conan.tools.files.symlinks import absolute_to_relative_symlinks

import os
import shutil

class PrpOsAddonsConan(ConanFile):
    name = "prp-os-addons"
    description = "<Dummy>"
    license = "scancode-proprietary-license"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Configuration/_git/prp-os-addons"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {"safety": [True, False]}
    default_options = {"safety": False}

    def config_options(self):
        if self.settings.os == "Linux":
            del self.options.safety

    def build(self):
        if self.settings.os == "Neutrino" :
            if 'QNX_TARGET' in os.environ:
                self.run("rm -rf _bin*")
                self.run("chmod +x *.sh")
                self.run("mkdir -p _bin/lib")
                self.run("mkdir -p _bin/usr")
                self.run("mkdir -p _bin/usr/bin")
                self.run("mkdir -p _bin/usr/lib")
                self.run("mkdir -p _bin/prp-os-addons/bin")
                self.run("mkdir -p _bin/share/test/prp-os-addons")
                if self.settings.arch == "armv8" :
                    path_loc=os.environ['QNX_TARGET']+"/"+"aarch64le"
                else:
                    path_loc=os.environ['QNX_TARGET']+"/"+str(self.settings.arch)
                print(path_loc)
                shutil.copyfile(path_loc+"/lib/libjson.so.1", "_bin/lib/libjson.so.1" )
                shutil.copyfile(path_loc+"/lib/libjson.so.1", "_bin/lib/libjson.so.1")
                shutil.copyfile(path_loc+"/lib/libcatalog.so.1", "_bin/lib/libcatalog.so.1")
                shutil.copyfile(path_loc+"/usr/lib/libc++.so.2", "_bin/lib/libc++.so.1")
                shutil.copyfile(path_loc+"/lib/libregex.so.1", "_bin/lib/libregex.so.1")
                # shutil.copyfile(path_loc+"/usr/lib/libmq.so.1", "_bin/lib/libmq.so.1")
                shutil.copyfile(path_loc+"/sbin/mqueue", "_bin/prp-os-addons/bin/mqueue")
                # shutil.copyfile(path_loc+"/sbin/mq", "_bin/prp-os-addons/bin/mq")
                shutil.copyfile(path_loc+"/bin/chown", "_bin/prp-os-addons/bin/chown")
                shutil.copyfile(path_loc+"/usr/bin/top", "_bin/share/test/prp-os-addons/top")
                shutil.copyfile(path_loc+"/usr/sbin/tracelogger", "_bin/share/test/prp-os-addons/tracelogger")
                print("ExM test-needs")
                shutil.copyfile(path_loc+"/bin/secpol", "_bin/share/test/prp-os-addons/secpol")
                shutil.copyfile(path_loc+"/bin/secpolmonitor", "_bin/share/test/prp-os-addons/secpolmonitor")
                shutil.copyfile(path_loc+"/bin/on", "_bin/share/test/prp-os-addons/on")
                shutil.copyfile(path_loc+"/lib/libsecpol.so", "_bin/share/test/prp-os-addons/libsecpol.so")
                shutil.copyfile(path_loc+"/lib/libsecpol.so.1", "_bin/share/test/prp-os-addons/libsecpol.so.1")
                print("UCMS test:")
                shutil.copyfile(path_loc+"/sbin/devb-loopback", "_bin/prp-os-addons/bin/devb-loopback")
                shutil.copyfile(path_loc+"/usr/lib/libz.so", "_bin/lib/libz.so")
                shutil.copyfile(path_loc+"/usr/lib/libz.so.2", "_bin/lib/libz.so.2")
                print("SOMEIP test:")
                shutil.copyfile(path_loc+"/usr/bin/netstat", "_bin/usr/bin/netstat")
                print("Memory and execution profiling:")
                shutil.copytree(path_loc+"/usr/lib/valgrind", "_bin/usr/lib/valgrind")
                shutil.copyfile(path_loc+"/usr/lib/librcheck.so.1", "_bin/usr/lib/librcheck.so.1")
                shutil.copyfile(path_loc+"/lib/libbacktrace.so.1", "_bin/lib/libbacktrace.so.1")
                shutil.copyfile(path_loc+"/usr/bin/valgrind", "_bin/usr/bin/valgrind")
                shutil.copyfile(path_loc+"/usr/bin/valgrind-di-server", "_bin/usr/bin/valgrind-di-server")
                shutil.copyfile(path_loc+"/usr/bin/valgrind-listener", "_bin/usr/bin/valgrind-listener")
                shutil.copyfile(path_loc+"/usr/bin/vgdb", "_bin/usr/bin/vgdb")
                # Need relative symlinks
                self.run("cd _bin/usr/lib && ln -s -r librcheck.so.1 librcheck.so")
                self.run("cd _bin/lib && ln -s -r libbacktrace.so.1 libbacktrace.so")

            else:
                raise Exception("QNX_TARGET value not exist for these settings")
        else:
            raise Exception("os Neutrino does not exist for these settings")


    def package(self):
        artifacts_folder = "_bin"
        self.copy("*", src=artifacts_folder, links=True)
        self.copy(pattern=f"deployment-ruleset-{self.name}.yaml", dst="integration", src=".", keep_path=False)

    def package_info(self):
        self.env_info.VRTE_PRP_OS_ADDONS = self.package_folder
