/*
 * Copyright (c) 2019, Chips&Media
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 * list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

#include <stdarg.h>
#include <unistd.h>
#include "main_helper.h"
#include "debug.h"
#include "product.h"
#include "media_codec/component/media_codec_component.h"

#define FILE_TAG "[PFMonitor]"
#ifdef __linux__
#include <sys/syscall.h>
#define gettid() syscall(SYS_gettid)
#endif

typedef struct {
    osal_file_t fp;
    Uint32      referenceClk;
    Uint32      preCycles[6];
    Uint32      fps;
    Uint32      num;            /**< Number of decoded frames */
    Uint32      failureCount;
    Uint64      totalCycles;
    Uint32      sumMhzPerfps;
    Uint32      minMhzPerfps;
    Uint32      maxMhzPerfps;
    double      nsPerCycle;     /**< Nanosecond per cycle */
    BOOL        isEnc;
	Uint64 compLastStartTime;
	Uint64 compLastPreProTime;
	Uint64 compStartTime;
	float compAquireIntervalTime;
	Uint64 compPreProcessTime;
	Uint64 compInteruptTime;
	Uint64 compPostProcessTime;
	Uint64 lastTime;
	Uint64 startTime;
	Uint64 preInterval[6];
	Uint64 elapsedTime;
	Uint32 elapsedCount;
	Uint32 failureFps;
	Queue *startTimeQ;
} PerformanceMonitor;

PFCtx PFMonitorSetup(Uint32 coreIdx,
		     Uint32 instanceIndex,
		     Uint32 targetClkInHz,
		     Uint32 fps, char *strLogDir, BOOL isEnc)
{
    PerformanceMonitor* pm = NULL;
    char                path[128];
    osal_file_t         fp = NULL;
    Uint32              revision;
    Uint32              inMHz;
    Uint32              movingCount;
    Int32 productId   = ProductVpuGetId(coreIdx);
    if (fps != 30 && fps != 60) {
        /* Currently, it doesn't support other framerate */
		VLOG(INFO, "%s:%d fps parameter shall be 30 or 60\n",
		     __FUNCTION__, __LINE__);
		return NULL;
	}
	if (strLogDir) {
		(void)snprintf(path, sizeof(path), "./report/pf/%s/", strLogDir);
		MkDir(path);
		(void)snprintf(path, sizeof(path),
			"./report/pf/%s/report_performance_%s_%ld_%u.txt",
			strLogDir, isEnc ? "enc" : "dec", (Int64)gettid(), instanceIndex);
	} else {
		(void)snprintf(path, sizeof(path), "./report/pf/");
		MkDir(path);
		(void)snprintf(path, sizeof(path),
			"./report/pf/report_performance_%s_%ld_%u.txt",
			isEnc ? "enc" : "dec", (Int64)gettid(), instanceIndex);
	}

	if ((fp = osal_fopen(path, "w")) == NULL) {
		VLOG(ERR, "%s:%d Failed to create file %s\n", __FUNCTION__,
		     __LINE__, path);
        return NULL;
    }
	if (!targetClkInHz) {
		targetClkInHz = DEFAULT_HARDWARE_FREQUENCY;
		VLOG(WARN, "%s Using default clock %u.\n", FILE_TAG, targetClkInHz);
	}
    pm = (PerformanceMonitor*)osal_malloc(sizeof(PerformanceMonitor));
    if (pm == NULL) {
        osal_fclose(fp);
        return NULL;
    }
	osal_memset(pm, 0x00, sizeof(PerformanceMonitor));
    inMHz            = targetClkInHz/1000000;
    movingCount      = fps/10;
    pm->fp           = fp;
    pm->referenceClk = targetClkInHz;
    pm->nsPerCycle   = 1000/(double)inMHz;
    pm->fps          = fps;
    pm->num          = 0;
    pm->failureCount = 0;
    pm->totalCycles  = 0;
    pm->minMhzPerfps = 0x7fffffff;
    pm->maxMhzPerfps = 0;
    pm->sumMhzPerfps = 0;
    pm->isEnc        = isEnc;
	pm->startTimeQ = Queue_Create(COMMAND_QUEUE_DEPTH, sizeof(Uint64));


	if ( productId == PRODUCT_ID_521) {
		VPU_GetVersionInfo(coreIdx, NULL, &revision, NULL);
	}

	if ( productId == PRODUCT_ID_521) {
		osal_fprintf(fp, "#Rev.%d\n", revision);
	}
	osal_fprintf(fp, "#Target Clock: %dMHz\n", targetClkInHz/1000000);
	osal_fprintf(fp,
		     "#PASS CONDITION : MovingSum(%dframes) <= 100ms, %dFps\n",
		     movingCount, pm->fps);
	if (productId == PRODUCT_ID_521 || productId == PRODUCT_ID_NONE) {
		osal_fprintf(fp,
				"#============================================================"
				"============================================================="
				"============================================================="
				"==================\n");
		osal_fprintf(fp,
				"#             One frame               %d Frames moving sum"
				"     Average                   %dfps                        "
				"Cycles(Ticks)                         Video Information\n",
			     movingCount, pm->fps);
		osal_fprintf(fp,
			     "#      ---------------------- -------------------------------"
			     "----------------- --------------------------- ---------------"
			     "------------------ ------------------------------------------"
			     "------------------\n");
		osal_fprintf(fp,
			     "# No.    cycles   time(ms)     cycles   time(ms)   PASS   "
			     "cycles   time(ms)   min(MHz) avg(MHz) max(MHz)    PREPARE  "
			     "PROCESSING %s     FInt(ms) AFInt(ms) AqInt(ms) StInt(ms) "
			     "St2Out(ms) FPS\n",
			     isEnc ? "ENCODING" : "DECODING");
		osal_fprintf(fp,
			     "#============================================================"
			     "============================================================="
			     "============================================================="
			     "==================\n");
    } else if (productId == PRODUCT_ID_517) {
		osal_fprintf(fp, "#===================================================="
			"=================================================================="
			"=========================================\n");
		osal_fprintf(fp, "#                           "
			"One frame                                          %d"
			"Frames moving sum                  Average                   "
			"%dfps            \n", movingCount, pm->fps);
		osal_fprintf(fp, "#      ----------------------------------------------"
			"------------         ---------------------------------------------"
			"------------- ---------------------------\n");
		osal_fprintf(fp, "# No.      seek       parse    decoding   "
			"cycles      time(ms)              cycles     time(ms)    "
			"PASS       cycles      time(ms)   min(MHz) avg(MHz) max(MHz) \n");
		osal_fprintf(fp, "#===================================================="
			"=================================================================="
			"=========================================\n");
	} else {
		osal_fprintf(fp,
			     "#=============================================================================================================================\n");
		osal_fprintf(fp,
			     "#             One frame                      %d Frames moving sum                  Average                   %dfps            \n",
			     movingCount, pm->fps);
		osal_fprintf(fp,
			     "#      ---------------------------     ----------------------------------------------------------- ---------------------------\n");
		osal_fprintf(fp,
			     "# No.    cycles      time(ms)             cycles     time(ms)    PASS       cycles      time(ms)   min(MHz) avg(MHz) max(MHz) \n");
		osal_fprintf(fp,
			     "#=============================================================================================================================\n");
	}
	return (PFCtx) pm;
}

