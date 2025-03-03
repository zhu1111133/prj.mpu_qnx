#!/usr/bin/env python3
import os
import sys
from concurrent.futures import ThreadPoolExecutor
from multiprocessing import Lock, cpu_count
from threading import Event
from datetime import datetime as dt
import json
import signal
import time
import subprocess
import progressbar
from traceback import print_exc
from kconfiglib import Kconfig, Symbol, MENU
from core_utils import get_module_config


class env_setup:

    def __init__(self):
        self.src_topdir = os.getenv('HR_TOP_DIR')
        if not os.path.exists(self.src_topdir):
            print("src top dir not exists !")
            sys.exit(1)
        self.kconfig = os.getenv('SRC_DEVICE_COMMON_DIR') + \
            "/kconfig_files/Kconfig"
        if not os.path.isfile(self.kconfig):
            print("Kconfig is not exists !")
            sys.exit(1)
        self._config = self.src_topdir + "/.config"
        if not os.path.isfile(self._config):
            print(".config is not exists !")
            sys.exit(1)
        time_stamp = dt.now().strftime("%Y%m%d-%H-%M")
        self.log_dir = os.path.join(os.getenv('OUTPUT_LOG_DIR'), time_stamp)


g_env = None


class BBProgress(progressbar.ProgressBar):
    def __init__(self, msg, maxval, widgets=None, extrapos=-1,
                 resize_handler=None):
        self.msg = msg
        self.extrapos = extrapos
        if not widgets:
            widgets = [progressbar.Percentage(), ' ', progressbar.Bar(), ' ',
                       progressbar.ETA()]
            self.extrapos = 4

        if resize_handler:
            self._resize_default = resize_handler
        else:
            self._resize_default = signal.getsignal(signal.SIGWINCH)
        progressbar.ProgressBar.__init__(
            self, maxval, [self.msg + ": "] + widgets, fd=sys.stdout)

    def _handle_resize(self, signum=None, frame=None):
        progressbar.ProgressBar._handle_resize(self, signum, frame)
        if self._resize_default:
            self._resize_default(signum, frame)

    def finish(self):
        progressbar.ProgressBar.finish(self)
        if self._resize_default:
            signal.signal(signal.SIGWINCH, self._resize_default)

    def setmessage(self, msg):
        self.msg = msg
        self.widgets[0] = msg

    def setextra(self, extra):
        if self.extrapos > -1:
            if extra:
                extrastr = str(extra)
                if extrastr[0] != ' ':
                    extrastr = ' ' + extrastr
            else:
                extrastr = ''
            self.widgets[self.extrapos] = extrastr

    def _need_update(self):
        # We always want the bar to print when update() is called
        return True


class module:

    def __init__(self, name="", path="", depends=[]):
        if name == "" or path == "":
            return None
        self.name = name  # module name
        self.path = path  # module path
        self.log_dir = "{}/{}".format(g_env.log_dir, self.path)  # log dirname
        self.depends = depends  # module build depends lib
        self.int = len(depends)
        self.out = []  # update by others
        self.event = Event()
        self.stop_early_sig = Event()
        self.start_time = 0
        self.state = 0
        self._state_lock = Lock()
        if self.int == 0:
            self.event.set()

    def ready(self):
        while not self.event.is_set():
            if self.stop_early_sig.is_set():
                break
            self.event.wait(1)

    def set(self):
        self.event.set()

    def need_stop_early(self):
        return self.stop_early_sig.is_set()

    def stop_early(self):
        self.stop_early_sig.set()

    def update_state(self, new_state):
        with self._state_lock:
            self.state = new_state


