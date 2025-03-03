#!/bin/bash
#./local_build_flatcfg.sh system_variant_profiles/[^2.0.0]@vrte-ci/stable prp_class1_linux_qemu_x86 VRTEonLinux ar-21-11
#./local_build_flatcfg.sh system_variant_profiles/[^2.0.0]@vrte-ci/stable prp_class1_qnx_qemu_x86 VRTEonQNX ar-21-11
#./local_build_flatcfg.sh system_variant_profiles/[^2.0.0]@vrte-ci/stable prp_class1_qnx_qemu_x86_qos VRTEonQNX ar-21-11
#./local_build_flatcfg.sh system_variant_profiles/[^2.0.0]@vrte-ci/stable prp_class1_qnx_qemu_x86_sec VRTEonQNX ar-21-11
#./local_build_flatcfg.sh system_variant_profiles/[^2.0.0]@vrte-ci/stable prp_class1_qnx_rcarh3 VRTEonQNX ar-21-11
#./local_build_flatcfg.sh system_variant_profiles/[^2.0.0]@vrte-ci/stable prp_class1_qnx_rcarh3_qos VRTEonQNX ar-21-11

variant_config_set=$1
variant_id=$2
domain=$3
ARA_VERSION=$4


echo variant_config_set: ${variant_config_set}
echo variant_id: ${variant_id}
echo domain :${domain}

#conan install system_variant_profiles/2.6.5@vrte-ci/stable
conan install ${variant_config_set} --update -r vrte-sol-conan-snapshots-local

conan install conanfile-flatcfg-configuration.py -pr:b default -pr:h _sys_variants/${variant_id}_${domain} -o variant=${variant_id} -o domain=${domain} -o ARA_VERSION=${ARA_VERSION} -g=virtualenv  --update -r vrte-sol-conan-snapshots-local

### TEST: installing the 10.17.0-develop version in conan cache for ARXML fixing -> to be commented out before merging
###       then update the version path(s) manually in the environment.sh.env file to use it in the build process
### conan install vrte_fs_processor_cli/10.17.0-develop@vrte-ci/develop
######################################################################################################################

conan build conanfile-flatcfg-configuration.py
#conan info conanfile-flatcfg-configuration.py

#conan export-pkg conanfile-flatcfg-configuration.py skd1cob/baseline -pr:b=default -pr:h _sys_variants/${variant_id}_${domain} -o variant=${variant_id} -o domain=${domain} -o ARA_VERSION=${ARA_VERSION}


#remove

#conan install ${variant_config_set} -o package=pipeline --generator=deploy --install-folder=. --update -r vrte-rbdn-conan-all-virtual
#conan info conanfile-flatcfg-configuration.py -pr:b=default -pr:h system_variant_profiles/${variant_id}_${domain}/domain_profile -pr:h system_variant_profiles/${variant_id}_${domain}/build_profile_swe --json result.json

#conan install conanfile-flatcfg-configuration.py -pr:b default -pr:h system_variant_profiles/${variant_id}_${domain}/domain_profile -pr:h system_variant_profiles/${variant_id}_${domain}/build_profile_swe -g=virtualenv
#conan build conanfile-flatcfg-configuration.py

