//==============================================================
// File: Client/UserInterface/PythonApplicationModule.cpp
//==============================================================

// 1. Inside void initapp(), add:
#if defined(ENABLE_EDITLINE_SELECTION)
	PyModule_AddIntConstant(poModule, "ENABLE_EDITLINE_SELECTION", true);
#else
	PyModule_AddIntConstant(poModule, "ENABLE_EDITLINE_SELECTION", false);
#endif
