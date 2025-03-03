/* test_digest.c
 *
 * Copyright (C) 2019-2023 wolfSSL Inc.
 *
 * This file is part of wolfengine.
 *
 * wolfengine is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3 of the License, or
 * (at your option) any later version.
 *
 * wolfengine is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1335, USA
 */

#include "openssl_engine_test_lib.h"

//static const char *engine_hsm_id = "hsmEngine";

void ListEngine()
{

    ENGINE *current;
    current = ENGINE_get_first();

   	while( NULL != current) {
		printf("id: %s, name: %s\n", ENGINE_get_id(current), ENGINE_get_name(current));
		current = ENGINE_get_next(current);
	}
}

int test_dynamic_load_hsm_engine(ENGINE **e)
{
	int ret = 0;
	ENGINE *engine = NULL;

	// ÂàùÂßãÂåñ OpenSSL Â∫ì
	OpenSSL_add_all_algorithms();

	//OPENSSL_init_crypto(OPENSSL_INIT_LOAD_CRYPTO_STRINGS, NULL);
	//ERR_load_ERR_strings();
	//ERR_load_crypto_strings();

	/*if(CONF_modules_load_file("/app/bin/security_test/openssl-engine_test/engine.cnf", "openssl_conf", 0) <= 0) {
		Log_Error("failed to load openssl conf file!\n");
		ret = -1;
	}*/
	//setenv("OPENSSL_ENGINES", dir, 1);

	Log_Debug("OpenSSL version: %s\n", OpenSSL_version(OPENSSL_VERSION));

    // ºÏ≤È“˝«Ê «∑Ò“—æ≠º”‘ÿ
    engine = ENGINE_by_id(engine_hsm_id);
    if (engine) {
        Log_Debug("Engine already loaded.\n");
    } else {
		ENGINE_load_dynamic();
		//ENGINE_load_builtin_engines();
		engine = ENGINE_by_id(engine_hsm_id);
		/* the engine isn't available */
		if (engine == NULL) {
			ERR_print_errors_fp(stderr);
			Log_Error("failed to find hsm engine!\n");
			return -1;
		}
    }

	ret = ENGINE_init(engine);
	/* the engine couldn't initialise, release 'engine' */
	if (ret != 1) {
		ERR_print_errors_fp(stderr);
		Log_Error("failed to init hsm engine!\n");
		ENGINE_free(engine);
		return -1;
	}

    /*
     * Set HSM engine as the default engine for all except ciphers.
     * The Cipher test cases utilise both engine and SW implementation.
     * Setting Engine as default leaves no way of accessing the SW ones.
     */
    //ENGINE_set_default(e, (ENGINE_METHOD_ALL & ~(ENGINE_METHOD_CIPHERS)));

	const char *name = ENGINE_get_name(engine);
	Log_Debug("(%s): %s\n", engine_hsm_id, name);

	*e = engine;

	return ret;
}

void test_dynamic_free_hsm_engine(ENGINE *e)
{
	/* Release the functional reference from ENGINE_init() */
	ENGINE_finish(e);
	/* Release the structural reference from ENGINE_by_id() */
	ENGINE_free(e);

}

void test_static_load_hsm_engine(void)
{
	ENGINE_load_hsmEngine();
}

