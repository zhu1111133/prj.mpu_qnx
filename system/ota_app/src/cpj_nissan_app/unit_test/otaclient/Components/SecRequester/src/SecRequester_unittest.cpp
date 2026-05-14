#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include <zlib.h>

#define private public
#define protected public
#include "stub/SecRequester.hpp"
#include "stub/otaclientpath.hpp"
#undef protected
#undef private

#include "gtest/gtest.h"

namespace bosch { namespace bsw { namespace otaclient {
bool g_stub_dummy_security_container = false;
}}}  // namespace bosch::bsw::otaclient

namespace {

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class SecRequesterTest : public ::testing::Test {
protected:
    static constexpr std::size_t kHeaderSize = 4096U;
    static constexpr std::size_t kEcdsaSize = 351U;
    static constexpr std::size_t kIvOffset = 0xF00U;
    static constexpr std::size_t kIvSize = 16U;
    static constexpr std::size_t kHashOffset = 0xE00U;
    static constexpr std::size_t kHashSize = 32U;
    static constexpr std::size_t kCrcSize = 4U;

    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        event = std::make_shared<Event>();
        requester = std::make_unique<SecRequester>(*paraRef, event);
        g_stub_dummy_security_container = false;
        StubResetSignatureVerifyCalled();
        StubResetDecryptCalled();
    }

    void TearDown() override
    {
        for (const auto& f : tmpFiles_) {
            std::remove(f.c_str());
        }
    }

    std::string tmpFile(const std::string& name)
    {
        std::string path = "/tmp/ut_sec_" + name;
        tmpFiles_.push_back(path);
        return path;
    }

    std::vector<uint8_t> createValidHeader()
    {
        std::vector<uint8_t> header(kHeaderSize, 0xAB);
        for (std::size_t i = 0; i < kEcdsaSize; ++i) {
            header[i] = static_cast<uint8_t>(i & 0xFF);
        }
        for (std::size_t i = 0; i < kIvSize; ++i) {
            header[kIvOffset + i] = static_cast<uint8_t>(0x10 + i);
        }
        for (std::size_t i = 0; i < kHashSize; ++i) {
            header[kHashOffset + i] = static_cast<uint8_t>(0x20 + i);
        }
        uLong crc = crc32(0L, Z_NULL, 0);
        crc = crc32(crc, header.data(), static_cast<uInt>(kHeaderSize - kCrcSize));
        header[kHeaderSize - 4] = static_cast<uint8_t>((crc >> 24) & 0xFF);
        header[kHeaderSize - 3] = static_cast<uint8_t>((crc >> 16) & 0xFF);
        header[kHeaderSize - 2] = static_cast<uint8_t>((crc >> 8) & 0xFF);
        header[kHeaderSize - 1] = static_cast<uint8_t>(crc & 0xFF);
        return header;
    }

    std::vector<uint8_t> createDummyHeader()
    {
        auto header = createValidHeader();
        const std::array<uint8_t, kIvSize> dummyIv{
            0x11, 0x22, 0x33, 0x44,
            0x55, 0x66, 0x77, 0x88,
            0x99, 0xAA, 0xBB, 0xCC,
            0xDD, 0xEE, 0xFF, 0x11};

        for (std::size_t index = 0; index < dummyIv.size(); ++index) {
            header[kIvOffset + index] = dummyIv[index];
        }

        uLong crc = crc32(0L, Z_NULL, 0);
        crc = crc32(crc, header.data(), static_cast<uInt>(kHeaderSize - kCrcSize));
        header[kHeaderSize - 4] = static_cast<uint8_t>((crc >> 24) & 0xFF);
        header[kHeaderSize - 3] = static_cast<uint8_t>((crc >> 16) & 0xFF);
        header[kHeaderSize - 2] = static_cast<uint8_t>((crc >> 8) & 0xFF);
        header[kHeaderSize - 1] = static_cast<uint8_t>(crc & 0xFF);
        return header;
    }

    void writeFile(const std::string& path, const std::vector<uint8_t>& data)
    {
        std::ofstream f(path, std::ios::binary | std::ios::trunc);
        f.write(reinterpret_cast<const char*>(data.data()),
                static_cast<std::streamsize>(data.size()));
    }

