/* This linker script generated from xt-genldscripts.tpp for LSP custom_lsp/q8-min-rt */
/* Linker Script for default link */
MEMORY
{
  dram0_0_seg :                       	org = 0x08000000, len = 0x40000
  dram1_0_seg :                       	org = 0x08040000, len = 0x40000
  iram0_0_seg :                       	org = 0x08080000, len = 0x1000
  iram0_1_seg :                       	org = 0x08081000, len = 0x1000
  iram0_2_seg :                       	org = 0x08082000, len = 0xE000
  ipcfnoncached_0_seg :               	org = 0xB5600000, len = 0xA00000
  sram0_seg :                         	org = 0xF0000000, len = 0x178
  sram1_seg :                         	org = 0xF0000178, len = 0x8
  sram2_seg :                         	org = 0xF0000180, len = 0x38
  sram3_seg :                         	org = 0xF00001B8, len = 0x8
  sram4_seg :                         	org = 0xF00001C0, len = 0x38
  sram5_seg :                         	org = 0xF00001F8, len = 0x8
  sram6_seg :                         	org = 0xF0000200, len = 0x38
  sram7_seg :                         	org = 0xF0000238, len = 0x8
  sram8_seg :                         	org = 0xF0000240, len = 0x38
  sram9_seg :                         	org = 0xF0000278, len = 0x8
  sram10_seg :                        	org = 0xF0000280, len = 0x38
  sram11_seg :                        	org = 0xF00002B8, len = 0x8
  sram12_seg :                        	org = 0xF00002C0, len = 0x38
  sram13_seg :                        	org = 0xF00002F8, len = 0x8
  sram14_seg :                        	org = 0xF0000300, len = 0x38
  sram15_seg :                        	org = 0xF0000338, len = 0x8
  sram16_seg :                        	org = 0xF0000340, len = 0x38
  sram17_seg :                        	org = 0xF0000378, len = 0x48
  sram18_seg :                        	org = 0xF00003C0, len = 0x40
  sram19_seg :                        	org = 0xF0000400, len = 0x3FDDC00
  noncached_0_seg :                   	org = 0xF3FDE000, len = 0x10000
  noncached_1_seg :                   	org = 0xF3FEE000, len = 0x2000
  noncached_2_seg :                   	org = 0xF3FF0000, len = 0x10000
}

PHDRS
{
  dram0_0_phdr PT_LOAD;
  dram0_0_bss_phdr PT_LOAD;
  dram1_0_phdr PT_LOAD;
  dram1_0_bss_phdr PT_LOAD;
  iram0_0_phdr PT_LOAD;
  iram0_1_phdr PT_LOAD;
  iram0_2_phdr PT_LOAD;
  ipcfnoncached_0_phdr PT_LOAD;
  sram0_phdr PT_LOAD;
  sram1_phdr PT_LOAD;
  sram2_phdr PT_LOAD;
  sram3_phdr PT_LOAD;
  sram4_phdr PT_LOAD;
  sram5_phdr PT_LOAD;
  sram6_phdr PT_LOAD;
  sram7_phdr PT_LOAD;
  sram8_phdr PT_LOAD;
  sram9_phdr PT_LOAD;
  sram10_phdr PT_LOAD;
  sram11_phdr PT_LOAD;
  sram12_phdr PT_LOAD;
  sram13_phdr PT_LOAD;
  sram14_phdr PT_LOAD;
  sram15_phdr PT_LOAD;
  sram16_phdr PT_LOAD;
  sram17_phdr PT_LOAD;
  sram18_phdr PT_LOAD;
  sram19_phdr PT_LOAD;
  sram19_bss_phdr PT_LOAD;
  noncached_0_phdr PT_LOAD;
  noncached_1_phdr PT_LOAD;
  noncached_2_phdr PT_LOAD;
}


/*  Default entry point:  */
ENTRY(_ResetVector)


