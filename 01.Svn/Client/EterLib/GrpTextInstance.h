//==============================================================
// File: Client/EterLib/GrpTextInstance.h
//==============================================================

// 1. Search:
		int PixelPositionToCharacterPosition(int iPixelPosition) const;
		int GetHorizontalAlign() const;

// 2. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
		bool IsSecret() const { return m_isSecret; }
		bool IsCursor() const { return m_isCursor; }
		int GetCharacterIndexAtPixel(int iScreenX) const;
#endif

// 3. Search:
		void __GetTextPos(DWORD index, float* x, float* y) const;
		int __GetTextTag(const wchar_t * src, int maxLen, int & tagLen, std::wstring & extraInfo);

// 4. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
		float __GetAlignedStartX() const;
#endif