void PFMonitorRelease(
    PFCtx   context
    )
{
    PerformanceMonitor* pm = (PerformanceMonitor*)context;
    osal_file_t         fp;
    Uint32              minMHz, avgMHz, maxMHz;
    Uint32              expectedCpf;            //!<< Expected cycles per frame
    Uint32              avgCycles;
    BOOL                pass = TRUE;
    if (pm == NULL) {
        VLOG(ERR, "%s:%d NULL Context\n", __FUNCTION__, __LINE__);
        return;
    }

    expectedCpf = pm->referenceClk / pm->fps;
    avgCycles   = (Uint32)(pm->totalCycles / pm->num);

    fp = pm->fp;
    minMHz = pm->minMhzPerfps;
    avgMHz = pm->sumMhzPerfps/pm->num;
    maxMHz = pm->maxMhzPerfps;
    if (pm->failureCount > 0 || avgCycles > expectedCpf ) {
		VLOG(INFO, "expectedCpf: %d avgCycles: %d\n", expectedCpf,
		     avgCycles);
		pass = FALSE;
	}
	if (pm->failureFps > 0) {
		pass = FALSE;
	}
	osal_fprintf(fp,
		     "================================================================="
		     "================================================================="
		     "================================================================="
		     "======\n");
	osal_fprintf(fp,
		     "# %dFPS SUMMARY(required clock)         : MIN(%dMHz) AVG(%dMHz) MAX(%dMHz) \n",
		     pm->fps, minMHz, avgMHz, maxMHz);
	osal_fprintf(fp, "# NUMBER OF FRAMES : %d, ELAPSED TIME : %lu ms, AVG fps : "
	"%0.1f\n",
		     pm->num, pm->elapsedTime/1000, pm->num*1000.0*1000/pm->elapsedTime);
	osal_fprintf(fp, "# NUMBER OF FAILURE MOVING SUM(%dFRAMES) : %d\n",
		     pm->fps / 10, pm->failureCount);
	osal_fprintf(fp, "# NUMBER OF FAILURE AVERAGE FPS(Expected %d fps) : %d\n",
		     pm->fps, pm->failureFps);
	osal_fprintf(fp, "# %s\n", pass == TRUE ? "SUCCESS" : "FAILURE");

    osal_fclose(pm->fp);
	if (pm->startTimeQ) {
		Queue_Destroy(pm->startTimeQ);
	}

    osal_free(pm);

    return;
}

