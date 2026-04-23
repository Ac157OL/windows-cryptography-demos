// DES_Demo.h : main header file for the DES_DEMO application
//

#if !defined(AFX_DES_DEMO_H__BBD707B1_F4B6_4567_B942_175EFA874103__INCLUDED_)
#define AFX_DES_DEMO_H__BBD707B1_F4B6_4567_B942_175EFA874103__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CDES_DemoApp:
// See DES_Demo.cpp for the implementation of this class
//

class CDES_DemoApp : public CWinApp
{
public:
	CDES_DemoApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDES_DemoApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CDES_DemoApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DES_DEMO_H__BBD707B1_F4B6_4567_B942_175EFA874103__INCLUDED_)
