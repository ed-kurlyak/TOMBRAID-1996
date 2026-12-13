#ifndef _SETUP_
#define _SETUP_


#include "lot.h"
#include "types.h"

void S_FadeToBlack();
void TempVideoRemove_ApplyResolution();
void Initialize_Screen();

void __interrupt DOS_CtrlBreak_Handler();
void __interrupt DOS_Critical_Error_Handler();



int Initialise_Level_Flags();
// int Initialise_Level(int LevelNum);
int Initialise_Level(int LevelNum);
void Initialise_Game_Flags();
//int Compose_Colour(int inputR, int inputG, int inputB);
int FindNearestPaletteColor(int red, int green, int blue);
int Load_Level(int32_t LevelNum);

unsigned char Get_Current_Video_Mode();
unsigned char Get_Font_Height_INT10h();
int sosTIMERInitSystem(int val1, int val2);
void SetupCDSystem();
int Set_Video_Mode_And_Allocate_Vid_Buff(Video_Description* vd);
void DOS_Interrupt_Handler_Register(int install, unsigned int index);
int joyGetPos(int val);
void Game_Input_Out_Ports_2();
void Set_Video_Mode_INT10h(int v_mode);
int Set_Video_Mode_640x480(int v_mode);
void Clear_Back_Buffer();
int Setup_Mouse1();
void Setup_Mouse2();
//void Screen_ApplyResolution(double val1, int val2);
void Screen_ApplyResolution(double in_screen_size, int requested_video_mode);
int Switch_Video_Mode();
void setup_screen_size();
//void palette_manipulations(Color_Palette* pal);
void palette_manipulations(uint32_t frames, uint8_t* new_palette);
int Check_Video_Mode_List(uint16_t mode);
//void Get_Vid_Mode_Params();//(VBE_ModeInfo* v_param, int v_mode);
int Get_Vid_Mode_Params(VBEInfoBlock_VESA_BLOCK* info);
int Set_Video_Mode_640x480_INT(int v_mode);
void IncreaseScreenSize(void);
void DecreaseScreenSize(void);
void Copy_BackBuff_To_Screen();



//int Setup_Sound(int Sound_Flag);
// void InitialiseLara();
// void InitialiseLaraInventory(int32_t level_num);
// int32_t InitialiseLOT(LOT_INFO *LOT);
// void LaraInitialiseMeshes(int32_t level_num);

#endif
