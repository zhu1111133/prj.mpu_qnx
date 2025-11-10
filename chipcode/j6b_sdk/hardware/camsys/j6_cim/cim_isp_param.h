/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef CIM_ISP_PARAM_H
#define CIM_ISP_PARAM_H

#define NUM_OF_LUT_IN		34u
#define NUM_OF_LUT_OUT		34u
#define NUM_OF_LUT_SLOPE	33u

/**
 * @struct cim_isp_type_e
 * @brief Modules supported by cim_isp
 * @NO{S10E04C01}
 */
typedef enum cim_isp_type_e {
	CIM_ISP_CPD,
	CIM_ISP_DEC,
	CIM_ISP_BLC,
	CIM_ISP_DPC,
	CIM_ISP_RGBIR,
} cim_isp_type_e;

typedef struct cim_isp_cpd_param_s{
	uint32_t cpd_on;              //控制开启与关闭;0表示关闭，1表示开启
	uint32_t cpd_valid_idx;        //一共有几个有效节点索引
	uint32_t cpd_clip_l;           //节点最小值，一般为第一个节点
	uint32_t cpd_clip_h;          //节点最大值，一般为最后一个节点
	uint32_t cpd_lut_in[NUM_OF_LUT_IN];       //节点输入值，最大34个节点
	uint32_t cpd_lut_out[NUM_OF_LUT_OUT];      //节点输出值，最大34个节点
	uint32_t cpd_lut_slope[NUM_OF_LUT_SLOPE];    //节点间斜率
} cim_isp_cpd_param_t;  // cpd的LUT表参数抽象

typedef struct cim_isp_dec_param_s{
	uint32_t dec_on;            //控制开启与关闭;0表示关闭，1表示开启
	uint32_t dec_valid_idx;      //表示一共有几个有效节点索引
	uint32_t dec_clip_l;         //节点的最小值，一般为第一个节点，注意一般是0节点开始
	uint32_t dec_clip_h;        //节点的最大值，一般为最后一个节点，注意一般是2^N-1
	uint32_t dec_lut_in[NUM_OF_LUT_IN];     //节点输入值，最大34个节点 (包含0节点)
	uint32_t dec_lut_out[NUM_OF_LUT_OUT];    //节点输出值，最大34个节点 (包含0节点)
	uint32_t dec_lut_slope[NUM_OF_LUT_SLOPE];  // 节点间斜率
} cim_isp_dec_param_t;  // dec的LUT表参数抽象

typedef struct cim_isp_blc_param_s{
	uint32_t blc_on;            //blc模块的开关
	uint32_t blc_add_back_on;   // 控制remosaic后，blc是否加回的开关，0：不加回blc， 1：加回blc
	uint32_t clip_val_diff_blc;     //减去black level后的原始raw数据中，对应的数值的最大值，clip val的值为max value与black level的值作差。
	uint32_t blc_r;               // R 通道的blc数值
	uint32_t blc_gr;              // GR 通道的blc数值
	uint32_t blc_gb;              // GB 通道的blc数值
	uint32_t blc_b;               // B 通道的blc数值
	uint32_t blc_ir;              // IR 通道的blc数值
} cim_isp_blc_param_t;   //blc的参数抽象

