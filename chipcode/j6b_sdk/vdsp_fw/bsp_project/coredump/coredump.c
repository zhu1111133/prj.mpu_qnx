/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
#include <xtensa/xos.h>
#include "coredump.h"
#include "hb_vdsp_log.h"

#define EXCCAUSE_Reserved_19				(19U)	/* Size Restriction on IFetch (not implemented) */
#define EXCCAUSE_Reserved_21				(21U)
#define EXCCAUSE_Reserved_22				(22U)
#define EXCCAUSE_Reserved_23				(23U)
#define EXCCAUSE_Reserved_27				(27U)	/* Size Restriction on Load/Store (not implemented) */

extern unsigned int __a_my_Stack[];

extern void Exc_Dump_Regs(void);

//#define WRITE_TO_FILE
//#define TCB_DUMP

/**
 * @NO{S05E03C01U}
 * @ASIL{B}
 * @brief default exception handler.
 *
 * @param[in] frame: xos execute frame
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void default_exchandler(XosExcFrame * frame)
{
	//FILE *fp;
	//char filename[64];
	//int32_t k=0;
#ifdef TCB_DUMP
	XosThread *      save_curr_threadptr;
	XosThread *      save_all_threads, *tmp;
	int32_t *ptr_save_all_threads;
	int32_t *restore_ptr_save_all_threads;
	int32_t thread_count = 0;
	int32_t i=0;
#else // default is save full DMEM
	//uint32_t *dmem_ptr0 = 0;
	//uint32_t *dmem_ptr1 = 0;
	//int32_t dmem_size = 0;
#endif

#ifndef TCB_DUMP
	//dmem_size = &_memmap_mem_dram0_end - &_memmap_mem_dram0_start;
	//dmem_ptr0 = (uint32_t *)&_memmap_mem_dram0_start;

#ifdef WRITE_TO_FILE //write TCB to file
	sprintf (filename, "dmem0.hex", k);
	fp = fopen(filename, "wb");
	if(fp != NULL)
		fwrite((char *)dmem_ptr0, 1,dmem_size * 4, fp);
	else
		printf("File Open Error\n");
	fclose(fp);
#endif

#else
	if (frame->exccause != EXCCAUSE_DIVIDE_BY_ZERO) {
		printf("Error: exception cause does not match expected cause.\n");
		xos_thread_exit(-1);
	}

	save_curr_threadptr = xos_curr_threadptr;
	save_all_threads = xos_all_threads;
	tmp = save_all_threads;

	while(tmp != 0) {// find no of active threads by running through the TCB's
		thread_count++;
		tmp = tmp->all_next;
		if (tmp == save_all_threads)
			break;
	}

	tmp = save_all_threads;
	ptr_save_all_threads = malloc((sizeof(int32_t)) * thread_count * 2); // Memory to temporarily store the TCB pointer's
	restore_ptr_save_all_threads = malloc((sizeof(int32_t)) * ((thread_count * 2) + 2)); // Memory to dump  the restore addresses
	// for TCB and Corresponding Stack base plus the "xos_curr_threadptr" and "xos_all_threads".
	while(tmp != 0) {
		ptr_save_all_threads[i] = (int32_t)malloc(sizeof(XosThread));//malloc for dumping each TCB structure
		restore_ptr_save_all_threads[i]= (int32_t)tmp; //write TCB address to memory for later restoring.
		memcpy( (char *)ptr_save_all_threads[i],(char *)tmp,sizeof(XosThread));//dump TCB to memory

#ifdef WRITE_TO_FILE //write TCB to file
		sprintf (filename, "TCB_%d.hex", k);
		fp = fopen(filename, "wb");
		if(fp != NULL)
			fwrite((char *)ptr_save_all_threads[i], 1,sizeof(XosThread), fp);
		else
			printf("File Open Error\n");
		fclose(fp);
#endif
		i++;
		ptr_save_all_threads[i] = (int32_t)malloc(tmp->stack_end - tmp->stack_base);//malloc for dumping each Thread's stack.
		if((tmp->stack_end - tmp->stack_base) > 0)//write stack base address to memory for later restoring.
			restore_ptr_save_all_threads[i]= (int32_t)tmp->stack_base;
		else
			restore_ptr_save_all_threads[i]= 0;//implies no stack used, usually for idle thread
		memcpy(ptr_save_all_threads[i],tmp->stack_base, tmp->stack_end - tmp->stack_base); //dump stack to memory

#ifdef WRITE_TO_FILE //write stack dump to file
		sprintf (filename, "Stack_%d.hex", k);
		fp = fopen(filename, "wb");
		if(fp != NULL)
			fwrite((char *)ptr_save_all_threads[i], 1,(tmp->stack_end - tmp->stack_base)*4, fp);
		else
			printf("File Open Error\n");
		fclose(fp);
#endif
		i++;
		k++;
		tmp = tmp->all_next; //advance to next TCB
		if (tmp == save_all_threads)
			break;
	}
	restore_ptr_save_all_threads[i++] = save_curr_threadptr; //save to memory
	restore_ptr_save_all_threads[i] = save_all_threads; //save to memory

#ifdef WRITE_TO_FILE //write restore addresses to file
	fp = fopen("Restore_Address.hex", "wb");
	if(fp != NULL)
		fwrite((char *)restore_ptr_save_all_threads, 4,((thread_count * 2) + 2), fp);
	else
		printf("File Open Error\n");
	fclose(fp);
#endif
	printf(" set xos_curr_threadptr = 0x%x\n ", save_curr_threadptr);
	printf(" set xos_all_threads = 0x%x\n ", save_all_threads);
#endif
	//asm ("call0 _RMCDump");
	DSP_ERR("exception happened: cause is %d\n", frame->exccause);
	DSP_ERR("exception happened: current access addr is 0x%x\n", frame->excvaddr);
	Exc_Dump_Regs();// will not return from this function, has a while(1) inside.
}

void hb_enable_coredump()
{
	uint32_t i;

#if XCHAL_HAVE_XEA3
	for(i = EXCCAUSE_INSTRUCTION; i <= EXCCAUSE_CP_DISABLED; i++) {
		if( (EXCCAUSE_DEBUG==i)||(EXCCAUSE_SYSCALL==i)||(EXCCAUSE_CP_DISABLED==i))
			continue;
#else /* !XEA3 */
	for(i = EXCCAUSE_ILLEGAL; i <= EXCCAUSE_STORE_PROHIBITED; i++) {
		if( (EXCCAUSE_SYSCALL==i)||(EXCCAUSE_LEVEL1_INTERRUPT==i)||(EXCCAUSE_ALLOCA==i)
			||(EXCCAUSE_Reserved_19==i)|| (EXCCAUSE_Reserved_21==i)
			||(EXCCAUSE_Reserved_22==i)||(EXCCAUSE_Reserved_23==i)
			||(EXCCAUSE_Reserved_27==i))
			continue;
#endif
		xos_register_exception_handler(i, default_exchandler);
	}
}
