#ifndef _WINMAIN_
#define _WINMAIN_


#include <time.h>
//////#include <windows.h>
//#include <windowsx.h>

#include "types.h"

void* Load_File(const char* filename, void* mem_file_pointer, int flags);
int Draw_Picture_To_Backbuffer(void* mem, uint8_t* picture);

void On_Game_Exit1(const char* message);
void On_Game_Exit2(const char* message);
void On_Game_Exit3();
void Error_MSG();
void Exit_message(const char* message);

void Palette_Transition_Func();

void Final_CleanUp();

//void  Keyboard_Interrupt_Proc();
void __interrupt far Keyboard_Interrupt_Proc(void);


extern int g_ShowFPS;


extern int g_CheatsMode;


//раскоментировать учет аспекта в
// matrix.cpp phd_GenerateW2V()
/*
extern int SCREEN_WIDTH;
extern int SCREEN_HEIGHT;
*/

enum
{
        VER_TR1,
        VER_TR1_GOLD
};

extern int GameType;


//extern int g_bWindowClosed;

//extern HINSTANCE g_hInst;
//extern HWND g_hWnd;

int S_SaveSettings();
int Read_File_settings_dat();
void S_SeedRandom();
void Random_SeedDraw(int32_t seed);
int32_t Random_GetDraw();
void Random_SeedControl(int32_t seed);
int32_t Random_GetControl();
void Check_CDRom();
void Get_Video_Modes_List();
int Run_DPMI_Interrupt_Get_Vesa(uint16_t ax);
unsigned long Allocate_Real_Mode_Buffer(unsigned int size);
void Copy_VGA_Screen_To_Buff();
void Wait_For_Vsync();
void Copy_Buffer_To_VGA_Screen();

void Load_Picture(const char* pictureFileName);
void Copy_BackBuffer_To_Screen();
void Prepare_Palette_Transition(uint32_t duration, uint8_t* target);

void Wait_Picture_Palette_Transition();

int Get_VESA_BIOS_Information_Block(VBEInfoBlock_VESA_BLOCK* info);
void Initialize_Stuff(Video_Description* v_desc, int val_sound);
void Initialize_Game();
void phd_InitWindow(int x, int y, int width, int height, int nearz, int farz,
                                        int view_angle, int scrwidth, int scrheight,
                                        unsigned char *BackBuff);
int SpinMessageLoop();

#endif
