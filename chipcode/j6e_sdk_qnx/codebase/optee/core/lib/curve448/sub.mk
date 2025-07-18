cflags-y += -Wno-cast-align
cflags-y += -Wno-sign-compare
cflags-y += -Wno-switch-default
srcs-y += curve448.c curve448_tables.c f_generic.c scalar.c
srcs-y += arch_32/f_impl.c
srcs-y += eddsa.c
#srcs-y += spongerng.c
