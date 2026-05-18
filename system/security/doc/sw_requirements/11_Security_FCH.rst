.. _11_Security_FCH:

11. Front Camera Head (FCH) Authentication
==========================================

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
   * OmniVision global public key is stored in the platform keyimage and fetched at runtime
   * No compile-time embedding of the CA key in ECU software

**PART 2: Sensor Authentication (Every Power Cycle)**
   1. Read and verify sensor certificate from sensor OTP
   2. Store sensor certificate (max 344 bytes X.509v3 DER) and UID (48-bit) in RAM.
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
--------------------------------
After power up or reset, host CPU (MPC4 ECU) shall read and verify the sensor certificate (imager certificate).

Sensor Certificate Authentication:
    The sensor certificate is signed using OmniVision's global Private Key.
    The host CPU must authenticate the sensor certificate by verifying it using OmniVision's global Public Key,
    which is fetched at runtime from the platform keyimage partition.
    The sensor certificate contains a **public key unique to the individual device**, which will be used for key exchange authentication.

Security Assurance:
    This authentication mechanism ensures that only sensors with valid, OmniVision-signed certificates are trusted,
    preventing the use of unauthorized or counterfeit sensors.

Secure Key Storage
------------------
After successful certificate verification, the host shall securely store security keys in RAM.

    **Keys stored in keyimage (fetched at runtime):**

    * **OmniVision Global Public Key**: Stored in the platform keyimage partition and
      fetched at runtime by the Security Component.
      This eliminates the need to rebuild ECU firmware when the CA certificate is updated
      and isolates the CA key from the application binary.
      The keyimage is a secure, integrity-protected firmware partition managed by the BSP.

    **Keys to be stored in RAM:**

    * **Sensor Certificate** (X.509v3 DER encoded, max 344 bytes): Contains SECP256R1 public key unique per device
    * **Sensor UID** (48-bit): Used for AKEY and RSKEY generation

    .. note::
       OmniVision global public key is stored in and fetched from the platform keyimage at runtime.
       Sensor-specific keys (certificate and UID) continue to be stored in RAM after runtime verification.
       A-core to HSM communication via OP-TEE for certificate verification.

.. req-sw:: Sensor Certificate Verification on Power-Up or Reset.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_01
   :da_safety_integrity: QM
   :derives: CB_599348, CB_507450
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Agreed
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Power cycle the ECU with a valid OmniVision sensor connected. Verify in security manager
      logs that the sensor certificate is read and verified using the OmniVision
      global public key fetched at runtime from the keyimage partition.
      Method 2: Trigger an ECU reset and confirm certificate verification is re-executed on every
      power-up/reset cycle.
   :da_cfr_index: Low
   :da_req_category: REQ

   The Security Manager shall provide an application programming interface (API) that enables
   the calling software to verify the sensor certificate.

.. req-sw:: Sensor Certificate Verification Failure Handling.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_02
   :da_safety_integrity: QM
   :derives: CB_599348
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Agreed
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Supply a sensor with a tampered certificate. Verify the security manager logs
      SA_FCH_ERR_CERT_INVALID, aborts the authentication sequence, and streaming is not started.
      Method 2: Remove the OmniVision CA key from keyimage and run the authentication sequence.
      Verify SA_FCH_ERR_KEYIMAGE_FAILED is logged and frames are not transmitted.
   :da_cfr_index: Low
   :da_req_category: REQ

   If sensor certificate verification fails, the security manager shall abort the authentication
   sequence, log the failure with an error code, and notify the camera application so that
   streaming is not started.

   .. note::
      Error codes:

      * ``SA_FCH_ERR_CERT_INVALID``: Invalid certificate signature or DER parse error.
      * ``SA_FCH_ERR_KEYIMAGE_FAILED``: OmniVision CA key unavailable from keyimage.

ECDH Key Pair Generation
------------------------
The host/sensor shall generate a **256-bit SECP256R1 ECDH key pair** (public and private keys) for SSK generation.
The private key must be kept secret, while the public key can be shared with the sensor/host.
Generated ECDH public key from host/sensor side is **signed by host/sensor private key** and sent to
sensor/host together with its corresponding signature.

    .. note::
       The ECDH key pair is generated fresh for each power cycle to ensure forward secrecy.
       Implementation may use HSM or OP-TEE for secure key generation.

