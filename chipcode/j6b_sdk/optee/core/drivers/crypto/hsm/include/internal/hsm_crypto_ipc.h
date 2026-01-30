#ifndef _HSM_CRYPTO_IPC_H_
#define _HSM_CRYPTO_IPC_H_

#include <hsm_interface.h>

TEE_Result hsm_crypto_ipc(Hsm_MsgSrvType *crypto_msg, Hsm_CryptoReply **reply_msg);
TEE_Result hsm_trng_ipc(Hsm_MsgSrvType *trng_msg);

#endif  // _HSM_CRYPTO_IPC_H_
