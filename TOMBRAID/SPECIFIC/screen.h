#ifndef _SCREEN_
#define _SCREEN_


#include "types.h"

//#include <stdbool.h>
//#include <stdint.h>

// bool Screen_SetResIdx(int32_t idx);
// bool Screen_SetPrevRes();
// bool Screen_SetNextRes();

// int32_t Screen_GetResIdx();
//int32_t phd_winwidth; тут была функция GetWindth()
//int32_t phd_winheight;
int32_t Screen_GetResWidthDownscaled();
int32_t Screen_GetResHeightDownscaled();

// int32_t Screen_GetPendingResIdx();
// int32_t Screen_GetPendingResWidth();
// int32_t Screen_GetPendingResHeight();

int32_t Screen_GetRenderScale(int32_t unit);
int32_t Screen_GetRenderScaleGLRage(int32_t unit);

// void Screen_ApplyResolution();

//int32_t Center_X_Screen; тут была функция GetWindth() / 2
//int32_t Center_Y_Screen;

#endif
