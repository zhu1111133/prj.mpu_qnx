#!/bin/bash

ps -ef | grep tee-

/app/testcase/S06_Security_System/bin/hb_crypto_gmac_test --gtest_filter=HsmGmacTest.GmacAes128Test
/app/testcase/S06_Security_System/bin/hb_crypto_gmac_test --gtest_filter=HsmGmacTest.GmacAes192Test
/app/testcase/S06_Security_System/bin/hb_crypto_gmac_test --gtest_filter=HsmGmacTest.GmacAes256Test
/app/testcase/S06_Security_System/bin/hb_crypto_gmac_test --gtest_filter=HsmGmacTest.GmacSm4Test
/app/testcase/S06_Security_System/bin/hb_crypto_gmac_test --gtest_filter=HsmGmacTest.GmacAes128LargeTest
/app/testcase/S06_Security_System/bin/hb_crypto_gmac_test --gtest_filter=HsmGmacTest.GmacAes192LargeTest
/app/testcase/S06_Security_System/bin/hb_crypto_gmac_test --gtest_filter=HsmGmacTest.GmacAes256LargeTest
/app/testcase/S06_Security_System/bin/hb_crypto_gmac_test --gtest_filter=HsmGmacTest.GmacSm4LargeTest

/app/testcase/S06_Security_System/bin/hb_crypto_sm9_test --gtest_filter=HsmSm9Test.Sm9EncryptDecryptTest
/app/testcase/S06_Security_System/bin//hb_crypto_sm9_test --gtest_filter=HsmSm9Test.Sm9SignVerifyTest

/app/testcase/S06_Security_System/bin/hb_crypto_ecies_test --gtest_filter=HsmEciesTest.EciesP256Test
/app/testcase/S06_Security_System/bin/hb_crypto_ecies_test --gtest_filter=HsmEciesTest.EciesP384Test
/app/testcase/S06_Security_System/bin/hb_crypto_ecies_test --gtest_filter=HsmEciesTest.EciesP521Test


