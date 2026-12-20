//==============================================================
// File: Client/EterPythonLib/PythonWindow.cpp
//==============================================================

// 1. Search:
	int CTextLine::GetCursorPosition() const
	{
		long lx, ly;
		CWindow::GetMouseLocalPosition(lx, ly);
		return m_TextInstance.PixelPositionToCharacterPosition(lx);
	}

// 2. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
	bool CTextLine::IsSecret() const
	{
		return m_TextInstance.IsSecret();
	}

	bool CTextLine::IsCursor() const
	{
		return m_TextInstance.IsCursor();
	}

	int CTextLine::GetSelectionCursorPosition() const
	{
		long gx, gy;
		CWindowManager::Instance().GetMousePosition(gx, gy);
		return m_TextInstance.GetCharacterIndexAtPixel(gx);
	}
#endif
