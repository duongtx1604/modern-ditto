// OptionsSheet.cpp : implementation file
//

#include "stdafx.h"
#include "CP_Main.h"
#include "OptionsSheet.h"
#include "OptionsKeyBoard.h"
#include "OptionsGeneral.h"
#include "OptionsQuickPaste.h"
#include "OptionsStats.h"
#include "OptionsTypes.h"
#include "About.h"
#include "OptionFriends.h"
#include "OptionsCopyBuffers.h"
#include "Misc.h"
#include "QuickPasteKeyboard.h"
#include "ModernDialog.h"
#include "ModernUI.h"
#include "DPI.h"

#define ID_NAVIGATION 5400

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif 


/////////////////////////////////////////////////////////////////////////////
// COptionsSheet

IMPLEMENT_DYNAMIC(COptionsSheet, CPropertySheet)

COptionsSheet::COptionsSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	m_themeChanged = FALSE;
	m_pKeyBoardOptions = NULL;
	m_pGeneralOptions = NULL;
	//m_pQuickPasteOptions = NULL;
	m_pCopyBuffers = NULL;
	m_pStats = NULL;
	m_pTypes = NULL;
	m_pAbout = NULL;
	m_pFriends = NULL;
	m_pCopyBuffers = NULL;
	m_pQuickPasteShortCuts = NULL;
	
	m_pUtilites = NULL;
	m_hWndParent = NULL;

	EnableStackedTabs(TRUE);

	m_pGeneralOptions = new COptionsGeneral;
	m_pKeyBoardOptions = new COptionsKeyBoard;
	//m_pQuickPasteOptions = new COptionsQuickPaste;
	m_pQuickPasteShortCuts = new CQuickPasteKeyboard;

	m_pCopyBuffers = new COptionsCopyBuffers;
	m_pStats = new COptionsStats;
	m_pTypes = new COptionsTypes;
	m_pAbout = new CAbout;

	AddPage(m_pGeneralOptions);
	AddPage(m_pTypes);
	AddPage(m_pKeyBoardOptions);
	AddPage(m_pCopyBuffers);
	//AddPage(m_pQuickPasteOptions);
	AddPage(m_pQuickPasteShortCuts);
	if(CGetSetOptions::GetAllowFriends())
	{
		m_pFriends = new COptionFriends;
		AddPage(m_pFriends);
	}
	AddPage(m_pStats);
	AddPage(m_pAbout);

	
}

COptionsSheet::~COptionsSheet()
{
	delete m_pGeneralOptions;
	delete m_pKeyBoardOptions;
	//delete m_pQuickPasteOptions;
	delete m_pCopyBuffers;
	delete m_pStats;
	delete m_pTypes;
	delete m_pAbout;	
	delete m_pFriends;
	delete m_pUtilites;
	delete m_pQuickPasteShortCuts;	
}

BEGIN_MESSAGE_MAP(COptionsSheet, CPropertySheet)
	//{{AFX_MSG_MAP(COptionsSheet)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	ON_WM_DESTROY()
	ON_WM_NCDESTROY()
	ON_WM_PAINT()
	ON_WM_DRAWITEM()
	ON_LBN_SELCHANGE(ID_NAVIGATION, OnNavigationChanged)
	ON_MESSAGE(ModernDialog::WM_CHILD_DIALOG_SHOWN, OnPageShown)
	//ON_WM_CLOSE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// COptionsSheet message handlers

void COptionsSheet::OnDestroy()
{
	CPropertySheet::OnDestroy();
}

void COptionsSheet::SetNotifyWnd(HWND hWnd)
{
	m_hWndParent = hWnd;
}

BOOL COptionsSheet::OnInitDialog() 
{
	m_bModeless = FALSE;   
	m_nFlags |= WF_CONTINUEMODAL;

	HICON b = (HICON)LoadImage(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME), IMAGE_ICON, 64, 64, LR_SHARED);
	SetIcon(b, TRUE);

	BOOL bResult = CPropertySheet::OnInitDialog();

	SetWindowText(_T("Options"));

	theApp.m_Language.UpdateOptionsSheet(this);

	::ShowWindow(::GetDlgItem(m_hWnd, ID_APPLY_NOW), SW_HIDE);

	CreateNavigation();

	m_bModeless = TRUE;
	m_nFlags &= ~WF_CONTINUEMODAL;

	return bResult;
}

