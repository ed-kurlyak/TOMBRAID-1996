#include "overlay.h"
#include "screen.h"
#include "text.h"
#include "bbuffer.h"
#include "const.h"
#include "draw.h"
#include "types.h"
#include "vars.h"
#include "main.h"

#include <stdio.h>
#include <memory.h> //для memset

#define COLOR_STEPS 5
#define MAX_PICKUP_COLUMNS 4
#define MAX_PICKUPS 16

TEXTSTRING *m_AmmoText = NULL;
TEXTSTRING *m_FPSText = NULL;
static int16_t m_BarOffsetY[6] = {0};
static DISPLAYPU m_Pickups[MAX_PICKUPS] = {0};

static RGB888 m_ColorBarMap[][COLOR_STEPS] = {
        // gold
        {{112, 92, 44},
        {164, 120, 72},
        {112, 92, 44},
        {88, 68, 0},
        {80, 48, 20}},
        // blue
        {{100, 116, 100},
         {92, 160, 156},
         {100, 116, 100},
         {76, 80, 76},
         {48, 48, 48}},
        // grey
        {{88, 100, 88},
        {116, 132, 116},
        {88, 100, 88},
        {76, 80, 76},
        {48, 48, 48}},
        // red
        {{160, 40, 28},
        {184, 44, 32},
        {160, 40, 28},
        {124, 32, 32},
        {84, 20, 32}},
        // silver
        {{150, 150, 150},
         {230, 230, 230},
         {200, 200, 200},
         {140, 140, 140},
         {100, 100, 100}},
        // green
        {{100, 190, 20},
         {130, 230, 30},
         {100, 190, 20},
         {90, 150, 15},
         {80, 110, 10}},
        // gold2
        {{220, 170, 0},
        {255, 200, 0},
        {220, 170, 0},
        {185, 140, 0},
        {150, 100, 0}},
        // blue2
        {{0, 170, 220},
        {0, 200, 255},
        {0, 170, 220},
        {0, 140, 185},
        {0, 100, 150}},
        // pink
        {{220, 140, 170},
         {255, 150, 200},
         {210, 130, 160},
         {165, 100, 120},
         {120, 60, 70}},
};

//static void Overlay_GetBarLocation(int8_t bar_location, int32_t width, int32_t height, int32_t *x, int32_t *y);
//static void S_DrawHealthBar(int32_t value, int32_t value_max, int32_t bar_type);

/*
static void Overlay_OnAmmoTextRemoval(const TEXTSTRING *textstring);
static void Overlay_OnFPSTextRemoval(const TEXTSTRING *textstring);
*/

/*
static void Overlay_GetBarLocation(int8_t bar_location, int32_t width,
                                                                   int32_t height, int32_t *x, int32_t *y)
{
        const int32_t screen_margin_h = 20;
        const int32_t screen_margin_v = 18;
        const int32_t bar_spacing = 8;

        *x = screen_margin_h;

        if (bar_location == T1M_BL_TOP_LEFT || bar_location == T1M_BL_BOTTOM_LEFT)
        {
                *x = screen_margin_h;
        }
        else if (bar_location == T1M_BL_TOP_RIGHT ||
                         bar_location == T1M_BL_BOTTOM_RIGHT)
        {
                int a = Screen_GetResWidthDownscaled();

                *x = Screen_GetResWidthDownscaled() -
                         (int)(width * g_Config.ui.bar_scale) - screen_margin_h;
        }
        else
        {
                *x = (Screen_GetResWidthDownscaled() - width) / 2;
        }

        *y = screen_margin_v + m_BarOffsetY[bar_location];

        if (bar_location == T1M_BL_TOP_LEFT || bar_location == T1M_BL_TOP_CENTER ||
                bar_location == T1M_BL_TOP_RIGHT)
        {
                *y = screen_margin_v + m_BarOffsetY[bar_location];
        }
        else
        {
                *y = Screen_GetResHeightDownscaled() -
                         (int)(height * g_Config.ui.bar_scale) - screen_margin_v -
                         m_BarOffsetY[bar_location];
        }

        m_BarOffsetY[bar_location] += height + bar_spacing;
}
*/


