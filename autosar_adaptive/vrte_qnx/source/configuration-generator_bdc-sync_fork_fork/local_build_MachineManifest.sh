#!/bin/bash
#./local_build_MachineManifest.sh system_variant_profiles/[^2.0.0]@vrte-ci/stable prp_class1_qnx_qemu_x86 VRTEonQNX ar-21-11
variant_config_set=$1
variant_id=$2
domain=$3
ARA_VERSION=$4


echo variant_config_set: ${variant_config_set}
echo variant_id: ${variant_id}
echo domain :${domain}

#conan install system_variant_profiles/2.6.5@vrte-ci/stable
conan install ${variant_config_set} --update -r vrte-sol-conan-snapshots-local

conan install conanfile-MachineManifest.py -pr:b default -pr:h _sys_variants/${variant_id}_${domain} -o variant=${variant_id} -o domain=${domain} -o ARA_VERSION=${ARA_VERSION} -g=virtualenv  --update -r vrte-sol-conan-snapshots-local
conan build conanfile-MachineManifest.py
conan info conanfile-MachineManifest.py

conan export-pkg conanfile-flatcfg-configuration.py skd1cob/baseline -pr:b=default -pr:h _sys_variants/${variant_id}_${domain} -o variant=${variant_id} -o domain=${domain} -o ARA_VERSION=${ARA_VERSION}

#conan install ${variant_config_set} -o package=pipeline --generator=deploy --install-folder=. --update -r vrte-rbdn-conan-all-virtual
#conan info conanfile-flatcfg-configuration.py -pr:b=default -pr:h system_variant_profiles/${variant_id}_${domain}/domain_profile -pr:h system_variant_profiles/${variant_id}_${domain}/build_profile_swe --json result.json

#conan install conanfile-MachineManifest.py -pr:b default -pr:h _sys_variants/${variant_id}_${domain} -o variant=${variant_id} -o domain=${domain} -o ARA_VERSION=${ARA_VERSION} -g=virtualenv
#conan build conanfile-MachineManifest.py
