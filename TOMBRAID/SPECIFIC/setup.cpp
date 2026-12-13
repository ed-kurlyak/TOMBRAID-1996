#include <math.h>
#include "setup.h"
#include "vars.h"
#include "3d_gen.h"
#include "file.h"
#include "draw.h"
#include "lara.h"
#include "items.h"
#include "main.h"
#include "overlay.h"
#include "text.h"
#include "savegame.h"
#include "ctr_util.h"
#include "sound.h"
#include "bbuffer.h"
#include "..\objects\pierre.h"

#include <limits.h> //INT_MAX

#include <i86.h> //для прерывания int386x
#include <string.h> //для memset
#include <malloc.h> //для malloc

//#include <dos.h> // для int86

int Initialise_Level_Flags()
{
        int result = 0;

        g_SaveGame.secrets = 0;
        g_SaveGame.pickups = 0;
        g_SaveGame.timer = 0;
        g_SaveGame.kills = 0;

        return result;
}


int FindNearestPaletteColor(int red, int green, int blue)
{
	red >>= 2;
	green >>= 2;
	blue >>= 2;

	int minDistance = 0x40000;
	int bestIndex = 0;

	for (int i = 0; i < 256; i++)
	{
		int paletteRed = GameNormalPalette[i * 3 + 0];
		int paletteGreen = GameNormalPalette[i * 3 + 1];
		int paletteBlue = GameNormalPalette[i * 3 + 2];

		int deltaRed = red - paletteRed;
		int deltaGreen = green - paletteGreen;
		int deltaBlue = blue - paletteBlue;

		int distance = deltaRed * deltaRed + deltaGreen * deltaGreen + deltaBlue * deltaBlue;

		if (distance < minDistance)
		{
			bestIndex = i;
			minDistance = distance;
		}
	}

	return bestIndex;
}


//функция для вычисления индекса ближайшего цвета в палитре
/*
int Compose_Colour(int inputR, int inputG, int inputB)
{
        int closestIndex = 0; //изначально считаем ближайшим первый элемент
        int minDistance = INT_MAX; //минимальная дистанция (изначально бесконечность)

        for (int i = 0; i < 256; ++i)
        {
                //разница между входными цветами и цветами из палитры
            
            //            float redDiff = (float)(inputR - GameNormalPalette[i].r);
              //  float greenDiff = (float)(inputG - GameNormalPalette[i].g);
                //float blueDiff = (float)(inputB - GameNormalPalette[i].b);
                  

                        float redDiff = (float)(inputR - GameNormalPalette[i * 3 + 0]);
                        float greenDiff = (float)(inputG - GameNormalPalette[i * 3 + 1]);
                        float blueDiff = (float)(inputB - GameNormalPalette[i * 3 + 2]);

                        
                //вычисление квадратичного расстояния
                int distance =  (int)(pow(redDiff, 2) + pow(greenDiff, 2) + pow(blueDiff, 2));

                //проверка на минимальное расстояние
                if (distance < minDistance)
                {
                        minDistance = distance;
                        closestIndex = i;
                }
        }

        return closestIndex; //возвращаем индекс ближайшего цвета в палитре
}
*/


/*
//функция больше не нужна ее заменила ниже void InitializePaletteColors()

void Init_Colours()
{
        //синяя молния Тора в комнате Тора уровень Монастырь Св.Франциска
        //синяя молния уровень The Great Pyramid
        ColorLighting1 = Compose_Colour(0, 0, 255);//112 число в палитре
        //белая линия на молнии Тора в комнате Тора уровень Монастырь Св.Франциска
        //белая линия на молнии уровень The Great Pyramid
        ColorLighting2 = Compose_Colour(255, 255, 255);	//255 число в палитре
	

}

*/


