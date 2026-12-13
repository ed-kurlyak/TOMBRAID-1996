#ifndef _OVERLAY_
#define _OVERLAY_


//#include <stdint.h>

#include "types.h"

extern TEXTSTRING *m_AmmoText;
extern TEXTSTRING *m_FPSText;

void Overlay_Init();

//int32_t Screen_GetRenderScaleGLRage(int32_t unit);

void S_DrawHealthBar(int health);
void DrawHealthBar();
void S_DrawAirBar(int health);
void DrawAirBar();
void DrawEnemyBar();
void S_DrawEnemyBar(int health, int amount_health);
// void DrawAmmoInfo();
void DrawPickups();
void DrawFPSInfo();
void DrawGameInfo();

void Overlay_AddPickup(int16_t object_num);

void Overlay_MakeAmmoString(char *string);

#endif
