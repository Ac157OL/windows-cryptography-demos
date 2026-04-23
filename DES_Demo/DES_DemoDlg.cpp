// DES_DemoDlg.cpp : implementation file
//

#include "stdafx.h"
#include "DES_Demo.h"
#include "DES_DemoDlg.h"
#include "math.h"
#include "DES.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#define BLOCK 4096
#define MEGA_BYTE 1048576
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
///////////////全局变量定义部分//////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
int IP[64] = {58, 50, 42, 34, 26, 18, 10, 2,
			  60, 52, 44, 36, 28, 20, 12, 4,
			  62, 54, 46, 38, 30, 22, 14, 6,
			  64, 56, 48, 40, 32, 24, 16, 8,
			  57, 49, 41, 33, 25, 17, 9, 1,
			  59, 51, 43, 35, 27, 19, 11, 3,
			  61, 53, 45, 37, 29, 21, 13, 5,
			  63, 55, 47, 39, 31, 23, 15, 7};

int IP_1[64] = {40, 8, 48, 16, 56, 24, 64, 32,
				39, 7, 47, 15, 55, 23, 63, 31,
				38, 6, 46, 14, 54, 22, 62, 30,
				37, 5, 45, 13, 53, 21, 61, 29,
				36, 4, 44, 12, 52, 20, 60, 28,
				35, 3, 43, 11, 51, 19, 59, 27,
				34, 2, 42, 10, 50, 18, 58, 26,
				33, 1, 41, 9, 49, 17, 57, 25};

int E[48] = {32, 1, 2, 3, 4, 5,
			 4, 5, 6, 7, 8, 9,
			 8, 9, 10, 11, 12, 13,
			 12, 13, 14, 15, 16, 17,
			 16, 17, 18, 19, 20, 21,
			 20, 21, 22, 23, 24, 25,
			 24, 25, 26, 27, 28, 29,
			 28, 29, 30, 31, 32, 1};

int P[32] = {16, 7, 20, 21,
			 29, 12, 28, 17,
			 1, 15, 23, 26,
			 5, 18, 31, 10,
			 2, 8, 24, 14,
			 32, 27, 3, 9,
			 19, 13, 30, 6,
			 22, 11, 4, 25};

int S[8][4][16] = {
	{14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7,
	 0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8,
	 4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0,
	 15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13},

	{15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10,
	 3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5,
	 0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15,
	 13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9},

	{10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8,
	 13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1,
	 13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7,
	 1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12},

	{7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15,
	 13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9,
	 10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4,
	 3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14},

	{2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9,
	 14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6,
	 4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14,
	 11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3},

	{12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11,
	 10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8,
	 9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6,
	 4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13},

	{4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1,
	 13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6,
	 1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2,
	 6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12},

	{13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7,
	 1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2,
	 7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8,
	 2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}};

int PC1[56] = {57, 49, 41, 33, 25, 17, 9,
			   1, 58, 50, 42, 34, 26, 18,
			   10, 2, 59, 51, 43, 35, 27,
			   19, 11, 3, 60, 52, 44, 36,
			   63, 55, 47, 39, 31, 23, 15,
			   7, 62, 54, 46, 38, 30, 22,
			   14, 6, 61, 53, 45, 37, 29,
			   21, 13, 5, 28, 20, 12, 4};

int PC2[48] = {14, 17, 11, 24, 1, 5,
			   3, 28, 15, 6, 21, 10,
			   23, 19, 12, 4, 26, 8,
			   16, 7, 27, 20, 13, 2,
			   41, 52, 31, 37, 47, 55,
			   30, 40, 51, 45, 33, 48,
			   44, 49, 39, 56, 34, 53,
			   46, 42, 50, 36, 29, 32};
int left[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};
/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

	// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum
	{
		IDD = IDD_ABOUTBOX
	};
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
protected:
	virtual void DoDataExchange(CDataExchange *pDX); // DDX/DDV support
													 //}}AFX_VIRTUAL

	// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange *pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
//{{AFX_MSG_MAP(CAboutDlg)
// No message handlers
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDES_DemoDlg dialog

