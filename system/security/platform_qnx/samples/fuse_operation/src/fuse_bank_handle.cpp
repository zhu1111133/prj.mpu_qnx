#include <iostream>
#include <sstream>
#include <iomanip>
#ifdef __cplusplus
extern "C" {
#endif
#include "hb_efuse.h"
#include "hb_autosense.h"
#ifdef __cplusplus
}
#endif
#include "fuse_bank_handle.hpp"

namespace samepletest {

    FuseBankHandle::FuseBankHandle()
    {
    }

    uint32_t FuseBankHandle::fuseread(uint32_t bank_index, uint32_t *bank_value, bool autosense) {
        uint32_t res = 0xff;
        if(autosense)
        {
            res = hb_autosense_read(bank_index, bank_value);
        }
        else
        {
            res = hb_efuse_read(bank_index, bank_value);
        }
        if(res !=0)
        {
            std::cout<<"Fuse operation failed. Return value is: " << res << std::endl;
        }
        std::stringstream data_stream;
        std::cout << "Obtain bank: (" << bank_index << ") value: ("
                    << "0x" << std::hex << std::setw(4) << std::setfill('0')
                    << *bank_value << ") " << (res ? "failed" : "successfully") << std::endl;
    
        return res;
    }

    uint32_t FuseBankHandle::read_unique_id(bool autosense) {
        uint32_t bank_num;
        uint8_t rd_buf[16];
        uint32_t res;
        for(bank_num=0; bank_num < 4; bank_num++)
        {
            if(autosense){
                printf("read uid by hb_autosense_read:\n");
                res = hb_autosense_read(bank_num, &((uint32_t *)rd_buf)[bank_num]);
            }
            else
            {
                printf("read uid by hb_efuse_read:\n");
                res = hb_efuse_read(bank_num, &((uint32_t *)rd_buf)[bank_num]);
            }
            if(res != 0)
            {
                printf("rd bank(%d) fail,res=0x%x\n",bank_num,res);
                return res;
            }
            printf("autosense rd bank(%d) val=0x%x success\n",bank_num,((uint32_t *)rd_buf)[bank_num]);
        }
        printf("uniqueid:\n");
        for(int32_t i = 0; i < 16; i++)
        {
            printf("0x%x ",rd_buf[i]);
        }
        printf("\n");
        return 0;
    }

    uint32_t FuseBankHandle::read_chip_id(bool autosense) {
        uint32_t bank_num = 4;
        uint32_t chip_id;
        uint32_t res;
        if(autosense){
            printf("read chip id by hb_autosense_read:\n");
            res = hb_autosense_read(bank_num, &chip_id);
        }
        else
        {
            printf("read chip id by hb_efuse_read:\n");
            res = hb_efuse_read(bank_num, &chip_id);
        }
        if(res != 0)
        {
            printf("autosense rd bank(%d) fail,res=0x%x\n",bank_num,res);
            return res;
        }
        printf("chipid: %d.\n", chip_id);
        unsigned int mask = 0b1111 << 12;
        unsigned int extractedValue = (chip_id & mask) >> 12;
        if(extractedValue==4)
        {
            std::cout << "The chip is J6M\n";
        }
        else if(extractedValue==5)
        {
            std::cout << "Ths chip is J6E\n";
        }
        else
        {
            std::cout << "Read error. Current chip id not supported.\n";
        }
        return 0;
    }

    uint32_t FuseBankHandle::fuse_get_permissions(const uint32_t bank, uint32_t *permission) {
        uint32_t res = 0xff;
        res = hb_efuse_get_permissions(bank, permission);
        if(res!=0)
        {
            std::cout<<"Get bank " << bank << " permission failed. Return value is: " << res << std::endl;
        }
        else
        {
            std::cout << "Bank " << bank << " permission is: " << *permission << std::endl;
        }
        return res;
    }

    uint32_t FuseBankHandle::fuse_get_lock_status(const uint32_t bank, uint32_t *status) {
        uint32_t res = 0xff;
        res = hb_efuse_get_lock_status(bank, status);
        if(res!=0)
        {
            std::cout<<"Get bank " << bank << " status failed. Return value is: " << res << std::endl;
        }
        else
            std::cout << "Bank " << bank << "status is: " << *status << std::endl;
        return res;
    }

} // namespace samepletest