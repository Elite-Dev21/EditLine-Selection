//==============================================================
// File: Client/EterLib/IME.cpp
//==============================================================

// 1. Search:
int CIME::ms_compLen;
int CIME::ms_curpos;
int CIME::ms_lastpos;
wchar_t	CIME::m_wText[IMESTR_MAXLEN];

// 2. Replace with:
int CIME::ms_compLen;
int CIME::ms_curpos;
int CIME::ms_lastpos;
#ifdef ENABLE_EDITLINE_SELECTION
#include <algorithm>
int CIME::ms_iSelAnchor = -1;
#endif
wchar_t	CIME::m_wText[IMESTR_MAXLEN];

// 3. Search inside CIME::Clear():
	ms_compLen = 0;
	ms_ulbegin = 0;
	ms_ulend = 0;
}

// 4. Replace with:
	ms_compLen = 0;
	ms_ulbegin = 0;
	ms_ulend = 0;
#ifdef ENABLE_EDITLINE_SELECTION
	ClearSelection();
#endif
}

// 5. Search inside CIME::SetText():
	ms_curpos = min(ms_curpos, ms_lastpos);
}

// 6. Replace with:
	ms_curpos = min(ms_curpos, ms_lastpos);
#ifdef ENABLE_EDITLINE_SELECTION
	ClearSelection();
#endif
}

// 7. Search CIME::PasteTextFromClipBoard():
void CIME::PasteTextFromClipBoard() const
{
	if (!m_bEnablePaste)
		return;

	if (!OpenClipboard(nullptr))
		return;

	const HANDLE handle = GetClipboardData(CF_TEXT);
	if (!handle) // @fixme008
	{
		CloseClipboard();
		return;
	}
	const auto buffer = (char*)GlobalLock(handle);
	if (!buffer) // @fixme008
	{
		GlobalUnlock(handle);
		CloseClipboard();
		return;
	}
	const std::string strClipboard = buffer;
	GlobalUnlock(handle);
	CloseClipboard();

	if (strClipboard.empty())
		return;

	const char* begin = strClipboard.c_str();
	const char* end = begin + strClipboard.length();
	wchar_t m_wText[IMESTR_MAXLEN];
	const int wstrLen = MultiByteToWideChar(ms_uInputCodePage, 0, begin, end-begin, m_wText, IMESTR_MAXLEN);
	if (wstrLen <= 0) // @fixme008
		return;

	InsertString(m_wText, wstrLen);
	if(ms_pEvent)
		ms_pEvent->OnUpdate();
}

// 8. Replace with:
void CIME::PasteTextFromClipBoard() const
{
	if (!m_bEnablePaste)
		return;

	if (!OpenClipboard(nullptr))
		return;

#ifdef ENABLE_EDITLINE_SELECTION
	wchar_t wClipboard[IMESTR_MAXLEN];
	int iLen = 0;
	auto appendNoCRLF = [&](const wchar_t* pSrc, size_t nMax) {
		for (size_t i = 0; i < nMax && pSrc[i] != L'\0' && iLen < IMESTR_MAXLEN - 1; ++i)
			if (pSrc[i] != L'\r' && pSrc[i] != L'\n')
				wClipboard[iLen++] = pSrc[i];
	};

	if (const HANDLE hUni = GetClipboardData(CF_UNICODETEXT))
	{
		if (const auto* pUni = static_cast<const wchar_t*>(GlobalLock(hUni)))
		{
			appendNoCRLF(pUni, GlobalSize(hUni) / sizeof(wchar_t));
			GlobalUnlock(hUni);
		}
	}
	else if (const HANDLE hAnsi = GetClipboardData(CF_TEXT))
	{
		if (const auto* pAnsi = static_cast<const char*>(GlobalLock(hAnsi)))
		{
			const size_t nMaxBytes = GlobalSize(hAnsi);
			const size_t nBytes = strnlen(pAnsi, nMaxBytes);
			wchar_t wTmp[IMESTR_MAXLEN];
			const int iConv = (nBytes > 0)
				? MultiByteToWideChar(ms_uInputCodePage, 0, pAnsi, static_cast<int>(nBytes), wTmp, IMESTR_MAXLEN)
				: 0;
			GlobalUnlock(hAnsi);
			if (iConv > 0)
				appendNoCRLF(wTmp, static_cast<size_t>(iConv));
		}
	}

	CloseClipboard();
	if (iLen <= 0)
		return;

	InsertString(wClipboard, iLen);
	if (ms_pEvent)
		ms_pEvent->OnUpdate();
#else
	const HANDLE handle = GetClipboardData(CF_TEXT);
	if (!handle) // @fixme008
	{
		CloseClipboard();
		return;
	}
	const auto buffer = (char*)GlobalLock(handle);
	if (!buffer) // @fixme008
	{
		GlobalUnlock(handle);
		CloseClipboard();
		return;
	}
	const std::string strClipboard = buffer;
	GlobalUnlock(handle);
	CloseClipboard();

	if (strClipboard.empty())
		return;

	const char* begin = strClipboard.c_str();
	const char* end = begin + strClipboard.length();
	wchar_t m_wText[IMESTR_MAXLEN];
	const int wstrLen = MultiByteToWideChar(ms_uInputCodePage, 0, begin, end-begin, m_wText, IMESTR_MAXLEN);
	if (wstrLen <= 0) // @fixme008
		return;

	InsertString(m_wText, wstrLen);
	if(ms_pEvent)
		ms_pEvent->OnUpdate();
#endif
}

