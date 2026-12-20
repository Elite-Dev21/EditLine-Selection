//==============================================================
// File: Client/EterPythonLib/PythonWindow.h
//==============================================================

// 1. Search inside class CTextLine:
			void ShowCursor();
			void HideCursor();
			int GetCursorPosition() const;

// 2. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
			bool IsSecret() const;
			bool IsCursor() const;
			int GetSelectionCursorPosition() const;
#endif