/*  Memory boundary addresses:  */
_memmap_mem_dram0_start = 0x8000000;
_memmap_mem_dram0_end   = 0x8040000;
_memmap_mem_dram1_start = 0x8040000;
_memmap_mem_dram1_end   = 0x8080000;
_memmap_mem_iram0_start = 0x8080000;
_memmap_mem_iram0_end   = 0x8090000;
_memmap_mem_sram_start = 0xf0000000;
_memmap_mem_sram_end   = 0xf3fde000;
_memmap_mem_noncached_start = 0xf3fde000;
_memmap_mem_noncached_end   = 0xf4000000;
_memmap_mem_ipcfnoncached_start = 0xb5600000;
_memmap_mem_ipcfnoncached_end   = 0xb6000000;

/*  Memory segment boundary addresses:  */
_memmap_seg_dram0_0_start = 0x8000000;
_memmap_seg_dram0_0_max   = 0x8040000;
_memmap_seg_dram1_0_start = 0x8040000;
_memmap_seg_dram1_0_max   = 0x8080000;
_memmap_seg_iram0_0_start = 0x8080000;
_memmap_seg_iram0_0_max   = 0x8081000;
_memmap_seg_iram0_1_start = 0x8081000;
_memmap_seg_iram0_1_max   = 0x8082000;
_memmap_seg_iram0_2_start = 0x8082000;
_memmap_seg_iram0_2_max   = 0x8090000;
_memmap_seg_ipcfnoncached_0_start = 0xb5600000;
_memmap_seg_ipcfnoncached_0_max   = 0xb6000000;
_memmap_seg_sram0_start = 0xf0000000;
_memmap_seg_sram0_max   = 0xf0000178;
_memmap_seg_sram1_start = 0xf0000178;
_memmap_seg_sram1_max   = 0xf0000180;
_memmap_seg_sram2_start = 0xf0000180;
_memmap_seg_sram2_max   = 0xf00001b8;
_memmap_seg_sram3_start = 0xf00001b8;
_memmap_seg_sram3_max   = 0xf00001c0;
_memmap_seg_sram4_start = 0xf00001c0;
_memmap_seg_sram4_max   = 0xf00001f8;
_memmap_seg_sram5_start = 0xf00001f8;
_memmap_seg_sram5_max   = 0xf0000200;
_memmap_seg_sram6_start = 0xf0000200;
_memmap_seg_sram6_max   = 0xf0000238;
_memmap_seg_sram7_start = 0xf0000238;
_memmap_seg_sram7_max   = 0xf0000240;
_memmap_seg_sram8_start = 0xf0000240;
_memmap_seg_sram8_max   = 0xf0000278;
_memmap_seg_sram9_start = 0xf0000278;
_memmap_seg_sram9_max   = 0xf0000280;
_memmap_seg_sram10_start = 0xf0000280;
_memmap_seg_sram10_max   = 0xf00002b8;
_memmap_seg_sram11_start = 0xf00002b8;
_memmap_seg_sram11_max   = 0xf00002c0;
_memmap_seg_sram12_start = 0xf00002c0;
_memmap_seg_sram12_max   = 0xf00002f8;
_memmap_seg_sram13_start = 0xf00002f8;
_memmap_seg_sram13_max   = 0xf0000300;
_memmap_seg_sram14_start = 0xf0000300;
_memmap_seg_sram14_max   = 0xf0000338;
_memmap_seg_sram15_start = 0xf0000338;
_memmap_seg_sram15_max   = 0xf0000340;
_memmap_seg_sram16_start = 0xf0000340;
_memmap_seg_sram16_max   = 0xf0000378;
_memmap_seg_sram17_start = 0xf0000378;
_memmap_seg_sram17_max   = 0xf00003c0;
_memmap_seg_sram18_start = 0xf00003c0;
_memmap_seg_sram18_max   = 0xf0000400;
_memmap_seg_sram19_start = 0xf0000400;
_memmap_seg_sram19_max   = 0xf3fde000;
_memmap_seg_noncached_0_start = 0xf3fde000;
_memmap_seg_noncached_0_max   = 0xf3fee000;
_memmap_seg_noncached_1_start = 0xf3fee000;
_memmap_seg_noncached_1_max   = 0xf3ff0000;
_memmap_seg_noncached_2_start = 0xf3ff0000;
_memmap_seg_noncached_2_max   = 0xf4000000;

