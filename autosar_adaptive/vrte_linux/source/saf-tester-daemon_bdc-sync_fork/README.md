# Introduction
The tester daemon is a daemon (service) which is temporarily deployed onto a target system and waits for incoming commands. Depending on how the daemon is started it will listen on TCP/IP for the commands or will provide a CLI (command line interface) on the user console.
The commands are executed by the daemon or are forwarded to special plugin libraries which were dynamically loaded and enhance the functionality of the daemon. Such plugin libraries typically have dedicated use cases and are provided in separate repositories. Multiple plugin libraries can be loaded and running concurrently. After a command is executed the result and the return code are transmitted back to the TCP/IP client application or are shown on the user console.

# Invoking the Daemon
The daemon is called rb_ted and can be called as follows:
 
`./rb_ted [-p <port number>] [-h] [-v] [--verbose <level>]`

- **-p \<port number\>** daemon is listening on TCP/IP port \<port number\> for incoming connections. If this option is not given, the program is started with the CLI activated. The CLI is connected to standard out and standard in channels of the user shell.
- **-h** shows the help information (available parameters and there meaning) and terminates the daemon.
- **-v** shows the daemon version information and terminates the daemon.
- **--verbose \<level\>** set the initial verbose level to \<level\>. \<level\> can be in the range from 0 to 255. The default level is 0, which means least verbosity.

# Working with the Daemon
The daemon understands the following commands:
- **0** terminates the daemon if a plugin mode is not entered. Otherwise, the plugin mode is left.
- **1 [\<plugin library name\> \<ID\>]** loads the plugin library with the file name \<plugin library name\> and assign the plugin ID \<ID\> to it when loaded successfully. This ID acts as an alias and must be used afterwards to interact with this plugin. A library can only be loaded once. A plugin ID can only be used by one loaded library. The library is search in the folders given by the environment variable LD_LIBRARY_PATH.
If the library name and the ID is not given, the CLI asks the user to enter this information.
\<ID\> shall have the syntax \[a-zA-Z\]\[a-zA-Z0-9\]\*.
- **2 [\<ID\>]** unloads the loaded plugin library with the plugin ID \<ID\>.
If the ID is not given, the CLI asks the user to enter this information.</br>
  - **Note** 
            Unload plug doesn't work as intended. More details available in Problem WI: https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/10513 
            
- **3 [\<ID\>]** shows the version information of the loaded plugin library with the plugin ID \<ID\>.
If the ID is not given, the CLI asks the user to enter this information.
- **10** does nothing. For test and debugging purposes.
- **11 \<config name\> \<config value\>** changes the configuration given by \<config name\> to the value given by \<config value\>. The configuration and configuration values supported are as follows:
  - **verbose \<level\>** set the verbosity level of the daemon to \<level\>. \<level\> can be in the range from 0 to 255. This overwrites the previously set level e.g. done by using the program parameter --verbose.
- **.** re-executes the last given command. Any information which is asked by the CLI due to an incompletely given command is not repeated.
- **\<plugin ID\>** enters the plugin mode of the plugin library with ID \<plugin ID\>. This command is only available if the appropriate plugin library is loaded.
- **\<plugin ID\>.\<plugin command\>** executes the command \<plugin command\> from the plugin library with ID \<plugin ID\>. For more details about this command, refer to the appropriate plugin library documentation. This command is only available when the plugin mode is entered.

# Building the Daemon
## Build Pre-requisites
- CMake (>= v3.8.2)
- Compiler: qcc/q++

## Build Instructions
1. Fetch the code from the repository.
2. > conan install . -pr:b=default -pr:h=<pathTo/build_tools_profile> -pr:h=<pathTo/domain_variant_profile> -u

   e.g. Linux MultiMedia variant: 
   > conan install . -pr:b=default -pr:h="../variant_config_sets_deploy/SystemVariants/PRP Class 1 QEMU Linux/MultiMedia/conan/build_tools_profile"  -pr:h="../variant_config_sets_deploy/SystemVariants/PRP Class 1 QEMU Linux/MultiMedia/conan/domain_variant_profile" -u
3. > conan build .