void InitializePaletteColors()
{
	/*
	word_CE960 = FindNearestPaletteColor(0, 0, 0);

	word_CE962 = FindNearestPaletteColor(64, 64, 64);
	*/

	//белая линия на молнии Тора в комнате Тора уровень Монастырь Св.Франциска
	//белая линия на молнии уровень The Great Pyramid
	lighting_color_tor_white = FindNearestPaletteColor(255, 255, 255);

	/*
	word_CE966 = FindNearestPaletteColor(255, 0, 128);

	word_CE968 = FindNearestPaletteColor(255, 0, 0);

	word_CE96A = FindNearestPaletteColor(255, 0, 128);

	word_CE978 = FindNearestPaletteColor(0, 0, 0);

	word_CE97A = FindNearestPaletteColor(0, 0, 0);

	word_CE97C = FindNearestPaletteColor(0, 0, 255);
	*/

	//синяя молния тора в монастырь святого франциска
	//синяя молния уровень The Great Pyramid
	lighting_color_tor_blue = FindNearestPaletteColor(0, 0, 255);

	/*
	word_CE980 = FindNearestPaletteColor(255, 0, 0);
	*/
}


void Empty_Func(int val)
{

}

void S_FadeToBlack()
{
	//memset(source_palette, 0, 0x300);
	//memset(intermediate_palette, 0, 0x300);

		uint8_t* palette = GameNormalPalette;

		for (int i = 0; i < 0x300; i++)
		{
			palette[i] = 0;
		}

		Prepare_Palette_Transition(0x14, GameNormalPalette);

		Wait_Picture_Palette_Transition();

		//Clear_Back_Buffer();
		ClearBackBuffer();

		Copy_BackBuff_To_Screen();


}

void TempVideoRemove_ApplyResolution()
{
        g_ModeLock = 0;

        if (VideoMode_Flag1 == VideoMode_Flag2)
        {
                if (game_sizer == screen_sizer)
                {
                        return;
                }
        }

        screen_sizer = game_sizer;

        if (VideoMode_Flag1 < 0)
        {
                VideoMode_Flag1 = (VideoMode_Flag2 == 0) ? 1 : 0;
        }

        
        if (VideoMode_Flag2 != VideoMode_Flag1)
        {
                Switch_Video_Mode();

                return;
        }

        setup_screen_size();
}


void Initialize_Screen()
{
        if (g_CurrentLevel != 0x14)
        {
                TempVideoRemove_ApplyResolution();
        }

        Prepare_Palette_Transition(0x3C, GameNormalPalette);
}

int Initialise_Level(int LevelNum)
{

	
                int saved_level = LevelNum;

        // 21d = 0x15 обозначает saved level
        if (LevelNum == 0x15)
        {
                LevelNum = g_SaveGame.current_level;
        }

        g_CurrentLevel = LevelNum;

		Empty_Func(g_CurrentLevel);

        Initialise_Game_Flags();

        g_Lara.item_number = NO_ITEM;

        if (!Load_Level(g_CurrentLevel))
        {
                return 0;
        }

        if (g_Lara.item_number != NO_ITEM)
        {
                InitialiseLara();
        }

        g_Effects = (FX_INFO *)Game_Alloc(NUM_EFFECTS * sizeof(FX_INFO), GBUF_EFFECTS);

        InitialiseFXArray();
        InitialiseLOTArray();
        //Init_Colours();
		InitializePaletteColors();

        Text_Init();
        Overlay_Init();
		
		Initialize_Screen();

        g_HealthBarTimer = 100;

		Sound_ResetEffects();

        if (saved_level == 21) //0x15
        {
                ExtractSaveGameInfo();
        }

                if (g_GameFlow.levels[g_CurrentLevel].music)
                {
                        Music_PlayLooped(g_GameFlow.levels[g_CurrentLevel].music);
                }
        
                //этих строчек кода нету в tomb.exe потом убрать
                g_Lara.request_gun_type = LGT_UNARMED;
                //этих строчек кода нету в tomb.exe потом убрать
                //вызов ниже есть в phd_InitWindow из tomb.exe
                //phd_AlterFOV(80 * PHD_DEGREE);

        g_Camera.underwater = 0;

		return (1);
}

void Initialise_Game_Flags()
{
        int i;
    
        for (i = 0; i < MAX_FLIP_MAPS; i++)
        {
                g_FlipMapTable[i] = 0;
        }

        for (i = 0; i < MAX_CD_TRACKS; i++)
        {
                g_MusicTrackFlags[i] = 0;
        }

        for (i = 0; i < O_NUMBER_OF; i++)
        {
                g_Objects[i].loaded = 0;
        }

        g_FlipStatus = 0;
        g_LevelComplete = 0;
        g_FlipEffect = -1;
        g_PierreItemNum = NO_ITEM;
}

