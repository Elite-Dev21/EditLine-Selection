//==============================================================
// File: Client/EterPythonLib/PythonWindowManager.cpp
//==============================================================

// 1. Search inside CWindowManager::RunMouseMove():
			else if (m_pLeftCaptureWindow->IsFlag(CWindow::FLAG_DRAGABLE))
			{
				const long x = m_lMouseX - m_lDragX;
				const long y = m_lMouseY - m_lDragY;
				m_pLeftCaptureWindow->OnMouseDrag(x, y);
			}

// 2. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
			else if (m_pLeftCaptureWindow->OnIsType(CTextLine::Type()) && static_cast<CTextLine*>(m_pLeftCaptureWindow)->IsCursor())
			{
				m_pLeftCaptureWindow->OnMouseDrag(m_lMouseX, m_lMouseY);
			}
#endif
