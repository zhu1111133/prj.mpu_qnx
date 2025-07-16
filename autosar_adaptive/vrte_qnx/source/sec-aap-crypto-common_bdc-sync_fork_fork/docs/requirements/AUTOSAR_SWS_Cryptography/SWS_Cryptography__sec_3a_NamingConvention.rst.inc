Cryptographic Primitives Naming Convention
==========================================

`CryptoProvider`_\ s transforms the specific needed algorithm, which was configured during integration phase, into the by `FC Crypto`_ provided vendor specific algorithm. Supporting this decoupling of configuration from instantiation and enabling the support of future upcoming cryptographic algorithm, this specification does not provide a concrete list of cryptographic algorithms' identifiers and does not suppose usage of numerical identifiers. Instead of this, the vendor shall provide string names of supported algorithms in accompanying documentation.

The string names are used for the following:

- They are used as parameters by interface functions of a `CryptoProvider`_.
- They serve as identifiers to cryptographic algorithms.
- The `CryptoProvider`_ interprets the string names and matches it to the algorithm, which is provided by `FC Crypto`_.

.. sw_req:: Configuration format for cryptographic algorithms
   :id: SWS_CRYPT_03910
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_CRYP_HASHFCNIMPL, SC_CRYP_KEYAGREEIMPL, SC_CRYP_ENCRYPTPUBLICIMPL, SC_CRYP_DECRYPTPRIVATEIMPL, SC_CRYP_KEYENCAPSULATORIMPL, SC_CRYP_KEYDECAPSULATORIMPL
   
   The string names to identify cryptographic algorithms shall satisfy the following rules:
   
   #. The string names contains only Latin alphanumeric characters.
   #. The string names contain up to 6 delimiters for cryptographic algorithm definition.
   #. The string names is case insensitive. Thus, all comparisons of the identifiers shall be always case insensitive.
   #. The string names to identify cryptographic algorithms shall satisfy the following structures:

      ``''{TargetTransformation(Mode)} / {SupportingAlgorithms} / {Encoding&Padding}''`` 

      where

      - ``''{TargetTransformation(Mode)}''``  -- a specifier of target transformation: for complex transformations it is a mode name, but for fully-defined algorithms it is just their name.
      - ``''{SupportingAlgorithms}''``  -- a specifier of basic cryptographic algorithm(s) including key length and/or block length.
      - ``''{Encoding&Padding}''``  -- a specifier of encoding and/or padding method. It can support following predefined name (equal to empty specification):

        - ``''Zero''``  -- a default encoding & padding method: if data are already aligned to the block boundary then it doesn't add anything, but if they are not aligned then applies a padding by ``'\0'``  bytes up to the block boundary.



   Allowed delimiters:
   
   - ``'/'``  -- separator between main components of the whole algorithm specification.
   - ``'_'``  -- separator instead of general separation characters (e.g.: ``' ', '.', ':', '-', '/'`` \ ) in original name of standard. This delimiter can be applied between two digits or two letters only!
   - ``'-/'``  -- separator between a base algorithm name and its precise specifiers that define key-length or block-/length in bits.
   - ``'+'``  -- separator between a few base algorithms' specifications for a cascade transformation definition.
   - ``','``  -- separator between a few base algorithms' specifications for a case if the whole algorithm is based on a few types of basic transformations.
   - ``'.'``  -- separator between a common name of a standard and its specific part or its version that precises a specification of concrete transformation.

   (`RS_CRYPTO_02308`_)
   
   .. verify:: <VC Head>
      :id: VC_SWS_CRYPT_03910
      
      <Verification criteria text>
   
Examples of well-known algorithm names: ``''ECDSA-256'', ''ECDH-256'', ''AES-128'', ''Camellia-256'', ''3DES-168'', ''ChaCha20'', ''GOST28147_89'', ''SHA1'', ''SHA2-256'', ''GOSTR3410.94'', ''GOSTR3410.2001'', ''GOSTR3410.2012-512''`` .

Examples of well-known modes names: ``''ECB'', ''OFB'', ''CFB'', ''CBC'', ''PCBC'', ''CTR'', ''HMAC'', ''CBC_MAC'', ''OMAC1'', ''OMAC2'', ''VMAC'', ''Poly1305'', ''CCM'', ''GCM'', ''OCB'', ''CWC'', ''EAX'', ''KDF1'', ''KDF2'', ''KDF3'', ''MGF1''`` .

Examples of the encoding and padding names: ``''ANSI_X923'', ''ISO10126'', ''PKCS7'', ''ISO_IEC7816_4'', ''PKCS1.v1_5'', ''OAEP'', ''OAEPplus'', ''SAEP'', ''SAEPplus'', ''PSS'', ''EME'', ''EMSA''`` .

Examples of fully defined transformations:

- ``''ECDSA-384''``  means ECDSA signature algorithm with private key-length 384 bit.
- ``''ECDH-512''``  means ECDH key agreement algorithm with private key-length 512 bit.
- ``''CTR/AES-256''``  means a CTR-mode stream cipher based on AES algorithm with key-length 256 bit.
- ``''CBC/AES-192+Camellia-192/PKCS7''``  means CBC-mode cipher based on cascade application of AES-192 and Camellia-192 with padding of last block according to PKCS#7.
- ``''HMAC/SHA-256''``  means HMAC based on SHA-256.

If an algorithm support a few variable length parameters then they shall be specified in following order:

key, I/O-block or output digest, IV or input block (e.g.: ``''Kalyna-512-256''``  means block cipher Kalina with 512-bit key and 256-bit block). 

If a transformation is based on a few basic cryptographic algorithms then they shall be specified in an order corresponding to the level of their application (see example below for RSA). 

Following Mode specifications can be used for RSA-based algorithms:

- ``''SIG''``  -- signature primitive (e.g., ``''SIG/RSA-2048,SHA-160/PKCS1.v1_5,EMSA''`` \ )
- ``''VER''``  -- verification primitive (e.g., ``''VER/RSA-2048,SHA-160/PKCS1.v1_5,EMSA''`` \ )
- ``''ENC''``  -- encryption primitive (e.g., ``''ENC/RSA-2048,MGF1,SHA-160/PKCS1.v1_5,EME'', ''ENC/RSA-4096,MGF1,SHA2-256/OAEP,EME''`` \ )
- ``''DEC''``  -- decryption primitive (e.g., ``''DEC/RSA-2048,MGF1,SHA-160/PKCS1.v1_5,EME'', ''DEC/RSA-4096,MGF1,SHA2-256/OAEP,EME''`` \ )
- ``''KEM''``  -- Key Encapsulation Mechanism (e.g., ``''KEM/RSA-2048,AES-128,KDF3,SHA-256''`` \ )

A supplier should strive to use shortest names of algorithms, sufficient for their unambiguous identification.
