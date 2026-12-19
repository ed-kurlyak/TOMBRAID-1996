#define USE_SOS_LIBRARY 1
#define DOS32 1
#define WATCOM 1

#include <dos.h> //set get interrupt vector func _dos_getvect _dos_setvect

#include <stdio.h>
#include <conio.h> //inp outp

#include "phd_math.h"
#include "matrix.h"

#include <memory.h>

#include "main.h"
#include "vars.h"
#include "timer.h"
#include "bbuffer.h"
#include "draw.h"
#include "gameflow.h"
#include "init.h"
#include "inv.h"
#include "setup.h"
#include "text.h"
#include "inv.h"
#include "game.h"
#include "screen.h"
#include "input.h"
#include "sound.h"
#include "savegame.h"
#include "cinema.h"
#include "demo.h"
#include <malloc.h>

//--------------------------------

//***************************
// SETUP START
//***************************

// SETUP PART #1 GAME TYPE - TR1/GOLD
int GameType = VER_TR1;
//int GameType = VER_TR1_GOLD;

// SETUP PART #2 CHEATS MODE
// full ammo/medi
int g_CheatsMode = 1;
//int g_CheatsMode = 0;

// SETUP PART #3 SHOW FPS
int g_ShowFPS = 1;
//int g_ShowFPS = 0;

//***************************
// SETUP END
//***************************


/*

TOMB ORIGINAL LEVELS LIST
Level 0 - GYM - GYM.PHD
Level 1 - Caves - LEVEL1.PHD
Level 2 - City of Vilcabamba - LEVEL2.PHD
Level 3 - Lost Valley - LEVEL3A.PHD
Level 4 - Tomb of Qualopec - LEVEL3B.PHD
Level 5 - St Francis' Folly - LEVEL4.PHD
Level 6 - Colosseum - LEVEL5.PHD
Level 7 - Palace Midas - LEVEL6.PHD
Level 8 - The Cistern - LEVEL7A.PHD
Level 9 - Tomb of Tihocan - LEVEL7B.PHD
Level 10 - City of Khamoon - LEVEL8A.PHD
Level 11 - Obelisk of Khamoon - LEVEL8B.PHD
Level 12 - Sanctuary of Scion - LEVEL8C.PHD
Level 13 - Natla's Mines - LEVEL10A.PHD
Level 14 - Atlantis - LEVEL10B.PHD
Level 15 - The Great Pyramid - LEVEL10C.PHD

TOMB GOLD LEVELS LIST
Level 0 - GYM - GYM.PHD
Level 1 - Return to Egypt - EGYPT.PHD
Level 2 - Temple of the Cat - CAT.PHD
Level 3 - Atlantean Stronghold - END.PHD
Level 4 - Hive - END2.PHD

*/


//int g_bWindowClosed = false;
//int g_bFocus = true;

int32_t g_RandControl = 0xD371F947;
int32_t g_RandDraw = 0xD371F947;

/*
int S_SaveSettings()
{
        char KeyBuff[13] = {0};
        char MusicVolume = g_Config.music_volume;
        char SoundVolume = g_Config.sound_volume;

        for (int i = 0; i < INPUT_KEY_NUMBER_OF; i++)
        {
                S_INPUT_KEYCODE Key = S_Input_GetAssignedKeyCode(INPUT_LAYOUT_USER, (INPUT_KEY)i);

                KeyBuff[i] = Key;
        }

        FILE *Fp;

        Fp = fopen("settings.dat", "wb");

        fwrite(KeyBuff, sizeof(char) * 13, 1, Fp);

        fwrite(&MusicVolume, sizeof(char), 1, Fp);
        fwrite(&SoundVolume, sizeof(char), 1, Fp);

        fclose(Fp);

        return 1;
}

int Read_File_settings_dat()
{
        FILE *Fp;

        Fp = fopen("settings.dat", "rb");

        char KeyBuff;
        char MusicVolume;
        char SoundVolume;

        for (int i = 0; i < INPUT_KEY_NUMBER_OF; i++)
        {
                fread(&KeyBuff, sizeof(char), 1, Fp);

                S_Input_AssignKeyCode(INPUT_LAYOUT_USER, (INPUT_KEY)i, KeyBuff);
        }

        fread(&MusicVolume, sizeof(char), 1, Fp);
        g_Config.music_volume = MusicVolume;

        fread(&SoundVolume, sizeof(char), 1, Fp);
        g_Config.sound_volume = SoundVolume;
        Sound_SetMasterVolume(g_Config.sound_volume);

        fclose(Fp);

        return 1;
}

*/

/*

void Exit_message(char* message)
{
        printf(message);
        //здесь должен быть выход из игры exit()
}
*/


int S_SaveSettings()
{
        //пока ничего не записываем
        //return 1;

                FILE* file = fopen("settings.dat", "wb");

                if (!file)
                {
                        return 0;
                }

                // Option_Music_Volume
                fwrite(&g_Config.music_volume, 2, 1, file);

                // dword_C3848 + 2
                fwrite(&g_Config.sound_volume, 2, 1, file);

                // User_Keyboard_Layout
                fwrite(&m_Layout[1], 2, 13, file);

                // Option_Graphics_Val
                fwrite(&Option_Graphics_Val, 4, 1, file);

                // VideoMode_Flag2
                fwrite(&VideoMode_Flag2, 4, 1, file);

                // game_sizer
                fwrite(&game_sizer, 8, 1, file);

                fclose(file);
        

        return 1;
}

int Read_File_settings_dat()
{
        char Option_Music_Volume;
        char Option_Sound_Volume;
        short int User_Keyboard_Layout[13];


        FILE* file = fopen("settings.dat", "rb");

        if (!file)
        {
                return 0;
        }

        // music volume
        fread(&Option_Music_Volume, 2, 1, file);
        g_Config.music_volume = Option_Music_Volume;

        // sound volume
        fread(&Option_Sound_Volume, 2, 1, file);
        g_Config.sound_volume = Option_Sound_Volume;
        Sound_SetMasterVolume(g_Config.sound_volume);

        // 13 keyboard scan codes
        fread(User_Keyboard_Layout, 2, 13, file);

        // graphics option
        fread(&Option_Graphics_Val, 4, 1, file);

        // video mode flag отвечает за установку разрешения экрана игре
		// VideoMode_Flag2 = 0 значит 320x200
		// VideoMode_Flag2 = 1 значит 640x480
        fread(&VideoMode_Flag2, 4, 1, file);
		
        // game_sizer
        fread(&game_sizer, 8, 1, file);

        fclose(file);

        return 1;
}


void S_SeedRandom()
{
        time_t lt = time(0);
        struct tm *tptr = localtime(&lt);
        Random_SeedControl(tptr->tm_sec + 57 * tptr->tm_min + 3543 * tptr->tm_hour);
        Random_SeedDraw(tptr->tm_sec + 43 * tptr->tm_min + 3477 * tptr->tm_hour);
}

void Random_SeedDraw(int32_t seed)
{ 
        g_RandDraw = seed;
}

int32_t Random_GetDraw()
{
        g_RandDraw = 0x41C64E6D * g_RandDraw + 0x3039;
        return (g_RandDraw >> 10) & 0x7FFF;
}

void Random_SeedControl(int32_t seed)
{ 
        g_RandControl = seed;
}

int32_t Random_GetControl()
{
        g_RandControl = 0x41C64E6D * g_RandControl + 0x3039;
        return (g_RandControl >> 10) & 0x7FFF;
}

void Check_CDRom()
{

}

/*

это оригинальный код функции из tomb.exe
ниже мой который я использую

int Run_DPMI_Interrupt_Get_Vesa(uint16_t ax)
{
        //тут мы вызваем int 31h функцию dpmi которой передаем
        //что мы хотим вызвать real mode int 10h
        //mov ax, 300h значит функция 300h dpmi mode int 31h
        //вызвать прерывание из real mode
        //и 0x4F00 это номер функции real mode int 10h 
        
                //50 sizeof Member_Struct_for_INT10
        memset(&Member_Struct_for_INT10, 0, 50);

        //номер функции ax = 4f00
        //Member_Struct_for_INT10.INT_Return_Val = ax;
        Member_Struct_for_INT10.EAX = ax;

        // здесь d32.exe показал ecx равно 8
        //Member_Struct_for_INT10.word_12F678 = 8;
        Member_Struct_for_INT10.FLAGS = 8;

        //Member_Struct_for_INT10.Member_12F660 = VESA_VideoModeParams_PTR;
        Member_Struct_for_INT10.EDI = VESA_VideoModeParams_PTR & 0xFFFF;;

        int temp = VESA_VideoModeParams_PTR >> 4;

        //Member_Struct_for_INT10.numbers_of_paragrafs = temp & 0xF000;
        Member_Struct_for_INT10.ES = temp & 0xF000;

        int* addr = (int*)&Member_Struct_for_INT10;

        __asm
        {
                push es

                mov edi, addr

                mov ax, ds
                mov es, ax

                mov ax, 0300h
                mov bx, 0010h
                xor ecx, ecx

                int 31h

                pop es
        }


        return Member_Struct_for_INT10.EAX; // OK должно быть 0x4F
        //return Member_Struct_for_INT10.INT_Return_Val;
        //return 0x4F;//vesa ok
}

*/

void DPMI_Interrupt_10h(int addr);

#pragma aux DPMI_Interrupt_10h = \
    "push es"       \
    "mov edi, eax"  \
    "mov ax, ds"    \
    "mov es, ax"    \
    "mov ax, 0300h" \
    "mov bx, 0010h" \
    "xor ecx, ecx"  \
    "int 31h"       \
    "pop es"        \
    parm [eax]      \
    modify [eax ebx ecx edx edi esi];

int Run_DPMI_Interrupt_Get_Vesa(uint16_t ax)
{
        memset(&Member_Struct_for_INT10, 0, 50);

        Member_Struct_for_INT10.EAX = ax;
        Member_Struct_for_INT10.FLAGS = 8;
        Member_Struct_for_INT10.EDI = VESA_VideoModeParams_PTR & 0xFFFF;

        int temp = VESA_VideoModeParams_PTR >> 4;
        Member_Struct_for_INT10.ES = temp & 0xF000;

        DPMI_Interrupt_10h((int)& Member_Struct_for_INT10);

        return Member_Struct_for_INT10.EAX;
}


int Get_VESA_BIOS_Information_Block(VBEInfoBlock_VESA_BLOCK* info)
{
        // AX = 0x4F00 (Get VBE Controller Information)
        int ret = Run_DPMI_Interrupt_Get_Vesa(0x4F00);

        // rep movsd (ECX = 16)
        // копирование 64 байт
        memcpy((void*)info, (void*)VESA_VideoModeParams_PTR, 16 * sizeof(uint32_t));
        

        //return 0x4F;
        return ret;
}


