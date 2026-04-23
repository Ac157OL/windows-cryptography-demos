// DES_DemoDlg.h : header file
//

#if !defined(AFX_DES_DEMODLG_H__B51636B8_D41D_40B7_962F_183C026E2C08__INCLUDED_)
#define AFX_DES_DEMODLG_H__B51636B8_D41D_40B7_962F_183C026E2C08__INCLUDED_

#include "SourceCode.h"	// Added by ClassView
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CDES_DemoDlg dialog

class CDES_DemoDlg : public CDialog
{
// Construction
public:
	DWORD fileLength;
	CString binaryToASCII(CString s);
	SourceCode scDlg;
	bool checkInput(CString s);
	CString midkey56;
	CString D;
	CString C;
	CString R0;
	CString L0;
	CString sboxResult;//48位经过SBOX得到32位数据，待进行P变换
	CString fResult;
	CString allThroughBox(CString s);
	CString Sbox(CString s,int l);
	CString ER;
	CString R;
	int lun;
	CString getMidKeyi(int l);
	CString midkey;
	CString midwen;
	CString iniKey(CString k);
	CString leftRotate(CString s,int n);
	CString convert(CString s,int a[],int n);
	CString hexToBinary(CString s);
	CString binaryToHex(CString s);
	CString xor(CString s1,CString s2);
	CDES_DemoDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CDES_DemoDlg)
	enum { IDD = IDD_DES_DEMO_DIALOG };
	CString	m_key;
	CString	m_mingwen;
	CString	m_L0;
	CString	m_R0;
	CString	m_Ki;
	CString	m_ER;
	CString	m_ki_xor_er;
	CString	m_sbox;
	CString	m_fresult;
	CString	m_L0_R;
	CString	m_R0_R;
	CString	m_final;
	UINT	m_lun;
	UINT	m_i;
	UINT	m_i2;
	UINT	m_i3;
	UINT	m_i4;
	UINT	m_i5;
	CString	m_oneTimeResult;
	CString	m_Source;
	CString	m_Object;
	CString	m_Decrypted;
	CString	m_key2;
	CString	m_speed;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDES_DemoDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CDES_DemoDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnIput();
	afx_msg void OnGetki();
	afx_msg void OnGeter();
	afx_msg void OnXor();
	afx_msg void OnThroughbox();
	afx_msg void OnGetf();
	afx_msg void OnRegetLr();
	afx_msg void OnIpR();
	afx_msg void OnNext();
	afx_msg void OnExit();
	afx_msg void OnScode();
	afx_msg void OnEncrypt();
	afx_msg void OnDecrypt();
	afx_msg void OnOpens();
	afx_msg void OnSavee();
	afx_msg void OnSaved();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DES_DEMODLG_H__B51636B8_D41D_40B7_962F_183C026E2C08__INCLUDED_)
