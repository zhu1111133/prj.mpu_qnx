#!/bin/bash
EP0_IPADDR=$1

commands=(
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 0 --gtest_filter=test_pcieInit.err_none"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 15 --gtest_filter=test_pcieInit.err_none_all_topic"
"export HB_PCIE_HL_CONFIG_FILE=/userdata/j5dvbemuerr.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 14 --gtest_filter=test_pcieInit.err_config_not_exit"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 16 --gtest_filter=test_pcieInit.err_topic_invalid"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 17 -t 14 --gtest_filter=test_pcieInit.err_chip_invalid"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieInit.err_param_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 0 --gtest_filter=test_pcieInit.err_none'"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 0 --gtest_filter=test_pcieInit.err_none_all_topic'"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 17 -t 0 --gtest_filter=test_pcieInit.err_chip_invalid'"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 16 --gtest_filter=test_pcieInit.err_topic_invalid'"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0-t 0 --gtest_filter=test_pcieInit.err_param_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 0 --gtest_filter=test_pcieInit.err_same_topic"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 0 --gtest_filter=test_pcieInit.err_same_topic'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieInit.multiprocess"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieInit.multiprocess'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieDeInit.err_none"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieDeInit.err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieDeInit.err_handle_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieDeInit.err_handle_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieDeInit.err_handle_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieDeInit.err_handle_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieGetMaxTopicSize.err_none"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieGetMaxTopicSize.err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieGetMaxTopicSize.err_handle_invalid	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieGetMaxTopicSize.err_handle_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieGetMaxTopicSize.err_handle_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieGetMaxTopicSize.err_handle_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieGetMaxTopicSize.err_tpsize_invalid	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieGetMaxTopicSize.err_tpsize_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pciePublish.err_none"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pciePublish.err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pciePublish.err_none_all_weight"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pciePublish.err_none_all_weight'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pciePublish.err_handle_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pciePublish.err_handle_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pciePublish.err_handle_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pciePublish.err_handle_null'"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 &';export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 0 --gtest_filter=test_pciePublish.err_weight_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 &';export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 32 --gtest_filter=test_pciePublish.err_weight_invalid"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 0 --gtest_filter=test_pciePublish.err_weight_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 32 --gtest_filter=test_pciePublish.err_weight_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieSubscribe.err_none"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;sleep 1 && /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieSubscribe.err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieSubscribe.err_handle_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieSubscribe.err_handle_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieSubscribe.err_handle_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieSubscribe.err_handle_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieGetMaxInnerBufSize.err_none"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieGetMaxInnerBufSize.err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieGetMaxInnerBufSize.err_size_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieGetMaxInnerBufSize.err_size_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieGetMaxInnerBufSize.err_handle_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieGetMaxInnerBufSize.err_handle_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieGetMaxInnerBufSize.err_handle_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieGetMaxInnerBufSize.err_handle_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.publish_err_none"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.publish_err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -b 10240 --gtest_filter=test_pcieAllocInnerBuf.size_err_none"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -b 10240 --gtest_filter=test_pcieAllocInnerBuf.size_err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.err_handle_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.err_handle_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.err_handle_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.err_handle_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -b 1048577 --gtest_filter=test_pcieAllocInnerBuf.err_size_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -b 1048577 --gtest_filter=test_pcieAllocInnerBuf.err_size_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.err_vaddr_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.err_vaddr_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.err_paddr_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieAllocInnerBuf.err_paddr_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.subscribe_err_none"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.subscribe_err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.publish_err_none"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.publish_err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.err_handle_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.err_handle_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.err_handle_null"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.err_handle_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.err_phy_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -b 10240000 --gtest_filter=test_pcieRegisterUserBuf.err_handle_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -b 0 --gtest_filter=test_pcieRegisterUserBuf.err_size_invalid	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -b 0 --gtest_filter=test_pcieRegisterUserBuf.err_size_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_none	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_handle_null	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_handle_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_handle_invalid	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_handle_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_none_data_null	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_none_data_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_none_data_null	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_none_data_null'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_recvHandler_invalid"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieStartRecv.err_recvHandler_invalid'"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 &';export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieSendData.err_none"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieSendData.err_none'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieSendData.err_handle_invalid	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieSendData.err_handle_invalid'"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieSendData.err_handle_null	"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieSendData.err_handle_null'"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 &';export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -s 0 --gtest_filter=test_pcieSendData.err_size_invalid"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -s 0 --gtest_filter=test_pcieSendData.err_size_invalid'"
"ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 &';export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 -s 1048577 --gtest_filter=test_pcieSendData.err_size_invalid"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 -s 1048577 --gtest_filter=test_pcieSendData.err_size_invalid'"
"sleep 0.5; ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 &';export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 -w 1 --gtest_filter=test_pcieSendData.err_none_user_buf"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_0.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 1 -t 1 --gtest_filter=test_pcieStartRecv.start_recv_inner_buf > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie/chip_1.json;/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpciehl_api_test -c 0 -t 1 -w 1 --gtest_filter=test_pcieSendData.err_none_user_buf'"
"dmesg|grep 'link up'"
"lspci|grep 1117|grep 16c3"
"cat /proc/interrupts |grep MSI"
"cat /sys/kernel/debug/iommu/* |grep pcie"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 10|grep 'turn off ptm success'"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 9|grep 'turn on ptm success'"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 0 |grep 'pcie0 set success'"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 2 && /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 6"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 7"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 8"
"ssh -y ${EP0_IPADDR} \"dmesg|grep 'link up'\""
"ssh -y ${EP0_IPADDR} \"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 10|grep 'turn off ptm success'\""
"ssh -y ${EP0_IPADDR} \"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 9|grep 'turn on ptm success'\""
"ssh -y ${EP0_IPADDR} \"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 1 | grep 'pps source rtc set success'\""
"ssh -y ${EP0_IPADDR} \"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 2 && /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 6\""
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test -y 7'"
"ssh -y ${EP0_IPADDR} \"cat /sys/kernel/debug/iommu/* |grep '34000000.ep'\""
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -b 2'"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -b 100 -z 1'"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -b 100'"
"dmesg |grep 'EP(s) found' -C 5	"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -b 2"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -b 200"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -b 200 -z 1"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 & ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -m'"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 & ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -m -u'"
"ssh -y ${EP0_IPADDR} \"stdbuf -oL timeout 1 /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 >/tmp/temp.log;cat /tmp/temp.log |grep 'domain_id'\""
"ssh -y ${EP0_IPADDR} 'ls /dev/hobot_pcie_hybrid*'"
"ssh -y ${EP0_IPADDR} 'cat /sys/kernel/debug/iommu/* |grep hobot_ep'"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -r 1 > /dev/null 2>&1 &'; /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -w 1"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -r 1 & ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -w 1'"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 & ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -a 1 '"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 > /dev/null 2>&1 &';/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -a 1 && sleep 2"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -r 1000 -e & ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -w 1000 -e '"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -r 1000 -e > /dev/null 2>&1 &';/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -w 1000 -e"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -r 1000 -e -n 4 > /dev/null 2>&1 &'; /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -w 1000 -e -n 4"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -r 1000 -e -n 4& ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -w 1000 -e -n 4 '"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -a 1000 -e > /dev/null 2>&1 &'; /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -a 1000 -e"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -a 1000 -e -n 4 > /dev/null 2>&1 &'; /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -a 1000 -e -n 4"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -r 3 -v > /dev/null 2>&1 &'; /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -w 3 -v"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -r 3 -v & ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -w 3 -v'"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -r 3 > /dev/null 2>&1 &'; /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -w 3"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -r 3 & ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -w 3'"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -t 3"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -t 35"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -h 3> /dev/null 2>&1 &'; /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -t 3"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -h 35> /dev/null 2>&1 &'; /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -t 35"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -t 3'"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -t 35'"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -h 2& ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -t 2'"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -h 35& ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -t 35'"
"ls /dev/hobot_pcie_hybrid*"
"ssh -y ${EP0_IPADDR} \"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -b 1|grep 'hb_pcie_init success'\""
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -b 1&& /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -b 1|grep 'handle: 0'"
"/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -r 1 -d & ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -w 1 -d '"
"ssh -y ${EP0_IPADDR} '/app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 0 -r 1 d > /dev/null 2>&1 &'; /app/testcase/S13_HSIS/S13E01_PCIe/bin/hbpcie_test 0 2 -w 1 -d"
"/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 1 -p 1 > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_1.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 0 -s 1'	"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_0.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 1 -p 1 > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_1.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 0 -s 1'	"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_0.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 1 -s 1,2,3 -p 4,5,6 -l 1000 -t > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_1.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 0 -p 1,2,3 -s 4,5,6 -l 1000 -t'	"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_0.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 1 -p 1 > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_1.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 0 -s 1'	"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_0.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 1 -p 1 -u 1M > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_1.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 0 -s 1 -u 1M'	"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_0.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 1 -p 1 > /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_1.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 0 -s 1 -u 1M'	"
"export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_0.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 1 -p 1 -u 1M> /dev/null 2>&1 & ssh -y ${EP0_IPADDR} 'export HB_PCIE_HL_CONFIG_FILE=/usr/hobot/etc/J6_pcie_evm/chip_1.json;/app/sample/S83_Sample/S83E02_Communication/pcie_sample/bin/libhbpciehl_sample -c 0 -s 1'	"
)

