
// SDIShape.h : main header file for the SDIShape application
//
#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols


// CSDIShapeApp:
// See SDIShape.cpp for the implementation of this class
//

class CSDIShapeApp : public CWinApp
{
public:
	CSDIShapeApp() noexcept;


// Overrides
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Implementation
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CSDIShapeApp theApp;
