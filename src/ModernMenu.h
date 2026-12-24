#pragma once

// Popup menus in the colors of the theme.
// They are drawn with Segoe UI: the menu font of windows depends on the language of windows
// and can miss letters of the language that is used in Ditto, for example Vietnamese on a Korean windows
namespace ModernMenu
{
	// Same as ::TrackPopupMenu
	BOOL Track(HMENU menu, UINT flags, int x, int y, HWND owner);

	// Call after the theme changed while a menu is open
	void Refresh(HMENU menu);
}
