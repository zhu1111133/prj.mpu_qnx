/**************************************************************************
 *			COPYRIGHT NOTICE
 *		Copyright 2019 Horizon Robotics, Inc.
 *			All rights reserved.
 **************************************************************************/
#ifndef HB_COMPONENT_LIST_H
#define HB_COMPONENT_LIST_H

//Common components
/* video */
extern ComponentImpl yuvFeederComponentImpl;
extern ComponentImpl waveEncoderComponentImpl;
extern ComponentImpl streamReaderComponentImpl;
extern ComponentImpl streamFeederComponentImpl;
extern ComponentImpl waveDecoderComponentImpl;
extern ComponentImpl yuvRendererComponentImpl;

/* jpeg */
#ifdef ENABLE_JPEG
extern ComponentImpl jpgStreamFeederComponentImpl;
extern ComponentImpl codajDecoderComponentImpl;
extern ComponentImpl jpgYuvRendererComponentImpl;
extern ComponentImpl jpgYuvFeederComponentImpl;
extern ComponentImpl codajEncoderComponentImpl;
extern ComponentImpl jpgStreamReaderComponentImpl;
#endif

/* audio */
#ifdef ENABLE_AUDIO
extern ComponentImpl audioFrameFeederComponentImpl;
extern ComponentImpl audioStreamReaderComponentImpl;
extern ComponentImpl audioEncoderComponentImpl;
extern ComponentImpl audioStreamFeederComponentImpl;
extern ComponentImpl audioDecoderComponentImpl;
extern ComponentImpl audioFrameReaderComponentImpl;
#endif
#endif