CDES_DemoDlg::CDES_DemoDlg(CWnd *pParent /*=NULL*/)
	: CDialog(CDES_DemoDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CDES_DemoDlg)
	m_key = _T("");
	m_mingwen = _T("");
	m_L0 = _T("");
	m_R0 = _T("");
	m_Ki = _T("");
	m_ER = _T("");
	m_ki_xor_er = _T("");
	m_sbox = _T("");
	m_fresult = _T("");
	m_L0_R = _T("");
	m_R0_R = _T("");
	m_final = _T("");
	m_lun = 0;
	m_i = 0;
	m_i2 = 0;
	m_i3 = 0;
	m_i4 = 0;
	m_i5 = 0;
	m_oneTimeResult = _T("");
	m_Source = _T("");
	m_Object = _T("");
	m_Decrypted = _T("");
	m_key2 = _T("");
	m_speed = _T("");
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CDES_DemoDlg::DoDataExchange(CDataExchange *pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CDES_DemoDlg)
	DDX_Text(pDX, IDC_KEY, m_key);
	DDV_MaxChars(pDX, m_key, 16);
	DDX_Text(pDX, IDC_MINGWEN, m_mingwen);
	DDV_MaxChars(pDX, m_mingwen, 16);
	DDX_Text(pDX, IDC_L0, m_L0);
	DDX_Text(pDX, IDC_R0, m_R0);
	DDX_Text(pDX, IDC_KI, m_Ki);
	DDX_Text(pDX, IDC_ER, m_ER);
	DDX_Text(pDX, IDC_KI_XOR_ER, m_ki_xor_er);
	DDX_Text(pDX, IDC_SOBX, m_sbox);
	DDX_Text(pDX, IDC_FRESULT, m_fresult);
	DDX_Text(pDX, IDC_L_REGETED, m_L0_R);
	DDX_Text(pDX, IDC_R_REGETED, m_R0_R);
	DDX_Text(pDX, IDC_FINALRESULT, m_final);
	DDX_Text(pDX, IDC_LUN, m_lun);
	DDX_Text(pDX, IDC_I, m_i);
	DDX_Text(pDX, IDC_I2, m_i2);
	DDX_Text(pDX, IDC_I3, m_i3);
	DDX_Text(pDX, IDC_I4, m_i4);
	DDX_Text(pDX, IDC_I5, m_i5);
	DDX_Text(pDX, IDC_ONETIMERESULT, m_oneTimeResult);
	DDX_Text(pDX, IDC_SOURCE, m_Source);
	DDX_Text(pDX, IDC_OBJECT, m_Object);
	DDX_Text(pDX, IDC_OBJECT2, m_Decrypted);
	DDX_Text(pDX, IDC_KEY2, m_key2);
	DDV_MaxChars(pDX, m_key2, 16);
	DDX_Text(pDX, IDC_SPEED, m_speed);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CDES_DemoDlg, CDialog)
//{{AFX_MSG_MAP(CDES_DemoDlg)
ON_WM_SYSCOMMAND()
ON_WM_PAINT()
ON_WM_QUERYDRAGICON()
ON_BN_CLICKED(IDC_IPUT, OnIput)
ON_BN_CLICKED(IDC_GETKI, OnGetki)
ON_BN_CLICKED(IDC_GETER, OnGeter)
ON_BN_CLICKED(IDC_XOR, OnXor)
ON_BN_CLICKED(IDC_THROUGHBOX, OnThroughbox)
ON_BN_CLICKED(IDC_GETF, OnGetf)
ON_BN_CLICKED(IDC_REGET_LR, OnRegetLr)
ON_BN_CLICKED(IDC_IP_R, OnIpR)
ON_BN_CLICKED(IDC_NEXT, OnNext)
ON_BN_CLICKED(IDC_EXIT, OnExit)
ON_BN_CLICKED(IDC_SCODE, OnScode)
ON_BN_CLICKED(IDC_ENCRYPT, OnEncrypt)
ON_BN_CLICKED(IDC_DECRYPT, OnDecrypt)
ON_BN_CLICKED(IDC_OPENS, OnOpens)
ON_BN_CLICKED(IDC_SAVEE, OnSavee)
ON_BN_CLICKED(IDC_SAVED, OnSaved)
//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDES_DemoDlg message handlers

BOOL CDES_DemoDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Add "About..." menu item to system menu.

	// IDM_ABOUTBOX must be in the system command range.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu *pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		CString strAboutMenu;
		strAboutMenu.LoadString(IDS_ABOUTBOX);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);	 // Set big icon
	SetIcon(m_hIcon, FALSE); // Set small icon

	// TODO: Add extra initialization here

	GetDlgItem(IDC_IPUT)->SetFocus();
	GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_GETKI)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_GETER)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_XOR)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_THROUGHBOX)->EnableWindow(FALSE); // 解除使能
	GetDlgItem(IDC_GETF)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_REGET_LR)->EnableWindow(FALSE);	 // 解除使能
	GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_IP_R)->EnableWindow(FALSE);		 // 解除使能
	return TRUE;									 // return TRUE  unless you set the focus to a control
}

void CDES_DemoDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialog::OnSysCommand(nID, lParam);
	}
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CDES_DemoDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CDES_DemoDlg::OnQueryDragIcon()
{
	return (HCURSOR)m_hIcon;
}