typedef struct cim_isp_dpc_param_s {
	uint32_t dpc_on;               //控制DPC模块的开关
	uint32_t cluster_num_max;     //作用:因高亮区域减去的ir比例不同，则需要输入改值，以区分高亮和其他亮度区域。
	uint32_t pred_hot_pixel_thr;    //hot pixel坏点检测闻值，该值越小，检测强度越强
	uint32_t pred_cold_pixel_thr;    //cold pixel 坏点检测闻值，该值越小，检测强度越强
	uint32_t pred_range_g_for_g_l;  //9x9区域的g range的低闻值，用于G通道的坏点检测
	uint32_t pred_range_g_for_g_h;
	uint32_t pred_range_g_for_ir_l;   //9x9区域的g range的低闻值，用于IR通道的坏点检测
	uint32_t pred_range_g_for_ir_h;
	uint32_t pred_range_g_for_rb_l;    //9x9区域的g range的低闻值，用于R和B通道的坏点检测
	uint32_t pred_range_g_for_rb_h;
	uint32_t pred_diff_rb_high_thr;  //控制g range大的情况下的RB通道检测闻值
	uint32_t pred_diff_rb_low_thr;   //控制g range小的情况下的RB通道检测闻值
	uint32_t pred_diff_coef_rb;     //针对R/B通道坏点检测的相关系数
	uint32_t pred_diff_g_high_thr;  //针对G通道，主要控制g range大的情况下的G通道检测闻值
	uint32_t pred_diff_g_low_thr;   //针对G通道，主要控制g range小的情况下的G通道检测闻值
	uint32_t pred_diff_coef_g;     //针对G通道坏点检测的相关系数
	uint32_t pred_diff_ir_high_thr;  //控制g range大的情况下的IR通道检测闻值
	uint32_t pred_diff_ir_low_thr;   //控制g range小的情况下的IR通道检测闻值
	uint32_t pred_diff_coef_ir;     //针对IR通道坏点检测的相关系数
	uint32_t pred_g_range_len;    //对于G通道来说，计算g range的范围。0:5，1:7，2:9
	uint32_t pred_g_avg_max;    //5x5均值G的最大值，值越小，高亮处的召回会增加
	uint32_t pred_interp_diff_thres_g;  //G、IR、RB的备用像素G插值所用的方向判断的插值系数
	uint32_t pred_interp_diff_thres_rb;  //RB的备用像素RB插值所用的方向判断的插值系数
	uint32_t pred_diff_rb_thres;      //G通道坏点检测的时候，使用的diff r与diff b的相关闻值
	uint32_t pred_diff_side_thres;     //G通道坏点检测的时候，使用的diff side的相关闻值
	uint32_t pred_direction_diff_thr;   //决定坏点补偿时采用的插值方式是否采用中值滤波
	uint32_t alpha_blending_manual_value; //控制坏点的补偿校正强度，决定坏点校正值的alpha blending比例
} cim_isp_dpc_param_t;// DPC参数抽象

typedef struct cim_isp_rgbir_param_s {
	uint32_t rgbir_remosaic_on;   //控制remosaic模块开启与关闭
	uint32_t switch_mode;        //切换RGB模式与IR模式:0:RGB模式，1:RGB+IR模式，2:IR线性插值模式，3:利用G通道引导IR插值模式。
	uint32_t rgb_mode_irremove_on;  //控制RGB模式下ir分量的去除开关: 0: 不进行IR分量去除，1: 进行IR分量去除
	uint32_t green_grad_thre;      //当水平与垂直闽值均小于此值，则采用四个方G通道插值闯值，对于平坦区域，向通道值进行平均得到插值结果;
	uint32_t max_value;
	uint32_t ir_mode_blending_weight;  // 两种IR通道插值结果的blending加权系数;对IR通道线性插值结果与利用G通道引lIR通道插值结果进行blending
	uint32_t blending_rgb_cal_mode;   //此参数决定当前像素点的blending_rgb参数计算模式
	uint32_t blending_rgb_rate;        //blending_rgb_rate表示每个像素点位置R/G/B三通道中最大值与最小值的加权blending系数。浮点默认参数设置为0.6(定点值: 154);
	uint32_t irremove_global_rate;  //表示IR分量的去除比例
	uint32_t irremove_r_rate_l;     //表示R通道的IR分量占比系数
	uint32_t irremove_g_rate_l;     //表示G通道的IR分量占比系数
	uint32_t irremove_b_rate_l;    //表示B通道的IR分量占比系数
	uint32_t blending_thres_l;      //小于blending_thres_的为普通亮度区域;大于blending_thres_h的为高亮区域;中间的则为渐变区域。
	uint32_t blending_thres_h;
	uint64_t thres_gap_reciprocal;   //(1<<36)/(blending_thres_h-blending_thres_)
	uint32_t scale_rate_min;        // 缩小IR remove后高亮区和其他亮度区域之间的数值差异
	uint32_t scale_rate_max;
	uint64_t coef_r;               //调整高亮区域的ir remove比例相关系数，可通过寄存器参数计算得到
	uint64_t coef_g;
	uint64_t coef_b;
	uint32_t irremove_highlight_r_max;   //作用:因高亮区域减去的ir比例不同，则需要输入改值，以区分高亮和其他亮度区域。
	uint32_t irremove_highlight_g_max;
	uint32_t irremove_highlight_b_max;
	uint32_t cfg_index;
	uint32_t dec_shift_bit;
	uint32_t cpd_shift_bit;
} cim_isp_rgbir_param_t; // RGBIR参数抽象


#endif	/* CIM_ISP_PARAM_H */
