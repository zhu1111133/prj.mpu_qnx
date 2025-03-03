**********************
Secure key-store
**********************

.. toctree::
   :maxdepth: 1

1. Abstract overview
======================

**At the heart of the Secure key-store lies the principle of responsibility.**

The crypto-service must be responsible for the secure and confidential handling of secret key-material and associated meta-information. This comprises foremost the storage and access of such data at runtime.
To this end the Secure key-store is designed with two goals in mind:

1) TRUST - extend the trust-chain from the root-of-trust (e.g. HSM) into runtime and keep it alive
2) RESPONSIBILITY - control/supervise/restrict all access and changes to the key-store

In practice the flow of information and the realization of confidentiality is distributed during integration (AUTOSAR : application designs, machine manifests) and distributed in deployment (TPM, HSM, Secure Flash, TrustZone, etc.).
In such a heterogeneous environment the key-store is the binding glue between configuration (AUTOSAR) and implementation (HW, project-design).

- The key-store must therefore confidentially store information about the security architecture of the system (HW, project-design) and the security design of the adaptive applications making use of this infrastructure.
- An attacker shall not be allowed to learn about security properties of applications, the AUTOSAR stack or the executing endpoints.
- The key-store shall identify all access and execute the allowed operations (read, update, query).
- The crypto-service shall always re-establish the trust-chain in case of an unexpected restart and may only access such information, if it is authentic and confidential.
- The crypto-service shall not accept plain-text key-material injection!

Note: secure boot ensures authenticity only after a system reboot.

Figure 1 gives an abstract overview over the described usage pattern.

.. figure:: AbstractOverview.png
  :name: dnks_fig1

  Figure 1 - Abstract overview of security paradigm

**Advantages of this design**

- Assurance security configuration is stable/as-deployed
- Monitoring of modification attempts
- Resistant against snooping/mapping of security architecture
- Hardened against mis-use by Adaptive Applications (no injection of weak keys, lowers risk of exploits)
- Secure update of configuration & secure initialization of key-material


2. Chain of Trust
=======================

Figure 2 depicts the establishment of a chain of trust and its extension at runtime.
In this design a secure boot authenticates both the crypto-service binaries and the key-store.

After the verification that both are unmodified from the configured state, the crypto-service extends the trust by using some plain-text configuration (header 1) to unwrap a second configuration element that is at least confidential.

This element (header 2) contains information about which CryptoProvider and key-material to use for unwrapping the actual key-store content.

The actual key-store content is made up of the configured persistent key-slots identified by Key-Slot-IDs and containing either the actual key-material of the key-slot or a sym-link to the real storage location plus all AUTOSAR meta-information configured for a key-slot.

By utilizing this concept the crypto-service cannot even access a key-store that was not configured for use on this Adaptive machine (spoofing) or otherwise modified by an attacker.

.. figure:: cot.png
  :name: dnks_fig2

  Figure 2 - Chain of Trust extension


3. Terminology and concepts
===========================

**Key-Material**

- Secret data like key-material used for symmetric and asymmetric keys, and secret-seeds
- Persistent data may not be exposed to the application process

Note: ephemeral data (session keys) can be handled in the process of the application


**KeySlot**

- Persistent storage container for key-material
- Stores also associated meta-data (PrototypedProperties, ContentProperties)
- Considered a “logical”/”virtual” entity by AUTOSAR i.e. can be the real key-slot or just a delegate thereof


**Deployment**

- Definition of platform/project specific secret data storage is part of the “logical” key-store (instead of the actual key-material)
- “Real” key-slot deployment (file, memory section, HSM, TPM, etc.) is customer-project specific and cannot be shared
- A platform key-store concept needs only a common definition of how such constructs can be described


**KeySlots and meta-data are configuration-derived specification of the key-store**

- The key-store (i.e. an aggregation of KeySlots) is provided, modified/updated, protected by FC Crypto
- Key-store content is confidential!
- The key-store structure is static in regular operation but must be updated by FC Crypto during UCM update.
- Provisioning of the key-store structure from AUTOSAR model instance can be done in different ways (EcuCfg, properties/ini file, etc.)


**Key-material is secret data**

- Provided, modified/updated at runtime by FC Crypto on behalf of adaptive applications and therefore dynamic
- Protected on 1st level by FC Crypto and at further levels by additional measures as part of periphery (e.g. HSM key-store)


**Key-material: factory deployment**

- Some key-material must be deployed during production by flashing (e.g. initial root-key or ECU-identification key)


**Each KeySlot contains all AUTOSAR related meta-data AND the key-material or a sym-link**


**Storage content at sym-link destination includes**

- At least the key-material
- And may optionally include other (deployment specific) meta-data that must be mapped to the AUTOSAR meta-data


**Protection of AUTOSAR key-store (“logical”) and actual storage may differ but**

- Central key-store must protect AUTOSAR meta-data and key-material (aka “file-based” deployment)
- The central key-store acts as a proxy for peripheral realizations of the actual secure storage
- From FC Crypto point of view no assumptions shall be made about the real deployment
- Real deployment may add additional protection for non-standardized data (Secure Boot OTP, MPU/MMU, HSM, TPM, etc.)


4. Design
=========

Figure 3 depicts the content of a serialized key-slot before wrapping.
Some basic properties are depicted but may be subject to change. Currently they include UID/GID, InstanceSpecifier, KeySlot-Header, PrototypedProperties, ContentProperties, KeySlot-Type, payload (key-material or sym-link) and an authentication tag.

