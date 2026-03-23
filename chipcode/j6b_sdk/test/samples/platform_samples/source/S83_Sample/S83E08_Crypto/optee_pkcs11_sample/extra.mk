EXTRA_SRCVPATH += $(PROJECT_ROOT)/src/opensc/src/common
EXTRA_SRCVPATH += $(PROJECT_ROOT)/src/opensc/src/scconf
EXTRA_SRCVPATH += $(PROJECT_ROOT)/src/opensc/src/sm
EXTRA_SRCVPATH += $(PROJECT_ROOT)/src/opensc/src/ui
EXTRA_SRCVPATH += $(PROJECT_ROOT)/src/opensc/src/libopensc/
EXTRA_SRCVPATH += $(PROJECT_ROOT)/src/opensc/src/tools/

#EXTRA_SRCVPATH += $(PROJECT_ROOT)/src/opensc/src/opensc/pkcs11
#EXTRA_SRCVPATH += $(PROJECT_ROOT)/src/opensc/src/pkcs15init

EXCLUDE_OBJS+=egk-tool-cmdline.o goid-tool-cmdline.o npa-tool-cmdline.o npa-tool.o goid-tool.o iasecc-tool.o
EXCLUDE_OBJS+=opensc-notify-cmdline.o opensc-asn1-cmdline.o dtrust-tool.o egk-tool.o eidenv.o gids-tool.o
EXCLUDE_OBJS+=pkcs11-register-cmdline.o pkcs11-register.o cardos-tool.o cryptoflex-tool.o dnie-tool.o piv-tool.o
EXCLUDE_OBJS+=netkey-tool.o openpgp-tool.o opensc-asn1.o opensc-explorer.o opensc-notify.o opensc-tool.o pkcs15-crypt.o
EXCLUDE_OBJS+=pkcs15-init.o pkcs15-tool.o sc-hsm-tool.o sceac-example.o westcos-tool.o compat_getopt_main.o

EXTRA_INCVPATH += $(PROJECT_ROOT)/src/opensc/
EXTRA_INCVPATH += $(PROJECT_ROOT)/src/opensc/src/tools/
EXTRA_INCVPATH += $(PROJECT_ROOT)/src/opensc/src/
EXTRA_INCVPATH += $(PROJECT_ROOT)/../public