#!/bin/bash

sleep 5

echo diag_show=-1 > /tmp/cam_diag_test${pid}

pname="vpm_gtest"
pid=$(ps -ef | grep "$pname" | grep -v grep | awk '{print $2}')
##DeS
echo diag_id=0x101011 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x101011 > /tmp/cam_diag_test${pid}

echo diag_id=0x103011 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x103011 > /tmp/cam_diag_test${pid}

echo diag_id=0x104011 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x104011 > /tmp/cam_diag_test${pid}

echo diag_id=0x101022 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x101022 > /tmp/cam_diag_test${pid}

echo diag_id=0x103022 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x103022 > /tmp/cam_diag_test${pid}

echo diag_id=0x104022 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x104022 > /tmp/cam_diag_test${pid}

echo diag_id=0x10f099 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x10f099 > /tmp/cam_diag_test${pid}

echo diag_id=0x101033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x101033 > /tmp/cam_diag_test${pid}

echo diag_id=0x103033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x103033 > /tmp/cam_diag_test${pid}

echo diag_id=0x104033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x104033 > /tmp/cam_diag_test${pid}

echo diag_id=0x101055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x101055 > /tmp/cam_diag_test${pid}

echo diag_id=0x103055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x103055 > /tmp/cam_diag_test${pid}

echo diag_id=0x104055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x104055 > /tmp/cam_diag_test${pid}

echo diag_id=0x10f0aa > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x10f0aa > /tmp/cam_diag_test${pid}

echo diag_id=0x101000 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x101000 > /tmp/cam_diag_test${pid}

echo diag_id=0x103000 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x103000 > /tmp/cam_diag_test${pid}

echo diag_id=0x104000 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x104000 > /tmp/cam_diag_test${pid}

echo diag_id=0x101066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x101066 > /tmp/cam_diag_test${pid}

echo diag_id=0x103066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x103066 > /tmp/cam_diag_test${pid}

echo diag_id=0x104066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x104066 > /tmp/cam_diag_test${pid}

echo diag_id=0x101077 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x101077 > /tmp/cam_diag_test${pid}

echo diag_id=0x103077 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x103077 > /tmp/cam_diag_test${pid}

echo diag_id=0x104077 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x104077 > /tmp/cam_diag_test${pid}

echo diag_id=0x101001 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x101001 > /tmp/cam_diag_test${pid}

echo diag_id=0x103001 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x103001 > /tmp/cam_diag_test${pid}

echo diag_id=0x104001 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x104001 > /tmp/cam_diag_test${pid}

echo diag_id=0x111011 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x111011 > /tmp/cam_diag_test${pid}

echo diag_id=0x112011 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x112011 > /tmp/cam_diag_test${pid}

echo diag_id=0x113011 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x113011 > /tmp/cam_diag_test${pid}

echo diag_id=0x114011 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x114011 > /tmp/cam_diag_test${pid}

echo diag_id=0x111022 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x111022 > /tmp/cam_diag_test${pid}

echo diag_id=0x112022 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x112022 > /tmp/cam_diag_test${pid}

echo diag_id=0x113022 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x113022 > /tmp/cam_diag_test${pid}

echo diag_id=0x114022 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x114022 > /tmp/cam_diag_test${pid}

echo diag_id=0x11f099 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x11f099 > /tmp/cam_diag_test${pid}

echo diag_id=0x111033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x111033 > /tmp/cam_diag_test${pid}

echo diag_id=0x112033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x112033 > /tmp/cam_diag_test${pid}

echo diag_id=0x113033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x113033 > /tmp/cam_diag_test${pid}

echo diag_id=0x114033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x114033 > /tmp/cam_diag_test${pid}

echo diag_id=0x111055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x111055 > /tmp/cam_diag_test${pid}

echo diag_id=0x112055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x112055 > /tmp/cam_diag_test${pid}

echo diag_id=0x113055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x113055 > /tmp/cam_diag_test${pid}

echo diag_id=0x114055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x114055 > /tmp/cam_diag_test${pid}

echo diag_id=0x11f0aa > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x11f0aa > /tmp/cam_diag_test${pid}

echo diag_id=0x111000 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x111000 > /tmp/cam_diag_test${pid}

echo diag_id=0x112000 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x112000 > /tmp/cam_diag_test${pid}

