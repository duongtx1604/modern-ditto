#include "stdafx.h"
#include "ModernDialog.h"
#include "ModernUI.h"
#include "CP_Main.h"
#include "Options.h"
#include "HotKeys.h"
#include "HyperLink.h"
#include "DPI.h"
#include <uxtheme.h>
#include <dwmapi.h>

#pragma comment(lib, "uxtheme.lib")
#pragma comment(lib, "comctl32.lib")

namespace
{
	using namespace ModernDialog;

	const UINT_PTR DIALOG_SUBCLASS = 1;
	const UINT_PTR CONTROL_SUBCLASS = 2;

	double Luminance(COLORREF color)
	{
		double total = 0;
		const double weights[] = { .2126, .7152, .0722 };
		const int parts[] = { GetRValue(color), GetGValue(color), GetBValue(color) };
		for (int i = 0; i < 3; i++)
		{
			const double v = parts[i] / 255.0;
			total += weights[i] * (v <= .03928 ? v / 12.92 : pow((v + .055) / 1.055, 2.4));
		}
		return total;
	}

	double Contrast(COLORREF a, COLORREF b)
	{
		const double x = Luminance(a), y = Luminance(b);
		return (max(x, y) + .05) / (min(x, y) + .05);
	}

	// older themes don't set every color, never end up with text that can't be read
	COLORREF Readable(COLORREF text, COLORREF background)
	{
		if (Contrast(text, background) >= 4)
			return text;
		return Contrast(RGB(255, 255, 255), background) > Contrast(RGB(0, 0, 0), background) ? RGB(255, 255, 255) : RGB(0, 0, 0);
	}

	bool IsClass(HWND hWnd, LPCTSTR name)
	{
		TCHAR text[64] = {};
		::GetClassName(hWnd, text, _countof(text));
		return _tcsicmp(text, name) == 0;
	}

	CString TextOf(HWND hWnd)
	{
		CString text;
		const int length = ::GetWindowTextLength(hWnd);
		::GetWindowText(hWnd, text.GetBuffer(length + 1), length + 1);
		text.ReleaseBuffer();
		return text;
	}

	HFONT FontOf(HWND hWnd)
	{
		HFONT font = (HFONT)::SendMessage(hWnd, WM_GETFONT, 0, 0);
		if (font == NULL)
			font = (HFONT)::SendMessage(::GetParent(hWnd), WM_GETFONT, 0, 0);
		return font != NULL ? font : (HFONT)::GetStockObject(DEFAULT_GUI_FONT);
	}

	HBRUSH BrushOf(HDC hdc, COLORREF color)
	{
		::SetDCBrushColor(hdc, color);
		return (HBRUSH)::GetStockObject(DC_BRUSH);
	}

	void Fill(HDC hdc, const CRect &rc, COLORREF color)
	{
		::FillRect(hdc, rc, BrushOf(hdc, color));
	}

	void Text(HDC hdc, const CString &text, CRect rc, UINT format, COLORREF color, HFONT font)
	{
		HGDIOBJ oldFont = ::SelectObject(hdc, font);
		const COLORREF oldColor = ::SetTextColor(hdc, color);
		const int oldMode = ::SetBkMode(hdc, TRANSPARENT);
		::DrawText(hdc, text, -1, rc, format);
		::SetBkMode(hdc, oldMode);
		::SetTextColor(hdc, oldColor);
		::SelectObject(hdc, oldFont);
	}

	UINT PrefixFormat(HWND hWnd)
	{
		return (::SendMessage(hWnd, WM_QUERYUISTATE, 0, 0) & UISF_HIDEACCEL) ? DT_HIDEPREFIX : 0;
	}

