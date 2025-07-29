# Notes

## Install dependencies

```console
conan install -u "system_variant_profiles/[^=2.0.0, include_prerelease=True]@vrte-ci/stable"
conan install conanfile-e2e-test.py -u -pr:b=default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality
```

## Build 

```console
conan build conanfile-e2e-test.py 
```

 ## Run e2e-test

 ```console
python3 e2e-test/test_e2e.py
```
    
requires pytatoo version 0.6.7 or higher