// 异或
CString CDES_DemoDlg:: xor (CString s1, CString s2) {
	CString str;
	for (int i = 0; i < s1.GetLength(); i++)
	{
		if (s1.GetAt(i) - s2.GetAt(i) == 0)
			str += '0';
		else
			str += '1';
	}
	return str;
}

	// 二进制转十六进制
	CString CDES_DemoDlg::binaryToHex(CString s)
{
	CString str = "";
	CString temp = "";
	int zhi = 0;
	for (int i = 0; i < s.GetLength() / 4; i++)
	{
		zhi = 0;
		for (int j = 0; j < 4; j++)
		{
			if (s.GetAt(i * 4 + j) == '1')
				zhi += pow(2, 3 - j);
		}
		if (0 == zhi)
			str += "0";
		else if (1 == zhi)
			str += "1";
		else if (2 == zhi)
			str += "2";
		else if (3 == zhi)
			str += "3";
		else if (4 == zhi)
			str += "4";
		else if (5 == zhi)
			str += "5";
		else if (6 == zhi)
			str += "6";
		else if (7 == zhi)
			str += "7";
		else if (8 == zhi)
			str += "8";
		else if (9 == zhi)
			str += "9";
		else if (10 == zhi)
			str += "a";
		else if (11 == zhi)
			str += "b";
		else if (12 == zhi)
			str += "c";
		else if (13 == zhi)
			str += "d";
		else if (14 == zhi)
			str += "e";
		else if (15 == zhi)
			str += "f";
	}
	return str;
}

// 十六进制转二进制
CString CDES_DemoDlg::hexToBinary(CString s)
{
	CString str = "";
	for (int i = 0; i < s.GetLength(); i++)
	{
		switch (s.GetAt(i))
		{
		case '0':
			str += "0000";
			break;
		case '1':
			str += "0001";
			break;
		case '2':
			str += "0010";
			break;
		case '3':
			str += "0011";
			break;
		case '4':
			str += "0100";
			break;
		case '5':
			str += "0101";
			break;
		case '6':
			str += "0110";
			break;
		case '7':
			str += "0111";
			break;
		case '8':
			str += "1000";
			break;
		case '9':
			str += "1001";
			break;
		case 'A':
			str += "1010";
			break;
		case 'B':
			str += "1011";
			break;
		case 'C':
			str += "1100";
			break;
		case 'D':
			str += "1101";
			break;
		case 'E':
			str += "1110";
			break;
		case 'F':
			str += "1111";
			break;
		case 'a':
			str += "1010";
			break;
		case 'b':
			str += "1011";
			break;
		case 'c':
			str += "1100";
			break;
		case 'd':
			str += "1101";
			break;
		case 'e':
			str += "1110";
			break;
		case 'f':
			str += "1111";
			break;
		default:
			break;
		}
	}
	return str;
}

// 数组映射换位函数
CString CDES_DemoDlg::convert(CString s, int a[], int n)
{
	CString str;
	char c;
	for (int i = 0; i < n; i++)
	{
		c = s.GetAt(a[i] - 1);
		str += c;
	}
	return str;
}

// 循环左移
CString CDES_DemoDlg::leftRotate(CString s, int n)
{
	CString str;
	// 得到右边部分
	int i;
	for (i = n; i < s.GetLength(); i++)
	{
		str += s.GetAt(i);
	}
	// 得到左边部分
	for (i = 0; i < n; i++)
	{
		str += s.GetAt(i);
	}
	return str;
}

