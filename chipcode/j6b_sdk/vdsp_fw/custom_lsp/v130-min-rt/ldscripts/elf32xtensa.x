/* This linker script generated from xt-genldscripts.tpp for LSP v130-min-rt */
/* Linker Script for default link */
MEMORY
{
  dram0_0_seg :                       	org = 0x23000000, len = 0x80000
  dram1_0_seg :                       	org = 0x23080000, len = 0x80000
  sram0_seg :                         	org = 0xB2400000, len = 0x300
  sram1_seg :                         	org = 0xB2400300, len = 0x30
  sram2_seg :                         	org = 0xB2400330, len = 0xCD0
  sram3_seg :                         	org = 0xB2401000, len = 0x178
  sram4_seg :                         	org = 0xB2401178, len = 0x8
  sram5_seg :                         	org = 0xB2401180, len = 0x38
  sram6_seg :                         	org = 0xB24011B8, len = 0x8
  sram7_seg :                         	org = 0xB24011C0, len = 0x38
  sram8_seg :                         	org = 0xB24011F8, len = 0x8
  sram9_seg :                         	org = 0xB2401200, len = 0x38
  sram10_seg :                        	org = 0xB2401238, len = 0x8
  sram11_seg :                        	org = 0xB2401240, len = 0x38
  sram12_seg :                        	org = 0xB2401278, len = 0x8
  sram13_seg :                        	org = 0xB2401280, len = 0x38
  sram14_seg :                        	org = 0xB24012B8, len = 0x8
  sram15_seg :                        	org = 0xB24012C0, len = 0x38
  sram16_seg :                        	org = 0xB24012F8, len = 0x8
  sram17_seg :                        	org = 0xB2401300, len = 0x38
  sram18_seg :                        	org = 0xB2401338, len = 0x8
  sram19_seg :                        	org = 0xB2401340, len = 0x38
  sram20_seg :                        	org = 0xB2401378, len = 0x48
  sram21_seg :                        	org = 0xB24013C0, len = 0x40
  sram22_seg :                        	org = 0xB2401400, len = 0x200
  sram23_seg :                        	org = 0xB2401600, len = 0x1BDCA00
  noncached_0_seg :                   	org = 0xB3FDE000, len = 0x10000
  noncached_1_seg :                   	org = 0xB3FEE000, len = 0x2000
  noncached_2_seg :                   	org = 0xB3FF0000, len = 0x10000
  ipcfnoncached_0_seg :               	org = 0xB4000000, len = 0x100000
  ipcfcached_0_seg :                  	org = 0xB4100000, len = 0x300000
}

PHDRS
{
  dram0_0_phdr PT_LOAD;
  dram0_0_bss_phdr PT_LOAD;
  dram1_0_phdr PT_LOAD;
  dram1_0_bss_phdr PT_LOAD;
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
  sram20_phdr PT_LOAD;
  sram21_phdr PT_LOAD;
  sram22_phdr PT_LOAD;
  sram23_phdr PT_LOAD;
  sram23_bss_phdr PT_LOAD;
  noncached_0_phdr PT_LOAD;
  noncached_1_phdr PT_LOAD;
  noncached_2_phdr PT_LOAD;
  ipcfnoncached_0_phdr PT_LOAD;
  ipcfcached_0_phdr PT_LOAD;
}


/*  Default entry point:  */
ENTRY(_ResetVector)


/*  Memory boundary addresses:  */
_memmap_mem_sysram0_start = 0x0;
_memmap_mem_sysram0_end   = 0x23000000;
_memmap_mem_dram0_start = 0x23000000;
_memmap_mem_dram0_end   = 0x23080000;
_memmap_mem_dram1_start = 0x23080000;
_memmap_mem_dram1_end   = 0x23100000;
_memmap_mem_sysram1_start = 0x23100000;
_memmap_mem_sysram1_end   = 0xb2400000;
_memmap_mem_sram_start = 0xb2400000;
_memmap_mem_sram_end   = 0xb3fde000;
_memmap_mem_noncached_v130_start = 0xb3fde000;
_memmap_mem_noncached_v130_end   = 0xb4000000;
_memmap_mem_ipcfnoncached_start = 0xb4000000;
_memmap_mem_ipcfnoncached_end   = 0xb4100000;
_memmap_mem_ipcfcached_start = 0xb4100000;
_memmap_mem_ipcfcached_end   = 0xb4400000;
_memmap_mem_sysram2_start = 0xb4400000;
_memmap_mem_sysram2_end   = 0xffffffff;