void S_DrawHealthBar(int health)
{
	int healthBarWidth = health;

	InsertLine(7, 7, 109, 7, -100, 0);

	InsertLine(7, 8, 109, 8, -100, 0);
	InsertLine(7, 9, 109, 9, -100, 0);
	InsertLine(7, 10, 109, 10, -100, 0);
	InsertLine(7, 11, 109, 11, -100, 0);
	InsertLine(7, 12, 109, 12, -100, 0);
	InsertLine(7, 13, 109, 13, -100, 0);

	InsertLine(6, 14, 110, 14, -200, 17);
	InsertLine(110, 6, 110, 14, -200, 17);

	InsertLine(6, 6, 110, 6, -300, 19);
	InsertLine(6, 6, 6, 14, -300, 19);

	if (healthBarWidth == 0)
	{
		return;
	}

	healthBarWidth += 8;

	InsertLine(8, 8, healthBarWidth, 8, -400, 8);
	InsertLine(8, 9, healthBarWidth, 9, -400, 11);
	InsertLine(8, 10, healthBarWidth, 10, -400, 8);
	InsertLine(8, 11, healthBarWidth, 11, -400, 6);
	InsertLine(8, 12, healthBarWidth, 12, -400, 24);
}


void S_DrawAirBar(int32_t value)
{
	int32_t width = value;

	int32_t y = vid_desc.Scaled_Screen_Width;

	int32_t x1 = y - 110;
	int32_t x2 = y - 9;
	int32_t x3 = y - 111;

	// Верхняя и нижняя горизонтальные линии рамки.
	InsertLine(x3, 7, x2, 7, -100, 0);
	InsertLine(x3, 8, x2, 8, -100, 0);
	InsertLine(x3, 9, x2, 9, -100, 0);
	InsertLine(x3, 10, x2, 10, -100, 0);
	InsertLine(x3, 11, x2, 11, -100, 0);
	InsertLine(x3, 12, x2, 12, -100, 0);
	InsertLine(x3, 13, x2, 13, -100, 0);

	// Декоративные линии.
	InsertLine(x1 - 2, 14, x1 + 102, 14, -200, 17);
	InsertLine(x1 + 102, 6, x1 + 102, 14, -200, 17);
	InsertLine(x1 - 2, 6, x1 + 102, 6, -300, 19);
	InsertLine(x1 - 2, 6, x1 - 2, 14, -300, 19);

	// Заполнение индикатора.
	if (value > 0)
	{
		int32_t fillEnd = x1 + width;

		InsertLine(x1, 8, fillEnd, 8, -400, 32);
		InsertLine(x1, 9, fillEnd, 9, -400, 41);
		InsertLine(x1, 10, fillEnd, 10, -400, 32);
		InsertLine(x1, 11, fillEnd, 11, -400, 19);
		InsertLine(x1, 12, fillEnd, 12, -400, 21);
	}
}

void S_DrawEnemyBar(int health, int amount_health)
{
	int enemyBarWidth = health * 100 / amount_health;

	int height = vid_desc.Scaled_Screen_Height;

	InsertLine(7, height - 7, 109, height - 7, -100, 0);
	InsertLine(7, height - 8, 109, height - 8, -100, 0);
	InsertLine(7, height - 9, 109, height - 9, -100, 0);
	InsertLine(7, height - 10, 109, height - 10, -100, 0);
	InsertLine(7, height - 11, 109, height - 11, -100, 0);
	InsertLine(7, height - 12, 109, height - 12, -100, 0);
	InsertLine(7, height - 13, 109, height - 13, -100, 0);

	InsertLine(6, height - 14, 110, height - 14, -200, 17);
	InsertLine(110, height - 6, 110, height - 14, -200, 17);

	InsertLine(6, height - 6, 110, height - 6, -300, 19);
	InsertLine(6, height - 6, 6, height - 14, -300, 19);

	if (enemyBarWidth == 0)
	{
		return;
	}

	enemyBarWidth += 8;

	InsertLine(8, height - 8, enemyBarWidth, height - 8, -400, 32);
	InsertLine(8, height - 9, enemyBarWidth, height - 9, -400, 41);
	InsertLine(8, height - 10, enemyBarWidth, height - 10, -400, 32);
	InsertLine(8, height - 11, enemyBarWidth, height - 11, -400, 19);
	InsertLine(8, height - 12, enemyBarWidth, height - 12, -400, 21);

	/*

	этот код для 640 на 480 для проверки, выше сделал и для 320 на 200

	InsertLine(7, 473, 109, 473, -100, 0);
	InsertLine(7, 472, 109, 472, -100, 0);
	InsertLine(7, 471, 109, 471, -100, 0);
	InsertLine(7, 470, 109, 470, -100, 0);
	InsertLine(7, 469, 109, 469, -100, 0);
	InsertLine(7, 468, 109, 468, -100, 0);
	InsertLine(7, 467, 109, 467, -100, 0);

	InsertLine(6, 466, 110, 466, -200, 17);
	InsertLine(110, 474, 110, 466, -200, 17);

	InsertLine(6, 474, 110, 474, -300, 19);
	InsertLine(6, 474, 6, 466, -300, 19);

	if (enemyBarWidth == 0)
	{
		return;
	}

	enemyBarWidth += 8;

	
	InsertLine(8, 472, enemyBarWidth, 472, -400, 8);
	InsertLine(8, 471, enemyBarWidth, 471, -400, 11);
	InsertLine(8, 470, enemyBarWidth, 470, -400, 8);
	InsertLine(8, 469, enemyBarWidth, 469, -400, 6);
	InsertLine(8, 468, enemyBarWidth, 468, -400, 24);
	*/

	
}