void Get_Video_Modes_List()
{
        //VBEInfoBlock_VESA_BLOCK vesa_info;

        int res = Get_VESA_BIOS_Information_Block(&vesa_info);

        //VESA return status from INT OK = 4F
        if (res != 0x4F)
        {
                return;
        }

        if (vesa_info.Signature != 0x41534556)
        {
                return;
        }




                uint32_t far_ptr = (uint32_t)vesa_info.Video_Modes_List;

        if (far_ptr == 0)
        {
                return;
        }
        
        uint32_t ecx = far_ptr;
        uint32_t eax = far_ptr;

        ecx >>= 12;
        eax &= 0xFFFF;

        ecx &= 0xFFFF0;

        ecx += eax;

        uint16_t* modes = (uint16_t*)(ecx);

        if (modes[0] == 0xFFFF)
        {
                return;
        }

        for (int mode_index = 0; modes[mode_index] != 0xFFFF; mode_index++)
        {
                uint16_t mode = modes[mode_index];

                for (int i = 0; i < 24; i++)
                {
                        if (mode == TR_V_Mode_list[i].mode_id)
                        {
                                TR_V_Mode_list[i].Supported_VideoMode_Flag = 1;
                                break;
                        }
                }
        }
}

void Copy_VGA_Screen_To_Buff(uint8_t* buffer)
{
	// Настройка Sequencer: Memory Mode
	outp(0x3C4, 0x04);
	outp(0x3C5, 0x06);

	// Настройка Graphics Controller: Read Map Select
	outp(0x3CE, 0x04);
	outp(0x3CF, 0x02);

	// Настройка Graphics Controller: Mode
	outp(0x3CE, 0x05);
	outp(0x3CF, 0x00);

	// Настройка Graphics Controller: Miscellaneous
	outp(0x3CE, 0x06);
	outp(0x3CF, 0x05);

	uint8_t* video_memory = (uint8_t*)0xA0000L;
	//char* video_buffer = (char*)0xA0000L;

	// Копирование 256 блоков по 16 байт.
	// Из видеопамяти читается по 32 байта за итерацию.
	for (int i = 0; i < 256; i++)
	{
		uint32_t* src = (uint32_t*)(video_memory + i * 32);
		uint32_t* dst = (uint32_t*)(buffer + i * 16);

		dst[0] = src[0];
		dst[1] = src[1];
		dst[2] = src[2];
		dst[3] = src[3];
	}

	// Восстановление Sequencer: Memory Mode
	outp(0x3C4, 0x04);
	outp(0x3C5, 0x03);

	// Восстановление Graphics Controller: Read Map Select
	outp(0x3CE, 0x04);
	outp(0x3CF, 0x00);

	// Восстановление Graphics Controller: Mode
	outp(0x3CE, 0x05);
	outp(0x3CF, 0x10);

	// Восстановление Graphics Controller: Miscellaneous
	outp(0x3CE, 0x06);

	uint8_t EGA_Switches = *(uint8_t*)0x487;
	
	uint8_t gc_value = (EGA_Switches & 2) ? 0x0A : 0x0E;

	outp(0x3CF, gc_value);
}


#define VGA_INPUT_STATUS_1   0x3DA
#define VGA_VSYNC_MASK 0x08

void Wait_For_Vsync()
{
        while (inp(VGA_INPUT_STATUS_1) & VGA_VSYNC_MASK)
        {
        }
        while (!(inp(VGA_INPUT_STATUS_1) & VGA_VSYNC_MASK))
        {
        }
}

void Copy_Buffer_To_VGA_Screen(uint8_t* buffer)
{
	// Настройка Sequencer: Map Mask
	outp(0x3C4, 0x02);
	outp(0x3C5, 0x04);

	// Настройка Sequencer: Memory Mode
	outp(0x3C4, 0x04);
	outp(0x3C5, 0x06);

	// Настройка Graphics Controller: Enable Set/Reset
	outp(0x3CE, 0x01);
	outp(0x3CF, 0x00);

	// Настройка Graphics Controller: Mode
	outp(0x3CE, 0x05);
	outp(0x3CF, 0x00);

	// Настройка Graphics Controller: Miscellaneous
	outp(0x3CE, 0x06);
	outp(0x3CF, 0x05);

	// Настройка Graphics Controller: Bit Mask
	outp(0x3CE, 0x08);
	outp(0x3CF, 0xFF);

	uint8_t* video_memory = (uint8_t*)0xA0000;

	// Копирование 256 блоков по 16 байт.
	// Из RAM читается 16 байт, в видеопамять записывается 32 байта.
	for (int i = 0; i < 256; i++)
	{
		uint32_t* src = (uint32_t*)(buffer + i * 16);
		uint32_t* dst = (uint32_t*)(video_memory + i * 32);

		dst[0] = src[0];
		dst[1] = src[1];
		dst[2] = src[2];
		dst[3] = src[3];
	}

	// Восстановление Sequencer: Map Mask
	outp(0x3C4, 0x02);
	outp(0x3C5, 0x03);

	// Восстановление Sequencer: Memory Mode
	outp(0x3C4, 0x04);
	outp(0x3C5, 0x03);

	// Восстановление Graphics Controller: Mode
	outp(0x3CE, 0x05);
	outp(0x3CF, 0x10);

	// Восстановление Graphics Controller: Miscellaneous
	outp(0x3CE, 0x06);

	uint8_t EGA_Switches = *(uint8_t*)0x487;
	uint8_t gc_value = (EGA_Switches & 2) ? 0x0A : 0x0E;

	outp(0x3CF, gc_value);
}



unsigned long Allocate_Real_Mode_Buffer(unsigned int size)
{
        union REGS regs;

        // Округляем размер до количества параграфов (16 байт)
        // int386 принимает размер в параграфах
        unsigned long paragraphs = (size + 0x0F) >> 4;

        // DPMI function 0100h - Allocate DOS Memory
        regs.w.ax = 0x0100;
        regs.w.bx = (unsigned short)paragraphs;

        // Вызываем INT 31h
        int386(0x31, &regs, &regs);

        // Проверяем статус
        if (regs.w.cflag)
        {
			Error_MSG();
        }

        // При успехе:
        // regs.w.ax = Real Mode Segment Address
        // regs.w.dx = Protected Mode Selector

        // Поиск свободной записи
        int index = 0;
        int offset = 0;

        if (Mem_Manager_Array_8_bytes_256[0].block_Protected_Mode_Selector != 0)
        {
                while (offset < 32)
                {
                        offset += 1;
                        index++;

                        if (offset >= 32)
                        {
                                break;
                        }

                        if (Mem_Manager_Array_8_bytes_256[offset].block_Protected_Mode_Selector == 0)
                        {
                                break;
                        }
                }
        }

        if (index >= 0x20)
        {
                Error_MSG();
        }

        // Регистрация выделенного блока
        Mem_Manager_Array_8_bytes_256[index].block_Protected_Mode_Selector = regs.w.dx;

        Mem_Manager_Array_8_bytes_256[index].block_Real_Mode_Segment = regs.w.ax;

        Mem_Manager_Array_8_bytes_256[index].block_Size = size;

        // функция возвращает адрес block_Real_Mode_Segment
        // сначала расширяем до unsigned long замем сдвиг на 4
        // сегмент умножаем на 16 (свдиг на 4) получаем linear address
        return ((unsigned long)regs.w.ax << 4);
}


void Initialize_Stuff(Video_Description* v_desc, int val_sound)
{
    unsigned char* buffer;
    uint32_t size;
    uint8_t* begin;
    uint8_t* end;
    uint8_t* ptr;
    int indx;
    unsigned int edx;
    int ret;
    unsigned int eax;

    int Sound_Flag = val_sound; // val_sound = 5

        //доработать этот код !!!
        

    offset_vid_desc = v_desc;

    Sound_game_flag_val5 = val_sound;
        

	v_desc->BackBuffer_for_3d_game = 0;
        
        
    curr_video_mode_3_text_mode = Get_Current_Video_Mode();


    if (curr_video_mode_3_text_mode == 3)
    {
		font_info_HEIGHT = Get_Font_Height_INT10h();
    }

                //tomb.exe вызов тут
    //sosTIMERInitSystem(_TIMER_DOS_RATE, _SOS_DEBUG_NORMAL);
        //sosTIMERInitSystem(0xFF00, 0); мой аналог вызова, как в tomb.exe

    HMI_Setup_Sound(Sound_Flag);

    if (Sound_Flag & 4)
    {
        SetupCDSystem();
    }

	//------------------------------------------------

	if (curr_video_mode_3_text_mode == 3)
	{

		uint8_t* screen_buffer = (uint8_t*)malloc(0x1000);

		Copy_VGA_Screen_To_Buff(screen_buffer);

		uint8_t* buffer_end = screen_buffer + 0x1000;

		int counter = 0;

		while (counter < 8)
		{
			uint8_t* ptr = screen_buffer;

			if (ptr < buffer_end)
			{
				while (ptr < buffer_end)
				{
					*ptr <<= 1;
					ptr++;

					*ptr >>= 1;
					ptr++;
				}
			}

			Wait_For_Vsync();
			Wait_For_Vsync();
			Wait_For_Vsync();

			counter++;

			Copy_Buffer_To_VGA_Screen(screen_buffer);
		}

		free(screen_buffer);
	}



	//------------------------------------------------



        VESA_VideoModeParams_PTR = Allocate_Real_Mode_Buffer(0x100);
        Get_Video_Modes_List();
    Set_Video_Mode_And_Allocate_Vid_Buff(v_desc);


        
        //установка прерывания для Ctrl+C и Ctrl+Break
    DOS_Interrupt_Handler_Register(1, 0);

        //установка прерывания для критических ошибок MS-DOS
    DOS_Interrupt_Handler_Register(1, 1);

        //установка прерывания для клавиатуры в игре
        //это функция Keyboard_Interrupt_Proc
    DOS_Interrupt_Handler_Register(1, 2);
        

         //доработать этот код
/*

    if (Sound_Flag & 0x08)
    {
        goto label3;
    }


    edx = 1;

    do {

        ret = joyGetPos(edx);

        if (ret == 0)
            goto label4;

        Unk_Var |= edx;

    label4:

        edx <<= 1;

    } while (edx != 0x10);

    eax = Unk_Var & 3;

    if (eax == 3)
    {
        eax = 1;
    }
    else
    {
        eax = 0;
    }

    Unk_Var1 = eax;
    Unk_Var2 = 0;

    Game_Input_Out_Ports_2();

    goto label5;


label3:

    Unk_Var1 = 0;

label5:

    Unk_Var3 = 1;

        */

        // счетчики кадров игры
    Frame_Counter = 0;
    Prev_Frame_Counter = 0;

    // регистрируем новый таймер частота 60 тиков в сек
    // функция таймера TickerIncrementFunc
    // хендл на таймер для управления таймером G_timerHandle
    sosTIMERRegisterEvent(60, TickerIncrementFunc, &G_timerHandle);
}


