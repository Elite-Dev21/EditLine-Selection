//==============================================================
// File: Client/EterPythonLib/PythonWindowManagerModule.cpp
//==============================================================

// 1. Search:
PyObject * wndTextGetCursorPosition(PyObject * poSelf, PyObject * poArgs)
{
	UI::CWindow * pWindow;
	if (!PyTuple_GetWindow(poArgs, 0, &pWindow))
		return Py_BuildException();

	return Py_BuildValue("i", ((UI::CTextLine*)pWindow)->GetCursorPosition());
}

// 2. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
PyObject * wndTextIsSecret(PyObject * poSelf, PyObject * poArgs)
{
	UI::CWindow * pWindow;
	if (!PyTuple_GetWindow(poArgs, 0, &pWindow) || !pWindow->OnIsType(UI::CTextLine::Type()))
		return Py_BuildException();

	return Py_BuildValue("i", static_cast<UI::CTextLine*>(pWindow)->IsSecret() ? 1 : 0);
}

PyObject * wndTextGetSelectionCursorPosition(PyObject * poSelf, PyObject * poArgs)
{
	UI::CWindow * pWindow;
	if (!PyTuple_GetWindow(poArgs, 0, &pWindow) || !pWindow->OnIsType(UI::CTextLine::Type()))
		return Py_BuildException();

	return Py_BuildValue("i", static_cast<UI::CTextLine*>(pWindow)->GetSelectionCursorPosition());
}
#endif

// 3. Search inside initwndMgr():
		{ "ShowCursor",					wndTextShowCursor,					METH_VARARGS },
		{ "HideCursor",					wndTextHideCursor,					METH_VARARGS },
		{ "GetCursorPosition",			wndTextGetCursorPosition,			METH_VARARGS },

// 4. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
		{ "IsSecret",					wndTextIsSecret,					METH_VARARGS },
		{ "GetSelectionCursorPosition",	wndTextGetSelectionCursorPosition,	METH_VARARGS },
#endif
