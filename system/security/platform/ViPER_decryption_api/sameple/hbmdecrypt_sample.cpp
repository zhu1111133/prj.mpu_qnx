#include "aes_gcm_decrypt.hpp"
#include <memory>
#include <iostream>
#include <vector>
#include <fstream>
std::string encrypt_file_path;
std::string decrypt_file_path;
int main(int argc, char *argv[]) {
    std::cout << "test aes gcm decrypt." << std::endl;
    std::shared_ptr<CryptoUtils::AES_GCM_Decryptor> aes_gcm_handler =
        std::make_shared<CryptoUtils::AES_GCM_Decryptor>();
    if (argc < 3) {
        std::cerr << "please input src and dst" << std::endl;
        return -1;
    }
    encrypt_file_path = argv[1];
    decrypt_file_path = argv[2];
    std::cout << "encrypt_file_path is: " << encrypt_file_path << std::endl;
    std::cout << "decrypt_file_path is: " << decrypt_file_path << std::endl;
    std::ifstream file{encrypt_file_path, std::ios::binary};
    file.seekg(0, std::ios::end);
    std::streampos file_size = file.tellg();
    file.seekg(0, std::ios::beg);
    std::vector<unsigned char> file_content(file_size);
    std::cout << "file_size is " << file_size << std::endl;
    if (file_size < 128 + 12 + 16) {
        std::cout << "file size is too small." << std::endl;
        aes_gcm_handler = nullptr;
        return -1;
    }
    std::vector<unsigned char> plaintext(
        static_cast<size_t>(static_cast<long long>(file_size) - 12 - 16));
    file.read(reinterpret_cast<char *>(&file_content[0]), file_size);
    file.close();
    std::cout << "File content length: " << file_content.size() << " bytes"
              << std::endl;
    int32_t decrypt_data_len = aes_gcm_handler->decrypt_hbm(
        file_content.data(), file_size, &plaintext[0]);
    if (decrypt_data_len <= 0) {
        std::cout << "decrypt failed with return value: " << decrypt_data_len
                  << std::endl;
        aes_gcm_handler = nullptr;
        return -1;
    }
    std::cout << "file_size is: " << file_size << std::endl;
    std::cout << "decrypt_data_len is: " << decrypt_data_len << std::endl;
    std::cout << "plaintext Data: ";
    for (int i = 0; i < 128; i++) {
        std::cout << std::hex << (int)plaintext[i] << " ";
    }
    std::cout << "\n" << std::endl;
    std::ofstream file_out(decrypt_file_path, std::ios::out | std::ios::binary);
    if (file_out.is_open()) {
        file_out.write(reinterpret_cast<const char *>(plaintext.data()),
                       plaintext.size());
        std::cout << "write the decrypt data to file: " << decrypt_file_path
                  << " success." << std::endl;
        file_out.close();
        std::cout << "close file: " << decrypt_file_path << std::endl;
    }
    aes_gcm_handler = nullptr;
    return 0;
}