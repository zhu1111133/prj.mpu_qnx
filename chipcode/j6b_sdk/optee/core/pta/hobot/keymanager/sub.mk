global-incdirs-y += ../../../drivers/crypto/hsm/include/internal
global-incdirs-y += ../../../drivers/crypto/hsm/include/external
global-incdirs-y += ../../../drivers/crypto/hsm/ipc/inc
global-incdirs-y += ../../../drivers/crypto/hsm/ipc/cfg/$(PLATFORM_FLAVOR)
global-incdirs-y += ./
srcs-$(CFG_HB_HSM_KM) += hb_km_pta.c
