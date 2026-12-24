#include "stdafx.h"
#include "ThemeDecor.h"
#include "ThemeArt.h"
#include "Options.h"
#include "DPI.h"
#include "ModernUI.h"

namespace
{
	HWND g_popup = NULL;
	CString g_key; // theme and size of the drawings below
	HBITMAP g_window = NULL;
	Gdiplus::Bitmap *g_lines = NULL;

	// The selected row and the row under the mouse
	struct Row
	{
		Gdiplus::Bitmap *bitmap;
		COLORREF background;
	};
	Row g_rows[2] = {};

	void Release()
	{
		if (g_window != NULL)
			::DeleteObject(g_window);
		g_window = NULL;
		delete g_lines;
		g_lines = NULL;
		for (int i = 0; i < _countof(g_rows); i++)
		{
			delete g_rows[i].bitmap;
			g_rows[i].bitmap = NULL;
		}
		g_key.Empty();
	}

	float GetScale()
	{
		CDPI dpi(g_popup);
		return dpi.Scale(100) / 100.0f;
	}

	ThemeArt::Style GetStyle()
	{
		const CTheme &theme = CGetSetOptions::m_Theme;
		ThemeArt::Style style;
		style.name = theme.Decoration();
		style.color1 = theme.DecorationColor1();
		style.color2 = theme.DecorationColor2();

		//below the search field, the caption can be above it or on another side
		CRect popup;
		CPoint client(0, 0);
		::GetWindowRect(g_popup, popup);
		::ClientToScreen(g_popup, &client);
		style.header = (client.y - popup.top) / GetScale() + 56;
		return style;
	}

	bool Update()
	{
		CRect popup;
		::GetWindowRect(g_popup, popup);
		if (popup.IsRectEmpty())
			return false;

		const ThemeArt::Style style = GetStyle();
		const COLORREF background = CGetSetOptions::m_Theme.MainWindowBG();
		const float scale = GetScale();

		CString key;
		key.Format(_T("%s %d %d %.2f %.1f %x %x %x"), (LPCTSTR)CGetSetOptions::m_Theme.Decoration(), popup.Width(), popup.Height(), scale, style.header, background, style.color1, style.color2);
		if (g_window != NULL && key == g_key)
			return true;

		Release();
		g_lines = new Gdiplus::Bitmap(popup.Width(), popup.Height(), PixelFormat32bppPARGB);
		ThemeArt::DrawLines(*g_lines, scale, style);

		Gdiplus::Bitmap window(popup.Width(), popup.Height(), PixelFormat32bppRGB);
		ThemeArt::Compose(*g_lines, window, scale, background, style, ThemeArt::LAYER_WINDOW);
		if (window.GetHBITMAP(Gdiplus::Color(255, 0, 0, 0), &g_window) != Gdiplus::Ok)
		{
			Release();
			return false;
		}
		g_key = key;
		return true;
	}

	// Position of a window of the popup in the drawing
	bool GetOrigin(HWND hWnd, bool windowDc, CPoint &origin)
	{
		if (ThemeDecor::IsActive() == false)
		{
			Release();
			return false;
		}
		if (g_popup == NULL || (hWnd != g_popup && ::IsChild(g_popup, hWnd) == FALSE))
			return false;

		CRect popup, window;
		::GetWindowRect(g_popup, popup);
		::GetWindowRect(hWnd, window);
		origin = CPoint(0, 0);
		if (windowDc)
			origin = window.TopLeft();
		else
			::ClientToScreen(hWnd, &origin);
		origin -= popup.TopLeft();
		return true;
	}
}

namespace ThemeDecor
{
	void SetWindow(HWND popup)
	{
		g_popup = popup;
		Release();
	}

	bool IsActive()
	{
		return CGetSetOptions::m_Theme.Decoration().IsEmpty() == FALSE;
	}

	void DrawChip(CDC *pDC, const CRect &rc, int percent)
	{
		const COLORREF background = CGetSetOptions::m_Theme.MainWindowBG(), text = CGetSetOptions::m_Theme.ListBoxEvenRowsText();
		CDPI dpi(g_popup);
		ModernUI::FillRoundRect(pDC, rc, min(rc.Width(), rc.Height()) / 2, ModernUI::Blend(background, text, percent), ModernUI::Blend(background, text, 16), max(1, dpi.Scale(1)));
	}

	bool Fill(HWND hWnd, HDC hdc, const CRect &rc, bool windowDc)
	{
		CPoint origin;
		if (GetOrigin(hWnd, windowDc, origin) == false || Update() == false)
			return false;

		//the dc has to match the one of the screen, a buffer can start with a monochrome bitmap
		HDC screen = ::GetDC(NULL);
		HDC memory = ::CreateCompatibleDC(screen);
		::ReleaseDC(NULL, screen);
		if (memory == NULL)
			return false;

		HGDIOBJ old = ::SelectObject(memory, g_window);
		::BitBlt(hdc, rc.left, rc.top, rc.Width(), rc.Height(), memory, rc.left + origin.x, rc.top + origin.y, SRCCOPY);
		::SelectObject(memory, old);
		::DeleteDC(memory);
		return true;
	}

	bool DrawRow(HWND hWnd, HDC hdc, const CRect &rc, int radius, COLORREF background, bool selected)
	{
		CPoint origin;
		if (rc.Width() <= 0 || rc.Height() <= 0 || GetOrigin(hWnd, false, origin) == false || Update() == false)
			return false;

		Row &row = g_rows[selected ? 0 : 1];
		if (row.bitmap == NULL || row.background != background)
		{
			if (row.bitmap == NULL)
				row.bitmap = new Gdiplus::Bitmap(g_lines->GetWidth(), g_lines->GetHeight(), PixelFormat32bppRGB);
			ThemeArt::Compose(*g_lines, *row.bitmap, GetScale(), background, GetStyle(), selected ? ThemeArt::LAYER_SELECTED : ThemeArt::LAYER_HOVER);
			row.background = background;
		}

		Gdiplus::Graphics graphics(hdc);
		graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
		graphics.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
		const Gdiplus::Rect part(rc.left + origin.x, rc.top + origin.y, rc.Width(), rc.Height());
		Gdiplus::TextureBrush brush(row.bitmap, Gdiplus::WrapModeClamp, part);
		if (brush.GetLastStatus() != Gdiplus::Ok)
			return false;
		brush.TranslateTransform((float)rc.left, (float)rc.top);

		const int d = radius * 2;
		Gdiplus::GraphicsPath path;
		path.AddArc(rc.left, rc.top, d, d, 180, 90);
		path.AddArc(rc.right - d, rc.top, d, d, 270, 90);
		path.AddArc(rc.right - d, rc.bottom - d, d, d, 0, 90);
		path.AddArc(rc.left, rc.bottom - d, d, d, 90, 90);
		path.CloseFigure();
		return graphics.FillPath(&brush, &path) == Gdiplus::Ok;
	}
}
