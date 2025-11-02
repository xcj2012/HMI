/*************************************************************************
* 
*   版权所有(C) 天津凯发电气股份有限公司(KeyVia).
* 
*************************************************************************/

/*************************************************************************
* 
*   文件名称：
*			Translator.cpp
* 
*   软件模块：液晶 多语言翻译
*
* 
*	描述
* 
* 
* 
*   函数 	LONG Load(char* LanName) 装载语言文件， LanName是语言文件名
*			char* GetTrString(char* str) 得到字符串str的翻译字符串
*			char* GetTrString(char* pContext, char* str) 	得到上下文为pContext的字符串str的翻译字符串		
*
*
*	修改历史
* 
*		修改人		修改日期		修改内容
* 
*		kangqian	2009-11-18		初始创建
* 
*************************************************************************/
#include "Translator.h"
#include "kTrans.h"
#include "global/windowdefault.h"

CTranslator::CTranslator()
{
	m_nHashSize = 1;
	m_pHashNode = NULL;
	m_LangString = NULL;
	m_nKeyCount = 0;
	m_nCurLangIndex = 1; //默认的是要翻译的
    m_bFinishLoadTrans=false;
}

CTranslator::~CTranslator()
{

}

WORD CTranslator::CalCheckSum(BYTE *pBuf,DWORD nLen)
{
	WORD	wTmp = 0x55AA;
	DWORD	i;
	
	if(pBuf == NULL)
		return 0;
	
	for(i=0; i < nLen; i++)
	{
		wTmp += pBuf[i];
	}
	return ~wTmp;
}

/****************************************************************************************
 * 功能描述: 
 * 参数说明: 
 * 返回代码: 
 * 其它: 
 *****************************************************************************************/
LONG CTranslator::CheckCommonFileHead()
{
	if(m_pCommonFileHead == NULL)
		return 1;
	//计算文件头校验码是否正确
	WORD wCheck = CalCheckSum((unsigned char *)m_pCommonFileHead, sizeof(TCommonFileHeadTrans)-4);
        DWORD dwCheck = wordToDword(wCheck,0);
	
	if(dwCheck != m_pCommonFileHead->dwCheck)
		return 2;
	return 0;

}

/****************************************************************************************
 * 功能描述: 
 * 参数说明: 
 * 返回代码: 
 * 其它: 
 *****************************************************************************************/
LONG CTranslator::CheckFile()
{
	if(m_pCommonFileHead == NULL)
		return 1;
	if(m_pCommonFileHead->dwSize ==0)
		return 1;

	if(m_pHashHead == NULL)
		return 1;

	//计算文件头校验码是否正确
	WORD wCheck = CalCheckSum((unsigned char*)m_pHashHead, 
				m_pCommonFileHead->dwSize - 2-sizeof(TCommonFileHeadTrans));

	//@	//2011-3-10 9:32:14 pFileCheck 可能不按word对齐的,所以不直接用word*而是用字节拼合
	char* pFileCheck = ((char*)m_pCommonFileHead+m_pCommonFileHead->dwSize -2);
	WORD wFileCheck =  MAKEWORD(pFileCheck[0], pFileCheck[1]);

	if(wCheck != wFileCheck)
		return 3;
	return 0;
}


void  CTranslator::SetCurLang(int nLangIndex)
{
	m_nCurLangIndex = nLangIndex;
}

/****************************************************************************************
 * 功能描述: 得到字符串对应的翻译字符串
 * 参数说明: 
 *			- char* pContext 上下文
 *			- char* str 要翻译的字符串
 * 返回代码: 译文
 * 其它: 
 *****************************************************************************************/
const char* CTranslator::GetTrString(const char* pContext, const char* str, const char* szComment, int& nResult)
{
    if ((m_nKeyCount ==0)||(!m_bFinishLoadTrans))
	{	
		nResult = -1;
		return str;
	}
	char strHash[512];
	if(szComment)
		sprintf(strHash, "%s%s%s", pContext, str, szComment);
	else
		sprintf(strHash, "%s%s", pContext, str);

	//计算哈希值
	DWORD dwKey = JSHash(strHash); 
	//找到该关键字在hash表中的文字
	int pos = GetHashTablePos(dwKey,strHash, str);

	//@	//2011-3-10 9:33:09 pos 可能=0的，原来判断<=0有问题
	if (pos < 0)
	{
		nResult = -1;

		return str;
	}
	else
	{
		nResult = 0;

		 return  m_LangString + m_pHashNode[pos].nAddress;
	}

}

/****************************************************************************************
 * 功能描述: 得到字符串对应的翻译字符串
 * 参数说明: 
 *			- char* str 要翻译的字符串
 * 返回代码: 翻译好的字符串
 * 其它: 
 *****************************************************************************************/
const char* CTranslator::GetTrString(const char* str)
{
    if ((m_nKeyCount ==0) || (m_nCurLangIndex == 0)||(!m_bFinishLoadTrans))
	{
		return str;
	}

	//计算哈希值
	DWORD dwKey = JSHash(str); 
	//找到该关键字在hash表中的文字
	int pos = GetHashTablePos(dwKey,str, str);

//@	//2011-3-10 9:33:09 pos 可能=0的，原来判断<=0有问题
	if (pos < 0)
	{
		return str;
	}
	else
		 return  m_LangString + m_pHashNode[pos].nAddress;

}
/****************************************************************************************
 * 功能描述: 得到关键字为dwKey的节点位置
 * 参数说明: 
 *			- DWORD dwKey hash关键字
 *			- char* strSrc 源字符串
 *			--char* strcmpStr 键值重复时用来区别字符串
 * 返回代码: 节点位置， 返回-1表示找不到对应节点
 * 其它: 
 *****************************************************************************************/
