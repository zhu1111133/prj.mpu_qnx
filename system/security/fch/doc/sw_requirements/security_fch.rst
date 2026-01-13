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

* **Sensor authentication** via SCCB interface (Serial Camera Control Bus)
* **Symmetric Secret Session Key (SSK)** exchange via SCCB using SECP256R1 ECDH
* **Frame authentication** via MIPI video data in streaming mode using 128-bit GMAC
* **Sensor private key** stored in sensor's secure OTP region (inaccessible after production)

Reference Documentation
-----------------------

* `Confluence: Front Camera Head Authentication <https://inside-docupedia.bosch.com/confluence2/spaces/MPC4/pages/686989511/Front+Camera+Head+Authentication>`_
* OX08D10-1D Datasheet Chapter 8: Cybersecurity

Authentication Workflow
-----------------------

The authentication process is divided into phases:

**PART 1: One-Time Provisioning (RB EOL Session)**
   * OmniVision global public key is hardcoded in the ECU software
   * No runtime provisioning required for global public key

**PART 2: Sensor Authentication (Every Power Cycle)**
   1. Read and verify sensor certificate from sensor OTP
   2. Store sensor certificate (max 344 bytes X.509v3 DER) and UID (48-bit) in RPMB
   3. Generate NONCE (128-bit) and IV (96-bit) using TRNG
   4. Write geometry parameters (ROWLEN, B2G, ROWS) to sensor

**PART 3: SSK Generation (Before Streaming)**
   1. Generate ECU ECDH key pair (256-bit SECP256R1)
   2. Trigger sensor to generate its ECDH key pair
   3. Verify sensor ECDH public key signature
   4. Exchange ECDH public keys
   5. Both parties compute shared SSK independently
   6. Derive AKEY and RSKEY from SSK

**PART 4: Frame Authentication (During Streaming)**
   1. Verify GMAC_STATE is HIGH (crypto block operational)
   2. Calculate and verify 128-bit GMAC for each frame
   3. Monitor frame counter and trigger SSK update before ssk_fc limit
   4. Handle authentication failures appropriately

FUNCTION: SA_FCH_SensorCertVerify (Sensor Certificate verification)
----------------------------------------------------------------------------------------
After power up or reset, host CPU (MPC4 ECU) shall read and verify the sensor certificate (imager certificate) over SCCB.

Certificate Authentication:
    The sensor certificate is signed using OmniVision's global Private Key.
    The host CPU must authenticate the certificate by verifying it using OmniVision's global Public Key.
    The sensor certificate contains a **public key unique to the individual device**, which will be used for key exchange authentication.

Security Assurance:
    This authentication mechanism ensures that only sensors with valid, OmniVision-signed certificates are trusted, 
    preventing the use of unauthorized or counterfeit sensors.

.. req-sw:: Sensor Certificate Verification on Power-Up or Reset.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_01
   :da_safety_integrity: ASIL B
   :da_test_platform: BSW_SoL
   :da_general_comment: Reviewed with DBE6KOR and KAK8KOR
   :derives:
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   SA_FCH_SensorCertVerify shall verify the sensor certificate.

FUNCTION: SA_FCH_StoreSecurityKeys (Secure Key Storage in RPMB)
----------------------------------------------------------------------------------------
Secure Key Storage:
    After successful certificate verification, the host shall securely store security keys in RPMB (Replay Protected Memory Block).
    
    **Keys to be stored in RPMB:**
    
    * **Sensor Certificate** (X.509v3 DER encoded, max 344 bytes): Contains SECP256R1 public key unique per device
    * **Sensor UID** (48-bit): Used for AKEY and RSKEY generation
    
    **Keys hardcoded in software:**
    
    * **OmniVision Global Public Key**: Hardcoded in ECU software (obtained from OmniVision FAE during development)
    
    **Storage via:**
    
    * A-core RPMB memory via key injection in RB EOL session using RB Secure Access
    * A-core to HSM communication via OP-TEE for certificate verification
    
    .. note::
       OmniVision global public key is hardcoded in the software as it is a static value obtained from supplier.
       Sensor-specific keys (certificate and UID) are stored in RPMB after runtime verification.

.. req-sw:: Store verified security keys in RPMB.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_02
   :da_safety_integrity: ASIL B
   :derives:
   :da_test_platform: BSW_SoL
   :da_general_comment: Reviewed with DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   SA_FCH_StoreSecurityKeys shall securely store sensor certificate and UID in RPMB memory.

FUNCTION: SA_FCH_GenerateECDHKeys (Generate ECDH Key Pair)
----------------------------------------------------------------------------------------
Generate ECDH Key Pair:
    The host/sensor shall generate a **256-bit SECP256R1 ECDH key pair** (public and private keys) for SSK generation.
    The private key must be kept secret, while the public key can be shared with the sensor/host.
    Generated ECDH public key from host/sensor side is **signed by host/sensor private key** and sent over SCCB to
    sensor/host together with its corresponding signature.
    
    .. note::
       The sensor's private key is stored in the sensor's **secure OTP region**, which cannot be accessed after production.

