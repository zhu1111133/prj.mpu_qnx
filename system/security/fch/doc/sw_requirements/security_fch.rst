.. _security_fch:

SECURITY Front Camera Head Authentication Requirements
=================================

Overview
--------

This document describes sensor and frame authentication requirements for the **OmniVision OX08D10-1D** imager security.
The cybersecurity IP uses **ECC-256bit public key cryptography** with handshaking protocols based on one-way authentication
and key exchange scheme to prevent hacking of the camera/host interface.

.. note::
   Applicable only for 2-box variant, not for 1-box variant.

   The feasibility of attacks is high when the imager is externally interfaced in a 2-box solution.

Security Mechanisms
-------------------

* **Sensor authentication**
* **Symmetric Secret Session Key (SSK)** exchange using SECP256R1 ECDH
* **Frame authentication** in streaming mode using 128-bit GMAC

Reference Documentation
-----------------------

* `Confluence: Front Camera Head Authentication <https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/686989511/Front+Camera+Head+Authentication>`_
* OX08D10-1D Datasheet Chapter 8: Cybersecurity

Authentication Workflow
-----------------------

The authentication process is divided into phases:

**PART 1: One-Time Provisioning**
   * OmniVision global public key is hardcoded in the ECU software
   * No runtime provisioning required for global public key

**PART 2: Sensor Authentication (Every Power Cycle)**
   1. Read and verify sensor certificate from sensor OTP
   2. Store sensor certificate (max 344 bytes X.509v3 DER) and UID (48-bit) in RPMB
   3. Generate NONCE (128-bit) and IV (96-bit) using TRNG
   4. Write geometry parameters (ROWLEN, B2G, ROWS) to sensor

**PART 3: SSK Generation (Before Streaming)**
   1. Generate ECU ECDH key pair (256-bit SECP256R1)
   2. Verify sensor ECDH public key signature
   3. Share ECU ECDH public key to sensor
   4. Sensor and ECU compute shared SSK independently
   5. Derive AKEY and RSKEY from SSK

**PART 4: Frame Authentication (During Streaming)**
   1. Verify GMAC_STATE is HIGH (crypto block operational)
   2. Calculate and verify 128-bit GMAC for each frame
   3. Monitor frame counter and trigger SSK update before ssk_fc limit
   4. Handle authentication failures appropriately

Sensor Certificate Verification
----------------------------------------------------------------------------------------
After power up or reset, host CPU (MPC4 ECU) shall read and verify the sensor certificate (imager certificate).

Sensor Certificate Authentication:
    The sensor certificate is signed using OmniVision's global Private Key.
    The host CPU must authenticate the sensor certificate by verifying it using OmniVision's global Public Key.
    The sensor certificate contains a **public key unique to the individual device**, which will be used for key exchange authentication.

Security Assurance:
    This authentication mechanism ensures that only sensors with valid, OmniVision-signed certificates are trusted, 
    preventing the use of unauthorized or counterfeit sensors.

.. req-sw:: Sensor Certificate Verification on Power-Up or Reset.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_01
   :da_safety_integrity: QM
   :da_test_platform: BSW_HoL, Review
   :da_general_comment: Reviewed with DBE6KOR and KAK8KOR
   :derives:
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   The security manager shall verify the sensor certificate.

Secure Key Storage
----------------------------------------------------------------------------------------
    After successful certificate verification, the host shall securely store security keys in RPMB (Replay Protected Memory Block).

    **Keys to be stored in RPMB:**

    * **Sensor Certificate** (X.509v3 DER encoded, max 344 bytes): Contains SECP256R1 public key unique per device
    * **Sensor UID** (48-bit): Used for AKEY and RSKEY generation

    **Keys hardcoded in software:**

    * **OmniVision Global Public Key**: Hardcoded in ECU software (obtained from OmniVision FAE during development)

    .. note::
       OmniVision global public key is hardcoded in the software as it is a static value obtained from supplier.
       Sensor-specific keys (certificate and UID) are stored in RPMB after runtime verification by calling the injection APIs internally.
       A-core to HSM communication via OP-TEE for certificate verification.

.. req-sw:: Store verified security keys in RPMB.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_02
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Reviewed with DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   The security manager shall securely store sensor certificate and UID in RPMB memory.

