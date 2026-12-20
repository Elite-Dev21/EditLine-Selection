//==============================================================
// File: Client/UserInterface/PythonIME.h
//==============================================================

// 1. Search:
	void MoveLeft();
	void MoveRight();
	void MoveHome() const;
	void MoveEnd() const;
	void SetCursorPosition(int iPosition);

// 2. Replace with:
#ifdef ENABLE_EDITLINE_SELECTION
	void MoveLeft(bool bSelect = false);
	void MoveRight(bool bSelect = false);
	void MoveHome(bool bSelect = false) const;
	void MoveEnd(bool bSelect = false) const;
	void SetCursorPosition(int iPosition, bool bSelect = false);
#else
	void MoveLeft();
	void MoveRight();
	void MoveHome() const;
	void MoveEnd() const;
	void SetCursorPosition(int iPosition);
#endif
