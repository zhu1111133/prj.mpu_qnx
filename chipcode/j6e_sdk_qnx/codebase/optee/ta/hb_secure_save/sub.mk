global-incdirs-y += .
global-incdirs-y += ../crypto_api
global-incdirs-y += ../akcipher
global-incdirs-y += ../md
global-incdirs-y += ../skcipher

#srcs-y += hb_km_sys.c
srcs-y += hb_km_format.c
#srcs-y += hb_km_akcipher.c
#srcs-y += hb_km_skcipher.c
srcs-y += hb_customer_key.c
srcs-y += hb_secure_save_ta.c
