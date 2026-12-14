#ifndef _VARS_
#define _VARS_


#include "../effects/bubble.h"
#include "../effects/cha_blok.h"
#include "../effects/din_stom.h"
#include "../effects/earthquk.h"
#include "../effects/explosio.h"
#include "../effects/fin_levl.h"
#include "../effects/flicker.h"
#include "../effects/flipmap.h"
#include "../effects/flood.h"
#include "../effects/lara_eff.h"
#include "../effects/powerup.h"
#include "../effects/rai_blok.h"
#include "../effects/sand.h"
#include "../effects/sta2slop.h"
#include "../effects/turn_180.h"

#include "const.h"
#include "types.h"
#include "main.h"

extern int fade_value;
extern int fade_limit;
extern int fade_adder;


extern const char* pcx_string;
extern char path_buff[128];
extern char char_disk_letter;
extern int picture_file_size;

extern VBEInfoBlock_VESA_BLOCK vesa_info;

extern int Bool_Level_Loaded;

extern int* DOS_CtrlBreak_Var;
extern int* DOS_Critical_Error_Var;

extern INTERRUPT_HANDLER_ENTRY interrupt_set_keyboard_array[3];

extern int BytesPerSample;

extern int Sound_Enabled_Var1;
extern int Sound_Enabled_Var2;

extern DPMI_RealMode_Registers Member_Struct_for_INT10;

extern Mem_Manager_Array Mem_Manager_Array_8_bytes_256[32];



extern uint8_t source_palette[0x300];
extern uint8_t intermediate_palette[0x300];

extern uint8_t* target_palette;

extern signed int val_max_curr_palette_16128;
extern signed int val_step_palette_268;

extern unsigned char Palette_Flag;

extern uint8_t* copy_of_original_pallete;
extern uint8_t current_palette[0x300];
extern uint8_t final_palette[0x300];
extern uint8_t Flag_Modify_Palette;


extern int ScreenSizeInBytes_WidthXHeight;

extern unsigned char* Buffer_for_load_pictures;

extern int water_variable;

/*

extern Color_Palette GameNormalPalette;

extern Color_Palette GameWaterPalette;
*/

extern unsigned char GameNormalPalette[256 * 3];

extern unsigned char GameWaterPalette[256 * 3];



extern int bytes_per_pixel;

extern int Unknown1;

extern int Vid_Mem_Bank_Step_Size;

extern int Video_Bank_Step_Add;

extern unsigned char* Back_Buff_Ptr_Mem_Addres;

extern int Screen_Width;

extern int Screen_Width_Mul_8_No1;

extern int game_flag_val5;

extern short int Number_Of_Mouse_Buttons;


extern TR_Vid_Mode_list TR_V_Mode_list[24];

// линейный адрес выделеной памяти
extern unsigned long VESA_VideoModeParams_PTR;

extern int Unk_Var;
extern int Unk_Var1;
extern int Unk_Var2;
extern int Unk_Var3;


extern Video_Description vid_desc;

extern Video_Description* offset_vid_desc;

extern int Sound_game_flag_val5;

extern unsigned char curr_video_mode_3_text_mode;

extern unsigned char font_info_HEIGHT;

extern int32_t m_DemoLevel;

extern unsigned char joy_fire;

extern double game_sizer;
extern double screen_sizer;
extern uint32_t VideoMode_Flag2;
//extern uint32_t VideoMode_Flag1;
extern int32_t VideoMode_Flag1;
extern uint32_t Option_Graphics_Val;

extern int perspective_distance;

extern int joy_x;
extern int joy_y;

//extern uint8_t Keys_States_Array[0x200];
extern uint8_t *Keys_States_Array;

extern volatile int Frame_Counter;
extern int Prev_Frame_Counter;

extern int16_t saved_levels[MAXIMUM_LEVELS];

extern TEXTSTRING* g_PassportText;

//extern int32_t g_LevelNumTR;

extern int32_t g_GameFinished;

extern GAMEFLOW g_GameFlow;

//раскоментировать закоментировать учет аспекта в
// matrix.cpp phd_GenerateW2V()
// extern int SCREEN_WIDTH;
// extern int SCREEN_HEIGHT;

//extern int ColorLighting1;
//extern int ColorLighting2;