    std::vector<uint8_t> makeContainer(const std::vector<uint8_t>& hdr,
                                       std::size_t payloadSize = 500)
    {
        std::vector<uint8_t> container;
        container.insert(container.end(), hdr.begin(), hdr.end());
        std::vector<uint8_t> payload(payloadSize, 0xDD);
        container.insert(container.end(), payload.begin(), payload.end());
        return container;
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    Event::Ptr event;
    std::unique_ptr<SecRequester> requester;
    std::vector<std::string> tmpFiles_;
};

// ── Constructor and lifecycle ───────────────────────────────────────────

TEST_F(SecRequesterTest, ConstructionDoesNotCrash)
{
    EXPECT_NE(requester, nullptr);
}

TEST_F(SecRequesterTest, StartAndStopLifecycle)
{
    requester->start();
    requester->stop();
}

// ── CalculateCrc32 ──────────────────────────────────────────────────────

TEST_F(SecRequesterTest, CalculateCrc32_KnownData)
{
    Vector<UInt8> data = {0x01, 0x02, 0x03, 0x04};
    UInt32 crc = requester->CalculateCrc32(data, data.size());
    EXPECT_NE(crc, 0u);
    EXPECT_EQ(crc, requester->CalculateCrc32(data, data.size()));
}

// ── ProcessSecureContainerHeader ────────────────────────────────────────

TEST_F(SecRequesterTest, ProcessSecureContainerHeader_FileNotFound)
{
    EXPECT_FALSE(requester->ProcessSecureContainerHeader(
        "/tmp/nonexistent_ut.bin", tmpFile("h.bin"), tmpFile("e.bin")));
}

TEST_F(SecRequesterTest, ProcessSecureContainerHeader_FileTooSmall)
{
    auto path = tmpFile("small.bin");
    writeFile(path, std::vector<uint8_t>(100, 0x00));
    EXPECT_FALSE(requester->ProcessSecureContainerHeader(
        path, tmpFile("h2.bin"), tmpFile("e2.bin")));
}

TEST_F(SecRequesterTest, ProcessSecureContainerHeader_OutputHeaderCannotOpen)
{
    auto container = tmpFile("c1.bin");
    writeFile(container, createValidHeader());
    EXPECT_FALSE(requester->ProcessSecureContainerHeader(
        container, "/nonexistent_dir/h.bin", tmpFile("e3.bin")));
}

TEST_F(SecRequesterTest, ProcessSecureContainerHeader_OutputEncryptedCannotOpen)
{
    auto container = tmpFile("c2.bin");
    writeFile(container, makeContainer(createValidHeader()));
    EXPECT_FALSE(requester->ProcessSecureContainerHeader(
        container, tmpFile("h4.bin"), "/nonexistent_dir/e.bin"));
}

TEST_F(SecRequesterTest, ProcessSecureContainerHeader_Success)
{
    auto container = tmpFile("c3.bin");
    auto header = tmpFile("h5.bin");
    auto encrypted = tmpFile("e5.bin");
    writeFile(container, makeContainer(createValidHeader(), 1024));

    EXPECT_TRUE(requester->ProcessSecureContainerHeader(container, header, encrypted));

    std::ifstream hf(header, std::ios::binary | std::ios::ate);
    EXPECT_EQ(hf.tellg(), static_cast<std::streampos>(kHeaderSize));

    std::ifstream ef(encrypted, std::ios::binary | std::ios::ate);
    EXPECT_EQ(ef.tellg(), static_cast<std::streampos>(1024));
}

TEST_F(SecRequesterTest, ProcessSecureContainerHeader_HeaderOnlyNoPayload)
{
    auto container = tmpFile("c4.bin");
    auto header = tmpFile("h6.bin");
    auto encrypted = tmpFile("e6.bin");
    writeFile(container, createValidHeader());

    EXPECT_TRUE(requester->ProcessSecureContainerHeader(container, header, encrypted));
}

// ── ProcessDummySecureContainerPayload ──────────────────────────────────

TEST_F(SecRequesterTest, ProcessDummySecureContainerPayload_FileNotFound)
{
    EXPECT_FALSE(requester->ProcessDummySecureContainerPayload(
        "/tmp/nonexistent_ut.bin", tmpFile("d.bin")));
}

TEST_F(SecRequesterTest, ProcessDummySecureContainerPayload_FileTooSmall)
{
    auto path = tmpFile("ds.bin");
    writeFile(path, std::vector<uint8_t>(100, 0x00));
    EXPECT_FALSE(requester->ProcessDummySecureContainerPayload(path, tmpFile("d2.bin")));
}

TEST_F(SecRequesterTest, ProcessDummySecureContainerPayload_OutputCannotOpen)
{
    auto container = tmpFile("dc.bin");
    writeFile(container, makeContainer(createValidHeader()));
    EXPECT_FALSE(requester->ProcessDummySecureContainerPayload(
        container, "/nonexistent_dir/d.bin"));
}

TEST_F(SecRequesterTest, ProcessDummySecureContainerPayload_Success)
{
    auto container = tmpFile("dc2.bin");
    auto decrypted = tmpFile("dd.bin");
    writeFile(container, makeContainer(createValidHeader(), 800));

    EXPECT_TRUE(requester->ProcessDummySecureContainerPayload(container, decrypted));

    std::ifstream df(decrypted, std::ios::binary | std::ios::ate);
    EXPECT_EQ(df.tellg(), static_cast<std::streampos>(800));
}

TEST_F(SecRequesterTest, ProcessDummySecureContainerPayload_HeaderOnlyNoPayload)
{
    auto container = tmpFile("dc3.bin");
    auto decrypted = tmpFile("dd2.bin");
    writeFile(container, createValidHeader());

    EXPECT_TRUE(requester->ProcessDummySecureContainerPayload(container, decrypted));

    std::ifstream df(decrypted, std::ios::binary | std::ios::ate);
    EXPECT_EQ(df.tellg(), static_cast<std::streampos>(0));
}

// ── VerifySecureHeaderCrc ───────────────────────────────────────────────

TEST_F(SecRequesterTest, VerifySecureHeaderCrc_FileNotFound)
{
    EXPECT_FALSE(requester->VerifySecureHeaderCrc("/tmp/nonexistent_ut.bin"));
}

TEST_F(SecRequesterTest, VerifySecureHeaderCrc_EmptyFile)
{
    auto path = tmpFile("empty.bin");
    writeFile(path, {});
    EXPECT_FALSE(requester->VerifySecureHeaderCrc(path));
}

TEST_F(SecRequesterTest, VerifySecureHeaderCrc_TooSmallForCrc)
{
    auto path = tmpFile("tiny.bin");
    writeFile(path, {0x01, 0x02, 0x03});
    EXPECT_FALSE(requester->VerifySecureHeaderCrc(path));
}

TEST_F(SecRequesterTest, VerifySecureHeaderCrc_InvalidCrc)
{
    auto path = tmpFile("badcrc.bin");
    auto header = createValidHeader();
    header[kHeaderSize - 1] ^= 0xFF;
    writeFile(path, header);
    EXPECT_FALSE(requester->VerifySecureHeaderCrc(path));
}

TEST_F(SecRequesterTest, VerifySecureHeaderCrc_ValidCrc)
{
    auto path = tmpFile("goodcrc.bin");
    writeFile(path, createValidHeader());
    EXPECT_TRUE(requester->VerifySecureHeaderCrc(path));
}

// ── ExtractSecureHeaderEcdsa ────────────────────────────────────────────

TEST_F(SecRequesterTest, ExtractSecureHeaderEcdsa_FileNotFound)
{
    EXPECT_FALSE(requester->ExtractSecureHeaderEcdsa(
        "/tmp/nonexistent_ut.bin", tmpFile("ec.bin")));
}

TEST_F(SecRequesterTest, ExtractSecureHeaderEcdsa_FileTooSmall)
{
    auto path = tmpFile("se.bin");
    writeFile(path, std::vector<uint8_t>(100, 0x00));
    EXPECT_FALSE(requester->ExtractSecureHeaderEcdsa(path, tmpFile("ec2.bin")));
}

TEST_F(SecRequesterTest, ExtractSecureHeaderEcdsa_OutputCannotOpen)
{
    auto header = tmpFile("hec.bin");
    writeFile(header, createValidHeader());
    EXPECT_FALSE(requester->ExtractSecureHeaderEcdsa(header, "/nonexistent_dir/ec.bin"));
}

TEST_F(SecRequesterTest, ExtractSecureHeaderEcdsa_Success)
{
    auto header = tmpFile("hec2.bin");
    auto ecdsa = tmpFile("ecok.bin");
    writeFile(header, createValidHeader());

    EXPECT_TRUE(requester->ExtractSecureHeaderEcdsa(header, ecdsa));

    std::ifstream ef(ecdsa, std::ios::binary | std::ios::ate);
    EXPECT_EQ(ef.tellg(), static_cast<std::streampos>(kEcdsaSize));
}

// ── ExtractIvFromSecureHeader ───────────────────────────────────────────

TEST_F(SecRequesterTest, ExtractIvFromSecureHeader_FileNotFound)
{
    Array<UInt8, 16> iv{};
    EXPECT_FALSE(requester->ExtractIvFromSecureHeader("/tmp/nonexistent_ut.bin", iv));
}

TEST_F(SecRequesterTest, ExtractIvFromSecureHeader_FileTooSmall)
{
    auto path = tmpFile("siv.bin");
    writeFile(path, std::vector<uint8_t>(100, 0x00));
    Array<UInt8, 16> iv{};
    EXPECT_FALSE(requester->ExtractIvFromSecureHeader(path, iv));
}

TEST_F(SecRequesterTest, ExtractIvFromSecureHeader_Success)
{
    auto header = tmpFile("hiv.bin");
    writeFile(header, createValidHeader());
    Array<UInt8, 16> iv{};

    EXPECT_TRUE(requester->ExtractIvFromSecureHeader(header, iv));

    for (std::size_t i = 0; i < kIvSize; ++i) {
        EXPECT_EQ(iv[i], static_cast<uint8_t>(0x10 + i));
    }
}

// ── ExtractContainerHashFromSecureHeader ────────────────────────────────

TEST_F(SecRequesterTest, ExtractContainerHashFromSecureHeader_FileNotFound)
{
    Array<UInt8, 32> hash{};
    EXPECT_FALSE(requester->ExtractContainerHashFromSecureHeader(
        "/tmp/nonexistent_ut.bin", hash));
}

TEST_F(SecRequesterTest, ExtractContainerHashFromSecureHeader_FileTooSmall)
{
    auto path = tmpFile("shash.bin");
    writeFile(path, std::vector<uint8_t>(100, 0x00));
    Array<UInt8, 32> hash{};
    EXPECT_FALSE(requester->ExtractContainerHashFromSecureHeader(path, hash));
}

TEST_F(SecRequesterTest, ExtractContainerHashFromSecureHeader_Success)
{
    auto header = tmpFile("hhash.bin");
    writeFile(header, createValidHeader());
    Array<UInt8, 32> hash{};

    EXPECT_TRUE(requester->ExtractContainerHashFromSecureHeader(header, hash));

    for (std::size_t i = 0; i < kHashSize; ++i) {
        EXPECT_EQ(hash[i], static_cast<uint8_t>(0x20 + i));
    }
}

// ── SecureContainerPreprocess ───────────────────────────────────────────

TEST_F(SecRequesterTest, SecureContainerPreprocess_Success)
{
    auto container = tmpFile("pp_c.bin");
    auto header = tmpFile("pp_h.bin");
    auto encrypted = tmpFile("pp_e.bin");
    auto ecdsa = tmpFile("pp_ec.bin");
    writeFile(container, makeContainer(createValidHeader(), 500));

    Array<UInt8, 16> iv{};
    Array<UInt8, 32> hash{};
    DiagSecurityVerifyRes::SecurityVerifyResult result;

    EXPECT_TRUE(requester->SecureContainerPreprocess(
        container, header, encrypted, ecdsa, iv, hash, result));
}

TEST_F(SecRequesterTest, SecureContainerPreprocess_SplitFails)
{
    Array<UInt8, 16> iv{};
    Array<UInt8, 32> hash{};
    DiagSecurityVerifyRes::SecurityVerifyResult result;

    EXPECT_FALSE(requester->SecureContainerPreprocess(
        "/tmp/nonexistent_ut.bin", tmpFile("f1.bin"), tmpFile("f2.bin"),
        tmpFile("f3.bin"), iv, hash, result));
    EXPECT_EQ(result,
              DiagSecurityVerifyRes::SecurityVerifyResult::E_ProcessSecureContainerHeader_FAIL);
}

TEST_F(SecRequesterTest, SecureContainerPreprocess_CrcFails)
{
    auto container = tmpFile("pp_crc_c.bin");
    auto header = tmpFile("pp_crc_h.bin");
    auto encrypted = tmpFile("pp_crc_e.bin");
    auto ecdsa = tmpFile("pp_crc_ec.bin");
    auto hdr = createValidHeader();
    hdr[kHeaderSize - 1] ^= 0xFF;
    writeFile(container, makeContainer(hdr, 100));

    Array<UInt8, 16> iv{};
    Array<UInt8, 32> hash{};
    DiagSecurityVerifyRes::SecurityVerifyResult result;

    EXPECT_FALSE(requester->SecureContainerPreprocess(
        container, header, encrypted, ecdsa, iv, hash, result));
    EXPECT_EQ(result,
              DiagSecurityVerifyRes::SecurityVerifyResult::E_VerifySecureHeaderCrc_FAIL);
}

TEST_F(SecRequesterTest, SecureContainerPreprocess_EcdsaExtractFails)
{
    auto container = tmpFile("pp_ec_c.bin");
    auto header = tmpFile("pp_ec_h.bin");
    auto encrypted = tmpFile("pp_ec_e.bin");
    writeFile(container, makeContainer(createValidHeader()));

    Array<UInt8, 16> iv{};
    Array<UInt8, 32> hash{};
    DiagSecurityVerifyRes::SecurityVerifyResult result;

    EXPECT_FALSE(requester->SecureContainerPreprocess(
        container, header, encrypted, "/nonexistent_dir/ec.bin", iv, hash, result));
    EXPECT_EQ(result,
              DiagSecurityVerifyRes::SecurityVerifyResult::E_ExtractSecureHeaderEcdsa_FAIL);
}

// ── SecureVerification ──────────────────────────────────────────────────

TEST_F(SecRequesterTest, SecureVerification_PreprocessFails)
{
    Message msg;
    requester->SecureVerification(msg);
}

TEST_F(SecRequesterTest, SecureVerification_DummyPath_Success)
{
    g_stub_dummy_security_container = true;

    writeFile(ota_paths::SECURE_CONTAINER_PATH, makeContainer(createDummyHeader(), 500));
    tmpFiles_.push_back(ota_paths::SECURE_CONTAINER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_HEADER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_ENCRYPT_CONTAINER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_DECRYPT_CONTAINER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_ECDSA_PATH);

    Message msg;
    requester->SecureVerification(msg);

    std::ifstream df(ota_paths::SECURE_DECRYPT_CONTAINER_PATH);
    EXPECT_TRUE(df.good());
}

TEST_F(SecRequesterTest, SecureVerification_DummyPath_DummyProcessingFails)
{
    g_stub_dummy_security_container = true;

    auto hdr = createDummyHeader();
    writeFile(ota_paths::SECURE_CONTAINER_PATH, makeContainer(hdr, 500));
    tmpFiles_.push_back(ota_paths::SECURE_CONTAINER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_HEADER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_ENCRYPT_CONTAINER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_ECDSA_PATH);

    std::remove(ota_paths::SECURE_CONTAINER_PATH.c_str());

    auto shortContainer = tmpFile("short_for_dummy.bin");
    writeFile(ota_paths::SECURE_CONTAINER_PATH, std::vector<uint8_t>(100, 0x00));

    Message msg;
    requester->SecureVerification(msg);
}

TEST_F(SecRequesterTest, SecureVerification_NonDummyPath_Success)
{
    g_stub_dummy_security_container = false;

    writeFile(ota_paths::SECURE_CONTAINER_PATH, makeContainer(createValidHeader(), 500));
    tmpFiles_.push_back(ota_paths::SECURE_CONTAINER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_HEADER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_ENCRYPT_CONTAINER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_DECRYPT_CONTAINER_PATH);
    tmpFiles_.push_back(ota_paths::SECURE_ECDSA_PATH);

    Message msg;
    requester->SecureVerification(msg);

    EXPECT_TRUE(StubWasSignatureVerifyCalled());
    EXPECT_TRUE(StubWasDecryptCalled());
}

}  // namespace
