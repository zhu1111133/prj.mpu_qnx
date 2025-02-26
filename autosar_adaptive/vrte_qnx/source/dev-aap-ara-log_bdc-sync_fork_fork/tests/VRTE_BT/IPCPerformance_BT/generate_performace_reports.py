#!/usr/bin/env python3
# ============================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------------------
# (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
#
# The reproduction, distribution and utilization of this file as
# well as the communication of its contents to others without express
# authorization is prohibited. Offenders will be held liable for the
# payment of damages. All rights reserved in the event of the grant
# of a patent, utility model or design.
# ============================================================================================

import matplotlib.pyplot as plt
import testkit

CWD = str(testkit.get_current_src_path())
DOMAIN = testkit.get_target_info().domain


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