/*  Memory segment boundary addresses:  */
_memmap_seg_dram0_0_start = 0x23000000;
_memmap_seg_dram0_0_max   = 0x23080000;
_memmap_seg_dram1_0_start = 0x23080000;
_memmap_seg_dram1_0_max   = 0x23100000;
_memmap_seg_sram0_start = 0xb2400000;
_memmap_seg_sram0_max   = 0xb2400300;
_memmap_seg_sram1_start = 0xb2400300;
_memmap_seg_sram1_max   = 0xb2400330;
_memmap_seg_sram2_start = 0xb2400330;
_memmap_seg_sram2_max   = 0xb2401000;
_memmap_seg_sram3_start = 0xb2401000;
_memmap_seg_sram3_max   = 0xb2401178;
_memmap_seg_sram4_start = 0xb2401178;
_memmap_seg_sram4_max   = 0xb2401180;
_memmap_seg_sram5_start = 0xb2401180;
_memmap_seg_sram5_max   = 0xb24011b8;
_memmap_seg_sram6_start = 0xb24011b8;
_memmap_seg_sram6_max   = 0xb24011c0;
_memmap_seg_sram7_start = 0xb24011c0;
_memmap_seg_sram7_max   = 0xb24011f8;
_memmap_seg_sram8_start = 0xb24011f8;
_memmap_seg_sram8_max   = 0xb2401200;
_memmap_seg_sram9_start = 0xb2401200;
_memmap_seg_sram9_max   = 0xb2401238;
_memmap_seg_sram10_start = 0xb2401238;
_memmap_seg_sram10_max   = 0xb2401240;
_memmap_seg_sram11_start = 0xb2401240;
_memmap_seg_sram11_max   = 0xb2401278;
_memmap_seg_sram12_start = 0xb2401278;
_memmap_seg_sram12_max   = 0xb2401280;
_memmap_seg_sram13_start = 0xb2401280;
_memmap_seg_sram13_max   = 0xb24012b8;
_memmap_seg_sram14_start = 0xb24012b8;
_memmap_seg_sram14_max   = 0xb24012c0;
_memmap_seg_sram15_start = 0xb24012c0;
_memmap_seg_sram15_max   = 0xb24012f8;
_memmap_seg_sram16_start = 0xb24012f8;
_memmap_seg_sram16_max   = 0xb2401300;
_memmap_seg_sram17_start = 0xb2401300;
_memmap_seg_sram17_max   = 0xb2401338;
_memmap_seg_sram18_start = 0xb2401338;
_memmap_seg_sram18_max   = 0xb2401340;
_memmap_seg_sram19_start = 0xb2401340;
_memmap_seg_sram19_max   = 0xb2401378;
_memmap_seg_sram20_start = 0xb2401378;
_memmap_seg_sram20_max   = 0xb24013c0;
_memmap_seg_sram21_start = 0xb24013c0;
_memmap_seg_sram21_max   = 0xb2401400;
_memmap_seg_sram22_start = 0xb2401400;
_memmap_seg_sram22_max   = 0xb2401600;
_memmap_seg_sram23_start = 0xb2401600;
_memmap_seg_sram23_max   = 0xb3fde000;
_memmap_seg_noncached_0_start = 0xb3fde000;
_memmap_seg_noncached_0_max   = 0xb3fee000;
_memmap_seg_noncached_1_start = 0xb3fee000;
_memmap_seg_noncached_1_max   = 0xb3ff0000;
_memmap_seg_noncached_2_start = 0xb3ff0000;
_memmap_seg_noncached_2_max   = 0xb4000000;
_memmap_seg_ipcfnoncached_0_start = 0xb4000000;
_memmap_seg_ipcfnoncached_0_max   = 0xb4100000;
_memmap_seg_ipcfcached_0_start = 0xb4100000;
_memmap_seg_ipcfcached_0_max   = 0xb4400000;

