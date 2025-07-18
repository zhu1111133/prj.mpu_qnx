/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "isp_stl_fault.h"

//fusa error mask for all error
const uint32_t fault_interrupt_mask[ISP_FUSA_ARRAY_NUM] = {
	0x5FF57FDEu, /* 0x1c48 :bit 15/29 for axi1/2 frame drop, bit17/31: manager1/2 pool overflow, bit 5/19 serializer1/2 output overflow */
	0xF5FF57FDu, /* 0x1c4c :bit 11/25 for axi3/4 frame drop, bit13/27: manager3/4 pool overflow, bit 1/15 serializer3/4 output overflow */
	0xffffffffu, /* 0x1c50 */
	0xffffffffu, /* 0x1c54 */
	0xbfffffffu, /* 0x1c58 */
	0xFAFFEBFFu, /* 0x1c5c */
	0xFFEFFEBFu, /* 0x1c60 */
	0x67CFFFFFu, /* 0x1c64 : bit21/22 scaler raw line repeat warning/error， bit27/28 scaler rgb line repeat warning/error,
							 bit31: frame repeat sensor 1 warning*/
	0x249FE666u, /* 0x1c68 : bit0/3/4/7/8/11/12/21/22/24/25/27/28/30/31 all mode check repeat frame warning/error*/
	0xffffffffu, /* 0x1c6c */
	0xFFFFFE7Fu, /* 0x1c70 disable: demosaic line repeat bit7/8 */
	0xffffffffu, /* 0x1c74 */
	0xFFFFFEFCu, /* 0x1c78 disable: bit 0/1 raw front line repeat warning/error, bit 8 error double interrupt*/
	0xffffffffu,
	0xFFFFFFFFu, /* 0x1c80 disable: Status ic sconfig pclk/pclk2 top cdma faults addressrange bit 28/bit30*/
	0xFFFFFFFFu,  /* 0x1c84 disable: Status ic sconfig vclk top faults address range bit0*/
	0xffffffffu, /* 0x1c88 */
	0x0000000fu, /* 0x1c8c */
};

//fusa error mask for mcfe error
const uint32_t fault_interrupt_input_0_mcfe_mask[ISP_FUSA_ARRAY_NUM] = {
	0x00017FDEu, /* 0x1c48 :bit 15/29 for axi1/2 frame drop, bit17/31: manager1/2 pool overflow bit 5/19 serializer1/2 output overflow*/
	0xF0000000u, /* 0x1c4c :bit 11/25 for axi3/4 frame drop, bit13/27: manager3/4 pool overflow */
	0x0000007Fu, /* 0x1c50 */
	0xffffff00u, /* 0x1c54 */
	0xffffffefu, /* 0x1c58 */
	0x00000000u, /* 0x1c5c */
	0x00000000u, /* 0x1c60 */
	0x40000000u, /* 0x1c64 : bit21/22 scaler raw line repeat warning/error， bit27/28 scaler rgb line repeat warning/error,
							 bit31: frame repeat sensor 1 warning*/
	0x00000002u, /* 0x1c68 : bit0/3/4/7/8/11/12/21/22/24/25/27/28/30/31 all mode check repeat frame warning/error*/
	0x00000000u, /* 0x1c6c */
	0x00000000u, /* 0x1c70 disable: demosaic line repeat bit7/8 */
	0x00000000u, /* 0x1c74 */
	0x001FFE00u, /* 0x1c78 disable: bit 0/1 raw front line repeat warning/error, bit 8 error double interrupt*/
	0x00000000u,
	0x00000000u, /* 0x1c80 disable: Status ic sconfig pclk/pclk2 top cdma faults addressrange bit 28/bit30*/
	0x00000000u,  /* 0x1c84 disable: Status ic sconfig vclk top faults address range bit0*/
	0x00000000u, /* 0x1c88 */
	0x00000000u, /* 0x1c8c */
};

//fusa error mask for mcfe error
const uint32_t fault_interrupt_input_1_mcfe_mask[ISP_FUSA_ARRAY_NUM] = {
	0x5FF4000Eu, /* 0x1c48 :bit 15/29 for axi1/2 frame drop, bit17/31: manager1/2 pool overflow bit 5/19 serializer1/2 output overflow*/
	0x00000000u, /* 0x1c4c :bit 11/25 for axi3/4 frame drop, bit13/27: manager3/4 pool overflow */
	0x0003FF80u, /* 0x1c50 */
	0xffffff00u, /* 0x1c54 */
	0x1fffffefu, /* 0x1c58 */
	0x00000000u, /* 0x1c5c */
	0x00000000u, /* 0x1c60 */
	0x00000000u, /* 0x1c64 : bit21/22 scaler raw line repeat warning/error， bit27/28 scaler rgb line repeat warning/error,
							 bit31: frame repeat sensor 1 warning*/
	0x00000024u, /* 0x1c68 : bit0/3/4/7/8/11/12/21/22/24/25/27/28/30/31 all mode check repeat frame warning/error*/
	0x00000000u, /* 0x1c6c */
	0x00000000u, /* 0x1c70 disable: demosaic line repeat bit7/8 */
	0x00000000u, /* 0x1c74 */
	0xFFE00000u, /* 0x1c78 disable: bit 0/1 raw front line repeat warning/error, bit 8 error double interrupt*/
	0x00000001u,
	0x00000000u, /* 0x1c80 disable: Status ic sconfig pclk/pclk2 top cdma faults addressrange bit 28/bit30*/
	0x00000000u,  /* 0x1c84 disable: Status ic sconfig vclk top faults address range bit0*/
	0x00000000u, /* 0x1c88 */
	0x00000000u, /* 0x1c8c */
};

//fusa error mask for mcfe error
const uint32_t fault_interrupt_input_2_mcfe_mask[ISP_FUSA_ARRAY_NUM] = {
	0x0000000Eu, /* 0x1c48 :bit 15/29 for axi1/2 frame drop, bit17/31: manager1/2 pool overflow */
	0x000017FDu, /* 0x1c4c :bit 11/25 for axi3/4 frame drop, bit13/27: manager3/4 pool overflow bit 1/15 serializer3/4 output overflow */
	0x1FFC0000u, /* 0x1c50 */
	0xffffff00u, /* 0x1c54 */
	0x1fffffefu, /* 0x1c58 */
	0x00000000u, /* 0x1c5c */
	0x00000000u, /* 0x1c60 */
	0x00000000u, /* 0x1c64 : bit21/22 scaler raw line repeat warning/error， bit27/28 scaler rgb line repeat warning/error,
							 bit31: frame repeat sensor 1 warning*/
	0x00000240u, /* 0x1c68 : bit0/3/4/7/8/11/12/21/22/24/25/27/28/30/31 all mode check repeat frame warning/error*/
	0x00000000u, /* 0x1c6c */
	0x00000000u, /* 0x1c70 disable: demosaic line repeat bit7/8 */
	0x00000000u, /* 0x1c74 */
	0x00000000u, /* 0x1c78 disable: bit 0/1 raw front line repeat warning/error, bit 8 error double interrupt*/
	0x00001FFEu,
	0x00000000u, /* 0x1c80 disable: Status ic sconfig pclk/pclk2 top cdma faults addressrange bit 28/bit30*/
	0x00000000u,  /* 0x1c84 disable: Status ic sconfig vclk top faults address range bit0*/
	0x00000000u, /* 0x1c88 */
	0x00000000u, /* 0x1c8c */
};

//fusa error mask for mcfe error
const uint32_t fault_interrupt_input_3_mcfe_mask[ISP_FUSA_ARRAY_NUM] = {
	0x0000000Eu, /* 0x1c48 :bit 15/29 for axi1/2 frame drop, bit17/31: manager1/2 pool overflow */
	0x05FF4000u, /* 0x1c4c :bit 11/25 for axi3/4 frame drop, bit13/27: manager3/4 pool overflow bit 1/15 serializer3/4 output overflow */
	0xE0000000u, /* 0x1c50 */
	0xffffffffu, /* 0x1c54 */
	0x1fffffefu, /* 0x1c58 */
	0x00000000u, /* 0x1c5c */
	0x00000000u, /* 0x1c60 */
	0x00000000u, /* 0x1c64 : bit21/22 scaler raw line repeat warning/error， bit27/28 scaler rgb line repeat warning/error,
							 bit31: frame repeat sensor 1 warning*/
	0x00002400u, /* 0x1c68 : bit0/3/4/7/8/11/12/21/22/24/25/27/28/30/31 all mode check repeat frame warning/error*/
	0x00000000u, /* 0x1c6c */
	0x00000000u, /* 0x1c70 disable: demosaic line repeat bit7/8 */
	0x00000000u, /* 0x1c74 */
	0x00000000u, /* 0x1c78 disable: bit 0/1 raw front line repeat warning/error, bit 8 error double interrupt*/
	0x01FFE000u,
	0x00000000u, /* 0x1c80 disable: Status ic sconfig pclk/pclk2 top cdma faults addressrange bit 28/bit30*/
	0x00000000u,  /* 0x1c84 disable: Status ic sconfig vclk top faults address range bit0*/
	0x00000000u, /* 0x1c88 */
	0x00000000u, /* 0x1c8c */
};

//fusa error mask for mcbe error
const uint32_t fault_interrupt_mcbe_mask[ISP_FUSA_ARRAY_NUM] = {
	0x0000000Eu, /* 0x1c48 :bit 15/29 for axi1/2 frame drop, bit17/31: manager1/2 pool overflow */
	0x00000000u, /* 0x1c4c :bit 11/25 for axi3/4 frame drop, bit13/27: manager3/4 pool overflow */
	0x00000000u, /* 0x1c50 */
	0x00000000u, /* 0x1c54 */
	0xa0000000u, /* 0x1c58 */
	0xFAFFEBFFu, /* 0x1c5c : bit 10/12/24/26 pool overflow serializer */
	0xFFEFFEBFu, /* 0x1c60 */
	0x27CFFFDFu, /* 0x1c64 : bit5 for mcbe buffer status change, bit21/22 scaler raw line repeat warning/error,
							 bit27/28 scaler rgb line repeat warning/error, bit31: frame repeat sensor 1 warning*/
	0x249FC000u, /* 0x1c68 : bit0/3/4/7/8/11/12/21/22/24/25/27/28/30/31 all mode check repeat frame warning/error*/
	0xffffffffu, /* 0x1c6c */
	0xD7FFFE7Fu, /* 0x1c70 disable: demosaic line repeat bit7/8, bit 27/29 for cim recovery */
	0xffffffffu, /* 0x1c74 */
	0x000000FCu, /* 0x1c78 disable: bit 0/1 raw front line repeat warning/error, bit 8 error double interrupt*/
	0xFE000000u,
	0xFFFFFFFFu, /* 0x1c80 disable: Status ic sconfig pclk/pclk2 top cdma faults addressrange bit 28/bit30*/
	0xF57FFFFFu,  /* 0x1c84 disable: Status ic sconfig vclk top faults address range bit0*/
	0xffffffffu, /* 0x1c88 */
	0x0000000fu, /* 0x1c8c */
};

