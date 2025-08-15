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
import logging
import subprocess
import progressbar
import traceback
from traceback import print_exc
from kconfiglib import Kconfig, Symbol, MENU
from core_utils import get_module_config
from parse_env import env_setup

LOG_FORMAT = '%(asctime)s - %(filename)s - \
%(funcName)s -%(levelname)s - %(message)s'


class env_build(env_setup):
    def __init__(self, env_file_name="ENV_CONFIG_FILE"):
        super().__init__(env_file_name)

        time_stamp = dt.now().strftime("%Y%m%d-%H-%M")
        self.log_dir = os.path.join(self.env["output_log_dir"], time_stamp)
        self.src_topdir = self.env["hr_top_dir"]
        if not os.path.exists(self.src_topdir):
            print("src top dir not exists !")
            sys.exit(1)

        if self.env["ota_out_build"] in ['y']:
            return

        self.kconfig = self.env["src_device_common_dir"] + \
            "/kconfig_files/Kconfig"
        if not os.path.isfile(self.kconfig):
            print("Kconfig is not exists !")
            sys.exit(1)
        self._config = self.src_topdir + "/.config"
        if not os.path.isfile(self._config):
            print(".config is not exists !")
            sys.exit(1)


g_env = env_build()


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

    def __init__(self, name="", path="", conf=None):
        if name == "" or path == "" or conf is None:
            return None
        self.name = name  # module name
        self.path = path  # module path
        self.log_dir = "{}/{}".format(g_env.log_dir, self.path)  # log dirname
        self.depends = conf["depends"]  # module build depends lib
        self.conf = conf
        self.int = len(self.depends)
        self.out = []  # update by others
        self.event = Event()
        self.stop_early_sig = Event()
        self.start_time = 0
        self.state = 0
        self._state_lock = Lock()
        if self.int == 0:
            self.event.set()

        # set log handler
        logfile = "{}/{}.log".format(self.log_dir, name)
        logerrfile = "{}/{}.log".format(self.log_dir, name + "_err")

        self.logger = logging.getLogger(name)
        self.logger.setLevel(logging.DEBUG)

        os.makedirs(self.log_dir, exist_ok=True)
        self.log_fd = open(logfile, "w+")
        self.log_err_fd = open(logerrfile, "w+")

        formatter = logging.Formatter(LOG_FORMAT)
        self.handler = logging.StreamHandler(self.log_fd)
        self.handler.setFormatter(formatter)
        self.handler.setLevel(logging.INFO)
        self.logger.addHandler(self.handler)

        self.handler_err = logging.StreamHandler(self.log_err_fd)
        self.handler_err.setFormatter(formatter)
        self.handler_err.setLevel(logging.ERROR)
        self.logger.addHandler(self.handler_err)

    def __del__(self):
        self.debug("module {} is over ".format(self.name))
        self.handler.flush()
        self.handler.close()
        self.handler_err.close()
        self.logger.removeHandler(self.handler)
        self.logger.removeHandler(self.handler_err)
        self.log_fd.close()
        self.log_err_fd.close()

    def __getitem__(self, key):
        return self.conf[key]

    def __setitem__(self, key, val):
        self.conf[key] = val

    def keys(self):
        return self.conf.keys()

    def items(self):
        return self.conf.items()

    def debug(self, msg):
        self.logger.debug(msg)

    def info(self, msg):
        self.logger.info(msg)

    def warning(self, msg):
        self.logger.warning(msg)

    def error(self, msg):
        self.logger.error(msg)

    def critical(self, msg):
        self.logger.critical(msg)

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

    def __init__(self, modname, conf=None):
        self.sets = {}
        self.lists = []
        if conf:
            self.conf_d = conf
        else:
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
                else:
                    mod_path = attr['path']

                attr['depends'] = list(set(attr.get('depends', [])))
                node = module(name, mod_path, attr)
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
                else:
                    mod_path = attr['path']

                attr['depends'] = list(set(attr.get('depends', [])))
                self.sets[u] = module(u, mod_path, attr)
                if len(attr['depends']) == 0:
                    continue
                for v in attr['depends']:
                    Q.append(v)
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
    def __init__(self, bd, helper,
                 title={"ing": "compiling", "done": "compilation"}):
        self.cuu = None
        self.footer_present = False
        self.builder = bd
        self.helper = helper
        self.failed_mod = None
        self.title = title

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
            self.bar.setmessage("Currently {} {} tasks ({} of {})".
                                format(len(running_mods),
                                       self.title["ing"],
                                       self.helper.finish_task_num,
                                       self.helper.tasknumber_total))
        elif self.helper.finish_task_num == self.helper.tasknumber_total:
            self.bar.setmessage("Complete all {} tasks ({} of {})".
                                format(self.title["done"],
                                       self.helper.finish_task_num,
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


class paral:
    def __init__(self, modname, conf=None):
        self.lock = Lock()
        self.bd = builder(modname, conf)
        self.conf = conf
        self.helper = BuildHelper(self.bd.total_task)
        self.tf = TerminalFilter(self.bd, self.helper)
        self.futures = {}

    def _future_done(self, future):
        with self.lock:
            self.futures.pop(future)

    def __call__(self, operate="build"):
        if operate == 'print':
            self.bd.print_mod_path(modname)
            exit(0)
        os.chdir(g_env.src_topdir)
        thread_err = False
        with ThreadPoolExecutor(cpu_count()) as executor:
            for md in self.bd:
                future = executor.submit(self.do_action, md, operate)
                future.add_done_callback(self._future_done)
                self.futures.update({future: md})

            while ((len(self.futures) != 0) and
                   ((self.helper.running_mods) or
                    (self.helper.finish_task_num !=
                     self.helper.tasknumber_total))):
                time.sleep(0.25)
                self.helper.modsUpdate(self.tf)

            self.helper.modsUpdate(self.tf)
            self.tf.clearFooter()
            self.tf.finish()

            thread_err = (self.helper.finish_task_num !=
                          self.helper.tasknumber_total)
            if thread_err:
                raise ChildProcessError(
                    "Threads not properly spawned and executed!{} {}"
                    .format(self.helper.finish_task_num,
                            self.helper.tasknumber_total))

    def do_action(self, mod, operate="build"):
        if operate == "build":
            _operate = "all"
        else:
            _operate = "clean"

        mod.ready()

        try:
            mod.start_time = time.time()
            mod.update_state(self.helper.RUNNING)
            self.helper.modsHandler(mod)

            # Stop early no matter what operation is pending
            if mod.need_stop_early():
                return

            ret_code = self.action(mod, _operate)
            if ret_code == 0:
                for name in mod.out:
                    md = self.bd[name]
                    with self.lock:
                        md.int -= 1
                        if md.int == 0:
                            md.set()
                mod.update_state(BuildHelper.SUCCESS)
            else:
                mod.update_state(BuildHelper.FAILED)
                for name in self.bd.sets:
                    md = self.bd[name]
                    md.stop_early()

        except BaseException as e:
            print("paral build exception happen {}".format(e))
            traceback.print_exc()
            mod.update_state(BuildHelper.FAILED)
            for name in self.bd.sets:
                md = self.bd[name]
                md.stop_early()
        finally:
            return

        return

    # log_fd need by subprocess.Popen
    def action(self, mod, operate) -> int:
        mod.debug("orign mod - > {}".format(mod.name))
        mod.info("orign mod - > {}".format(mod.name))
        mod.warning("orign mod - > {}".format(mod.name))
        mod.error("orign mod - > {}".format(mod.name))
        mod.critical("orign mod - > {}".format(mod.name))
        time.sleep(1)
        return 0


class paral_bd(paral):
    def action(self, mod, operate) -> int:
        build_dir = "{}/{}/".format(g_env.src_topdir, mod.path)
        cmd = "exec "  # Use current process
        if mod.path.startswith("remote_pkg"):
            build_dir = g_env.src_topdir
            cmd += f"install_deb_pkg.sh {mod.name}"
            print("#####################################")
            print("cmd(install_deb_pkg.sh): {}".format(cmd))
            print("#####################################")
        elif os.path.exists("{}/build.sh".format(build_dir)):
            cmd += "./build.sh {}".format(operate)
            print("#####################################")
            print("build.sh in {}".format(build_dir))
            print("cmd(build.sh): {}".format(cmd))
            print("#####################################")
        elif os.path.exists("{}/Makefile".format(build_dir)):
            if operate == 'all' and os.environ.get('qnx', '').lower() == 'y':
                cmd += "make install {}".format(operate)
                print("#####################################")
                print("cmd(make install): {}".format(cmd))
                print("#####################################")
            else:
                cmd += "make {}".format(operate)
                print("#####################################")
                print("cmd(make): {}".format(cmd))
                print("#####################################")
        else:
            raise BaseException(
                    "compile scripts of {} is not exists !".format(mod.name))

        with subprocess.Popen(cmd, cwd=build_dir, shell=True,
                              stdout=mod.log_fd,
                              stderr=mod.log_err_fd, text=True) as done_proc:

            while (done_proc.poll() is None):
                if mod.need_stop_early():
                    done_proc.terminate()
                    done_proc.wait()
                time.sleep(0.25)
                continue
            if done_proc.returncode == 0:
                return 0
        return 1

if __name__ == '__main__':

    try:
        operate = sys.argv[1]
        modname = sys.argv[2]
        print("operate: {}, modname: {}".format(operate, modname))
    except IndexError:
        print("input arg* error")
        print("{} build all".format(sys.argv[0]))
        print("{} build <mod>".format(sys.argv[0]))
        print("{} print all".format(sys.argv[0]))
        print("{} print <mod>".format(sys.argv[0]))
        print("{} clean all".format(sys.argv[0]))
        print("{} clean <mod>".format(sys.argv[0]))
        sys.exit(1)

    pal = paral_bd(modname)
    pal(operate)