	bool ShowsFocus(HWND hWnd)
	{
		return ::GetFocus() == hWnd && (::SendMessage(hWnd, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS) == 0;
	}

	// Paints off screen, so nothing flickers
	class BufferedPaint
	{
	public:
		BufferedPaint(HWND hWnd) : m_hWnd(hWnd)
		{
			m_target = ::BeginPaint(hWnd, &m_ps);
			::GetClientRect(hWnd, &m_rect);
			m_dc.CreateCompatibleDC(CDC::FromHandle(m_target));
			m_bitmap.CreateCompatibleBitmap(CDC::FromHandle(m_target), max(1, m_rect.Width()), max(1, m_rect.Height()));
			m_old = m_dc.SelectObject(&m_bitmap);
		}
		~BufferedPaint()
		{
			::BitBlt(m_target, 0, 0, m_rect.Width(), m_rect.Height(), m_dc, 0, 0, SRCCOPY);
			m_dc.SelectObject(m_old);
			::EndPaint(m_hWnd, &m_ps);
		}

		CDC m_dc;
		CRect m_rect;

	private:
		HWND m_hWnd;
		HDC m_target;
		PAINTSTRUCT m_ps;
		CBitmap m_bitmap;
		CBitmap *m_old;
	};

	void DrawButton(const NMCUSTOMDRAW &cd)
	{
		const HWND hWnd = cd.hdr.hwndFrom;
		const Colors c = GetColors();
		CDC &dc = *CDC::FromHandle(cd.hdc);
		CDPI dpi(hWnd);
		CRect rc;
		::GetClientRect(hWnd, rc);

		const LONG style = ::GetWindowLong(hWnd, GWL_STYLE);
		const LONG type = style & BS_TYPEMASK;
		const bool disabled = ::IsWindowEnabled(hWnd) == FALSE;
		const bool hot = (cd.uItemState & CDIS_HOT) != 0;
		const bool pressed = (cd.uItemState & CDIS_SELECTED) != 0;
		const CString text = TextOf(hWnd);
		const HFONT font = FontOf(hWnd);

		Fill(cd.hdc, rc, c.background);

		if (type == BS_PUSHBUTTON || type == BS_DEFPUSHBUTTON)
		{
			const bool primary = ::GetDlgCtrlID(hWnd) == IDOK && disabled == false;
			COLORREF fill = primary ? c.accent : ModernUI::Blend(c.background, c.text, 7);
			if (pressed)
				fill = ModernUI::Blend(fill, c.background, primary ? 25 : 60);
			else if (hot)
				fill = ModernUI::Blend(fill, primary ? c.background : c.text, primary ? 12 : 7);

			const COLORREF border = ShowsFocus(hWnd) ? c.accent : primary ? fill : c.border;
			ModernUI::FillRoundRect(&dc, rc, dpi.Scale(5), fill, border, max(1, dpi.Scale(1)));
			rc.DeflateRect(dpi.Scale(4), 0);
			Text(cd.hdc, text, rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | PrefixFormat(hWnd),
				disabled ? c.muted : primary ? c.accentText : c.text, font);
			return;
		}

		const bool radio = type == BS_RADIOBUTTON || type == BS_AUTORADIOBUTTON;
		const bool checked = ::SendMessage(hWnd, BM_GETCHECK, 0, 0) == BST_CHECKED;
		const int size = min(dpi.Scale(16), rc.Height());
		CRect box(rc.left, rc.CenterPoint().y - size / 2, rc.left + size, 0);
		box.bottom = box.top + size;

		COLORREF fill = checked ? c.accent : c.field;
		COLORREF border = checked ? c.accent : ModernUI::Blend(c.background, c.text, hot ? 70 : 50);
		if (disabled)
		{
			fill = checked ? ModernUI::Blend(c.accent, c.background, 55) : c.background;
			border = checked ? fill : c.border;
		}
		else if (hot && checked)
		{
			fill = border = ModernUI::Blend(c.accent, c.background, 12);
		}

		ModernUI::FillRoundRect(&dc, box, radio ? size / 2 : dpi.Scale(4), fill, border, max(1, dpi.Scale(1)));
		if (checked && radio)
		{
			CRect dot(box);
			dot.DeflateRect(size * 5 / 16, size * 5 / 16);
			ModernUI::FillRoundRect(&dc, dot, dot.Width() / 2, c.accentText);
		}
		else if (checked)
		{
			Gdiplus::Graphics graphics(cd.hdc);
			graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
			Gdiplus::Pen pen(Gdiplus::Color(GetRValue(c.accentText), GetGValue(c.accentText), GetBValue(c.accentText)), size / 10.f);
			const Gdiplus::PointF points[] = {
				Gdiplus::PointF(box.left + size * .27f, box.top + size * .52f),
				Gdiplus::PointF(box.left + size * .43f, box.top + size * .67f),
				Gdiplus::PointF(box.left + size * .73f, box.top + size * .34f) };
			graphics.DrawLines(&pen, points, 3);
		}

		CRect rcText(rc);
		rcText.left = box.right + dpi.Scale(6);
		Text(cd.hdc, text, rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | PrefixFormat(hWnd), disabled ? c.muted : c.text, font);

		if (ShowsFocus(hWnd))
		{
			CRect measure(0, 0, 0, 0);
			HGDIOBJ old = ::SelectObject(cd.hdc, font);
			::DrawText(cd.hdc, text, -1, measure, DT_CALCRECT | DT_SINGLELINE);
			::SelectObject(cd.hdc, old);
			const int y = min(rc.bottom - 1, rc.CenterPoint().y + measure.Height() / 2 + 1);
			Fill(cd.hdc, CRect(rcText.left, y, min(rc.right, rcText.left + measure.Width()), y + max(1, dpi.Scale(1))), c.accent);
		}
	}

	// section title with a line next to it
	void PaintGroupBox(HWND hWnd)
	{
		PAINTSTRUCT ps;
		HDC hdc = ::BeginPaint(hWnd, &ps);
		const Colors c = GetColors();
		CDPI dpi(hWnd);
		CRect rc;
		::GetClientRect(hWnd, rc);

		LOGFONT lf;
		::GetObject(FontOf(hWnd), sizeof(lf), &lf);
		lf.lfWeight = FW_SEMIBOLD;
		CFont bold;
		bold.CreateFontIndirect(&lf);

		const CString text = TextOf(hWnd);
		CRect measure(0, 0, 0, 0);
		if (text.IsEmpty() == FALSE)
		{
			HGDIOBJ old = ::SelectObject(hdc, bold);
			::DrawText(hdc, text, -1, measure, DT_CALCRECT | DT_SINGLELINE);
			::SelectObject(hdc, old);
		}

		const int height = max(measure.Height(), dpi.Scale(8));
		Fill(hdc, CRect(rc.left, rc.top, rc.right, rc.top + height), c.background);
		Text(hdc, text, CRect(rc.left, rc.top, rc.right, rc.top + height), DT_LEFT | DT_SINGLELINE | DT_NOCLIP, c.text, bold);
		const int left = measure.Width() > 0 ? measure.Width() + dpi.Scale(10) : 0;
		Fill(hdc, CRect(rc.left + left, rc.top + height / 2, rc.right, rc.top + height / 2 + max(1, dpi.Scale(1))), c.border);
		::EndPaint(hWnd, &ps);
	}

	void PaintCombo(HWND hWnd)
	{
		BufferedPaint paint(hWnd);
		const Colors c = GetColors();
		CDPI dpi(hWnd);
		CRect rc(paint.m_rect);
		const bool disabled = ::IsWindowEnabled(hWnd) == FALSE;
		const bool active = ::GetFocus() == hWnd || ::SendMessage(hWnd, CB_GETDROPPEDSTATE, 0, 0);

		Fill(paint.m_dc, rc, c.background);
		ModernUI::FillRoundRect(&paint.m_dc, rc, dpi.Scale(5), disabled ? c.background : c.field, active ? c.accent : c.border, max(1, dpi.Scale(1)));

		CString text;
		const int selected = (int)::SendMessage(hWnd, CB_GETCURSEL, 0, 0);
		const int length = selected >= 0 ? (int)::SendMessage(hWnd, CB_GETLBTEXTLEN, selected, 0) : 0;
		if (length > 0)
		{
			::SendMessage(hWnd, CB_GETLBTEXT, selected, (LPARAM)text.GetBuffer(length + 1));
			text.ReleaseBuffer();
		}

		CRect arrow(rc);
		arrow.left = arrow.right - dpi.Scale(26);
		CRect rcText(rc);
		rcText.left += dpi.Scale(8);
		rcText.right = arrow.left;
		Text(paint.m_dc, text, rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX, disabled ? c.muted : c.fieldText, FontOf(hWnd));

		if (ModernUI::HasGlyphFont())
		{
			ModernUI::DrawGlyph(&paint.m_dc, ModernUI::GLYPH_CHEVRON_DOWN, arrow, dpi.Scale(10), c.muted);
		}
		else
		{
			Text(paint.m_dc, _T("\x25BE"), arrow, DT_CENTER | DT_VCENTER | DT_SINGLELINE, c.muted, FontOf(hWnd));
		}
	}

	void PaintHotKey(HWND hWnd)
	{
		BufferedPaint paint(hWnd);
		const Colors c = GetColors();
		CDPI dpi(hWnd);
		const DWORD key = (DWORD)::SendMessage(hWnd, HKM_GETHOTKEY, 0, 0);
		const bool empty = LOBYTE(key) == 0;

		Fill(paint.m_dc, paint.m_rect, c.field);
		CRect rc(paint.m_rect);
		rc.left += dpi.Scale(6);
		Text(paint.m_dc, empty ? theApp.m_Language.GetString("HotKeyNone", "None") : CHotKey::GetHotKeyDisplayStatic(key), rc,
			DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX, empty ? ModernUI::Blend(c.fieldText, c.field, 40) : c.fieldText, FontOf(hWnd));
	}

	void PaintLink(HWND hWnd)
	{
		BufferedPaint paint(hWnd);
		const Colors c = GetColors();
		LOGFONT lf;
		::GetObject(FontOf(::GetParent(hWnd)), sizeof(lf), &lf);
		lf.lfUnderline = TRUE;
		CFont font;
		font.CreateFontIndirect(&lf);

		Fill(paint.m_dc, paint.m_rect, c.background);
		Text(paint.m_dc, TextOf(hWnd), paint.m_rect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX, c.accent, font);
	}

	// one pixel border around edits and lists
	void PaintFrame(HWND hWnd)
	{
		CRect window, client;
		::GetWindowRect(hWnd, window);
		::GetClientRect(hWnd, client);
		::MapWindowPoints(hWnd, NULL, (LPPOINT)&client, 2);
		const int thickness = client.top - window.top;
		if (thickness <= 0 || IsClass(hWnd, WC_LISTVIEW) == false && thickness > 8)
			return;

		const Colors c = GetColors();
		HDC hdc = ::GetWindowDC(hWnd);
		CRect rc(0, 0, window.Width(), window.Height());
		const int edge = min(thickness, 2);
		for (int i = 0; i < edge; i++)
		{
			const bool disabled = ::IsWindowEnabled(hWnd) == FALSE;
			::FrameRect(hdc, rc, BrushOf(hdc, i == 0 ? (::GetFocus() == hWnd ? c.accent : c.border) : disabled ? c.background : c.field));
			rc.DeflateRect(1, 1);
		}
		::ReleaseDC(hWnd, hdc);
	}

	LRESULT DrawHeader(NMCUSTOMDRAW &cd)
	{
		const HWND header = cd.hdr.hwndFrom;
		const Colors c = GetColors();
		const COLORREF background = ModernUI::Blend(c.field, c.text, 6);

		if (cd.dwDrawStage == CDDS_PREPAINT)
		{
			return CDRF_NOTIFYITEMDRAW | CDRF_NOTIFYPOSTPAINT;
		}
		if (cd.dwDrawStage == CDDS_POSTPAINT)
		{
			//the part after the last column
			CRect rc, last;
			::GetClientRect(header, rc);
			const int count = Header_GetItemCount(header);
			if (count > 0 && Header_GetItemRect(header, Header_OrderToIndex(header, count - 1), &last))
				rc.left = last.right;
			Fill(cd.hdc, rc, background);
			return CDRF_DODEFAULT;
		}
		if (cd.dwDrawStage != CDDS_ITEMPREPAINT)
			return CDRF_DODEFAULT;

		TCHAR text[256] = {};
		HDITEM item = {};
		item.mask = HDI_TEXT;
		item.pszText = text;
		item.cchTextMax = _countof(text);
		Header_GetItem(header, (int)cd.dwItemSpec, &item);

		CRect rc(cd.rc);
		Fill(cd.hdc, rc, background);
		Fill(cd.hdc, CRect(rc.right - 1, rc.top + rc.Height() / 4, rc.right, rc.bottom - rc.Height() / 4), c.border);
		rc.DeflateRect(CDPI(header).Scale(6), 0);
		Text(cd.hdc, text, rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX, c.muted, FontOf(header));
		return CDRF_SKIPDEFAULT;
	}

	void PaintGridHeader(HWND hWnd)
	{
		BufferedPaint paint(hWnd);
		NMCUSTOMDRAW cd = {};
		cd.hdr.hwndFrom = hWnd;
		cd.hdc = paint.m_dc;
		cd.dwDrawStage = CDDS_POSTPAINT;
		DrawHeader(cd);

		cd.dwDrawStage = CDDS_ITEMPREPAINT;
		const int count = Header_GetItemCount(hWnd);
		for (int i = 0; i < count; i++)
		{
			cd.dwItemSpec = i;
			Header_GetItemRect(hWnd, i, &cd.rc);
			DrawHeader(cd);
		}
	}

	LRESULT CALLBACK ControlProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR paint)
	{
		typedef void(*PaintFn)(HWND);

		switch (msg)
		{
		case WM_NCDESTROY:
			::RemoveWindowSubclass(hWnd, ControlProc, id);
			break;

		case WM_PAINT:
			if (paint != 0)
			{
				((PaintFn)paint)(hWnd);
				return 0;
			}
			break;

		case WM_ERASEBKGND:
			if (paint != 0)
				return 1;
			break;

		case WM_NCPAINT:
			if (paint == 0 || (PaintFn)paint == PaintHotKey)
			{
				const LRESULT result = ::DefSubclassProc(hWnd, msg, wParam, lParam);
				PaintFrame(hWnd);
				return result;
			}
			break;

		case WM_NOTIFY:
		{
			NMHDR *header = (NMHDR *)lParam;
			if (header->code == NM_CUSTOMDRAW && IsClass(header->hwndFrom, WC_HEADER))
				return DrawHeader(*(NMCUSTOMDRAW *)lParam);
		}
		break;

		//the standard controls sometimes draw outside of WM_PAINT
		case WM_SETFOCUS:
		case WM_KILLFOCUS:
		case WM_ENABLE:
		case WM_SETTEXT:
		case WM_KEYDOWN:
		case WM_KEYUP:
		case WM_SYSKEYDOWN:
		case WM_SYSKEYUP:
		case WM_CHAR:
		case WM_LBUTTONDOWN:
		case WM_LBUTTONUP:
		case WM_MOUSELEAVE:
		case CB_SETCURSEL:
		case CB_SHOWDROPDOWN:
		case HKM_SETHOTKEY:
		{
			if (paint == 0 && msg != WM_SETFOCUS && msg != WM_KILLFOCUS && msg != WM_ENABLE)
				break;

			const LRESULT result = ::DefSubclassProc(hWnd, msg, wParam, lParam);
			if (::IsWindow(hWnd))
			{
				if (msg == WM_SETFOCUS && (PaintFn)paint == PaintHotKey)
					::HideCaret(hWnd);
				::RedrawWindow(hWnd, NULL, NULL, paint != 0 ? RDW_INVALIDATE | RDW_FRAME : RDW_INVALIDATE | RDW_FRAME | RDW_NOERASE);
			}
			return result;
		}
		}

		return ::DefSubclassProc(hWnd, msg, wParam, lParam);
	}