// 9. Search CIME::DelCurPos():
void CIME::DelCurPos() const
{
	if (ms_curpos < ms_lastpos)
	{
		const int eraseCount = FindColorTagEndPosition(m_wText + ms_curpos, ms_lastpos - ms_curpos) + 1;
		wcscpy(m_wText + ms_curpos, m_wText + ms_curpos + eraseCount);
		ms_lastpos -= eraseCount;
		ms_curpos = min(ms_lastpos, ms_curpos);
	}
}

// 10. Replace with:
void CIME::DelCurPos() const
{
#ifdef ENABLE_EDITLINE_SELECTION
	if (HasSelection())
	{
		DeleteSelection();
		return;
	}
#endif
	if (ms_curpos < ms_lastpos)
	{
		const int eraseCount = FindColorTagEndPosition(m_wText + ms_curpos, ms_lastpos - ms_curpos) + 1;
		wcscpy(m_wText + ms_curpos, m_wText + ms_curpos + eraseCount);
		ms_lastpos -= eraseCount;
		ms_curpos = min(ms_lastpos, ms_curpos);
	}
}

#ifdef ENABLE_EDITLINE_SELECTION
// =========================================================================
// Feature: ENABLE_EDITLINE_SELECTION
// =========================================================================
bool CIME::HasSelection()
{
	return ms_lastpos > 0 && ms_iSelAnchor >= 0 && ms_iSelAnchor != ms_curpos;
}

void CIME::ClearSelection()
{
	ms_iSelAnchor = -1;
}

void CIME::BeginSelection()
{
	if (ms_iSelAnchor < 0)
		ms_iSelAnchor = std::clamp(ms_curpos, 0, ms_lastpos);
}

void CIME::SelectAll()
{
	if (ms_lastpos <= 0)
	{
		ClearSelection();
		return;
	}
	ms_iSelAnchor = 0;
	ms_curpos = ms_lastpos;
}

bool CIME::GetSelectionRange(int& rStart, int& rEnd)
{
	if (!HasSelection())
		return false;

	const int iMaxPos = std::clamp<int>(ms_lastpos, 0, IMESTR_MAXLEN);
	const int iAnchor = std::clamp<int>(ms_iSelAnchor, 0, iMaxPos);
	const int iCursor = std::clamp<int>(ms_curpos, 0, iMaxPos);
	rStart = (std::min)(iAnchor, iCursor);
	rEnd = (std::max)(iAnchor, iCursor);
	return rStart < rEnd;
}

bool CIME::GetSelectionRenderRange(int& rStart, int& rEnd)
{
	int iStart = 0, iEnd = 0;
	if (!GetSelectionRange(iStart, iEnd))
		return false;

	rStart = GetTextTagOutputLen(m_wText, iStart);
	rEnd = GetTextTagOutputLen(m_wText, iEnd);
	return rStart < rEnd;
}

void CIME::SetCurPosByRenderPos(int iOffset, bool bSelect) const
{
	if (bSelect)
		BeginSelection();
	else
		ClearSelection();

	const int iMaxPos = std::clamp<int>(ms_lastpos, 0, IMESTR_MAXLEN);
	const int iRenderLen = GetTextTagOutputLen(m_wText, iMaxPos);
	if (iOffset < 0 || iOffset >= iRenderLen)
		ms_curpos = iMaxPos;
	else
		ms_curpos = std::clamp(GetTextTagInternalPosFromRenderPos(m_wText, iMaxPos, iOffset), 0, iMaxPos);

	if (ms_iSelAnchor == ms_curpos)
		ClearSelection();
}