echo diag_id=0x113000 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x113000 > /tmp/cam_diag_test${pid}

echo diag_id=0x114000 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x114000 > /tmp/cam_diag_test${pid}

echo diag_id=0x111066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x111066 > /tmp/cam_diag_test${pid}

echo diag_id=0x112066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x112066 > /tmp/cam_diag_test${pid}

echo diag_id=0x113066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x113066 > /tmp/cam_diag_test${pid}

echo diag_id=0x114066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x114066 > /tmp/cam_diag_test${pid}

echo diag_id=0x111077 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x111077 > /tmp/cam_diag_test${pid}

echo diag_id=0x112077 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x112077 > /tmp/cam_diag_test${pid}

echo diag_id=0x113077 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x113077 > /tmp/cam_diag_test${pid}

echo diag_id=0x114077 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x114077 > /tmp/cam_diag_test${pid}

##SeNSOR
echo diag_id=0x4010e0 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4010e0 > /tmp/cam_diag_test${pid}

echo diag_id=0x401031 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x401031 > /tmp/cam_diag_test${pid}

echo diag_id=0x401032 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x401032 > /tmp/cam_diag_test${pid}

echo diag_id=0x401033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x401033 > /tmp/cam_diag_test${pid}

echo diag_id=0x401044 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x401044 > /tmp/cam_diag_test${pid}

echo diag_id=0x401055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x401055 > /tmp/cam_diag_test${pid}

echo diag_id=0x401066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x401066 > /tmp/cam_diag_test${pid}

echo diag_id=0x401067 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x401067 > /tmp/cam_diag_test${pid}

echo diag_id=0x401078 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x401078 > /tmp/cam_diag_test${pid}

echo diag_id=0x4010a9 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4010a9 > /tmp/cam_diag_test${pid}

echo diag_id=0x4010ba > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4010ba > /tmp/cam_diag_test${pid}

echo diag_id=0x4010cb > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4010cb > /tmp/cam_diag_test${pid}

echo diag_id=0x4020e0 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4020e0 > /tmp/cam_diag_test${pid}

echo diag_id=0x402031 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x402031 > /tmp/cam_diag_test${pid}

echo diag_id=0x402032 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x402032 > /tmp/cam_diag_test${pid}

echo diag_id=0x402033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x402033 > /tmp/cam_diag_test${pid}

echo diag_id=0x402044 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x402044 > /tmp/cam_diag_test${pid}

echo diag_id=0x402055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x402055 > /tmp/cam_diag_test${pid}

echo diag_id=0x402066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x402066 > /tmp/cam_diag_test${pid}

echo diag_id=0x402067 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x402067 > /tmp/cam_diag_test${pid}

echo diag_id=0x402078 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x402078 > /tmp/cam_diag_test${pid}

echo diag_id=0x4020a9 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4020a9 > /tmp/cam_diag_test${pid}

echo diag_id=0x4020ba > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4020ba > /tmp/cam_diag_test${pid}

echo diag_id=0x4020cb > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4020cb > /tmp/cam_diag_test${pid}

echo diag_id=0x4030e0 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4030e0 > /tmp/cam_diag_test${pid}

echo diag_id=0x403031 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x403031 > /tmp/cam_diag_test${pid}

echo diag_id=0x403032 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x403032 > /tmp/cam_diag_test${pid}

echo diag_id=0x403033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x403033 > /tmp/cam_diag_test${pid}

echo diag_id=0x403044 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x403044 > /tmp/cam_diag_test${pid}

echo diag_id=0x403055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x403055 > /tmp/cam_diag_test${pid}

echo diag_id=0x403066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x403066 > /tmp/cam_diag_test${pid}

echo diag_id=0x403067 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x403067 > /tmp/cam_diag_test${pid}

echo diag_id=0x403078 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x403078 > /tmp/cam_diag_test${pid}

echo diag_id=0x4030a9 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4030a9 > /tmp/cam_diag_test${pid}

echo diag_id=0x4030ba > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4030ba > /tmp/cam_diag_test${pid}

echo diag_id=0x4030cb > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4030cb > /tmp/cam_diag_test${pid}

echo diag_id=0x4040e0 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4040e0 > /tmp/cam_diag_test${pid}

