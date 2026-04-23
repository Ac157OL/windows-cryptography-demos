#if !defined(AFX_SOURCECODE_H__557B008F_5409_473D_94C1_66747B71750E__INCLUDED_)
#define AFX_SOURCECODE_H__557B008F_5409_473D_94C1_66747B71750E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SourceCode.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// SourceCode dialog

class SourceCode : public CDialog
{
// Construction
public:
	SourceCode(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(SourceCode)
	enum { IDD = IDD_SCODE };
	CString	m_SC;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SourceCode)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(SourceCode)
	afx_msg void OnClose();
	afx_msg void OnLftrotate();
	afx_msg void OnXor();
	afx_msg void OnZhihuan();
	afx_msg void OnIpzhihuan();
	afx_msg void OnGetkie();
	afx_msg void OnSboxsbox();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SOURCECODE_H__557B008F_5409_473D_94C1_66747B71750E__INCLUDED_)
