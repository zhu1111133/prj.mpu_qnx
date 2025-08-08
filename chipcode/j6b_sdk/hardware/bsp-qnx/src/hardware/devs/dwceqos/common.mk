ifndef QCONFIG
QCONFIG=qconfig.mk
endif
include $(QCONFIG)

INTERFACE_PREFIX="dwceqos"

define PINFO
PINFO DESCRIPTION=Driver for Synopsys dwc_ether_qos GMAC Ethernet Controller
endef

SRCS = dwceqos.c

DIRNAME=$(notdir $(CURDIR))

ifeq ($(findstring aarch64,$(DIRNAME)),aarch64)
SRCS += dwceqos_mmio.c imx_ccm.c imx93_clk.c imx8mp_clk.c dwceqos_ptp.c hobotj6x_xpcs.c
CCFLAGS += -DDWCEQOS_PTP_SUPPORT
endif

ifeq ($(findstring x86_64,$(DIRNAME)),x86_64)
SRCS += dwceqos_pci.c
CCFLAGS += -DDWCEQOS_PCI_SUPPORT
endif
include devs/devs.mk
