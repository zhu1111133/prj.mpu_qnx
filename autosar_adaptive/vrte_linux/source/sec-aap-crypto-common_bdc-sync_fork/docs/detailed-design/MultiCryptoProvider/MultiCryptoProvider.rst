********************
Multi CryptoProvider
********************

.. toctree::
   :maxdepth: 1


1. Overview
===========

.. uml:: Overview.plantuml
..   :scale: 100 %


2. Configuration file
=====================

In order to know what CryptoProvider to load when `LoadCryptoProvider()` is called
by a user we need to know what are the configured InstanceSpecifiers and
to which CryptoProviders those InstanceSpecifiers are mapped.

This information is taken from the ARXML configuration of the project from the
CryptoProviderToPortPrototypeMapping element(`<CRYPTO-PROVIDER-TO-PORT-PROTOTYPE-MAPPING>`).

The CryptoProvider is uniquely identified by its `SHORT-NAME`.

E.g.:

If the configured ARXML for a CryptoProvider is this:

.. code-block:: XML

   <CRYPTO-PROVIDER>
       <SHORT-NAME>WOLFCRYPT_PROVIDER</SHORT-NAME>
   </CRYPTO-PROVIDER>

then that provider is uniquely identified by the string `"WOLFCRYPT_PROVIDER"`.

In case of seccfg keystore, the configuration file contains a list of pairs, each
pair consists of a InstanceSpecifier(i.e. `R-PORT-PROTOTYPE`) and a
provider name(as described above).
