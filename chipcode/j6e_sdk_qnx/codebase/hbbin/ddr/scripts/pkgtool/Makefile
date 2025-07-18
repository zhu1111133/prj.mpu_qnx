# To put more focus on warnings, be less verbose as default
# Use 'make V=1' to see the full commands
V ?= 0
ifeq ($(V),1)
  quiet =
  Q =
else
  quiet=quiet_
  Q = @
endif

squote  := '
HOSTCC := gcc
CFLAGS := 
objs   := fill_img
clean-files := $(objs)

all: $(objs);
# Find any prerequisites that is newer than target or that does not exist.
# PHONY targets skipped in both cases.
any-prereq = $(filter-out $(PHONY),$?) $(filter-out $(PHONY) $(wildcard $^),$^)

# Execute command if command has changed or prerequisite(s) are updated.
#
if_changed = $(if $(strip $(any-prereq)),                       \
	@set -e;                                                             \
	$(echo-cmd) $(cmd_$(1)))

echo-cmd = $(if $($(quiet)cmd_$(1)),\
	echo '  $(call escsq,$($(quiet)cmd_$(1)))';)
escsq = $(subst $(squote),'\$(squote)',$1)
cmd = @$(echo-cmd) $(cmd_$(1))

quiet_cmd_host-csingle 	= HOSTCC  $@
      cmd_host-csingle	= $(HOSTCC) $(CFLAGS) -o $@ $<
fill_img: %:%.c
	$(call if_changed,host-csingle)

quiet_cmd_clean    = CLEAN   $(objs)
      cmd_clean    = rm -f $(clean-files)

PHONY += clean
clean:
	$(call cmd,clean)

.PHONY: $(PHONY)
