# Experiences with SCA Wrapper and Astree

Astree is a static code analysis (SCA) tool in use for VRTE.

Basically, it has a

- server part, which somehow handles user requests
- client part, which executes user requests depending on a config file, a so called .dax file.

The client can run in GUI and console (headless) mode.

To get proper SCA results, you need a proper dax file.

Testing team created some SCA wrapper scripts.

Both astree and these wrappers are installed in *your local repo* when you do a docker install, namely in

* `_tools/astree`
* `_misc/sca-wrapper`

## Current dax file generation
Testing team provided a dax file generator which configures a project depending on some source file inputs and a max-severity setting.
This can be executed with:

`python3 _misc/sca-wrapper/astree_launcher/create_astree_config.py --min-severity=9 <root_dir, ./> <out_dir> <source folders...>`

This includes proper rules to check for MISRA and other SCA rules, but messes up the include paths of dependent files (at least locally).

However, astree also allows to use a compile_commands.json with which the includes are fine (also locally):

`alauncher -b --compilation-database-to-dax test.dax _build/compile_commands.json`

However the rules to check, some ASM workarounds, and the output format is not part of the dax file in that case.

Moreover, it includes the low-level #defines of GCC which don't match the expectations of the clang preprocessor of astree.
 
 For instance, the (std C++) macro ATOMIC_INT_LOCK_FREE can't be resolved.
 ## Execution

To locally run astree with a given SCA file, I did the following:

* Activate conan env, to have certain tool path set properly: `source activate.sh`
* Announce license server: `export AI_LICENSE=rb-lic-astree.de.bosch.com@42424`
* Launch server in background: `a3cserver -D _misc/sca-wrapper/server_data --server &`
* Launch sca in console mode: alauncher -b -s  localhost:38217 <dax file>

Don't forget to clean up, i.e. close local server, deactivate conan env.

The current best shot for a config is found in COM_astree_config_best_shot.dax.

### Make it pass

To make it pass:

* Use the provided .dax file, eventually modify if new files were added.
* Comment the entire parsing stuff in someip_config.cpp and the boost header include.
* Make sure all __CLANG_ATOMIC_INT_LOCK_FREE=2 are available in all compiler #defines.
* Execute with the above commands.

## Issues

IMHO, it would be nice to use the compile_commands.json, but one still needs the severity and default settings.
Also, COM json file is cluttered with test build information, which must be removed manually.
Moreover, the SCA tool has issues with some advanced compiler features used in the boost lib we're still using.

To get to a clean SCA with little maintenance:

* Separate core and test build in dedicated packages, use compile_commands.json from core build.
* Get rid of the boost library
* Use parts of the `create_astree_config.py` for severity and output config.
* Pressure SYS CT team to have a general fix for the ABI and compiler #defines
