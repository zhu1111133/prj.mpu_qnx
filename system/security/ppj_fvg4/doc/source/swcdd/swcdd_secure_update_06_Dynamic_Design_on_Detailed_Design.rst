Sequence to do signature verify.

.. uml:: ../uml/secure_update/signature_verify.uml

- Exe_OTAClient calls interface GetHash provided by Exe_SecManager to calculate the hash value of update package "update.zip".
- Exe_SecManager calls related apis provied by libkcapi.so to calculate the hash value of update package "update.zip".
- Exe_OTAClient calls RsaVerify provided by Exe_SecManager, and provide the hash and signture of update package "update.zip".
- Exe_SecManager loads the public key from rpbm and import the public key into hsm.
- Exe_SecManager calls the openssl api EVP_PKEY_verify to verify the signature using the public key loaded in previous step.
- Exe_SecManager return the rsa verify result to Exe_OTAClient.
