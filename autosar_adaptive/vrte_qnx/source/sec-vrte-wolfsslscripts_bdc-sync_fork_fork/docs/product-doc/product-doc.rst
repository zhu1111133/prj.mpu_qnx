
Product Documentation sec-vrte-wolfsslscripts
=============================================

************
Introduction
************

This package / repository acts as a wrapper around the wolfssl sources. It only contains the logic to build and deploy wolfssl as a conan package, but not the actual source code.

The current conan package contains `wolfSSL Release 5.7.2 <https://github.com/wolfSSL/wolfssl/blob/master/ChangeLog.md#wolfssl-release-572-july-08-2024>`_.

***********
Interaction
***********

wolfSSL is consumed by sec-aap-crypto-common.

********
Features
********

Features as defined by `wolfSSL <https://www.wolfssl.com/products/wolfssl/>`__.

********
API List
********

APIs as defined by `wolfSSL <https://www.wolfssl.com/doxygen/index.html>`__.

*****************************
Configuration and Integration
*****************************

The configuration of wolfSSL is done via the do_build.sh file. Configuration parameter as defined by `wolfSSL <https://www.wolfssl.com/documentation/manuals/wolfssl/chapter02.html>`__. are passed to the build process.

*****************
Known Limitations
*****************

\-

*************
Miscellaneous
*************

As per the recommendation from "Center of Competence" Security to use WolfSSL because the TLS part is benchmark in the market.
WolfSSL provides much more crypto mechanisms than other competitors