	LRESULT ControlColor(UINT msg, HDC hdc, HWND control)
	{
		const Colors c = GetColors();
		COLORREF background = c.background;
		COLORREF text = c.text;

		//an owner drawn list is part of the window, like the navigation in the options
		if (msg == WM_CTLCOLOREDIT || msg == WM_CTLCOLORLISTBOX && (::GetWindowLong(control, GWL_STYLE) & LBS_OWNERDRAWFIXED) == 0)
		{
			background = c.field;
			text = c.fieldText;
		}
		else if (msg == WM_CTLCOLORSTATIC)
		{
			CWnd *wnd = CWnd::FromHandlePermanent(control);
			if (wnd != NULL && wnd->IsKindOf(RUNTIME_CLASS(CHyperLink)))
				text = c.accent;
			else if (::IsWindowEnabled(control) == FALSE)
				text = c.muted;
		}

		::SetTextColor(hdc, text);
		::SetBkColor(hdc, background);
		return (LRESULT)BrushOf(hdc, background);
	}

	// Property pages get the font of windows, which can miss letters of the language used in Ditto
	HFONT UseReadableFont(HWND dialog)
	{
		LOGFONT lf;
		if (::GetObject(FontOf(dialog), sizeof(lf), &lf) == 0 || _tcsicmp(lf.lfFaceName, _T("Segoe UI")) == 0)
			return NULL;

		lstrcpyn(lf.lfFaceName, _T("Segoe UI"), LF_FACESIZE);
		lf.lfCharSet = DEFAULT_CHARSET;
		HFONT font = ::CreateFontIndirect(&lf);
		::SendMessage(dialog, WM_SETFONT, (WPARAM)font, FALSE);
		for (HWND child = ::GetWindow(dialog, GW_CHILD); child != NULL; child = ::GetWindow(child, GW_HWNDNEXT))
		{
			if (IsClass(child, _T("#32770")) == false)
				::SendMessage(child, WM_SETFONT, (WPARAM)font, FALSE);
		}
		return font;
	}