int Load_Level(int32_t LevelNum)
{
        char *szLevelName;

        if (GameType == VER_TR1)
        {
                szLevelName = LevelNamesTR1[LevelNum];
        }
        else if (GameType == VER_TR1_GOLD)
        {
                szLevelName = LevelNamesGold[LevelNum];
        }
        else
                {
                return false;
                }


        bool result = S_LoadLevel(szLevelName, LevelNum);

                //это куда то вставить еще - этого нету в tomb.exe
        //g_GameFlow.levels[LevelNum].secrets = GetSecretCount();

        return result;
}

/*
unsigned char Get_Current_Video_Mode()
{

    unsigned char vid_mode;

    _asm {
        mov ah, 15
        int 10h

        mov vid_mode, al
    }

    return vid_mode;
}
*/

unsigned char Get_Current_Video_Mode()
{
	union REGS inregs;
	union REGS outregs;

	memset(&inregs, 0, sizeof(inregs));

	inregs.h.ah = 0x0F;

	int386(0x10, &inregs, &outregs);

	return outregs.h.al;
}

unsigned char Get_Font_Height_INT10h()
{

	union REGS regs;

	regs.w.ax = 0x1130;
	regs.h.bh = 6;

	int386(0x10, &regs, &regs);

	return regs.h.dl;

	/*
    unsigned char font_Height;

    _asm {

        mov     ax, 0x1130
        mov     bh, 6
        int     10h

        mov font_Height, dl
    }

    return font_Height;
	*/
	return 0;
}

int sosTIMERInitSystem(int val1, int val2)
{

    return 0;
}

void SetupCDSystem()
{

}

int Set_Video_Mode_And_Allocate_Vid_Buff(Video_Description* vd)
{
    int ret_val = 0;
    int indx = 0;
	int i = 0;

        bytes_per_pixel = 1;

    //видеорежим 13h 320 на 200
    int selected_mode = 0x13;

    short int screen_width = vd->Screen_Width;

    if (screen_width > 320)
    {
        goto label1;
    }

    Set_Video_Mode_INT10h(selected_mode);

    goto Onto_Set_BackBuffer;

label1:

    ret_val = 1;
        //доработать тут не правильно
    if (vd->VideoMode_Flag > 3)
        goto ExitLoop;

    for (i = 0; ; i++)
    {
        if (TR_V_Mode_list[i].mode_width == 0)
            break;

        if (vd->Screen_Width == TR_V_Mode_list[i].mode_width &&
            vd->Screen_Height == TR_V_Mode_list[i].mode_height &&
            TR_V_Mode_list[i].Supported_VideoMode_Flag)
        {

            ret_val = 0;

            selected_mode = TR_V_Mode_list[i].mode_id;
            break;
        }

        indx++;
    }

        
ExitLoop:



    if (selected_mode != 0x13)
        goto Onto_640x480_vid_mode;

    Set_Video_Mode_INT10h(selected_mode);

    vd->Screen_Width = 320;
    vd->Screen_Height = 200;
    //для режима 320 на 200 vd->VideoMode_Flag = 0
    vd->VideoMode_Flag = 0;

    goto Onto_Set_BackBuffer;

Onto_640x480_vid_mode:

        if (Set_Video_Mode_640x480(selected_mode))
        {
                goto On_640x480_Sucessfully_Set;
        }

    selected_mode = 0x13;
    Set_Video_Mode_INT10h(selected_mode);

    vd->Screen_Width = 320;
    vd->Screen_Height = 200;
        //для режима 320 на 200 vd->VideoMode_Flag = 0
    vd->VideoMode_Flag = 0;

    ret_val = 1;

    goto Onto_Set_BackBuffer;

On_640x480_Sucessfully_Set:

    bytes_per_pixel = TR_V_Mode_list[indx].bytes_per_pixel;

    Unknown1 = TR_V_Mode_list[indx].unknown;

    //64 кб размер видео окна
    //Vid_Mem_Bank_Step_Size шаг например 64 кб или 32 кб
    //на этот размер функция int 10h переключает видеоокно
    //для записи - то есть шаг может быть 32 кб а само окно 64 кб
    //например что бы сразу в видео память записать 64 кб при шаге 32 кб
    //надо вызвать int 10h параметр 0 потом 2 потом 4 и тд. т.е. +2 шага

    /*
    mov     dx, bank_number
    mov     ax, 4F05h
    mov     bx, 0
    int     10h
    */

    Video_Bank_Step_Add = 64 / Vid_Mem_Bank_Step_Size;

Onto_Set_BackBuffer:

    if (!vd->BackBuffer_for_3d_game)
    {
        vd->BackBuffer_for_3d_game = (unsigned char*)malloc(0x4B000);
    }

    //Clear_Back_Buffer();
	ClearBackBuffer();

        //для режима 640 на 480 vd->VideoMode_Flag = 1
    if (selected_mode != 0x13)
    {
        //vd->VideoMode_Flag++;
                vd->VideoMode_Flag = 1;
    }

    Back_Buff_Ptr_Mem_Addres = vd->BackBuffer_for_3d_game;

    Screen_Width = vd->Screen_Width;

    Screen_Width_Mul_8_No1 = Screen_Width << 3;

    if (game_flag_val5 & 16)
    {
        Number_Of_Mouse_Buttons = 0;
    }
    else
    {
        Number_Of_Mouse_Buttons = Setup_Mouse1();
        Setup_Mouse2();
    }

    vd->xoff = 0;
    vd->yoff = 0;

    vd->Scaled_Screen_Width = vd->Screen_Width;
    vd->Scaled_Screen_Height = vd->Screen_Height;

    return ret_val;
}