fail=0
succeed=0
index=0

ssh -y ${EP0_IPADDR} "echo 8 > /proc/sys/kernel/printk"
if [ $? -ne 0 ]; then
    echo "ep: set printk level failed"
    exit 255
fi

echo 8 > /proc/sys/kernel/printk
if [ $? -ne 0 ]; then
    echo "rc: set printk level failed"
    exit 255
fi

ssh -y ${EP0_IPADDR} "modprobe hobot-pcie-common"
if [ $? -ne 0 ]; then
    echo "ep:modprobe hobot-pcie-common failed"
    exit 255
fi

ssh -y ${EP0_IPADDR} "modprobe  hobot-pcie"
if [ $? -ne 0 ]; then
    echo "ep:modprobe  hobot-pcie failed"
    exit 255
fi

ssh -y ${EP0_IPADDR} "modprobe hobot-pcie-stl"
if [ $? -ne 0 ]; then
    echo "ep:modprobe hobot-pcie-stl failed"
    exit 255
fi

ssh -y ${EP0_IPADDR} "modprobe  hobot-pcie-ep"
if [ $? -ne 0 ]; then
    echo "ep:modprobe  hobot-pcie-ep failed"
    exit 255
fi

ssh -y ${EP0_IPADDR} "modprobe hobot-pcie-ep-fun"
if [ $? -ne 0 ]; then
    echo "ep:modprobe hobot-pcie-ep-fun failed"
    exit 255