	LRESULT CALLBACK DialogProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR font)
	{
		switch (msg)
		{
		case WM_NCDESTROY:
			::RemoveWindowSubclass(hWnd, DialogProc, id);
			if (font != 0)
			{
				const LRESULT result = ::DefSubclassProc(hWnd, msg, wParam, lParam);
				::DeleteObject((HFONT)font);
				return result;
			}
			break;

		case WM_ERASEBKGND:
		{
			CRect rc;
			::GetClientRect(hWnd, rc);
			Fill((HDC)wParam, rc, GetColors().background);
			return 1;
		}

		case WM_CTLCOLORDLG:
		case WM_CTLCOLORSTATIC:
		case WM_CTLCOLOREDIT:
		case WM_CTLCOLORLISTBOX:
		case WM_CTLCOLORBTN:
			return ControlColor(msg, (HDC)wParam, (HWND)lParam);

		case WM_NOTIFY:
		{
			NMHDR *header = (NMHDR *)lParam;
			if (header->code == NM_CUSTOMDRAW && IsClass(header->hwndFrom, WC_BUTTON))
			{
				NMCUSTOMDRAW *cd = (NMCUSTOMDRAW *)lParam;
				//the first stage is enough, skipping it also skips the rest
				if (cd->dwDrawStage == CDDS_PREERASE || cd->dwDrawStage == CDDS_PREPAINT)
					DrawButton(*cd);
				return CDRF_SKIPDEFAULT;
			}
		}
		break;

		case WM_SHOWWINDOW:
			if (wParam && (::GetWindowLong(hWnd, GWL_STYLE) & WS_CHILD))
				::PostMessage(::GetParent(hWnd), WM_CHILD_DIALOG_SHOWN, (WPARAM)hWnd, 0);
			break;
		}

		return ::DefSubclassProc(hWnd, msg, wParam, lParam);
	}

	// everything that doesn't come from painting
	void ApplyColors(HWND hWnd)
	{
		const Colors c = GetColors();
		const bool dark = ModernUI::IsDark(c.background);

		if ((::GetWindowLong(hWnd, GWL_STYLE) & WS_CHILD) == 0)
		{
			const BOOL darkTitle = dark;
			::DwmSetWindowAttribute(hWnd, 20 /*DWMWA_USE_IMMERSIVE_DARK_MODE*/, &darkTitle, sizeof(darkTitle));
			::DwmSetWindowAttribute(hWnd, 35 /*DWMWA_CAPTION_COLOR*/, &c.background, sizeof(COLORREF));
			::DwmSetWindowAttribute(hWnd, 36 /*DWMWA_TEXT_COLOR*/, &c.text, sizeof(COLORREF));
		}

		for (HWND child = ::GetWindow(hWnd, GW_CHILD); child != NULL; child = ::GetWindow(child, GW_HWNDNEXT))
		{
			if (IsClass(child, WC_LISTVIEW))
			{
				ListView_SetBkColor(child, c.field);
				ListView_SetTextBkColor(child, c.field);
				ListView_SetTextColor(child, c.fieldText);
			}
			if (IsClass(child, WC_LISTVIEW) || IsClass(child, WC_LISTBOX) || IsClass(child, WC_EDIT))
			{
				ModernUI::SetScrollBarTheme(child, dark);
			}
			else if (IsClass(child, WC_COMBOBOX))
			{
				COMBOBOXINFO info = { sizeof(info) };
				if (::GetComboBoxInfo(child, &info) && info.hwndList != NULL)
					ModernUI::SetScrollBarTheme(info.hwndList, dark);
			}
			else if (IsClass(child, _T("#32770")))
			{
				ApplyColors(child);
			}
		}
	}
}

