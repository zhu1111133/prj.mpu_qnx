#!/usr/bin/env python3
# -*- coding: utf-8 -*-
#
#   get_modules.py --- Description
#
#   Copyright (C) 2024, Schspa, all rights reserved.
#
#   This program is free software; you can redistribute it and/or modify
#   it under the terms of the GNU General Public License as published by
#   the Free Software Foundation; either version 2 of the License, or
#   (at your option) any later version.
#
#   This program is distributed in the hope that it will be useful,
#   but WITHOUT ANY WARRANTY; without even the implied warranty of
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#   GNU General Public License for more details.
#
#   You should have received a copy of the GNU General Public License
#   along with this program.  If not, see <http://www.gnu.org/licenses/>.
#

import os
import sys
import subprocess
import yaml

if __name__ == '__main__':
    build_top = os.getenv('HR_TOP_DIR', default=None)
    if build_top is None:
        print('Please run source & launch first', file=sys.stderr)
        sys.exit(1)

    import argparse
    parser = argparse.ArgumentParser()
    parser.add_argument("command", type=str, help="module command",
                        choices=['build_params'])
    parser.add_argument("--type", type=str, help="build type")
    args = parser.parse_args()

    if args.command != 'build_params':
        print('Not supported command', file=sys.stderr)
        sys.exit(2)

    status, projects = subprocess.getstatusoutput(
        '%s/.repo/repo/repo list -p' % (build_top))
    if status != 0:
        print('get respository list failed', file=sys.stderr)
        sys.exit(1)

    for project in projects.splitlines():
        cfg_file = os.path.join('%s/%s/.hb_modules.yaml' %
                                (build_top, project))
        if not os.path.exists(cfg_file):
            continue
        with open(cfg_file) as f:
            project_cfg = yaml.safe_load(f)
            base_attrs = project_cfg['attrs']
            if base_attrs['build_type'] != args.type:
                continue
            for k, attr in project_cfg['componments'].items():
                c_path = os.path.join(build_top, project, k)
                k_path = os.path.join(build_top, 'kernel')
                relative_path = os.path.relpath(c_path, k_path)
                if k == "":
                    k = os.path.basename(project)
                else:
                    k = os.path.basename(k)
                k = os.path.join(k, '')
                relative_path = os.path.join(relative_path, '')
                print(k, relative_path)