/*
static void S_DrawHealthBar(int32_t value, int32_t value_max, int32_t bar_type)
{


        static int32_t blink_counter = 0;
        const int32_t percent_max = 100;

        //если hit points < 0
        if (value < 0)
        {
                value = 0;
        }
        //если hit points > 1000
        else if (value > value_max)
        {
                value = value_max;
        }

        //переводим значение в диапазон от 0 до 100
        //так как 100 это ширина полоски в пикселях
        int32_t percent = value * 100 / value_max;

        const RGB888 rgb_bgnd = {0, 0, 0};
        const RGB888 rgb_border_light = {128, 128, 128};
        const RGB888 rgb_border_dark = {64, 64, 64};

        //ширина полоски в пикселях
        int32_t width = 100;
        //высота полоски в пикселях
        int32_t height = 5;
        //цвет полоски
        int16_t bar_color = bar_type;

        //позиция полоски по x,y в экранных координатах
        //левый верхний угол полоски
        int32_t x = 0;
        int32_t y = 0;

        if (bar_type == BT_LARA_HEALTH)
        {
                Overlay_GetBarLocation(g_Config.healthbar_location, width, height, &x, &y);
                bar_color = g_Config.healthbar_color;
        }
        else if (bar_type == BT_LARA_AIR)
        {
                Overlay_GetBarLocation(g_Config.airbar_location, width, height, &x, &y);
                bar_color = g_Config.airbar_color;
        }
        else if (bar_type == BT_ENEMY_HEALTH)
        {
                Overlay_GetBarLocation(g_Config.enemy_healthbar_location, width, height, &x, &y);
                bar_color = g_Config.enemy_healthbar_color;
        }

        int32_t padding = phd_winwidth <= 800 ? 1 : 2;

        int32_t border = 1;
        
        int32_t sx = Screen_GetRenderScale(x) - padding;
        int32_t sy = Screen_GetRenderScale(y) - padding;
        int32_t sw = (int)(Screen_GetRenderScale(width) * g_Config.ui.bar_scale) + padding * 2;
        int32_t sh = (int)(Screen_GetRenderScale(height) * g_Config.ui.bar_scale) + padding * 2;

        // border
        S_Output_DrawScreenFlatQuad(sx - border, sy - border, sw + border,
                                                          sh + border, rgb_border_dark, 200);
        S_Output_DrawScreenFlatQuad(sx, sy, sw + border, sh + border,
                                                          rgb_border_light, 200);

        // background
        S_Output_DrawScreenFlatQuad(sx, sy, sw, sh, rgb_bgnd, 190);

        const int32_t blink_interval = 20;
        const int32_t blink_threshold = bar_type == BT_ENEMY_HEALTH ? 0 : 20;
        int32_t blink_time = blink_counter++ % blink_interval;
        int32_t blink = percent <= blink_threshold && blink_time > blink_interval / 2;

        if (percent && !blink)
        {
                width = width * percent / percent_max;

                sx = Screen_GetRenderScale(x);
                sy = Screen_GetRenderScale(y);
                sw = (int)(Screen_GetRenderScale(width) * g_Config.ui.bar_scale);
                sh = (int)(Screen_GetRenderScale(height) * g_Config.ui.bar_scale);
                
                for (int i = 0; i < COLOR_STEPS; i++)
                {
                        RGB888 color = m_ColorBarMap[bar_color][i];
                        int32_t lsy = sy + i * sh / COLOR_STEPS;
                        int32_t lsh = sy + (i + 1) * sh / COLOR_STEPS - lsy;
                        //S_Output_DrawScreenFlatQuad(sx, lsy, sw, lsh, color, 180);
						S_Output_DrawScreenFlatQuad(sx, lsy, sw, lsh, color, 180);
                }
        }
		
}

*/

