global-incdirs-y += ../../drivers/crypto/hsm/include/internal
#global-incdirs-y += ../../drivers/crypto/hsm/include/external


subdirs-$(CFG_CRYPTO_HSM_SM9) += sm9
subdirs-$(CFG_CRYPTO_HSM_GMAC) += gmac
subdirs-$(CFG_CRYPTO_HSM_ECIES) += ecies

subdirs-$(CFG_HB_EFUSE) += efuse
subdirs-$(CFG_HB_AUTOSENSE) += autosense
subdirs-$(CFG_HB_LIFECYCLE) += lifecycle
subdirs-$(CFG_HB_HSM_UPDATE) += hsm_update
subdirs-$(CFG_HB_HSM_PROV) += hsm_prov
subdirs-$(CFG_HB_HOST_PROV) += host_prov
subdirs-$(CFG_HB_LOAD_HBM) += load_hbm
subdirs-$(CFG_HB_OTFCRC) += otfcrc
subdirs-$(CFG_HB_HSM_KM) += keymanager
subdirs-$(CFG_HOBOT) += hsm_errcode_trans
subdirs-$(CFG_HSMLOG) += hsm_log
subdirs-$(CFG_OPTEELOG) += optee_log