void PFMonitorUpdateTime(Uint32 coreIdx, PFCtx context, Uint64 event) {
	PerformanceMonitor *pm = (PerformanceMonitor *) context;
	switch (event) {
	case COMPONENT_EVENT_ENC_READY_ONE_FRAME:
	case COMPONENT_EVENT_DEC_READY_ONE_FRAME:
		pm->compStartTime = osal_gettime_us();
		pm->compAquireIntervalTime = (pm->compLastStartTime && pm->compStartTime)
			? (pm->compStartTime - pm->compLastStartTime)/1000.0 : 0;
		pm->compLastStartTime = pm->compStartTime;
		break;
	case COMPONENT_EVENT_ENC_START_ONE_FRAME:
	case COMPONENT_EVENT_DEC_START_ONE_FRAME:
		pm->compPreProcessTime = osal_gettime_us();
		Queue_Enqueue(pm->startTimeQ, &pm->compPreProcessTime);
		break;
	case COMPONENT_EVENT_ENC_HANDLING_INT:
	case COMPONENT_EVENT_DEC_INTERRUPT:
		pm->compInteruptTime = osal_gettime_us();
		break;
	case COMPONENT_EVENT_ENC_GET_OUTPUT_INFO:
	case COMPONENT_EVENT_DEC_GET_OUTPUT_INFO:
		pm->compPostProcessTime = osal_gettime_us();
		break;
	default:
		break;
	}
}

