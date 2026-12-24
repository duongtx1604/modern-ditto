#pragma once

#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>

// The drawings of the decorated themes: one abstract drawing of thin lines that starts in the upper right corner of the
// popup and fades out before the clips. The selected row shows more of the same drawing.
// Made from code so there are no image files to load. Only depends on GDI+
namespace ThemeArt
{
	struct Style
	{
		CStringW name; // sakura, snow, stars, waves, maple, lotus, aurora, bamboo, newyear, peaks
		COLORREF color1; // lines in the corner and the light behind them
		COLORREF color2; // lines further away
		float header; // where the lines get weak because the clips begin, from the top at 96 dpi
	};

	enum Layer { LAYER_WINDOW, LAYER_SELECTED, LAYER_HOVER };

	// All lines with their full strength on a transparent bitmap with the size of the window, scale is 1 for 96 dpi
	void DrawLines(Gdiplus::Bitmap &lines, float scale, const Style &style);

	// The lines on a background, as strong as the layer needs them. Both bitmaps have the same size
	void Compose(Gdiplus::Bitmap &lines, Gdiplus::Bitmap &target, float scale, COLORREF background, const Style &style, Layer layer);
}
