Secure Access
~~~~~~~~~~~~~
OEM Secure Access
^^^^^^^^^^^^^^^^^

.. code-block:: cpp
    :linenos:

     enum crypresult of uint8_t
     {
         SUCCESS = 0,
         FAILURE = 1
     }

    struct getseedresult{
        seed_str of vector<uint8_t>
        result of crypresult
    }

    /**
     * @brief: get seed from ECU.
     * @param[in] seed_len: seed length.
     * @param[out] seed_result: seed result with seed and return status.
     */
    GetSeed(in seed_len of uint32_t, out seed_result of getseedresult)

    struct secaccverifyrequest{
        sec_level of uint32_t
        cmac_str of vector<uint8_t>
    }

    /**
     * @brief: verify secure access response.
     * @param[in] sec_acc_req: response value.
     * @param[out] sec_acc_ver_result: return status.
     */
    SecAccVerify(in sec_acc_req of secaccverifyrequest, out sec_acc_ver_result of crypresult)

Bosch Secure Access
^^^^^^^^^^^^^^^^^^^

.. code-block:: cpp
    :linenos:

    /**
     * @brief: get bosch secure access challenge.
     * @param[out] challenge_result: challenge data.
     */
    GetRBChallenge(out challenge_result of getseedresult)

    /**
     * @brief: get bosch secure access challenge.
     * @param[in] rb_response: response value.
     * @param[out] result: verification result.
     */
    VerifyRBResponse(in rb_response of vector_uint8_t, out result of crypresult)