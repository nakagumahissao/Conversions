
// Conversions.h : main header file for the PROJECT_NAME application
//

#pragma once

#ifndef __AFXWIN_H__
	#error "include 'pch.h' before including this file for PCH"
#endif

#include "resource.h"		// main symbols

// CConversionsApp:
// See Conversions.cpp for the implementation of this class
//

class CConversionsApp : public CWinApp
{
private:
	

public:
	CConversionsApp();

// Overrides
public:
	virtual BOOL InitInstance();

// Implementation

	DECLARE_MESSAGE_MAP()
	afx_msg void OnCbnSelchangeComboSourceUnit();
	afx_msg void OnCbnSelchangeComboTargetUnit();
};

extern CConversionsApp theApp;