class BuildHelper:
    PANDING = 0
    RUNNING = 1
    SUCCESS = 2
    FAILED = 3
    PAUSE = 4

    def __init__(self, tasknumber_total):
        self.running_tasks = {}
        self.running_mods = []
        self.finish_task_num = 0
        self.tasknumber_total = tasknumber_total
        self._handler_lock = Lock()

    def modsHandler(self, mod):
        with self._handler_lock:
            if mod.state == self.RUNNING:
                self.running_tasks[mod.name] = mod
                self.running_mods.append(mod)
            elif mod.state == self.SUCCESS:
                del self.running_tasks[mod.name]
                self.running_mods.remove(mod)
                self.finish_task_num += 1
            elif mod.state == self.FAILED:
                self.running_tasks.clear()
                self.running_mods = []
            else:
                return False
            return True

    def modsUpdate(self, tf):
        for mod in self.running_mods[::-1]:
            if mod.state == BuildHelper.SUCCESS:
                self.modsHandler(mod)
            if mod.state == BuildHelper.FAILED:
                self.modsHandler(mod)
                tf.failed_mod = mod
                tf.print_mod_log()
            tf.updateFooter()


class builder:

    def __init__(self, modname):

        self.sets = {}
        self.lists = []
        self.conf_d = get_module_config(g_env.kconfig, g_env._config)
        self.get_depends(modname)

        for name, md in self.sets.items():
            for nm, md1 in self.sets.items():
                if name in md1.depends:
                    md.out.append(nm)
        if not self.toposort():
            print("Error: Dependency ring exists")
            sys.exit(1)
        self.total_task = len(self.lists)
        self.lists = self.lists[::-1]

    def get_depends(self, modname):
        if ((modname == "all") or (modname == "hbre")):
            for name, attr in self.conf_d.items():
                if ((attr.get('skip_build', None)) and attr['skip_build']):
                    continue
                if (modname == "hbre"):
                    if ((attr.get('path', None)) and
                       (modname not in attr['path'])):
                        continue
                if (attr.get('use_prebuilt', None) and
                        attr['use_prebuilt'] == 'y'):
                    mod_path = "remote_pkg/" + name
                    if attr.get('depends', None):
                        attr['depends'] = list(set(attr['depends']))
                        node = module(name, mod_path, attr['depends'])
                    else:
                        node = module(name, mod_path, [])
                else:
                    if attr.get('depends', None):
                        attr['depends'] = list(set(attr['depends']))
                        node = module(name, attr['path'], attr['depends'])
                    else:
                        node = module(name, attr['path'], [])
                self.sets[name] = node
        elif modname in self.conf_d:
            Q = [modname]
            while Q:
                u = Q.pop()
                if u in self.sets:
                    continue
                attr = self.conf_d[u]
                if (attr.get('use_prebuilt', None) and
                        attr['use_prebuilt'] == 'y'):
                    mod_path = "remote_pkg/" + modname
                    if attr.get('depends', None):
                        attr['depends'] = list(set(attr['depends']))
                        self.sets[u] = module(u, mod_path, attr['depends'])
                        for v in attr['depends']:
                            Q.append(v)
                    else:
                        self.sets[u] = module(u, mod_path, [])
                        continue
                else:
                    if attr.get('depends', None):
                        attr['depends'] = list(set(attr['depends']))
                        self.sets[u] = module(u, attr['path'], attr['depends'])
                        for v in attr['depends']:
                            Q.append(v)
                    else:
                        self.sets[u] = module(u, attr['path'], [])
                        continue
        else:
            print(f"ERROR: {modname} not in:")
            self.print_mod_path('all')
            print(f"Module \"{modname}\" Cannot be Found! Abort!")
            sys.exit(1)

    def toposort(self):
        in_degrees = dict((u, 0) for u in self.sets)
        num = len(in_degrees)
        for u in self.sets:
            for v in self.sets[u].depends:
                in_degrees[v] += 1
        Q = [u for u in in_degrees if in_degrees[u] == 0]
        while Q:
            u = Q.pop()
            self.lists.append(self.sets[u])
            for v in self.sets[u].depends:
                in_degrees[v] -= 1
                if in_degrees[v] == 0:
                    Q.append(v)
        if len(self.lists) == num:
            return True
        else:
            return False

    def print_mod_path(self, cur_mod):
        if (cur_mod == "all"):
            print("Available modules:")
            for name, attr in self.conf_d.items():
                mod_path = attr["path"] if 'path' in attr else "N/A"
                print(f"\tModule: {name}, Path: {mod_path}")
        elif cur_mod in self.conf_d:
            cur_mod_info = self.conf_d[cur_mod]
            mod_path = cur_mod_info['path'] \
                if 'path' in cur_mod_info else "N/A"
            print(f"\tModule: {cur_mod}, Options:")
            mod_builder = builder(cur_mod)
            for key, val in cur_mod_info.items():
                print(f"\t\t{key}: {val}")
                if key == "depends":
                    cur_mod_dep_list = []
                    for dep_item in mod_builder.lists:
                        cur_mod_dep_list.append(dep_item.name)
                    print(f"\t\tfull_depends: {'->'.join(cur_mod_dep_list)}")
        else:
            print(f"{cur_mod} is NOT configured in Build!")

    def __iter__(self):
        return iter(self.lists)

    def __getitem__(self, name):
        return self.sets[name]