void __interrupt DOS_CtrlBreak_Handler()
{

}

void __interrupt DOS_Critical_Error_Handler()
{

}

void DOS_Interrupt_Handler_Register(int install, unsigned int index)
{

        INTERRUPT_HANDLER_ENTRY* entry = &interrupt_set_keyboard_array[index];

		void __far* handlerPointer;

        BYTE *bufferAddress;
        DWORD copySize;

        BYTE* buffer;

        union REGS regs;
        union REGS outRegs;
        struct SREGS sregs;

        /*
                EAX = install
                EDX = index

                install == 1: регистрация
                install == 0: удаление
        */

        if (install == 1)
        {
                if (entry->registered != 0)
                {
                        return;
                }

                /*
                        Обнуление локальных структур.
                */

                
				memset(&regs, 0, sizeof(regs));
				memset(&sregs, 0, sizeof(sregs));

                /*
                        Получение старого DOS-вектора.

                        INT 21h
                        AH = 35h
                        AL = interrupt number
                */

                //regs.w.ax = 0x3500 + entry->interruptNumber;

                // получить адрес текущего обработчика аппаратного
                // или программного прерывания и сохранить его
                // функция DOS INT 21h, которая вызывается с AH = 35h,
                // предназначена для получения адреса обработчика прерывания

                /*
                Аргумент        Назначение
                        0x21    Номер прерывания DOS
                        &regs   Входные регистры
                        &outRegs        Выходные регистры
                        &sregs  Сегментные регистры

                        Результат возвращается в двух частях:
                        ES:BX — сегмент:смещение обработчика прерывания.
                */
				/*
                int386x(0x21, &regs, &outRegs, &sregs);

                entry->oldDosOffset = outRegs.w.bx;

                entry->oldDosSegmentSlot = sregs.es;
				*/


				regs.x.eax = 0x3500 + entry->interruptNumber;

				int386x(0x21, &regs, &outRegs, &sregs);

				entry->oldDosOffset = outRegs.x.ebx;
				entry->oldDosSegmentSlot = sregs.es;


                /*
                        Если присутствует Real Mode-обработчик,
                        получаем старый Real Mode-вектор.
                */

                /*
                        // для всех 3х элементов структуры значения
                        // realModeSource такие
                        // как видим только 3 элемент структуры INT 09h имеет
                        // значение 0x00090000 это real_mode_keyb_int_byte_code
                        // то есть сырые байты кода для режима real mode (16 бит)
                        // т.е. используются регистры 16 бит
                        // например то есть не eax а исп. ax,
                        // остальные элементы структуры 1 и 2 нули
                
                        // INT 23h
                        realModeSource = 0x00000000;

                        // INT 24h
                        realModeSource = 0x00000000;

                        // INT 09h
                        realModeSource = 0x00090000;
                
                */

                if (entry->realModeSource != 0)
                {
                        /*
                        memset_(&regs, 0, 0x1C);
                        memset_(&sregs, 0, 0x0C);

                        regs.w.ax = 0x0200;
                        regs.h.bl = (BYTE)entry->interruptNumber;

                        
                        // здесь программа выполняет похожую операцию,
                        // как в предыдущем фрагменте: получает и сохраняет адрес
                        // старого обработчика прерывания.
                        // но есть важное отличие: теперь используется не DOS INT 21h,
                        // а интерфейс DPMI через INT 31h.

                        // DPMI обрабатывает функцию AX = 0200h и возвращает адрес обработчика Real Mode.
                        // Согласно спецификации DPMI, результат возвращается в регистрах:
                        // - CX — сегмент.
                        // - DX — смещение.
                        

                        // оба показанных тобой фрагмента получают адрес обработчика Real Mode.
                        // разница в том, что первый использует DOS API, а второй — DPMI API.
                        
                        int386_(0x31, &regs, &outRegs);

                        entry->oldRealModeSegment = outRegs.w.cx;
                        entry->oldRealModeOffset = outRegs.w.dx;

                        
                        // Вычисление размера копируемой области.

                        // size = sourceEnd - realModeSource

                        // для INT 09h этот размер 268 байт
                        

                        copySize = entry->sourceEnd - entry->realModeSource;

                        
                        //Выделение Real Mode-памяти.
                        

                        bufferAddress = Allocate_Real_Mode_Buffer(copySize);

                        if (bufferAddress == 0)
                        {
                                Error_MSG();
                        }

                        buffer = (BYTE*)bufferAddress;

                        // копирование исходной области.

                        // размер копирования передаётся через CX.
                        
                        memcpy(buffer, (void*)entry->realModeSource, copySize);

                        */
                }
                else
                {
                        /*
                                Если Real Mode-обработчика нет,
                                используется обычное выделение памяти.
                        */

                        /*
                        
                                для 3-го элемента структуры
                                handlerEntryOffset = 0x0150; // 336 байт

                        */

                        //buffer = (BYTE*)nmalloc_(entry->handlerEntryOffset);
                        buffer = (BYTE*)malloc(entry->handlerEntryOffset);

                        bufferAddress = (BYTE*)buffer;
                }

                /*
                        Сохранение адреса выделенной памяти
                        через указатель из поля +0Eh.
                */

                //*(BYTE*)entry->bufferPointer = bufferAddress;
                *entry->bufferPointer = bufferAddress;

                /*
                        Обнуление выделенной памяти.

                        Размер = WORD [entry + 20h].
                */

                memset((void*)bufferAddress, 0, entry->handlerEntryOffset);

                /*
                        Вызов callback, если он существует.
                */

                if (entry->callback != 0)
                {
                        ((void(__cdecl*)())entry->callback)();
                }

                /*
                        Установка нового DOS-вектора.

                        INT 21h
                        AH = 25h
                        AL = interrupt number
                */

                
				/*
				handlerPointer = (void __far*)Keyboard_Interrupt_Proc;

				entry->handlerOffset = FP_OFF(handlerPointer);
				entry->handlerSegment = FP_SEG(handlerPointer);
				*/
				


				memset(&regs, 0, sizeof(regs));
				memset(&sregs, 0, sizeof(sregs));

				regs.x.eax = 0x2500 + entry->interruptNumber;

				regs.x.edx = entry->handlerOffset;

				sregs.ds = entry->handlerSegment;
				sregs.es = 0;

				int386x(0x21, &regs, &outRegs, &sregs);

                /*
                        Установка Real Mode-вектора,
                        если существует Real Mode-обработчик.
                */

                if (entry->realModeSource != 0)
                {
                        /*
                        memset_(&regs, 0, 0x1C);
                        memset_(&sregs, 0, 0x0C);

                        regs.w.ax = 0x0201;

                        regs.h.bl = (BYTE)entry->interruptNumber;

                        
                        // Линейный адрес обработчика:

                        // bufferAddress + handlerEntryOffset
                        

                        DWORD handlerAddress = bufferAddress + entry->handlerEntryOffset;

                        
                        // Преобразование линейного адреса
                        // в Real Mode segment:offset.
                        

                        regs.w.cx = (WORD)(handlerAddress >> 4);
                        regs.w.dx = (WORD)(handlerAddress & 0x0F);

                        int386x_(0x31, &regs, &outRegs, &sregs);
                        */
                }

                /*
                        Обработчик зарегистрирован.
                */

                entry->registered = 1;

                return;
        }

        /*
                УДАЛЕНИЕ ОБРАБОТЧИКА

                EAX == 0
        */

        if (install != 0)
        {
                return;
        }

        if (entry->registered == 0)
        {
                return;
        }

        /*
                Сбрасываем флаг регистрации.
        */

        entry->registered = 0;

        /*
                Восстановление старого DOS-вектора.
        */

        memset(&regs, 0, 0x1C);
        memset(&sregs, 0, 0x0C);

        regs.w.ax = 0x2500 + entry->interruptNumber;

        regs.w.dx = entry->oldDosOffset;

        sregs.ds = (WORD)entry->oldDosSegmentSlot;

        int386x(0x21, &regs, &outRegs, &sregs);

        /*
                Восстановление старого Real Mode-вектора.
        */

        if (entry->realModeSource != 0)
        {
                /*
                memset_(&regs, 0, 0x1C);
                memset_(&sregs, 0, 0x0C);

                regs.w.ax = 0x0201;

                regs.h.bl = (BYTE)entry->interruptNumber;

                regs.w.cx = entry->oldRealModeSegment;
                regs.w.dx = entry->oldRealModeOffset;

                int386_(0x31, &regs, &outRegs);
                */
        }

        /*
                Освобождение выделенной памяти.
        */

        //bufferAddress = *(DWORD*)entry->bufferPointer;

        if (entry->realModeSource != 0)
        {
                //Free_Mem_Manager((void*)bufferAddress);
        }
        else
        {
                //_nfree_((void*)bufferAddress);
                free((void*)bufferAddress);
        }
}


