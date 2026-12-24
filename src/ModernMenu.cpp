#include "stdafx.h"
#include "ModernMenu.h"
#include "ModernDialog.h"
#include "ModernUI.h"
#include "DPI.h"
#include <dwmapi.h>
#include <memory>
#include <vector>

namespace
{
	const UINT_PTR MENU_SUBCLASS = 3;

	struct Item
	{
		CString text;
		CString shortcut;
		bool separator;
		bool popup;
	};

	// alive until the menu is closed
	std::vector<std::unique_ptr<Item>> items;
	int trackDepth = 0;
	HBRUSH backgroundBrush = NULL;
	COLORREF backgroundColor = 0;

	void UseFont(CFont &font, CDPI &dpi)
	{
		font.CreateFont(-dpi.Scale(12), 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
			CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, _T("Segoe UI"));
	}

	void SetBackground(HMENU menu, bool subMenus)
	{
		const COLORREF color = ModernDialog::GetColors().background;
		HBRUSH old = NULL;
		if (backgroundBrush == NULL || color != backgroundColor)
		{
			old = backgroundBrush;
			backgroundBrush = ::CreateSolidBrush(color);
			backgroundColor = color;
		}

		MENUINFO info = { sizeof(info) };
		info.fMask = MIM_BACKGROUND | (subMenus ? MIM_APPLYTOSUBMENUS : 0);
		info.hbrBack = backgroundBrush;
		::SetMenuInfo(menu, &info);

		if (old != NULL)
			::DeleteObject(old);
	}

	// The text stays in the menu too, for screen readers
	void Prepare(HMENU menu)
	{
		SetBackground(menu, false);

		const int count = ::GetMenuItemCount(menu);
		for (int i = 0; i < count; i++)
		{
			TCHAR text[512] = {};
			MENUITEMINFO info = { sizeof(info) };
			info.fMask = MIIM_FTYPE | MIIM_STRING | MIIM_SUBMENU;
			info.dwTypeData = text;
			info.cch = _countof(text);
			if (::GetMenuItemInfo(menu, i, TRUE, &info) == FALSE)
				continue;

			std::unique_ptr<Item> item(new Item);
			item->separator = (info.fType & MFT_SEPARATOR) != 0;
			item->popup = info.hSubMenu != NULL;
			item->text = text;
			const int tab = item->text.Find(_T('\t'));
			if (tab >= 0)
			{
				item->shortcut = item->text.Mid(tab + 1);
				item->text = item->text.Left(tab);
			}

			MENUITEMINFO change = { sizeof(change) };
			change.fMask = MIIM_FTYPE | MIIM_DATA;
			change.fType = info.fType | MFT_OWNERDRAW;
			change.dwItemData = (ULONG_PTR)item.get();
			::SetMenuItemInfo(menu, i, TRUE, &change);
			items.push_back(std::move(item));
		}
	}