class TerminalFilter(object):
    def __init__(self, bd, helper):
        self.cuu = None
        self.footer_present = False
        self.builder = bd
        self.helper = helper
        self.failed_mod = None

        self.bar = BBProgress(msg="Running tasks (0 of %s)" %
                              self.builder.total_task,
                              maxval=self.builder.total_task)
        self.bar.start()
        try:
            import curses
        except ImportError:
            sys.exit(
                "FATAL: The knotty ui could not load the \
                    required curses python module.".replace("  ", ''))

        self.curses = curses
        try:
            curses.setupterm()
            self.ed = curses.tigetstr("ed")
            if self.ed:
                self.cuu = curses.tigetstr("cuu")
        except Exception:
            print("CUU Initialization Failed!")
            print_exc()
            self.cuu = None

    def print_mod_log(self):
        self.clearFooter()
        logfile = "{}/{}_err.log".format(self.failed_mod.log_dir,
                                         self.failed_mod.name)
        if not os.path.exists(logfile):
            print("{} not exists".format(logfile))
            sys.exit(1)
        print('\033[1;31m{} compile failed\033[0m'.format(
            self.failed_mod.name))
        with open(logfile, 'r') as f:
            print(f.read(), end='')
        sys.exit(1)

    def clearFooter(self):
        if self.footer_present:
            lines = self.footer_present
            sys.stdout.buffer.write(self.curses.tparm(self.cuu, lines))
            sys.stdout.buffer.write(self.curses.tparm(self.ed))
            sys.stdout.flush()
        self.footer_present = False

    def updateFooter(self):
        if not self.cuu:
            return
        running_mods = self.helper.running_mods
        if self.footer_present:
            self.clearFooter()
        if self.helper.finish_task_num < self.helper.tasknumber_total:
            self.bar.setmessage("Currently {} compiling tasks ({} of {})".
                                format(len(running_mods),
                                       self.helper.finish_task_num,
                                       self.helper.tasknumber_total))
        elif self.helper.finish_task_num == self.helper.tasknumber_total:
            self.bar.setmessage("Complete all compilation tasks ({} of {})".
                                format(self.helper.finish_task_num,
                                       self.helper.tasknumber_total))
        self.bar.update(self.helper.finish_task_num)
        print('')
        lines = 0
        cur_time = time.time()
        for mod in running_mods:
            print("%s: %s - %.2fs" %
                  (lines, mod.name, cur_time - mod.start_time))
            lines += 1
        self.footer_present = lines + 1

    def finish(self):
        self.bar.finish()


