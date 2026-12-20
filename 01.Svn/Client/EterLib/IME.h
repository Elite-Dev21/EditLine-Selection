//==============================================================
// File: Client/EterLib/IME.h
//==============================================================

// 1. Search:
	static int GetCurPos();
	static int GetCompLen();
	static int GetULBegin();
	static int GetULEnd();

// 2. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
	static bool HasSelection();
	static void ClearSelection();
	static void SelectAll();
	static bool GetSelectionRange(int& rStart, int& rEnd);
	static bool GetSelectionRenderRange(int& rStart, int& rEnd);
	bool DeleteSelection() const;
	bool CopySelectionToClipBoard() const;
	bool CutSelectionToClipBoard() const;
#endif

// 3. Search:
	void IncCurPos() const;
	void DecCurPos() const;
	void SetCurPos(int offset) const;
	void DelCurPos() const;

// 4. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
	static void BeginSelection();
	void SetCurPosByRenderPos(int iOffset, bool bSelect = false) const;
	bool CanReplaceSelection(const wchar_t* c_wszInput, int iLen) const;
#endif

// 5. Search:
	static int				ms_compLen;
	static int				ms_curpos;
	static int				ms_lastpos;
	static int				ms_ulbegin;
	static int				ms_ulend;

// 6. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
	static int				ms_iSelAnchor;
#endif
