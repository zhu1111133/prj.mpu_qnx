********************
Multi CryptoProvider
********************

.. toctree::
   :maxdepth: 1


To enable the usage of multiple Crypto-Providers at runtime a link between the integrator defined (CRYPTO-MODULE-INSTANTIATION -> CRYPTO-PROVIDER) element and the C++ Crypto-Provider implementation must be established.
For this a registry is used where the <key> is a (CRYPTO-PROVIDER -> SHORT-NAME) string and the <value> a nummeric identifier of the provider implementation.

.. uml:: /docs/architecture/multicryptoprovider/overview.plantuml

Compile-time integration (static)
-----------------------------------

A static variant of the multi crypto-provider pattern described above includes the following elements:

* **CryptoProvider implementation** : the source code to be compiled and linked into the crypto-service binary (local-provider: library, remote-provider: executable). For each required CryptoProvider a separate source code package must be included in the build chain.
* **Static registry** : a json file mapping each (CRYPTO-MODULE-INSTANTIATION -> CRYPTO-PROVIDER -> SHORT-NAME) string to a nummeric value

.. uml:: /docs/architecture/multicryptoprovider/static_integration.plantuml

The **static registry** file is the central synchronization point between machine design (CRYPTO-MODULE-INSTANTIATION), compile-time integration and run-time usage by adaptive applications.

* Configuration :
  The integrator must choose as SHORT-NAME of the CRYPTO-MODULE-INSTANTIATION -> CRYPTO-PROVIDER the name string as specified in the **static registry**. Ideally this is automated as part of the configuration tool when preparing the machine design, and could be expanded to also include capability configuration of the CRYPTO-PROVIDER (CRYPTO-KEY-SLOTS).
* Integration :
  Two header files must be created to account for the configured CryptoProviders.
   1) CryptoProviderIds.hpp - this represents the **static registry** at runtime and is part of the crypto_ipc library (namespace ara::crypt::ipc::crypto_providers). It is auto-generated and contains uint16_t type named as CryptoProviderId with variable of this type having names identical to the <name> field and values identical to the <value> field of the json registry.
   2) Entrypoint.hpp - this is the central factory of the crypto-service and will instantiate the corresponding CryptoProvider based on the crypto_providers::CryptoProviderId type variable passed. Currently, this file must be manually edited, but should in future be auto-generated.
* Run-time usage :
  To enable run-time usage by adaptive applications (by InstanceSpecifier) an additional processed manifest must be generated (flatcfg/seccfg). For this flatbuffers file the AUTOSAR configuration as well as the multi crypto-provider **static registry** is considered.


Runtime-time integration (dynamic)
------------------------------------

Dynamic Crypto-Providers are implemented on top of the compile-time integrated crypto-providers. This is realized by a daemon based registry component maintaining a superseeding registry class. 

* **Crypto-Provider implementation**: a sample provider implementation can be provided to help building a new provider delivered into an implementation as library for dynamic loading at run-time.
* **arxml project configuration**: the project configuration in the arxml file providing all deployment information for a dynamic provider.

The **arxml project configuration** contains the machine design with all necesary mapping information between the InstanceSpecifier, the short name and the crypto-provider-id.

* Configuration :
  The integrator must choose as SHORT-NAME of the CRYPTO-MODULE-INSTANTIATION -> CRYPTO-PROVIDER the name string
* Integration :
  To allow run-time usage by adaptive applications (by InstanceSpecifier) an additional processed manifest, flatcfg, must be generated from the AUTOSar arxml configuration.
* Run-time usage :
  At daemon startup a configurable directory is scanned for all configured crypto-provider libraries, which are then loaded via the POSIX standard dlopen() functionality. The registry is populated with the static and dynamic crypto-provider, so that API usage via InstanceSpecifier can be mapped to the internal CryptoProviderId data type.


1. Overview
===========

.. uml:: overview.plantuml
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

3. Loading of Crypto Provider implemented as Shared Libraries
==========================================================
Crypto providers may be loaded dynamically at runtime in addition to any compiled into the daemon. Those providers will be implementad based on a new sample-provider. 
All dynamically loaded crypto providers follow the existing design pattern where all underlying functionality is accessed via a static factory class:

.. doxygenclass:: IDynamicProvider
   :project: sec-aap-crypto-common
   :members:

.. uml:: main.plantuml

4. Selection of Crypto Provider in Crypto Daemon
================================================

.. uml:: providerselection.plantuml
