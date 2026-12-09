#include "screen.h"
#include "vars.h"
#include "main.h"

/*
#include "3dsystem/3d_gen.h"
#include "3dsystem/matrix.h"
#include "config.h"
#include "game/output.h"
#include "game/viewport.h"
#include "global/vars.h"

*/

#include <math.h>

static int32_t m_ResolutionIdx = 0;
static int32_t m_PendingResolutionIdx = 0;

/*
bool Screen_SetResIdx(int32_t idx)
{
	if (idx >= 0 && idx < RESOLUTIONS_SIZE) {
		m_PendingResolutionIdx = idx;
		return true;
	}
	return false;
}

bool Screen_SetPrevRes()
{
	if (m_PendingResolutionIdx - 1 >= 0) {
		m_PendingResolutionIdx--;
		return true;
	}
	return false;
}

bool Screen_SetNextRes()
{
	if (m_PendingResolutionIdx + 1 < RESOLUTIONS_SIZE) {
		m_PendingResolutionIdx++;
		return true;
	}
	return false;
}

int32_t Screen_GetResIdx()
{
	return m_ResolutionIdx;
}

*/

/*
int32_t phd_winwidth { return SCREEN_WIDTH; }

int32_t phd_winheight { return SCREEN_HEIGHT; }
*/

/*
функции Screen_GetResWidth Screen_GetResHeight
не возвращают переменные SCREEN_WIDTH и SCREEN_HEIGHT
в phd_AlterFOV
поэтому захардкодил 640 480
в backbuffer create возвращает хорошо 640 480
*/


/*

int32_t phd_winwidth { return 640; }

int32_t phd_winheight { return 480; }

*/



/*
int32_t Screen_GetPendingResIdx()
{
	return m_PendingResolutionIdx;
}

int32_t Screen_GetPendingResWidth()
{
	return g_AvailableResolutions[m_PendingResolutionIdx].width;
}

int32_t Screen_GetPendingResHeight()
{
	return g_AvailableResolutions[m_PendingResolutionIdx].height;
}

*/
int32_t Screen_GetResWidthDownscaled()
{
	return phd_winwidth * PHD_ONE / Screen_GetRenderScale(PHD_ONE);
}

int32_t Screen_GetResHeightDownscaled()
{
	return phd_winheight * PHD_ONE / Screen_GetRenderScale(PHD_ONE);
}

int32_t Screen_GetRenderScale(int32_t unit)
{
	int32_t baseWidth = 640;
	int32_t baseHeight = 480;
	int32_t scale_x = phd_winwidth > baseWidth
						  ? (int)((double)phd_winwidth * unit *
								  g_Config.ui.text_scale)
								//? ((double)phd_winwidth * unit * 1.0f)
								/ baseWidth
						  : (int)(unit * g_Config.ui.text_scale);
	//: unit * 1.0f;
	int32_t scale_y =
		phd_winheight > baseHeight
			? (int)((double)phd_winheight * unit *
					g_Config.ui.text_scale)
				  //? ((double)phd_winheight * unit * 1.0f)
				  / baseHeight
			: (int)(unit * g_Config.ui.text_scale);
	//: unit * 1.0f;
	return MIN(scale_x, scale_y);
}


int32_t Screen_GetRenderScaleGLRage(int32_t unit)
{
	// GLRage-style UI scaler
	double result = phd_winwidth;
	result *= unit;
	result /= 800.0;

	// only scale up, not down
	if (result < unit) {
		result = unit;
	}

	int32_t round = (int)result;

	return round;


	//return round(result);
}
/*
void Screen_ApplyResolution()
{
	m_ResolutionIdx = m_PendingResolutionIdx;
	Output_ApplyResolution();

	int32_t width = phd_winwidth;
	int32_t height = phd_winheight;
	ViewPort_Init(width, height);

	phd_ResetMatrixStack();
	phd_AlterFOV(g_Config.fov_value * PHD_DEGREE);
}
*/

/*
int32_t Center_X_Screen { return (int)(phd_winwidth / 2.0f); }

int32_t Center_Y_Screen { return (int)(phd_winheight / 2.0f); }
*/