void CDES_DemoDlg::OnIput()
{

	UpdateData(true);
	CString mingwen = m_mingwen;
	CString key = m_key;
	if (mingwen.GetLength() != 16 || key.GetLength() != 16)
	{
		AfxMessageBox("请输入16个Hex字符！", MB_OK, 0);
	}
	else
	{
		if (!checkInput(m_mingwen) || !checkInput(m_key))
		{
			AfxMessageBox("输入的明文或密钥中含有非16进制字符！", MB_OK, 0);

			m_mingwen = "";
			m_key = "";
			UpdateData(false);
			GetDlgItem(IDC_MINGWEN)->SetFocus();
		}
		else
		{
			// 把明文转换成二进制
			mingwen = hexToBinary(mingwen);
			// 把密钥转换成二进制
			key = hexToBinary(key);
			// 明文进行IP变换
			CString m1 = convert(mingwen, IP, 64);

			// IP变换后分为L0和R0，并用十六进制表示出来
			L0 = m1.Mid(0, 32);
			R0 = m1.Mid(32, 32);
			CString temp;
			temp = binaryToHex(m1.Mid(0, 32));
			m_L0 = temp;
			temp = binaryToHex(m1.Mid(32, 32));
			m_R0 = temp;
			UpdateData(false);
			midkey56 = iniKey(key);

			lun = 0; // 初始化轮数！！！！！！！！！

			m_lun = lun + 1;

			UpdateData(false);
			UpdateData(true);
			R = hexToBinary(m_R0); // 初始化每步的R！！！！！！！！！二进制！！！！！！
			// 密钥按钮获得focus
			m_i = 0;
			UpdateData(false);

			GetDlgItem(IDC_NEXT)->EnableWindow(TRUE);		// 解除使能
			GetDlgItem(IDC_NEXT)->EnableWindow(TRUE);		// 解除使能
			GetDlgItem(IDC_GETKI)->EnableWindow(TRUE);		// 解除使能
			GetDlgItem(IDC_GETER)->EnableWindow(TRUE);		// 解除使能
			GetDlgItem(IDC_XOR)->EnableWindow(TRUE);		// 解除使能
			GetDlgItem(IDC_THROUGHBOX)->EnableWindow(TRUE); // 解除使能
			GetDlgItem(IDC_GETF)->EnableWindow(TRUE);		// 解除使能
			GetDlgItem(IDC_REGET_LR)->EnableWindow(TRUE);	// 解除使能
			GetDlgItem(IDC_NEXT)->EnableWindow(TRUE);		// 解除使能
			GetDlgItem(IDC_IP_R)->EnableWindow(FALSE);		// 解除使能
			GetDlgItem(IDC_GETKI)->SetFocus();

			// 清空类的临时成员变量和各个文本框状态，防止因为点击过旧数据造成的污染
			fResult = "";
			sboxResult = "";
			ER = "";
			midkey = "";
			m_Ki = "";
			m_ER = "";
			m_ki_xor_er = "";
			m_sbox = "";
			m_fresult = "";
			m_L0_R = "";
			m_R0_R = "";
			m_final = "";
			m_i = 0;
			m_i2 = 0;
			m_i3 = 0;
			m_i4 = 0;
			m_i5 = 0;

			m_oneTimeResult = "";
			UpdateData(false);
			m_oneTimeResult += "明文：" + m_mingwen + "\r\n";
			m_oneTimeResult += "密钥：" + m_key + "\r\n";
			m_oneTimeResult += "\r\n";
			m_oneTimeResult += "\r\n";
			m_oneTimeResult += "----第1轮-------------------\r\n";
			CString showlun;
			showlun.Format("%d", lun);
			m_oneTimeResult += "L" + showlun + "：" + m_L0 + "\r\n";
			m_oneTimeResult += "R" + showlun + "：" + m_R0 + "\r\n\r\n";
			UpdateData(false);
		}
	}
}

CString CDES_DemoDlg::iniKey(CString k)
{
	CString key = m_key;
	UpdateData(false);
	key = hexToBinary(key);
	key = convert(key, PC1, 56);
	return key;
}

// 得到每步Ki，用lun来控制轮数
void CDES_DemoDlg::OnGetki()
{
	CString C0, D0;
	midkey56 = getMidKeyi(lun);			 // 此时midkey56是56位
	midkey = convert(midkey56, PC2, 48); // 经过PC2变换后midkey为48位
	CString keyi;
	// 把中间key转换成十六进制显示
	keyi = binaryToHex(midkey);
	m_Ki = keyi;
	m_i = lun + 1;
	UpdateData(false);
	// 计算ER获得focus
	GetDlgItem(IDC_GETER)->SetFocus();

	// 右方显示
	CString showlun;
	showlun.Format("%d", lun + 1);
	m_oneTimeResult += "K" + showlun + "：" + m_Ki + "\r\n\r\n";
	UpdateData(false);
}

// 得到每步中间Ci和Di
CString CDES_DemoDlg::getMidKeyi(int l)
{
	CString key;
	C = midkey56.Mid(0, 28);
	D = midkey56.Mid(28, 28);
	C = leftRotate(C, left[l]);
	D = leftRotate(D, left[l]);
	key = C + D;
	return key;
}

void CDES_DemoDlg::OnGeter()
{
	CString er = convert(R0, E, 48); // 扩展R为48位
	ER = er;						 // 类变量ER赋值
	m_ER = binaryToHex(er);
	UpdateData(false);
	// ER异或XR获得focus
	GetDlgItem(IDC_XOR)->SetFocus();
	// 右方显示
	CString showlun;
	showlun.Format("%d", lun + 1);
	m_oneTimeResult += "E(R)" + showlun + "：" + m_ER + "\r\n\r\n";
	UpdateData(false);
}