void PFMonitorUpdate(Uint32 coreIdx, PFCtx context, Uint32 cycles, ...
    )
{
    PerformanceMonitor* pm = (PerformanceMonitor*)context;
    osal_file_t         fp;
    Uint32              cyclesInMs;
    Uint32              TotalcyclesInMs;
    Uint32              movingSum3InCycle; /* 3 frame moving sum */
    Uint32              movingSum3InMs;    /* 3 frame moving sum in millisecond */
	Uint32 movingSum3InMsOfInterval;	/* 3 frame moving sum in millisecond */
	Uint32 count;
	Uint32 *preCycles;
	Uint64 *preInterval;
	Uint32 mhzPerfps;
	Uint8 resultMsg;
	Uint32 movingCount;
	Uint64 intervalTime, elapsedTime, curTime;
	float avgFps = 0.0;
    Int32 productId   = ProductVpuGetId(coreIdx);

    if (pm == NULL) {
        VLOG(ERR, "%s:%d NULL Context\n", __FUNCTION__, __LINE__);
        return;
    }
	curTime = pm->compPostProcessTime;
	if (!pm->startTime) {
		pm->startTime = curTime;
	}
	intervalTime = pm->lastTime ? (curTime - pm->lastTime) : 0;
	elapsedTime = pm->lastTime ? (curTime - pm->startTime) : 0;
	pm->elapsedTime += (pm->lastTime ? intervalTime : 0);
	pm->lastTime = curTime;
	pm->elapsedCount++;

	if (elapsedTime >= 1000000) {
		avgFps = (float)pm->elapsedCount*1000000.0/elapsedTime;
		if (avgFps < pm->fps - 1) {
			pm->failureFps++;
		}
		pm->startTime = curTime;
		pm->elapsedCount = 0;
	}
	fp = pm->fp;
	count = pm->num;
	preCycles = pm->preCycles;
	preInterval = pm->preInterval;
	mhzPerfps = (Uint32) (cycles * pm->fps / 1000000.0 + 0.5);

	pm->totalCycles += cycles;
	pm->sumMhzPerfps += mhzPerfps;
	pm->minMhzPerfps =
	    (pm->minMhzPerfps > mhzPerfps) ? mhzPerfps : pm->minMhzPerfps;
	pm->maxMhzPerfps =
	    (pm->maxMhzPerfps < mhzPerfps) ? mhzPerfps : pm->maxMhzPerfps;

	movingCount = pm->fps / 10;

	count++;
	if (count < movingCount) {
		movingSum3InCycle = 0;
		preCycles[count - 1] = cycles;
		movingSum3InMsOfInterval = 0;
		preInterval[count - 1] = intervalTime;
	} else {
		if (movingCount == 3) {
			movingSum3InCycle =
			    preCycles[0] + preCycles[1] + cycles;
			preCycles[0] = preCycles[1];
			preCycles[1] = cycles;
			movingSum3InMsOfInterval =
				preInterval[0] + preInterval[1] + intervalTime;
			preInterval[0] = preInterval[1];
			preInterval[1] = intervalTime;
		} else {
			movingSum3InCycle =
			    preCycles[0] + preCycles[1] + preCycles[2] +
			    preCycles[3] + preCycles[4] + cycles;
			preCycles[0] = preCycles[1];
			preCycles[1] = preCycles[2];
			preCycles[2] = preCycles[3];
			preCycles[3] = preCycles[4];
			preCycles[4] = cycles;
			movingSum3InMsOfInterval =
			    preInterval[0] + preInterval[1] + preInterval[2] +
			    preInterval[3] + preInterval[4] + intervalTime;
			preInterval[0] = preInterval[1];
			preInterval[1] = preInterval[2];
			preInterval[2] = preInterval[3];
			preInterval[3] = preInterval[4];
			preInterval[4] = intervalTime;
		}
	}

	cyclesInMs = (Uint32) ((cycles * pm->nsPerCycle) / 1000000);
	TotalcyclesInMs =
	    (Uint32) ((pm->totalCycles * pm->nsPerCycle) / 1000000);
	movingSum3InMs =
	    (Uint32) ((movingSum3InCycle * pm->nsPerCycle) / 1000000);

	if (movingSum3InMs > 100) {
		resultMsg = 'X';
		pm->failureCount++;
	} else {
		resultMsg = 'O';
	}

	if (productId == PRODUCT_ID_521 || productId == PRODUCT_ID_NONE) {
		Uint32 encPrepareCycle;
		Uint32 encProcessingCycle;
		Uint32 encEncodingCycle;
		float encStartIntervalTime;
		float encProIntervalTime;
		va_list ap;

		va_start(ap, cycles);
		encPrepareCycle = va_arg(ap, Uint32);
		encProcessingCycle = va_arg(ap, Uint32);
		encEncodingCycle = va_arg(ap, Uint32);
		va_end(ap);
		encStartIntervalTime = (pm->compLastPreProTime && pm->compPreProcessTime)
				? (pm->compPreProcessTime - pm->compLastPreProTime)/1000.0 : 0;

		Uint64 *preProcessTime = Queue_Dequeue(pm->startTimeQ);
		encProIntervalTime = pm->compPreProcessTime ?
				(pm->compPostProcessTime -
				(preProcessTime ? *preProcessTime : 0))/1000.0 : 0;
		if ((count % pm->fps) == 0) {
			Uint32 avgMhzPerfps = pm->sumMhzPerfps / count;
			if (avgFps > 0.0) {
				osal_fprintf(fp,
					     "%5u%10u%7u    %10u %7u       %c   %8llu %7u    "
					     "%6u %6u %6u       %10u %10u %10u         %4.1f    "
					     "%4.1f     %4.1f      %4.1f    %4.1f/%4.1f    %.1f\n",
					     count, cycles, cyclesInMs,
					     movingSum3InCycle, movingSum3InMs,
					     resultMsg, pm->totalCycles / count,
					     TotalcyclesInMs / count, pm->minMhzPerfps,
					     avgMhzPerfps, pm->maxMhzPerfps,
					     encPrepareCycle, encProcessingCycle,
					     encEncodingCycle, intervalTime/1000.0,
					     movingSum3InMsOfInterval/1000.0/movingCount,
					     pm->compAquireIntervalTime, encStartIntervalTime,
					     encProIntervalTime, cycles*1000.0/pm->referenceClk,
					     avgFps);
			} else {
				osal_fprintf(fp,
					     "%5u%10u%7u     %10u %7u       %c   %8llu %7u    "
					     "%6u %6u %6u       %10u %10u %10u         %4.1f    "
					     "%4.1f     %4.1f      %4.1f    %4.1f/%4.1f\n",
					     count, cycles, cyclesInMs,
					     movingSum3InCycle, movingSum3InMs,
					     resultMsg, pm->totalCycles / count,
					     TotalcyclesInMs / count, pm->minMhzPerfps,
					     avgMhzPerfps, pm->maxMhzPerfps,
					     encPrepareCycle, encProcessingCycle,
					     encEncodingCycle, intervalTime/1000.0,
					     movingSum3InMsOfInterval/1000.0/movingCount,
					     pm->compAquireIntervalTime, encStartIntervalTime,
					     encProIntervalTime, cycles*1000.0/pm->referenceClk);
			}
		} else {
			if (avgFps > 0.0) {
				osal_fprintf(fp,
					     "%5u%10u%7u     %10u %7u       %c   %8llu "
					     "%7u                               "
					     "%10u %10u %10u         %4.1f    %4.1f     %4.1f      "
					     "%4.1f    %4.1f/%4.1f    %.1f\n",
					     count, cycles, cyclesInMs,
					     movingSum3InCycle, movingSum3InMs,
					     resultMsg, pm->totalCycles / count,
					     TotalcyclesInMs / count, encPrepareCycle,
					     encProcessingCycle, encEncodingCycle,
					     intervalTime/1000.0,
					     movingSum3InMsOfInterval/1000.0/movingCount,
					     pm->compAquireIntervalTime, encStartIntervalTime,
					     encProIntervalTime, cycles*1000.0/pm->referenceClk,
					     avgFps);
			} else {
				osal_fprintf(fp,
					     "%5u%10u%7u     %10u %7u       %c   %8llu "
					     "%7u                               "
					     "%10u %10u %10u         %4.1f    %4.1f     %4.1f      "
					     "%4.1f    %4.1f/%4.1f\n",
					     count, cycles, cyclesInMs,
					     movingSum3InCycle, movingSum3InMs,
					     resultMsg, pm->totalCycles / count,
					     TotalcyclesInMs / count, encPrepareCycle,
					     encProcessingCycle, encEncodingCycle,
					     intervalTime/1000.0,
					     movingSum3InMsOfInterval/1000.0/movingCount,
					     pm->compAquireIntervalTime, encStartIntervalTime,
					     encProIntervalTime, cycles*1000.0/pm->referenceClk);
			}
        }
    } else if ( productId == PRODUCT_ID_517) {
        Uint32  decSeekCycle;
        Uint32  decParseCycle;
        Uint32  decodedCycle;
        va_list ap;

        va_start(ap, cycles);
        decSeekCycle = va_arg(ap, Uint32);
        decParseCycle = va_arg(ap, Uint32);
        decodedCycle = va_arg(ap, Uint32);
        va_end(ap);

        if ((count%pm->fps) == 0) {
            Uint32 avgMhzPerfps = pm->sumMhzPerfps / count;
			osal_fprintf(fp, "%5u %10u %10u %10u %10u %10u			   "
				"%10u %10u	 %c 	 %10llu	%7u 	 %8u %8u %8u\n",
				count, decSeekCycle, decParseCycle, decodedCycle, cycles,
				cyclesInMs, movingSum3InCycle, movingSum3InMs, resultMsg,
				pm->totalCycles/count, TotalcyclesInMs/count,
				pm->minMhzPerfps, avgMhzPerfps, pm->maxMhzPerfps);
		} else {
			osal_fprintf(fp, "%5u %10u %10u %10u %10u %10u			   "
				"%10u %10u	 %c 	 %10llu	%7u\n",
				count, decSeekCycle, decParseCycle, decodedCycle, cycles,
				cyclesInMs, movingSum3InCycle, movingSum3InMs, resultMsg,
				pm->totalCycles/count, TotalcyclesInMs/count);
		}
	} else {
		if ((count % pm->fps) == 0) {
			Uint32 avgMhzPerfps = pm->sumMhzPerfps / count;
			osal_fprintf(fp,
				     "%5u %10u %10u             %10u %10u     %c      "
				     "%10llu   %7u      %8u %8u %8u\n",
				     count, cycles, cyclesInMs,
				     movingSum3InCycle, movingSum3InMs,
				     resultMsg, pm->totalCycles / count,
				     TotalcyclesInMs / count, pm->minMhzPerfps,
				     avgMhzPerfps, pm->maxMhzPerfps);
		} else {
			osal_fprintf(fp,
				     "%5u %10u %10u             %10u %10u     %c      "
				     "%10llu   %7u\n",
				     count, cycles, cyclesInMs,
				     movingSum3InCycle, movingSum3InMs,
				     resultMsg, pm->totalCycles / count,
				     TotalcyclesInMs / count);
		}
	}
	pm->compLastPreProTime = pm->compPreProcessTime;

	pm->num = count;

	return;
}