namespace ModernDialog
{
	Colors GetColors()
	{
		const CTheme &theme = CGetSetOptions::m_Theme;
		Colors c;
		c.background = theme.MainWindowBG();
		c.text = Readable(theme.ListBoxOddRowsText(), c.background);
		c.muted = ModernUI::Blend(c.text, c.background, 30);
		c.field = theme.SearchTextBoxFocusBG();
		c.fieldText = Readable(theme.SearchTextBoxFocusText(), c.field);
		c.border = ModernUI::Blend(c.background, c.text, 22);
		c.accent = theme.ClipPastedColor();
		if (Contrast(c.accent, c.background) < 3)
			c.accent = ModernUI::IsDark(c.background) ? RGB(96, 165, 250) : RGB(0, 95, 184);
		c.accentText = Contrast(c.accent, RGB(255, 255, 255)) >= 4 ? RGB(255, 255, 255) : RGB(20, 20, 20);
		return c;
	}

	void Style(HWND dialog)
	{
		::EnableThemeDialogTexture(dialog, ETDT_DISABLE);
		::SetWindowSubclass(dialog, DialogProc, DIALOG_SUBCLASS, (DWORD_PTR)UseReadableFont(dialog));

		for (HWND child = ::GetWindow(dialog, GW_CHILD); child != NULL; child = ::GetWindow(child, GW_HWNDNEXT))
		{
			DWORD_PTR paint = 0;
			if (IsClass(child, WC_BUTTON))
			{
				//the other button types are drawn with NM_CUSTOMDRAW
				if ((::GetWindowLong(child, GWL_STYLE) & BS_TYPEMASK) != BS_GROUPBOX)
					continue;
				paint = (DWORD_PTR)PaintGroupBox;
			}
			else if (IsClass(child, WC_COMBOBOX))
				paint = (DWORD_PTR)PaintCombo;
			else if (IsClass(child, HOTKEY_CLASS))
				paint = (DWORD_PTR)PaintHotKey;
			else if (IsClass(child, _T("MfcLink")))
				paint = (DWORD_PTR)PaintLink;
			else if (IsClass(child, WC_EDIT) == false && IsClass(child, WC_LISTBOX) == false && IsClass(child, WC_LISTVIEW) == false)
				continue;

			::SetWindowSubclass(child, ControlProc, CONTROL_SUBCLASS, paint);
		}

		ApplyColors(dialog);
	}

	void StylePropertyGrid(HWND grid)
	{
		const bool dark = ModernUI::IsDark(GetColors().field);
		for (HWND child = ::GetWindow(grid, GW_CHILD); child != NULL; child = ::GetWindow(child, GW_HWNDNEXT))
		{
			if (IsClass(child, WC_SCROLLBAR))
				ModernUI::SetScrollBarTheme(child, dark);
			else if (IsClass(child, WC_HEADER))
				::SetWindowSubclass(child, ControlProc, CONTROL_SUBCLASS, (DWORD_PTR)PaintGridHeader);
		}
	}

	void Refresh(HWND dialog)
	{
		ApplyColors(dialog);
		::RedrawWindow(dialog, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
	}
}