	void Measure(HWND owner, MEASUREITEMSTRUCT &measure)
	{
		const Item &item = *(const Item *)measure.itemData;
		CDPI dpi(owner);
		if (item.separator)
		{
			measure.itemWidth = 0;
			measure.itemHeight = dpi.Scale(9);
			return;
		}

		CFont font;
		UseFont(font, dpi);
		HDC hdc = ::GetDC(owner);
		HGDIOBJ old = ::SelectObject(hdc, font);
		CRect text(0, 0, 0, 0), shortcut(0, 0, 0, 0);
		::DrawText(hdc, item.text, -1, text, DT_CALCRECT | DT_SINGLELINE);
		if (item.shortcut.IsEmpty() == FALSE)
			::DrawText(hdc, item.shortcut, -1, shortcut, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
		::SelectObject(hdc, old);
		::ReleaseDC(owner, hdc);

		measure.itemWidth = dpi.Scale(34) + text.Width() + (shortcut.Width() > 0 ? dpi.Scale(28) + shortcut.Width() : 0) + dpi.Scale(item.popup ? 28 : 14);
		measure.itemHeight = max(dpi.Scale(24), text.Height() + dpi.Scale(6));
	}

	void Draw(HWND owner, const DRAWITEMSTRUCT &draw)
	{
		const Item &item = *(const Item *)draw.itemData;
		const ModernDialog::Colors c = ModernDialog::GetColors();
		CDPI dpi(owner);
		CRect rc(draw.rcItem);

		CDC dc;
		dc.CreateCompatibleDC(CDC::FromHandle(draw.hDC));
		CBitmap bitmap;
		bitmap.CreateCompatibleBitmap(CDC::FromHandle(draw.hDC), max(1, rc.Width()), max(1, rc.Height()));
		CBitmap *oldBitmap = dc.SelectObject(&bitmap);
		CRect all(0, 0, rc.Width(), rc.Height());
		dc.FillSolidRect(all, c.background);

		if (item.separator)
		{
			const int y = all.Height() / 2;
			dc.FillSolidRect(CRect(all.left + dpi.Scale(10), y, all.right - dpi.Scale(10), y + max(1, dpi.Scale(1))), ModernUI::Blend(c.background, c.text, 15));
		}
		else
		{
			const bool disabled = (draw.itemState & (ODS_GRAYED | ODS_DISABLED)) != 0;
			if ((draw.itemState & ODS_SELECTED) && disabled == false)
			{
				CRect selection(all);
				selection.DeflateRect(dpi.Scale(4), dpi.Scale(1));
				ModernUI::FillRoundRect(&dc, selection, dpi.Scale(4), ModernUI::Blend(c.background, c.text, 12));
			}

			CFont font;
			UseFont(font, dpi);
			CFont *oldFont = dc.SelectObject(&font);
			dc.SetBkMode(TRANSPARENT);
			dc.SetTextColor(disabled ? ModernUI::Blend(c.text, c.background, 55) : c.text);

			CRect text(all.left + dpi.Scale(34), all.top, all.right - dpi.Scale(14), all.bottom);
			dc.DrawText(item.text, text, DT_LEFT | DT_VCENTER | DT_SINGLELINE | ((draw.itemState & ODS_NOACCEL) ? DT_HIDEPREFIX : 0));
			if (item.shortcut.IsEmpty() == FALSE)
			{
				dc.SetTextColor(c.muted);
				dc.DrawText(item.shortcut, text, DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
			}

			const CRect left(all.left + dpi.Scale(8), all.top, all.left + dpi.Scale(30), all.bottom);
			const CRect right(all.right - dpi.Scale(28), all.top, all.right - dpi.Scale(8), all.bottom);
			if (ModernUI::HasGlyphFont())
			{
				if (draw.itemState & ODS_CHECKED)
					ModernUI::DrawGlyph(&dc, ModernUI::GLYPH_CHECK, left, dpi.Scale(12), c.accent);
				if (item.popup)
					ModernUI::DrawGlyph(&dc, ModernUI::GLYPH_CHEVRON_RIGHT, right, dpi.Scale(10), c.muted);
			}
			else
			{
				CRect glyph(left);
				dc.SetTextColor(c.accent);
				if (draw.itemState & ODS_CHECKED)
					dc.DrawText(_T("\x2713"), glyph, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
				glyph = right;
				dc.SetTextColor(c.muted);
				if (item.popup)
					dc.DrawText(_T("\x203A"), glyph, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
			}
			dc.SelectObject(oldFont);
		}

		::BitBlt(draw.hDC, rc.left, rc.top, rc.Width(), rc.Height(), dc, 0, 0, SRCCOPY);
		dc.SelectObject(oldBitmap);

		//otherwise windows draws its own arrow over the one of a sub menu
		::ExcludeClipRect(draw.hDC, rc.left, rc.top, rc.right, rc.bottom);
	}

	void StyleWindow(HWND menuWindow)
	{
		const ModernDialog::Colors c = ModernDialog::GetColors();
		ModernUI::EnableRoundedCorners(menuWindow);
		ModernUI::SetFrameColor(menuWindow, c.border);
	}

	// Windows can't find the letters of owner drawn items
	LRESULT FindLetter(HMENU menu, TCHAR letter)
	{
		const int count = ::GetMenuItemCount(menu);
		int start = 0;
		for (int i = 0; i < count; i++)
		{
			if (::GetMenuState(menu, i, MF_BYPOSITION) & MF_HILITE)
				start = i + 1;
		}

		const TCHAR wanted = (TCHAR)(ULONG_PTR)::CharUpper((LPTSTR)(ULONG_PTR)(WORD)letter);
		for (int i = 0; i < count; i++)
		{
			const int pos = (start + i) % count;
			TCHAR text[512] = {};
			::GetMenuString(menu, pos, text, _countof(text), MF_BYPOSITION);
			const TCHAR *mark = _tcschr(text, _T('&'));
			const TCHAR first = mark != NULL ? mark[1] : text[0];
			if (first != 0 && (TCHAR)(ULONG_PTR)::CharUpper((LPTSTR)(ULONG_PTR)(WORD)first) == wanted)
				return MAKELRESULT(pos, MNC_SELECT);
		}
		return MAKELRESULT(0, MNC_IGNORE);
	}

	LRESULT CALLBACK OwnerProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR id, DWORD_PTR)
	{
		switch (msg)
		{
		case WM_NCDESTROY:
			::RemoveWindowSubclass(hWnd, OwnerProc, id);
			break;

		case WM_INITMENUPOPUP:
		{
			//the window can still change the texts
			const LRESULT result = ::DefSubclassProc(hWnd, msg, wParam, lParam);
			if (HIWORD(lParam) == FALSE)
				Prepare((HMENU)wParam);
			return result;
		}

		case WM_MEASUREITEM:
		{
			MEASUREITEMSTRUCT *measure = (MEASUREITEMSTRUCT *)lParam;
			if (measure->CtlType == ODT_MENU && measure->itemData != 0)
			{
				Measure(hWnd, *measure);
				return TRUE;
			}
		}
		break;

		case WM_DRAWITEM:
		{
			const DRAWITEMSTRUCT *draw = (const DRAWITEMSTRUCT *)lParam;
			if (draw->CtlType == ODT_MENU && draw->itemData != 0)
			{
				Draw(hWnd, *draw);
				return TRUE;
			}
		}
		break;

		case WM_MENUCHAR:
			return FindLetter((HMENU)lParam, (TCHAR)LOWORD(wParam));

		case WM_ENTERIDLE:
			if (wParam == MSGF_MENU && lParam != 0)
				StyleWindow((HWND)lParam);
			break;
		}
		return ::DefSubclassProc(hWnd, msg, wParam, lParam);
	}
}

namespace ModernMenu
{
	BOOL Track(HMENU menu, UINT flags, int x, int y, HWND owner)
	{
		if (trackDepth++ == 0)
			::SetWindowSubclass(owner, OwnerProc, MENU_SUBCLASS, 0);

		const BOOL result = ::TrackPopupMenu(menu, flags, x, y, 0, owner, NULL);

		if (--trackDepth == 0)
		{
			::RemoveWindowSubclass(owner, OwnerProc, MENU_SUBCLASS);
			items.clear();
		}
		return result;
	}

	void Refresh(HMENU menu)
	{
		SetBackground(menu, true);
		::EnumThreadWindows(::GetCurrentThreadId(), [](HWND hWnd, LPARAM) -> BOOL
		{
			TCHAR name[16] = {};
			::GetClassName(hWnd, name, _countof(name));
			if (_tcscmp(name, _T("#32768")) == 0 && ::IsWindowVisible(hWnd))
			{
				StyleWindow(hWnd);
				::RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
			}
			return TRUE;
		}, 0);
	}
}