int Check_Sound_Variable()
{
        if (Sound_Enabled_Var1 == 0)
        {
                return -1;
        }

        return (int)&sDIGIDriver;
}

void Initialize_Game()
{

        int val_sound;

        S_SeedRandom();
        Check_CDRom();


        /*
        до этого состояние такое
        VideoMode_Flag1 = 0;
        VideoMode_Flag2 = 0;
        */

        if (VideoMode_Flag1 == 0)
        {
                // после старта выбирается эта ветка 320х200
                vid_desc.Screen_Width = 320;
                vid_desc.Screen_Height = 200;
        }
        else
        {
                vid_desc.Screen_Width = 640;
                vid_desc.Screen_Height = 480;
        }

        vid_desc.xoff = 0;
        vid_desc.yoff = 0;

        // тут тоже 320х200
        vid_desc.Scaled_Screen_Width = vid_desc.Screen_Width;
        vid_desc.Scaled_Screen_Height = vid_desc.Screen_Height;

        /*
        до этого состояние такое
        m_SoundIsActive = 1;
        */

        if (m_SoundIsActive != 0)
        {
                // то есть выбирается эта ветка
                val_sound = 5;
        }
        else
        {
                val_sound = 7;
        }

        Initialize_Stuff(&vid_desc, val_sound); //val_sound = 5

        int ret = Check_Sound_Variable();

        if (ret == -1)
        {
                m_SoundIsActive = 0;
        }

        CalcWibbleTable();
        //g_Malloc_Size = 0x380000; original code tomb.exe
        g_Malloc_Size = 0x380000 * 2; //my code * 2
}

void phd_InitWindow(int x, int y, int width, int height, int nearz, int farz,
                                        int view_angle, int scrwidth, int scrheight,
                                        unsigned char *BackBuff)
{

        char* winptr;

        // Вычисляем адрес начала окна в Back Buffer
		winptr = ((char*)BackBuff + y * scrwidth + x);

        g_PhdWinxmax = width - 1;  // Maximum Window X coord
        g_PhdWinymax = height - 1; // Maximum Window Y coord

                // Размеры окна
        phd_winwidth = width;
        phd_winheight = height;

        // Центр экрана
        Center_X_Screen = width / 2;
        Center_Y_Screen = height / 2;

        // Размеры исходного изображения
        phd_scrwidth = scrwidth;
        phd_scrheight = scrheight; //нигде не используется


        // Параметры Z-буфера / глубины
        // доработать!!!
        
        Z_Near = nearz << 14;
        Z_Far = farz << 14;
        Z_Far_original = farz;

        // Указатель на окно
        phd_winptr_my = (unsigned char*) winptr;


        // Вычисление перспективы
        int angle = view_angle * 0x5B; //0x5B это 91 в десятичной что значит 182 поделить на 2 (65536 / 360 = 182)

        int cos_value = phd_cos(angle);

		
		//ниже оригинальный код
		//cos_value *= Center_X_Screen;
		//ниже мой код для widescreen надо заменить на Center_Y_Screen
		cos_value *= Center_Y_Screen;

        int sin_value = phd_sin(angle);

        g_PhdPersp = cos_value / sin_value;

        // Границы окна
        g_PhdLeft = 0;
        g_PhdTop = 0;
        g_PhdRight = g_PhdWinxmax;
        g_PhdBottom = g_PhdWinymax;

        // Указатель на матрицу преобразования
        g_PhdMatrixPtr = &m_MatrixStack[0];
}




int LoadTitle()
{
        
        Text_Init();

                ApplyResolution(1.0, 1);

				Load_Picture("data\\titleh");

                g_NoInputCount = 0;

                if (Bool_Level_Loaded == 0)
                {
                    if (InitialiseLevel(0x14) == 0)  // 0x14 = title.phd level #20
                    {
                            return 0x180;   //384 десятичное GF_EXIT_GAME
                    }

					Bool_Level_Loaded = 1;
                }
                else
                {
					Music_PlayLooped(2);
                }

                                Display_Inventory(INV_TITLE_MODE);

								S_FadeToBlack();

                if (g_ResetFlag != 0)
                {
                        g_ResetFlag = 0;
                        return 0xC0;    //192 = GF_START_DEMO
                }

                if (g_InvChosen == O_PHOTO_OPTION)
                {
                        return GF_START_GAME | g_GameFlow.gym_level_num;
                }

                if (g_InvChosen != O_PASSPORT_OPTION)
                {
                        return 0x180;   //384 десятичное GF_EXIT_GAME
                }

                // g_InvExtraData[0] - это номер страницы паспорта
                // g_InvExtraData[1] - это номер уровня который будет загружаться

                // страница 0: load game
                if (g_InvExtraData[0] == 0)
                {
                        S_LoadGame(&g_SaveGame, g_InvExtraData[1]);

                        return 0x15;    //0x15 = 21d = saved level
                }

                if (g_InvExtraData[0] == 1)
                {
                        // страница 1: new game
                        InitialiseStartInfo();
                        return GF_START_GAME | g_GameFlow.first_level_num;
                }

                return 0x180;   //384 десятичное GF_EXIT_GAME
                
}








//0x000–0x0FF > состояние клавиш (256 сканкодов)
//0x100–0x13F > буфер нажатий (64 байта)
//0x140       > head (позиция записи)
//0x142       > размер буфера
//0x143       > состояние extended-префикса
//0x144       > последний сканкод
//0x145       > количество зажатых клавиш

//cseg01:0004A84C     Keyboard_Proc   proc near Tomb Raider 1

//void (_interrupt _far* Old_Key_Isr)(); // holds old keyboard interrupt handler

//void _interrupt _far Keyboard_Interrupt_Proc(void);


//void  _interrupt _far Keyboard_Interrupt_Proc()
void __interrupt far Keyboard_Interrupt_Proc(void)

//void  Keyboard_Interrupt_Proc()
{
                static int ch = 0;
                                unsigned char key_scan_code;
        
        key_scan_code = inp(0x60);

        unsigned char key_stat = Keys_States_Array[0x143];
           
        if (key_stat != 0)
        {
                goto extended_mode;
        }

        key_stat++;

        if (key_scan_code == 0xE0)
        {
                //key_stat для 0xE0 равно 1
                goto set_extended;
        }

        key_stat++;

        if (key_scan_code == 0xE1)
        {
                //key_stat для 0xE0 равно 2
                goto set_extended;
        }

        if (key_scan_code & 0x80)
        {
                goto key_release;
        }


                key_stat = Keys_States_Array[key_scan_code];


        if (key_stat == 0)
        {
                Keys_States_Array[0x145]++; // counter
                Keys_States_Array[key_scan_code] = 1;
                                


        }

                key_stat = 0;

        goto finish;

key_release:

        key_scan_code &= 0x7F;

                key_stat = Keys_States_Array[key_scan_code];

        if (key_stat != 0)
        {
                Keys_States_Array[0x145]--;
                Keys_States_Array[key_scan_code] = 0;
        }

                key_stat = 0;

        goto finish;

                
                /*
extended_mode:

        key_stat--;
                
        if (key_stat == 0)
        {
                if ((key_scan_code & 0x80) == 0)
                {
                        key_scan_code |= 0x80;

                                                key_stat |= Keys_States_Array[key_scan_code];

                                if (key_stat == 0)
                                {
                                                                                key_stat++;
                                        Keys_States_Array[0x145]++;
                                        Keys_States_Array[key_scan_code] = key_stat;

                                }
                }
                else
                {

                                        key_stat |= Keys_States_Array[key_scan_code];

                                if (key_stat == 0)
                                {
                                                                        goto set_extended;
                                }

                        Keys_States_Array[0x145]--;
                        Keys_States_Array[key_scan_code] = 0;
                }

                goto zero_state;
        }
                */
                
extended_mode:

        key_stat--;
                
        if (key_stat == 0)
        {
                if ((key_scan_code & 0x80) == 0)
                {
                        key_scan_code |= 0x80;

                                                key_stat |= Keys_States_Array[key_scan_code];

                        if (key_stat == 0)
                        {
                                key_stat++;
                                Keys_States_Array[0x145]++;
                                Keys_States_Array[key_scan_code] = key_stat;

                        }
                }
                else
                {

                        key_stat |= Keys_States_Array[key_scan_code];

                        if (key_stat == 0)
                        {
                            goto set_extended;
                        }

                        Keys_States_Array[0x145]--;
                        Keys_States_Array[key_scan_code] = 0;
                }

                goto zero_state;
        }
                

        key_stat += 2;

        if (key_stat == 3)
        {
                goto set_extended;
        }

        ch++;

        if (key_scan_code != 0x45)
        {
                goto zero_state;
        }

                key_stat = Keys_States_Array[0x0C5];
                
                if (key_stat == 0)
                {
                                                key_stat++;
                        Keys_States_Array[0x145]++;
                        Keys_States_Array[0x0C5] = key_stat;
                }
                else
                {
                        Keys_States_Array[0x145]--;
                        Keys_States_Array[0x0C5] = 0;
                }
                                
zero_state:

                                key_stat = 0;

set_extended:

                Keys_States_Array[0x143] = key_stat;


finish:
                                /*
        if (ch | key_state == 0 && (key_scan_code & 0x80) == 0 && key_scan_code != 0xAA)
        {
                uint8_t idx = Keys_States_Array[0x142];

                if (idx != 0x40)
                {
                        idx++;

                                                key_state = key_scan_code;

                        uint8_t head = Keys_States_Array[0x140];

                        Keys_States_Array[0x144] = key_state;
                        Keys_States_Array[0x142] = idx;

                        Keys_States_Array[head + 0x100] = key_state;

                        head++;
                        head &= 0x3F;

                        Keys_States_Array[0x140] = head;
                }
        }
                */
                
        // EOI (end of interrupt)
                outp(0x20, 0x20);

}

void* Load_File(const char* filename, void* mem_file_pointer, int flags)
{
	FILE* file = fopen(filename, "rb");

	if (!file)
	{
		if (flags & 1)
			return 0;

		// Cannot find file '%s'

		char message[256];
		sprintf(message, "Cannot find file '%s'", filename);
		On_Game_Exit2(message);
		//return 0;
	}

	if (fseek(file, 0, SEEK_END) != 0)
	{
		fclose(file);
		return 0;
	}

	int file_size = ftell(file);

	if (file_size == -1)
	{
		char message[256];
		sprintf(message, "File '%s'", filename);
		On_Game_Exit2(message);

		//fclose(file);
		return 0;
	}

	if (fseek(file, 0, SEEK_SET) != 0)
	{
		fclose(file);
		return 0;
	}

	void* buffer = mem_file_pointer;

	if (!buffer)
	{
		buffer = malloc(file_size);

		if (!buffer)
		{
			On_Game_Exit3();
			//fclose(file);
			//return 0;
		}
	}

	if (fread(buffer, file_size, 1, file) != 1)
	{
		fclose(file);

		char message[256];
		sprintf(message, "File '%s'", filename);
		On_Game_Exit2(message);
		
	}
	
	picture_file_size = file_size;

	return buffer;
}

