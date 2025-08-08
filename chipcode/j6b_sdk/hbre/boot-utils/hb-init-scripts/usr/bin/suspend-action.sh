#!/bin/bash
echo "System suspend at $(date)" >> /var/log/system-suspend.log

### GPU suspend workaround ###
rmmod_gpu_modules()
{
        rmmod mali_kbase
        rmmod mali_gpu_aw
        rmmod mali_gpu_resource_group
        rmmod mali_arbiter
        rmmod mali_gpu_partition_control
        rmmod mali_gpu_partition_config
        rmmod mali_gpu_assign
        rmmod mali_gpu_system
        rmmod mali_gpu_power
}

rmmod_gpu_modules
