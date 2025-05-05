#include <string>
#include <iostream>
#include <memory>
#include "fuse_bank_handle.hpp"

static void ShowUsage(void)
{
    std::cout << "Usage:\n";
    std::cout << "-h or --help                                        :Prints this help\n";
    std::cout << "fuse_read       bank_index(0~127)                   :read fuse bank\n";
    std::cout << "autosense_read  bank_index(0~127)                   :read fuse bank\n";
    std::cout << "get_permission  bank_index(0~127)                   :get a fuse bank permissions\n";
    std::cout << "get_lock_status bank_index(0~127)                   :get a fuse bank lock status\n";
    std::cout << "read_uid_via_autosense                              :read uid via autosense_read interface\n";
    std::cout << "read_uid                                            :read uid via fuse_read interface\n";
    std::cout << "read_chip_id_autosense                              :read uid via autosense_read interface\n";
    std::cout << "read_chip_id                                        :read uid via fuse_read interface\n";
    return;
}

int main (int argc, char* argv[])
{
    int bank_index = 0;
    uint32_t bank_value = 0;
    uint32_t permission = 0;
    uint32_t status = 0;
    std::shared_ptr<samepletest::FuseBankHandle> fuse_bank_handle = std::make_shared<samepletest::FuseBankHandle>();
    if(fuse_bank_handle == nullptr)
    {
        std::cout << "make FuseBankHandle Ptr failed.\n";
        return -1;
    }
    if(std::string(argv[1]).compare("fuse_read")==0)
    {
        if(argc < 3)
        {
            ShowUsage();
            return -1;
        }
        bank_index = std::stoi(argv[2]);
        fuse_bank_handle->fuseread(bank_index,&bank_value,false);
    }
    else if(std::string(argv[1]).compare("autosense_read")==0)
    {
        if(argc < 3)
        {
            ShowUsage();
            return -1;
        }
        bank_index = std::stoi(argv[2]);
        fuse_bank_handle->fuseread(bank_index,&bank_value,true);
    }
    else if(std::string(argv[1]).compare("get_permission")==0)
    {
        if(argc < 3)
        {
            ShowUsage();
            return -1;
        }
        bank_index = std::stoi(argv[2]);
        fuse_bank_handle->fuse_get_permissions(bank_index,&permission);
    }
    else if(std::string(argv[1]).compare("get_lock_status")==0)
    {
        if(argc < 3)
        {
            ShowUsage();
            return -1;
        }
        bank_index = std::stoi(argv[2]);
        fuse_bank_handle->fuse_get_lock_status(bank_index,&status);
    }
    else if(std::string(argv[1]).compare("read_uid_via_autosense")==0)
    {
        if(argc < 2)
        {
            ShowUsage();
            return -1;
        }
        fuse_bank_handle->read_unique_id(true);
    }
    else if(std::string(argv[1]).compare("read_uid")==0)
    {
        if(argc < 2)
        {
            ShowUsage();
            return -1;
        }
        fuse_bank_handle->read_unique_id(false);
    }
    else if(std::string(argv[1]).compare("read_chip_id_autosense")==0)
    {
        if(argc < 2)
        {
            ShowUsage();
            return -1;
        }
        fuse_bank_handle->read_chip_id(true);
    }
    else if(std::string(argv[1]).compare("read_chip_id")==0)
    {
        if(argc < 2)
        {
            ShowUsage();
            return -1;
        }
        fuse_bank_handle->read_chip_id(false);
    }
    else
    {
        ShowUsage();
    }
}