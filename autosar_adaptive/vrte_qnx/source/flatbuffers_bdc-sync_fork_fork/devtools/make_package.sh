#!/bin/bash
conan build conanfile.py
conan package conanfile.py 
conan export-pkg -f conanfile.py flatbuffers/9.9.9@local/stable

echo "Now change the version number in conanfile.py like this:"
echo "       self.build_requires("
echo "           \"flatbuffers/9.9.9@local/stable\", force_host_context=True"
echo "        )"