# docs development utils

To use the helper scripts, simply run the script in the repository root directory

```bash
$ ./docs/dev_utils/docker_build_command.sh
$ ./docs/dev_utils/view_in_browser.sh
$ ./docs/dev_utils/stop_view_in_browser.sh
```


Alternately dev_utils.env can be sourced

```bash
$ source dev_utils.env
```

The aliases have only the lifetime of the shell session. To add the aliases
when starting the bash shell, the aliases can be added to the ~/.bashrc file in your home
directory.
