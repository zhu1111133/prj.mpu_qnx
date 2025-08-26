
# VRTE GoogleTest library 

## Build

Example build for QNX platform

``` shell
conan install system_variant_profiles/[~2.10.20]@vrte-ci/stable --update
conan install . -pr:b default -pr:h _sys_variants/prp_class1_qnx_qemu_x86_VRTEonQNX.quality -u
conan build . 
```
Specify your variant by choosing the right file from the `_sys_variant` folder.


## Conan usage
Add googletest libraries to your conan build requirements. 

 ``` python
def build_requirements(self):
    self.build_requires("googletest-vrte/1.12.0@vrte-ci/stable", force_host_context=True)
```

Add googletest to your runtime dependencies in your test setup. JSPL will deploy the libraries to the target automatically. No manual copying of libaries is necessary.

``` python
ut_runtime_dependencies: List[str] = [
    "googletest-vrte/1.12.0@vrte-ci/stable"
]
```