/**
* @NO{S08E05C01I}
* @ASIL{B}
* @brief Description for fault_status_to_str
*
* @param[in] TmpIn: status
*
* @retval HB_SUCCESS: success
* @retval HB_FAILURE: fail
*
* @data_read None
* @data_updated None
* @compatibility None
*
* @callgraph
* @callergraph
* @design
*/
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
const char *fault_status_to_str(uint32_t status)
{
	static const struct value_string fault_status_tbl[] = {
		/* 0x1c48*/
		{ic_sconfig_pclk_top_apb_fault_s_address_range, 		"ic sconfig pclk top apb fault s address range"},
		{ic_sconfig_pclk_top_apb_fault_h_rvalid,			"ic sconfig pclk top apb fault h rvalid"},
		{ic_sconfig_top_apb_fault_s_address_range,			"ic sconfig top apb fault s address range"},
		{ic_sconfig_top_apb_fault_h_rvalid,				"ic sconfig top apb fault h rvalid"},
		{mcfe_error_serializer1_unsupported_format,			"mcfe error serializer1 unsupported format"},
		{mcfe_error_serializer1_output_overflow,			"mcfe error serializer1 output overflow"},
		{mcfe_error_fifo_in_crc1_fifo_crc_mismatch,			"mcfe error fifo in crc1 fifo crc mismatch"},
		{mcfe_error_fifo_in_crc1_crc_fifo_overflow,			"mcfe error fifo in crc1 crc fifo overflow"},
		{mcfe_error_axi_writer1_bresp,					"mcfe error axi writer1 bresp"},
		{mcfe_error_axi_writer1_awmaxwait,				"mcfe error axi writer1 awmaxwait"},
		{mcfe_error_axi_writer1_wmaxwait,				"mcfe error axi writer1 wmaxwait"},
		{mcfe_error_axi_writer1_wxact_ostand,				"mcfe error axi writer1 wxact ostand"},
		{mcfe_error_axi_writer1_user_intfc,				"mcfe error axi writer1 user intfc"},
		{mcfe_error_axi_writer1_fifo_fail_full, 			"mcfe error axi writer1 fifo fail full"},
		{mcfe_error_axi_writer1_fifo_fail_empty,			"mcfe error axi writer1 fifo fail empty"},
		{mcfe_error_axi_writer1_frame_dropped,				"mcfe error axi writer1 frame dropped"},
		{mcfe_error_fb_manager1_internal,				"mcfe error fb manager1 internal"},
		{mcfe_error_fb_manager1_pool_overflow,				"mcfe error fb manager1 pool overflow"},
		{mcfe_error_serializer2_unsupported_format,			"mcfe error serializer2 unsupported format"},
		{mcfe_error_serializer2_output_overflow,			"mcfe error serializer2 output overflow"},
		{mcfe_error_fifo_in_crc2_fifo_crc_mismatch,			"mcfe error fifo in crc2 fifo crc mismatch"},
		{mcfe_error_fifo_in_crc2_crc_fifo_overflow,			"mcfe error fifo in crc2 crc fifo overflow"},
		{mcfe_error_axi_writer2_bresp,					"mcfe error axi writer2 bresp"},
		{mcfe_error_axi_writer2_awmaxwait,				"mcfe error axi writer2 awmaxwait"},
		{mcfe_error_axi_writer2_wmaxwait,				"mcfe error axi writer2 wmaxwait"},
		{mcfe_error_axi_writer2_wxact_ostand,				"mcfe error axi writer2 wxact ostand"},
		{mcfe_error_axi_writer2_user_intfc,				"mcfe error axi writer2 user intfc"},
		{mcfe_error_axi_writer2_fifo_fail_full, 			"mcfe error axi writer2 fifo fail full"},
		{mcfe_error_axi_writer2_fifo_fail_empty,			"mcfe error axi writer2 fifo fail empty"},
		{mcfe_error_axi_writer2_frame_dropped,				"mcfe error axi writer2 frame dropped"},
		{mcfe_error_fb_manager2_internal,				"mcfe error fb manager2 internal"},
		{mcfe_error_fb_manager2_pool_overflow,				"mcfe error fb manager2 pool overflow"},
		/* 0x1c4c */
		{mcfe_error_serializer3_unsupported_format,			"mcfe error serializer3 unsupported format"},
		{mcfe_error_serializer3_output_overflow,			"mcfe error serializer3 output overflow"},
		{mcfe_error_fifo_in_crc3_fifo_crc_mismatch,			"mcfe error fifo in crc3 fifo crc mismatch"},
		{mcfe_error_fifo_in_crc3_crc_fifo_overflow,			"mcfe error fifo in crc3 crc fifo overflow"},
		{mcfe_error_axi_writer3_bresp,					"mcfe error axi writer3 bresp"},
		{mcfe_error_axi_writer3_awmaxwait,				"mcfe error axi writer3 awmaxwait"},
		{mcfe_error_axi_writer3_wmaxwait,				"mcfe error axi writer3 wmaxwait"},
		{mcfe_error_axi_writer3_wxact_ostand,				"mcfe error axi writer3 wxact ostand"},
		{mcfe_error_axi_writer3_user_intfc,				"mcfe error axi writer3 user intfc"},
		{mcfe_error_axi_writer3_fifo_fail_full, 			"mcfe error axi writer3 fifo fail full"},
		{mcfe_error_axi_writer3_fifo_fail_empty,			"mcfe error axi writer3 fifo fail empty"},
		{mcfe_error_axi_writer3_frame_dropped,				"mcfe error axi writer3 frame dropped"},
		{mcfe_error_fb_manager3_internal,				"mcfe error fb manager3 internal"},
		{mcfe_error_fb_manager3_pool_overflow,				"mcfe error fb manager3 pool overflow"},
		{mcfe_error_serializer4_unsupported_format,			"mcfe error serializer4 unsupported format"},
		{mcfe_error_serializer4_output_overflow,			"mcfe error serializer4 output overflow"},
		{mcfe_error_fifo_in_crc4_fifo_crc_mismatch,			"mcfe error fifo in crc4 fifo crc mismatch"},
		{mcfe_error_fifo_in_crc4_crc_fifo_overflow,			"mcfe error fifo in crc4 crc fifo overflow"},
		{mcfe_error_axi_writer4_bresp,					"mcfe error axi writer4 bresp"},
		{mcfe_error_axi_writer4_awmaxwait,				"mcfe error axi writer4 awmaxwait"},
		{mcfe_error_axi_writer4_wmaxwait,				"mcfe error axi writer4 wmaxwait"},
		{mcfe_error_axi_writer4_wxact_ostand,				"mcfe error axi writer4 wxact ostand"},
		{mcfe_error_axi_writer4_user_intfc,				"mcfe error axi writer4 user intfc"},
		{mcfe_error_axi_writer4_fifo_fail_full, 			"mcfe error axi writer4 fifo fail full"},
		{mcfe_error_axi_writer4_fifo_fail_empty,			"mcfe error axi writer4 fifo fail empty"},
		{mcfe_error_axi_writer4_frame_dropped,				"mcfe error axi writer4 frame dropped"},
		{mcfe_error_fb_manager4_internal,				"mcfe error fb manager4 internal"},
		{mcfe_error_fb_manager4_pool_overflow,				"mcfe error fb manager4 pool overflow"},
		{mcfe_error_axi_reader1_armaxwait,				"mcfe error axi reader1 armaxwait"},
		{mcfe_error_axi_reader1_rresp,					"mcfe error axi reader1 rresp"},
		{mcfe_error_axi_reader1_rxnfr_ostand,				"mcfe error axi reader1 rxnfr ostand"},
		{mcfe_error_axi_reader1_user_intfc,				"mcfe error axi reader1 user intfc"},
		/* 0x1c50 */
		{mcfe_error_axi_reader1_fifo_fail_full, 			"mcfe error axi reader1 fifo fail full"},
		{mcfe_error_axi_reader1_fifo_fail_empty,			"mcfe error axi reader1 fifo fail empty"},
		{mcfe_error_fifo_out_crc1_fifo_crc_mismatch,			"mcfe error fifo out crc1 fifo crc mismatch"},
		{mcfe_error_fifo_out_crc1_crc_fifo_overflow,			"mcfe error fifo out crc1 crc fifo overflow"},
		{mcfe_error_deserializer1_unsupported_format,			"mcfe error deserializer1 unsupported format"},
		{mcfe_error_deserializer1_geometry,				"mcfe error deserializer1 geometry"},
		{mcfe_error_deserializer1_underrun,				"mcfe error deserializer1 underrun"},
		{mcfe_error_axi_reader2_armaxwait,				"mcfe error axi reader2 armaxwait"},
		{mcfe_error_axi_reader2_rresp,					"mcfe error axi reader2 rresp"},
		{mcfe_error_axi_reader2_rxnfr_ostand,				"mcfe error axi reader2 rxnfr ostand"},
		{mcfe_error_axi_reader2_user_intfc,				"mcfe error axi reader2 user intfc"},
		{mcfe_error_axi_reader2_fifo_fail_full, 			"mcfe error axi reader2 fifo fail full"},
		{mcfe_error_axi_reader2_fifo_fail_empty,			"mcfe error axi reader2 fifo fail empty"},
		{mcfe_error_fifo_out_crc2_fifo_crc_mismatch,			"mcfe error fifo out crc2 fifo crc mismatch"},
		{mcfe_error_fifo_out_crc2_crc_fifo_overflow,			"mcfe error fifo out crc2 crc fifo overflow"},
		{mcfe_error_deserializer2_unsupported_format,			"mcfe error deserializer2 unsupported format"},
		{mcfe_error_deserializer2_geometry,				"mcfe error deserializer2 geometry"},
		{mcfe_error_deserializer2_underrun,				"mcfe error deserializer2 underrun"},
		{mcfe_error_axi_reader3_armaxwait,				"mcfe error axi reader3 armaxwait"},
		{mcfe_error_axi_reader3_rresp,					"mcfe error axi reader3 rresp"},
		{mcfe_error_axi_reader3_rxnfr_ostand,				"mcfe error axi reader3 rxnfr ostand"},
		{mcfe_error_axi_reader3_user_intfc,				"mcfe error axi reader3 user intfc"},
		{mcfe_error_axi_reader3_fifo_fail_full, 			"mcfe error axi reader3 fifo fail full"},
		{mcfe_error_axi_reader3_fifo_fail_empty,			"mcfe error axi reader3 fifo fail empty"},
		{mcfe_error_fifo_out_crc3_fifo_crc_mismatch,			"mcfe error fifo out crc3 fifo crc mismatch"},
		{mcfe_error_fifo_out_crc3_crc_fifo_overflow,			"mcfe error fifo out crc3 crc fifo overflow"},
		{mcfe_error_deserializer3_unsupported_format,			"mcfe error deserializer3 unsupported format"},
		{mcfe_error_deserializer3_geometry,				"mcfe error deserializer3 geometry"},
		{mcfe_error_deserializer3_underrun,				"mcfe error deserializer3 underrun"},
		{mcfe_error_axi_reader4_armaxwait,				"mcfe error axi reader4 armaxwait"},
		{mcfe_error_axi_reader4_rresp,					"mcfe error axi reader4 rresp"},
		{mcfe_error_axi_reader4_rxnfr_ostand,				"mcfe error axi reader4 rxnfr ostand"},
		/* 0x1c54 */
		{mcfe_error_axi_reader4_user_intfc,				"mcfe error axi reader4 user intfc"},
		{mcfe_error_axi_reader4_fifo_fail_full, 			"mcfe error axi reader4 fifo fail full"},
		{mcfe_error_axi_reader4_fifo_fail_empty,			"mcfe error axi reader4 fifo fail empty"},
		{mcfe_error_fifo_out_crc4_fifo_crc_mismatch,			"mcfe error fifo out crc4 fifo crc mismatch"},
		{mcfe_error_fifo_out_crc4_crc_fifo_overflow,			"mcfe error fifo out crc4 crc fifo overflow"},
		{mcfe_error_deserializer4_unsupported_format,			"mcfe error deserializer4 unsupported format"},
		{mcfe_error_deserializer4_geometry,				"mcfe error deserializer4 geometry"},
		{mcfe_error_deserializer4_underrun,				"mcfe error deserializer4 underrun"},
		{mcfe_error_synchronizer_framing,				"mcfe error synchronizer framing"},
		{mcfe_error_scheduler_input_statistics_overrun_0,		"mcfe error scheduler input statistics overrun 0"},
		{mcfe_error_scheduler_input_statistics_overrun_1,		"mcfe error scheduler input statistics overrun 1"},
		{mcfe_error_scheduler_input_statistics_overrun_2,		"mcfe error scheduler input statistics overrun 2"},
		{mcfe_error_scheduler_input_statistics_overrun_3,		"mcfe error scheduler input statistics overrun 3"},
		{mcfe_error_scheduler_config,					"mcfe error scheduler config"},
		{mcfe_error_scheduler_internal_error,				"mcfe error scheduler internal error"},
		{mcfe_error_scheduler_read_geometry_mismatch,			"mcfe error scheduler read geometry mismatch"},
		{mcfe_error_scheduler_pq_overflow,				"mcfe error scheduler pq overflow"},
		{mcfe_error_scheduler_pq_underflow,				"mcfe error scheduler pq underflow"},
		{mcfe_error_scheduler_pq_invalid_slot_mode,			"mcfe error scheduler pq invalid slot mode"},
		{mcfe_error_scheduler_slot_error,				"mcfe error scheduler slot error"},
		{mcfe_error_scoreboard_access_0,				"mcfe error scoreboard access 0"},
		{mcfe_error_scoreboard_access_1,				"mcfe error scoreboard access 1"},
		{mcfe_error_scoreboard_access_2,				"mcfe error scoreboard access 2"},
		{mcfe_error_scoreboard_access_3,				"mcfe error scoreboard access 3"},
		{mcfe_error_scoreboard_access_4,				"mcfe error scoreboard access 4"},
		{mcfe_error_scoreboard_invalid_command_0,			"mcfe error scoreboard invalid command 0"},
		{mcfe_error_scoreboard_invalid_command_1,			"mcfe error scoreboard invalid command 1"},
		{mcfe_error_scoreboard_invalid_command_2,			"mcfe error scoreboard invalid command 2"},
		{mcfe_error_scoreboard_invalid_command_3,			"mcfe error scoreboard invalid command 3"},
		{mcfe_error_scoreboard_invalid_command_4,			"mcfe error scoreboard invalid command 4"},
		{mcfe_error_scoreboard_buffer_collision,			"mcfe error scoreboard buffer collision"},
		{mcfe_error_scoreboard_crc_mismatch_0,				"mcfe error scoreboard crc mismatch 0"},
		/* 0x1c58 */
		{mcfe_error_scoreboard_crc_mismatch_1,				"mcfe error scoreboard crc mismatch 1"},
		{mcfe_error_scoreboard_crc_mismatch_2,				"mcfe error scoreboard crc mismatch 2"},
		{mcfe_error_scoreboard_crc_mismatch_3,				"mcfe error scoreboard crc mismatch 3"},
		{mcfe_error_scoreboard_crc_mismatch_4,				"mcfe error scoreboard crc mismatch 4"},
		{mcfe_error_buffer_config_buffer_access,			"mcfe error buffer config buffer access"},
		{mcfe_error_buffer_config_internal_fault,			"mcfe error buffer config internal fault"},
		{mcfe_error_buffer_config_config_crc_mismatch,			"mcfe error buffer config config crc mismatch"},
		{mcfe_error_config_dma_armaxwait,				"mcfe error config dma armaxwait"},
		{mcfe_error_config_dma_rresp,					"mcfe error config dma rresp"},
		{mcfe_error_config_dma_rxnfr_ostand,				"mcfe error config dma rxnfr ostand"},
		{mcfe_error_config_dma_user_intfc,				"mcfe error config dma user intfc"},
		{mcfe_error_config_dma_rfifo_fail_full, 			"mcfe error config dma rfifo fail full"},
		{mcfe_error_config_dma_rfifo_fail_empty,			"mcfe error config dma rfifo fail empty"},
		{mcfe_error_config_dma_bresp,					"mcfe error config dma bresp"},
		{mcfe_error_config_dma_awmaxwait,				"mcfe error config dma awmaxwait"},
		{mcfe_error_config_dma_wmaxwait,				"mcfe error config dma wmaxwait"},
		{mcfe_error_config_dma_wxact_ostand,				"mcfe error config dma wxact ostand"},
		{mcfe_error_config_dma_wfifo_fail_full, 			"mcfe error config dma wfifo fail full"},
		{mcfe_error_config_dma_wfifo_fail_empty,			"mcfe error config dma wfifo fail empty"},
		{mcfe_error_config_dma_read_overflow,				"mcfe error config dma read overflow"},
		{mcfe_error_config_dma_axi_overread,				"mcfe error config dma axi overread"},
		{mcfe_error_config_dma_axi_overwrite,				"mcfe error config dma axi overwrite"},
		{mcfe_error_config_dma_internal,				"mcfe error config dma internal"},
		{mcfe_error_arbiter_bc_access_out_of_range_0,			"mcfe error arbiter bc access out of range 0"},
		{mcfe_error_arbiter_bc_access_out_of_range_1,			"mcfe error arbiter bc access out of range 1"},
		{mcfe_error_arbiter_bc_access_out_of_range_2,			"mcfe error arbiter bc access out of range 2"},
		{mcfe_error_arbiter_bc_access_out_of_range_3,			"mcfe error arbiter bc access out of range 3"},
		{mcfe_error_arbiter_bc_access_out_of_range_4,			"mcfe error arbiter bc access out of range 4"},
		{mcfe_error_arbiter_bc_fifo_overflow,				"mcfe error arbiter bc fifo overflow"},
		{mcbe_error_serializer1_unsupported_format,			"mcbe error serializer1 unsupported format"},
		{mcbe_error_serializer1_output_overflow,			"mcbe error serializer1 output overflow"},
		{mcbe_error_fifo_in_crc1_fifo_crc_mismatch,			"mcbe error fifo in crc1 fifo crc mismatch"},
		/* 0x1c5c */
		{mcbe_error_fifo_in_crc1_crc_fifo_overflow,			"mcbe error fifo in crc1 crc fifo overflow"},
		{mcbe_error_axi_writer1_bresp,					"mcbe error axi writer1 bresp"},
		{mcbe_error_axi_writer1_awmaxwait,				"mcbe error axi writer1 awmaxwait"},
		{mcbe_error_axi_writer1_wmaxwait,				"mcbe error axi writer1 wmaxwait"},
		{mcbe_error_axi_writer1_wxact_ostand,				"mcbe error axi writer1 wxact ostand"},
		{mcbe_error_axi_writer1_user_intfc,				"mcbe error axi writer1 user intfc"},
		{mcbe_error_axi_writer1_fifo_fail_full, 			"mcbe error axi writer1 fifo fail full"},
		{mcbe_error_axi_writer1_fifo_fail_empty,			"mcbe error axi writer1 fifo fail empty"},
		{mcbe_error_axi_writer1_frame_dropped,				"mcbe error axi writer1 frame dropped"},
		{mcbe_error_fb_manager1_internal,				"mcbe error fb manager1 internal"},
		{mcbe_error_fb_manager1_pool_overflow,				"mcbe error fb manager1 pool overflow"},
		{mcbe_error_serializer2_unsupported_format,			"mcbe error serializer2 unsupported format"},
		{mcbe_error_serializer2_output_overflow,			"mcbe error serializer2 output overflow"},
		{mcbe_error_fifo_in_crc2_fifo_crc_mismatch,			"mcbe error fifo in crc2 fifo crc mismatch"},
		{mcbe_error_fifo_in_crc2_crc_fifo_overflow,			"mcbe error fifo in crc2 crc fifo overflow"},
		{mcbe_error_axi_writer2_bresp,					"mcbe error axi writer2 bresp"},
		{mcbe_error_axi_writer2_awmaxwait,				"mcbe error axi writer2 awmaxwait"},
		{mcbe_error_axi_writer2_wmaxwait,				"mcbe error axi writer2 wmaxwait"},
		{mcbe_error_axi_writer2_wxact_ostand,				"mcbe error axi writer2 wxact ostand"},
		{mcbe_error_axi_writer2_user_intfc,				"mcbe error axi writer2 user intfc"},
		{mcbe_error_axi_writer2_fifo_fail_full, 			"mcbe error axi writer2 fifo fail full"},
		{mcbe_error_axi_writer2_fifo_fail_empty,			"mcbe error axi writer2 fifo fail empty"},
		{mcbe_error_axi_writer2_frame_dropped,				"mcbe error axi writer2 frame dropped"},
		{mcbe_error_fb_manager2_internal,				"mcbe error fb manager2 internal"},
		{mcbe_error_fb_manager2_pool_overflow,				"mcbe error fb manager2 pool overflow"},
		{mcbe_error_serializer3_unsupported_format,			"mcbe error serializer3 unsupported format"},
		{mcbe_error_serializer3_output_overflow,			"mcbe error serializer3 output overflow"},
		{mcbe_error_fifo_in_crc3_fifo_crc_mismatch,			"mcbe error fifo in crc3 fifo crc mismatch"},
		{mcbe_error_fifo_in_crc3_crc_fifo_overflow,			"mcbe error fifo in crc3 crc fifo overflow"},
		{mcbe_error_axi_writer3_bresp,					"mcbe error axi writer3 bresp"},
		{mcbe_error_axi_writer3_awmaxwait,				"mcbe error axi writer3 awmaxwait"},
		{mcbe_error_axi_writer3_wmaxwait,				"mcbe error axi writer3 wmaxwait"},
		/* 0x1c60 */
		{mcbe_error_axi_writer3_wxact_ostand,				"mcbe error axi writer3 wxact ostand"},
		{mcbe_error_axi_writer3_user_intfc,				"mcbe error axi writer3 user intfc"},
		{mcbe_error_axi_writer3_fifo_fail_full, 			"mcbe error axi writer3 fifo fail full"},
		{mcbe_error_axi_writer3_fifo_fail_empty,			"mcbe error axi writer3 fifo fail empty"},
		{mcbe_error_axi_writer3_frame_dropped,				"mcbe error axi writer3 frame dropped"},
		{mcbe_error_fb_manager3_internal,				"mcbe error fb manager3 internal"},
		{mcbe_error_fb_manager3_pool_overflow,				"mcbe error fb manager3 pool overflow"},
		{mcbe_error_serializer4_unsupported_format,			"mcbe error serializer4 unsupported format"},
		{mcbe_error_serializer4_output_overflow,			"mcbe error serializer4 output overflow"},
		{mcbe_error_fifo_in_crc4_fifo_crc_mismatch,			"mcbe error fifo in crc4 fifo crc mismatch"},
		{mcbe_error_fifo_in_crc4_crc_fifo_overflow,			"mcbe error fifo in crc4 crc fifo overflow"},
		{mcbe_error_axi_writer4_bresp,					"mcbe error axi writer4 bresp"},
		{mcbe_error_axi_writer4_awmaxwait,				"mcbe error axi writer4 awmaxwait"},
		{mcbe_error_axi_writer4_wmaxwait,				"mcbe error axi writer4 wmaxwait"},
		{mcbe_error_axi_writer4_wxact_ostand,				"mcbe error axi writer4 wxact ostand"},
		{mcbe_error_axi_writer4_user_intfc,				"mcbe error axi writer4 user intfc"},
		{mcbe_error_axi_writer4_fifo_fail_full, 			"mcbe error axi writer4 fifo fail full"},
		{mcbe_error_axi_writer4_fifo_fail_empty,			"mcbe error axi writer4 fifo fail empty"},
		{mcbe_error_axi_writer4_frame_dropped,				"mcbe error axi writer4 frame dropped"},
		{mcbe_error_fb_manager4_internal,				"mcbe error fb manager4 internal"},
		{mcbe_error_fb_manager4_pool_overflow,				"mcbe error fb manager4 pool overflow"},
		{mcbe_error_scoreboard_access_0,				"mcbe error scoreboard access 0"},
		{mcbe_error_scoreboard_access_1,				"mcbe error scoreboard access 1"},
		{mcbe_error_scoreboard_access_2,				"mcbe error scoreboard access 2"},
		{mcbe_error_scoreboard_access_3,				"mcbe error scoreboard access 3"},
		{mcbe_error_scoreboard_access_4,				"mcbe error scoreboard access 4"},
		{mcbe_error_scoreboard_invalid_command_0,			"mcbe error scoreboard invalid command 0"},
		{mcbe_error_scoreboard_invalid_command_1,			"mcbe error scoreboard invalid command 1"},
		{mcbe_error_scoreboard_invalid_command_2,			"mcbe error scoreboard invalid command 2"},
		{mcbe_error_scoreboard_invalid_command_3,			"mcbe error scoreboard invalid command 3"},
		{mcbe_error_scoreboard_invalid_command_4,			"mcbe error scoreboard invalid command 4"},
		{mcbe_error_scoreboard_buffer_collision,			"mcbe error scoreboard buffer collision"},
		/* 0x1c64 */
		{mcbe_error_scoreboard_crc_mismatch_0,				"mcbe error scoreboard crc mismatch 0"},
		{mcbe_error_scoreboard_crc_mismatch_1,				"mcbe error scoreboard crc mismatch 1"},
		{mcbe_error_scoreboard_crc_mismatch_2,				"mcbe error scoreboard crc mismatch 2"},
		{mcbe_error_scoreboard_crc_mismatch_3,				"mcbe error scoreboard crc mismatch 3"},
		{mcbe_error_scoreboard_crc_mismatch_4,				"mcbe error scoreboard crc mismatch 4"},
		{mcbe_error_buffer_config_buffer_access,			"mcbe error buffer config buffer access"},
		{mcbe_error_buffer_config_internal_fault,			"mcbe error buffer config internal fault"},
		{mcbe_error_buffer_config_config_crc_mismatch,			"mcbe error buffer config config crc mismatch"},
		{mcbe_error_arbiter_bc_access_out_of_range_0,			"mcbe error arbiter bc access out of range 0"},
		{mcbe_error_arbiter_bc_access_out_of_range_1,			"mcbe error arbiter bc access out of range 1"},
		{mcbe_error_arbiter_bc_access_out_of_range_2,			"mcbe error arbiter bc access out of range 2"},
		{mcbe_error_arbiter_bc_access_out_of_range_3,			"mcbe error arbiter bc access out of range 3"},
		{mcbe_error_arbiter_bc_access_out_of_range_4,			"mcbe error arbiter bc access out of range 4"},
		{mcbe_error_arbiter_bc_fifo_overflow,				"mcbe error arbiter bc fifo overflow"},
		{stream_crossbar_error_invalid_configuration,			"stream crossbar error invalid configuration"},
		{video_test_gen_config_checker_config_error,			"video test gen config checker config error"},
		{scaler_raw_crc_data_bist_o_fault_crc_mismatch, 		"scaler raw crc data bist o fault crc mismatch"},
		{scaler_raw_bist_sequencer_error_test_timeout,			"scaler raw bist sequencer error test timeout"},
		{scaler_raw_bist_sequencer_error_test_collision,		"scaler raw bist sequencer error test collision"},
		{scaler_raw_config_checker_config_error,			"scaler raw config checker config error"},
		{scaler_raw_delay_line_checker_delay_line_error,		"scaler raw delay line checker delay line error"},
		{scaler_raw_line_repeat_detector_repeating_line_warning,	"scaler raw line repeat detector repeating line warning"},
		{scaler_raw_line_repeat_detector_repeating_line_error,		"scaler raw line repeat detector repeating line error"},
		{scaler_rgb_crc_data_bist_o_fault_crc_mismatch, 		"scaler rgb crc data bist o fault crc mismatch"},
		{scaler_rgb_bist_sequencer_error_test_timeout,			"scaler rgb bist sequencer error test timeout"},
		{scaler_rgb_bist_sequencer_error_test_collision,		"scaler rgb bist sequencer error test collision"},
		{scaler_rgb_config_checker_config_error,			"scaler rgb config checker config error"},
		{scaler_rgb_line_repeat_detector_repeating_line_warning,	"scaler rgb line repeat detector repeating line warning"},
		{scaler_rgb_line_repeat_detector_repeating_line_error,		"scaler rgb line repeat detector repeating line error"},
		{scaler_rgb_delay_line_check_delay_line_error,			"scaler rgb delay line check delay line error"},
		{frame_check_sensor_1_fault_o,					"frame check sensor 1 fault o"},
		{frame_repeat_sensor_1_repeating_frame_warning, 		"frame repeat sensor 1 repeating frame warning"},
		/* 0x1c68 */
		{frame_repeat_sensor_1_repeating_frame_error,			"frame repeat sensor 1 repeating frame error"},
		{metering_hist_1_config_checker_config_error,			"metering hist 1 config checker config error"},
		{frame_check_sensor_2_fault_o,					"frame check sensor 2 fault o"},
		{frame_repeat_sensor_2_repeating_frame_warning, 		"frame repeat sensor 2 repeating frame warning"},
		{frame_repeat_sensor_2_repeating_frame_error,			"frame repeat sensor 2 repeating frame error"},
		{metering_hist_2_config_checker_config_error,			"metering hist 2 config checker config error"},
		{frame_check_sensor_3_fault_o,					"frame check sensor 3 fault o"},
		{frame_repeat_sensor_3_repeating_frame_warning, 		"frame repeat sensor 3 repeating frame warning"},
		{frame_repeat_sensor_3_repeating_frame_error,			"frame repeat sensor 3 repeating frame error"},
		{metering_hist_3_config_checker_config_error,			"metering hist 3 config checker config error"},
		{frame_check_sensor_4_fault_o,					"frame check sensor 4 fault o"},
		{frame_repeat_sensor_4_repeating_frame_warning, 		"frame repeat sensor 4 repeating frame warning"},
		{frame_repeat_sensor_4_repeating_frame_error,			"frame repeat sensor 4 repeating frame error"},
		{metering_hist_4_config_checker_config_error,			"metering hist 4 config checker config error"},
		{frame_check_isp_fault_o,					"frame check isp fault o"},
		{input_formatter_parameter_error,				"input formatter parameter error"},
		{input_formatter_config_checker_config_error,			"input formatter config checker config error"},
		{frame_stitch_crc_data_bist_o_fault_crc_mismatch,		"frame stitch crc data bist o fault crc mismatch"},
		{frame_stitch_bist_sequencer_error_test_timeout,		"frame stitch bist sequencer error test timeout"},
		{frame_stitch_bist_sequencer_error_test_collision,		"frame stitch bist sequencer error test collision"},
		{frame_stitch_config_checker_config_error,			"frame stitch config checker config error"},
		{fstitch1_line_repeat_detector_repeating_line_warning,		"fstitch1 line repeat detector repeating line warning"},
		{fstitch1_line_repeat_detector_repeating_line_error,		"fstitch1 line repeat detector repeating line error"},
		{fstitch1_delay_line_check_delay_line_error,			"fstitch1 delay line check delay line error"},
		{fstitch2_line_repeat_detector_repeating_line_warning,		"fstitch2 line repeat detector repeating line warning"},
		{fstitch2_line_repeat_detector_repeating_line_error,		"fstitch2 line repeat detector repeating line error"},
		{fstitch2_delay_line_check_delay_line_error,			"fstitch2 delay line check delay line error"},
		{fstitch3_line_repeat_detector_repeating_line_warning,		"fstitch3 line repeat detector repeating line warning"},
		{fstitch3_line_repeat_detector_repeating_line_error,		"fstitch3 line repeat detector repeating line error"},
		{fstitch3_delay_line_check_delay_line_error,			"fstitch3 delay line check delay line error"},
		{frame_repeat_isp_repeating_frame_warning,			"frame repeat isp repeating frame warning"},
		{frame_repeat_isp_repeating_frame_error,			"frame repeat isp repeating frame error"},
		/* 0x1c6c */
		{gamma_fe_config_checker_config_error,				"gamma fe config checker config error"},
		{gamma_fesq_config_checker_config_error,			"gamma fesq config checker config error"},
		{raw_frontend_crc_data_bist_o_fault_crc_mismatch,		"raw frontend crc data bist o fault crc mismatch"},
		{raw_frontend_bist_sequencer_error_test_timeout,		"raw frontend bist sequencer error test timeout"},
		{raw_frontend_bist_sequencer_error_test_collision,		"raw frontend bist sequencer error test collision"},
		{raw_frontend_config_checker_config_error,			"raw frontend config checker config error"},
		{exp_fifo_error_serializer_unsupported_format,			"exp fifo error serializer unsupported format"},
		{exp_fifo_error_serializer_output_overflow,			"exp fifo error serializer output overflow"},
		{exp_fifo_error_fifo_in_crc_fifo_crc_mismatch,			"exp fifo error fifo in crc fifo crc mismatch"},
		{exp_fifo_error_fifo_in_crc_crc_fifo_overflow,			"exp fifo error fifo in crc crc fifo overflow"},
		{exp_fifo_error_deserializer_unsupported_format,		"exp fifo error deserializer unsupported format"},
		{exp_fifo_error_deserializer_geometry,				"exp fifo error deserializer geometry"},
		{defect_pixel_config_checker_config_error,			"defect pixel config checker config error"},
		{sinter_crc_data_bist_o_fault_crc_mismatch,			"sinter crc data bist o fault crc mismatch"},
		{sinter_bist_sequencer_error_test_timeout,			"sinter bist sequencer error test timeout"},
		{sinter_bist_sequencer_error_test_collision,			"sinter bist sequencer error test collision"},
		{sinter_config_checker_config_error,				"sinter config checker config error"},
		{ca_correction_delay_line_checker_delay_line_error,		"ca correction delay line checker delay line error"},
		{ca_correction_error_range,					"ca correction error range"},
		{ca_correction_error_cache,					"ca correction error cache"},
		{ca_correction_error_address,					"ca correction error address"},
		{ca_correction_config_checker_config_error,			"ca correction config checker config error"},
		{gamma_besq_config_checker_config_error,			"gamma besq config checker config error"},
		{gamma_be0_config_checker_config_error, 			"gamma be0 config checker config error"},
		{gamma_be1_config_checker_config_error, 			"gamma be1 config checker config error"},
		{white_balance_config_checker_config_error,			"white balance config checker config error"},
		{radial_shading_crc_data_bist_o_fault_crc_mismatch,		"radial shading crc data bist o fault crc mismatch"},
		{radial_shading_bist_sequencer_error_test_timeout,		"radial shading bist sequencer error test timeout"},
		{radial_shading_bist_sequencer_error_test_collision,		"radial shading bist sequencer error test collision"},
		{radial_shading_config_checker_config_error,			"radial shading config checker config error"},
		{mesh_shading_config_checker_config_error,			"mesh shading config checker config error"},
		{iridix_iridix_error_parameter, 				"iridix iridix error parameter"},
		/* 0x1c70 */
		{iridix_iridix_error_internal,					"iridix iridix error internal"},
		{iridix_crc_data_bist_o_fault_crc_mismatch,			"iridix crc data bist o fault crc mismatch"},
		{iridix_bist_sequencer_error_test_timeout,			"iridix bist sequencer error test timeout"},
		{iridix_bist_sequencer_error_test_collision,			"iridix bist sequencer error test collision"},
		{iridix_config_checker_config_error,				"iridix config checker config error"},
		{antifog_hist_config_checker_config_error,			"antifog hist config checker config error"},
		{demosaic_delay_line_checker_delay_line_error,			"demosaic delay line checker delay line error"},
		{demosaic_line_repeat_detector_repeating_line_warning,		"demosaic line repeat detector repeating line warning"},
		{demosaic_line_repeat_detector_repeating_line_error,		"demosaic line repeat detector repeating line error"},
		{demosaic_crc_data_bist_o_fault_crc_mismatch,			"demosaic crc data bist o fault crc mismatch"},
		{demosaic_bist_sequencer_error_test_timeout,			"demosaic bist sequencer error test timeout"},
		{demosaic_bist_sequencer_error_test_collision,			"demosaic bist sequencer error test collision"},
		{demosaic_config_checker_config_error,				"demosaic config checker config error"},
		{pf_correction_config_checker_config_error,			"pf correction config checker config error"},
		{color_matrix_config_checker_config_error,			"color matrix config checker config error"},
		{crop_config_checker_config_error,				"crop config checker config error"},
		{frame_check_isp_crop_fault_o,					"frame check isp crop fault o"},
		{cnr_crc_data_bist_o_fault_crc_mismatch,			"cnr crc data bist o fault crc mismatch"},
		{reserved_338,							"reserved 338"},
		{reserved_339,							"reserved 339"},
		{cnr_bist_sequencer_error_test_timeout, 			"cnr bist sequencer error test timeout"},
		{cnr_bist_sequencer_error_test_collision,			"cnr bist sequencer error test collision"},
		{cnr_config_checker_config_error,				"cnr config checker config error"},
		{out_format_crc_data_bist_o_fault_crc_mismatch, 		"out format crc data bist o fault crc mismatch"},
		{out_format_bist_sequencer_error_test_timeout,			"out format bist sequencer error test timeout"},
		{out_format_bist_sequencer_error_test_collision,		"out format bist sequencer error test collision"},
		{out_format_config_checker_config_error,			"out format config checker config error"},
		{frame_check_isp_out_2_fault_o, 				"frame check isp out 2 fault o"},
		{frame_check_isp_out_3_fault_o, 				"frame check isp out 3 fault o"},
		{frame_check_isp_out_1_fault_o, 				"frame check isp out 1 fault o"},
		{scaler_raw_scaler_raw_fifo_crc_error,				"scaler raw scaler raw fifo crc error"},
		{reserved_351,							"reserved 351"},
		/* 0x1c74 */
		{reserved_352,							"reserved 352"},
		{reserved_353,							"reserved 353"},
		{reserved_354,							"reserved 354"},
		{reserved_355,							"reserved 355"},
		{reserved_356,							"reserved 356"},
		{reserved_357,							"reserved 357"},
		{reserved_358,							"reserved 358"},
		{reserved_359,							"reserved 359"},
		{crc_check_1_fault_crc_mismatch,				"crc check 1 fault crc mismatch"},
		{crc_check_2_fault_crc_mismatch,				"crc check 2 fault crc mismatch"},
		{crc_check_3_fault_crc_mismatch,				"crc check 3 fault crc mismatch"},
		{crc_check_a1_fault_crc_mismatch,				"crc check a1 fault crc mismatch"},
		{crc_check_a2_fault_crc_mismatch,				"crc check a2 fault crc mismatch"},
		{crc_check_a3_fault_crc_mismatch,				"crc check a3 fault crc mismatch"},
		{crop_rccb_config_checker_config_error, 			"crop rccb config checker config error"},
		{pc_fifo_error_serializer1_unsupported_format,			"pc fifo error serializer1 unsupported format"},
		{pc_fifo_error_serializer1_output_overflow,			"pc fifo error serializer1 output overflow"},
		{pc_fifo_error_fifo_in_crc1_fifo_crc_mismatch,			"pc fifo error fifo in crc1 fifo crc mismatch"},
		{pc_fifo_error_fifo_in_crc1_crc_fifo_overflow,			"pc fifo error fifo in crc1 crc fifo overflow"},
		{pc_fifo_error_serializer2_unsupported_format,			"pc fifo error serializer2 unsupported format"},
		{pc_fifo_error_serializer2_output_overflow,			"pc fifo error serializer2 output overflow"},
		{pc_fifo_error_fifo_in_crc2_fifo_crc_mismatch,			"pc fifo error fifo in crc2 fifo crc mismatch"},
		{pc_fifo_error_fifo_in_crc2_crc_fifo_overflow,			"pc fifo error fifo in crc2 crc fifo overflow"},
		{pc_fifo_error_synchronizer_framing,				"pc fifo error synchronizer framing"},
		{pc_fifo_error_combiner_framing,				"pc fifo error combiner framing"},
		{pc_fifo_error_combiner_configuration,				"pc fifo error combiner configuration"},
		{pc_fifo_error_deserializer_unsupported_format, 		"pc fifo error deserializer unsupported format"},
		{pc_fifo_error_deserializer_geometry,				"pc fifo error deserializer geometry"},
		{crop_pc_fs_config_checker_config_error,			"crop pc fs config checker config error"},
		{crop_pc_dp_config_checker_config_error,			"crop pc dp config checker config error"},
		{metering_aexp_config_checker_config_error,			"metering aexp config checker config error"},
		{metering_awb_config_checker_config_error,			"metering awb config checker config error"},
		/* 0x1c78 */
		{raw_frontend_line_repeat_detector_repeating_line_warning,	"raw frontend line repeat detector repeating line warning"},
		{raw_frontend_line_repeat_detector_repeating_line_error,	"raw frontend line repeat detector repeating line error"},
		{raw_frontend_delay_line5_check_delay_line_error,		"raw frontend delay line5 check delay line error"},
		{sinter_delay_line_check_delay_line_error,			"sinter delay line check delay line error"},
		{iridix_delay_line_check_delay_line_error,			"iridix delay line check delay line error"},
		{out_format_yuv_uv_delay_line_check_delay_line_error,		"out format yuv uv delay line check delay line error"},
		{out_format_uv_delay_line_check_delay_line_error,		"out format uv delay line check delay line error"},
		{out_format_ab_delay_line_check_delay_line_error,		"out format ab delay line check delay line error"},
		{interrupts_error_interrupt_double,				"interrupts error interrupt double"},
		{frame_check_sensor_1_error_active_width_below_limit,		"frame check sensor 1 error active width below limit"},
		{frame_check_sensor_1_error_active_width_above_limit,		"frame check sensor 1 error active width above limit"},
		{frame_check_sensor_1_error_active_height_below_limit,		"frame check sensor 1 error active height below limit"},
		{frame_check_sensor_1_error_active_height_above_limit,		"frame check sensor 1 error active height above limit"},
		{frame_check_sensor_1_error_horizontal_blank_below_limit,	"frame check sensor 1 error horizontal blank below limit"},
		{frame_check_sensor_1_error_horizontal_blank_above_limit,	"frame check sensor 1 error horizontal blank above limit"},
		{frame_check_sensor_1_error_vertical_blank_below_limit, 	"frame check sensor 1 error vertical blank below limit"},
		{frame_check_sensor_1_error_vertical_blank_above_limit, 	"frame check sensor 1 error vertical blank above limit"},
		{frame_check_sensor_1_error_field_during_active_video,		"frame check sensor 1 error field during active video"},
		{frame_check_sensor_1_error_extra_field_during_vblanking,	"frame check sensor 1 error extra field during vblanking"},
		{frame_check_sensor_1_error_manual_trigger,			"frame check sensor 1 error manual trigger"},
		{frame_check_sensor_1_error_internal_fault,			"frame check sensor 1 error internal fault"},
		{frame_check_sensor_2_error_active_width_below_limit,		"frame check sensor 2 error active width below limit"},
		{frame_check_sensor_2_error_active_width_above_limit,		"frame check sensor 2 error active width above limit"},
		{frame_check_sensor_2_error_active_height_below_limit,		"frame check sensor 2 error active height below limit"},
		{frame_check_sensor_2_error_active_height_above_limit,		"frame check sensor 2 error active height above limit"},
		{frame_check_sensor_2_error_horizontal_blank_below_limit,	"frame check sensor 2 error horizontal blank below limit"},
		{frame_check_sensor_2_error_horizontal_blank_above_limit,	"frame check sensor 2 error horizontal blank above limit"},
		{frame_check_sensor_2_error_vertical_blank_below_limit, 	"frame check sensor 2 error vertical blank below limit"},
		{frame_check_sensor_2_error_vertical_blank_above_limit, 	"frame check sensor 2 error vertical blank above limit"},
		{frame_check_sensor_2_error_field_during_active_video,		"frame check sensor 2 error field during active video"},
		{frame_check_sensor_2_error_extra_field_during_vblanking,	"frame check sensor 2 error extra field during vblanking"},
		{frame_check_sensor_2_error_manual_trigger,			"frame check sensor 2 error manual trigger"},
		/* 0x1c7c */
		{frame_check_sensor_2_error_internal_fault,			"frame check sensor 2 error internal fault"},
		{frame_check_sensor_3_error_active_width_below_limit,		"frame check sensor 3 error active width below limit"},
		{frame_check_sensor_3_error_active_width_above_limit,		"frame check sensor 3 error active width above limit"},
		{frame_check_sensor_3_error_active_height_below_limit,		"frame check sensor 3 error active height below limit"},
		{frame_check_sensor_3_error_active_height_above_limit,		"frame check sensor 3 error active height above limit"},
		{frame_check_sensor_3_error_horizontal_blank_below_limit,	"frame check sensor 3 error horizontal blank below limit"},
		{frame_check_sensor_3_error_horizontal_blank_above_limit,	"frame check sensor 3 error horizontal blank above limit"},
		{frame_check_sensor_3_error_vertical_blank_below_limit, 	"frame check sensor 3 error vertical blank below limit"},
		{frame_check_sensor_3_error_vertical_blank_above_limit, 	"frame check sensor 3 error vertical blank above limit"},
		{frame_check_sensor_3_error_field_during_active_video,		"frame check sensor 3 error field during active video"},
		{frame_check_sensor_3_error_extra_field_during_vblanking,	"frame check sensor 3 error extra field during vblanking"},
		{frame_check_sensor_3_error_manual_trigger,			"frame check sensor 3 error manual trigger"},
		{frame_check_sensor_3_error_internal_fault,			"frame check sensor 3 error internal fault"},
		{frame_check_sensor_4_error_active_width_below_limit,		"frame check sensor 4 error active width below limit"},
		{frame_check_sensor_4_error_active_width_above_limit,		"frame check sensor 4 error active width above limit"},
		{frame_check_sensor_4_error_active_height_below_limit,		"frame check sensor 4 error active height below limit"},
		{frame_check_sensor_4_error_active_height_above_limit,		"frame check sensor 4 error active height above limit"},
		{frame_check_sensor_4_error_horizontal_blank_below_limit,	"frame check sensor 4 error horizontal blank below limit"},
		{frame_check_sensor_4_error_horizontal_blank_above_limit,	"frame check sensor 4 error horizontal blank above limit"},
		{frame_check_sensor_4_error_vertical_blank_below_limit, 	"frame check sensor 4 error vertical blank below limit"},
		{frame_check_sensor_4_error_vertical_blank_above_limit, 	"frame check sensor 4 error vertical blank above limit"},
		{frame_check_sensor_4_error_field_during_active_video,		"frame check sensor 4 error field during active video"},
		{frame_check_sensor_4_error_extra_field_during_vblanking,	"frame check sensor 4 error extra field during vblanking"},
		{frame_check_sensor_4_error_manual_trigger,			"frame check sensor 4 error manual trigger"},
		{frame_check_sensor_4_error_internal_fault,			"frame check sensor 4 error internal fault"},
		{frame_check_isp_error_active_width_below_limit,		"frame check isp error active width below limit"},
		{frame_check_isp_error_active_width_above_limit,		"frame check isp error active width above limit"},
		{frame_check_isp_error_active_height_below_limit,		"frame check isp error active height below limit"},
		{frame_check_isp_error_active_height_above_limit,		"frame check isp error active height above limit"},
		{frame_check_isp_error_horizontal_blank_below_limit,		"frame check isp error horizontal blank below limit"},
		{frame_check_isp_error_horizontal_blank_above_limit,		"frame check isp error horizontal blank above limit"},
		{frame_check_isp_error_vertical_blank_below_limit,		"frame check isp error vertical blank below limit"},
		/* 0x1c80 */
		{frame_check_isp_error_vertical_blank_above_limit,		"frame check isp error vertical blank above limit"},
		{frame_check_isp_error_field_during_active_video,		"frame check isp error field during active video"},
		{frame_check_isp_error_extra_field_during_vblanking,		"frame check isp error extra field during vblanking"},
		{frame_check_isp_error_manual_trigger,				"frame check isp error manual trigger"},
		{frame_check_isp_error_internal_fault,				"frame check isp error internal fault"},
		{frame_check_isp_crop_error_active_width_below_limit,		"frame check isp crop error active width below limit"},
		{frame_check_isp_crop_error_active_width_above_limit,		"frame check isp crop error active width above limit"},
		{frame_check_isp_crop_error_active_height_below_limit,		"frame check isp crop error active height below limit"},
		{frame_check_isp_crop_error_active_height_above_limit,		"frame check isp crop error active height above limit"},
		{frame_check_isp_crop_error_horizontal_blank_below_limit,	"frame check isp crop error horizontal blank below limit"},
		{frame_check_isp_crop_error_horizontal_blank_above_limit,	"frame check isp crop error horizontal blank above limit"},
		{frame_check_isp_crop_error_vertical_blank_below_limit, 	"frame check isp crop error vertical blank below limit"},
		{frame_check_isp_crop_error_vertical_blank_above_limit, 	"frame check isp crop error vertical blank above limit"},
		{frame_check_isp_crop_error_field_during_active_video,		"frame check isp crop error field during active video"},
		{frame_check_isp_crop_error_extra_field_during_vblanking,	"frame check isp crop error extra field during vblanking"},
		{frame_check_isp_crop_error_manual_trigger,			"frame check isp crop error manual trigger"},
		{frame_check_isp_crop_error_internal_fault,			"frame check isp crop error internal fault"},
		{frame_check_isp_out_2_error_active_width_below_limit,		"frame check isp out 2 error active width below limit"},
		{frame_check_isp_out_2_error_active_width_above_limit,		"frame check isp out 2 error active width above limit"},
		{frame_check_isp_out_2_error_active_height_below_limit, 	"frame check isp out 2 error active height below limit"},
		{frame_check_isp_out_2_error_active_height_above_limit, 	"frame check isp out 2 error active height above limit"},
		{frame_check_isp_out_2_error_horizontal_blank_below_limit,	"frame check isp out 2 error horizontal blank below limit"},
		{frame_check_isp_out_2_error_horizontal_blank_above_limit,	"frame check isp out 2 error horizontal blank above limit"},
		{frame_check_isp_out_2_error_vertical_blank_below_limit,	"frame check isp out 2 error vertical blank below limit"},
		{frame_check_isp_out_2_error_vertical_blank_above_limit,	"frame check isp out 2 error vertical blank above limit"},
		{frame_check_isp_out_2_error_field_during_active_video, 	"frame check isp out 2 error field during active video"},
		{frame_check_isp_out_2_error_extra_field_during_vblanking,	"frame check isp out 2 error extra field during vblanking"},
		{frame_check_isp_out_2_error_manual_trigger,			"frame check isp out 2 error manual trigger"},
		{frame_check_isp_out_2_error_internal_fault,			"frame check isp out 2 error internal fault"},
		{frame_check_isp_out_3_error_active_width_below_limit,		"frame check isp out 3 error active width below limit"},
		{frame_check_isp_out_3_error_active_width_above_limit,		"frame check isp out 3 error active width above limit"},
		{frame_check_isp_out_3_error_active_height_below_limit, 	"frame check isp out 3 error active height below limit"},
		/* 0x1c84 */
		{frame_check_isp_out_3_error_active_height_above_limit, 	"frame check isp out 3 error active height above limit"},
		{frame_check_isp_out_3_error_horizontal_blank_below_limit,	"frame check isp out 3 error horizontal blank below limit"},
		{frame_check_isp_out_3_error_horizontal_blank_above_limit,	"frame check isp out 3 error horizontal blank above limit"},
		{frame_check_isp_out_3_error_vertical_blank_below_limit,	"frame check isp out 3 error vertical blank below limit"},
		{frame_check_isp_out_3_error_vertical_blank_above_limit,	"frame check isp out 3 error vertical blank above limit"},
		{frame_check_isp_out_3_error_field_during_active_video, 	"frame check isp out 3 error field during active video"},
		{frame_check_isp_out_3_error_extra_field_during_vblanking,	"frame check isp out 3 error extra field during vblanking"},
		{frame_check_isp_out_3_error_manual_trigger,			"frame check isp out 3 error manual trigger"},
		{frame_check_isp_out_3_error_internal_fault,			"frame check isp out 3 error internal fault"},
		{frame_check_isp_out_1_error_active_width_below_limit,		"frame check isp out 1 error active width below limit"},
		{frame_check_isp_out_1_error_active_width_above_limit,		"frame check isp out 1 error active width above limit"},
		{frame_check_isp_out_1_error_active_height_below_limit, 	"frame check isp out 1 error active height below limit"},
		{frame_check_isp_out_1_error_active_height_above_limit, 	"frame check isp out 1 error active height above limit"},
		{frame_check_isp_out_1_error_horizontal_blank_below_limit,	"frame check isp out 1 error horizontal blank below limit"},
		{frame_check_isp_out_1_error_horizontal_blank_above_limit,	"frame check isp out 1 error horizontal blank above limit"},
		{frame_check_isp_out_1_error_vertical_blank_below_limit,	"frame check isp out 1 error vertical blank below limit"},
		{frame_check_isp_out_1_error_vertical_blank_above_limit,	"frame check isp out 1 error vertical blank above limit"},
		{frame_check_isp_out_1_error_field_during_active_video, 	"frame check isp out 1 error field during active video"},
		{frame_check_isp_out_1_error_extra_field_during_vblanking,	"frame check isp out 1 error extra field during vblanking"},
		{frame_check_isp_out_1_error_manual_trigger,			"frame check isp out 1 error manual trigger"},
		{frame_check_isp_out_1_error_internal_fault,			"frame check isp out 1 error internal fault"},
		{ic_sconfig_pclk_top_cdma_fault_s_address_range,		"ic sconfig pclk top cdma fault s address range"},
		{ic_sconfig_pclk_top_cdma_fault_h_rvalid,			"ic sconfig pclk top cdma fault h rvalid"},
		{ic_sconfig_vclk2_top_fault_s_address_range,			"ic sconfig vclk2 top fault s address range"},
		{ic_sconfig_vclk2_top_fault_h_rvalid,				"ic sconfig vclk2 top fault h rvalid"},
		{ic_sconfig_vclk_top_fault_s_address_range,			"ic sconfig vclk top fault s address range"},
		{ic_sconfig_vclk_top_fault_h_rvalid,				"ic sconfig vclk top fault h rvalid"},
		{ic_sconfig_frontend_top_fault_s_address_range, 		"ic sconfig frontend top fault s address range"},
		{ic_sconfig_frontend_top_fault_h_rvalid,			"ic sconfig frontend top fault h rvalid"},
		{ic_sconfig_top_cdma_fault_s_address_range,			"ic sconfig top cdma fault s address range"},
		{ic_sconfig_top_cdma_fault_h_rvalid,				"ic sconfig top cdma fault h rvalid"},
		{ic_serror_metering_arb_access_out_of_range_0,			"ic serror metering arb access out of range 0"},
		/* 0x1c88 */
		{ic_serror_metering_arb_access_out_of_range_1,			"ic serror metering arb access out of range 1"},
		{ic_serror_arb_hist_access_out_of_range_0,			"ic serror arb hist access out of range 0"},
		{ic_serror_arb_hist_access_out_of_range_1,			"ic serror arb hist access out of range 1"},
		{ic_serror_arb_hist_access_out_of_range_2,			"ic serror arb hist access out of range 2"},
		{ic_serror_arb_hist_access_out_of_range_3,			"ic serror arb hist access out of range 3"},
		{ic_serror_arb_hist_access_out_of_range_4,			"ic serror arb hist access out of range 4"},
		{raw_frontend_delay_line_checker_delay_line_error,		"raw frontend delay line checker delay line error"},
		{pf_correction_crc_data_bist_o_fault_crc_mismatch,		"pf correction crc data bist o fault crc mismatch"},
		{pf_correction_bist_sequencer_error_test_timeout,		"pf correction bist sequencer error test timeout"},
		{pf_correction_bist_sequencer_error_test_collision,		"pf correction bist sequencer error test collision"},
		{wi_parity_error_m_awreadychk,					"wi parity error m awreadychk"},
		{wi_parity_error_m_wreadychk,					"wi parity error m wreadychk"},
		{wi_parity_error_m_bvalidchk,					"wi parity error m bvalidchk"},
		{wi_parity_error_m_arreadychk,					"wi parity error m arreadychk"},
		{wi_parity_error_m_rvalidchk,					"wi parity error m rvalidchk"},
		{wi_parity_error_m_bidchk,					"wi parity error m bidchk"},
		{wi_parity_error_m_brespchk,					"wi parity error m brespchk"},
		{wi_parity_error_m_ridchk,					"wi parity error m ridchk"},
		{wi_parity_error_m_rdatachk,					"wi parity error m rdatachk"},
		{wi_parity_error_m_rrespchk,					"wi parity error m rrespchk"},
		{wi_parity_error_m_rlastchk,					"wi parity error m rlastchk"},
		{wo_parity_error_m_awreadychk,					"wo parity error m awreadychk"},
		{wo_parity_error_m_wreadychk,					"wo parity error m wreadychk"},
		{wo_parity_error_m_bvalidchk,					"wo parity error m bvalidchk"},
		{wo_parity_error_m_arreadychk,					"wo parity error m arreadychk"},
		{wo_parity_error_m_rvalidchk,					"wo parity error m rvalidchk"},
		{wo_parity_error_m_bidchk,					"wo parity error m bidchk"},
		{wo_parity_error_m_brespchk,					"wo parity error m brespchk"},
		{wo_parity_error_m_ridchk,					"wo parity error m ridchk"},
		{wo_parity_error_m_rdatachk,					"wo parity error m rdatachk"},
		{wo_parity_error_m_rrespchk,					"wo parity error m rrespchk"},
		{wo_parity_error_m_rlastchk,					"wo parity error m rlastchk"},
		/* 0x1c8c */
		{ro_cdma_axi_araddr_error_readychk,				"ro cdma axi araddr error readychk"},
		{ro_cdma_axi_araddr_error_validchk,				"ro cdma axi araddr error validchk"},
		{ro_cdma_axi_rdata_error_readychk,				"ro cdma axi rdata error readychk"},
		{ro_cdma_axi_rdata_error_validchk,				"ro cdma axi rdata error validchk"},
		{ISP_EVENT_ID_ECC,						"ISP_EVENT_ID_ECC"},
		{ISP_EVENT_ID_DS_LIB,						"ISP_EVENT_ID_DS_LIB"},
		{AID_SW_FAULT_RBC_CRC_UNAVAILABLE,				"AID_SW_FAULT_RBC_CRC_UNAVAILABLE"},
		{AID_SW_FAULT_RBC_CRC_MISMATCH, 				"AID_SW_FAULT_RBC_CRC_MISMATCH"},
		{AID_SW_FAULT_MOB_POST_FAILED,					"AID_SW_FAULT_MOB_POST_FAILED"},
		{AID_SW_FAULT_MOB_RUNTIME_FAILED,				"AID_SW_FAULT_MOB_RUNTIME_FAILED"},
		{AID_SW_FAULT_TLB_OUTPUT_CRC_MISMATCH,				"AID_SW_FAULT_TLB_OUTPUT_CRC_MISMATCH"},
		{AID_SW_FAULT_TLB_PIPELINE_CRC_MISMATCH,			"AID_SW_FAULT_TLB_PIPELINE_CRC_MISMATCH"},
		{AID_SW_FAULT_TLB_STATS_CRC_MISMATCH,				"AID_SW_FAULT_TLB_STATS_CRC_MISMATCH"},
		{AID_SW_FAULT_MCC_FRAME_QUEUE_EMPTY,				"AID_SW_FAULT_MCC_FRAME_QUEUE_EMPTY"},
		{AID_SW_FAULT_MCC_FRAME_QUEUE_OVERFLOW, 			"AID_SW_FAULT_MCC_FRAME_QUEUE_OVERFLOW"},
		{AID_SW_FAULT_MCC_INVALID_FRAME_CRC_SCHEDULED,			"AID_SW_FAULT_MCC_INVALID_FRAME_CRC_SCHEDULED"},
		{AID_SW_FAULT_CPC_FAIL_ON_CDMA_WRITE,				"AID_SW_FAULT_CPC_FAIL_ON_CDMA_WRITE"},
		{AID_SW_FAULT_FIT_IC_METERING_ACCESS_OUT_OF_RANGE,		"AID_SW_FAULT_FIT_IC_METERING_ACCESS_OUT_OF_RANGE"},
		{AID_SW_FAULT_FIT_IC_VCLK_ADDRESS_RANGE,			"AID_SW_FAULT_FIT_IC_VCLK_ADDRESS_RANGE"},
		{AID_SW_FAULT_FIT_IC_VCLK2_ADDRESS_RANGE,			"AID_SW_FAULT_FIT_IC_VCLK2_ADDRESS_RANGE"},
		{AID_SW_FAULT_FIT_IC_PCLK_ADDRESS_RANGE,			"AID_SW_FAULT_FIT_IC_PCLK_ADDRESS_RANGE"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_MANUAL_TRIGGER,			"AID_SW_FAULT_FIT_FRAME_CHECK_MANUAL_TRIGGER"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_VBLANK_ABOVE_LIMIT,		"AID_SW_FAULT_FIT_FRAME_CHECK_VBLANK_ABOVE_LIMIT"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_VBLANK_BELOW_LIMIT,		"AID_SW_FAULT_FIT_FRAME_CHECK_VBLANK_BELOW_LIMIT"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_HBLANK_ABOVE_LIMIT,		"AID_SW_FAULT_FIT_FRAME_CHECK_HBLANK_ABOVE_LIMIT"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_HBLANK_BELOW_LIMIT,		"AID_SW_FAULT_FIT_FRAME_CHECK_HBLANK_BELOW_LIMIT"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_HEIGHT_ABOVE_LIMIT,		"AID_SW_FAULT_FIT_FRAME_CHECK_HEIGHT_ABOVE_LIMIT"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_HEIGHT_BELOW_LIMIT,		"AID_SW_FAULT_FIT_FRAME_CHECK_HEIGHT_BELOW_LIMIT"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_WIDTH_ABOVE_LIMIT,		"AID_SW_FAULT_FIT_FRAME_CHECK_WIDTH_ABOVE_LIMIT"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_WIDTH_BELOW_LIMIT,		"AID_SW_FAULT_FIT_FRAME_CHECK_WIDTH_BELOW_LIMIT"},
		{AID_SW_FAULT_FIT_LINE_REPEAT_DETECTOR_ERROR,			"AID_SW_FAULT_FIT_LINE_REPEAT_DETECTOR_ERROR"},
		{AID_SW_FAULT_FIT_LINE_REPEAT_DETECTOR_WARNING, 		"AID_SW_FAULT_FIT_LINE_REPEAT_DETECTOR_WARNING"},
		{AID_SW_FAULT_FIT_CRC_CHECK_OUTPUT_MISMATCH,			"AID_SW_FAULT_FIT_CRC_CHECK_OUTPUT_MISMATCH"},
		{AID_SW_FAULT_FIT_FRAME_CHECK_FAULT_COLLECTOR,			"AID_SW_FAULT_FIT_FRAME_CHECK_FAULT_COLLECTOR"},
		{AID_SW_FAULT_FIT_MBIST_TEST_COLLISION, 			"AID_SW_FAULT_FIT_MBIST_TEST_COLLISION"},
		{AID_SW_FAULT_FIT_MBIST_CRC_MISMATCH,				"AID_SW_FAULT_FIT_MBIST_CRC_MISMATCH"},
		{AID_SW_FAULT_FIT_IRIDIX_INTERNAL_ERROR,			"AID_SW_FAULT_FIT_IRIDIX_INTERNAL_ERROR"},
		{AID_SW_FAULT_FIT_IRIDIX_PARAMETER_ERROR,			"AID_SW_FAULT_FIT_IRIDIX_PARAMETER_ERROR"},
		{AID_SW_FAULT_FIT_CA_CORRECTION_ADDRESS_ERROR,			"AID_SW_FAULT_FIT_CA_CORRECTION_ADDRESS_ERROR"},
		{AID_SW_FAULT_FIT_CA_CORRECTION_ADDRESS_RANGE_ERROR,		"AID_SW_FAULT_FIT_CA_CORRECTION_ADDRESS_RANGE_ERROR"},
		{AID_SW_FAULT_FIT_CONFIG_CHECKER_CONFIGURATION_FAULT,		"AID_SW_FAULT_FIT_CONFIG_CHECKER_CONFIGURATION_FAULT"},
		{AID_SW_FAULT_FIT_FRAME_REPEAT_ERROR,				"AID_SW_FAULT_FIT_FRAME_REPEAT_ERROR"},
		{AID_SW_FAULT_FIT_FRAME_REPEAT_WARNING, 			"AID_SW_FAULT_FIT_FRAME_REPEAT_WARNING"},
		{AID_SW_FAULT_FIT_INPUT_FORMATTER_PARAMETER_ERROR,		"AID_SW_FAULT_FIT_INPUT_FORMATTER_PARAMETER_ERROR"},
		{AID_SW_FAULT_FIT_STREAM_CROSSBAR_INVALID_CONFIG,		"AID_SW_FAULT_FIT_STREAM_CROSSBAR_INVALID_CONFIG"},
		{AID_SW_FAULT_FIT_MCBE_BUFFER_ACCESS_ERROR,			"AID_SW_FAULT_FIT_MCBE_BUFFER_ACCESS_ERROR"},
		{AID_SW_FAULT_FIT_MCBE_AXI_WRITER_FRAME_DROPPED,		"AID_SW_FAULT_FIT_MCBE_AXI_WRITER_FRAME_DROPPED"},
		{AID_SW_FAULT_FIT_MCBE_AXI_WRITER_USER_INTFC,			"AID_SW_FAULT_FIT_MCBE_AXI_WRITER_USER_INTFC"},
		{AID_SW_FAULT_FIT_MCBE_AXI_WRITER_WXACT_OSTAND, 		"AID_SW_FAULT_FIT_MCBE_AXI_WRITER_WXACT_OSTAND"},
		{AID_SW_FAULT_FIT_MCBE_AXI_WRITER_WMAXWAIT,			"AID_SW_FAULT_FIT_MCBE_AXI_WRITER_WMAXWAIT"},
		{AID_SW_FAULT_FIT_MCBE_SERIALIZER_UNSUPPORTED_FMT,		"AID_SW_FAULT_FIT_MCBE_SERIALIZER_UNSUPPORTED_FMT"},
		{AID_SW_FAULT_FIT_CDMA_AXI_OVERWRITE,				"AID_SW_FAULT_FIT_CDMA_AXI_OVERWRITE"},
		{AID_SW_FAULT_FIT_CDMA_AXI_OVERREAD,				"AID_SW_FAULT_FIT_CDMA_AXI_OVERREAD"},
		{AID_SW_FAULT_FIT_CDMA_AXI_WRITER_WXACT_OSTAND, 		"AID_SW_FAULT_FIT_CDMA_AXI_WRITER_WXACT_OSTAND"},
		{AID_SW_FAULT_FIT_CDMA_AXI_WRITER_WMAXWAIT,			"AID_SW_FAULT_FIT_CDMA_AXI_WRITER_WMAXWAIT"},
		{AID_SW_FAULT_FIT_CDMA_AXI_READER_RXNFR_OSTAND, 		"AID_SW_FAULT_FIT_CDMA_AXI_READER_RXNFR_OSTAND"},
		{AID_SW_FAULT_FIT_MCFE_BUFFER_ACCESS_ERROR,			"AID_SW_FAULT_FIT_MCFE_BUFFER_ACCESS_ERROR"},
		{AID_SW_FAULT_FIT_MCFE_SCHEDULER_SLOT_ERROR,			"AID_SW_FAULT_FIT_MCFE_SCHEDULER_SLOT_ERROR"},
		{AID_SW_FAULT_FIT_MCFE_SCHEDULER_PQ_INVALID_SLOT_MODE,		"AID_SW_FAULT_FIT_MCFE_SCHEDULER_PQ_INVALID_SLOT_MODE"},
		{AID_SW_FAULT_FIT_MCFE_SCHEDULER_READ_GEOMETRY_MISMATCH,	"AID_SW_FAULT_FIT_MCFE_SCHEDULER_READ_GEOMETRY_MISMATCH"},
		{AID_SW_FAULT_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN,		"AID_SW_FAULT_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN"},
		{AID_SW_FAULT_FIT_MCFE_DESERIALIZER_UNSUPPORTED_FMT,		"AID_SW_FAULT_FIT_MCFE_DESERIALIZER_UNSUPPORTED_FMT"},
		{AID_SW_FAULT_FIT_MCFE_AXI_READER_RXNFR_OSTAND, 		"AID_SW_FAULT_FIT_MCFE_AXI_READER_RXNFR_OSTAND"},
		{AID_SW_FAULT_FIT_MCFE_AXI_READER_ARMAXWAIT,			"AID_SW_FAULT_FIT_MCFE_AXI_READER_ARMAXWAIT"},
		{AID_SW_FAULT_FIT_MCFE_FB_MANAGER_POOL_OVERFLOW,		"AID_SW_FAULT_FIT_MCFE_FB_MANAGER_POOL_OVERFLOW"},
		{AID_SW_FAULT_FIT_MCFE_AXI_WRITER_FRAME_DROPPED,		"AID_SW_FAULT_FIT_MCFE_AXI_WRITER_FRAME_DROPPED"},
		{AID_SW_FAULT_FIT_MCFE_AXI_WRITER_WXACT_OSTAND, 		"AID_SW_FAULT_FIT_MCFE_AXI_WRITER_WXACT_OSTAND"},
		{AID_SW_FAULT_FIT_MCFE_AXI_WRITER_WMAXWAIT,			"AID_SW_FAULT_FIT_MCFE_AXI_WRITER_WMAXWAIT"},
		{AID_SW_FAULT_FIT_MCFE_SERIALIZER_OUTPUT_OVERFLOW,		"AID_SW_FAULT_FIT_MCFE_SERIALIZER_OUTPUT_OVERFLOW"},
		{AID_SW_FAULT_FIT_MCFE_SERIALIZER_UNSUPPORTED_FMT,		"AID_SW_FAULT_FIT_MCFE_SERIALIZER_UNSUPPORTED_FMT"},
		{AID_SW_FAULT_FIT_MCFE_DUAL_LINE_NOT_SUPPORTED, 		"AID_SW_FAULT_FIT_MCFE_DUAL_LINE_NOT_SUPPORTED"},
		{AID_SW_FAULT_FIT_RECOVERY_FLOW_FAILED, 			"AID_SW_FAULT_FIT_RECOVERY_FLOW_FAILED"},
		{AID_FAULT_MAX, 						"AID_FAULT_MAX"},
		{AID_MODSTATUS_STARTED, 					"AID_MODSTATUS_STARTED"},
		{AID_MODSTATUS_NOT_AVAILABLE,					"AID_MODSTATUS_NOT_AVAILABLE"},
		{AID_MODSTATUS_NOT_CONFIGURED,					"AID_MODSTATUS_NOT_CONFIGURED"},
		{AID_MODSTATUS_TEST_DONE,					"AID_MODSTATUS_TEST_DONE"},
		{AID_MODSTATUS_MAX,						"AID_MODSTATUS_MAX"}
	};

	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS],	## violation reason SYSSW_V_20.7_02
	return VALUE_TO_STR(fault_status_tbl, (int32_t)DIM(fault_status_tbl), (int32_t)status);
}

