#pragma once

// Small native drawing helpers shared by the popup UI.
// GDI/GDI+ and DWM only - no extra UI framework, process or dll to load.
// Everything here must be called from the UI thread.
namespace ModernUI
{
	// Code points shared by "Segoe Fluent Icons" (Win 11) and "Segoe MDL2 Assets" (Win 10)
	enum Glyph : wchar_t
	{
		GLYPH_NONE = 0,
		GLYPH_SEARCH = 0xE721,
		GLYPH_CLEAR = 0xE711,
		GLYPH_CHEVRON_DOWN = 0xE70D,
		GLYPH_CHEVRON_UP = 0xE70E,
		GLYPH_CHEVRON_LEFT = 0xE76B,
		GLYPH_CHEVRON_RIGHT = 0xE76C,
		GLYPH_BACK = 0xE72B,
		GLYPH_MORE = 0xE712,
		GLYPH_FOLDER = 0xE8B7,
		GLYPH_PIN = 0xE718,
		GLYPH_STAR = 0xE735,
		GLYPH_KEY = 0xE8D7,
		GLYPH_SETTINGS = 0xE713,
		GLYPH_COPY = 0xE8C8,
		GLYPH_KEYBOARD = 0xE765,
		GLYPH_LIST = 0xE8FD,
		GLYPH_PEOPLE = 0xE716,
		GLYPH_CHART = 0xE9D9,
		GLYPH_INFO = 0xE946,
		GLYPH_CHECK = 0xE73E,
		GLYPH_CLOSE = 0xE8BB,
		GLYPH_MINIMIZE = 0xE921,
		GLYPH_MAXIMIZE = 0xE922
	};

	// false on systems without an icon font (Win 7/8), callers then use the png resources
	bool HasGlyphFont();
	void DrawGlyph(CDC *pDC, Glyph glyph, const CRect &rc, int pixelSize, COLORREF color);

	void FillRoundRect(CDC *pDC, const CRect &rc, int radius, COLORREF fill);
	void FillRoundRect(CDC *pDC, const CRect &rc, int radius, COLORREF fill, COLORREF border, int borderWidth);

	// Fonts shipped in the Fonts folder, private to this process so nothing gets installed
	void LoadBundledFonts();

	// percent = how much of "to" ends up in the result
	COLORREF Blend(COLORREF from, COLORREF to, int percent);
	bool IsDark(COLORREF color);

	// Rounded corners and shadow drawn by the window manager, false when not supported (before Win 11)
	bool EnableRoundedCorners(HWND hWnd);
	void SetFrameColor(HWND hWnd, COLORREF color);

	// Light/dark scroll bars of a standard control
	void SetScrollBarTheme(HWND hWnd, bool dark);

	// Light/dark popup menus, no-op where the OS doesn't support it
	void SetMenuTheme(bool dark);

	// Compact, language neutral age: "now", "5m", "3h", "2d", then the short local date
	CString FormatAge(__int64 copiedTime, __int64 now);
}
