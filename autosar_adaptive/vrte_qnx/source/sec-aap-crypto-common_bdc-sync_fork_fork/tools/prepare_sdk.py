#!/usr/bin/python3

import sys
import shutil
import os

ipc_install_dir = 'ipc'
ipc_headers = [
    ['source/crypto_ipc/inc/IpcCommonTypes.hpp', 'ipc/IpcCommonTypes.hpp'],
    ['source/crypto_ipc/inc/Connection.hpp', 'ipc/Connection.hpp'],
    ['source/crypto_ipc/inc/IpcErrorCode.hpp', 'ipc/IpcErrorCode.hpp'],
    ['source/crypto_ipc/inc/ipcConfig.hpp', 'ipc/ipcConfig.hpp'],
    ['source/crypto_ipc/inc/CryptoProvidersIds.hpp', 'ipc/CryptoProvidersIds.hpp']
]

api_install_dir = 'api'
api_headers = [
    ['source/util/guid.hpp', 'util/guid.hpp'],
    ['source/crypto_api/inc/ObjectHandles.hpp', 'api/ObjectHandles.hpp']
]

providers_install_dir = 'providers'
providers_headers = [
    ['source/crypto_daemon/svc/providers/AuthCipher.hpp', 'providers/AuthCipher.hpp'],
    ['source/crypto_daemon/svc/providers/BlockCipher.hpp', 'providers/BlockCipher.hpp'],
    ['source/crypto_daemon/svc/providers/CryptoProvider.hpp', 'providers/CryptoProvider.hpp'],
    ['source/crypto_daemon/svc/providers/DecryptorPrivate.hpp', 'providers/DecryptorPrivate.hpp'],
    ['source/crypto_daemon/svc/providers/IDynamicProvider.hpp', 'providers/IDynamicProvider.hpp'],
    ['source/crypto_daemon/svc/providers/EncryptorPublic.hpp', 'providers/EncryptorPublic.hpp'],
    ['source/crypto_daemon/svc/providers/Entrypoint.hpp', 'providers/Entrypoint.hpp'],
    ['source/crypto_daemon/svc/providers/Factory.hpp', 'providers/Factory.hpp'],
    ['source/crypto_daemon/svc/providers/HashFunc.hpp', 'providers/HashFunc.hpp'],
    ['source/crypto_daemon/svc/providers/KeyAgree.hpp', 'providers/KeyAgree.hpp'],
    ['source/crypto_daemon/svc/providers/KeyDecapsulator.hpp', 'providers/KeyDecapsulator.hpp'],
    ['source/crypto_daemon/svc/providers/KeyDerivFunc.hpp', 'providers/KeyDerivFunc.hpp'],
    ['source/crypto_daemon/svc/providers/KeyEncapsulator.hpp', 'providers/KeyEncapsulator.hpp'],
    ['source/crypto_daemon/svc/providers/KeyWrapper.hpp', 'providers/KeyWrapper.hpp'],
    ['source/crypto_daemon/svc/providers/Mac.hpp', 'providers/Mac.hpp'],
    ['source/crypto_daemon/svc/providers/MsgRecovery.hpp', 'providers/MsgRecovery.hpp'],
    ['source/crypto_daemon/svc/providers/Rng.hpp', 'providers/Rng.hpp'],
    ['source/crypto_daemon/svc/providers/SigEncode.hpp', 'providers/SigEncode.hpp'],
    ['source/crypto_daemon/svc/providers/Signer.hpp', 'providers/Signer.hpp'],
    ['source/crypto_daemon/svc/providers/StreamCipher.hpp', 'providers/StreamCipher.hpp'],
    ['source/crypto_daemon/svc/providers/Verifier.hpp', 'providers/Verifier.hpp'],
    ['source/crypto_daemon/svc/providers/PersistentKeyStorage.hpp', 'providers/PersistentKeyStorage.hpp'],
    ['source/crypto_daemon/svc/providers/EphemeralKeyStorage.hpp', 'providers/EphemeralKeyStorage.hpp'],
]

datastore_install_dir = 'datastore'
datastore_headers = [
    ['source/crypto_daemon/svc/datastore/DataStore.hpp', 'datastore/DataStore.hpp'],
    ['source/crypto_daemon/svc/datastore/HashFunc.hpp', 'datastore/HashFunc.hpp'],
    ['source/crypto_daemon/svc/datastore/Kdf.hpp', 'datastore/Kdf.hpp'],
    ['source/crypto_daemon/svc/datastore/KeyWrapper.hpp', 'datastore/KeyWrapper.hpp'],
]

ksp_install_dir = 'ksp'
ksp_headers = [
    ['source/crypto_daemon/svc/ksp/IKeyStorageProvider.hpp', 'ksp/IKeyStorageProvider.hpp'],
    ['source/crypto_daemon/svc/ksp/IMemoryManager.hpp', 'ksp/IMemoryManager.hpp'],
    ['source/crypto_daemon/svc/ksp/KeyStorageProviderHandles.hpp', 'ksp/KeyStorageProviderHandles.hpp'],
]

util_install_dir = 'util'
util_headers = [
    ['source/util/AdaptiveCryptoUtils.hpp', 'util/AdaptiveCryptoUtils.hpp'],
    ['source/crypto_api/inc/AlgId.hpp', 'util/AlgId.hpp'],
    ['source/util/BytesUtil.hpp', 'util/BytesUtil.hpp'],
    ['source/util/CryptoLog.hpp', 'util/CryptoLog.hpp'],
]

def add_relative_source_path(source):
    return source

def add_relative_destination_path(destination, sdk_destination):
    return sdk_destination + "/" + destination

# main function 
def main(argv):
    if len(argv) == 2:
        source_directory = argv[0]
        destination_directory = argv[1]
    else:
        print("Source and Destination path not specified, program will terminate")
        return 1

    print(f"Generating plugin SDK into %s" % destination_directory)
    print(f"Installing from %s" % source_directory)
    print(f"Current working directory %s" % os.getcwd())

    # prepare_installation_directories
    for dir in [api_install_dir, ipc_install_dir, providers_install_dir, datastore_install_dir, ksp_install_dir, util_install_dir]:
        install_dir = destination_directory + "/" + dir
        if os.path.exists(install_dir):
            shutil.rmtree(install_dir)
        os.mkdir(install_dir)
    
    # copy all files
    for source, destination in api_headers + ipc_headers + providers_headers + datastore_headers + ksp_headers + util_headers:
        source_path = add_relative_source_path(source)
        destination_path = add_relative_destination_path(destination, destination_directory)
        print(f"Installing %s to destination path %s" % (source_path, destination_path))
        try:
            shutil.copy2(source_path, destination_path)
        except Exception as ex:
            print(f"Error: %s, please check spelling or build results" % ex)

    return 0

if __name__ == "__main__":
   main(sys.argv[1:])

