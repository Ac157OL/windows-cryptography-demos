// DES.h: interface for the DES class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DES_H__7270AEAB_7BE6_4561_905A_4F38A35806BA__INCLUDED_)
#define AFX_DES_H__7270AEAB_7BE6_4561_905A_4F38A35806BA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

enum    {DES_ENCRYPT,DES_DECRYPT};

class DES  
{
public:
	bool Des_Go(char *Out, char *In, long datalen, const char *Key, int keylen, bool Type);
	DES();
	virtual ~DES();

};

#endif // !defined(AFX_DES_H__7270AEAB_7BE6_4561_905A_4F38A35806BA__INCLUDED_)
