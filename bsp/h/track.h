#ifndef __TRACK_H 
#define __TRACK_H 
#include "stdint.h" 
typedef enum 
{ TRACK_NORMAL = 0,
	TRACK_LEFT_90, 
	TRACK_RIGHT_90 
} TrackState_t; 
TrackState_t Track_GetState(uint8_t s1, uint8_t s2, uint8_t s3, uint8_t s4); 
float Track_GetError(void); 
#endif
