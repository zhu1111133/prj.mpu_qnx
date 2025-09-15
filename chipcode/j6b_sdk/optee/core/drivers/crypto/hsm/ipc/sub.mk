incdirs-y += ../include/external
incdirs-y += ../include/internal

incdirs-y += ./inc
incdirs-y += ./cfg/$(PLATFORM_FLAVOR)

#srcs-y += drv_hsm_msg.c
srcs-y += hsm_ipc_service.c
srcs-y += hsm_crypto_ipc.c
srcs-y += src/Ipc.c
srcs-y += src/Ipc_Irq.c
srcs-y += src/Ipc_Lld.c
srcs-y += src/Ipc_Lld_Ip.c
srcs-y += src/Ipc_Lld_Shm.c
srcs-y += src/Ipc_Lld_Queue.c
srcs-y += cfg/$(PLATFORM_FLAVOR)/Ipc_Cfg.c