.. req-sw:: Generate ECDH key pair.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_03
   :da_safety_integrity: QM
   :derives: CB_599348
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: ECDH key pair generation is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Run the FCH authentication sequence and verify through security manager logs that
      a 256-bit SECP256R1 ECDH key pair is generated per power cycle via HSM or OP-TEE.
      Method 2: Confirm the ECDH private key is not exposed outside HSM and the generated public
      key is shared with the sensor during the key exchange phase.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security manager shall generate ECDH key pair for secure communication.

.. req-sw:: ECDH Key Pair Generation Failure Handling.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_04
   :da_safety_integrity: QM
   :derives: CB_599348
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: ECDH key pair generation is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Simulate an HSM failure during ECDH key pair generation. Verify SA_FCH_ERR_HSM_FAILED
      is logged, no public key is shared with the sensor, the partial HSM key handle is invalidated,
      and the authentication sequence is aborted.
   :da_cfr_index: Low
   :da_req_category: REQ

   If the HSM fails to generate the ECDH key pair, the security manager shall not proceed
   to share any public key with the sensor, shall invalidate any partial HSM key handle,
   and shall report the failure with an error code to the camera application. The
   authentication sequence shall be aborted.

   .. note::
      Error codes:

      * ``SA_FCH_ERR_HSM_FAILED``: HSM failed to generate the ECDH key pair.

Sensor ECDH Public Key Verification
------------------------------------
The host shall verify the sensor's ECDH public key signature using the sensor's public key
from the authenticated certificate to ensure the ECDH public key has not been tampered with during transmission.

    **Verification Process:**

    1. Retrieve sensor's certificate public key (stored in RAM)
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
   :id: REQ_SW_SYSTEM_SECURITY_FCH_05
   :da_safety_integrity: QM
   :derives: CB_599348
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: ECDH key verification is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Run the FCH authentication sequence and verify in security manager logs that the
      sensor ECDH public key signature is verified using the certificate public key.
      Method 2: Supply a tampered sensor ECDH public key and confirm the verification failure is
      detected, logged, and the sequence is aborted before SSK computation.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security manager shall verify sensor ECDH public key signature using sensor certificate public key.

.. req-sw:: Sensor ECDH Public Key Signature Verification Failure Handling.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_06
   :da_safety_integrity: QM
   :derives: CB_599348
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: ECDH key verification is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Inject a tampered sensor ECDH public key during authentication. Verify
      SA_FCH_ERR_ECDH_VERIFY_FAILED is logged, the unverified key is discarded and zeroed internally,
      SSK generation is aborted, and streaming is not started.
   :da_cfr_index: Low
   :da_req_category: REQ

   If the sensor ECDH public key signature verification fails, indicating a possible
   man-in-the-middle attack or sensor tampering, the security manager shall discard the
   unverified public key, zero any internal copy, abort the SSK generation sequence, and
   report the failure with an error code to the camera application. Streaming shall not be started.

   .. note::
      Error codes:

      * ``SA_FCH_ERR_ECDH_VERIFY_FAILED``: Sensor ECDH public key signature verification failed.

Random Parameters Generation
-----------------------------
Before SSK generation, the host shall generate cryptographic random values using TRNG (True Random Number Generator).

    **Parameters to generate:**

    * **NONCE** (128-bit/16 bytes): Used for SSK generation to protect against replay attacks
    * **IV** (96-bit/6 bytes): Used as salt for GMAC computation

    These values must be written to the sensor and stored in RAM for the current power cycle.

    .. note::
       Generation performed every power cycle before streaming mode starts.
       Implementation use hardware random number generation.

