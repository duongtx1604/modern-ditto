#include "stdafx.h"
#include "ModernUI.h"
#include "CP_Main.h"
#include "Options.h"
#include <gdiplus.h>
#include <dwmapi.h>
#include <uxtheme.h>

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "uxtheme.lib")

namespace
{
	// Not in the 19041 sdk headers, values are from the Windows 11 dwmapi.h
	const DWORD DWMWA_CORNER_PREFERENCE_ = 33;
	const DWORD DWMWA_BORDER_COLOR_ = 34;
	const int DWMWCP_ROUND_ = 2;

	const int GLYPH_CACHE_SIZE = 8;

	struct GlyphFont
	{
		int pixelSize;
		HFONT font;
	};

	GlyphFont g_glyphFonts[GLYPH_CACHE_SIZE] = {};
	int g_nextGlyphFont = 0;

	int CALLBACK FontFound(const LOGFONT *, const TEXTMETRIC *, DWORD, LPARAM found)
	{
		*reinterpret_cast<bool *>(found) = true;
		return 0;
	}

	bool FontExists(LPCTSTR name)
	{
		LOGFONT lf = {};
		lf.lfCharSet = DEFAULT_CHARSET;
		_tcscpy_s(lf.lfFaceName, name);

		bool found = false;
		HDC hdc = ::GetDC(NULL);
		::EnumFontFamiliesEx(hdc, &lf, FontFound, reinterpret_cast<LPARAM>(&found), 0);
		::ReleaseDC(NULL, hdc);
		return found;
	}

	LPCTSTR GlyphFontName()
	{
		static LPCTSTR name = FontExists(_T("Segoe Fluent Icons")) ? _T("Segoe Fluent Icons") :
			FontExists(_T("Segoe MDL2 Assets")) ? _T("Segoe MDL2 Assets") : NULL;
		return name;
	}

	HFONT GetGlyphFont(int pixelSize)
	{
		for (int i = 0; i < GLYPH_CACHE_SIZE; i++)
		{
			if (g_glyphFonts[i].font != NULL && g_glyphFonts[i].pixelSize == pixelSize)
				return g_glyphFonts[i].font;
		}

		GlyphFont &slot = g_glyphFonts[g_nextGlyphFont];
		g_nextGlyphFont = (g_nextGlyphFont + 1) % GLYPH_CACHE_SIZE;

		if (slot.font != NULL)
			::DeleteObject(slot.font);

		slot.pixelSize = pixelSize;
		slot.font = ::CreateFont(-pixelSize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
			OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, GlyphFontName());
		return slot.font;
	}

	void AddRoundRect(Gdiplus::GraphicsPath &path, const Gdiplus::RectF &rc, float radius)
	{
		float d = min(radius * 2, min(rc.Width, rc.Height));
		if (d <= 0)
		{
			path.AddRectangle(rc);
			return;
		}

		path.AddArc(rc.X, rc.Y, d, d, 180, 90);
		path.AddArc(rc.GetRight() - d, rc.Y, d, d, 270, 90);
		path.AddArc(rc.GetRight() - d, rc.GetBottom() - d, d, d, 0, 90);
		path.AddArc(rc.X, rc.GetBottom() - d, d, d, 90, 90);
		path.CloseFigure();
	}

	Gdiplus::Color ToGdiplus(COLORREF c)
	{
		return Gdiplus::Color(255, GetRValue(c), GetGValue(c), GetBValue(c));
	}
}

namespace ModernUI
{
	bool HasGlyphFont()
	{
		return GlyphFontName() != NULL;
	}

	void DrawGlyph(CDC *pDC, Glyph glyph, const CRect &rc, int pixelSize, COLORREF color)
	{
		if (HasGlyphFont() == false || glyph == GLYPH_NONE)
			return;

		HDC hdc = pDC->GetSafeHdc();
		HGDIOBJ oldFont = ::SelectObject(hdc, GetGlyphFont(pixelSize));
		COLORREF oldColor = ::SetTextColor(hdc, color);
		int oldMode = ::SetBkMode(hdc, TRANSPARENT);

		wchar_t text[2] = { static_cast<wchar_t>(glyph), 0 };
		RECT r = rc;
		::DrawTextW(hdc, text, 1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_NOCLIP);

		::SetBkMode(hdc, oldMode);
		::SetTextColor(hdc, oldColor);
		::SelectObject(hdc, oldFont);
	}

	void FillRoundRect(CDC *pDC, const CRect &rc, int radius, COLORREF fill)
	{
		FillRoundRect(pDC, rc, radius, fill, fill, 0);
	}

	void FillRoundRect(CDC *pDC, const CRect &rc, int radius, COLORREF fill, COLORREF border, int borderWidth)
	{
		if (rc.Width() <= 0 || rc.Height() <= 0)
			return;

		Gdiplus::Graphics graphics(pDC->GetSafeHdc());
		graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
		graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);

		Gdiplus::RectF outer((float)rc.left, (float)rc.top, (float)rc.Width(), (float)rc.Height());