int joyGetPos(int val)
{
    return 0;
}

void Game_Input_Out_Ports_2()
{

}

/*

void Set_Video_Mode_INT10h(int v_mode)
{
    unsigned char b = (unsigned char)v_mode;

    _asm {
        mov al, b
        mov ah, 0
        int 10h
    }

}
*/

void Set_Video_Mode_INT10h(int v_mode)
{
	union REGS inregs;
	union REGS outregs;

	memset(&inregs, 0, sizeof(inregs));

	inregs.h.ah = 0x00;
	inregs.h.al = (unsigned char)v_mode;

	int386(0x10, &inregs, &outregs);
}


int Set_Video_Mode_640x480(int v_mode)
{
        //VBEInfoBlock_VESA_BLOCK vesa_info;

    int res = Get_VESA_BIOS_Information_Block(&vesa_info);

    //VESA return status from INT OK = 4F
    if (res != 0x4F)
    {
        return 0;
    }

    if (vesa_info.Signature != 0x41534556)
    {
        return 0;
    }

        if (!Check_Video_Mode_List(v_mode))
    {
        return 0;
    }



    //Get_Vid_Mode_Params();
    //Get_Vid_Mode_Params(&Vid_Mode_Params, v_mode);
    Get_Vid_Mode_Params(&vesa_info);

    Set_Video_Mode_640x480_INT(v_mode);

    return 1;
}

