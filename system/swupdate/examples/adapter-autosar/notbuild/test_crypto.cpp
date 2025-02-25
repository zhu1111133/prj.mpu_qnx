/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_crypto.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks
#include <iostream>
#include <fstream>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "typesdefine.hpp"
#include "ara/crypto/common/entry_point.h"

using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

char* progname;

inline String toHex(const std::uint8_t* buf, const std::size_t len)
{
    if (buf == nullptr)
        return "";
    static const std::uint8_t hexTable[] = "0123456789abcdef";
    const auto outLen = len * 2;
    std::string out;
    out.reserve(outLen);
    for (std::size_t i = 0; i < len; ++i) {
        out.push_back(static_cast<char>(hexTable[(buf[i] >> 4) & 0x0f]));
        out.push_back(static_cast<char>(hexTable[buf[i] & 0x0f]));
    }
    return out;
}

inline String toHex(const ara::core::Vector<ara::core::Byte>& buf)
{
    return toHex(reinterpret_cast<const std::uint8_t*>(buf.data()), buf.size());
}

String generateHash(const Vector<uint8_t>& message)
{
    String hashRes;
    auto providerInstSpecRes = ara::core::InstanceSpecifier::Create("wolfssl");
    if (!providerInstSpecRes) {
        std::cout << providerInstSpecRes.Error().Message();
        return hashRes;
    }

    auto provider = ara::crypto::LoadCryptoProvider(providerInstSpecRes.Value());
    if (!provider) {
        std::cout << "Provider is null" << std::endl;
        return hashRes;
    }

    auto hashCtxRes = provider->CreateHashFunctionCtx(provider->ConvertToAlgId("SHA-256"));
    if (!hashCtxRes) {
        std::cout << "hash context could not be created (algorithm?)";
        return hashRes;
    }
    auto& hashCtx = hashCtxRes.Value();

    {
        auto res = hashCtx->Start();
        if (!res) {
            std::cout << "hash could not start" << std::endl;
            return hashRes;
        }
    }

    {
        ara::crypto::ReadOnlyMemRegion hashMessage{message.data(), message.size()};
        auto res = hashCtx->Update(hashMessage);
        if (!res) {
            std::cout << "hash could not Update" << std::endl;
            return hashRes;
        }
    }

    auto digest = hashCtx->Finish();
    if (!digest) {
        std::cout << "hash could not Finish" << std::endl;
        return hashRes;
    }

    hashRes = toHex(*digest);

    return hashRes;
}

size_t read(std::ifstream& fs, Vector<uint8_t>& dataBlock, UInt32 blockSize)
{
    if (!fs.good() || fs.eof()) return 0;
    dataBlock.resize(blockSize);
    fs.read((char*)dataBlock.data(), blockSize);
    if (fs.eof()) {
        std::cout << "file end" << std::endl;
    }
    return fs.gcount();
}

String generateHash(const String& file)
{
    String hashRes;
    auto providerInstSpecRes = ara::core::InstanceSpecifier::Create("wolfssl");
    if (!providerInstSpecRes) {
        std::cout << providerInstSpecRes.Error().Message();
        return hashRes;
    }

    auto provider = ara::crypto::LoadCryptoProvider(providerInstSpecRes.Value());
    if (!provider) {
        std::cout << "Provider is null" << std::endl;
        return hashRes;
    }

    auto hashCtxRes = provider->CreateHashFunctionCtx(provider->ConvertToAlgId("SHA-256"));
    if (!hashCtxRes) {
        std::cout << "hash context could not be created (algorithm?)";
        return hashRes;
    }
    auto& hashCtx = hashCtxRes.Value();
    {
        auto res = hashCtx->Start();
        if (!res) {
            std::cout << "hash could not start" << std::endl;
            return hashRes;
        }
    }

    std::ifstream fs;
    Vector<uint8_t> dataBlock;
    UInt32 blockSize = 8 * 1024 * 1024;  // 8M
    UInt32 n = 4;
    UInt32 msgSize = blockSize / n;
    fs.open(file.c_str());
    if (!fs.is_open()) {
        std::cout << "could not open: " << file << std::endl;
        return hashRes;
    }
    size_t count = 0;
    while ((count = read(fs, dataBlock, blockSize)) != 0) {
        // looks like VRTE crypto can only handle up to 2M message, let's read big block(8M) from file, and pass 2M to VRTE crypto one time
        for (int i = 0; i < n; i++) {
            if ((i + 1) * msgSize < count) {
                ara::crypto::ReadOnlyMemRegion message{dataBlock.data() + i * msgSize, msgSize};
                auto res = hashCtx->Update(message);
                if (!res) {
                    std::cout << "hash could not Update" << std::endl;
                    return hashRes;
                }
            }
            else {
                ara::crypto::ReadOnlyMemRegion message{dataBlock.data() + i * msgSize, count - i * msgSize};
                auto res = hashCtx->Update(message);
                if (!res) {
                    std::cout << "hash could not Update" << std::endl;
                    return hashRes;
                }
                break;
            };
        }
    }
    auto digest = hashCtx->Finish();
    if (!digest) {
        std::cout << "hash could not Finish" << std::endl;
        return hashRes;
    }

    hashRes = toHex(*digest);
    return hashRes;
}

int main(int argc, char** argv)
{
    String hash;
    if (argc == 1) {
        Vector<std::uint8_t> message{0x88, 0x94, 0x68, 0xb1};
        hash = generateHash(message);
    }
    else if (argc == 2) {
        String file = argv[1];
        hash = generateHash(file);
    }
    std::cout << hash << std::endl;
    return 0;
}
