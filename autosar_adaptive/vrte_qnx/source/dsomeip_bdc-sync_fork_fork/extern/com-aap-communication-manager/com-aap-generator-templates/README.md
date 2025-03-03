# Introduction 
This repository contains the template files for the proxy/skeleton-generator.
The generator is part of the “vrte_fs_proccessor_cli”.
It generates the communication interfaces for customer created applications. These interfaces handle the connection between the customer application and the VRTE-platform, thus enabling the customer application to communicate over the VRTE-platform

The template files are written in programming language called “Apache Freemarker”. For reference see https://freemarker.apache.org/. 
Each template file serves as the basis for one specific C++ file.


# Editing 
Freemarker template files use the ending: ".ftl" .
They can be edited with any text editor.
Editor programms with plugins for for Apache Freemarker:
- Visual Studio Code (-> install plugin "FreeMarker")
- VRTE Adaptive Studio (-> support preinstalled)

# Build and Test
- **Build an application (e.g. com-integrationtests)**
    Conan is used to build the Software. 
    More information about the usage of Conan is available here:
    https://inside-docupedia.bosch.com/confluence/display/VRTE/User+Guide+-+Build+with+Conan+and+Cmake+on+developers+machine.
    0.  Check out the dependencies using the command "conan install <reference_to_the_corresponding_profile>"
        e.g. 
            conan install "system_variant_profiles/[^2.0.0]@vrte-ci/stable"
            conan install conanfile.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQnx.quality -o:b
    1.  Provide the changed template files to the vrte_fs_proccessor_cli
        ==> Copy the changed template files into the template folder of the proxy/skeleton-generator:
            
            [Path to the repository]\com-aap-generator-templates\
                    
    2.  (OPTIONAL):  Sometimes it is neccessary to generate proxy and skeleton files seperately (e.g. with VRTE Adaptive Studio) and use it in the COM repository. This can occur if another ftl-version as the one used in COM repository shall be used.                        
    3.  Execute the the build script of your application
        Check how to build the application in the Conan-Documentation mentioned before.
        (e.g. conan build .)
    4.  Run your application and check if it works as expected. 
    5.  (OPTIONAL): Check network traffic with Wireshark