ECDH Key Pair Generation
----------------------------------------------------------------------------------------
    The host/sensor shall generate a **256-bit SECP256R1 ECDH key pair** (public and private keys) for SSK generation.
    The private key must be kept secret, while the public key can be shared with the sensor/host.
    Generated ECDH public key from host/sensor side is **signed by host/sensor private key** and sent to
    sensor/host together with its corresponding signature.

    .. note::
       The ECDH key pair is generated fresh for each power cycle to ensure forward secrecy.
       Implementation may use HSM or OP-TEE for secure key generation.

.. req-sw:: Generate ECDH key pair.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_03
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Reviewed with DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   The security manager shall generate ECDH key pair for secure communication.

Sensor ECDH Public Key Verification
----------------------------------------------------------------------------------------
    The host shall verify the sensor's ECDH public key signature using the sensor's public key 
    from the authenticated certificate to ensure the ECDH public key has not been tampered with during transmission.

    **Verification Process:**

    1. Retrieve sensor's certificate public key (stored in RPMB as per REQ_SW_SECMANAGER_SECURITY_FCH_02)
    2. Read sensor's ECDH public key and its signature from sensor
    3. Verify the signature using the certificate public key
    4. Validate the ECDH public key is a valid point on SECP256R1 curve

    **Security Assurance:**

    * The sensor's ECDH public key is signed by the sensor's private key stored in **secure OTP region**
    * Signature verification ensures the ECDH public key has not been modified during transmission
    * Only verified ECDH public keys are used for SSK computation

    .. note::
       The sensor's private key is stored in the sensor's **secure OTP region**, which cannot be accessed after production.
       This ensures the sensor's identity cannot be cloned or transferred.

.. req-sw:: Verify sensor ECDH public key signature.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_04
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Reviewed with DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   The security manager shall verify sensor ECDH public key signature using sensor certificate public key.

Random Parameters Generation
----------------------------------------------------------------------------------------
Generate NONCE and IV using TRNG:
    Before SSK generation, the host shall generate cryptographic random values using TRNG (True Random Number Generator).

    **Parameters to generate:**

    * **NONCE** (128-bit/16 bytes): Used for SSK generation to protect against replay attacks
    * **IV** (96-bit/6 bytes): Used as salt for GMAC computation

    These values must be written to the sensor and stored in RAM for the current power cycle.

    .. note::
       Generation performed every power cycle before streaming mode starts.
       Implementation may use ``hb_get_hwrng()`` for hardware random number generation.

.. req-sw:: Generate NONCE and IV using TRNG.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_05
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Reviewed with DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   The security manager shall generate 128-bit NONCE and 96-bit IV using TRNG.

Shared Secret Computation
----------------------------------------------------------------------------------------
   Using the ECDH key exchange mechanism, both the host and sensor shall compute a shared secret using their private key and the other's public key.
    The shared SSK (Secret Session Key) is calculated as follows:
        1. Host and sensor generate their own ECDH key pair (private and public keys) as per REQ_SW_SECMANAGER_SECURITY_FCH_03.
        2. The host and sensor exchange their ECDH public keys securely.
        3. The host computes the shared secret using its private key and the sensor's public key; the sensor computes the shared secret using its private key and the host's public key.
        4. The resulting shared secret is then passed through a Key Derivation Function (KDF) to derive the final SSK used for symmetric encryption(GMAC Authentication).

    This process ensures that both the host and sensor independently derive the same SSK without transmitting it over the communication channel.
    The SSK is then used to derive authentication keys 
    (AKEY and RSKEY) required for GMAC frame authentication.

.. req-sw:: Compute Shared Secret Key (SSK).
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_07
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Reviewed with DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria: 
   :da_cfr_index: Low

   The security manager shall compute Shared Secret Key (SSK) for secure communication.