/*
static void Overlay_OnAmmoTextRemoval(const TEXTSTRING *textstring)
{
        m_AmmoText = NULL;
}


static void Overlay_OnFPSTextRemoval(const TEXTSTRING *textstring)
{
        m_FPSText = NULL;
}
*/
void Overlay_Init()
{
        for (int i = 0; i < MAX_PICKUPS; i++)
        {
                m_Pickups[i].duration = 0;
        }
}

/*
void DrawHealthBar()
{
		static int32_t old_hit_points = 0;

		for (int i = 0; i < 6; i++)
		{
				m_BarOffsetY[i] = 0;
		}

		int hit_points = g_LaraItem->hit_points;

		if (hit_points < 0)
		{
				hit_points = 0;
		}
		else if (hit_points > LARA_HITPOINTS)
		{
				hit_points = LARA_HITPOINTS;
		}

		if (old_hit_points != hit_points)
		{
				old_hit_points = hit_points;
				g_HealthBarTimer = 40;
		}

		if (g_HealthBarTimer < 0)
		{
				g_HealthBarTimer = 0;
		}

		int32_t show = g_HealthBarTimer > 0 || hit_points <= 0 ||
								   g_Lara.gun_status == LGS_READY;

		show |= hit_points <= (LARA_HITPOINTS * 20) / 100;

		if (!show)
		{
				return;
		}

		S_DrawHealthBar(hit_points, LARA_HITPOINTS, BT_LARA_HEALTH);
}

*/

void DrawHealthBar()
{
	static int32_t old_hit_points = 0;

	int hit_points = g_LaraItem->hit_points;

	if (hit_points < 0)
	{
		hit_points = 0;
	}
	else if (hit_points > LARA_HITPOINTS)
	{
		hit_points = LARA_HITPOINTS;
	}

	if (hit_points != old_hit_points)
	{
		old_hit_points = hit_points;
		g_HealthBarTimer = 40;
	}

	if (g_HealthBarTimer < 0)
	{
		g_HealthBarTimer = 0;
	}

	if (g_HealthBarTimer <= 0)
	{
		if (hit_points <= 0)
		{
			goto DRAW;
		}

		if (g_Lara.gun_status != LGS_READY)
		{
			return;
		}
	}

DRAW:

	S_DrawHealthBar(hit_points / 10);
}


void DrawAirBar()
{

		int32_t value;

		if (g_Lara.water_status == LWS_UNDERWATER || g_Lara.water_status == LWS_SURFACE)
		{
			if (g_Lara.air < 0)
			{
				g_Lara.air = 0;
			}
			else if (g_Lara.air > 0x708)
			{
				g_Lara.air = 0x708;
			}

			int32_t result = g_Lara.air * 100;

			S_DrawAirBar(result / 0x708); //1800
		}
	







	/*
        int32_t show = g_Lara.water_status == LWS_UNDERWATER ||
                                   g_Lara.water_status == LWS_SURFACE;

        if (!show)
        {
                return;
        }

        show |= g_Lara.air <= (LARA_AIR * 20) / 100;

        int air = g_Lara.air;
        if (air < 0)
        {
                air = 0;
        }
        else if (g_Lara.air > LARA_AIR)
        {
                air = LARA_AIR;
        }

        S_DrawHealthBar(air, LARA_AIR, BT_LARA_AIR);
		*/
}

void DrawEnemyBar()
{

	if (g_Config.enable_enemy_healthbar != 1 || g_Lara.target == NULL)
	{
		return;
	}

	if (g_Lara.target->hit_points <= 0)
	{
		return;
	}

    S_DrawEnemyBar(g_Lara.target->hit_points, g_Objects[g_Lara.target->object_number].hit_points);

	
}



void DrawAmmoInfo()
{
	char ammostring[80];

	//в файле tomb.exe в этом месте идет копирование 0x14 dword (20 * 4 = 80) из глобальной обнуленной переменной в ammostring
	memset(ammostring, 0, 80);

		if (g_Lara.gun_status == LGS_READY && g_OverlayFlag > 0 && g_GameFinished == 0)
		{
			switch (g_Lara.gun_type)
			{
			case LGT_PISTOLS:
				return;
			case LGT_MAGNUMS:
				sprintf(ammostring, "%5d B", g_Lara.magnums.ammo);
				break;
			case LGT_UZIS:
				sprintf(ammostring, "%5d C", g_Lara.uzis.ammo);
				break;
			case LGT_SHOTGUN:
				sprintf(ammostring, "%5d A", g_Lara.shotgun.ammo / SHOTGUN_AMMO_CLIP);
				break;
			default:
				return;
			}
		}
		else
        {
                if (m_AmmoText != 0)
                {
                        Text_Remove(m_AmmoText);
                        m_AmmoText = NULL;
                }

                return;
        }

		if (ammostring[0] != 0)
		{
			for (int i = 0; ammostring[i] != 0; i++)
			{
				if (ammostring[i] == 32)
				{
					continue;
				}
				else if (ammostring[i] - 'A' >= 0)
				{
					ammostring[i] += 12 - 'A';
				}
				else
				{
					ammostring[i] += 1 - '0';
				}
			}
		}


        if (m_AmmoText)
        {
                Text_ChangeText(m_AmmoText, ammostring);
        }
        else
        {

				m_AmmoText = Text_Create(-17, 22, ammostring);

                Text_AlignRight(m_AmmoText, 1);
        }

}