void CDES_DemoDlg::OnXor()
{
	CString x = xor(ER, midkey);
	x = binaryToHex(x);
	m_ki_xor_er = x;
	UpdateData(false);
	// S盒变换获得focus
	GetDlgItem(IDC_THROUGHBOX)->SetFocus();
	// 右方显示
	CString showlun;
	showlun.Format("%d", lun + 1);
	m_oneTimeResult += "E(R) xor K" + showlun + "：" + m_ki_xor_er + "\r\n\r\n";
	UpdateData(false);
}

// Ki和E(R)异或的结果通过SBOX
void CDES_DemoDlg::OnThroughbox()
{
	CString kixorer = xor(ER, midkey); // Ki和E(R)异或结果为48位
	kixorer = allThroughBox(kixorer);  // 通过SBOX结果为48位
	sboxResult = kixorer;
	kixorer = binaryToHex(kixorer); // 结果转换成16进制显示
	m_sbox = kixorer;
	UpdateData(false);
	// f函数计算得到focus
	GetDlgItem(IDC_GETF)->SetFocus();

	// 右方显示
	CString showlun;
	showlun.Format("%d", lun + 1);
	m_oneTimeResult += "S_BOX()" + showlun + "：" + m_sbox + "\r\n\r\n";
	UpdateData(false);
}

// 6位数据经过SBOX
CString CDES_DemoDlg::Sbox(CString s, int l)
{
	CString afterBox;
	int row = 0;
	int col = 0;
	// 把进入SBOX的六位二进制形式的字符串每位转换成实际的整型0和1
	int x[6];
	for (int i = 0; i < 6; i++)
	{
		if (s.GetAt(i) == '1')
			x[i] = 1;
		else if (s.GetAt(i) == '0')
			x[i] = 0;
	}
	// 第一位和第6位决定行
	row += (x[0] * 2 + x[5]);
	// 第2至5位决定列
	col += (x[1] * 8 + x[2] * 4 + x[3] * 2 + x[4]);
	// 取出整型
	int result = S[l][row][col];
	// 转换成二进制形式字符串
	switch (result)
	{
	case 0:
		afterBox = "0000";
		break;
	case 1:
		afterBox = "0001";
		break;
	case 2:
		afterBox = "0010";
		break;
	case 3:
		afterBox = "0011";
		break;
	case 4:
		afterBox = "0100";
		break;
	case 5:
		afterBox = "0101";
		break;
	case 6:
		afterBox = "0110";
		break;
	case 7:
		afterBox = "0111";
		break;
	case 8:
		afterBox = "1000";
		break;
	case 9:
		afterBox = "1001";
		break;
	case 10:
		afterBox = "1010";
		break;
	case 11:
		afterBox = "1011";
		break;
	case 12:
		afterBox = "1100";
		break;
	case 13:
		afterBox = "1101";
		break;
	case 14:
		afterBox = "1110";
		break;
	case 15:
		afterBox = "1111";
		break;
	default:
		break;
	}
	return afterBox;
}

// 48位数据通过SBOX
CString CDES_DemoDlg::allThroughBox(CString s)
{
	CString ss[8];
	// 得到进入SBOX的8组6位数据
	ss[0] = s.Mid(0, 6);
	ss[1] = s.Mid(6, 6);
	ss[2] = s.Mid(12, 6);
	ss[3] = s.Mid(18, 6);
	ss[4] = s.Mid(24, 6);
	ss[5] = s.Mid(30, 6);
	ss[6] = s.Mid(36, 6);
	ss[7] = s.Mid(42, 6);

	int i;
	for (i = 0; i < 8; i++)
	{
		ss[i] = Sbox(ss[i], i);
	}

	CString result;
	for (i = 0; i < 8; i++)
	{
		result += ss[i];
	}

	sboxResult = result; // 保存经过sbox后的32位数据，待进行P变换
	return result;
}