/*
void Clear_Back_Buffer()
{

}
*/

int Setup_Mouse1()
{
    return 0;
}

void Setup_Mouse2()
{

}

void Screen_ApplyResolution(double in_screen_size, int requested_video_mode) //int val2_eax)
{
        // на входе VideoMode_Flag1 = 0
        // in_screen_size = 1.0 double
        // requested_video_mode = eax = 1

        // блокировка клавиатуры клавиш смотри Input_Update
        g_ModeLock = 1;

        // если видеорежим не изменился и размер экрана остался прежним, ничего делать не нужно
        if (requested_video_mode == VideoMode_Flag1)
        {
                if (in_screen_size == screen_sizer)
                {
                        // g_ModeLock = 1 уже выполнен, а return не сбрасывает его
                        return;
                }
        }

        /*
    if (val2_eax != VideoMode_Flag1)
    {
        goto label1;
    }

    if (val1 == screen_sizer)
        {
        return;
        }

label1:
*/

        // сохраняем новый размер экрана
        screen_sizer = in_screen_size;

        if (VideoMode_Flag1 < 0)
        {
                if (requested_video_mode == 0)
                {
                        VideoMode_Flag1 = 1;
                }
                else
                {
                        VideoMode_Flag1 = 0;
                }
        }

        if (requested_video_mode != VideoMode_Flag1)
        {
                Switch_Video_Mode();
                //goto On_Exit;
        }
        else
        {
                setup_screen_size();
        }

//On_Exit:

        return;

}