// The tab control stays, hidden, because the property sheet places the pages with it.
// Its tab row becomes the space for the page title.
void COptionsSheet::CreateNavigation()
{
	CDPI dpi(m_hWnd);
	const int width = dpi.Scale(190);
	const int extraTop = dpi.Scale(18);

	CRect window;
	GetWindowRect(window);
	SetWindowPos(NULL, 0, 0, window.Width() + width, window.Height() + extraTop, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

	for (CWnd *child = GetWindow(GW_CHILD); child != NULL; child = child->GetWindow(GW_HWNDNEXT))
	{
		CRect rc;
		child->GetWindowRect(rc);
		ScreenToClient(rc);
		child->SetWindowPos(NULL, rc.left + width, rc.top + extraTop, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
	}

	CTabCtrl *tab = GetTabControl();
	CRect tabRect;
	tab->GetWindowRect(tabRect);
	ScreenToClient(tabRect);
	CRect page(tabRect);
	tab->AdjustRect(FALSE, page);
	tab->ShowWindow(SW_HIDE);
	m_titleRect.SetRect(page.left + dpi.Scale(10), dpi.Scale(8), page.right, page.top - dpi.Scale(2));

	//no apply button, so ok and cancel move to the right edge
	int right = page.right - dpi.Scale(8);
	const int buttons[] = { IDCANCEL, IDOK };
	for (int id : buttons)
	{
		CWnd *button = GetDlgItem(id);
		if (button == NULL)
			continue;
		CRect rc;
		button->GetWindowRect(rc);
		ScreenToClient(rc);
		button->SetWindowPos(NULL, right - rc.Width(), rc.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
		right -= rc.Width() + dpi.Scale(8);
	}

	LOGFONT lf;
	GetFont()->GetLogFont(&lf);
	lstrcpyn(lf.lfFaceName, _T("Segoe UI"), LF_FACESIZE);
	lf.lfHeight = -dpi.Scale(13);
	m_navigationFont.CreateFontIndirect(&lf);
	lf.lfHeight = -dpi.Scale(22);
	lf.lfWeight = FW_SEMIBOLD;
	m_titleFont.CreateFontIndirect(&lf);

	ModernDialog::Style(m_hWnd);

	CRect client;
	GetClientRect(client);
	m_navigation.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT,
		CRect(dpi.Scale(8), dpi.Scale(12), width - dpi.Scale(4), client.bottom - dpi.Scale(8)), this, ID_NAVIGATION);
	m_navigation.SetFont(&m_navigationFont);
	m_navigation.SetItemHeight(0, dpi.Scale(36));
	for (int i = 0; i < GetPageCount(); i++)
	{
		m_navigation.AddString(GetPageTitle(i));
	}
	m_navigation.SetCurSel(GetActiveIndex());
}

CString COptionsSheet::GetPageTitle(int index)
{
	TCHAR text[128] = {};
	TCITEM item = {};
	item.mask = TCIF_TEXT;
	item.pszText = text;
	item.cchTextMax = _countof(text);
	GetTabControl()->GetItem(index, &item);
	return text;
}

void COptionsSheet::OnPaint()
{
	CPaintDC dc(this);
	const ModernDialog::Colors c = ModernDialog::GetColors();

	CFont *oldFont = dc.SelectObject(&m_titleFont);
	dc.SetBkMode(TRANSPARENT);
	dc.SetTextColor(c.text);
	dc.DrawText(GetPageTitle(GetActiveIndex()), m_titleRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
	dc.SelectObject(oldFont);
}

void COptionsSheet::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT item)
{
	if (nIDCtl != ID_NAVIGATION || (int)item->itemID < 0)
	{
		CPropertySheet::OnDrawItem(nIDCtl, item);
		return;
	}

	const ModernDialog::Colors c = ModernDialog::GetColors();
	CDPI dpi(m_hWnd);
	CDC dc;
	dc.Attach(item->hDC);
	CRect rc(item->rcItem);
	dc.FillSolidRect(rc, c.background);
	rc.DeflateRect(0, dpi.Scale(2));

	const bool selected = (item->itemState & ODS_SELECTED) != 0;
	if (selected)
	{
		ModernUI::FillRoundRect(&dc, rc, dpi.Scale(5), ModernUI::Blend(c.background, c.text, 10));
		CRect bar(rc.left, rc.top + dpi.Scale(8), rc.left + dpi.Scale(3), rc.bottom - dpi.Scale(8));
		ModernUI::FillRoundRect(&dc, bar, bar.Width() / 2, c.accent);
	}

	//same order as AddPage
	static const ModernUI::Glyph glyphs[] = { ModernUI::GLYPH_SETTINGS, ModernUI::GLYPH_COPY, ModernUI::GLYPH_KEYBOARD, ModernUI::GLYPH_LIST,
		ModernUI::GLYPH_KEY, ModernUI::GLYPH_PEOPLE, ModernUI::GLYPH_CHART, ModernUI::GLYPH_INFO };
	int glyph = item->itemID;
	if (m_pFriends == NULL && glyph >= 5)
		glyph++;
	if (glyph < _countof(glyphs))
	{
		CRect icon(rc.left + dpi.Scale(10), rc.top, rc.left + dpi.Scale(32), rc.bottom);
		ModernUI::DrawGlyph(&dc, glyphs[glyph], icon, dpi.Scale(16), selected ? c.accent : c.muted);
	}

	CString text;
	m_navigation.GetText(item->itemID, text);
	rc.left += dpi.Scale(42);
	CFont *oldFont = dc.SelectObject(&m_navigationFont);
	dc.SetBkMode(TRANSPARENT);
	dc.SetTextColor(c.text);
	dc.DrawText(text, rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
	dc.SelectObject(oldFont);
	dc.Detach();
}

void COptionsSheet::OnNavigationChanged()
{
	SetActivePage(m_navigation.GetCurSel());
	//a page can refuse to close, and it takes the focus when it is shown
	m_navigation.SetCurSel(GetActiveIndex());
	m_navigation.SetFocus();
}

LRESULT COptionsSheet::OnPageShown(WPARAM wParam, LPARAM lParam)
{
	if (m_navigation.GetSafeHwnd() != NULL)
	{
		m_navigation.SetCurSel(GetActiveIndex());
		InvalidateRect(m_titleRect);
	}
	return 0;
}

void COptionsSheet::OnNcDestroy()
{
	CPropertySheet::OnNcDestroy();
	::PostMessage(m_hWndParent, WM_OPTIONS_CLOSED, m_themeChanged, 0);
}