int Draw_Picture_To_Backbuffer(void* mem, uint8_t* picture)
{
	uint8_t* info = (uint8_t*)mem;
	uint8_t* pcx = picture;

	// Проверка заголовка PCX
	if (pcx[0] != 10 || pcx[1] < 5 || pcx[2] != 1 || pcx[3] != 8 || pcx[2] != pcx[0x41])
		return 0;

	// Получаем размеры изображения
	uint16_t width = *(uint16_t*)(pcx + 8) - *(uint16_t*)(pcx + 4) + 1;
	uint16_t height = *(uint16_t*)(pcx + 10) - *(uint16_t*)(pcx + 6) + 1;

	/*
	info на стеке в tomb.exe
	// Записываем размеры в структуру
	*(uint16_t*)(info + 3) = width;
	*(uint16_t*)(info + 5) = height;
	*/

	if (!width || !height)
		return 0;

	// Количество пикселей
	int pixel_count = width * height;


	// Начало RLE-данных после заголовка PCX (128 байт)
	uint8_t* src = pcx + 0x80;

	// Начало видеобуфера
	uint8_t* dst = vid_desc.BackBuffer_for_3d_game;

	// Распаковка PCX RLE
	while (pixel_count > 1)
	{
		uint8_t value = *src++;

		if ((value & 0xC0) == 0xC0)
		{
			int count = value & 0x3F;
			value = *src++;

			while (count-- > 0)
			{
				*dst++ = value;
				pixel_count--;
			}
		}
		else
		{
			*dst++ = value;
			pixel_count--;
		}
	}

	// Палитра находится в последних 768 байтах файла
	uint8_t* palette = picture + picture_file_size - 0x300;

	// Преобразование 8-битной палитры в 6-битную
	for (int i = 0; i < 0x300; i++)
	{
		GameNormalPalette[i] = palette[i] >> 2;	// поделить на 4 нужно для палитры 0-63
	}

	return 1;
}

void Load_Picture(const char* pictureFileName)
{
	char fileName[0x78];

	strcpy(fileName, pictureFileName);

	strcat(fileName, (const char*)pcx_string);

	//у нас загружается игра не с CDROM
	//Compose_Path(fileName, Buffer_for_load_pictures);

	void* picture = Load_File(fileName, Buffer_for_load_pictures, 0);

	Draw_Picture_To_Backbuffer((void*)0, (uint8_t*)picture);
}



/*

оригинальный вариант функции из tomb.exe
а тот который использую ниже под этой функцией

void Write_Colors_To_Palette(const uint8_t* palette, uint8_t startIndex, uint32_t colorCount)
{
        Wait_For_Vsync();

        uint32_t componentCount = colorCount * 3;

        __asm
        {
                mov dx, 0x3C8
                mov al, startIndex
                out dx, al

                inc dx

                mov esi, palette
                mov ecx, componentCount

                WriteLoop :

                mov al, [esi]
                        out dx, al

                        inc esi
                        dec ecx
                        jnz WriteLoop
        }
}
*/

void Write_Colors_To_Palette(const uint8_t* palette, uint8_t startIndex, uint32_t colorCount)
{
        Wait_For_Vsync();

        outp(0x3C8, startIndex);

        uint32_t componentCount = colorCount * 3;

        for (uint32_t i = 0; i < componentCount; i++)
        {
                outp(0x3C9, palette[i]);
        }
}

#include <stdio.h> //для отладки fopen

void Palette_Transition_Func()
{
        // Проверяем, активен ли переход.
        

        if ((Palette_Flag & 1) == 0)
        {
                return;
        }

                /*
                Write_Colors_To_Palette(target_palette, 0, 256);

                Palette_Flag = 0;

                Flag_Modify_Palette = 1;

                return;
                */
        // Уменьшаем оставшееся значение перехода.

        val_max_curr_palette_16128 -= val_step_palette_268;

        // Проверяем, завершился ли переход.

        if (val_max_curr_palette_16128 < 0)
        {
                // Копируем целевую палитру в source_palette
                // и intermediate_palette.

                for (int i = 0; i < 0x300; i += 1)
                {
					source_palette[i] = target_palette[i];
					intermediate_palette[i] = target_palette[i];
				}

                // Завершаем переход.
				Palette_Flag = 0;
                Flag_Modify_Palette = 1;
        }

        // Записываем intermediate_palette
        // в аппаратную палитру VGA.

		Write_Colors_To_Palette(intermediate_palette, 0, 256);

        // Если переход завершён, выходим.

        if ((Palette_Flag & 1) == 0)
        {
                return;
        }

		/*
        // Вычисляем пройденное расстояние.
        //16128 == 0x3F00
        uint32_t progress =     0x3F00 - val_max_curr_palette_16128;

        // Аналог test bh, bh.
        // Проверяем старший байт младшего слова EBX.

        // программа не пересчитывает промежуточную палитру, пока progress меньше 256
        if ((progress & 0xFF00) == 0)
        {
                return;
        }

        // Аналог shr bx, 6.
        // Получаем коэффициент перехода.

        uint16_t coefficient = (uint16_t)(progress >> 6);
		*/

		uint32_t progress = 0x3F00 - val_max_curr_palette_16128;

		if ((progress & 0xFF00) == 0)
		{
			return;
		}

		uint16_t bx = (uint16_t)progress;
		bx >>= 6;

		uint16_t coefficient = bx;

        // Разрешаем копирование intermediate_palette
        // в source_palette при следующем вызове Prepare.

        Flag_Modify_Palette = 0;

        // Перебираем все 768 RGB-компонентов.

        for (int i = 0; i < 0x300; i++)
        {
                // AL = target_palette[i]

                uint8_t target = target_palette[i];

                // DL = source_palette[i]

                uint8_t source = source_palette[i];

				
				/*
                // SUB EAX, EDX.
                // Разница между целевым и исходным компонентом.

                int16_t difference = (int16_t)(target) - (int16_t)(source);

                // IMUL BX.
                //
                // В оригинале используется 16-битное умножение:
                // AX * BX -> DX:AX.
                //
                // Нас интересуют младшие 16 бит результата.

                uint16_t product = (uint16_t)(difference * (int16_t)(coefficient));

                // AH = старший байт AX.

                uint8_t delta = (uint8_t)(product >> 8);

                // ADD AH, [EDI].
                //
                // Прибавляем исходный компонент.
                // Результат сохраняется в промежуточную палитру.

                intermediate_palette[i] = (uint8_t)(source + delta);

				*/

				/*

				int16_t difference = (int16_t)target - (int16_t)source;

				int32_t product = (int32_t)difference * (int32_t)coefficient;

				uint16_t ax = (uint16_t)product;

				uint8_t delta = (uint8_t)(ax >> 8);

				intermediate_palette[i] = (uint8_t)(source + delta);
				*/

				int16_t difference = (int16_t)target - (int16_t)source;

				int32_t product = difference * (int16_t)coefficient;

				uint16_t ax = (uint16_t)product;

				uint8_t delta = (uint8_t)(ax >> 8);

				intermediate_palette[i] = (uint8_t)(source + delta);
        }
}




void Prepare_Palette_Transition(uint32_t duration, uint8_t* target)
{
	/*
#include <stdio.h> //для отладки fopen


	FILE* fp2;
	fp2 = fopen("log.txt", "at");
	fprintf(fp2, "Palette_Flag %d\n", Palette_Flag);
	fclose(fp2);
	*/
	


        // EBX = duration

        //Flag_Modify_Palette сначала == 0

        if (Flag_Modify_Palette == 0)
        {
                // Копируем 768 байт из intermediate_palette
                // в source_palette.

                memcpy(source_palette, intermediate_palette, 0x300);
       }

        // Сохраняем адрес целевой палитры.

        target_palette = target;

        // EAX = 0x3F00
        // EDX = 0

        val_step_palette_268 = 0x3F00 / duration;

        // Начальное значение перехода.

        val_max_curr_palette_16128 = 0x3F00;

        // Активируем переход.
        Palette_Flag = 1;
}




void Wait_Picture_Palette_Transition()
{
        if (Palette_Flag == 0)
        {
                return;
        }

        while (Palette_Flag != 0)
        {
        }
}