.. figure:: keyslot_plain.png
  :name: dnks_fig3

  Figure 3 - Key-Slot content (plain-text)

Figure 4 shows the key-store in protected view. The plain-text header 1 is of fixed length and contains sufficient information to request unwrapping of header 2 at the root of trust entity - this is done during every crypto-service startup.

Header 2 is of variable length and securely wrapped (authentic/encrypted). The header contains information about the key-store structure: number of key-slots, their IDs and lengths (and a real or logical index).

Each key-slot is at least confidentiality protected and can be found and unwrapped using information provided by header 2.

.. figure:: keystore_schema.png
  :name: dnks_fig4

  Figure 4 - Key-Store schema (protected view)

Implementation of the key-store could be realized as a single file (data blob) or by means of individual files.

A concrete key-slot access may be realized as depicted in figure 5.

**Step-1**

- Unwrap header 2 using information contained in header 1
- Example: AES-GCM with securely stored IV at the root-of-trust


**Step-2**

- Decode/Parse header 2 information to prepare for loading key-slots
- Key-Slot-IDs are derived by hashing the configured UID/GID and InstanceSpecifier for each key-slot
- (Optional) Unwrap and load all key-slots to RAM-key-store; could also be done on demand at Step-3
- (Optional) Verify Key-Slot-IDs in header 2 are the same as hash( UID/GID | InstanceSpecifier ) as obtained after unwrapping


**Step-3**

- Runtime access : lookup KeySlot in RAM-key-store using Key-Slot-ID (KS_id)
- In case of failed lookup the key-slot specified does not exist or the requesting application does not have access (IAM error) -> in both cases the access is denied

.. figure:: keyslot_access.png
  :name: dnks_fig5

  Figure 5 - Key-Slot access in detailed view

5. Concrete implementation details
==================================

**On-disk structure**

In order to allow more fine-grained access permissions and to minimize disk writes on keyslot update, the keystore is structured as a directory which contains two other directories, ro(Read-Only) and rw(Read-Write).

As the name suggests, the Read-Only directory stores the static data which will never
be modified and the Read-Write directory stores the dynamic data which can be modified.

The Read-Only directory contains:

- one file for header1 named `h1`
- one file for header2 named `h2`
- one file for each keyslot with name = `SHA256(Full ARXML Path of CryptoKeySlot element)`

The Read-Write directory contains:

- one file for each keyslot with name = `SHA256(Full ARXML Path of CryptoKeySlot element)`

For the file contents see the following diagram:

.. figure:: on_disk_file_contents_diagram.png
  :name: dnks_fig6

  Figure 6 - File contents on disk

Header2 is encrypted using a pre-established nonce, for now.

Keyslots are encrypted using the nonce stored in header2.

**Plaintext file content**

The plaintext content of the files is encoded using Google flatbuffers.

Here are some diagrams to ilustrate it:

.. figure:: concrete_schema.png
  :name: dnks_fig7

  Figure 7 - Concrete keystore schema

The concrete structure is encoded in the flatbuffers schema present in the source code.

**Parsing the keystore**

#. Read h1 file content and decode the contained flatbuffer

#. Read h2 file content, decrypt it using the h1 key and nonce and decode the resulting flatbuffer

#. For each keyslot ID found in the index from h2:

   #. read the file with that keyslot ID

   #. decrypt it using the h2 key and nonce

   #. decode the resulting flatbuffer

.. uml:: keystore_parse_sequence.plantuml

**Load one keyslot**

- search for the given instance specifier and uid in each keyslot's list of mappings
- if found, return keyslot runtime id(index in vector of cached keyslots)
- otherwise deny access to keyslot

.. uml:: keystore_load_keyslot_sequence.plantuml

**Update one keyslot**

- update cached data with given values
- serialize cached data to flatbuffer
- encrypt flatbuffer and write it to file

.. uml:: keystore_update_sequence.plantuml

Avoiding file corruption during keyslot update
==============================================

In order to avoid any possible file corruption during the keyslot update
in case a unexpected power loss happens or a signal is received,
the code for writing the files looks something like this:

.. code-block:: cpp

   open(temp)
   write(temp, data)
   fsync(temp)
   close(temp)
   rename(temp, target)

Compared to the usual way of writing a file:

.. code-block:: cpp

   open(target)
   write(target, data)
   close(target)

This approach writes the new content to a temporary file, calls fsync on it
to make sure the file is written to disk and then renames it to the target path.

If a signal is received or an unexpected power loss happens during the writing
of the temporary file(i.e. temporary file is corrupted),
the target file remains intact and can be used for the next run of the crypto_daemon.
In this case the new content of the keyslot will be lost, but nothing can avoid that.

If a signal is received or an unexpected power loss happens during the renaming
of the target file(i.e. target file is corrupted), the temporary file will be valid and
will contain the new content of the keyslot.

If the target file is corrupted, the crypto_daemon will detect it during startup since
the file is encrypted with AES-GCM(i.e. any change to it will be detected by the
auth tag encoded at the end).
If this happens, the temporary file should be present and can be renamed manualy to the
target file and the crypto_daemon should work as expected.

A. Appendix
===========

**Sequence Diagram illustrating typical use cases**

.. uml:: key_store_readAccess_sequence.plantuml
