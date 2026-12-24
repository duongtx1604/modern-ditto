#pragma once

// Popup of the themes with a drawing (Decoration in the theme file). Must be called from the UI thread.
// It is drawn once for each window size and theme, painting only copies parts of it.
namespace ThemeDecor
{
	// The window with the drawing, its child windows show their part of it
	void SetWindow(HWND popup);

	// False when the theme has no drawing
	bool IsActive();

	// Round background for the buttons, so that the lines are not behind them.
	// percent is how much of the text color is in it, for the hover and the pressed state
	void DrawChip(CDC *pDC, const CRect &rc, int percent = 0);

	// Paints rc of the window with the drawing. When the theme has none, or when the window isn't part of the popup,
	// nothing is painted and the result is false. windowDc: rc and hdc include the caption and the borders
	bool Fill(HWND hWnd, HDC hdc, const CRect &rc, bool windowDc = false);

	// Background of the selected row or the row under the mouse, with more of the drawing. False when nothing is painted
	bool DrawRow(HWND hWnd, HDC hdc, const CRect &rc, int radius, COLORREF background, bool selected);
}