void My_Setup_Game()
{
        
        // GS_CONTROL_DEFAULT_KEYS
        g_Config.input.layout = INPUT_LAYOUT_DEFAULT;
        g_GameFlow.gym_level_num = 0;
        g_GameFlow.first_level_num = 1;

        if (GameType == VER_TR1)
        {
                g_GameFlow.title_level_num = 20;
                g_GameFlow.level_count = 22;
                g_GameFlow.last_level_num = 15;
        }
        else if (GameType == VER_TR1_GOLD)
        {
                g_GameFlow.title_level_num = 5;
                g_GameFlow.level_count = 4;
                g_GameFlow.last_level_num = 4;
        }

        g_Config.render_flags.fps_counter = 1;
        g_Config.enable_enemy_healthbar = 1;
        g_Config.ui.bar_scale = 1.0f;
        g_Config.ui.text_scale = 1.0f;
		//g_Config.enemy_healthbar_location = T1M_BL_BOTTOM_LEFT;
		//g_Config.enemy_healthbar_color = 2;
        //g_Config.healthbar_location = T1M_BL_TOP_LEFT;
		//g_Config.healthbar_color = 3;
        //g_Config.airbar_location = T1M_BL_TOP_RIGHT;
        //g_Config.airbar_color = 1;

		//init gameflow
		//Init_GameFlow();

		sprintf(&g_GameFlow.strings[GS_HEADING_INVENTORY][0], "%s", "INVENTORY");
		sprintf(&g_GameFlow.strings[GS_HEADING_GAME_OVER][0], "%s", "GAME OVER");
		sprintf(&g_GameFlow.strings[GS_HEADING_OPTION][0], "%s", "OPTION");
		sprintf(&g_GameFlow.strings[GS_HEADING_ITEMS][0], "%s", "ITEMS");

		sprintf(&g_GameFlow.strings[GS_PASSPORT_SELECT_LEVEL][0], "%s", "Select Level");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_SELECT_MODE][0], "%s", "Select Mode");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_MODE_NEW_GAME][0], "%s", "New Game");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_MODE_NEW_GAME_PLUS][0], "%s", "New Game+");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_MODE_NEW_GAME_JP][0], "%s", "Japanese NG");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_MODE_NEW_GAME_JP_PLUS][0], "%s", "Japanese NG+");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_NEW_GAME][0], "%s", "New Game");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_LOAD_GAME][0], "%s", "Load Game");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_SAVE_GAME][0], "%s", "Save Game");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_EXIT_GAME][0], "%s", "Exit Game");
		sprintf(&g_GameFlow.strings[GS_PASSPORT_EXIT_TO_TITLE][0], "%s", "Exit to Title");
		sprintf(&g_GameFlow.strings[GS_DETAIL_SELECT_DETAIL][0], "%s", "Select Detail");
		sprintf(&g_GameFlow.strings[GS_DETAIL_LEVEL_HIGH][0], "%s", "High");
		sprintf(&g_GameFlow.strings[GS_DETAIL_LEVEL_MEDIUM][0], "%s", "Medium");
		sprintf(&g_GameFlow.strings[GS_DETAIL_LEVEL_LOW][0], "%s", "Low");
		sprintf(&g_GameFlow.strings[GS_DETAIL_PERSPECTIVE_FMT][0], "%s", "Perspective     %s");
		sprintf(&g_GameFlow.strings[GS_DETAIL_BILINEAR_FMT][0], "%s", "Bilinear        %s");
		sprintf(&g_GameFlow.strings[GS_DETAIL_BRIGHTNESS_FMT][0], "%s", "Brightness      %.1f");
		sprintf(&g_GameFlow.strings[GS_DETAIL_UI_TEXT_SCALE_FMT][0], "%s", "UI text scale   %.1f");
		sprintf(&g_GameFlow.strings[GS_DETAIL_UI_BAR_SCALE_FMT][0], "%s", "UI bar scale    %.1f");
		sprintf(&g_GameFlow.strings[GS_DETAIL_VIDEO_MODE_FMT][0], "%s", "Game Video Mode %s");
		sprintf(&g_GameFlow.strings[GS_SOUND_SET_VOLUMES][0], "%s", "Set Volumes");
		sprintf(&g_GameFlow.strings[GS_CONTROL_DEFAULT_KEYS][0], "%s", "Default Keys");
		sprintf(&g_GameFlow.strings[GS_CONTROL_USER_KEYS][0], "%s", "User Keys");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_RUN][0], "%s", "Run");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_BACK][0], "%s", "Back");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_LEFT][0], "%s", "Left");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_RIGHT][0], "%s", "Right");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_STEP_LEFT][0], "%s", "Step Left");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_STEP_RIGHT][0], "%s", "Step Right");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_WALK][0], "%s", "Walk");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_JUMP][0], "%s", "Jump");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_ACTION][0], "%s", "Action");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_DRAW_WEAPON][0], "%s", "Draw Weapon");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_LOOK][0], "%s", "Look");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_ROLL][0], "%s", "Roll");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_INVENTORY][0], "%s", "Inventory");
		//sprintf(&g_GameFlow.strings[GS_KEYMAP_PAUSE][0], "%s", "Pause");
		//sprintf(&g_GameFlow.strings[GS_KEYMAP_FLY_CHEAT][0], "%s", "Fly cheat");
		//sprintf(&g_GameFlow.strings[GS_KEYMAP_ITEM_CHEAT][0], "%s", "Item cheat");
		//sprintf(&g_GameFlow.strings[GS_KEYMAP_LEVEL_SKIP_CHEAT][0], "%s", "Level skip");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_CAMERA_UP][0], "%s", "Camera Up");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_CAMERA_DOWN][0], "%s", "Camera Down");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_CAMERA_LEFT][0], "%s", "Camera Left");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_CAMERA_RIGHT][0], "%s", "Camera Right");
		sprintf(&g_GameFlow.strings[GS_KEYMAP_CAMERA_RESET][0], "%s", "Reset Camera");
		sprintf(&g_GameFlow.strings[GS_STATS_TIME_TAKEN_FMT][0], "%s", "TIME TAKEN %s");
		sprintf(&g_GameFlow.strings[GS_STATS_SECRETS_FMT][0], "%s", "SECRETS %d OF %d");
		sprintf(&g_GameFlow.strings[GS_STATS_PICKUPS_FMT][0], "%s", "PICKUPS %d");
		sprintf(&g_GameFlow.strings[GS_STATS_KILLS_FMT][0], "%s", "KILLS %d");
		sprintf(&g_GameFlow.strings[GS_PAUSE_PAUSED][0], "%s", "Paused");
		sprintf(&g_GameFlow.strings[GS_PAUSE_EXIT_TO_TITLE][0], "%s", "Exit to title?");
		sprintf(&g_GameFlow.strings[GS_PAUSE_CONTINUE][0], "%s", "Continue");
		sprintf(&g_GameFlow.strings[GS_PAUSE_QUIT][0], "%s", "Quit");
		sprintf(&g_GameFlow.strings[GS_PAUSE_ARE_YOU_SURE][0], "%s", "Are you sure?");
		sprintf(&g_GameFlow.strings[GS_PAUSE_YES][0], "%s", "Yes");
		sprintf(&g_GameFlow.strings[GS_PAUSE_NO][0], "%s", "No");
		sprintf(&g_GameFlow.strings[GS_MISC_ON][0], "%s", "On");
		sprintf(&g_GameFlow.strings[GS_MISC_OFF][0], "%s", "Off");
		sprintf(&g_GameFlow.strings[GS_MISC_EMPTY_SLOT_FMT][0], "%s", "- EMPTY SLOT %d -");
		sprintf(&g_GameFlow.strings[GS_MISC_DEMO_MODE][0], "%s", "Demo Mode");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_MEDI][0], "%s", "Small Medi Pack");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_BIG_MEDI][0], "%s", "Large Medi Pack");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_PUZZLE1][0], "%s", "Puzzle");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_PUZZLE2][0], "%s", "Puzzle");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_PUZZLE3][0], "%s", "Puzzle");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_PUZZLE4][0], "%s", "Puzzle");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_KEY1][0], "%s", "Key");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_KEY2][0], "%s", "Key");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_KEY3][0], "%s", "Key");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_KEY4][0], "%s", "Key");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_PICKUP1][0], "%s", "Pickup");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_PICKUP2][0], "%s", "Pickup");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_LEADBAR][0], "%s", "Lead Bar");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_SCION][0], "%s", "Scion");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_PISTOLS][0], "%s", "Pistols");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_SHOTGUN][0], "%s", "Shotgun");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_MAGNUM][0], "%s", "Magnums");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_UZI][0], "%s", "Uzis");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_GRENADE][0], "%s", "Grenade");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_PISTOL_AMMO][0], "%s", "Pistol Clips");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_SHOTGUN_AMMO][0], "%s", "Shotgun Shells");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_MAGNUM_AMMO][0], "%s", "Magnum Clips");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_UZI_AMMO][0], "%s", "Uzi Clips");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_COMPASS][0], "%s", "Compass");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_GAME][0], "%s", "Game");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_DETAILS][0], "%s", "Detail Levels");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_SOUND][0], "%s", "Sound");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_CONTROLS][0], "%s", "Controls");
		sprintf(&g_GameFlow.strings[GS_INV_ITEM_LARAS_HOME][0], "%s", "Lara's Home");

		// g_GameFlow.levels[0].level_type
		// g_GameFlow.levels[0].music = 0;
		sprintf(g_GameFlow.levels[0].level_title, "%s", "Lara's Home");
		sprintf(g_GameFlow.levels[0].level_file, "%s", "data\\gym.phd");
		g_GameFlow.levels[0].key1[0] = 0;
		g_GameFlow.levels[0].key2[0] = 0;
		g_GameFlow.levels[0].key3[0] = 0;
		g_GameFlow.levels[0].key4[0] = 0;
		g_GameFlow.levels[0].pickup1[0] = 0;
		g_GameFlow.levels[0].pickup2[0] = 0;
		g_GameFlow.levels[0].puzzle1[0] = 0;
		g_GameFlow.levels[0].puzzle2[0] = 0;
		g_GameFlow.levels[0].puzzle3[0] = 0;
		g_GameFlow.levels[0].puzzle4[0] = 0;
		g_GameFlow.levels[0].demo = 0;
		g_GameFlow.levels[0].secrets = 0;

		if (GameType == VER_TR1)
		{
			sprintf(g_GameFlow.save_game_fmt, "%s", "savetomb.%d");

			// g_GameFlow.levels[1].level_type
			// g_GameFlow.levels[1].music = 0;
			sprintf(g_GameFlow.levels[1].level_title, "%s", "Caves");
			sprintf(g_GameFlow.levels[1].level_file, "%s", "data\\level1.phd");
			g_GameFlow.levels[1].key1[0] = 0;
			g_GameFlow.levels[1].key2[0] = 0;
			g_GameFlow.levels[1].key3[0] = 0;
			g_GameFlow.levels[1].key4[0] = 0;
			g_GameFlow.levels[1].pickup1[0] = 0;
			g_GameFlow.levels[1].pickup2[0] = 0;
			g_GameFlow.levels[1].puzzle1[0] = 0;
			g_GameFlow.levels[1].puzzle2[0] = 0;
			g_GameFlow.levels[1].puzzle3[0] = 0;
			g_GameFlow.levels[1].puzzle4[0] = 0;
			g_GameFlow.levels[1].demo = 0;
			g_GameFlow.levels[1].secrets = 0;

			// g_GameFlow.levels[2].level_type
			// g_GameFlow.levels[2].music = 0;
			sprintf(g_GameFlow.levels[2].level_title, "%s", "City of Vilcabamba");
			sprintf(g_GameFlow.levels[2].level_file, "%s", "data\\level2.phd");
			sprintf(g_GameFlow.levels[2].key1, "%s", "Silver Key");
			g_GameFlow.levels[2].key2[0] = 0;
			g_GameFlow.levels[2].key3[0] = 0;
			g_GameFlow.levels[2].key4[0] = 0;
			g_GameFlow.levels[2].pickup1[0] = 0;
			g_GameFlow.levels[2].pickup2[0] = 0;
			sprintf(g_GameFlow.levels[2].puzzle1, "%s", "Gold Idol");
			g_GameFlow.levels[2].puzzle2[0] = 0;
			g_GameFlow.levels[2].puzzle3[0] = 0;
			g_GameFlow.levels[2].puzzle4[0] = 0;
			g_GameFlow.levels[2].demo = 1;
			g_GameFlow.levels[2].secrets = 0;

			// g_GameFlow.levels[3].level_type
			// g_GameFlow.levels[3].music = 0;
			sprintf(g_GameFlow.levels[3].level_title, "%s", "Lost Valley");
			sprintf(g_GameFlow.levels[3].level_file, "%s", "data\\level3a.phd");
			g_GameFlow.levels[3].key1[0] = 0;
			g_GameFlow.levels[3].key2[0] = 0;
			g_GameFlow.levels[3].key3[0] = 0;
			g_GameFlow.levels[3].key4[0] = 0;
			g_GameFlow.levels[3].pickup1[0] = 0;
			g_GameFlow.levels[3].pickup2[0] = 0;
			sprintf(g_GameFlow.levels[3].puzzle1, "%s", "Machine Cog");
			g_GameFlow.levels[3].puzzle2[0] = 0;
			g_GameFlow.levels[3].puzzle3[0] = 0;
			g_GameFlow.levels[3].puzzle4[0] = 0;
			g_GameFlow.levels[3].demo = 1;
			g_GameFlow.levels[3].secrets = 0;

			// g_GameFlow.levels[4].level_type
			// g_GameFlow.levels[4].music[0] = 0;
			sprintf(g_GameFlow.levels[4].level_title, "%s", "Tomb of Qualopec");
			sprintf(g_GameFlow.levels[4].level_file, "%s", "data\\level3b.phd");
			g_GameFlow.levels[4].key1[0] = 0;
			g_GameFlow.levels[4].key2[0] = 0;
			g_GameFlow.levels[4].key3[0] = 0;
			g_GameFlow.levels[4].key4[0] = 0;
			g_GameFlow.levels[4].pickup1[0] = 0;
			g_GameFlow.levels[4].pickup2[0] = 0;
			g_GameFlow.levels[4].puzzle1[0] = 0;
			g_GameFlow.levels[4].puzzle2[0] = 0;
			g_GameFlow.levels[4].puzzle3[0] = 0;
			g_GameFlow.levels[4].puzzle4[0] = 0;
			g_GameFlow.levels[4].demo = 0;
			g_GameFlow.levels[4].secrets = 0;

			// g_GameFlow.levels[5].level_type
			// g_GameFlow.levels[5].music[0] = 0;
			sprintf(g_GameFlow.levels[5].level_title, "%s", "St. Francis' Folly");
			sprintf(g_GameFlow.levels[5].level_file, "%s", "data\\level4.phd");
			sprintf(g_GameFlow.levels[5].key1, "%s", "Neptune Key");
			sprintf(g_GameFlow.levels[5].key2, "%s", "Atlas Key");
			sprintf(g_GameFlow.levels[5].key3, "%s", "Damocles Key");
			sprintf(g_GameFlow.levels[5].key4, "%s", "Thor Key");
			g_GameFlow.levels[5].pickup1[0] = 0;
			g_GameFlow.levels[5].pickup2[0] = 0;
			g_GameFlow.levels[5].puzzle1[0] = 0;
			g_GameFlow.levels[5].puzzle2[0] = 0;
			g_GameFlow.levels[5].puzzle3[0] = 0;
			g_GameFlow.levels[5].puzzle4[0] = 0;
			g_GameFlow.levels[5].demo = 0;
			g_GameFlow.levels[5].secrets = 0;

			// g_GameFlow.levels[6].level_type
			// g_GameFlow.levels[6].music[0] = 0;
			sprintf(g_GameFlow.levels[6].level_title, "%s", "Colosseum");
			sprintf(g_GameFlow.levels[6].level_file, "%s", "data\\level5.phd");
			sprintf(g_GameFlow.levels[6].key1, "%s", "Rusty Key");
			g_GameFlow.levels[6].key2[0] = 0;
			g_GameFlow.levels[6].key3[0] = 0;
			g_GameFlow.levels[6].key4[0] = 0;
			g_GameFlow.levels[6].pickup1[0] = 0;
			g_GameFlow.levels[6].pickup2[0] = 0;
			g_GameFlow.levels[6].puzzle1[0] = 0;
			g_GameFlow.levels[6].puzzle2[0] = 0;
			g_GameFlow.levels[6].puzzle3[0] = 0;
			g_GameFlow.levels[6].puzzle4[0] = 0;
			g_GameFlow.levels[6].demo = 0;
			g_GameFlow.levels[6].secrets = 0;

			// g_GameFlow.levels[7].level_type
			// g_GameFlow.levels[7].music[0] = 0;
			sprintf(g_GameFlow.levels[7].level_title, "%s", "Palace Midas");
			sprintf(g_GameFlow.levels[7].level_file, "%s", "data\\level6.phd");
			g_GameFlow.levels[7].key1[0] = 0;
			g_GameFlow.levels[7].key2[0] = 0;
			g_GameFlow.levels[7].key3[0] = 0;
			g_GameFlow.levels[7].key4[0] = 0;
			g_GameFlow.levels[7].pickup1[0] = 0;
			g_GameFlow.levels[7].pickup2[0] = 0;
			sprintf(g_GameFlow.levels[7].puzzle1, "%s", "Gold Bar");
			g_GameFlow.levels[7].puzzle2[0] = 0;
			g_GameFlow.levels[7].puzzle3[0] = 0;
			g_GameFlow.levels[7].puzzle4[0] = 0;
			g_GameFlow.levels[7].demo = 0;
			g_GameFlow.levels[7].secrets = 0;

			// g_GameFlow.levels[8].level_type
			// g_GameFlow.levels[8].music[0] = 0;
			sprintf(g_GameFlow.levels[8].level_title, "%s", "The Cistern");
			sprintf(g_GameFlow.levels[8].level_file, "%s", "data\\level7a.phd");
			sprintf(g_GameFlow.levels[8].key1, "%s", "Gold Key");
			sprintf(g_GameFlow.levels[8].key2, "%s", "Silver Key");
			sprintf(g_GameFlow.levels[8].key3, "%s", "Rusty Key");
			g_GameFlow.levels[8].key4[0] = 0;
			g_GameFlow.levels[8].pickup1[0] = 0;
			g_GameFlow.levels[8].pickup2[0] = 0;
			g_GameFlow.levels[8].puzzle1[0] = 0;
			g_GameFlow.levels[8].puzzle2[0] = 0;
			g_GameFlow.levels[8].puzzle3[0] = 0;
			g_GameFlow.levels[8].puzzle4[0] = 0;
			g_GameFlow.levels[8].demo = 0;
			g_GameFlow.levels[8].secrets = 0;

			// g_GameFlow.levels[9].level_type
			// g_GameFlow.levels[9].music[0] = 0;
			sprintf(g_GameFlow.levels[9].level_title, "%s", "Tomb of Tihocan");
			sprintf(g_GameFlow.levels[9].level_file, "%s", "data\\level7b.phd");
			sprintf(g_GameFlow.levels[9].key1, "%s", "Gold Key");
			sprintf(g_GameFlow.levels[9].key2, "%s", "Rusty Key");
			sprintf(g_GameFlow.levels[9].key3, "%s", "Rusty Key");
			g_GameFlow.levels[9].key4[0] = 0;
			g_GameFlow.levels[9].pickup1[0] = 0;
			g_GameFlow.levels[9].pickup2[0] = 0;
			g_GameFlow.levels[9].puzzle1[0] = 0;
			g_GameFlow.levels[9].puzzle2[0] = 0;
			g_GameFlow.levels[9].puzzle3[0] = 0;
			g_GameFlow.levels[9].puzzle4[0] = 0;
			g_GameFlow.levels[9].demo = 0;
			g_GameFlow.levels[9].secrets = 0;

			// g_GameFlow.levels[10].level_type
			// g_GameFlow.levels[10].music[0] = 0;
			sprintf(g_GameFlow.levels[10].level_title, "%s", "City of Khamoon");
			sprintf(g_GameFlow.levels[10].level_file, "%s", "data\\level8a.phd");
			sprintf(g_GameFlow.levels[10].key1, "%s", "Sapphire Key");
			g_GameFlow.levels[10].key2[0] = 0;
			g_GameFlow.levels[10].key3[0] = 0;
			g_GameFlow.levels[10].key4[0] = 0;
			g_GameFlow.levels[10].pickup1[0] = 0;
			g_GameFlow.levels[10].pickup2[0] = 0;
			g_GameFlow.levels[10].puzzle1[0] = 0;
			g_GameFlow.levels[10].puzzle2[0] = 0;
			g_GameFlow.levels[10].puzzle3[0] = 0;
			g_GameFlow.levels[10].puzzle4[0] = 0;
			g_GameFlow.levels[10].demo = 0;
			g_GameFlow.levels[10].secrets = 0;

			// g_GameFlow.levels[11].level_type
			// g_GameFlow.levels[11].music[0] = 0;
			sprintf(g_GameFlow.levels[11].level_title, "%s", "Obelisk of Khamoon");
			sprintf(g_GameFlow.levels[11].level_file, "%s", "data\\level8b.phd");
			sprintf(g_GameFlow.levels[11].key1, "%s", "Sapphire Key");
			g_GameFlow.levels[11].key2[0] = 0;
			g_GameFlow.levels[11].key3[0] = 0;
			g_GameFlow.levels[11].key4[0] = 0;
			g_GameFlow.levels[11].pickup1[0] = 0;
			g_GameFlow.levels[11].pickup2[0] = 0;
			sprintf(g_GameFlow.levels[11].puzzle1, "%s", "Eye of Horus");
			sprintf(g_GameFlow.levels[11].puzzle2, "%s", "Scarab");
			sprintf(g_GameFlow.levels[11].puzzle3, "%s", "Seal of Anubis");
			sprintf(g_GameFlow.levels[11].puzzle4, "%s", "Ankh");
			g_GameFlow.levels[11].demo = 0;
			g_GameFlow.levels[11].secrets = 0;

			// g_GameFlow.levels[12].level_type
			// g_GameFlow.levels[12].music[0] = 0;
			sprintf(g_GameFlow.levels[12].level_title, "%s", "Sanctuary of the Scion");
			sprintf(g_GameFlow.levels[12].level_file, "%s", "data\\level8c.phd");
			sprintf(g_GameFlow.levels[12].key1, "%s", "Gold Key");
			g_GameFlow.levels[12].key2[0] = 0;
			g_GameFlow.levels[12].key3[0] = 0;
			g_GameFlow.levels[12].key4[0] = 0;
			g_GameFlow.levels[12].pickup1[0] = 0;
			g_GameFlow.levels[12].pickup2[0] = 0;
			sprintf(g_GameFlow.levels[12].puzzle1, "%s", "Ankh");
			sprintf(g_GameFlow.levels[12].puzzle2, "%s", "Scarab");
			g_GameFlow.levels[12].puzzle3[0] = 0;
			g_GameFlow.levels[12].puzzle4[0] = 0;
			g_GameFlow.levels[12].demo = 0;
			g_GameFlow.levels[12].secrets = 0;

			// g_GameFlow.levels[13].level_type
			// g_GameFlow.levels[13].music[0] = 0;
			sprintf(g_GameFlow.levels[13].level_title, "%s", "Natla's Mines");
			sprintf(g_GameFlow.levels[13].level_file, "%s", "data\\level10a.phd");
			g_GameFlow.levels[13].key1[0] = 0;
			g_GameFlow.levels[13].key2[0] = 0;
			g_GameFlow.levels[13].key3[0] = 0;
			g_GameFlow.levels[13].key4[0] = 0;
			g_GameFlow.levels[13].pickup1[0] = 0;
			g_GameFlow.levels[13].pickup2[0] = 0;
			sprintf(g_GameFlow.levels[13].puzzle1, "%s", "Fuse");
			sprintf(g_GameFlow.levels[13].puzzle2, "%s", "Pyramid Key");
			g_GameFlow.levels[13].puzzle3[0] = 0;
			g_GameFlow.levels[13].puzzle4[0] = 0;
			g_GameFlow.levels[13].demo = 0;
			g_GameFlow.levels[13].secrets = 0;

			// g_GameFlow.levels[14].level_type
			// g_GameFlow.levels[14].music[0] = 0;
			sprintf(g_GameFlow.levels[14].level_title, "%s", "Atlantis");
			sprintf(g_GameFlow.levels[14].level_file, "%s", "data\\level10b.phd");
			g_GameFlow.levels[14].key1[0] = 0;
			g_GameFlow.levels[14].key2[0] = 0;
			g_GameFlow.levels[14].key3[0] = 0;
			g_GameFlow.levels[14].key4[0] = 0;
			g_GameFlow.levels[14].pickup1[0] = 0;
			g_GameFlow.levels[14].pickup2[0] = 0;
			g_GameFlow.levels[14].puzzle1[0] = 0;
			g_GameFlow.levels[14].puzzle2[0] = 0;
			g_GameFlow.levels[14].puzzle3[0] = 0;
			g_GameFlow.levels[14].puzzle4[0] = 0;
			g_GameFlow.levels[14].demo = 0;
			g_GameFlow.levels[14].secrets = 0;

			// g_GameFlow.levels[15].level_type
			// g_GameFlow.levels[15].music[0] = 0;
			sprintf(g_GameFlow.levels[15].level_title, "%s", "The Great Pyramid");
			sprintf(g_GameFlow.levels[15].level_file, "%s", "data\\level10c.phd");
			g_GameFlow.levels[15].key1[0] = 0;
			g_GameFlow.levels[15].key2[0] = 0;
			g_GameFlow.levels[15].key3[0] = 0;
			g_GameFlow.levels[15].key4[0] = 0;
			g_GameFlow.levels[15].pickup1[0] = 0;
			g_GameFlow.levels[15].pickup2[0] = 0;
			g_GameFlow.levels[15].puzzle1[0] = 0;
			g_GameFlow.levels[15].puzzle2[0] = 0;
			g_GameFlow.levels[15].puzzle3[0] = 0;
			g_GameFlow.levels[15].puzzle4[0] = 0;
			g_GameFlow.levels[15].demo = 0;
			g_GameFlow.levels[15].secrets = 0;

			// g_GameFlow.levels[16].level_type
			// g_GameFlow.levels[16].music[0] = 0;
			sprintf(g_GameFlow.levels[16].level_title, "%s", "Cut Scene 1");
			sprintf(g_GameFlow.levels[16].level_file, "%s", "data\\cut1.phd");
			g_GameFlow.levels[16].key1[0] = 0;
			g_GameFlow.levels[16].key2[0] = 0;
			g_GameFlow.levels[16].key3[0] = 0;
			g_GameFlow.levels[16].key4[0] = 0;
			g_GameFlow.levels[16].pickup1[0] = 0;
			g_GameFlow.levels[16].pickup2[0] = 0;
			g_GameFlow.levels[16].puzzle1[0] = 0;
			g_GameFlow.levels[16].puzzle2[0] = 0;
			g_GameFlow.levels[16].puzzle3[0] = 0;
			g_GameFlow.levels[16].puzzle4[0] = 0;
			g_GameFlow.levels[16].demo = 0;
			g_GameFlow.levels[16].secrets = 0;

			// g_GameFlow.levels[17].level_type
			// g_GameFlow.levels[17].music[0] = 0;
			sprintf(g_GameFlow.levels[17].level_title, "%s", "Cut Scene 2");
			sprintf(g_GameFlow.levels[17].level_file, "%s", "data\\cut2.phd");
			g_GameFlow.levels[17].key1[0] = 0;
			g_GameFlow.levels[17].key2[0] = 0;
			g_GameFlow.levels[17].key3[0] = 0;
			g_GameFlow.levels[17].key4[0] = 0;
			g_GameFlow.levels[17].pickup1[0] = 0;
			g_GameFlow.levels[17].pickup2[0] = 0;
			g_GameFlow.levels[17].puzzle1[0] = 0;
			g_GameFlow.levels[17].puzzle2[0] = 0;
			g_GameFlow.levels[17].puzzle3[0] = 0;
			g_GameFlow.levels[17].puzzle4[0] = 0;
			g_GameFlow.levels[17].demo = 0;
			g_GameFlow.levels[17].secrets = 0;

			// g_GameFlow.levels[18].level_type
			// g_GameFlow.levels[18].music[0] = 0;
			sprintf(g_GameFlow.levels[18].level_title, "%s", "Cut Scene 3");
			sprintf(g_GameFlow.levels[18].level_file, "%s", "data\\cut3.phd");
			g_GameFlow.levels[18].key1[0] = 0;
			g_GameFlow.levels[18].key2[0] = 0;
			g_GameFlow.levels[18].key3[0] = 0;
			g_GameFlow.levels[18].key4[0] = 0;
			g_GameFlow.levels[18].pickup1[0] = 0;
			g_GameFlow.levels[18].pickup2[0] = 0;
			g_GameFlow.levels[18].puzzle1[0] = 0;
			g_GameFlow.levels[18].puzzle2[0] = 0;
			g_GameFlow.levels[18].puzzle3[0] = 0;
			g_GameFlow.levels[18].puzzle4[0] = 0;
			g_GameFlow.levels[18].demo = 0;
			g_GameFlow.levels[18].secrets = 0;

			// g_GameFlow.levels[19].level_type
			// g_GameFlow.levels[19].music[0] = 0;
			sprintf(g_GameFlow.levels[19].level_title, "%s", "Cut Scene 4");
			sprintf(g_GameFlow.levels[19].level_file, "%s", "data\\cut4.phd");
			g_GameFlow.levels[19].key1[0] = 0;
			g_GameFlow.levels[19].key2[0] = 0;
			g_GameFlow.levels[19].key3[0] = 0;
			g_GameFlow.levels[19].key4[0] = 0;
			g_GameFlow.levels[19].pickup1[0] = 0;
			g_GameFlow.levels[19].pickup2[0] = 0;
			g_GameFlow.levels[19].puzzle1[0] = 0;
			g_GameFlow.levels[19].puzzle2[0] = 0;
			g_GameFlow.levels[19].puzzle3[0] = 0;
			g_GameFlow.levels[19].puzzle4[0] = 0;
			g_GameFlow.levels[19].demo = 0;
			g_GameFlow.levels[19].secrets = 0;

			// g_GameFlow.levels[20].level_type
			// g_GameFlow.levels[20].music[0] = 0;
			sprintf(g_GameFlow.levels[20].level_title, "%s", "Title");
			sprintf(g_GameFlow.levels[20].level_file, "%s", "data\\title.phd");
			g_GameFlow.levels[20].key1[0] = 0;
			g_GameFlow.levels[20].key2[0] = 0;
			g_GameFlow.levels[20].key3[0] = 0;
			g_GameFlow.levels[20].key4[0] = 0;
			g_GameFlow.levels[20].pickup1[0] = 0;
			g_GameFlow.levels[20].pickup2[0] = 0;
			g_GameFlow.levels[20].puzzle1[0] = 0;
			g_GameFlow.levels[20].puzzle2[0] = 0;
			g_GameFlow.levels[20].puzzle3[0] = 0;
			g_GameFlow.levels[20].puzzle4[0] = 0;
			g_GameFlow.levels[20].demo = 0;
			g_GameFlow.levels[20].secrets = 0;

			// уровень 21
			// Этот уровень необходим для чтения файлов сохранений TombATI!
			// В оригинальной игре (OG) есть специальный уровень под названием
			// LV_CURRENT для обработки логики сохранения/загрузки. В T1M этот трюк
			// больше не используется. Однако существующие сохранённые игры ожидают,
			// что количество уровней будет совпадать, "%s", иначе игра вылетит. Поэтому
			// добавлен этот фиктивный уровень.

			// g_GameFlow.levels[21].level_type
			// g_GameFlow.levels[21].music[0] = 0;
			sprintf(g_GameFlow.levels[21].level_title, "%s", "Current Position");
			sprintf(g_GameFlow.levels[21].level_file, "%s", "data\\current.phd");
			g_GameFlow.levels[21].key1[0] = 0;
			g_GameFlow.levels[21].key2[0] = 0;
			g_GameFlow.levels[21].key3[0] = 0;
			g_GameFlow.levels[21].key4[0] = 0;
			g_GameFlow.levels[21].pickup1[0] = 0;
			g_GameFlow.levels[21].pickup2[0] = 0;
			g_GameFlow.levels[21].puzzle1[0] = 0;
			g_GameFlow.levels[21].puzzle2[0] = 0;
			g_GameFlow.levels[21].puzzle3[0] = 0;
			g_GameFlow.levels[21].puzzle4[0] = 0;
			g_GameFlow.levels[21].demo = 0;
			g_GameFlow.levels[21].secrets = 0;
		}
		else
		{
			sprintf(g_GameFlow.save_game_fmt, "%s", "savetrub.%d");

			// g_GameFlow.levels[1].level_type
			// g_GameFlow.levels[1].music[0] = 0;
			sprintf(g_GameFlow.levels[1].level_title, "%s", "Return to Egypt");
			sprintf(g_GameFlow.levels[1].level_file, "%s", "data\\egypt.phd");
			sprintf(g_GameFlow.levels[1].key1, "%s", "Gold Key");
			g_GameFlow.levels[1].key2[0] = 0;
			g_GameFlow.levels[1].key3[0] = 0;
			g_GameFlow.levels[1].key4[0] = 0;
			g_GameFlow.levels[1].pickup1[0] = 0;
			g_GameFlow.levels[1].pickup2[0] = 0;
			g_GameFlow.levels[1].puzzle1[0] = 0;
			g_GameFlow.levels[1].puzzle2[0] = 0;
			g_GameFlow.levels[1].puzzle3[0] = 0;
			g_GameFlow.levels[1].puzzle4[0] = 0;
			g_GameFlow.levels[1].demo = 0;
			g_GameFlow.levels[1].secrets = 0;

			// g_GameFlow.levels[2].level_type
			// g_GameFlow.levels[2].music[0] = 0;
			sprintf(g_GameFlow.levels[2].level_title, "%s", "Temple of the Cat");
			sprintf(g_GameFlow.levels[2].level_file, "%s", "data\\cat.phd");
			sprintf(g_GameFlow.levels[2].key1, "%s", "Ornate Key");
			g_GameFlow.levels[2].key2[0] = 0;
			g_GameFlow.levels[2].key3[0] = 0;
			g_GameFlow.levels[2].key4[0] = 0;
			g_GameFlow.levels[2].pickup1[0] = 0;
			g_GameFlow.levels[2].pickup2[0] = 0;
			g_GameFlow.levels[2].puzzle1[0] = 0;
			g_GameFlow.levels[2].puzzle2[0] = 0;
			g_GameFlow.levels[2].puzzle3[0] = 0;
			g_GameFlow.levels[2].puzzle4[0] = 0;
			g_GameFlow.levels[2].demo = 0;
			g_GameFlow.levels[2].secrets = 0;

			// g_GameFlow.levels[3].level_type
			// g_GameFlow.levels[3].music[0] = 0;
			sprintf(g_GameFlow.levels[3].level_title, "%s", "Atlantean Stronghold");
			sprintf(g_GameFlow.levels[3].level_file, "%s", "data\\end.phd");
			g_GameFlow.levels[3].key1[0] = 0;
			g_GameFlow.levels[3].key2[0] = 0;
			g_GameFlow.levels[3].key3[0] = 0;
			g_GameFlow.levels[3].key4[0] = 0;
			g_GameFlow.levels[3].pickup1[0] = 0;
			g_GameFlow.levels[3].pickup2[0] = 0;
			g_GameFlow.levels[3].puzzle1[0] = 0;
			g_GameFlow.levels[3].puzzle2[0] = 0;
			g_GameFlow.levels[3].puzzle3[0] = 0;
			g_GameFlow.levels[3].puzzle4[0] = 0;
			g_GameFlow.levels[3].demo = 0;
			g_GameFlow.levels[3].secrets = 0;

			// g_GameFlow.levels[4].level_type
			// g_GameFlow.levels[4].music[0] = 0;
			sprintf(g_GameFlow.levels[4].level_title, "%s", "The Hive");
			sprintf(g_GameFlow.levels[4].level_file, "%s", "data\\end2.phd");
			g_GameFlow.levels[4].key1[0] = 0;
			g_GameFlow.levels[4].key2[0] = 0;
			g_GameFlow.levels[4].key3[0] = 0;
			g_GameFlow.levels[4].key4[0] = 0;
			g_GameFlow.levels[4].pickup1[0] = 0;
			g_GameFlow.levels[4].pickup2[0] = 0;
			g_GameFlow.levels[4].puzzle1[0] = 0;
			g_GameFlow.levels[4].puzzle2[0] = 0;
			g_GameFlow.levels[4].puzzle3[0] = 0;
			g_GameFlow.levels[4].puzzle4[0] = 0;
			g_GameFlow.levels[4].demo = 0;
			g_GameFlow.levels[4].secrets = 0;

			// g_GameFlow.levels[5].level_type
			// g_GameFlow.levels[5].music[0] = 0;
			sprintf(g_GameFlow.levels[5].level_title, "%s", "Title");
			sprintf(g_GameFlow.levels[5].level_file, "%s", "data\\title.phd");
			g_GameFlow.levels[5].key1[0] = 0;
			g_GameFlow.levels[5].key2[0] = 0;
			g_GameFlow.levels[5].key3[0] = 0;
			g_GameFlow.levels[5].key4[0] = 0;
			g_GameFlow.levels[5].pickup1[0] = 0;
			g_GameFlow.levels[5].pickup2[0] = 0;
			g_GameFlow.levels[5].puzzle1[0] = 0;
			g_GameFlow.levels[5].puzzle2[0] = 0;
			g_GameFlow.levels[5].puzzle3[0] = 0;
			g_GameFlow.levels[5].puzzle4[0] = 0;
			g_GameFlow.levels[5].demo = 0;
			g_GameFlow.levels[5].secrets = 0;
		}
}