_rom_store_table = 0;
PROVIDE(_memmap_reset_vector = 0x8080000);
PROVIDE(_memmap_vecbase_reset = 0x8081000);
/* Various memory-map dependent cache attribute settings: */
_memmap_cacheattr_wb_base = 0x40400004;
_memmap_cacheattr_wt_base = 0x40400004;
_memmap_cacheattr_bp_base = 0x40400004;
_memmap_cacheattr_unused_mask = 0x0F0FFFF0;
_memmap_cacheattr_wb_trapnull = 0x44444444;
_memmap_cacheattr_wba_trapnull = 0x44444444;
_memmap_cacheattr_wbna_trapnull = 0x44444444;
_memmap_cacheattr_wt_trapnull = 0x44444444;
_memmap_cacheattr_bp_trapnull = 0x44444444;
_memmap_cacheattr_wb_strict = 0x40400004;
_memmap_cacheattr_wt_strict = 0x40400004;
_memmap_cacheattr_bp_strict = 0x40400004;
_memmap_cacheattr_wb_allvalid = 0x44444444;
_memmap_cacheattr_wt_allvalid = 0x44444444;
_memmap_cacheattr_bp_allvalid = 0x44444444;
_memmap_region_map = 0x000000A1;
PROVIDE(_memmap_cacheattr_reset = _memmap_cacheattr_wb_trapnull);

