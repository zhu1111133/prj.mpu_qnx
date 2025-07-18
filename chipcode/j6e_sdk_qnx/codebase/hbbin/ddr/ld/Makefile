# To put more focus on warnings, be less verbose as default
# Use 'make V=1' to see the full commands
V ?= 1
ifeq ($(V),0)
	Q := @
else
	Q :=
endif

ifeq (${CPU},a78)
	PLAT := __aarch64__
else
	PLAT := __arm__
endif

-include ${OUTPUT}/include/config/auto.conf
srctree		:= ../

HOSTCC := gcc
HOST_CFLAGS := -P -DCONFIG_TEXT_BASE=$(CONFIG_TEXT_BASE) -DCONFIG_LD_LENGTH=$(CONFIG_LD_LENGTH) -D$(PLAT) -D__ASSEMBLY__
EXT_INCLUDE := -I ../include/boot -I $(CONFIG_EXT_INCLUDE)

%.ld: sigi_ddr_base.ld.S FORCE
	$(Q)$(HOSTCC) -E $< $(HOST_CFLAGS) $(EXT_INCLUDE) -o $@

PHONY += FORCE
FORCE:

.PHONY: $(PHONY)
