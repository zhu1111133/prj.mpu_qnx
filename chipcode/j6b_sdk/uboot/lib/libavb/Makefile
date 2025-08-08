# SPDX-License-Identifier: GPL-2.0+
#
# (C) Copyright 2017 Linaro Limited

obj-$(CONFIG_$(SPL_)LIBAVB) += avb_chain_partition_descriptor.o avb_cmdline.o
obj-$(CONFIG_$(SPL_)LIBAVB) += avb_crypto.o avb_footer.o avb_hashtree_descriptor.o
obj-$(CONFIG_$(SPL_)LIBAVB) += avb_property_descriptor.o
obj-$(CONFIG_$(SPL_)LIBAVB) += avb_slot_verify.o avb_util.o avb_version.o
obj-$(CONFIG_$(SPL_)LIBAVB) += avb_descriptor.o avb_hash_descriptor.o
obj-$(CONFIG_$(SPL_)LIBAVB) += avb_kernel_cmdline_descriptor.o avb_rsa.o avb_sha512.o
obj-$(CONFIG_$(SPL_)LIBAVB) += avb_sysdeps_posix.o avb_vbmeta_image.o
ifdef CONFIG_AVB_SHA256_NEON
obj-$(CONFIG_AVB_SHA256_NEON) += avb_sha256_neon.o sha256-armv8-neon.o
else
obj-$(CONFIG_LIBAVB) += avb_sha256.o
endif

ccflags-y := -DAVB_COMPILATION
ccflags-y += -DUNROLL_LOOPS
