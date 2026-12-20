//==============================================================
// File: Client/UserInterface/PythonIME.cpp
//==============================================================

// 1. Search:
void CPythonIME::MoveLeft()
{
	DecCurPos();
}

void CPythonIME::MoveRight()
{
	IncCurPos();
}

void CPythonIME::MoveHome() const
{
	ms_curpos = 0;
}

void CPythonIME::MoveEnd() const
{
	ms_curpos = ms_lastpos;
}

void CPythonIME::SetCursorPosition(int iPosition)
{
	SetCurPos(iPosition);
}

// 2. Replace with:
#ifdef ENABLE_EDITLINE_SELECTION
// =========================================================================
// Feature: ENABLE_EDITLINE_SELECTION
// =========================================================================
static void __FinishSelectionMove(bool bSelect)
{
	if (!bSelect)
		CIME::ClearSelection();
	else if (CIME::ms_iSelAnchor == CIME::ms_curpos)
		CIME::ClearSelection();
}

void CPythonIME::MoveLeft(bool bSelect)
{
	if (bSelect)
		BeginSelection();
	else
	{
		int iStart = 0, iEnd = 0;
		if (GetSelectionRange(iStart, iEnd))
		{
			ms_curpos = iStart;
			ClearSelection();
			return;
		}
	}
	DecCurPos();
	__FinishSelectionMove(bSelect);
}

void CPythonIME::MoveRight(bool bSelect)
{
	if (bSelect)
		BeginSelection();
	else
	{
		int iStart = 0, iEnd = 0;
		if (GetSelectionRange(iStart, iEnd))
		{
			ms_curpos = iEnd;
			ClearSelection();
			return;
		}
	}
	IncCurPos();
	__FinishSelectionMove(bSelect);
}

void CPythonIME::MoveHome(bool bSelect) const
{
	if (bSelect)
		BeginSelection();
	ms_curpos = 0;
	__FinishSelectionMove(bSelect);
}

void CPythonIME::MoveEnd(bool bSelect) const
{
	if (bSelect)
		BeginSelection();
	ms_curpos = ms_lastpos;
	__FinishSelectionMove(bSelect);
}

void CPythonIME::SetCursorPosition(int iPosition, bool bSelect)
{
	SetCurPosByRenderPos(iPosition, bSelect);
}
#else
void CPythonIME::MoveLeft()
{
	DecCurPos();
}

void CPythonIME::MoveRight()
{
	IncCurPos();
}

void CPythonIME::MoveHome() const
{
	ms_curpos = 0;
}

void CPythonIME::MoveEnd() const
{
	ms_curpos = ms_lastpos;
}

void CPythonIME::SetCursorPosition(int iPosition)
{
	SetCurPos(iPosition);
}
#endif
