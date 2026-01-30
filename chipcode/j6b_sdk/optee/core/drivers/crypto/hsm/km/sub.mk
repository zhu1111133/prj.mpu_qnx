incdirs-y += ../include/external
incdirs-y += ../include/internal

incdirs-y += ../ipc/inc
incdirs-y += ../ipc/cfg/$(PLATFORM_FLAVOR)

srcs-y += hsm_km_drv.c
srcs-y += hsm_km_format.c
srcs-y += hsm_km_ta_key.c
# srcs-y += hsm_km_test.c
# srcs-y += hsm_km_test_util.c
# srcs-y += hsm_km_test_vector.c
