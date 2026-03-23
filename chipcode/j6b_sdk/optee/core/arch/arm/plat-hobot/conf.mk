PLATFORM_FLAVOR ?= j6e

include core/arch/arm/cpu/cortex-armv8-0.mk

$(call force,CFG_ARM64_core,y)

$(call force,CFG_ARM_GICV3,y)
$(call force,CFG_GIC,y)

$(call force,CFG_LPAE_ADDR_SPACE_BITS,40)
$(call force,CFG_CORE_ARM64_PA_BITS,40)
$(call force,CFG_CORE_LARGE_PHYS_ADDR,y)

#$(call force,CFG_DT,n)
$(call force,CFG_CORE_DYN_SHM,n)
$(call force,CFG_16550_UART,y)
$(call force,CFG_SECURE_TIME_SOURCE_CNTPCT,y)
$(call force,CFG_WITH_ARM_TRUSTED_FW,y)

CFG_CORE_ASLR ?= n
CFG_WARN_INSECURE ?= n

$(call force,CFG_CRYPTO_WITH_CE,y)

CFG_WITH_STATS ?= y
$(call force, CFG_TEE_CORE_EMBED_INTERNAL_TESTS, y)
#CFG_ENABLE_EMBEDDED_TESTS ?= y

CFG_ENCRYPT_TA ?= y

CFG_USER_TA_TARGETS ?= ta_arm64
CFG_TEE_CORE_LOG_LEVEL ?= 2
CFG_TEE_TA_LOG_LEVEL ?= 2
CFG_TEE_BENCHMARK ?= n
CFG_CRYPTO_DRIVER_DEBUG ?= 1

CFG_HWRNG_PTA ?= y
CFG_HWRNG_QUALITY ?= 1024
CFG_CRYPTO_HSM_TRNG ?= y
CFG_OPTEELOG ?= y

$(call force,CFG_RPMB_FS,y)
$(call force,CFG_RPMB_WRITE_KEY,y)
#$(call force,CFG_CRYPTOLIB_NAME,mbedtls)
#$(call force,CFG_CRYPTOLIB_DIR,lib/libmbedtls)
# $(call force,CFG_RPMB_TESTKEY,y)
$(call force,CFG_REE_FS_ALLOW_RESET,y)

ifeq ($(shell expr $(CFG_TEE_CORE_LOG_LEVEL) \> 2), 1)
CFG_STACK_TMP_EXTRA ?= 2048
endif

ifeq ($(USE_MINI_HSM), true)
$(call force, CFG_USE_MINI_HSM, y)
$(call force,CFG_HOBOT,n)
$(call force,CFG_HB_MINILIFECYCLE,y)
CFG_HSM_CRYPTO_DRIVER ?= n
else
$(call force,CFG_HOBOT,y)
CFG_HSM_CRYPTO_DRIVER ?= y
$(call force,CFG_HB_MINILIFECYCLE,n)
endif

ifeq ($(TEE_CRYPTO_ENABLE), true)
$(call force, CFG_TEE_CRYPTO_ENABLE, y)
endif

CFG_CORE_HEAP_SIZE ?= 0x200000	#2MB

CFG_MMAP_REGIONS ?= 20

ifeq ($(PLATFORM_FLAVOR),j6p)

CFG_TEE_CORE_NB_CORE = 18
CFG_TEE_RAM_VA_SIZE := 0x600000                #6MB
#0x1002000000, 0x8000000
CFG_TZDRAM_START ?= 0xA2000000
CFG_TZDRAM_SIZE  ?= 0x03E00000
# SHM chosen arbitrary, in a way that it does not interfere
# with initial location of linux kernel, dtb and initrd.
CFG_SHMEM_START ?= 0xA5E00000
CFG_SHMEM_SIZE  ?= 0x04000000

#0xA4000000, 0x100000
CFG_IPCDRAM_START ?= 0xA9E00000
CFG_IPCDRAM_SIZE  ?= 0x200000
CFG_IPC_MCUSRAM_START ?= 0xCDF9000 #no use
CFG_IPC_MCUSRAM_SIZE  ?= 0x5000  #no use

CFG_HB_SM9_SUPPORT ?= y

endif

ifeq ($(PLATFORM_FLAVOR),j6e)
CFG_TEE_CORE_NB_CORE = 6

CFG_TEE_RAM_VA_SIZE := 0x600000		#6MB

CFG_TZDRAM_START ?= 0xA2000000
CFG_TZDRAM_SIZE  ?= 0x03E00000		#62M-32k

# SHM chosen arbitrary, in a way that it does not interfere
# with initial location of linux kernel, dtb and initrd.
CFG_SHMEM_START ?= 0xA5E00000
CFG_SHMEM_SIZE  ?= 0x04000000		#64M

#0xA4000000, 0x100000
CFG_IPCDRAM_START ?= 0xA9E00000
CFG_IPCDRAM_SIZE  ?= 0x200000		#2MB
CFG_IPC_MCUSRAM_START ?= 0xCDF9000  #no use
CFG_IPC_MCUSRAM_SIZE  ?= 0x5000  #no use

CFG_HB_SM9_SUPPORT ?= y

endif

ifeq ($(PLATFORM_FLAVOR),j6b)
CFG_TEE_CORE_NB_CORE = 6

CFG_TEE_RAM_VA_SIZE := 0x600000		#6MB

CFG_TZDRAM_START ?= 0x42A00000
CFG_TZDRAM_SIZE  ?= 0x01400000  	#20M

# SHM chosen arbitrary, in a way that it does not interfere
# with initial location of linux kernel, dtb and initrd.
CFG_SHMEM_START ?= 0x42010000
CFG_SHMEM_SIZE  ?= 0x9F0000  	        #10M-64K

CFG_IPCDRAM_START ?= 0x42000000
CFG_IPCDRAM_SIZE  ?= 0x00010000		#64KB

CFG_HB_SM9_SUPPORT ?= n

endif

CFG_NUM_THREADS ?= CFG_TEE_CORE_NB_CORE

# For hobot config
CFG_HOBOT ?= y
ifeq ($(CFG_HOBOT),y)
CFG_HB_EFUSE ?= y
CFG_HB_LIFECYCLE ?= y
CFG_HB_HSM_UPDATE ?= y
CFG_HB_HSM_PROV ?= y
CFG_HB_HOST_PROV ?= y
CFG_HB_AUTOSENSE ?= y
CFG_HB_LOAD_HBM ?= n
CFG_HB_OTFCRC ?= y
CFG_HB_HSM_KM ?= y
CFG_HSMLOG ?= y
CFG_SIGI_PM ?= y
endif
