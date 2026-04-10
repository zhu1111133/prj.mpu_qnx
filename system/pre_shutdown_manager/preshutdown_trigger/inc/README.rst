preShutdownEvents conan packaging
=============================

Whenever there is an update on the preShutdownEvents code a new package should be created.

Steps:
 1. Commit the code
 2. Update the version in conanfile.py
 3. Cleanup your cache for other preShutdownEvents packages: ``conan remove preShutdownEvents/*@acp/develop``
 4. Build the packages for all variants: ``conan create . acp/develop``
 5. Upload packages: ``conan upload -r=acp-conan-temp preShutdownEvents/*@acp/develop --all``
 6. Update the requirements of all packages using preShutdownEvents with the new version.
 7. Build and test you variant
 8. Commit and push

.. rubric:: Notes

Do NOT upload intermediate, development test version. Only upload when you are done with your package.

Do NOT upload new packages using the same version as already in Artifactory.
