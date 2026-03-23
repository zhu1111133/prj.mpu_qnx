incdirs-y += ../include/external
incdirs-y += ../include/internal

srcs-y += hsm_akcipher_internal.c
srcs-y += hsm_ecc_drv.c
srcs-y += hsm_ed25519_drv.c
srcs-y += hsm_rsa_drv.c
srcs-$(CFG_CRYPTO_DRV_SM9) += hsm_sm9_drv.c
srcs-y += hsm_x25519_drv.c