.. req-sw:: Generate ECDH key pair.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_03
   :da_safety_integrity: ASIL B
   :derives:
   :da_test_platform: BSW_SoL
   :da_general_comment: Reviewed with DBE6KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   SA_FCH_GenerateECDHKeys shall generate ECDH key pair for secure communication.
   
FUNCTION: SA_FCH_VerifySensorECDHKeys (Verify Sensor ECDH Key Pair)
----------------------------------------------------------------------------------------
Verify Sensor ECDH Public Key:
    The host shall verify the sensor's ECDH public key received over SCCB.
    The sensor's ECDH public key is signed by the sensor's private key.
    The host must verify this signature using the sensor's public key from the authenticated certificate
    to ensure the ECDH public key has not been tampered with during transmission.

.. req-sw:: Verify ECDH Key pair.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_04
   :da_safety_integrity: ASIL B
   :derives:
   :da_test_platform: BSW_SoL
   :da_general_comment: Reviewed with DBE6KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   SA_FCH_VerifySensorECDHKeys shall verify ECDH key pair for secure communication.

FUNCTION: SA_FCH_GenerateNonceAndIV (Generate NONCE and IV using TRNG)
----------------------------------------------------------------------------------------
Generate Random Parameters:
    Before SSK generation, the host shall generate cryptographic random values using TRNG (True Random Number Generator).
    
    **Parameters to generate:**
    
    * **NONCE** (128-bit/16 bytes): Used for SSK generation to protect against replay attacks
    * **IV** (96-bit/6 bytes): Used as salt for GMAC computation
    
    These values must be written to the sensor via SCCB and stored in RAM for the current power cycle.
    
    .. note::
       Generation performed every power cycle before streaming mode starts.
       Implementation may use ``hb_get_hwrng()`` for hardware random number generation.

.. req-sw:: Generate NONCE and IV using TRNG.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_05
   :da_safety_integrity: ASIL B
   :derives:
   :da_test_platform: BSW_SoL
   :da_general_comment: Reviewed with DBE6KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Submitted
   :da_verification_criteria: 
   :da_cfr_index: Low

   SA_FCH_GenerateNonceAndIV shall generate 128-bit NONCE and 96-bit IV using TRNG.

FUNCTION: SA_FCH_WriteGeometry (Write Geometry Parameters to Sensor)
----------------------------------------------------------------------------------------
Geometry Configuration:
    The host shall write geometry information (GEOM) to the sensor for SR2G calculation.
    
    **Geometry parameters (Table 8.8):**
    
    * **ROWLEN**: Row length
    * **B2G**: Number of blocks for GMAC computation
    * **ROWS**: Number of active image rows
    
    These parameters are used for Starting Row to GMAC (SR2G) calculation.
    
    .. warning::
       Geometry updates during transmission are **not recommended** as they could result in GMAC check failure.

.. req-sw:: Write geometry parameters to sensor.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_06
   :da_safety_integrity: ASIL B
   :derives:
   :da_test_platform: BSW_SoL
   :da_general_comment: Reviewed with DBE6KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria: 
   :da_cfr_index: Low

   SA_FCH_WriteGeometry shall write ROWLEN, B2G, and ROWS parameters to sensor.

FUNCTION: SA_FCH_CalculateSharedSSK (Compute Shared Secret)
----------------------------------------------------------------------------------------
Compute Shared Secret:
    Using the ECDH key exchange mechanism, both the host and sensor shall compute a shared secret using their private key and the other party's public key.
    The shared SSK (Session Symmetric Key) is calculated as follows:
        1. Each party (host and sensor) generates its own ECDH key pair (private and public keys) using SA_FCH_GenerateECDHKeys().
        2. The host and sensor exchange their ECDH public keys securely.
        3. Each party computes the shared secret by performing an ECDH operation using its private key and the received public key from the other party.
        4. The resulting shared secret is then passed through a Key Derivation Function (KDF), such as HKDF with SHA-256, to derive the final SSK used for symmetric encryption.

    This process ensures that both the host and sensor independently derive the same SSK without transmitting it over the communication channel.
    
    **SSK Calculation:**
    
    * Host computes: ``SSK_host = Sensor_ECDH_PUBK × HOST_ECDH_PRVK``
    * Sensor computes: ``SSK_sensor = HOST_ECDH_PUBK × SENSOR_ECDH_PRVK``
    
    Both computations yield the same shared secret SSK.
    
    **Derived Keys for GMAC:**
    
    * GMAC Authentication Key (AKEY): ``AKEY = SHA256(SV || UID || NONCE || 0x01)``
    * Row Select Key (RSKEY): ``RSKEY = SHA256(SV || UID || NONCE || 0x02)``
    
    where ``SV`` is the shared SSK, ``||`` denotes concatenation, and ``0x01/0x02`` are 8-bit unsigned integers.