echo diag_id=0x404031 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x404031 > /tmp/cam_diag_test${pid}

echo diag_id=0x404032 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x404032 > /tmp/cam_diag_test${pid}

echo diag_id=0x404033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x404033 > /tmp/cam_diag_test${pid}

echo diag_id=0x404044 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x404044 > /tmp/cam_diag_test${pid}

echo diag_id=0x404055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x404055 > /tmp/cam_diag_test${pid}

echo diag_id=0x404066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x404066 > /tmp/cam_diag_test${pid}

echo diag_id=0x404067 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x404067 > /tmp/cam_diag_test${pid}

echo diag_id=0x404078 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x404078 > /tmp/cam_diag_test${pid}

echo diag_id=0x4040a9 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4040a9 > /tmp/cam_diag_test${pid}

echo diag_id=0x4040ba > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4040ba > /tmp/cam_diag_test${pid}

echo diag_id=0x4040cb > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4040cb > /tmp/cam_diag_test${pid}

echo diag_id=0x4050e0 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4050e0 > /tmp/cam_diag_test${pid}

echo diag_id=0x405031 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x405031 > /tmp/cam_diag_test${pid}

echo diag_id=0x405032 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x405032 > /tmp/cam_diag_test${pid}

echo diag_id=0x405033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x405033 > /tmp/cam_diag_test${pid}

echo diag_id=0x405044 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x405044 > /tmp/cam_diag_test${pid}

echo diag_id=0x405055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x405055 > /tmp/cam_diag_test${pid}

echo diag_id=0x405066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x405066 > /tmp/cam_diag_test${pid}

echo diag_id=0x405067 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x405067 > /tmp/cam_diag_test${pid}

echo diag_id=0x405078 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x405078 > /tmp/cam_diag_test${pid}

echo diag_id=0x4050a9 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4050a9 > /tmp/cam_diag_test${pid}

echo diag_id=0x4050ba > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4050ba > /tmp/cam_diag_test${pid}

echo diag_id=0x4050cb > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4050cb > /tmp/cam_diag_test${pid}

echo diag_id=0x4060e0 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4060e0 > /tmp/cam_diag_test${pid}

echo diag_id=0x406031 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x406031 > /tmp/cam_diag_test${pid}

echo diag_id=0x406032 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x406032 > /tmp/cam_diag_test${pid}

echo diag_id=0x406033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x406033 > /tmp/cam_diag_test${pid}

echo diag_id=0x406044 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x406044 > /tmp/cam_diag_test${pid}

echo diag_id=0x406055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x406055 > /tmp/cam_diag_test${pid}

echo diag_id=0x406066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x406066 > /tmp/cam_diag_test${pid}

echo diag_id=0x406067 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x406067 > /tmp/cam_diag_test${pid}

echo diag_id=0x406078 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x406078 > /tmp/cam_diag_test${pid}

echo diag_id=0x4060a9 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4060a9 > /tmp/cam_diag_test${pid}

echo diag_id=0x4060ba > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4060ba > /tmp/cam_diag_test${pid}

echo diag_id=0x4060cb > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4060cb > /tmp/cam_diag_test${pid}

echo diag_id=0x4070e0 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4070e0 > /tmp/cam_diag_test${pid}

echo diag_id=0x407031 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x407031 > /tmp/cam_diag_test${pid}

echo diag_id=0x407032 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x407032 > /tmp/cam_diag_test${pid}

echo diag_id=0x407033 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x407033 > /tmp/cam_diag_test${pid}

echo diag_id=0x407044 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x407044 > /tmp/cam_diag_test${pid}

echo diag_id=0x407055 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x407055 > /tmp/cam_diag_test${pid}

echo diag_id=0x407066 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x407066 > /tmp/cam_diag_test${pid}

echo diag_id=0x407067 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x407067 > /tmp/cam_diag_test${pid}

echo diag_id=0x407078 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x407078 > /tmp/cam_diag_test${pid}

echo diag_id=0x4070a9 > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4070a9 > /tmp/cam_diag_test${pid}

echo diag_id=0x4070ba > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4070ba > /tmp/cam_diag_test${pid}

echo diag_id=0x4070cb > /tmp/cam_diag_test${pid}
sleep 1
echo clean_diag_id=0x4070cb > /tmp/cam_diag_test${pid}