_rom_store_table = 0;
PROVIDE(_memmap_reset_vector = 0xb2400000);
PROVIDE(_memmap_vecbase_reset = 0xb2401000);
/* Various memory-map dependent cache attribute settings: */
_memmap_cacheattr_wb_base = 0x11411111;
_memmap_cacheattr_wt_base = 0x33433333;
_memmap_cacheattr_bp_base = 0x44444444;
_memmap_cacheattr_unused_mask = 0x00000000;
_memmap_cacheattr_wb_trapnull = 0x11411111;
_memmap_cacheattr_wba_trapnull = 0x11411111;
_memmap_cacheattr_wbna_trapnull = 0x22422222;
_memmap_cacheattr_wt_trapnull = 0x33433333;
_memmap_cacheattr_bp_trapnull = 0x44444444;
_memmap_cacheattr_wb_strict = 0x11411111;
_memmap_cacheattr_wt_strict = 0x33433333;
_memmap_cacheattr_bp_strict = 0x44444444;
_memmap_cacheattr_wb_allvalid = 0x11411111;
_memmap_cacheattr_wt_allvalid = 0x33433333;
_memmap_cacheattr_bp_allvalid = 0x44444444;
_memmap_region_map = 0x000000FF;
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

  _memmap_mem_dram1_max = ABSOLUTE(.);

  .ResetVector.text : ALIGN(4)
  {
    _ResetVector_text_start = ABSOLUTE(.);
    KEEP (*(.ResetVector.text))
    . = ALIGN (4);
    _ResetVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram0_end = ALIGN(0x8);
  } >sram0_seg :sram0_phdr


  .MemoryExceptionVector.literal : ALIGN(4)
  {
    _MemoryExceptionVector_literal_start = ABSOLUTE(.);
    *(.MemoryExceptionVector.literal)
    . = ALIGN (4);
    _MemoryExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram1_end = ALIGN(0x8);
  } >sram1_seg :sram1_phdr


  .MemoryExceptionVector.text : ALIGN(4)
  {
    _MemoryExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.MemoryExceptionVector.text))
    . = ALIGN (4);
    _MemoryExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram2_end = ALIGN(0x8);
  } >sram2_seg :sram2_phdr


  .WindowVectors.text : ALIGN(4)
  {
    _WindowVectors_text_start = ABSOLUTE(.);
    KEEP (*(.WindowVectors.text))
    . = ALIGN (4);
    _WindowVectors_text_end = ABSOLUTE(.);
    _memmap_seg_sram3_end = ALIGN(0x8);
  } >sram3_seg :sram3_phdr


  .Level2InterruptVector.literal : ALIGN(4)
  {
    _Level2InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level2InterruptVector.literal)
    . = ALIGN (4);
    _Level2InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram4_end = ALIGN(0x8);
  } >sram4_seg :sram4_phdr


  .Level2InterruptVector.text : ALIGN(4)
  {
    _Level2InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level2InterruptVector.text))
    . = ALIGN (4);
    _Level2InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram5_end = ALIGN(0x8);
  } >sram5_seg :sram5_phdr


  .Level3InterruptVector.literal : ALIGN(4)
  {
    _Level3InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level3InterruptVector.literal)
    . = ALIGN (4);
    _Level3InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram6_end = ALIGN(0x8);
  } >sram6_seg :sram6_phdr


  .Level3InterruptVector.text : ALIGN(4)
  {
    _Level3InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level3InterruptVector.text))
    . = ALIGN (4);
    _Level3InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram7_end = ALIGN(0x8);
  } >sram7_seg :sram7_phdr


  .Level4InterruptVector.literal : ALIGN(4)
  {
    _Level4InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level4InterruptVector.literal)
    . = ALIGN (4);
    _Level4InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram8_end = ALIGN(0x8);
  } >sram8_seg :sram8_phdr


  .Level4InterruptVector.text : ALIGN(4)
  {
    _Level4InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level4InterruptVector.text))
    . = ALIGN (4);
    _Level4InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram9_end = ALIGN(0x8);
  } >sram9_seg :sram9_phdr


  .Level5InterruptVector.literal : ALIGN(4)
  {
    _Level5InterruptVector_literal_start = ABSOLUTE(.);
    *(.Level5InterruptVector.literal)
    . = ALIGN (4);
    _Level5InterruptVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram10_end = ALIGN(0x8);
  } >sram10_seg :sram10_phdr


  .Level5InterruptVector.text : ALIGN(4)
  {
    _Level5InterruptVector_text_start = ABSOLUTE(.);
    KEEP (*(.Level5InterruptVector.text))
    . = ALIGN (4);
    _Level5InterruptVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram11_end = ALIGN(0x8);
  } >sram11_seg :sram11_phdr


  .DebugExceptionVector.literal : ALIGN(4)
  {
    _DebugExceptionVector_literal_start = ABSOLUTE(.);
    *(.DebugExceptionVector.literal)
    . = ALIGN (4);
    _DebugExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram12_end = ALIGN(0x8);
  } >sram12_seg :sram12_phdr


  .DebugExceptionVector.text : ALIGN(4)
  {
    _DebugExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.DebugExceptionVector.text))
    . = ALIGN (4);
    _DebugExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram13_end = ALIGN(0x8);
  } >sram13_seg :sram13_phdr


  .NMIExceptionVector.literal : ALIGN(4)
  {
    _NMIExceptionVector_literal_start = ABSOLUTE(.);
    *(.NMIExceptionVector.literal)
    . = ALIGN (4);
    _NMIExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram14_end = ALIGN(0x8);
  } >sram14_seg :sram14_phdr


  .NMIExceptionVector.text : ALIGN(4)
  {
    _NMIExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.NMIExceptionVector.text))
    . = ALIGN (4);
    _NMIExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram15_end = ALIGN(0x8);
  } >sram15_seg :sram15_phdr


  .KernelExceptionVector.literal : ALIGN(4)
  {
    _KernelExceptionVector_literal_start = ABSOLUTE(.);
    *(.KernelExceptionVector.literal)
    . = ALIGN (4);
    _KernelExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram16_end = ALIGN(0x8);
  } >sram16_seg :sram16_phdr


  .KernelExceptionVector.text : ALIGN(4)
  {
    _KernelExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.KernelExceptionVector.text))
    . = ALIGN (4);
    _KernelExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram17_end = ALIGN(0x8);
  } >sram17_seg :sram17_phdr


  .UserExceptionVector.literal : ALIGN(4)
  {
    _UserExceptionVector_literal_start = ABSOLUTE(.);
    *(.UserExceptionVector.literal)
    . = ALIGN (4);
    _UserExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram18_end = ALIGN(0x8);
  } >sram18_seg :sram18_phdr


  .UserExceptionVector.text : ALIGN(4)
  {
    _UserExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.UserExceptionVector.text))
    . = ALIGN (4);
    _UserExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram19_end = ALIGN(0x8);
  } >sram19_seg :sram19_phdr


  .DoubleExceptionVector.literal : ALIGN(4)
  {
    _DoubleExceptionVector_literal_start = ABSOLUTE(.);
    *(.DoubleExceptionVector.literal)
    . = ALIGN (4);
    _DoubleExceptionVector_literal_end = ABSOLUTE(.);
    _memmap_seg_sram20_end = ALIGN(0x8);
  } >sram20_seg :sram20_phdr


  .DoubleExceptionVector.text : ALIGN(4)
  {
    _DoubleExceptionVector_text_start = ABSOLUTE(.);
    KEEP (*(.DoubleExceptionVector.text))
    . = ALIGN (4);
    _DoubleExceptionVector_text_end = ABSOLUTE(.);
    _memmap_seg_sram21_end = ALIGN(0x8);
  } >sram21_seg :sram21_phdr


  .ResetHandler.text : ALIGN(4)
  {
    _ResetHandler_text_start = ABSOLUTE(.);
    *(.ResetHandler.literal .ResetHandler.text)
    . = ALIGN (4);
    _ResetHandler_text_end = ABSOLUTE(.);
    _memmap_seg_sram22_end = ALIGN(0x8);
  } >sram22_seg :sram22_phdr


  .resource_table : ALIGN(4)
  {
    _resource_table_start = ABSOLUTE(.);
    *(.resource_table)
    . = ALIGN (4);
    _resource_table_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .sram.rodata : ALIGN(4)
  {
    _sram_rodata_start = ABSOLUTE(.);
    *(.sram.rodata)
    . = ALIGN (4);
    _sram_rodata_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .clib.rodata : ALIGN(4)
  {
    _clib_rodata_start = ABSOLUTE(.);
    *(.clib.rodata)
    . = ALIGN (4);
    _clib_rodata_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .rtos.rodata : ALIGN(4)
  {
    _rtos_rodata_start = ABSOLUTE(.);
    *(.rtos.rodata)
    . = ALIGN (4);
    _rtos_rodata_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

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
  } >sram23_seg :sram23_phdr

  .sram.text : ALIGN(4)
  {
    _sram_text_start = ABSOLUTE(.);
    *(.sram.literal .sram.text)
    . = ALIGN (4);
    _sram_text_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .stl.text : ALIGN(4)
  {
    _stl_text_start = ABSOLUTE(.);
    *(.stl.literal .stl.text)
    . = ALIGN (4);
    _stl_text_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .stl.poc.text : ALIGN(4)
  {
    _stl_poc_text_start = ABSOLUTE(.);
    *(.stl.poc.literal .stl.poc.text)
    . = ALIGN (4);
    _stl_poc_text_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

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
  } >sram23_seg :sram23_phdr

  .clib.text : ALIGN(4)
  {
    _clib_text_start = ABSOLUTE(.);
    *(.clib.literal .clib.text)
    . = ALIGN (4);
    _clib_text_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .rtos.text : ALIGN(4)
  {
    _rtos_text_start = ABSOLUTE(.);
    *(.rtos.literal .rtos.text)
    . = ALIGN (4);
    _rtos_text_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .clib.data : ALIGN(4)
  {
    _clib_data_start = ABSOLUTE(.);
    *(.clib.data)
    . = ALIGN (4);
    _clib_data_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .clib.percpu.data : ALIGN(4)
  {
    _clib_percpu_data_start = ABSOLUTE(.);
    *(.clib.percpu.data)
    . = ALIGN (4);
    _clib_percpu_data_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .rtos.percpu.data : ALIGN(4)
  {
    _rtos_percpu_data_start = ABSOLUTE(.);
    *(.rtos.percpu.data)
    . = ALIGN (4);
    _rtos_percpu_data_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .rtos.data : ALIGN(4)
  {
    _rtos_data_start = ABSOLUTE(.);
    *(.rtos.data)
    . = ALIGN (4);
    _rtos_data_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .sram.data : ALIGN(4)
  {
    _sram_data_start = ABSOLUTE(.);
    *(.sram.data)
    . = ALIGN (4);
    _sram_data_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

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
    . = ALIGN (4);
    _data_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  __llvm_prf_data : ALIGN(4)
  {
    __llvm_prf_data_start = ABSOLUTE(.);
    *(__llvm_prf_data)
    . = ALIGN (4);
    __llvm_prf_data_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  __llvm_prf_cnts : ALIGN(4)
  {
    __llvm_prf_cnts_start = ABSOLUTE(.);
    *(__llvm_prf_cnts)
    . = ALIGN (4);
    __llvm_prf_cnts_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  __llvm_prf_names : ALIGN(4)
  {
    __llvm_prf_names_start = ABSOLUTE(.);
    *(__llvm_prf_names)
    . = ALIGN (4);
    __llvm_prf_names_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  __llvm_prf_vnds : ALIGN(4)
  {
    __llvm_prf_vnds_start = ABSOLUTE(.);
    *(__llvm_prf_vnds)
    . = ALIGN (4);
    __llvm_prf_vnds_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  __llvm_covmap : ALIGN(4)
  {
    __llvm_covmap_start = ABSOLUTE(.);
    *(__llvm_covmap)
    . = ALIGN (4);
    __llvm_covmap_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  __llvm_covfun : ALIGN(4)
  {
    __llvm_covfun_start = ABSOLUTE(.);
    *(__llvm_covfun)
    . = ALIGN (4);
    __llvm_covfun_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

  .note.gnu.build-id : ALIGN(4)
  {
    _note_gnu_build-id_start = ABSOLUTE(.);
    *(.note.gnu.build-id)
    . = ALIGN (4);
    _note_gnu_build-id_end = ABSOLUTE(.);
  } >sram23_seg :sram23_phdr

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
    _memmap_seg_sram23_end = ALIGN(0x8);
  } >sram23_seg :sram23_bss_phdr

  PROVIDE(__stack = 0xb3fde000);
  _heap_sentry = 0xb3fde000;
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

  .stl.noncached.text : ALIGN(4)
  {
    _stl_noncached_text_start = ABSOLUTE(.);
    *(.stl.noncached.literal .stl.noncached.text)
    . = ALIGN (4);
    _stl_noncached_text_end = ABSOLUTE(.);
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

  _memmap_mem_noncached_v130_max = ABSOLUTE(.);

  .ipcfhalctrlmem : ALIGN(4)
  {
    _ipcfhalctrlmem_start = ABSOLUTE(.);
    *(.ipcfhalctrlmem)
    . = ALIGN (4);
    _ipcfhalctrlmem_end = ABSOLUTE(.);
    _memmap_seg_ipcfnoncached_0_end = ALIGN(0x8);
  } >ipcfnoncached_0_seg :ipcfnoncached_0_phdr

  _memmap_mem_ipcfnoncached_max = ABSOLUTE(.);

  .ipcfhaldatamem : ALIGN(4)
  {
    _ipcfhaldatamem_start = ABSOLUTE(.);
    *(.ipcfhaldatamem)
    . = ALIGN (4);
    _ipcfhaldatamem_end = ABSOLUTE(.);
    _memmap_seg_ipcfcached_0_end = ALIGN(0x8);
  } >ipcfcached_0_seg :ipcfcached_0_phdr


  _memmap_mem_ipcfcached_max = ABSOLUTE(.);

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