void Final_CleanUp2()
{
	
	if (Sound_Enabled_Var1 != 0)
	{
		//Free_Mem2();

		// таймер для звук.микшера функция sDIGIDriver.pfnMixFunction		
		sosTIMERRemoveEvent(hDIGITimer);

		//Final_CleanUp4(hDIGIDriver, 1);

		Sound_Enabled_Var1 = 0;

	}

	/*
	Sound_Enabled_Var2 = Final_CleanUp3(0);
	*/
}

void Final_CleanUp()
{
	//мой код
	free(vid_desc.BackBuffer_for_3d_game);
	Sound_UnInit();
	Set_Video_Mode_INT10h(3);

	Final_CleanUp2();
	

	if (G_timerHandle != 0xFFFFFFFF)
	{
		// таймер для игры для функции TickerIncrementFunc
		sosTIMERRemoveEvent(G_timerHandle);
	}
	
	DOS_Interrupt_Handler_Register(0, 0);
	DOS_Interrupt_Handler_Register(0, 1);
	DOS_Interrupt_Handler_Register(0, 2);

	/*

	if (VideoModeParams_PTR != nullptr)
	{
		Free_Mem_Manager(VideoModeParams_PTR);
	}

	if (curr_video_mode_3_text_mode == 3)
	{
		SetUp_Video(font_info_HEIGHT);
	}
	else
	{
		Set_Video_Mode_INT10h(curr_video_mode_3_text_mode);
	}

	// возможно функция из SOS библиотеки
	Get_Set_Curr_Time_Date();
	*/
}

