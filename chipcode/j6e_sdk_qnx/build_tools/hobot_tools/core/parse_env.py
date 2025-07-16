#!/usr/bin/env python3
import os
import sys
import json
import re


class env_setup():
    """
    @description: export envrionment var
    ---------
    @param: None
    -------
    @Returns: None
    -------
    """

    def __init__(self, env_conf="ENV_CONFIG_FILE") -> None:
        if isinstance(env_conf, dict):
            self.env = env_conf
        else:
            if os.path.exists(env_conf):
                env_file = env_conf
            else:
                env_file = os.path.expandvars(os.getenv(env_conf))

            with open(env_file, "r") as f:
                self.env = json.load(f)

        self.parse_env(self.env)

    def parse_env(self, conf):
        if not isinstance(conf, dict):
            return

        basename_prog = re.compile(r'\${basename\s+(\w+)}')
        basename_fun = lambda mh: os.path.basename(os.getenv(mh.group(1), ""))
        for key, val in conf.items():
            if isinstance(val, str):
                tmp = re.sub(basename_prog, basename_fun, val)
                tmp = os.path.expandvars(tmp)
                conf[key] = tmp
            if isinstance(val, dict):
                self.parse_env(val)

    def __getitem__(self, key):
        return self.env[key]

    def __setitem__(self, key, val):
        self.env[key] = val

    def get(self, key, val):
        return self.env.get(key, val)

    def __call__(self):
        for key, val in self.env.items():
            print("{} -> {}".format(key, val))


if __name__ == '__main__':
    env = env_setup(sys.argv[1])
    env()