.. req-sw:: Compute Shared Secret Key (SSK).
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_07
   :da_safety_integrity: ASIL B
   :derives:
   :da_test_platform: BSW_SoL
   :da_general_comment: Reviewed with DBE6KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria: 
   :da_cfr_index: Low

   SA_FCH_CalculateSharedSSK shall compute Shared Secret Key (SSK) for secure communication.

FUNCTION: SA_FCH_AuthenticateFrame (Frame Authentication with GMAC)
----------------------------------------------------------------------------------------
Frame Authentication:
    During video streaming, the host shall authenticate each frame using GMAC (Galois Message Authentication Code).
    The sensor embeds a 128-bit GMAC tag in the column ID row of each frame.
    
    **Pre-streaming Requirements:**
    
    1. ECU triggers GMAC parameters generation (AKEY, RSKEY, SR2G) on both ECU and sensor
    2. ECU verifies ``GMAC_STATE`` register bit (0x1059[0]) is HIGH (crypto block in Operational state)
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
    
    .. note::
       ROI (Region of Interest) method shall be used for GMAC computation (see ``CRYPTO_CONFIG0`` register, Table 8.11).
       Default value ``0x06`` sets ``Ssk_usage`` and ``Full frame mode`` bits to 1.

.. req-sw:: Authenticate video frames using GMAC.
   :id: REQ_SW_SECMANAGER_SECURITY_FCH_08
   :da_safety_integrity: ASIL B
   :derives:
   :da_test_platform: BSW_SoL
   :da_general_comment: Reviewed with DBE6KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: draft
   :da_verification_criteria: 
   :da_cfr_index: Low

   SA_FCH_AuthenticateFrame shall authenticate each video frame by calculating and verifying 128-bit GMAC tag.

Implementation Notes
--------------------

**API Interfaces (To Be Defined)**

Certificate Verification:
   .. code-block:: c
   
      bool verifyCertificate(const uint8_t *cert_p, const uint16_t certSize);

Hardware Random Number Generation:
   .. code-block:: c
   
      // Existing Horizon SDK function
      hb_get_hwrng();  // For NONCE (16 bytes) and IV (6 bytes)

GMAC Operations:
   .. code-block:: c
   
      hb_crypto_gmac_generate();  // For GMAC tag calculation

Key Storage:
   * Interface for RPMB key storage (UID, sensor certificate, global public key)
   * Option 1: Read UID from sensor OTP every power cycle and store in RAM for AKEY/RSKEY generation
   * Sensor ECDH public key stored in RAM (changes every power cycle, not in RPMB)
   * Host ECDH key pair stored in HSM SRAM for current power cycle

**Data Endianness**

All multi-byte values use **big-endian** format per OmniVision specification (Section 8.7.2).

**Configuration Registers**

* ``CRYPTO_CONFIG0``: Default value ``0x06`` (Ssk_usage and Full frame mode bits set to 1)
* ``HOST_AUTH_MODE``: Configures one-way authentication mode
* ``GMAC_STATE`` (0x1059[0]): Must be HIGH before streaming starts

Open Questions
--------------

.. warning::
   The following items require clarification:

   1. **Camera Replacement**: What if the camera is replaced after a certain time period while the ECU is running? 
      Will camera authentication reinitiate automatically?
   
   2. **GEOM Configuration**: What are the specific GEOM0/1 configuration parameters in detail?
   
   3. **Error Handling**: Detailed failure reactions for authentication failures need to be specified.
   
   4. **A-core to HSM Communication**: Specific OP-TEE interface details for certificate verification 
      and secure key management.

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
   
   GMAC_STATE
      Register bit 0x1059[0] indicating crypto block operational state (must be HIGH before streaming)
   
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
   
   RB EOL
      Robert Bosch End-Of-Line (production/provisioning session)
   
   RPMB
      Replay Protected Memory Block (secure storage for keys and certificates)
   
   RSKEY
      Row Select Key: ``RSKEY = SHA256(SV || UID || NONCE || 0x02)``
   
   ROWS2GMAC
      ``ROWS2GMAC = ((B2G × BLOCK_SIZE - 1) / BPR) + 1``
   
   SCCB
      Serial Camera Control Bus (I2C-compatible interface)
   
   SECP256R1
      256-bit elliptic curve parameters (also known as P-256 or prime256v1)
   
   SR2G
      Starting Row to GMAC: ``SR2G = MSB_32_BITS(SHA256(RSKEY || FN)) % (ROWS - ROWS2GMAC)``
   
   SSK
      Session Symmetric Key (shared secret derived from ECDH key exchange)
   
   ssk_fc
      SSK frame counter (crypto frame counter, resets when new AKEY/RSKEY is computed)
   
   TRNG
      True Random Number Generator (hardware-based)
   
   UID
      Unique Identifier (48-bit, from sensor OTP, used in AKEY/RSKEY derivation)
   
   X.509v3
      Public key certificate format version 3

