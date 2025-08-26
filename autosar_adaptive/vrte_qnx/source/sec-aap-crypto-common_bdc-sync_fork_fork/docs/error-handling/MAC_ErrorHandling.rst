MAC
================

**Error Handling review for MessageAuthnCode**

.. list-table::
   :header-rows: 1
   :widths: 5 25 25 25 25 25
   :stub-columns: 1
   
   *  -  SWS ID
      -  API
      -  DESCRIPTION
      -  REQUEST STATUS
      -  STATUS
      -  Note
   *  -  [SWS_CRYPT_01201]
      -  MessageAuthnCodeCtx::Start(ReadOnlyMemRegion)
      -  shall return kUninitializedContext error if the context was not initialized by deploying a key
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7. Current implementation throws kUnespectedValue if AlgId != CMAC_AES or GMAC_AES which is not specified in chapter 7.
   *  -  [SWS_CRYPT_01201]
      -  MessageAuthnCodeCtx::Start(ReadOnlyMemRegion)
      -  shall return kInvalidInputSize error if the size of provided IV is not supported 
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01201]
      -  MessageAuthnCodeCtx::Start(ReadOnlyMemRegion)
      -  shall return  kUnsupported error if if the base algorithm principally does not support the IV variation, but provided IV value is not empty
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01203]
      -  MessageAuthnCodeCtx::Start(SecretSeed)
      -  shall return kUninitializedContext error if the context was not initialized by deploying a key
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7. Current implementation throws kUnespectedValue if AlgId != CMAC_AES or GMAC_AES which is not specified in chapter 7.
   *  -  [SWS_CRYPT_01203]
      -  MessageAuthnCodeCtx::Start(SecretSeed)
      -  shall return kInvalidInputSize error if the size of provided secret seed is not supported 
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01203]
      -  MessageAuthnCodeCtx::Start(SecretSeed)
      -  shall return kUnsupported if the base algorithm does not support the secret seed variation
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01203]
      -  MessageAuthnCodeCtx::Start(SecretSeed)
      -  shall return kUsageViolation error if this transformation type is prohibited by the "allowed usage" restrictions of the provided SecretSeed object
      -  valid requirements - correct implementation
      -  Accepted
      -  More information is needed in order to handle this error. Which type of AllowedUsageFlags should we use for MAC ? Should we use kAllowSignature ? Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7.
   *  -  [SWS_CRYPT_01204]
      -  MessageAuthnCodeCtx::Update(RestrictedUseObject), MessageAuthnCodeCtx::Update(ReadOnlyMemRegion)
      -  shall return kProcessingNotStarted error if the digest calculation was not initiated by a call of the Start() method
      -  valid requirements - correct implementation
      -  Accepted
      -  Current implementation throws kUnexpectedValue if AlgId != CMAC_AES or GMAC_AES which is not specified in chapter 7.
   *  -  [SWS_CRYPT_01204]
      -  MessageAuthnCodeCtx::Update(std::uint8_t)
      -  shall return kProcessingNotStarted error if the digest calculation was not initiated by a call of the Start() method
      -  valid requirements - missing implementation
      -  Accepted
      -  This method is not implemented. Current implementetion returns only kUnsupported error.
   *  -  [SWS_CRYPT_01207]
      -  MessageAuthnCodeCtx::Finish()
      -  shall return kProcessingNotStarted error if Start has not been successfully called before
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7. Current implementation throws kUnespectedValue if AlgId != CMAC_AES or GMAC_AES which is not specified in chapter 7.
   *  -  [SWS_CRYPT_01207]
      -  MessageAuthnCodeCtx::Finish()
      -  shall return kUsageViolation error if Update has not been called successfully after the last call to Start
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01210]
      -  MessageAuthnCodeCtx::GetDigest()
      -  shall return kProcessingNotFinished error if the digest calculation was not finished by a call of the Finish() method
      -  valid requirements - correct implementation
      -  Accepted
      -  Overall the implementation it`s wrong due to unhandled errors which are specified in chapter 7. Current implementation throws kUnespectedValue if AlgId != CMAC_AES or GMAC_AES which is not specified in chapter 7.
   *  -  [SWS_CRYPT_01210]
      -  MessageAuthnCodeCtx::GetDigest()
      -  shall return UsageViolation error if the buffered digest belongs to a MAC/HMAC/AE/AEAD context initialized by a key without kAllowSignature permission
      -  valid requirements - missing implementation
      -  Accepted
      -  n/a
   *  -  [SWS_CRYPT_01211]
      -  MessageAuthnCodeCtx::SetKey()
      -  shall return kIncompatibleObject error if the provided key object is incompatible with this symmetric key context
      -  valid requirements - correct implementation
      -  Accepted
      -  Current implementation throws kUnespectedValue if AlgId != CMAC_AES or GMAC_AES which is not specified in chapter 7.
   *  -  [SWS_CRYPT_01211]
      -  MessageAuthnCodeCtx::SetKey()
      -  shall return kUsageViolation error if the transformation type associated with this context is prohibited by the "allowed usage"restrictions of provided key object
      -  valid requirements - correct implementation
      -  Accepted
      -  Current implementation throws kUnespectedValue if AlgId != CMAC_AES or GMAC_AES which is not specified in chapter 7.
