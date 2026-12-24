#pragma once

// Draws the standard dialog controls in the colors of the current theme.
// The controls stay the normal windows ones (keyboard, accessibility and DDX keep working),
// only the painting is replaced.
namespace ModernDialog
{
	struct Colors
	{
		COLORREF background;
		COLORREF text;
		COLORREF muted;
		COLORREF field;
		COLORREF fieldText;
		COLORREF border;
		COLORREF accent;
		COLORREF accentText;
	};

	Colors GetColors();

	// Sent to the parent of a styled child dialog when the child is shown
	const UINT WM_CHILD_DIALOG_SHOWN = WM_APP + 931;

	// Call once from OnInitDialog, after the base class created the controls
	void Style(HWND dialog);

	// The property grid draws its own header and has scroll bar controls inside
	void StylePropertyGrid(HWND grid);

	// Call after the theme changed
	void Refresh(HWND dialog);
}