extern int lighting_color_tor_white;
extern int lighting_color_tor_blue;


extern void (*g_EffectRoutines[])(ITEM_INFO *item);
// extern void (*g_LaraControlRoutines[])(ITEM_INFO *item, COLL_INFO *coll);
// extern void (*g_LaraCollisionRoutines[])(ITEM_INFO *item, COLL_INFO *coll);

extern int CurrentRoom;
extern int g_CameraUnderwater;

extern uint32_t g_Input;
extern uint32_t g_InputDB;
extern uint32_t g_OldInputDB;


/*
extern INPUT_STATE g_Input;
extern INPUT_STATE g_InputDB;
extern INPUT_STATE g_OldInputDB;
*/

extern int16_t m_InterpolatedBounds[6];

extern PHD_3DPOS m_Hair[HAIR_SEGMENTS + 1];

//extern int32_t m_SlotsUsed;
//extern CREATURE_INFO *m_BaddieSlots;

/*
extern float g_PhdWinxmin;
extern float g_PhdWinymin;
extern float g_PhdWinxmax;
extern float g_PhdWinymax;
*/

extern "C" int phd_winwidth;
extern "C" int phd_scrwidth;
//extern int phd_winwidth;
extern int phd_winheight;

extern int Center_X_Screen;
extern int Center_Y_Screen;

//extern int phd_scrwidth;
extern int phd_scrheight;

extern int Z_Near;
extern int Z_Far;
extern int Z_Far_original;


extern int16_t g_PhdWinxmin;
extern int16_t g_PhdWinymin;
extern int16_t g_PhdWinxmax;
extern int16_t g_PhdWinymax;
extern "C" int32_t g_PhdScrwidth;
extern "C" int32_t g_PhdWinwidth;

// extern int32_t Center_X_Screen;
// extern int32_t Center_Y_Screen;

extern int32_t surfacenum;

extern int16_t *info3dptr; // current pointer to info section
extern int32_t *sort3dptr; // current pointer to Sort section

#define MAX_POLYGONS 4000 // maximum number of polygons

extern int32_t sort3d_buffer[MAX_POLYGONS][2];   // buffer for sort info
extern int16_t info3d_buffer[MAX_POLYGONS * 30]; // buffer for print info

extern PHD_VBUF m_VBuf[1500];

extern "C" char *phd_winptr;
// extern "C" int g_PhdWinwidth;

extern "C" char depthq_table[32][256];
extern "C" char gouraud_table[256][32];


/*
extern RGB888 GameNormalPalette[256];
extern RGB888 GameWaterPalette[256];
*/

// extern PHDSPRITESTRUCT g_PhdSpriteInfo[MAX_SPRITES];

extern int8_t *TexturePagePtrs[MAX_TEXTPAGES];

extern char *LevelNamesTR1[];
extern char *LevelNamesGold[];

extern PHD_VECTOR g_LsVectorView;

extern const char *g_T1MVersion;

extern int32_t g_PhdPersp;
extern int32_t g_PhdLeft;
extern int32_t g_PhdBottom;
extern int32_t g_PhdRight;
extern int32_t g_PhdTop;
extern PHDSPRITESTRUCT g_PhdSpriteInfo[MAX_SPRITES];
extern PHD_TEXTURE g_PhdTextureInfo[MAX_TEXTURES];
extern PHD_MATRIX *g_PhdMatrixPtr;
extern PHD_MATRIX g_W2VMatrix;

extern int32_t g_WibbleOffset;
extern int32_t g_WibbleTable[WIBBLE_SIZE];
extern int32_t g_ShadeTable[WIBBLE_SIZE];
extern int32_t g_RandTable[WIBBLE_SIZE];
extern int32_t g_LsAdder;
extern int32_t g_LsDivider;
extern SHADOW_INFO g_ShadowInfo;

extern int g_ModeLock;

extern int32_t g_NoInputCount;
extern int g_IDelay;
extern int32_t g_IDCount;
extern int32_t g_OptionSelected;

// extern int16_t sample_lut[MAX_SOUND_SAMPLES];
extern int32_t NumSampleInfos;
extern SOUND_SAMPLE_INFO *g_SampleInfos;
extern int16_t g_SampleLUT[MAX_SAMPLES];
// extern SAMPLE_INFO *g_SampleInfos;
extern uint16_t g_MusicTrackFlags[MAX_CD_TRACKS];
extern int32_t g_Sound_MasterVolume;

