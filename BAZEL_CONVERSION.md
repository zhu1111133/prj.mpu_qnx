# Bazel Conversion Status

This repository is not a single CMake project. The current build is orchestrated by `build.sh`, which sets up Conan and QNX-related environment state and then delegates into package-specific build logic. A direct one-shot Bazel rewrite would pull in vendor makefiles, QNX toolchains, packaging scripts, and install layouts all at once.

The initial Bazel conversion in this repository therefore follows a staged approach.

## Current Scope

The following Bazel pieces are now present:

- Root workspace files: `.bazelversion`, `.bazelrc`, `MODULE.bazel`, `WORKSPACE.bazel`, `BUILD.bazel`
- A host-buildable proof point: `//cmake/unit_test/ut_example/math:math` and `:math_test`
- A first product-package translation: `//system/security/keyinjection:keyinjection` and `:keyinject_app`
- Prebuilt SDK bindings for that package under `//chipcode/j6b_sdk:keyinjection_sdk`
- A migrated product-image slice for `ppj_fvg4` under `//chipcode/j6b_sdk:ppj_fvg4_images`
- A root-level convenience alias for the migrated customer-image slice: `//:ppj_fvg4`

## What Builds Today

The unit-test example is the slice intended to be buildable on a plain Linux host toolchain:

```sh
bazel test //cmake/unit_test/ut_example/math:math_test
```

This target has been validated successfully with Bazel on a Linux host toolchain.

The currently migrated `ppj_fvg4` image-packaging slice is also buildable on the Linux host because it reuses existing payload binaries and invokes the repository's image-packaging scripts rather than compiling QNX C/C++ code:

```sh
bazel build //chipcode/j6b_sdk:ppj_fvg4_images
bazel build //:ppj_fvg4
```

This image aggregate currently covers the migrated `static_config_*` and `MCU_*` image families.

Current status of the validated outputs:

- The `static_config` image flow reproduces the checked shell-built artifact byte-for-byte.
- The `MCU` image flow builds and emits the expected `.img` outputs through Bazel, but the checked artifact does not yet byte-match the existing shell-built output.

## What Still Needs QNX Toolchain Wiring

The `keyinjection` Bazel targets describe the package structure and dependencies, but they still rely on:

- QNX-compatible C/C++ toolchains
- The QNX sysroot and linker behavior
- Runtime and packaging semantics that are currently handled by the shell/CMake flow

That means these targets are structurally migrated, but not yet guaranteed to link in this container until a Bazel QNX toolchain is registered.

Current observed blocker when probing `//system/security/keyinjection:keyinject_app` on the host toolchain:

- The target reaches link time, but Bazel is invoking the host Linux linker against AArch64/QNX prebuilts from `chipcode/j6b_sdk`.
- The current failure is `unsupported ELF machine number 183`, which is the expected outcome until a matching Bazel QNX cross-toolchain is configured.

Current limitation of the migrated `ppj_fvg4` image slice:

- The aggregate target is not a full replacement for `./build.sh -P ppj_fvg4` yet.
- It currently packages only the migrated image families and depends on already-generated deploy JSON files under `chipcode/j6b_sdk/out/debug-qnx-64/target/deploy/img`.
- It does not yet generate all customer deliverables such as the remaining product images, recovery path outputs, symbol installation, or package assembly driven by the shell flow.

## Recommended Next Slices

1. Introduce a Bazel-managed QNX toolchain and execution config that matches the Conan-provisioned SDK.
2. Convert more isolated packages under `system/` and `boschadpter/packages/` to `cc_library` and `cc_binary` targets.
3. Expand `//:ppj_fvg4` to cover additional product-image families beyond `static_config_*` and `MCU_*`.
4. Replace the current dependency on pre-generated deploy JSON files with Bazel-generated image recipes.
5. Replace shell-driven package assembly with Bazel packaging rules only after native compilation is stable.
6. Move customer-variant selection from shell environment variables into Bazel build settings.

## Migration Pattern Used Here

- Start from small CMake libraries or apps with explicit sources.
- Keep vendor SDKs as prebuilts initially instead of rewriting them.
- Use one Bazel package per migrated component boundary.
- Separate host-testable slices from QNX-targeted slices.