		if (borderWidth > 0)
		{
			Gdiplus::GraphicsPath borderPath;
			AddRoundRect(borderPath, outer, (float)radius);
			Gdiplus::SolidBrush borderBrush(ToGdiplus(border));
			graphics.FillPath(&borderBrush, &borderPath);

			outer.Inflate(-(float)borderWidth, -(float)borderWidth);
			radius = max(0, radius - borderWidth);
		}

		Gdiplus::GraphicsPath path;
		AddRoundRect(path, outer, (float)radius);
		Gdiplus::SolidBrush brush(ToGdiplus(fill));
		graphics.FillPath(&brush, &path);
	}

	void LoadBundledFonts()
	{
		CFileFind find;
		BOOL found = find.FindFile(CGetSetOptions::GetPath(PATH_FONTS) + _T("*.ttf"));
		while (found)
		{
			found = find.FindNextFile();
			AddFontResourceEx(find.GetFilePath(), FR_PRIVATE, NULL);
		}
	}

	COLORREF Blend(COLORREF from, COLORREF to, int percent)
	{
		int keep = 100 - percent;
		return RGB((GetRValue(from) * keep + GetRValue(to) * percent) / 100,
			(GetGValue(from) * keep + GetGValue(to) * percent) / 100,
			(GetBValue(from) * keep + GetBValue(to) * percent) / 100);
	}

	bool IsDark(COLORREF color)
	{
		return (GetRValue(color) * 299 + GetGValue(color) * 587 + GetBValue(color) * 114) / 1000 < 128;
	}

	bool EnableRoundedCorners(HWND hWnd)
	{
		int preference = DWMWCP_ROUND_;
		return SUCCEEDED(::DwmSetWindowAttribute(hWnd, DWMWA_CORNER_PREFERENCE_, &preference, sizeof(preference)));
	}

	void SetFrameColor(HWND hWnd, COLORREF color)
	{
		::DwmSetWindowAttribute(hWnd, DWMWA_BORDER_COLOR_, &color, sizeof(color));
	}

	void SetScrollBarTheme(HWND hWnd, bool dark)
	{
		::SetWindowTheme(hWnd, dark ? L"DarkMode_Explorer" : L"Explorer", NULL);
	}

	void SetMenuTheme(bool dark)
	{
		// uxtheme exports these by ordinal only (135 = SetPreferredAppMode, 136 = FlushMenuThemes).
		// Ordinal 135 has this meaning starting with Windows 10 1903 (build 18362)
		typedef int(WINAPI *SetPreferredAppModeFn)(int mode);
		typedef void(WINAPI *FlushMenuThemesFn)();
		typedef LONG(WINAPI *RtlGetVersionFn)(OSVERSIONINFOW *);

		static SetPreferredAppModeFn setMode = NULL;
		static FlushMenuThemesFn flush = NULL;
		static bool loaded = false;
		static int lastMode = -1;

		if (loaded == false)
		{
			loaded = true;

			OSVERSIONINFOW version = { sizeof(version) };
			HMODULE ntdll = ::GetModuleHandle(_T("ntdll.dll"));
			RtlGetVersionFn getVersion = ntdll ? (RtlGetVersionFn)::GetProcAddress(ntdll, "RtlGetVersion") : NULL;
			if (getVersion != NULL && getVersion(&version) == 0 &&
				version.dwMajorVersion >= 10 && version.dwBuildNumber >= 18362)
			{
				HMODULE uxtheme = ::LoadLibraryEx(_T("uxtheme.dll"), NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
				if (uxtheme != NULL)
				{
					setMode = (SetPreferredAppModeFn)::GetProcAddress(uxtheme, MAKEINTRESOURCEA(135));
					flush = (FlushMenuThemesFn)::GetProcAddress(uxtheme, MAKEINTRESOURCEA(136));
				}
			}
		}

		const int mode = dark ? 2 /*ForceDark*/ : 3 /*ForceLight*/;
		if (setMode == NULL || flush == NULL || mode == lastMode)
			return;

		lastMode = mode;
		setMode(mode);
		flush();
	}

	CString FormatAge(__int64 copiedTime, __int64 now)
	{
		CString text;
		if (copiedTime <= 0)
			return text;

		__int64 seconds = now - copiedTime;
		if (seconds < 60)
		{
			text = _T("now");
		}
		else if (seconds < 60 * 60)
		{
			text.Format(_T("%dm"), (int)(seconds / 60));
		}
		else if (seconds < 24 * 60 * 60)
		{
			text.Format(_T("%dh"), (int)(seconds / (60 * 60)));
		}
		else if (seconds < 7 * 24 * 60 * 60)
		{
			text.Format(_T("%dd"), (int)(seconds / (24 * 60 * 60)));
		}
		else
		{
			__time64_t t = copiedTime;
			struct tm local = {};
			if (_localtime64_s(&local, &t) == 0)
			{
				SYSTEMTIME st = {};
				st.wYear = (WORD)(local.tm_year + 1900);
				st.wMonth = (WORD)(local.tm_mon + 1);
				st.wDay = (WORD)local.tm_mday;

				TCHAR buffer[64] = {};
				::GetDateFormat(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, NULL, buffer, _countof(buffer));
				text = buffer;
			}
		}

		return text;
	}
}
