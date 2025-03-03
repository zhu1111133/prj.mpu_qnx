# ================================================================================
# C O P Y R I G H T
# --------------------------------------------------------------------------------
# Copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy,
# use or distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
# ================================================================================

import matplotlib.pyplot as plt
import numpy as np

def plot_cons(fname, output_name):
    fig, ax = plt.subplots()

    data = np.genfromtxt(fname)

    ax.set_xlabel("Allocation size [bytes]")
    ax.set_ylabel("Max. nr. allocations")
    ax.set_xscale('log')
    ax.set_yscale('log')

    ax.scatter(data[:,0], data[:,1], label='Heap allocation')
    ax.scatter(data[:,0], data[:,2], label='Safe resource')

    # Plot vertical line at geometric mean of 128 and 256 so it is in the middle of both values on a logarithmic plot
    plt.axvline(np.sqrt(128*256))
    ax.text(13, 1, 'Small block allocator +\nLarge block allocator')
    ax.text(256, 1, 'Only\nLarge block allocator')
    plt.legend()

    plt.savefig(output_name)

def plot_max(fname, output_name):
    fig, ax = plt.subplots()

    data = np.genfromtxt(fname)

    ax.set_xlabel("Allocation size [bytes]")
    ax.set_ylabel("Largest possible allocation in bytes\nafter deallocating two elements")
    ax.set_xscale('log')
    ax.set_yscale('log')

    ax.scatter(data[:,0], data[:,3], label='Heap allocation')
    ax.scatter(data[:,0], data[:,4], label='Safe resource')

    plt.axvline(np.sqrt(128*256))

    plt.legend()

    plt.savefig(output_name)

def plot_overhead(fname, output_name):
    fig, ax = plt.subplots()

    data = np.genfromtxt(fname)

    ax.set_xlabel('Allocation request [bytes]')
    ax.set_ylabel('Actual number of bytes allocated')
    
    ax.plot(data[:,0], data[:,1], label='Heap allocator')
    ax.plot(data[:,0], data[:,2], label = 'Safe resource')
    ax.plot(data[:,0], data[:,0], label = 'Ideal allocator\nf(x) = x')

    ax.set_xscale('log')
    ax.set_yscale('log')
    plt.legend()
    plt.savefig(output_name)
