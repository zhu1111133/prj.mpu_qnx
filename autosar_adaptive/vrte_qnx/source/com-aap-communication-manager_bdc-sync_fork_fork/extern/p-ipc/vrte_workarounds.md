# List of workarounds to make PIPC build with VRTE dependencies

Just a list to remember these and check them out later...

- LANGUAGES setting in cmake had to be fixed to CXX only, otherwise CTC doesn't build because an incompatible flag -faligned-new comes from somewhere
- Tests requiring CAP_SETUID capabilities had to be deactivated
- CTC coverage hacked into pipc_add_test_single. We need to think about how we want to integrate this better. First idea: Get the library instrumented and not the test executables..
- 