// 经过P变换
void CDES_DemoDlg::OnGetf()
{
	CString str;
	str = convert(sboxResult, P, 32); // 进行P变换
	fResult = str;
	str = binaryToHex(str); // 转换成16进制显示
	m_fresult = str;
	UpdateData(false);
	// 重新进行下一轮获得focus
	GetDlgItem(IDC_REGET_LR)->SetFocus();
	// 右方显示
	CString showlun;
	showlun.Format("%d", lun + 1);
	m_oneTimeResult += "f()" + showlun + "：" + m_fresult + "\r\n\r\n";
	UpdateData(false);
}
// 得到下一轮的L0，R0，并重新给L0, R0 赋新值
void CDES_DemoDlg::OnRegetLr()
{
	CString R0temp, L0temp;
	// 由于可能存在用户直接连续点击下一轮的情况，防止用上旧的 fResult，确保其在使用前长度合法
	if (fResult.GetLength() != 32)
	{
		AfxMessageBox("请先依次执行获取Ki、E(R)等过程，或直接点击“一步完成本轮”！", MB_OK, 0);
		return;
	}

	// 重新得到下一轮的L0，R0！
	if (lun != 15)
	{
		R0temp = xor(L0, fResult);
		L0 = R0;
		R0 = R0temp;
	}
	else if (lun == 15)
	{
		R0temp = xor(L0, fResult);
		R0 = R0;
		L0 = R0temp;
		GetDlgItem(IDC_GETKI)->EnableWindow(FALSE);		 // 解除使能
		GetDlgItem(IDC_GETER)->EnableWindow(FALSE);		 // 解除使能
		GetDlgItem(IDC_XOR)->EnableWindow(FALSE);		 // 解除使能
		GetDlgItem(IDC_THROUGHBOX)->EnableWindow(FALSE); // 解除使能
		GetDlgItem(IDC_GETF)->EnableWindow(FALSE);		 // 解除使能
		GetDlgItem(IDC_REGET_LR)->EnableWindow(FALSE);	 // 解除使能
		GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);		 // 解除使能
		GetDlgItem(IDC_IP_R)->EnableWindow(TRUE);		 // 解除使能
		GetDlgItem(IDC_IP_R)->SetFocus();
	}
	// 转换成16进制显示
	R0temp = binaryToHex(R0);
	L0temp = binaryToHex(L0);
	m_L0 = L0temp;
	m_L0_R = L0temp;
	m_R0 = R0temp;
	m_R0_R = R0temp;
	UpdateData(false);
	lun++; // 轮数自加
	if (lun == 16)
	{
		m_lun = lun;
	}
	else
	{
		m_lun = lun + 1;
	}

	m_i2 = lun;
	m_i3 = lun;
	m_i4 = lun;
	m_i5 = lun;
	UpdateData(false);
	GetDlgItem(IDC_GETKI)->SetFocus();

	// 右方显示
	CString showlun;
	showlun.Format("%d", lun);
	CString showlun1;
	showlun1.Format("%d", lun + 1);
	if (lun != 16)
	{
		m_oneTimeResult += "----第" + showlun1 + "轮-------------------\r\n";
	}
	m_oneTimeResult += "L" + showlun + "：" + m_L0 + "\r\n";
	m_oneTimeResult += "R" + showlun + "：" + m_R0 + "\r\n\r\n";

	// 此时本轮计算完毕，清空中间过程变量强制下一轮重新计算 fResult
	fResult = "";
	UpdateData(false);
}

void CDES_DemoDlg::OnIpR()
{
	CString lastmiwen;
	lastmiwen = L0 + R0;
	lastmiwen = convert(lastmiwen, IP_1, 64);
	m_final = binaryToHex(lastmiwen);
	UpdateData(false);

	GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_GETKI)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_GETER)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_XOR)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_THROUGHBOX)->EnableWindow(FALSE); // 解除使能
	GetDlgItem(IDC_GETF)->EnableWindow(FALSE);		 // 解除使能
	GetDlgItem(IDC_REGET_LR)->EnableWindow(FALSE);	 // 解除使能
	GetDlgItem(IDC_NEXT)->EnableWindow(FALSE);		 // 解除使能

	// 右方显示最终结果
	m_oneTimeResult += "----最终密文---------------\r\n\r\n";
	m_oneTimeResult += m_final;
	m_oneTimeResult += "\r\n";
	UpdateData(false);
}

// 检查输入的合法性：必须为十六进制范围的字符
bool CDES_DemoDlg::checkInput(CString s)
{
	for (int i = 0; i < s.GetLength(); i++)
	{
		if (
			(s.GetAt(i) >= '0' && s.GetAt(i) <= '9') ||
			(s.GetAt(i) >= 'a' && s.GetAt(i) <= 'f') ||
			(s.GetAt(i) >= 'A' && s.GetAt(i) <= 'F'))
		{
			continue;
		}
		else
		{
			return 0; // 输入不合法，返回0
			break;
		}
	}
	return 1; // 输入合法，返回1
}

void CDES_DemoDlg::OnNext()
{
	OnGetki();
	OnGeter();
	OnXor();
	OnThroughbox();
	OnGetf();
	OnRegetLr();
}

// 退出程序
void CDES_DemoDlg::OnExit()
{
	PostQuitMessage(WM_QUIT);
}

// 查看源代码
void CDES_DemoDlg::OnScode()
{
	scDlg.DoModal();
}