.. req-sw:: Generate NONCE and IV using TRNG.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_07
   :da_safety_integrity: QM
   :derives: CB_599348
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: NONCE and IV generation is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Run the FCH authentication sequence and verify in security manager logs that a
      128-bit NONCE and 96-bit IV are generated via hardware TRNG before streaming.
      Method 2: Execute the sequence across two separate power cycles and confirm the generated
      NONCE and IV values differ, demonstrating true randomness.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security manager shall generate 128-bit NONCE and 96-bit IV using TRNG.

.. req-sw:: TRNG Generation Failure Handling.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_08
   :da_safety_integrity: QM
   :derives: CB_599348
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: NONCE and IV generation is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Simulate a TRNG hardware failure. Verify SA_FCH_ERR_TRNG_FAILED is logged, output
      buffers are zeroed, the authentication sequence is aborted, and streaming is not started.
      Method 2: Confirm no partial or previously generated random value is reused as a substitute
      for the failed TRNG output.
   :da_cfr_index: Low
   :da_req_category: REQ

   If the hardware TRNG fails to generate the NONCE or IV, the security manager shall not
   use any partial or previously generated random value as a substitute, shall zero the
   output buffers, abort the authentication sequence, and report the failure with an error
   code to the camera application. Streaming shall not be started.

   .. note::
      Error codes:

      * ``SA_FCH_ERR_TRNG_FAILED``: Hardware TRNG failed to generate the NONCE or IV.

Shared Secret Computation
--------------------------
Using the ECDH key exchange mechanism, both the host and sensor shall compute a shared secret using their private key and the other's public key.
The shared SSK (Secret Session Key) is calculated as follows:

    1. Host and sensor generate their own ECDH key pair (private and public keys) as per REQ_SW_SYSTEM_SECURITY_FCH_03.
    2. The host and sensor exchange their ECDH public keys securely.
    3. The host computes the shared secret using its private key and the sensor's public key; the sensor computes the shared secret using its private key and the host's public key.
    4. The resulting shared secret is then passed through a Key Derivation Function (KDF) to derive the final SSK used for symmetric encryption (GMAC Authentication).

This process ensures that both the host and sensor independently derive the same SSK without transmitting it over the communication channel.
The SSK is then used to derive authentication keys (AKEY and RSKEY) required for GMAC frame authentication.

.. req-sw:: Compute Shared Secret Key (SSK).
   :id: REQ_SW_SYSTEM_SECURITY_FCH_09
   :da_safety_integrity: QM
   :derives: CB_599348, CB_507450
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: Computation of SSK is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Complete the ECDH key exchange and verify in security manager logs that the SSK
      is computed and AKEY and RSKEY are derived using SHA-256 KDF from the shared secret.
      Method 2: Confirm the derived AKEY and RSKEY match expected values computed from the SSK,
      sensor UID, and NONCE per the formulas defined in the Glossary.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security manager shall compute Shared Secret Key (SSK) for secure communication.

.. req-sw:: SSK Computation Failure Handling.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_10
   :da_safety_integrity: QM
   :derives: CB_599348, CB_507450
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: Computation of SSK is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Simulate a failure during ECDH shared secret computation. Verify
      SA_FCH_ERR_SSK_COMPUTE_FAILED or SA_FCH_ERR_HSM_FAILED is logged, all intermediate key
      material (SSK, KDF input buffer) is zeroed, no partial key is imported into HSM,
      and streaming is not started.
   :da_cfr_index: Low
   :da_req_category: REQ

   If the ECDH shared secret computation or the SHA-256 KDF derivation of AKEY/RSKEY fails,
   the security manager shall zero all intermediate secret material (SSK, KDF input buffer),
   shall not import any partial key into the HSM, abort the SSK generation sequence, and
   report the failure with an error code to the camera application. Streaming shall not be started.

   .. note::
      Error codes:

      * ``SA_FCH_ERR_SSK_COMPUTE_FAILED``: ECDH shared secret computation or KDF derivation failed.
      * ``SA_FCH_ERR_HSM_FAILED``: HSM failure during SSK computation.