SECTIONS
{

  .dram0.rodata : ALIGN(4)
  {
    _dram0_rodata_start = ABSOLUTE(.);
    *(.dram0.rodata)
    . = ALIGN (4);
    _dram0_rodata_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .dram0.data : ALIGN(4)
  {
    _dram0_data_start = ABSOLUTE(.);
    *(.dram0.data)
    . = ALIGN (4);
    _dram0_data_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .resource_table : ALIGN(4)
  {
    _resource_table_start = ABSOLUTE(.);
    *(.resource_table)
    . = ALIGN (4);
    _resource_table_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .stl.data : ALIGN(4)
  {
    _stl_data_start = ABSOLUTE(.);
    *(.stl.data)
    . = ALIGN (4);
    _stl_data_end = ABSOLUTE(.);
  } >dram0_0_seg :dram0_0_phdr

  .dram0.bss (NOLOAD) : ALIGN(8)
  {
    . = ALIGN (8);
    _dram0_bss_start = ABSOLUTE(.);
    *(.dram0.bss)
    . = ALIGN (8);
    _dram0_bss_end = ABSOLUTE(.);
    _memmap_seg_dram0_0_end = ALIGN(0x8);
  } >dram0_0_seg :dram0_0_bss_phdr

  _memmap_mem_dram0_max = ABSOLUTE(.);

  .dram1.rodata : ALIGN(4)
  {
    _dram1_rodata_start = ABSOLUTE(.);
    *(.dram1.rodata)
    . = ALIGN (4);
    _dram1_rodata_end = ABSOLUTE(.);
  } >dram1_0_seg :dram1_0_phdr

  .dram1.data : ALIGN(4)
  {
    _dram1_data_start = ABSOLUTE(.);
    *(.dram1.data)
    . = ALIGN (4);
    _dram1_data_end = ABSOLUTE(.);
  } >dram1_0_seg :dram1_0_phdr

  .dram1.bss (NOLOAD) : ALIGN(8)
  {
    . = ALIGN (8);
    _dram1_bss_start = ABSOLUTE(.);
    *(.dram1.bss)
    . = ALIGN (8);
    _dram1_bss_end = ABSOLUTE(.);
    _memmap_seg_dram1_0_end = ALIGN(0x8);
  } >dram1_0_seg :dram1_0_bss_phdr

  _isb_default = 0x807f810;
  _memmap_mem_dram1_max = ABSOLUTE(.);

  .ResetVector.text : ALIGN(4)
  {
    _ResetVector_text_start = ABSOLUTE(.);
    KEEP (*(.ResetVector.text))
    . = ALIGN (4);
    _ResetVector_text_end = ABSOLUTE(.);
  } >iram0_0_seg :iram0_0_phdr

  .ResetHandler.text : ALIGN(4)
  {
    _ResetHandler_text_start = ABSOLUTE(.);
    *(.ResetHandler.literal .ResetHandler.text)
    . = ALIGN (4);
    _ResetHandler_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_0_end = ALIGN(0x8);
  } >iram0_0_seg :iram0_0_phdr


  .DispatchVector.text : ALIGN(4)
  {
    _DispatchVector_text_start = ABSOLUTE(.);
    KEEP (*(.DispatchVector.text))
    . = ALIGN (4);
    _DispatchVector_text_end = ABSOLUTE(.);
  } >iram0_1_seg :iram0_1_phdr

  .DispatchHandler.text : ALIGN(4)
  {
    _DispatchHandler_text_start = ABSOLUTE(.);
    *(.DispatchHandler.literal .DispatchHandler.text)
    . = ALIGN (4);
    _DispatchHandler_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_1_end = ALIGN(0x8);
  } >iram0_1_seg :iram0_1_phdr


  .iram0.text : ALIGN(4)
  {
    _iram0_text_start = ABSOLUTE(.);
    *(.iram0.literal .iram.literal .iram.text.literal .iram0.text .iram.text)
    . = ALIGN (4);
    _iram0_text_end = ABSOLUTE(.);
  } >iram0_2_seg :iram0_2_phdr

  .stl.iram0.text : ALIGN(4)
  {
    _stl_iram0_text_start = ABSOLUTE(.);
    *(.stl.iram0.literal .stl.iram0.text)
    . = ALIGN (4);
    _stl_iram0_text_end = ABSOLUTE(.);
  } >iram0_2_seg :iram0_2_phdr

  .stl.noncached.text : ALIGN(4)
  {
    _stl_noncached_text_start = ABSOLUTE(.);
    *(.stl.noncached.literal .stl.noncached.text)
    . = ALIGN (4);
    _stl_noncached_text_end = ABSOLUTE(.);
    _memmap_seg_iram0_2_end = ALIGN(0x8);
  } >iram0_2_seg :iram0_2_phdr

  _memmap_mem_iram0_max = ABSOLUTE(.);

  .ipcfhalmem : ALIGN(4)
  {
    _ipcfhalmem_start = ABSOLUTE(.);
    *(.ipcfhalmem)
    . = ALIGN (4);
    _ipcfhalmem_end = ABSOLUTE(.);
    _memmap_seg_ipcfnoncached_0_end = ALIGN(0x8);
  } >ipcfnoncached_0_seg :ipcfnoncached_0_phdr

  _memmap_mem_ipcfnoncached_max = ABSOLUTE(.);

  .WindowVectors.text : ALIGN(4)
  {
    _WindowVectors_text_start = ABSOLUTE(.);
    KEEP (*(.WindowVectors.text))
    . = ALIGN (4);
    _WindowVectors_text_end = ABSOLUTE(.);
    _memmap_seg_sram0_end = ALIGN(0x8);
  } >sram0_seg :sram0_phdr


  .Level2InterruptVector.literal : ALIGN(4)
  {
    _Level2InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level2InterruptVector.literal)
    . = ALIGN (4);
    _Level2InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram1_end = ALIGN(0x8);
  } >sram1_seg :sram1_phdr


  .Level2InterruptVector.text : ALIGN(4)
  {
    _Level2InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level2InterruptVector.text))
    . = ALIGN (4);
    _Level2InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram2_end = ALIGN(0x8);
  } >sram2_seg :sram2_phdr


  .Level3InterruptVector.literal : ALIGN(4)
  {
    _Level3InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level3InterruptVector.literal)
    . = ALIGN (4);
    _Level3InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram3_end = ALIGN(0x8);
  } >sram3_seg :sram3_phdr


  .Level3InterruptVector.text : ALIGN(4)
  {
    _Level3InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level3InterruptVector.text))
    . = ALIGN (4);
    _Level3InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram4_end = ALIGN(0x8);
  } >sram4_seg :sram4_phdr


  .Level4InterruptVector.literal : ALIGN(4)
  {
    _Level4InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level4InterruptVector.literal)
    . = ALIGN (4);
    _Level4InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram5_end = ALIGN(0x8);
  } >sram5_seg :sram5_phdr


  .Level4InterruptVector.text : ALIGN(4)
  {
    _Level4InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level4InterruptVector.text))
    . = ALIGN (4);
    _Level4InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram6_end = ALIGN(0x8);
  } >sram6_seg :sram6_phdr


  .Level5InterruptVector.literal : ALIGN(4)
  {
    _Level5InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level5InterruptVector.literal)
    . = ALIGN (4);
    _Level5InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram7_end = ALIGN(0x8);
  } >sram7_seg :sram7_phdr


  .Level5InterruptVector.text : ALIGN(4)
  {
    _Level5InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level5InterruptVector.text))
    . = ALIGN (4);
    _Level5InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram8_end = ALIGN(0x8);
  } >sram8_seg :sram8_phdr


  .DebugExceptionVector.literal : ALIGN(4)
  {
    _DebugExceptionVector_literal_start = ABSOLUTE(.);
    *(.DebugExceptionVector.literal)
    . = ALIGN (4);
    _DebugExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram9_end = ALIGN(0x8);
  } >sram9_seg :sram9_phdr


  .DebugExceptionVector.text : ALIGN(4)
  {
    _DebugExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.DebugExceptionVector.text))
    . = ALIGN (4);
    _DebugExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram10_end = ALIGN(0x8);
  } >sram10_seg :sram10_phdr


  .NMIExceptionVector.literal : ALIGN(4)
  {
    _NMIExceptionVector_literal_start = ABSOLUTE(.);
    *(.NMIExceptionVector.literal)
    . = ALIGN (4);
    _NMIExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram11_end = ALIGN(0x8);
  } >sram11_seg :sram11_phdr


  .NMIExceptionVector.text : ALIGN(4)
  {
    _NMIExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.NMIExceptionVector.text))
    . = ALIGN (4);
    _NMIExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram12_end = ALIGN(0x8);
  } >sram12_seg :sram12_phdr


  .KernelExceptionVector.literal : ALIGN(4)
  {
    _KernelExceptionVector_literal_start = ABSOLUTE(.);
    *(.KernelExceptionVector.literal)
    . = ALIGN (4);
    _KernelExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram13_end = ALIGN(0x8);
  } >sram13_seg :sram13_phdr


  .KernelExceptionVector.text : ALIGN(4)
  {
    _KernelExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.KernelExceptionVector.text))
    . = ALIGN (4);
    _KernelExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram14_end = ALIGN(0x8);
  } >sram14_seg :sram14_phdr


  .UserExceptionVector.literal : ALIGN(4)
  {
    _UserExceptionVector_literal_start = ABSOLUTE(.);
    *(.UserExceptionVector.literal)
    . = ALIGN (4);
    _UserExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram15_end = ALIGN(0x8);
  } >sram15_seg :sram15_phdr


  .UserExceptionVector.text : ALIGN(4)
  {
    _UserExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.UserExceptionVector.text))
    . = ALIGN (4);
    _UserExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram16_end = ALIGN(0x8);
  } >sram16_seg :sram16_phdr


  .DoubleExceptionVector.literal : ALIGN(4)
  {
    _DoubleExceptionVector_literal_start = ABSOLUTE(.);
    *(.DoubleExceptionVector.literal)
    . = ALIGN (4);
    _DoubleExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram17_end = ALIGN(0x8);
  } >sram17_seg :sram17_phdr


  .DoubleExceptionVector.text : ALIGN(4)
  {
    _DoubleExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.DoubleExceptionVector.text))
    . = ALIGN (4);
    _DoubleExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram18_end = ALIGN(0x8);
  } >sram18_seg :sram18_phdr


  .stl.text : ALIGN(4)
  {
    _stl_text_start = ABSOLUTE(.);
    *(.stl.literal .stl.text)
    . = ALIGN (4);
    _stl_text_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .sram.rodata : ALIGN(4)
  {
    _sram_rodata_start = ABSOLUTE(.);
    *(.sram.rodata)
    . = ALIGN (4);
    _sram_rodata_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .clib.rodata : ALIGN(4)
  {
    _clib_rodata_start = ABSOLUTE(.);
    *(.clib.rodata)
    . = ALIGN (4);
    _clib_rodata_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .rtos.rodata : ALIGN(4)
  {
    _rtos_rodata_start = ABSOLUTE(.);
    *(.rtos.rodata)
    . = ALIGN (4);
    _rtos_rodata_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .rodata : ALIGN(4)
  {
    _rodata_start = ABSOLUTE(.);
    *(.rodata)
    *(SORT(.rodata.sort.*))
    KEEP (*(SORT(.rodata.keepsort.*) .rodata.keep.*))
    *(.rodata.*)
    *(.gnu.linkonce.r.*)
    *(.rodata1)
    __XT_EXCEPTION_TABLE__ = ABSOLUTE(.);
    KEEP (*(.xt_except_table))
    KEEP (*(.gcc_except_table))
    *(.gnu.linkonce.e.*)
    *(.gnu.version_r)
    PROVIDE (__eh_frame_start = .);
    KEEP (*(.eh_frame))
    PROVIDE (__eh_frame_end = .);
    /*  C++ constructor and destructor tables, properly ordered:  */
    KEEP (*crtbegin.o(.ctors))
    KEEP (*(EXCLUDE_FILE (*crtend.o) .ctors))
    KEEP (*(SORT(.ctors.*)))
    KEEP (*(.ctors))
    KEEP (*crtbegin.o(.dtors))
    KEEP (*(EXCLUDE_FILE (*crtend.o) .dtors))
    KEEP (*(SORT(.dtors.*)))
    KEEP (*(.dtors))
    /*  C++ exception handlers table:  */
    __XT_EXCEPTION_DESCS__ = ABSOLUTE(.);
    *(.xt_except_desc)
    *(.gnu.linkonce.h.*)
    __XT_EXCEPTION_DESCS_END__ = ABSOLUTE(.);
    *(.xt_except_desc_end)
    *(.dynamic)
    *(.gnu.version_d)
    . = ALIGN(4);		/* this table MUST be 4-byte aligned */
    _bss_table_start = ABSOLUTE(.);
    LONG(_dram0_bss_start)
    LONG(_dram0_bss_end)
    LONG(_dram1_bss_start)
    LONG(_dram1_bss_end)
    LONG(_bss_start)
    LONG(_bss_end)
    _bss_table_end = ABSOLUTE(.);
    . = ALIGN (4);
    _rodata_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .sram.text : ALIGN(4)
  {
    _sram_text_start = ABSOLUTE(.);
    *(.sram.literal .sram.text)
    . = ALIGN (4);
    _sram_text_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .text : ALIGN(4)
  {
    _stext = .;
    _text_start = ABSOLUTE(.);
    *(.entry.text)
    *(.init.literal)
    KEEP(*(.init))
    *(.literal.sort.* SORT(.text.sort.*))
    KEEP (*(.literal.keepsort.* SORT(.text.keepsort.*) .literal.keep.* .text.keep.* .literal.*personality* .text.*personality*))
    *(.literal .text .literal.* .text.* .stub .gnu.warning .gnu.linkonce.literal.* .gnu.linkonce.t.*.literal .gnu.linkonce.t.*)
    *(.fini.literal)
    KEEP(*(.fini))
    *(.gnu.version)
    . = ALIGN (4);
    _text_end = ABSOLUTE(.);
    _etext = .;
  } >sram19_seg :sram19_phdr

  .clib.text : ALIGN(4)
  {
    _clib_text_start = ABSOLUTE(.);
    *(.clib.literal .clib.text)
    . = ALIGN (4);
    _clib_text_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .rtos.text : ALIGN(4)
  {
    _rtos_text_start = ABSOLUTE(.);
    *(.rtos.literal .rtos.text)
    . = ALIGN (4);
    _rtos_text_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .clib.data : ALIGN(4)
  {
    _clib_data_start = ABSOLUTE(.);
    *(.clib.data)
    . = ALIGN (4);
    _clib_data_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .clib.percpu.data : ALIGN(4)
  {
    _clib_percpu_data_start = ABSOLUTE(.);
    *(.clib.percpu.data)
    . = ALIGN (4);
    _clib_percpu_data_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .rtos.percpu.data : ALIGN(4)
  {
    _rtos_percpu_data_start = ABSOLUTE(.);
    *(.rtos.percpu.data)
    . = ALIGN (4);
    _rtos_percpu_data_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .rtos.data : ALIGN(4)
  {
    _rtos_data_start = ABSOLUTE(.);
    *(.rtos.data)
    . = ALIGN (4);
    _rtos_data_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .sram.data : ALIGN(4)
  {
    _sram_data_start = ABSOLUTE(.);
    *(.sram.data)
    . = ALIGN (4);
    _sram_data_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .data : ALIGN(4)
  {
    _data_start = ABSOLUTE(.);
    *(.data)
    *(SORT(.data.sort.*))
    KEEP (*(SORT(.data.keepsort.*) .data.keep.*))
    *(.data.*)
    *(.gnu.linkonce.d.*)
    KEEP(*(.gnu.linkonce.d.*personality*))
    *(.data1)
    *(.sdata)
    *(.sdata.*)
    *(.gnu.linkonce.s.*)
    *(.sdata2)
    *(.sdata2.*)
    *(.gnu.linkonce.s2.*)
    KEEP(*(.jcr))
    *(__llvm_prf_cnts)
    *(__llvm_prf_data)
    *(__llvm_prf_vnds)
    . = ALIGN (4);
    _data_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  __llvm_prf_names : ALIGN(4)
  {
    __llvm_prf_names_start = ABSOLUTE(.);
    *(__llvm_prf_names)
    . = ALIGN (4);
    __llvm_prf_names_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .note.gnu.build-id : ALIGN(4)
  {
    _note_gnu_build-id_start = ABSOLUTE(.);
    *(.note.gnu.build-id)
    . = ALIGN (4);
    _note_gnu_build-id_end = ABSOLUTE(.);
  } >sram19_seg :sram19_phdr

  .bss (NOLOAD) : ALIGN(8)
  {
    . = ALIGN (8);
    _bss_start = ABSOLUTE(.);
    *(.dynsbss)
    *(.sbss)
    *(.sbss.*)
    *(.gnu.linkonce.sb.*)
    *(.scommon)
    *(.sbss2)
    *(.sbss2.*)
    *(.gnu.linkonce.sb2.*)
    *(.dynbss)
    *(.bss)
    *(SORT(.bss.sort.*))
    KEEP (*(SORT(.bss.keepsort.*) .bss.keep.*))
    *(.bss.*)
    *(.gnu.linkonce.b.*)
    *(COMMON)
    *(.clib.bss)
    *(.clib.percpu.bss)
    *(.rtos.percpu.bss)
    *(.rtos.bss)
    *(.sram.bss)
    . = ALIGN (8);
    _bss_end = ABSOLUTE(.);
    _end = ALIGN(0x8);
    PROVIDE(end = ALIGN(0x8));
    _stack_sentry = ALIGN(0x8);
    _memmap_seg_sram19_end = ALIGN(0x8);
  } >sram19_seg :sram19_bss_phdr

  PROVIDE(__stack = 0xf3fde000);
  _heap_sentry = 0xf3fde000;
  _memmap_mem_sram_max = ABSOLUTE(.);

  .ipcmem : ALIGN(4)
  {
    _ipcmem_start = ABSOLUTE(.);
    *(.ipcmem)
    . = ALIGN (4);
    _ipcmem_end = ABSOLUTE(.);
    _memmap_seg_noncached_0_end = ALIGN(0x8);
  } >noncached_0_seg :noncached_0_phdr


  .logbuffer : ALIGN(4)
  {
    _logbuffer_start = ABSOLUTE(.);
    *(.logbuffer)
    . = ALIGN (4);
    _logbuffer_end = ABSOLUTE(.);
    _memmap_seg_noncached_1_end = ALIGN(0x8);
  } >noncached_1_seg :noncached_1_phdr


  .noncached.rodata : ALIGN(4)
  {
    _noncached_rodata_start = ABSOLUTE(.);
    *(.noncached.rodata)
    . = ALIGN (4);
    _noncached_rodata_end = ABSOLUTE(.);
  } >noncached_2_seg :noncached_2_phdr

  .noncached.text : ALIGN(4)
  {
    _noncached_text_start = ABSOLUTE(.);
    *(.noncached.literal .noncached.text)
    . = ALIGN (4);
    _noncached_text_end = ABSOLUTE(.);
  } >noncached_2_seg :noncached_2_phdr

  .noncached.data : ALIGN(4)
  {
    _noncached_data_start = ABSOLUTE(.);
    *(.noncached.data)
    . = ALIGN (4);
    _noncached_data_end = ABSOLUTE(.);
  } >noncached_2_seg :noncached_2_phdr

  .stl.noncached.data : ALIGN(4)
  {
    _stl_noncached_data_start = ABSOLUTE(.);
    *(.stl.noncached.data)
    . = ALIGN (4);
    _stl_noncached_data_end = ABSOLUTE(.);
    _memmap_seg_noncached_2_end = ALIGN(0x8);
  } >noncached_2_seg :noncached_2_phdr


  _memmap_mem_noncached_max = ABSOLUTE(.);

  .debug  0 :  { *(.debug) }
  .line  0 :  { *(.line) }
  .debug_srcinfo  0 :  { *(.debug_srcinfo) }
  .debug_sfnames  0 :  { *(.debug_sfnames) }
  .debug_aranges  0 :  { *(.debug_aranges) }
  .debug_ranges   0 :  { *(.debug_ranges) }
  .debug_pubnames  0 :  { *(.debug_pubnames) }
  .debug_info  0 :  { *(.debug_info) }
  .debug_abbrev  0 :  { *(.debug_abbrev) }
  .debug_line  0 :  { *(.debug_line) }
  .debug_frame  0 :  { *(.debug_frame) }
  .debug_str  0 :  { *(.debug_str) }
  .debug_loc  0 :  { *(.debug_loc) }
  .debug_macinfo  0 :  { *(.debug_macinfo) }
  .debug_weaknames  0 :  { *(.debug_weaknames) }
  .debug_funcnames  0 :  { *(.debug_funcnames) }
  .debug_typenames  0 :  { *(.debug_typenames) }
  .debug_varnames  0 :  { *(.debug_varnames) }
  .debug.xt.map 0 :  { *(.debug.xt.map) }
  .xt.insn 0 :
  {
    KEEP (*(.xt.insn))
    KEEP (*(.gnu.linkonce.x.*))
  }
  .xt.prop 0 :
  {
    *(.xt.prop)
    *(.xt.prop.*)
    *(.gnu.linkonce.prop.*)
  }
  .xt.lit 0 :
  {
    *(.xt.lit)
    *(.xt.lit.*)
    *(.gnu.linkonce.p.*)
  }
  .xtensa.info 0 :
  {
    *(.xtensa.info)
  }
  .debug.xt.callgraph 0 :
  {
    KEEP (*(.debug.xt.callgraph .debug.xt.callgraph.* .gnu.linkonce.xt.callgraph.*))
  }
  .comment 0 :
  {
    KEEP(*(.comment))
  }
  .note.GNU-stack 0 :
  {
    *(.note.GNU-stack)
  }
}