void CDES_DemoDlg::OnEncrypt()
{
	clock_t startTime = clock();
	UpdateData(TRUE);
	if (m_Source == "")
		return;

	CString keytemp = m_key2;
	UpdateData(false);
	if (keytemp.GetLength() != 16)
	{
		AfxMessageBox("请输入16个Hex字符！", MB_OK, 0);
	}
	else
	{
		if (!checkInput(m_key2))
		{
			AfxMessageBox("输入的密钥中含有非16进制字符！", MB_OK, 0);
			m_key2 = "";
			UpdateData(false);
			GetDlgItem(IDC_KEY2)->SetFocus();
		}
		else
		{
			CFile ff(m_Source, CFile::modeRead);
			long lFileLen = ff.GetLength();
			long c = lFileLen / 16;
			long d = lFileLen % 16;

			CFile fp(m_Object, CFile::modeCreate | CFile::modeWrite);
			fp.SeekToBegin();
			ff.SeekToBegin();

			DES jm;

			char inbuff[8], oubuff[8], skey[8];

			CString m_filekey = binaryToASCII(hexToBinary(m_key2));
			memcpy(skey, (LPCTSTR)m_filekey, 8);

			char hexBuff[18];

			for (long i = 0; i < c; i++)
			{
				ff.Read(hexBuff, 16);
				// 把16位的Hex字符串还原为8位的有效二进制参与加密
				for (int k = 0; k < 8; k++)
				{
					unsigned int val;
					sscanf(&hexBuff[k * 2], "%02x", &val);
					inbuff[k] = (char)val;
				}

				jm.Des_Go(oubuff, inbuff, sizeof(inbuff), skey, sizeof(skey), DES_ENCRYPT);

				// 将8位二进制密文转换为16位Hex字符串进行保存，保证与模式一结果表现一致
				for (int k = 0; k < 8; k++)
				{
					sprintf(&hexBuff[k * 2], "%02x", (unsigned char)oubuff[k]);
				}
				fp.Write(hexBuff, 16);
			}
			if (d > 0)
			{
				memset(hexBuff, '0', 16); // 清除残留旧数据，不足16字符的部分使用 '0' 补字符
				ff.Read(hexBuff, d);
				for (int k = 0; k < 8; k++)
				{
					unsigned int val;
					sscanf(&hexBuff[k * 2], "%02x", &val);
					char b = (char)val;
					char r = 0;
					for (int bit = 0; bit < 8; bit++)
					{
						if (b & (1 << bit))
							r |= (1 << (7 - bit));
					}
					inbuff[k] = r;
				}

				jm.Des_Go(oubuff, inbuff, sizeof(inbuff), skey, sizeof(skey), DES_ENCRYPT);

				for (int k = 0; k < 8; k++)
				{
					char b = oubuff[k];
					char r = 0;
					for (int bit = 0; bit < 8; bit++)
					{
						if (b & (1 << bit))
							r |= (1 << (7 - bit));
					}
					sprintf(&hexBuff[k * 2], "%02x", (unsigned char)r);
				}
				fp.Write(hexBuff, 16);
			}

			clock_t endTime = clock();
			double time = (double)(endTime - startTime) / CLOCKS_PER_SEC;
			double speed = (double)(fileLength / (time * 1024));
			m_speed.Format("%.3f", speed);
			m_speed += " KB/s";
			UpdateData(false);

			ff.Close();
			fp.Close();
			AfxMessageBox("加密成功！");
			UpdateData(FALSE);
		}
	}
}

// 把16进制的字符表示转换成实际字符串
CString CDES_DemoDlg::binaryToASCII(CString s)
{
	CString asc;
	char c = 0;
	for (int i = 0; i < 8; i++)
	{
		c = 0;
		for (int j = 0; j < 8; j++)
		{
			if (s.GetAt(i * 8 + j) == '1')
			{
				c += (int)pow(2, 7 - j);
			}
		}
		asc += c;
	}
	return asc;
}