Frame Authentication with GMAC
----------------------------------------------------------------------------------------
    During video streaming, the host shall authenticate each frame using GMAC (Galois Message Authentication Code).
    The sensor embeds a 128-bit GMAC tag in the column ID row of each frame.

    **Pre-streaming Requirements:**

    1. ECU triggers GMAC parameters generation (AKEY, RSKEY, SR2G) on both ECU and sensor
    2. ECU verifies crypto block is in Operational state
    3. Only after GMAC parameters are ready, ECU triggers sensor for streaming

    **Authentication Process:**

    4. Host calculates 128-bit GMAC code based on frame data using AKEY and geometry (GEOM)
    5. GMAC uses GPRM parameters: ``FRAMEx``, ``GEOM0/1`` (see Table 8.8, Fig 8.10)
    3. Host retrieves the GMAC tag from the column ID row of the received frame
    4. Host compares the calculated GMAC with the received tag
    5. If codes match, frame is authenticated; otherwise, man-in-the-middle attack is detected

    **SSK Update Requirements:**

    * Host must change SSK **at least once per power cycle** (indicated by ``new_key_flag``)
    * Sensor has a maximum frame count (``ssk_fc``) for each SSK (programmed in secure OTP)
    * Host must trigger new SSK generation before ``ssk_fc`` is reached
    * The crypto frame counter starts at 0 and resets when new AKEY/RSKEY is computed
    * After specified number of frames from ``ssk_fc`` is complete, no image authentication shall be done

    **Starting Row to GMAC (SR2G) Calculation:**

    ``SR2G = MSB_32_BITS(SHA256(RSKEY || FN)) % (ROWS - ROWS2GMAC)``

    where:

    * ``MSB_32_BITS``: Function obtains unsigned integer from byte array (MSB at beginning)
    * ``FN``: Frame number (64-bit)
    * ``ROWS``: Number of active image rows
    * ``ROWS2GMAC = ((B2G × BLOCK_SIZE - 1) / BPR) + 1``
    * ``B2G``: Number of blocks to GMAC computation
    * ``BLOCK_SIZE``: Value of 64 (converts B2G to bytes)
    * ``BPR``: Bytes per row = ``2 × HSIZE`` (HSIZE = frame horizontal size)

    To prevent overflow where ``SR2G + B2G`` exceeds available active data, the highest SR2G number
    (``ROWS - [BYTES_TO_GMAC / BPR]``) is first computed and used if calculated SR2G exceeds it.

.. req-sw:: Authenticate video frames using GMAC.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_08
   :da_safety_integrity: QM
   :derives:
   :da_test_platform: Review
   :da_general_comment: Reviewed with DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria: 
   :da_cfr_index: Low

   The security manager shall authenticate each video frame by calculating and verifying 128-bit GMAC tag.


Glossary
--------

.. glossary::

   AKEY
      GMAC Authentication Key derived from SSK: ``AKEY = SHA256(SV || UID || NONCE || 0x01)``

   B2G
      Number of blocks for GMAC computation

   BLOCK_SIZE
      Value of 64, used to convert B2G number into number of bytes for GMAC computation

   BPR
      Bytes Per Row: ``BPR = 2 × HSIZE`` (where HSIZE is frame horizontal size)

   DER
      Distinguished Encoding Rules (X.509 certificate encoding format)

   ECDH
      Elliptic Curve Diffie-Hellman key exchange algorithm

   ECC
      Elliptic Curve Cryptography (256-bit for this implementation)

   GEOM
      Geometry parameters: ROWLEN, B2G, ROWS (Table 8.8)

   GMAC
      Galois Message Authentication Code (128-bit tag for frame authentication)

   GPRM
      GMAC Parameters: FRAMEx, GEOM0/1

   HSIZE
      Frame horizontal size (in pixels)

   HSM
      Hardware Security Module

   IV
      Initialization Vector (96-bit/6 bytes, used as salt for GMAC)

   MIPI
      Mobile Industry Processor Interface (video data streaming interface)

   NONCE
      Number used ONCE (128-bit/16 bytes, protects against replay attacks)

   OP-TEE
      Open Portable Trusted Execution Environment

   OTP
      One-Time Programmable memory (secure storage for sensor's private key)

   RPMB
      Replay Protected Memory Block (secure storage for keys and certificates)

   RSKEY
      Row Select Key: ``RSKEY = SHA256(SV || UID || NONCE || 0x02)``

   ROWS2GMAC
      ``ROWS2GMAC = ((B2G × BLOCK_SIZE - 1) / BPR) + 1``

   SECP256R1
      256-bit elliptic curve parameters (also known as P-256 or prime256v1)

   SR2G
      Starting Row to GMAC: ``SR2G = MSB_32_BITS(SHA256(RSKEY || FN)) % (ROWS - ROWS2GMAC)``

   SSK
      Secret Session Key (shared secret derived from ECDH key exchange)

   ssk_fc
      SSK frame counter (crypto frame counter, resets when new AKEY/RSKEY is computed)

   TRNG
      True Random Number Generator (hardware-based)

   UID
      Unique Identifier (48-bit, from sensor OTP, used in AKEY/RSKEY derivation)

   X.509v3
      Public key certificate format version 3