int CTranslator::GetHashTablePos(DWORD dwKey, const char* strSrc,const char* strcmpStr)
{
    (void)strSrc;
	int i= 1;
	//初次散列位置
	int nPos = dwKey%m_nHashSize;
	int nStart = nPos;
	char* strFileSrc = NULL;

	//2011-2-16 10:37:21 判读.naddress != -1
	//散列到的节点内容不是空的   翻译文件的节点内容在初始化时.naddress初始化为-1， nkeyvalue初始化为0
	//非空节点的.nAddress 不可能是-1， nkeyvalue也不可能是0
	while((m_pHashNode[nPos].nAddress !=(WORD)-1 )&&(m_pHashNode[nPos].nKeyValue !=0))
	{
		if (dwKey == m_pHashNode[nPos].nKeyValue)
		{
			//还需判断是否键值有重复的
			if(m_pHashNode[nPos].nSrcAddress == (WORD)-1)
				return nPos;
			else
			{
				//有重复键值的，需要判断源字符
				strFileSrc = (char*)(m_LangString + m_pHashNode[nPos].nSrcAddress);
				if(strcmp(strcmpStr, strFileSrc) == 0)
					return nPos;
			}
		}
		nPos = (dwKey+i)%m_nHashSize;
		if (nPos == nStart)
		{ 
			//转了一圈又回到原来位置， 说明没有匹配的关键字
			return -1;
		}
		i++;
	}
	return -1;
}

/****************************************************************************************
 * 功能描述: 字符串hash算法 JSHash
 * 参数说明: 
 *			- char * str 要计算的字符串
 * 返回代码:  哈希值
 * 其它:  
 *****************************************************************************************/
DWORD CTranslator::JSHash(const char * str)
{
	DWORD  hash  =   1315423911 ;
	
	while  ( * str)
	{
		hash  ^=  ((hash  <<   5 )  +  ( * str ++ )  +  (hash  >>   2 ));
	} 
	
	return  (hash  &   0x7FFFFFFF );
}
const char* CTranslator::GetLangCaption()
{
	if(m_pHashHead)
		return m_pHashHead->szLangCaption;
	else
		return NULL;
}

bool CTranslator::GetTransStatus()
{
	return m_bIsTransOk;
}

void  CTranslator::UnLoad()
{
	m_bIsTransOk = FALSE;
    m_bFinishLoadTrans=false;
}

/****************************************************************************************
 * 功能描述: 装载语言文件， 完成CTranslator的初始化功能，
 *			初始化表头指针m_pHashNode， 译文指针m_LangString，关键字个数m_nKeyCount， hash大小m_nHashSize
 * 参数说明: 
 *			- char* LanFileBuf 文件内容
 * 返回代码: 0 装载成功
 * 其它: 
 *****************************************************************************************/
LONG CTranslator::Load(const BYTE* LanFileBuf, DWORD dwLength)
{
    (void)dwLength;
	const  BYTE *pBuf = NULL;
	pBuf = LanFileBuf;
	m_bIsTransOk = FALSE;

	if(pBuf)
	{
		m_pCommonFileHead = (TCommonFileHeadTrans*)pBuf;
		m_pHashHead = (THashFileHead*)(m_pCommonFileHead+1);
//@		if(CheckCommonFileHead() == 0)
//@		{
//@			if (CheckFile() == 0)
//@				m_bIsTransOk = TRUE;
//@		}


		if(g_CheckFile(pBuf) == 0)
		{
			m_bIsTransOk = TRUE;
		}
	}

	if(m_bIsTransOk)
	{
		m_nHashSize = m_pHashHead->nHashCount;
		m_nKeyCount = m_pHashHead->nKeyCount;
		m_pHashNode = (THmiHashNode*)(m_pHashHead+1);
		m_LangString =  (char*)(m_pHashNode+m_nHashSize);  //译文字符串基地址
	}
	else
	{
		m_nHashSize = 0;
		m_nKeyCount = 0;
		m_bIsTransOk = FALSE;
		m_pHashNode = NULL;
		m_LangString =  NULL;  //译文字符串基地址
		return 1;
	}

    m_bFinishLoadTrans=true;
	return 0;
}

LONG CTranslator::LoadFile(const BYTE* LanName)
{
     (void)LanName;
//@#ifndef __PL_WIN_SIMULATION__
//@	
//@	STATUS rc = DAE_GetFileLength(LanName, &dwFileLen);
//@	if((rc == DB_ERR_OK) && (dwFileLen > 0))
//@	{
//@		pBuf = new BYTE[dwFileLen];
//@		rc = DAE_ReadFile(LanName, pBuf,dwFileLen);
//@		if(rc != DB_ERR_OK)
//@		{
//@			LogError("DAE_ReadFile",FILE_LINE,"The Lanstr Date File fileName=%%s Read Err!",LanName);
//@			delete []pBuf;
//@			return -1;
//@		}
//@	}
//@	else
//@		pBuf  = NULL;
//@	
//@#else  //在windows模拟运行
//@	dwFileLen = g_Hashfile.GetLength();
//@	if (dwFileLen!=0)
//@	{
//@		pBuf = new BYTE[dwFileLen];
//@		g_Hashfile.Read(pBuf, dwFileLen);
//@	}
//@	else
//@		return -1;
//@	
//@#endif
	return 0;
}