void CDES_DemoDlg::OnDecrypt()
{
	clock_t startTime = clock();
	UpdateData(TRUE);
	if (m_Object == "")
		return;
	CFile ff(m_Object, CFile::modeRead);
	long lFileLen = ff.GetLength();
	long c = lFileLen / 16; // 由于加密时保存为16个字符的Hex，所以以16位为一组解密块
	long d = lFileLen % 16; // 此时应当为0，如果不是说明文件受损

	CFile fp(m_Decrypted, CFile::modeCreate | CFile::modeWrite);
	fp.SeekToBegin();
	ff.SeekToBegin();

	// CString inbuff;

	DES jm;

	char inbuff[8], oubuff[8], skey[8];
	char hexBuff[18]; // 解密时同样预留结尾 '\0' 空间，防止部分扫描函数引发越界

	CString m_filekey = binaryToASCII(hexToBinary(m_key2));
	memcpy(skey, (LPCTSTR)m_filekey, 8);

	CTime tm1, tm2;
	tm1 = CTime::GetCurrentTime();

	for (long i = 0; i < c; i++)
	{
		ff.Read(hexBuff, 16);
		// 把16位的Hex字符串还原为8位的有效二进制参与解密
		for (int k = 0; k < 8; k++)
		{
			unsigned int val;
			sscanf(&hexBuff[k * 2], "%02x", &val);
			inbuff[k] = (char)val;
		}

		jm.Des_Go(oubuff, inbuff, sizeof(inbuff), skey, sizeof(skey), DES_DECRYPT);

		// 将8位二进制数据转换回16位Hex字符串以还原到最初的明文表现形式
		for (int k = 0; k < 8; k++)
		{
			sprintf(&hexBuff[k * 2], "%02x", (unsigned char)oubuff[k]);
		}

		if (i == c - 1)
		{
			// 最后一组块时，去除可能为了补齐而填充的 '0' 字符
			int validChars = 16;
			while (validChars > 0 && hexBuff[validChars - 1] == '0')
			{
				validChars--;
			}
			if (validChars > 0)
			{
				// 因为补齐可能少于一整组，但 hex pair 最少是 2 个字符
				fp.Write(hexBuff, validChars);
			}
		}
		else
		{
			fp.Write(hexBuff, 16);
		}
	}
	if (d > 0)
	{
		AfxMessageBox("文件可能已损坏或非经des加密过");
	}

	ff.Close();
	fp.Close();
	UpdateData(FALSE);
	clock_t endTime = clock();
	double time = (double)(endTime - startTime) / CLOCKS_PER_SEC;
	double speed = (double)(fileLength / (time * 1024));
	m_speed.Format("%.3f", speed);
	m_speed += " KB/s";
	UpdateData(false);
	AfxMessageBox("解密成功！");
}

void CDES_DemoDlg::OnOpens()
{
	CString m_fName;
	CString FileTitle;
	char Filter[] = "所有文件(*.*)|*.*||";
	CFileDialog dlgOpen(TRUE, 0, 0, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, (LPCTSTR)Filter, NULL);
	if (dlgOpen.DoModal() == IDOK)
	{
		m_fName = dlgOpen.GetPathName();
		m_Source = m_fName;
		m_Object = "";
		m_Decrypted = "";
		int indexOfDot = 0; // 记录“.”的索引
		int i = m_fName.GetLength() - 1;
		// 处理加密到某文件
		while (1 && i > 0)
		{
			if (m_fName.GetAt(i) == '.')
			{
				indexOfDot = i; // 记录下来
				break;
			}
			else
				i--;
		}
		// 点之前一样
		int j;
		for (j = 0; j < indexOfDot; j++)
		{
			m_Object += m_fName.GetAt(j);
		}
		// 加上文件后缀
		m_Object += "_ecp.";
		// 加上扩展名
		for (j = indexOfDot + 1; j < m_fName.GetLength(); j++)
		{
			m_Object += m_fName.GetAt(j);
		}

		// 处理解密到某文件

		// 点之前一样
		for (j = 0; j < indexOfDot; j++)
		{
			m_Decrypted += m_fName.GetAt(j);
		}
		// 加上文件后缀
		m_Decrypted += "_dcp.";
		// 加上扩展名
		for (j = indexOfDot + 1; j < m_fName.GetLength(); j++)
		{
			m_Decrypted += m_fName.GetAt(j);
		}
		UpdateData(false);
		FileTitle = dlgOpen.GetFileName(); // 取得要分割的文件名（不包含路径、扩展名）
		CFile f;
		f.Open(m_Source, CFile::modeRead);
		fileLength = f.GetLength();
		f.Close();
	}
	else
		return;
}

void CDES_DemoDlg::OnSavee()
{
	CString m_fName;
	CString FileTitle;
	char Filter[] = "所有文件(*.*)|*.*||";
	CFileDialog dlgOpen(TRUE, 0, 0, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, (LPCTSTR)Filter, NULL);
	if (dlgOpen.DoModal() == IDOK)
	{
		m_fName = dlgOpen.GetPathName();
		m_Object = m_fName + ".ecp";
		UpdateData(false);
		FileTitle = dlgOpen.GetFileName(); // 取得要分割的文件名（不包含路径、扩展名）
	}
	else
		return;
}

void CDES_DemoDlg::OnSaved()
{
	CString m_fName;
	CString FileTitle;
	char Filter[] = "所有文件(*.*)|*.*||";
	CFileDialog dlgOpen(FALSE, 0, 0, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, (LPCTSTR)Filter, NULL);
	if (dlgOpen.DoModal() == IDOK)
	{
		m_fName = dlgOpen.GetPathName();
		m_Decrypted = m_fName + ".dcp";
		UpdateData(false);
		FileTitle = dlgOpen.GetFileName(); // 取得要分割的文件名（不包含路径、扩展名）
	}
	else
		return;
}
