//==============================================================
// File: Client/UserInterface/PythonIMEModule.cpp
//==============================================================

// 1. Search:
PyObject* imeMoveLeft(PyObject* poSelf, PyObject* poArgs)
{
	CPythonIME::Instance().MoveLeft();

	return Py_BuildNone();
}
PyObject* imeMoveRight(PyObject* poSelf, PyObject* poArgs)
{
	CPythonIME::Instance().MoveRight();

	return Py_BuildNone();
}

PyObject* imeMoveHome(PyObject* poSelf, PyObject* poArgs)
{
	CPythonIME::Instance().MoveHome();

	return Py_BuildNone();
}
PyObject* imeMoveEnd(PyObject* poSelf, PyObject* poArgs)
{
	CPythonIME::Instance().MoveEnd();

	return Py_BuildNone();
}

PyObject* imeSetCursorPosition(PyObject* poSelf, PyObject* poArgs)
{
	int	iPosition;
	if (!PyTuple_GetInteger(poArgs, 0, &iPosition))
		return Py_BuildException();

	CPythonIME::Instance().SetCursorPosition(iPosition);

	return Py_BuildNone();
}

// 2. Replace with:
PyObject* imeMoveLeft(PyObject* poSelf, PyObject* poArgs)
{
#ifdef ENABLE_EDITLINE_SELECTION
	int iSelect = 0;
	PyTuple_GetInteger(poArgs, 0, &iSelect);
	CPythonIME::Instance().MoveLeft(iSelect != 0);
#else
	CPythonIME::Instance().MoveLeft();
#endif

	return Py_BuildNone();
}
PyObject* imeMoveRight(PyObject* poSelf, PyObject* poArgs)
{
#ifdef ENABLE_EDITLINE_SELECTION
	int iSelect = 0;
	PyTuple_GetInteger(poArgs, 0, &iSelect);
	CPythonIME::Instance().MoveRight(iSelect != 0);
#else
	CPythonIME::Instance().MoveRight();
#endif

	return Py_BuildNone();
}

PyObject* imeMoveHome(PyObject* poSelf, PyObject* poArgs)
{
#ifdef ENABLE_EDITLINE_SELECTION
	int iSelect = 0;
	PyTuple_GetInteger(poArgs, 0, &iSelect);
	CPythonIME::Instance().MoveHome(iSelect != 0);
#else
	CPythonIME::Instance().MoveHome();
#endif

	return Py_BuildNone();
}
PyObject* imeMoveEnd(PyObject* poSelf, PyObject* poArgs)
{
#ifdef ENABLE_EDITLINE_SELECTION
	int iSelect = 0;
	PyTuple_GetInteger(poArgs, 0, &iSelect);
	CPythonIME::Instance().MoveEnd(iSelect != 0);
#else
	CPythonIME::Instance().MoveEnd();
#endif

	return Py_BuildNone();
}

PyObject* imeSetCursorPosition(PyObject* poSelf, PyObject* poArgs)
{
	int	iPosition;
	if (!PyTuple_GetInteger(poArgs, 0, &iPosition))
		return Py_BuildException();

#ifdef ENABLE_EDITLINE_SELECTION
	int iSelect = 0;
	PyTuple_GetInteger(poArgs, 1, &iSelect);
	CPythonIME::Instance().SetCursorPosition(iPosition, iSelect != 0);
#else
	CPythonIME::Instance().SetCursorPosition(iPosition);
#endif

	return Py_BuildNone();
}

#ifdef ENABLE_EDITLINE_SELECTION
PyObject* imeSelectAll(PyObject* poSelf, PyObject* poArgs)
{
	CIME::SelectAll();
	return Py_BuildNone();
}

PyObject* imeClearSelection(PyObject* poSelf, PyObject* poArgs)
{
	CIME::ClearSelection();
	return Py_BuildNone();
}

PyObject* imeHasSelection(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CIME::HasSelection() ? 1 : 0);
}

PyObject* imeCopySelection(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonIME::Instance().CopySelectionToClipBoard() ? 1 : 0);
}

PyObject* imeCutSelection(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonIME::Instance().CutSelectionToClipBoard() ? 1 : 0);
}

PyObject* imeDeleteSelection(PyObject* poSelf, PyObject* poArgs)
{
	return Py_BuildValue("i", CPythonIME::Instance().DeleteSelection() ? 1 : 0);
}
#endif

// 3. Search inside initime():
		{ "PasteTextFromClipBoard",	imePasteTextFromClipBoard,	METH_VARARGS },
		{ "EnablePaste",			imeEnablePaste,				METH_VARARGS },

// 4. Add after:
#ifdef ENABLE_EDITLINE_SELECTION
		{ "SelectAll",				imeSelectAll,				METH_VARARGS },
		{ "ClearSelection",			imeClearSelection,			METH_VARARGS },
		{ "HasSelection",			imeHasSelection,			METH_VARARGS },
		{ "CopySelection",			imeCopySelection,			METH_VARARGS },
		{ "CutSelection",			imeCutSelection,			METH_VARARGS },
		{ "DeleteSelection",		imeDeleteSelection,			METH_VARARGS },
#endif
