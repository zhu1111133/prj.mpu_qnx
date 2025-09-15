Initial execution is also [documented in ticket](https://rb-tracker.bosch.com/tracker08/browse/MPCGIV-1282?focusedId=9270120&page=com.atlassian.jira.plugin.system.issuetabpanels:comment-tabpanel#comment-9270120)

# How to build
To generate SDK package run build as documented [here](https://rb-tracker.bosch.com/tracker08/browse/MPCGIV-598?focusedId=9166072&page=com.atlassian.jira.plugin.system.issuetabpanels:comment-tabpanel#comment-9166072).<br>
1. Build is executed from terminal (not in DevContainer as not completely set up).<br>
--> absolute symbolic links are created based on local file system <br>
2. Replace absolute symbolic links by relative links<br>
--> command executed from terminal in folder `chipcode/j6e_sdk/out/debug-gcc_12.2-64/hbrootfs/include`):<br>
--> command: `find . -type l -exec ln -sfr {} . \;`
# Generate and upload Conan packages
To generate and upload Conan packages use Conan installation in MPU DevContainer
1. Set new version number in conanfile_sdk.py
2. Execute: `./make_sdk_package.sh`
3. Upload packages: `conan upload -r mpc4-conan-temp-local --all J6ESDK/9.3.0@horizon/release`