def build_action(mod, bd, operate, helper):
    if mod.log_dir is None:
        log_dir = "{}/{}".format(g_env.log_dir, mod.path)
    else:
        log_dir = mod.log_dir
    log_fd = None
    log_err_fd = None

    if operate == "build":
        _operate = "all"
    elif operate == "clean":
        _operate = "clean"

    mod.ready()

    try:
        logfile = "{}/{}.log".format(log_dir, mod.name)
        logerrfile = "{}/{}.log".format(log_dir, mod.name + "_err")

        if not os.path.exists(log_dir):
            try:
                os.makedirs(log_dir)
            except FileExistsError:
                pass
        log_fd = open(logfile, "w+")
        log_err_fd = open(logerrfile, "w+")

        mod.start_time = time.time()
        mod.update_state(helper.RUNNING)
        helper.modsHandler(mod)

        build_dir = "{}/{}/".format(g_env.src_topdir, mod.path)
        cmd = "exec "  # Use current process
        module = ["hardware", "external", "viotool", "hbre", "qualitytest", "samples", "provision_tool"]
        if mod.path.startswith("remote_pkg"):
            build_dir = g_env.src_topdir
            cmd += f"install_deb_pkg.sh {mod.name}"
        elif os.path.exists("{}/build.sh".format(build_dir)):
            cmd += "./build.sh {}".format(_operate)
        elif os.path.exists("{}/Makefile".format(build_dir)):
            if any(sub in format(build_dir) for sub in module):
                cmd += "make install {}".format(_operate)
            else:
                cmd += "make {}".format(_operate)
        else:
            log_err_fd.write(
                "compile scripts of dir \"{}\" is not exists !"
                .format(build_dir))
            raise BaseException(
                "compile scripts of dir {} is not exists !".format(build_dir))

        # Stop early no matter what operation is pending
        if mod.need_stop_early():
            return

    except BaseException as e:
        log_err_fd.write(e + '\n')
        mod.update_state(BuildHelper.FAILED)
        for name in bd.sets:
            md = bd[name]
            md.stop_early()
        if log_fd is not None:
            log_fd.close()
        if log_err_fd is not None:
            log_err_fd.close()
        return

    with subprocess.Popen(cmd, cwd=build_dir, shell=True,
                          stdout=log_fd,
                          stderr=log_err_fd, text=True) as done_proc:

        while (done_proc.poll() is None):
            if mod.need_stop_early():
                done_proc.terminate()
                done_proc.wait()
            time.sleep(0.25)
            continue

        if done_proc.returncode == 0:
            for name in mod.out:
                md = bd[name]
                with lock:
                    md.int -= 1
                    if md.int == 0:
                        md.set()
            mod.update_state(BuildHelper.SUCCESS)
        else:
            mod.update_state(BuildHelper.FAILED)
            for name in bd.sets:
                md = bd[name]
                md.stop_early()

    if log_fd is not None:
        log_fd.close()
    if log_err_fd is not None:
        log_err_fd.close()


if __name__ == '__main__':

    try:
        operate = sys.argv[1]
        modname = sys.argv[2]
    except IndexError:
        print("input arg* error")
        print("{} build all".format(sys.argv[0]))
        print("{} build <mod>".format(sys.argv[0]))
        print("{} print all".format(sys.argv[0]))
        print("{} print <mod>".format(sys.argv[0]))
        print("{} clean all".format(sys.argv[0]))
        print("{} clean <mod>".format(sys.argv[0]))
        sys.exit(1)

    lock = Lock()
    g_env = env_setup()
    os.chdir(g_env.src_topdir)
    bd = builder(modname)
    if operate == 'print':
        bd.print_mod_path(modname)
        exit(0)
    helper = BuildHelper(bd.total_task)
    tf = TerminalFilter(bd, helper)
    futures = {}

    def _future_done(future):
        with lock:
            futures.pop(future)

    thread_err = False
    with ThreadPoolExecutor(cpu_count()) as executor:
        for md in bd:
            future = executor.submit(build_action, md, bd, operate, helper)
            future.add_done_callback(_future_done)
            futures.update({future: md})

        while ((len(futures) != 0) and
               ((helper.running_mods) or
                (helper.finish_task_num != helper.tasknumber_total))):
            time.sleep(0.25)
            helper.modsUpdate(tf)

        helper.modsUpdate(tf)
        tf.clearFooter()
        tf.finish()

        thread_err = (helper.finish_task_num != helper.tasknumber_total)
        if thread_err:
            raise ChildProcessError(
                "Threads not properly spawned and executed!")
    sys.exit(0)