void DrawPickups()
{
        static int32_t old_game_timer = 0;
        int16_t time = g_SaveGame.timer - old_game_timer;
        old_game_timer = g_SaveGame.timer;

        if (time > 0 && time < 60)
        {
                int32_t sprite_height =
                        MIN(phd_winwidth, phd_winheight * 320 / 200) / 10;
                int32_t sprite_width = sprite_height * 4 / 3;
                int32_t y = phd_winheight - sprite_height;
                int32_t x = phd_winwidth - sprite_height;
                for (int i = 0; i < MAX_PICKUPS; i++)
                {
                        DISPLAYPU *pu = &m_Pickups[i];
                        pu->duration -= time;
                        if (pu->duration <= 0)
                        {
                                pu->duration = 0;
                        }
                        else
                        {
                                Output_DrawUISprite(x, y, Screen_GetRenderScaleGLRage(12288),
                                                                        pu->sprnum, 4096);

                                if (i % MAX_PICKUP_COLUMNS == MAX_PICKUP_COLUMNS - 1)
                                {
                                        x = phd_winwidth - sprite_height;
                                        y -= sprite_height;
                                }
                                else
                                {
                                        x -= sprite_width;
                                }
                        }
                }
        }
}

/*
int32_t Screen_GetRenderScaleGLRage(int32_t unit)
{
        // GLRage-style UI scaler
        double result = phd_winwidth;
        result *= unit;
        result /= 800.0;

        // only scale up, not down
        if (result < unit)
        {
                result = unit;
        }

        int32_t round = (int)result;

        return round;
}
*/

void DrawFPSInfo()
{

	if(!g_ShowFPS)
		return; 

        static int32_t elapsed = 0;

        if (g_Config.render_flags.fps_counter)
        {
            //if (GetTickCount() - elapsed >= 1000)
			if (Frame_Counter - elapsed >= 60)
			//if ((Frame_Counter % 60) == 0)
                {
                        if (m_FPSText)
                        {
							char fps_buf[20];
							sprintf(fps_buf, "%d FPS", g_FPSCounter);
							Text_ChangeText(m_FPSText, fps_buf);
                        }
                        else
                        {
                                char fps_buf[20];
                                sprintf(fps_buf, "0 FPS");
                                // m_FPSText = Text_Create(10, 30, fps_buf);
                                m_FPSText = Text_Create(10, 45, fps_buf);
                                // m_FPSText->on_remove = Overlay_OnFPSTextRemoval;
                        }
                        g_FPSCounter = 0;
                        //elapsed = GetTickCount();
						elapsed = Frame_Counter;
                }
        }
        else if (m_FPSText)
        {
                Text_Remove(m_FPSText);
                m_FPSText = NULL;
                g_FPSCounter = 0;
        }

}

void DrawGameInfo()
{
		DrawAmmoInfo();
		DrawFPSInfo();
		T_DrawText();

        if (g_OverlayFlag > 0)
        {
                DrawHealthBar();
                DrawAirBar();
                DrawEnemyBar();
                DrawPickups();
        }
}

void Overlay_AddPickup(int16_t object_num)
{
        for (int i = 0; i < MAX_PICKUPS; i++)
        {
                if (m_Pickups[i].duration <= 0)
                {
                        m_Pickups[i].duration = 75;
                        m_Pickups[i].sprnum = g_Objects[object_num].mesh_index;
                        return;
                }
        }
}

void Overlay_MakeAmmoString(char *string)
{
        char *c;

        for (c = string; *c != 0; c++)
        {
                if (*c == 32)
                {
                        continue;
                }
                else if (*c - 'A' >= 0)
                {
                        *c += 12 - 'A';
                }
                else
                {
                        *c += 1 - '0';
                }
        }
}
