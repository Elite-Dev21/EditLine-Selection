//==============================================================
// File: Client/EterLib/GrpTextInstance.cpp
//==============================================================

// 1. Search inside CGraphicTextInstance::Render():
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAARG2,	D3DTA_DIFFUSE);
	STATEMANAGER.SetTextureStageState(0, D3DTSS_ALPHAOP,	D3DTOP_MODULATE);

// 2. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
	if (m_isCursor && !m_isSecret)
	{
		int iSelStart = 0, iSelEnd = 0;
		if (CIME::GetSelectionRenderRange(iSelStart, iSelEnd))
		{
			auto drawSelRect = [&](float sx, float sy, float ex, float ey) {
#if defined(__BL_CLIP_MASK__)
				if (pClipRect)
				{
					sx = std::max(sx, static_cast<float>(pClipRect->left));
					sy = std::max(sy, static_cast<float>(pClipRect->top));
					ex = std::min(ex, static_cast<float>(pClipRect->right));
					ey = std::min(ey, static_cast<float>(pClipRect->bottom));
				}
#endif
				if (ex <= sx || ey <= sy)
					return;
				constexpr TDiffuse c_dwSelColor = 0x882E78D6;
				TPDTVertex selVerts[4] = {
					{ TPosition(sx, sy, m_v3Position.z), c_dwSelColor },
					{ TPosition(ex, sy, m_v3Position.z), c_dwSelColor },
					{ TPosition(sx, ey, m_v3Position.z), c_dwSelColor },
					{ TPosition(ex, ey, m_v3Position.z), c_dwSelColor },
				};
				STATEMANAGER.SetTexture(0, nullptr);
				CGraphicBase::SetDefaultIndexBuffer(CGraphicBase::DEFAULT_IB_FILL_RECT);
				if (CGraphicBase::SetPDTStream(selVerts, 4))
					STATEMANAGER.DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2, 0);
			};

			const size_t nEnd = std::min<size_t>(iSelEnd, m_pCharInfoVector.size());
			const size_t nStart = std::min<size_t>(iSelStart, nEnd);
			float fCurX = 0.0f, fCurY = 0.0f, fLineMaxH = 0.0f;
			float fLineSx = -1.0f, fLineEx = 0.0f;

			for (size_t i = 0; i < nEnd; ++i)
			{
				const auto* pInfo = m_pCharInfoVector[i];
				if (!pInfo)
					continue;
				const float fW = static_cast<float>(pInfo->width);
				const float fH = static_cast<float>(pInfo->height);
				const float fAdv = static_cast<float>(pInfo->advance);

				if (fCurX + fW > m_fLimitWidth)
				{
					if (fLineSx >= 0.0f)
						drawSelRect(fStanX + fLineSx, fStanY + fCurY - 1.0f, fStanX + fLineEx, fStanY + fCurY - 1.0f + (fLineMaxH > 0.0f ? fLineMaxH : static_cast<float>(m_textHeight)));
					fCurX = 0.0f;
					fCurY += fLineMaxH;
					fLineSx = -1.0f;
					if (!m_isMultiLine)
						break;
				}
				if (i >= nStart)
				{
					if (fLineSx < 0.0f)
						fLineSx = fCurX;
					fLineEx = fCurX + fAdv;
				}
				fCurX += fAdv;
				fLineMaxH = std::max(fLineMaxH, fH);
			}
			if (fLineSx >= 0.0f)
				drawSelRect(fStanX + fLineSx, fStanY + fCurY - 1.0f, fStanX + fLineEx, fStanY + fCurY - 1.0f + (fLineMaxH > 0.0f ? fLineMaxH : static_cast<float>(m_textHeight)));
		}
	}
#endif

// 3. Search:
int CGraphicTextInstance::GetHorizontalAlign() const
{
	return m_hAlign;
}

// 4. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
float CGraphicTextInstance::__GetAlignedStartX() const
{
	float fStanX = m_v3Position.x;
	const bool bArabic = (GetDefaultCodePage() == CP_ARABIC);
	if (m_hAlign == HORIZONTAL_ALIGN_CENTER)
		fStanX -= static_cast<float>(m_textWidth / 2);
	else if ((bArabic && m_hAlign == HORIZONTAL_ALIGN_LEFT) || (!bArabic && m_hAlign == HORIZONTAL_ALIGN_RIGHT))
		fStanX -= m_textWidth;
	return fStanX;
}

int CGraphicTextInstance::GetCharacterIndexAtPixel(int iScreenX) const
{
	if (m_pCharInfoVector.empty())
		return 0;

	const float fRelX = static_cast<float>(iScreenX) - __GetAlignedStartX();
	if (fRelX <= 0.0f)
		return 0;

	float fCurX = 0.0f;
	for (size_t i = 0; i < m_pCharInfoVector.size(); ++i)
	{
		const auto* pCharInfo = m_pCharInfoVector[i];
		if (!pCharInfo)
			continue;

		const float fAdvance = static_cast<float>(pCharInfo->advance);
		if (fRelX < fCurX + fAdvance * 0.5f)
			return static_cast<int>(i);
		fCurX += fAdvance;
	}

	return static_cast<int>(m_pCharInfoVector.size());
}
#endif