int Switch_Video_Mode()
{

        
        //на входе VideoMode_Flag1 = 0

    if (VideoMode_Flag1 == 0)
    {
        goto label1;
    }

	VideoMode_Flag1 = 0;
    vid_desc.Screen_Width = 320;
    vid_desc.Screen_Height = 200;

    goto label2;

label1:

    VideoMode_Flag1 = 1;
    vid_desc.Screen_Width = 640;
    vid_desc.Screen_Height = 480;

label2:

    vid_desc.VideoMode_Flag = 0;

    Set_Video_Mode_And_Allocate_Vid_Buff(&vid_desc);

    setup_screen_size();

    if (water_variable == 0)
    {
                Prepare_Palette_Transition(1, GameNormalPalette);
    }
    else
    {
                Prepare_Palette_Transition(1, GameWaterPalette);
    }
        
    return 1;

}

void setup_screen_size()
{
    int wwidth = (int)(vid_desc.Screen_Width * screen_sizer);
    int xoff = (vid_desc.Screen_Width - wwidth) / 2;
    int wheight = (int)(vid_desc.Screen_Height * screen_sizer);
    int yoff = (vid_desc.Screen_Height - wheight) / 2;
	

        //параметры phd_InitWindow ниже widht, height умножаются на screen_sizer
        // x, y, width, height нужны для уменьшения увеличения окна игры
        // scrwidth, scrheight - дисплей размеры
        //параметры phd_InitWindow следующие x, y, width, height,
        // nearz, farz, view_angle, scrwidth, scrheight, backbuffer_memory
        // 20480 = 0x5000

        phd_InitWindow(
        xoff, yoff, //текущее смещение окна игры слева-справа с учетом screen_sizer - когда пользователь жмет F2,F3
        wwidth, wheight, //текущие размеры окна игры с учетом screen_sizer - когда пользователь жмет F2,F3
        Z_NEAR,
        DRAW_DISTANCE_MAX,//Z_FAR,
        GAME_FOV,
        vid_desc.Screen_Width, //разрешение дисплея X
        vid_desc.Screen_Height, //разрешение дисплея Y
			vid_desc.BackBuffer_for_3d_game);

    vid_desc.Scaled_Screen_Width = wwidth;
    vid_desc.Scaled_Screen_Height = wheight;
    vid_desc.xoff = xoff;
    vid_desc.yoff = yoff;

    if (ScreenSizeInBytes_WidthXHeight == 0)
    {
        ScreenSizeInBytes_WidthXHeight = 0x4B000; // 640 * 480

        BackBuffer_for_2d_pictures = (unsigned char*)malloc(0x4B000);

        if (BackBuffer_for_2d_pictures == 0)
        {
            printf("ERROR: Could not allocate enough memory");
        }
    }
}

/*
void palette_manipulations(Color_Palette* pal)
{

}
*/

void palette_manipulations(uint32_t frames, uint8_t* new_palette)
{
    // frames = делитель (например 60 кадров)
    // new_palette = edx (куда фейдимся)

    // Если палитра не модифицируется — копируем текущую в "from"
    //FROM = текущий FINAL после прошлого fade
    /*
    Происходит так :
        Первый fade :
        from = A
        to = B
        Второй fade(после завершения) :
        from = B   ?(берётся уже итог предыдущего fade)
        to = C
    */
    if (Flag_Modify_Palette == 0)
    {
        // копируем 768 байт (256 * RGB)
        for (int i = 0; i < 0x300; i++)
        {
            current_palette[i] = final_palette[i];
        }
    }

    // устанавливаем целевую палитру
    copy_of_original_pallete = new_palette;

    // eax = 0x3F00 = 16128
    uint32_t value = 0x3F00;

    // делим на количество кадров ? шаг за кадр
    // аналог div (edx = 0)
    val_step_palette_268 = value / frames;

    // устанавливаем максимум (стартовое значение)
    val_max_curr_palette_16128 = 0x3F00;

    // включаем fade
    Palette_Flag = 1;
}


