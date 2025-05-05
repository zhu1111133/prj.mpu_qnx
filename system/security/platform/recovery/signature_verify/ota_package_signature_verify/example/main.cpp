#include "sign_verify.h"

std::vector<uint8_t> get_rsa_signature_bin( std::string rsa_filePath)
{
    std::vector<uint8_t> rsa_signature{};
    std::ifstream file(rsa_filePath.c_str(), std::ifstream::binary);
    if (file.is_open()) {
        file.seekg(0, std::ifstream::end);
        std::streampos fileSize = file.tellg();
        file.seekg(0, std::ifstream::beg);

        char* buffer = new char[fileSize];
        file.read(buffer, fileSize);
        rsa_signature.assign(buffer, buffer + fileSize);
        delete[] buffer;
        file.close();
    } else {
        std::cout << "open " << rsa_filePath << " failed. " << std::endl;
    }
    return rsa_signature;
}


std::vector<uint8_t> get_rsa_signature_hex( std::string rsa_filePath)
{
    std::vector<uint8_t> rsa_signature{};
    std::ifstream file(rsa_filePath); 

    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line, ',')) {
            std::stringstream ss(line);
            uint16_t value;
            ss >> std::hex >> value;
            rsa_signature.push_back(static_cast<uint8_t>(value));
        }

        file.close();
        std::cout << std::endl;
    } else {
        std::cout << "无法打开文件" << std::endl;
    }
    return rsa_signature;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: ./program_name <package_file_path> <rsa_file_path>\n");
        return 1;
    }

    std::string filePath = argv[1];
    std::string rsa_filePath = argv[2];
    bosch::bsw::security::SigVerify m_SigVerify;
    gethashrequest hash_req;
    hash_req.hash_alg = hashalgorithm::SHA_256;
    hash_req.file_path = filePath;
    const std::vector<uint8_t> hashValue = m_SigVerify.GetHash(hash_req).hashValue;
    // const std::vector<uint8_t> rsa_signature_bin = get_rsa_signature_bin(rsa_filePath);
    const std::vector<uint8_t> rsa_signature_hex = get_rsa_signature_hex(rsa_filePath);
    // rsaverifyrequest rsarequest_bin{
    //                             rsa_public_key_list::SECURE_FLASH_PUB_KEY,
    //                             rsaalrorithm::RSA_3072,
    //                             hashValue,
    //                             rsa_signature_bin};
    rsaverifyrequest rsarequest_hex{
                                rsa_public_key_list::SECURE_FLASH_PUB_KEY,
                                rsaalrorithm::RSA_3072,
                                hashValue,
                                rsa_signature_hex};
    // m_SigVerify.RsaVerify(rsarequest_bin);
    m_SigVerify.RsaVerify(rsarequest_hex);
    // if (!hashValue.empty()) {
    //     std::cout << "SHA512 hash value: ";
    //     for (const auto& element : hashValue) {
    //         std::cout << std::setfill('0') << std::setw(2)<< std::hex << static_cast<int>(element);
    //     }
    //     std::cout << std::dec << std::endl;
    // }
    // std::cout << std::endl;
    // if (!rsa_signature.empty()) {
    //     std::cout << "signature value: ";
    //     for (const auto& element : rsa_signature) {
    //         std::cout << std::setfill('0') << std::setw(2)<< std::hex << static_cast<int>(element);
    //     }
    //     std::cout << std::dec << std::endl;
    // }
    // std::cout << std::endl;

    return 0;
}