void Error_MSG()
{
	On_Game_Exit1("Cannot allocate Real Mode buffer");
}

void On_Game_Exit1(const char* message)
{
	Final_CleanUp();

	fflush(stdout);

	printf(message);
	
	exit(0);
}

void On_Game_Exit2(const char* message)
{

	Final_CleanUp();

	fflush(stdout);

	//добавить еще strerror

	printf(message);

	exit(0);
}

void On_Game_Exit3()
{
	On_Game_Exit1("Out of memory.");
}


void Exit_message(const char* message)
{

	if ((g_Input & IN_SELECT))
	{
		do
		{
			Input_Update();

		} while ((g_Input& IN_SELECT));
	}

	if (g_GameMemory)
	{
		free(g_GameMemory);
	}

	char buff[256];

	sprintf(buff, "\n\nTomb Raider (c) Core Design. %s %s \n%s\n", "Oct 30 1996", "16:24:55", message);

		On_Game_Exit1(buff);

}

int main(void)
{
        //--------------------------------------------
        // это моя функция, функции нету в tomb.exe
        My_Setup_Game();
        //--------------------------------------------

		/*
		если бы и титульные экраны, и сама игра всегда использовали одно и то же разрешение,
		например 640 × 480, то достаточно было бы одной переменной — текущего видеорежима

		VideoMode_Flag2 загружается из settings.dat
		если VideoMode_Flag2 == 0 в игре разрешение 320x200
		если VideoMode_Flag2 == 1 в игре разрешение 640x480
		в титлах всегда разрешение 640x480
				
		Но может быть следующая ситуация :
					
			1. Пользователь выбрал для игры 320 × 200.
			2. VideoMode_Flag2 = 0.
			3. Игра переходит на титульный экран, которому обязательно нужно 640 × 480.
			4. VideoMode_Flag1 меняется на 1, а VideoMode_Flag2 остаётся 0.
			5. Пользователь начинает игру.
			6. Игра видит, что VideoMode_Flag1 != VideoMode_Flag2, и переключается обратно на 320 × 200.

			- VideoMode_Flag1 — текущий установленный видеорежим. Он может соответствовать режиму титульного
				экрана (640×480) или игровому режиму (320×200 / 640×480).
			- VideoMode_Flag2 — выбранный пользователем видеорежим для самой игры.
				Он сохраняется в settings.dat.
					
			То есть VideoMode_Flag1 — фактический видеорежим всей видеосистемы.
        */

        m_DemoLevel = 1;
        m_SoundIsActive = 1;
        VideoMode_Flag1 = 0;	// какой видеорежим установлен сейчас
        VideoMode_Flag2 = 0;	// какой видеорежим требуется использовать(настройка пользователя)
        screen_sizer = 1.0;
        game_sizer = 1.0;

        Initialize_Game();
        InitialiseStartInfo();
        S_FrontEndCheck(&g_SaveGame);
        Read_File_settings_dat();
		VideoMode_Flag1 = 0;
		ApplyResolution(1.0, 1);
		Load_Picture("data\\eidospc");
		Copy_BackBuff_To_Screen();
		Prepare_Palette_Transition(60, GameNormalPalette);
		Wait_Picture_Palette_Transition();

        Play_FMV(9, 1);         //core design logo video
        Play_FMV(10, 1);        //escape video compression
        Play_FMV(0, 1);         //tomb raider 1 game intro video

		VideoMode_Flag1 = -1;
                
        if (g_GameMemory)
        {
                free(g_GameMemory);
                g_GameMemory = NULL;
        }

        g_GameMemory = (int8_t*)malloc(g_Malloc_Size);

        if (!g_GameMemory)
        {
                printf("ERROR: Could not allocate enough memory");
        }

        int intro_played = false;
        int loop_continue = true;

        int32_t gf_option = LoadTitle();
		int32_t gf_param = 0;
		int32_t gf_direction = 0;

        while (loop_continue)
        {
                //операция обнуляет биты 0–5, сохраняя биты начиная с 6-го
                //~63 = маска, в которой младшие 6 бит обнулены, а остальные установлены
                // опция цикла gf_option & 0b1111111111000000;    
				//int32_t gf_direction = gf_option & ~((1 << 6) - 1);
				gf_direction = gf_option & ~((1 << 6) - 1);
                                
				// номер уровня (1 << 6) - 1 = 63 = 0b00111111
				//int32_t gf_param = gf_option & ((1 << 6) - 1);
				gf_param = gf_option & ((1 << 6) - 1);

                switch (gf_direction)
                {

					case GF_EXIT_TO_TITLE:
							gf_option = LoadTitle();
							break;

					case GF_START_GAME:
							gf_option = StartNewGame(gf_param);
							break;

					case GF_START_CINE:
							gf_option = StartCinematic(gf_param);
							break;

					case GF_START_DEMO:
							gf_option = StartDemo();
							break;

					case GF_LEVEL_COMPLETE:
							gf_option = Print_Level_Stats(gf_param);
							break;

					case GF_EXIT_GAME:
							S_SaveSettings();
							loop_continue = false;

							Exit_message(0);

							break;

					default:
							break;
				}
        }


//доработать переход сюда!!!		
MAIN_Unknown_request:

		char buff[256];

		sprintf(buff, "MAIN: Unknown request %x %d", gf_option, gf_param);

		Exit_message(buff);


		return 0;
}