int Get_Vid_Mode_Params(VBEInfoBlock_VESA_BLOCK* info)//(VBE_ModeInfo* v_param, int v_mode) //(VBEInfoBlock_VESA_BLOCK* info)
{
        // AX = 0x4F00 (Get VBE Controller Information)
        int ret = Run_DPMI_Interrupt_Get_Vesa(0x4F01);

        // rep movsd (ECX = 16)
        // копирование 64 байт
        memcpy((void*)info, (void*)VESA_VideoModeParams_PTR, 16 * sizeof(uint32_t));


        //return 0x4F;
        return ret;
}

/*

int Set_Video_Mode_640x480_INT(int video_mode)
{
                unsigned int result = 0;
                unsigned int current_mode = 0;

                // Устанавливаем видеорежим.
                _asm
                {
                        mov bx, word ptr video_mode
                        mov ax, 4F02h
                        int 10h

                        cmp ax, 004Fh
                        jnz mode_error

                        // Получаем текущий видеорежим.
                        mov ax, 4F03h
                        int 10h

                        // Сохраняем полученный режим.
                        mov current_mode, ebx

                        // Сравниваем режимы без старшего флага.
                        mov cx, word ptr video_mode
                        and cx, 7FFFh

                        and bx, 7FFFh

                        cmp cx, bx
                        jnz mode_error

                        mov result, eax
                        jmp mode_done

                mode_error :
                        xor eax, eax
                        mov result, eax

                mode_done :
                }

                return result;
        
        
}

*/

int Set_Video_Mode_640x480_INT(int video_mode)
{
	union REGS inregs;
	union REGS outregs;

	unsigned int result = 0;
	unsigned int current_mode = 0;

	// Устанавливаем видеорежим.
	memset(&inregs, 0, sizeof(inregs));

	inregs.w.ax = 0x4F02;
	inregs.w.bx = (unsigned short)video_mode;

	int386(0x10, &inregs, &outregs);

	if (outregs.w.ax != 0x004F)
	{
		return 0;
	}

	// Получаем текущий видеорежим.
	memset(&inregs, 0, sizeof(inregs));

	inregs.w.ax = 0x4F03;

	int386(0x10, &inregs, &outregs);

	// Сохраняем полученный режим.
	current_mode = outregs.x.ebx;

	// Сравниваем режимы без старшего флага.
	unsigned int requested_mode = (unsigned int)video_mode & 0x7FFF;
	current_mode &= 0x7FFF;

	if (requested_mode != current_mode)
	{
		return 0;
	}

	result = outregs.x.eax;

	return result;
}


void IncreaseScreenSize(void)
{
    screen_sizer += 0.08;
    if (screen_sizer > 1.0)
    {
        screen_sizer = 1.0;
    }

    game_sizer = screen_sizer;

    setup_screen_size();

    //Clear_Back_Buffer();
	ClearBackBuffer();
    Copy_BackBuff_To_Screen();

}

void DecreaseScreenSize(void)
{
    screen_sizer -= 0.08;
    if (screen_sizer < 0.44)
        screen_sizer = 0.44;

    game_sizer = screen_sizer;

    setup_screen_size();

    //Clear_Back_Buffer();
	ClearBackBuffer();
    Copy_BackBuff_To_Screen();

}

void Copy_BackBuff_To_Screen()
{

}

int Check_Video_Mode_List(uint16_t mode)
{
    //VBEInfoBlock_VESA_BLOCK vesa_info;
    
    //uint16_t* list = (uint16_t*)vesa_info.Video_Modes_List;

        uint32_t far_ptr = (uint32_t)vesa_info.Video_Modes_List;

        uint32_t ecx = far_ptr;
        uint32_t eax = far_ptr;

        ecx >>= 12;
        eax &= 0xFFFF;

        ecx &= 0xFFFF0;

        ecx += eax;

        uint16_t *list = (uint16_t*)(ecx);

    while (*list != 0xFFFF)
        //while (*list != 0x103)
    {
        if (*list == mode)
        {

                        return 1;
        }

        list++;
    }

    return 0;
}