extern int32_t g_FPSCounter;

extern LARA_INFO g_Lara;
extern ITEM_INFO *g_LaraItem;
extern CAMERA_INFO g_Camera;
extern SAVEGAME_INFO g_SaveGame;
extern int32_t g_SavedGamesCount;
extern int32_t g_SaveCounter;
extern int32_t g_CurrentLevel;
extern uint32_t *g_DemoData;
extern int g_LevelComplete;
extern int g_ResetFlag;
extern int g_ChunkyFlag;
extern int32_t g_OverlayFlag;
extern int32_t g_HeightType;

extern ROOM_INFO *g_RoomInfo;
extern int16_t *g_FloorData;
extern int16_t *g_MeshBase;
extern int16_t **g_Meshes;
extern OBJECT_INFO g_Objects[O_NUMBER_OF];
extern STATIC_INFO g_StaticObjects[STATIC_NUMBER_OF];
extern uint8_t *g_TexturePagePtrs[MAX_TEXTPAGES];
extern int16_t g_RoomCount;
extern int32_t g_LevelItemCount;
extern ITEM_INFO *g_Items;
extern int16_t g_NextItemFree;
extern int16_t g_NextItemActive;
extern FX_INFO *g_Effects;
extern int16_t g_NextFxFree;
extern int16_t g_NextFxActive;
extern int32_t g_NumberBoxes;
extern BOX_INFO *g_Boxes;
extern uint16_t *g_Overlap;
extern int16_t *g_GroundZone[2];
extern int16_t *g_GroundZone2[2];
extern int16_t *g_FlyZone[2];
extern ANIM_STRUCT *g_Anims;
extern ANIM_CHANGE_STRUCT *g_AnimChanges;
extern ANIM_RANGE_STRUCT *g_AnimRanges;
extern int16_t *g_AnimTextureRanges;
extern int16_t *g_AnimCommands;
extern int32_t *g_AnimBones;
extern int16_t *g_AnimFrames;
extern int16_t *g_Cine;
extern int16_t g_NumCineFrames;
extern int16_t g_CineFrame;
extern PHD_3DPOS g_CinePosition;
extern int32_t g_NumberCameras;
extern int32_t g_NumberSoundEffects;
extern OBJECT_VECTOR *g_SoundEffectsTable;
extern int16_t g_RoomsToDraw[MAX_ROOMS_TO_DRAW];
extern int16_t g_RoomsToDrawCount;
extern int g_IsWibbleEffect;
extern int g_IsWaterEffect;
extern int g_IsShadeEffect;

extern int16_t *g_TriggerIndex;
extern int32_t g_FlipTimer;
extern int32_t g_FlipEffect;
extern int32_t g_FlipStatus;
extern int32_t g_FlipMapTable[MAX_FLIP_MAPS];

extern int32_t g_MeshCount;
extern int32_t g_MeshPtrCount;
extern int32_t g_AnimCount;
extern int32_t g_AnimChangeCount;
extern int32_t g_AnimRangeCount;
extern int32_t g_AnimCommandCount;
extern int32_t g_AnimBoneCount;
extern int32_t g_AnimFrameCount;
extern int32_t g_ObjectCount;
extern int32_t g_StaticCount;
extern int32_t g_TextureCount;
extern int32_t g_FloorDataSize;
extern int32_t g_TexturePageCount;
extern int32_t g_AnimTextureRangeCount;
extern int32_t g_SpriteInfoCount;
extern int32_t g_SpriteCount;
extern int32_t g_OverlapCount;

extern REQUEST_INFO g_LoadSaveGameRequester;

extern int32_t g_HealthBarTimer;
extern int16_t g_StoredLaraHealth;

extern int16_t g_InvMode;
extern int32_t g_InvExtraData[8];
extern int16_t g_InvChosen;

extern RESOLUTION g_AvailableResolutions[RESOLUTIONS_SIZE];
/*
typedef struct
{
        GAME_STRING_ID key;
        char *string;
} STRING_DEF;
*/
extern CONFIG g_Config;

#endif