fi


modprobe hobot-pcie-common
if [ $? -ne 0 ]; then
    echo "rc:codprobe hobot-pcie-common failed"
    exit 255
fi

modprobe hobot-pcie
if [ $? -ne 0 ]; then
    echo "rc:modprobe hobot-pcie failed"
    exit 255
fi

modprobe hobot-pcie-stl
if [ $? -ne 0 ]; then
    echo "rc:modprobe hobot-pcie-stl failed"
    exit 255
fi

modprobe hobot-pcie-rc
if [ $? -ne 0 ]; then
    echo "rc:modprobe hobot-pcie-rc failed"
    exit 255
fi

modprobe hobot-pcie-ep-dev
if [ $? -ne 0 ]; then
    echo "rc:modprobe hobot-pcie-ep-dev failed"
    exit 255
fi

modprobe hobot-pcie-dev-manager
if [ $? -ne 0 ]; then
    echo "rc:modprobe hobot-pcie-dev-manager failed"
    exit 255
fi

for cmd in "${commands[@]}"; do
    echo "Executing command$index: $cmd\n"
    #eval $cmd
    output=$(eval "$cmd" 2>&1)
    return_code=$?
    #echo $output
    echo ""
    if [ $return_code -eq 0 ]; then
        ((succeed++))
        echo "=========================>Command$index succeed!"
    else
        echo $output
        ((fail++))
        echo "=========================>Command$index failed!"
    fi

    if pgrep -f "hbpciehl_api_test" > /dev/null
    then
        pkill -f "hbpciehl_api_test"
    fi

    if pgrep -f "libhbpciehl_sample" > /dev/null
    then
        pkill -f "libhbpciehl_sample"
    fi

    if pgrep -f "hbpcie_test" > /dev/null
    then
        pkill -f "hbpcie_test"
    fi
    echo ""
    echo ""
   # sleep 1
    ((index++))
done
echo "test done. succeed iterm: $succeed, failed iterm:$fail"
exit $fail
