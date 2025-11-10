incdirs-y += include/external
incdirs-y += include/internal
incdirs-y += ./ipc/inc
incdirs-y += ./ipc/cfg/$(PLATFORM_FLAVOR)

srcs-y += hsm_drv.c
subdirs-y += km
subdirs-y += ipc
subdirs-$(CFG_CRYPTO_HSM_AEAD) += aead
subdirs-$(CFG_CRYPTO_HSM_AKCIPHER) += akcipher
subdirs-$(CFG_CRYPTO_HSM_MD) += md
subdirs-$(CFG_CRYPTO_HSM_SKCIPHER) += skcipher
subdirs-y += common
#subdirs-$(CFG_HSMLOG) += log
subdirs-$(CFG_CRYPTO_HSM_TRNG) += trng