Frame Authentication with GMAC
-------------------------------
During video streaming, the host shall authenticate each frame using GMAC (Galois Message Authentication Code).
The sensor embeds a 128-bit GMAC tag in the column ID row of each frame.

    **Pre-streaming Requirements:**

    1. ECU triggers GMAC parameters generation (AKEY, RSKEY, SR2G) on both ECU and sensor
    2. ECU verifies crypto block is in Operational state
    3. Only after GMAC parameters are ready, ECU triggers sensor for streaming

    **Authentication Process:**

    4. Host calculates 128-bit GMAC code based on frame data using AKEY and geometry (GEOM)
    5. GMAC uses GPRM parameters: ``FRAMEx``, ``GEOM0/1`` (see Table 8.8, Fig 8.10)
    6. Host retrieves the GMAC tag from the column ID row of the received frame
    7. Host compares the calculated GMAC with the received tag
    8. If codes match, frame is authenticated; otherwise, man-in-the-middle attack is detected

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
   :id: REQ_SW_SYSTEM_SECURITY_FCH_11
   :da_safety_integrity: QM
   :derives: CB_599360
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: Authentication of frames is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Start video streaming and verify in security manager logs that a 128-bit GMAC tag
      is calculated and matched for each frame using AKEY and geometry parameters (GEOM).
      Method 2: Inject a frame with a valid GMAC tag and confirm authentication passes. Inject a
      frame with a corrupted GMAC tag and confirm authentication failure is detected and logged.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security manager shall authenticate each video frame by calculating and verifying 128-bit GMAC tag.

.. req-sw:: Frame Authentication Failure Handling.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_12
   :da_safety_integrity: QM
   :derives: CB_599348, CB_599360
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR. Rejection Reason - Frame authentication is not
      implemented on the MPC4 platform: Authentication of frames is part of frame authentication sequence. 
      GMAC dynamic row selection for frame authentication requires copying the full image to DDR per
      frame, impacting system performance; increased DDR bandwidth was not recommended.
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Rejected
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Inject a video frame with an invalid GMAC tag during streaming. Verify
      SA_FCH_ERR_FRAME_AUTH_FAILED is logged with the current frame number, the frame is discarded,
      and the camera application is notified.
      Method 2: Simulate consecutive GMAC failures and confirm SSK rotation or streaming halt
      is triggered as configured by the camera application policy.
      Method 3: Advance the frame counter to approach the ssk_fc limit and verify proactive SSK
      rotation is initiated before the limit is reached (SA_FCH_ERR_SSK_ROTATION_NEEDED).
   :da_cfr_index: Low
   :da_req_category: REQ

   If the GMAC tag of a received video frame does not match the locally computed tag, the
   security manager shall discard the unauthenticated frame, log the failure with an error
   code and the current frame number, and notify the camera application. On repeated
   consecutive failures, the security manager shall trigger SSK rotation or halt streaming
   as configured by the camera application policy. Additionally, if the frame counter
   approaches the ``ssk_fc`` limit, the security manager shall proactively initiate SSK
   update before the limit is reached to avoid an SSK expiry condition.

   .. note::
      Error codes:

      * ``SA_FCH_ERR_FRAME_AUTH_FAILED``: GMAC tag of received frame does not match locally computed tag.
      * ``SA_FCH_ERR_SSK_ROTATION_NEEDED``: Frame counter approaching the ``ssk_fc`` limit; SSK rotation required.

EEPROM Data Verification
------------------------
The security manager shall verify the integrity and consistency of the FCH EEPROM data to ensure that the Host (FVG4)
communicates with a valid and correctly paired FCH sensor within the same power cycle.

The verification is performed in two steps:

**Step 1 — ECDSA-256 Signature Verification (Integrity):**
    The EEPROM Read-Only (RO) section data is read and its ECDSA-256 signature is
    verified using the EEPROM ECDSA public key.

**Step 2 — Pairing Consistency Check:**
    After successful signature verification, the UID and sensor certificate (public key / serial
    number) are read from the EEPROM and compared against the corresponding values obtained
    during the earlier sensor authentication step and held in RAM. A match confirms the EEPROM
    belongs to the currently authenticated sensor.

.. note::
   EEPROM data verification shall be performed on every power cycle.

