import os
import struct
import argparse
from datetime import datetime, timezone
from io import BytesIO
from array import array

from vbftool import Vbf, VbfVersion, SwPartType, Network, FrameFormat
import vbftool.options as opts
import vbftool.checksum as chksum
import sec_interface as sec

VBT_START_ADDR = 0xFF000000
DATABLOCK_ADDR = 0xFF100000


SW_PART_NUMBER = '6608038291'
SW_VERSION = 'A'
ECU_ADDRESS = 0x1301


class VbfConverter():
    def __init__(self):
        pass
    
    def generate_vbt_block_payload(self, data_block_start_addr, data_block_len, checksum):
        contents = struct.pack('>H', 0x0) # 2 Byte2 ID 
        contents += struct.pack('>H', 0x1) # 2 Bytes num of blocks
        contents += struct.pack('>II', data_block_start_addr, data_block_len)
        contents += checksum
        return contents


    def generate_vbf_file(self, bin_file_path, output_vbf_path):
        data_block_payload = None
        with open(bin_file_path, 'rb') as bin_file:
            data_block_payload = bin_file.read()
        
        if data_block_payload is None:
            return
        
        data_block_payload_len = len(data_block_payload)
        data_block_payload_checksum = sec.calculate_sha256(data_block_payload)

        vbt_block_payload = None
        vbt_block_payload_len =None

        vbf = Vbf(VbfVersion.VERSION_2_6)

        vbt_block_payload = self.generate_vbt_block_payload(DATABLOCK_ADDR, data_block_payload_len, data_block_payload_checksum)

        vbf.add_data(VBT_START_ADDR, vbt_block_payload)

        vbf.add_data(DATABLOCK_ADDR, data_block_payload)

        vbt_block_payload_len = len(vbt_block_payload)

        vbt_block_data = Vbf.create_data_block(VBT_START_ADDR, vbt_block_payload)

        vbt_block_root_hash = sec.calculate_sha256(vbt_block_data)

        vbt_block_payload_sig_dev = sec.sign_with_rsa2048(vbt_block_payload)
        vbt_block_payload_sig = vbt_block_payload_sig_dev

        vbf.add_option(opts.Description(['Zeek CC1E ADCU Proj', datetime.now(timezone.utc).strftime("%Y-%m-%d %H:%M:%S")]))
        vbf.add_option(opts.SwPartNumber(SW_PART_NUMBER))
        vbf.add_option(opts.SwVersion(SW_VERSION))
        vbf.add_option(opts.SwPartType(SwPartType.EXE))
        vbf.add_option(opts.DataFormatIdentifier(0, 0))
        vbf.add_option(opts.EcuAddress(ECU_ADDRESS))
        vbf.add_option(opts.VBTRootHash(vbt_block_root_hash))
        vbf.add_option(opts.VBTStartAddr(VBT_START_ADDR))
        vbf.add_option(opts.VBTBlockLength(vbt_block_payload_len))
        vbf.add_option(opts.SWSignature(vbt_block_payload_sig))
        vbf.add_option(opts.SWSignatureDev(vbt_block_payload_sig_dev))

        with open(output_vbf_path, 'wb') as fp:
            vbf.dump(fp)
            fp.close()


def parse_args():
    """解析命令行输入参数"""
    parser = argparse.ArgumentParser(description="Convert BIN to VBF file format.")
    parser.add_argument('bin_file_path', help="The path to the input BIN file")
    parser.add_argument('output_vbf_path', help="The path to the output VBF file")
    return parser.parse_args()

if __name__ == "__main__":
    args = parse_args()

    converter = VbfConverter()

    converter.generate_vbf_file(args.bin_file_path, args.output_vbf_path)
