# sample_stl.c
# 此文件是为驱动层STL编码提供参考；

###########################################
# 请基于自身实际情况编写STL驱动代码！ ....#
# 现阶段，由于FPGA还未提供FUSA可用bitfile #
# FUSA功能暂未验证，此驱动只用作编码参考   ，#
# 后续可能会有微调........................#
###########################################

###########################################
# 请基于自身实际情况编写STL驱动代码！ ....#
###########################################

头文件：
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>

# 明确自己模块的module_id，从hobot_diag_id.h获取
# 明确自己模块内的错误码，J6错误码是由fchm_id与fchm_err_code组成;     (fchm_id, fchm_err_code)
# 错误码信息获取链接：https://horizonrobotics.feishu.cn/wiki/T146wrPPJiMALhkObrTcMObqndb

