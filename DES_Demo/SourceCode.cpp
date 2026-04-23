// SourceCode.cpp : implementation file
//

#include "stdafx.h"
#include "DES_Demo.h"
#include "SourceCode.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// SourceCode dialog


SourceCode::SourceCode(CWnd* pParent /*=NULL*/)
	: CDialog(SourceCode::IDD, pParent)
{
	//{{AFX_DATA_INIT(SourceCode)
	m_SC = _T("");
	//}}AFX_DATA_INIT
}


void SourceCode::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(SourceCode)
	DDX_Text(pDX, IDC_SOURCECODE, m_SC);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(SourceCode, CDialog)
	//{{AFX_MSG_MAP(SourceCode)
	ON_BN_CLICKED(IDC_CLOSE, OnClose)
	ON_BN_CLICKED(IDC_LFTROTATE, OnLftrotate)
	ON_BN_CLICKED(IDC_XOR, OnXor)
	ON_BN_CLICKED(IDC_ZHIHUAN, OnZhihuan)
	ON_BN_CLICKED(IDC_IPZHIHUAN, OnIpzhihuan)
	ON_BN_CLICKED(IDC_GETKIE, OnGetkie)
	ON_BN_CLICKED(IDC_SBOXSBOX, OnSboxsbox)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// SourceCode message handlers

void SourceCode::OnClose() 
{
	OnOK();	
}

void SourceCode::OnLftrotate() 
{
	int length,i;
	char path[256];
	CFile cf;
	GetModuleFileName(NULL,path,sizeof(path));
	i = strlen(path) - 1;
	while(i>0&&path[i--]!='\\');
	path[i+1]='\0';
	//MessageBox(path);
	strcat(path,"\\ss1.txt");

	if(!cf.Open(path,CFile::modeRead))
	{
		AfxMessageBox("打开文件失败！",MB_OKCANCEL,0);
	}
	else
	{
		length=cf.GetLength();				//得到文件长度
		cf.Close();
		FILE *f;
		f=fopen(path,"r");
		char c;
		CString s;
		m_SC="";
		for(int i=0;i<length;i++)
		{
			c=fgetc(f);
			if(c=='\n')
			{				//对回车的显示进行特殊处理
				m_SC+="\r\n";
			}
			else	
				m_SC+=c;	
		}
		fclose(f);
		UpdateData(false);
	}	
}

void SourceCode::OnXor() 
{
	int length,i;
	char path[256];
	CFile cf;
	GetModuleFileName(NULL,path,sizeof(path));
	i = strlen(path) - 1;
	while(i>0&&path[i--]!='\\');
	path[i+1]='\0';
	//MessageBox(path);
	strcat(path,"\\ss2.txt");

	if(!cf.Open(path,CFile::modeRead))
	{
		AfxMessageBox("打开文件失败！",MB_OKCANCEL,0);
	}
	else
	{
		length=cf.GetLength();				//得到文件长度
		cf.Close();
		FILE *f;
		f=fopen(path,"r");
		char c;
		CString s;
		m_SC="";
		for(int i=0;i<length;i++)
		{
			c=fgetc(f);
			if(c=='\n')
			{				//对回车的显示进行特殊处理
				m_SC+="\r\n";
			}
			else	
				m_SC+=c;	
		}
		fclose(f);
		UpdateData(false);
	}	
}

void SourceCode::OnZhihuan() 
{
	int length,i;
	char path[256];
	CFile cf;
	GetModuleFileName(NULL,path,sizeof(path));
	i = strlen(path) - 1;
	while(i>0&&path[i--]!='\\');
	path[i+1]='\0';
	//MessageBox(path);
	strcat(path,"\\ss3.txt");

	if(!cf.Open(path,CFile::modeRead))
	{
		AfxMessageBox("打开文件失败！",MB_OKCANCEL,0);
	}
	else
	{
		length=cf.GetLength();				//得到文件长度
		cf.Close();
		FILE *f;
		f=fopen(path,"r");
		char c;
		CString s;
		m_SC="";
		for(int i=0;i<length;i++)
		{
			c=fgetc(f);
			if(c=='\n')
			{				//对回车的显示进行特殊处理
				m_SC+="\r\n";
			}
			else	
				m_SC+=c;	
		}
		fclose(f);
		UpdateData(false);
	}	
}

void SourceCode::OnIpzhihuan() 
{
	int length,i;
	char path[256];
	CFile cf;
	GetModuleFileName(NULL,path,sizeof(path));
	i = strlen(path) - 1;
	while(i>0&&path[i--]!='\\');
	path[i+1]='\0';
	//MessageBox(path);
	strcat(path,"\\ss4.txt");

	if(!cf.Open(path,CFile::modeRead))
	{
		AfxMessageBox("打开文件失败！",MB_OKCANCEL,0);
	}
	else
	{
		length=cf.GetLength();				//得到文件长度
		cf.Close();
		FILE *f;
		f=fopen(path,"r");
		char c;
		CString s;
		m_SC="";
		for(int i=0;i<length;i++)
		{
			c=fgetc(f);
			if(c=='\n')
			{				//对回车的显示进行特殊处理
				m_SC+="\r\n";
			}
			else	
				m_SC+=c;	
		}
		fclose(f);
		UpdateData(false);
	}	
}

void SourceCode::OnGetkie() 
{
	int length,i;
	char path[256];
	CFile cf;
	GetModuleFileName(NULL,path,sizeof(path));
	i = strlen(path) - 1;
	while(i>0&&path[i--]!='\\');
	path[i+1]='\0';
	//MessageBox(path);
	strcat(path,"\\ss5.txt");

	if(!cf.Open(path,CFile::modeRead))
	{
		AfxMessageBox("打开文件失败！",MB_OKCANCEL,0);
	}
	else
	{
		length=cf.GetLength();				//得到文件长度
		cf.Close();
		FILE *f;
		f=fopen(path,"r");
		char c;
		CString s;
		m_SC="";
		for(int i=0;i<length;i++)
		{
			c=fgetc(f);
			if(c=='\n')
			{				//对回车的显示进行特殊处理
				m_SC+="\r\n";
			}
			else	
				m_SC+=c;	
		}
		fclose(f);
		UpdateData(false);
	}	
}

void SourceCode::OnSboxsbox() 
{
	int length,i;
	char path[256];
	CFile cf;
	GetModuleFileName(NULL,path,sizeof(path));
	i = strlen(path) - 1;
	while(i>0&&path[i--]!='\\');
	path[i+1]='\0';
	//MessageBox(path);
	strcat(path,"\\ss6.txt");

	if(!cf.Open(path,CFile::modeRead))
	{
		AfxMessageBox("打开文件失败！",MB_OKCANCEL,0);
	}
	else
	{
		length=cf.GetLength();				//得到文件长度
		cf.Close();
		FILE *f;
		f=fopen(path,"r");
		char c;
		CString s;
		m_SC="";
		for(int i=0;i<length;i++)
		{
			c=fgetc(f);
			if(c=='\n')
			{				//对回车的显示进行特殊处理
				m_SC+="\r\n";
			}
			else	
				m_SC+=c;	
		}
		fclose(f);
		UpdateData(false);
	}	
}