.. req-sw:: FCH EEPROM Data Integrity and Consistency Verification.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_13
   :da_safety_integrity: QM
   :derives: CB_599358
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Agreed
   :da_test_platform: BSW_HoL
   :da_verification_criteria: 1. Power cycle the ECU with a valid FCH sensor and its corresponding EEPROM.
                              1. Allow sensor authentication to complete.
                              2. Trigger EEPROM data verification and check the security manager logs for all of the following:
                                 a) EEPROM RO section ECDSA-256 signature verification result = PASS.
                                 b) UID read from EEPROM matches the UID held in RAM from the sensor authentication step.
                                 c) Sensor certificate (public key / serial number) read from EEPROM matches the value held in RAM.
   :da_cfr_index: Low
   :da_req_category: REQ

   The security manager shall provide an API to validate EEPROM data by verifying the 
   ECDSA-256 signature and matching the EEPROM UID and sensor certificate against
   RAM-held sensor authentication data.

.. req-sw:: FCH EEPROM–Sensor Mismatch Detection.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_14
   :da_safety_integrity: QM
   :derives: CB_599358
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Agreed
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Modify the UID or sensor certificate data stored in the EEPROM, Power cycle the ECU with the
      modified EEPROM and a valid FCH sensor. Verify that ECDSA-256 signature verification fails(data tampered) 
      and the mismatch is logged as ``SA_FCH_ERR_EEPROM_MISMATCH``.
      Method 2: Connect an EEPROM from a different FCH sensor (valid EEPROM but wrong pairing).
      Verify that ECDSA-256 signature verification succeeds but the UID or sensor certificate
      does not match the RAM-held values, the mismatch is logged as ``SA_FCH_ERR_EEPROM_MISMATCH``.
   :da_cfr_index: Low
   :da_req_category: REQ

   If the UID or sensor certificate (public key / serial number) read from the EEPROM does not
   match the corresponding values obtained during the sensor authentication step, the security
   manager shall report the mismatch with an error code.

   .. note::
      Error codes:

      * ``SA_FCH_ERR_EEPROM_MISMATCH``: UID or sensor certificate does not match the
        RAM-held values from the sensor authentication step.

.. req-sw:: FCH Sensor Pairing Consistency Check on Every Power Cycle.
   :id: REQ_SW_SYSTEM_SECURITY_FCH_15
   :da_safety_integrity: QM
   :derives: CB_599358
   :da_general_comment: Reviewed with UGA5KOR, DBE6KOR and KAK8KOR
   :da_safety_relevance: No
   :da_security_relevance: Yes
   :da_status: Agreed
   :da_test_platform: BSW_HoL
   :da_verification_criteria: Method 1: Power cycle the ECU multiple times with the same valid FCH sensor and paired EEPROM.
      Verify that the sensor pairing consistency check (UID and sensor certificate comparison
      between EEPROM and RAM-held sensor authentication data) is executed and logged on every
      power cycle without exception.
      Method 2: Replace the sensor with a different FCH sensor between power cycles. Verify that
      the pairing consistency check detects the sensor change and logs ``SA_FCH_ERR_EEPROM_MISMATCH``.
   :da_cfr_index: Low
   :da_req_category: REQ

   On every power cycle, the sensor pairing consistency check shall be performed to confirm
   that the currently authenticated sensor (identified by UID and sensor certificate) matches
   the paired sensor recorded in the EEPROM, ensuring the same sensor is connected across
   power cycles and detecting any sensor substitution.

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

   ECDSA
      Elliptic Curve Digital Signature Algorithm (256-bit, used for EEPROM RO section signature verification)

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

   KMS
      Key Management System (secure storage for ECDSA private keys)

   MIPI
      Mobile Industry Processor Interface (video data streaming interface)

   NONCE
      Number used ONCE (128-bit/16 bytes, protects against replay attacks)

   OP-TEE
      Open Portable Trusted Execution Environment

   OTP
      One-Time Programmable memory (secure storage for sensor's private key)

   RO
      Read-Only section of the FCH EEPROM; contains signed data used for ECDSA-256 signature verification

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
      Unique Identifier (48-bit, from sensor OTP)

   X.509v3
      Public key certificate format version 3
