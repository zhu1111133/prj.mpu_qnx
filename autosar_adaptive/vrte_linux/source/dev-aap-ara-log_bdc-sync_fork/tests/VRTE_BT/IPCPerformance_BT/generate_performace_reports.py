#!/usr/bin/env python3
# ============================================================================
# C O P Y R I G H T
# ----------------------------------------------------------------------------
# Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ============================================================================

import matplotlib.pyplot as plt
from funtatoo import utils

CWD = str(utils.get_current_src_path())
DOMAIN = utils.get_target_info().domain


def generate_plot():
    batch, loops, real, user, system = [], [], [], [], []
    with open(f"{CWD}/files/performance_output.txt", encoding="utf-8") as file:
        lines = file.readlines()
        columns = []
        for line in lines:
            line = line.strip()
            line = line.replace("\t", " ")
            if line:
                columns = list(filter(None, line.split(" ")))
                if len(columns) != 10:
                    continue
                batch.append(int(columns[0].strip()))
                loops.append(int(columns[2].strip()))
                real.append(float(columns[4].strip()[:-1]))
                user.append(float(columns[6].strip()[:-1]))
                system.append(float(columns[8].strip()[:-1]) * 10)

    batch_loops = [batch * loops for batch, loops in zip(batch, loops)]
    plt.plot(batch_loops, real, label="real")
    plt.plot(batch_loops, user, label="user")
    plt.plot(batch_loops, system, label="system (* 10)")
    plt.xlabel("batch * loops", fontsize=12)
    plt.ylabel("seconds", fontsize=12)
    plt.title(f"Run on {DOMAIN} Qemu")
    plt.legend()
    plt.savefig(f"{CWD}/files/IPCPerformance_BT.png")


generate_plot()