bool CIME::CanReplaceSelection(const wchar_t* c_wszInput, int iLen) const
{
	if (!c_wszInput || iLen < 0)
		return false;

	int iStart = 0, iEnd = 0;
	if (!GetSelectionRange(iStart, iEnd))
		return false;

	const int iMaxPos = std::clamp<int>(ms_lastpos, 0, IMESTR_MAXLEN);
	const int iNewLen = iMaxPos - (iEnd - iStart) + iLen;
	if (iNewLen > IMESTR_MAXLEN)
		return false;

	std::wstring strCandidate;
	strCandidate.reserve(static_cast<size_t>(iNewLen));
	strCandidate.append(m_wText, iStart);
	strCandidate.append(c_wszInput, iLen);
	strCandidate.append(m_wText + iEnd, iMaxPos - iEnd);

	const int iBytes = WideCharToMultiByte(ms_uOutputCodePage, 0, strCandidate.c_str(), iNewLen, nullptr, 0, nullptr, nullptr);
	if (iBytes > m_max)
		return false;

	if (m_userMax != 0 && m_max != m_userMax)
	{
		const std::wstring strOut = GetTextTagOutputString(strCandidate.c_str(), iNewLen);
		const int iOutBytes = WideCharToMultiByte(ms_uOutputCodePage, 0, strOut.c_str(), static_cast<int>(strOut.length()), nullptr, 0, nullptr, nullptr);
		if (iOutBytes > m_userMax)
			return false;
	}
	return true;
}

bool CIME::DeleteSelection() const
{
	int iStart = 0, iEnd = 0;
	if (!GetSelectionRange(iStart, iEnd))
		return false;

	const int iMaxPos = std::clamp<int>(ms_lastpos, 0, IMESTR_MAXLEN);
	if (iEnd < iMaxPos)
		memmove(m_wText + iStart, m_wText + iEnd, sizeof(wchar_t) * (iMaxPos - iEnd));

	ms_lastpos = iMaxPos - (iEnd - iStart);
	ms_curpos = iStart;
	ClearSelection();
	return true;
}

bool CIME::CopySelectionToClipBoard() const
{
	int iStart = 0, iEnd = 0;
	if (!GetSelectionRange(iStart, iEnd))
		return false;

	const int iLen = iEnd - iStart;
	HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, static_cast<SIZE_T>(iLen + 1) * sizeof(wchar_t));
	if (!hMem)
		return false;

	auto* pDst = static_cast<wchar_t*>(GlobalLock(hMem));
	if (!pDst)
	{
		GlobalFree(hMem);
		return false;
	}

	memcpy(pDst, m_wText + iStart, static_cast<size_t>(iLen) * sizeof(wchar_t));
	pDst[iLen] = L'\0';
	GlobalUnlock(hMem);

	if (!OpenClipboard(ms_hWnd))
	{
		GlobalFree(hMem);
		return false;
	}

	EmptyClipboard();
	if (!SetClipboardData(CF_UNICODETEXT, hMem))
	{
		GlobalFree(hMem);
		CloseClipboard();
		return false;
	}

	CloseClipboard();
	return true;
}

bool CIME::CutSelectionToClipBoard() const
{
	if (!CopySelectionToClipBoard())
		return false;

	DeleteSelection();
	if (ms_pEvent)
		ms_pEvent->OnUpdate();
	return true;
}
#endif

// 11. Search inside CIME::InsertString():
void CIME::InsertString(wchar_t* wString, int iSize) const
{
	if (IsMax(wString, iSize))
		return;

// 12. Replace with:
void CIME::InsertString(wchar_t* wString, int iSize) const
{
#ifdef ENABLE_EDITLINE_SELECTION
	if (HasSelection())
	{
		if (!CanReplaceSelection(wString, iSize))
			return;
		DeleteSelection();
	}
	else if (IsMax(wString, iSize))
	{
		return;
	}
#else
	if (IsMax(wString, iSize))
		return;
#endif

// 13. Search inside CIME::WMChar():
	case 8:
		if(ms_bCaptureInput == false)
			return 0;
		if (ms_curpos > 0)

// 14. Replace with:
	case 8:
		if(ms_bCaptureInput == false)
			return 0;
#ifdef ENABLE_EDITLINE_SELECTION
		if (HasSelection())
		{
			DeleteSelection();
			if (ms_pEvent)
				ms_pEvent->OnUpdate();
			return 0;
		}
#endif
		if (ms_curpos > 0)
