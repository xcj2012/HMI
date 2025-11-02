/*************************************************************************
* 
*   版权所有(C) 天津凯发电气股份有限公司(KeyVia).
* 
*************************************************************************/

/*************************************************************************
* 
*   文件名称：
*			DBTrans.cpp
* 
*   软件模块：
*
* 
*	描述
* 
* 
* 
*   函数
*
*
*	修改历史
* 
*		修改人		修改日期		修改内容
* 
*		kangqian	2011-7-19		初始创建
* 
*************************************************************************/
#include "dbtrans.h"
#include "kTrans.h"


CDBTranslator::CDBTranslator()
{
	m_bIsDBTransOk = FALSE;
	m_pSetting = NULL;
	m_pSysSetting = NULL;
	m_pReport= NULL;
	m_pCFG = NULL;
	m_pSoftSwitch = NULL;
	m_pTxtList = NULL;
	m_pTC = NULL;
    m_bFinishLoadTrans=false;

}

long CDBTranslator::UnLoad(const BYTE* pFilebuf, DWORD dwLen)
{
    m_bIsDBTransOk = FALSE;
    m_bFinishLoadTrans=false;
	memset((void  *)pFilebuf, 0, dwLen);
	return 0;
}
const char* CDBTranslator::GetLangCaption()
{
    if(m_pFileHead.dwSize!=0)
        return (char*)&m_pFileHead.sysTime;
    else
        return NULL;
}
/****************************************************************************************
* 功能描述: 装载数据库翻译文件，使用该函数之前需要把数据库翻译读取到pFilebuf
* 参数说明: 
*			- const BYTE* pFilebuf[in] 指向翻译文件内容缓存区
*			- DWORD dwLen[in] 翻译文件的大小
* 返回代码: 
* 其它: 
*****************************************************************************************/
long CDBTranslator::Load(const BYTE* pFilebuf, DWORD dwLen)
{
    (void)dwLen;
	m_bIsDBTransOk = FALSE;
	TransFileType= 0;
    int ret =g_CheckFile(pFilebuf) ;
    if(ret==5)
	{
		m_bIsDBTransOk = TRUE;
        TransFileType =  DB_L_DBHS;
    } else if(ret ==6)
	{
		m_bIsDBTransOk = TRUE;
        TransFileType = DB_B_DBHS;
	}
	if(m_bIsDBTransOk)
	{

		if(TransFileType == DB_L_DBHS)
		{

            memset((char*)&m_pFileHead,0,sizeof(CommonFileHeadTrans));
            memcpy((char*)&m_pFileHead,pFilebuf,sizeof(CommonFileHeadTrans));
            //int s = sizeof(CommonFileHeadTrans);
			m_pDBHead = (TDBTransHead*)(pFilebuf + sizeof(CommonFileHeadTrans));


            memcpy(sDeviceType,pFilebuf+12,10);


			//需要检查定值等的个数是否相同， 相同的才是正确的
			//初始化各个字符串的指针
			m_pSetting = pFilebuf + sizeof(CommonFileHeadTrans) + sizeof(TDBTransHead);
			m_pSysSetting = m_pSetting + HMI_DBSTRING_SIZE*m_pDBHead->wSETCount;
			m_pReport = m_pSysSetting + HMI_DBSTRING_SIZE*m_pDBHead->wSysSETCount;
			m_pCFG = m_pReport + HMI_DBSTRING_SIZE*m_pDBHead->wRepCount;
			m_pSoftSwitch = m_pCFG + HMI_DBSTRING_SIZE*m_pDBHead->wCFGCount;
			m_pTxtList = m_pSoftSwitch + HMI_DBSTRING_SIZE*m_pDBHead->wSWCount;
			m_pTC = m_pTxtList + HMI_DBSTRING_SIZE*m_pDBHead->wTxtCount;

			m_pRelayword = m_pTC + HMI_DBSTRING_SIZE*m_pDBHead->wTCCount; //继电器名称
			m_pRelayFunType = m_pRelayword + HMI_DBSTRING_SIZE*m_pDBHead->wRelayWordCount; //继电器类型
			m_pRelaywordType = m_pRelayFunType + HMI_DBSTRING_SIZE*m_pDBHead->wRelayFuncTypeCount;

			//rm 2011-11-8 14:15:32
			m_pRM = m_pRelaywordType + HMI_DBSTRING_SIZE*m_pDBHead->wRelayTypeCount;

			//2012-2-29 13:43:38 遥测遥信电度遥控
			m_pAI = m_pRM + HMI_DBSTRING_SIZE*m_pDBHead->wRMCount;
			m_pBI = m_pAI + HMI_DBSTRING_SIZE*m_pDBHead->wAICount;
			m_pCI = m_pBI + HMI_DBSTRING_SIZE*m_pDBHead->wBICount;
			m_pBO = m_pCI + HMI_DBSTRING_SIZE*m_pDBHead->wCICount;
            m_bFinishLoadTrans=true;

          return 0;
		}
		if(TransFileType == DB_B_DBHS)
		{
            KeyviaDebug() << "DB_B_DBHS";
            memset((char*)&m_pFileHead,0,sizeof(CommonFileHeadTrans));
            memcpy((char*)&m_pFileHead,pFilebuf,sizeof(CommonFileHeadTrans));
//            m_pFileHead.dwSize=CONVERTDWORD( m_pFileHead.dwSize);
//            m_pFileHead.wVersion=CONVERTWORD( m_pFileHead.wVersion);
//            m_pFileHead.wSzie=CONVERTWORD( m_pFileHead.wSzie);
//            m_pFileHead.dwCheck=CONVERTDWORD( m_pFileHead.dwCheck);
//			int s = sizeof(CommonFileHeadTrans);
			m_pDBHead = (TDBTransHead*)(pFilebuf + sizeof(CommonFileHeadTrans));
			char * str;
			str = (char *)m_pDBHead;
			MakeTransHead(str);
			//memcmp(&pDBHead,MakeTransHead(str),sizeof(TDBTransHead));

			//需要检查定值等的个数是否相同， 相同的才是正确的

			//初始化各个字符串的指针
			m_pSetting = pFilebuf + sizeof(CommonFileHeadTrans) + sizeof(TDBTransHead);
			m_pSysSetting = m_pSetting + HMI_DBSTRING_SIZE*pDBHead_m.wSETCount;
			m_pReport = m_pSysSetting + HMI_DBSTRING_SIZE*pDBHead_m.wSysSETCount;
			m_pCFG = m_pReport + HMI_DBSTRING_SIZE*pDBHead_m.wRepCount;
			m_pSoftSwitch = m_pCFG + HMI_DBSTRING_SIZE*pDBHead_m.wCFGCount;
			m_pTxtList = m_pSoftSwitch + HMI_DBSTRING_SIZE*pDBHead_m.wSWCount;
			m_pTC = m_pTxtList + HMI_DBSTRING_SIZE*pDBHead_m.wTxtCount;

			m_pRelayword = m_pTC + HMI_DBSTRING_SIZE*pDBHead_m.wTCCount; //继电器名称
			m_pRelayFunType = m_pRelayword + HMI_DBSTRING_SIZE*pDBHead_m.wRelayWordCount; //继电器类型
			m_pRelaywordType = m_pRelayFunType + HMI_DBSTRING_SIZE*pDBHead_m.wRelayFuncTypeCount;

			//rm 2011-11-8 14:15:32
			m_pRM = m_pRelaywordType + HMI_DBSTRING_SIZE*pDBHead_m.wRelayTypeCount;

            KeyviaDebug() << "pDBHead_m.wRelayTypeCount" << QString::number(pDBHead_m.wRelayTypeCount ,16);
            KeyviaDebug() << "m_pRM" << QString::number((int)m_pRM ,16);
			//2012-2-29 13:43:38 遥测遥信电度遥控
			m_pAI = m_pRM + HMI_DBSTRING_SIZE*pDBHead_m.wRMCount;
			m_pBI = m_pAI + HMI_DBSTRING_SIZE*pDBHead_m.wAICount;
			m_pCI = m_pBI + HMI_DBSTRING_SIZE*pDBHead_m.wBICount;
			m_pBO = m_pCI + HMI_DBSTRING_SIZE*pDBHead_m.wCICount;

            m_bFinishLoadTrans=true;

			return 0;

		}

	}
	return 1;
}
void  CDBTranslator::MakeTransHead(const char* str1)
{

	char* str = (char*)str1;
	pDBHead_m.wSETCount = MAKEWORD(str[1],str[0]);
	pDBHead_m.wSysSETCount =MAKEWORD(str[3],str[2]);
	pDBHead_m.wRepCount =MAKEWORD(str[5],str[4]);
	pDBHead_m.wCFGCount =MAKEWORD(str[7],str[6]);
	pDBHead_m.wSWCount =MAKEWORD(str[9],str[8]);
	pDBHead_m.wRelayWordCount =MAKEWORD(str[11],str[10]);
	pDBHead_m.wRelayFuncTypeCount =MAKEWORD(str[13],str[12]);
	pDBHead_m.wRelayTypeCount =MAKEWORD(str[15],str[14]);
	pDBHead_m.wTxtCount =MAKEWORD(str[17],str[16]);
	pDBHead_m.wTCCount =MAKEWORD(str[19],str[20]);
	pDBHead_m.wRMCount =MAKEWORD(str[21],str[20]);
	pDBHead_m.wAICount =MAKEWORD(str[23],str[22]);
	pDBHead_m.wBICount =MAKEWORD(str[25],str[24]);
	pDBHead_m.wCICount =MAKEWORD(str[27],str[26]);
	pDBHead_m.wBOCount =MAKEWORD(str[29],str[28]);
	memset(pDBHead_m.wRsv,0,sizeof(DWORD)*17);
    memcpy(pDBHead_m.wRsv,str+30,sizeof(DWORD)*17);

	return ;
}
/****************************************************************************************
* 功能描述: 读取定值名称的译文
* 参数说明: 
*			- WORD wIndex 定值序号
* 返回代码: 返回定值名称译文字符串指针
* 其它: 
*****************************************************************************************/
const char* CDBTranslator::GetSetTr(WORD wIndex)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
		return NULL;



    if(wIndex<GetSetCount())
	{
		return (char*)(m_pSetting+HMI_DBSTRING_SIZE*wIndex);
	}

	return NULL;

}
/****************************************************************************************
* 功能描述: 读辅助定值名称译文
* 参数说明: 
*			- WORD wIndex 辅助定值序号
* 返回代码: 
* 其它: 
*****************************************************************************************/
const char* CDBTranslator::GetSysSetTr(WORD wIndex)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetSysSetCount())
        return (char*)(m_pSysSetting+HMI_DBSTRING_SIZE*wIndex);

    return NULL;

}
/****************************************************************************************
* 功能描述: 通过inf号读取报告名称译文
* 参数说明: 
*			- WORD wInf 报告的inf号
* 返回代码: 
* 其它: 
*****************************************************************************************/
const char* CDBTranslator::GetReTr(WORD wInf)
{
	if((!m_bIsDBTransOk)||(m_pDBHead == NULL))
		return NULL;
	bool bFound = FALSE;
	int i;
	WORD wd;
	WORD wd_B;
	char* str =NULL;
	if (TransFileType == DB_L_DBHS)
	{
		for(i=0; i<m_pDBHead->wRepCount; i++)
		{
			wd = *((WORD*)(m_pReport+ HMI_DBSTRING_SIZE*i + (HMI_DBSTRING_SIZE-2)));
			if(wd == wInf)
			{
				bFound = TRUE;
				break;
			}
		}
		if(bFound)
			return (char*)(m_pReport+HMI_DBSTRING_SIZE*i);
		else
			return NULL;
	}else if (TransFileType ==DB_B_DBHS)
	{
		for(i=0; i<m_pDBHead->wRepCount; i++)
		{
			wd = *((WORD*)(m_pReport+ HMI_DBSTRING_SIZE*i + (HMI_DBSTRING_SIZE-2)));
			str = (char*)&wd;
			wd_B =MAKEWORD(str[1],str[0]);
			if(wd_B == wInf)
			{
				bFound = TRUE;
				break;
			}
		}
		if(bFound)
			return (char*)(m_pReport+HMI_DBSTRING_SIZE*i);
		else
			return NULL;
	}

    return NULL;

}
/****************************************************************************************
* 功能描述: 读取传动名称翻译
* 参数说明: 
*			- WORD wIndex 传动序号
* 返回代码: 
* 其它: 
*****************************************************************************************/
const char* CDBTranslator::GetTCTr(WORD wIndex)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetTCCount())
        return (char*)(m_pTC+HMI_DBSTRING_SIZE*wIndex);

    return NULL;
}
/****************************************************************************************
* 功能描述: 读取软压板名称译文
* 参数说明: 
*			- WORD wIndex 软压板序号
* 返回代码: 
* 其它: 
*****************************************************************************************/
const char* CDBTranslator::GetSWTr(WORD wIndex)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetSWCount())
        return (char*)(m_pSoftSwitch+HMI_DBSTRING_SIZE*wIndex);

    return NULL;
}
/****************************************************************************************
* 功能描述: 读取配置名称译文
* 参数说明: 
*			- WORD wIndex 配置序号
* 返回代码: 
* 其它: 
*****************************************************************************************/
const char* CDBTranslator::GetCFGTr(WORD wIndex)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetCFGCount())
        return (char*)(m_pCFG+HMI_DBSTRING_SIZE*wIndex);


    return NULL;
}

/****************************************************************************************
* 功能描述: 读取（定值和辅助定值）字符串列表的内容
* 参数说明: 
*			- WORD[in] wStart 在字符列表中的起始序号
*			- WORD[in] wCount  字符串个数
*			- char*[out] pNameList 保存返回的字符串列表
* 返回代码:  成功返回TRUE，否则返回FALSE
* 其它: 
*****************************************************************************************/
bool CDBTranslator::GetTxtList(WORD wStart, WORD wCount, char* pNameList)
{
	if((wStart+wCount) > m_pDBHead->wTxtCount)
		return FALSE;
	memcpy((void*)pNameList,m_pTxtList+wStart*HMI_DBSTRING_SIZE,wCount*HMI_DBSTRING_SIZE);
	return TRUE;
}

//2011-9-19 14:46:36 为逻辑方程用而增加的继电器的翻译信息
const char* CDBTranslator::GetReTrByOrder(WORD wIndex) //通过顺序号返回报告
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetReCount())
        return (char*)(m_pReport+HMI_DBSTRING_SIZE*wIndex);

    return NULL;

}
const char* CDBTranslator::GetRelaywordTr(WORD wRelayWordID) //继电器
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wRelayWordID<m_pDBHead->wRelayWordCount)
        return (char*)(m_pRelayword+HMI_DBSTRING_SIZE*wRelayWordID);

    return NULL;

}
const char* CDBTranslator::GetRWFuncTypeTrByorder(WORD wIndex) 
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<m_pDBHead->wRelayFuncTypeCount)
        return (char*)(m_pRelayFunType+HMI_DBSTRING_SIZE*wIndex);

    return NULL;
}

//参数是函数类型
const char* CDBTranslator::GetRWFuncTypeTr(WORD wFunTypeID) //函数
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
		return NULL;
	if((!m_bIsDBTransOk)||(m_pDBHead == NULL))
		return NULL;
	bool bFound = FALSE;
	int i;
	WORD wd;
    //WORD wd_B;
    //char* str =NULL;
	if (TransFileType == DB_L_DBHS)
	{	
		for(i=0; i<m_pDBHead->wRelayFuncTypeCount; i++)
	{
		wd = *((WORD*)(m_pRelayFunType+ HMI_DBSTRING_SIZE*i + (HMI_DBSTRING_SIZE-2)));
		if(wd == wFunTypeID)
		{
			bFound = TRUE;
			break;
		}
	}
	if(bFound)
		return (char*)(m_pRelayFunType+HMI_DBSTRING_SIZE*i);
	else
		return NULL;
	} else if (TransFileType == DB_B_DBHS)
	{
		for(i=0; i<m_pDBHead->wRelayFuncTypeCount; i++)
		{
			wd = *((WORD*)(m_pRelayFunType+ HMI_DBSTRING_SIZE*i + (HMI_DBSTRING_SIZE-2)));
            //str = (char*)&wd;
            //wd_B =MAKEWORD(str[1],str[0]);
			if(wd == wFunTypeID)
			{
				bFound = TRUE;
				break;
			}
		}
		if(bFound)
			return (char*)(m_pRelayFunType+HMI_DBSTRING_SIZE*i);
		else
			return NULL;

	}
    return NULL;

}

//参数是类型ID,不是顺序号
const char* CDBTranslator::GetRWTypeTr(WORD wTypeId)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
		return NULL;
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
		return NULL;
	if((!m_bIsDBTransOk)||(m_pDBHead == NULL))
		return NULL;
	bool bFound = FALSE;
	int i;
	WORD wd;
//  WORD wd_B;
//	char* str =NULL;
	if (TransFileType == DB_L_DBHS)
	{
		for(i=0; i<m_pDBHead->wRelayTypeCount; i++)
		{
			wd = *((WORD*)(m_pRelaywordType+ HMI_DBSTRING_SIZE*i + (HMI_DBSTRING_SIZE-2)));
			if(wd == wTypeId)
			{
				bFound = TRUE;
				break;
			}
		}
		if(bFound)
			return (char*)(m_pRelaywordType+HMI_DBSTRING_SIZE*i);
		else
			return NULL;
	}else if (TransFileType == DB_B_DBHS)
	{
		for(i=0; i<m_pDBHead->wRelayTypeCount; i++)
		{
			wd = *((WORD*)(m_pRelaywordType+ HMI_DBSTRING_SIZE*i + (HMI_DBSTRING_SIZE-2)));
//			str = (char*)&wd;
//          wd_B =MAKEWORD(str[1],str[0]);
			if(wd  == wTypeId)
			{
				bFound = TRUE;
				break;
			}
		}
		if(bFound)
			return (char*)(m_pRelaywordType+HMI_DBSTRING_SIZE*i);
		else
			return NULL;
	}

    return NULL;

}
const char* CDBTranslator::GetRMTr(WORD wIndex)
{

    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetRMCount())

        return (char*)(m_pRM+HMI_DBSTRING_SIZE*wIndex);

    return NULL;
}

//2012-2-29 13:40:22

const char* CDBTranslator::GetAITr(WORD wIndex)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetAICount())
        return (char*)(m_pAI+HMI_DBSTRING_SIZE*wIndex);

    return NULL;

}

const char* CDBTranslator::GetBITr(WORD wIndex)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetBICount())
        return (char*)(m_pBI+HMI_DBSTRING_SIZE*wIndex);

    return NULL;
}
const char* CDBTranslator::GetCItr(WORD wIndex)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetCICount())
        return (char*)(m_pCI+HMI_DBSTRING_SIZE*wIndex);

    return NULL;

}
const char* CDBTranslator::GetBOTr(WORD wIndex)
{
    if((!m_bIsDBTransOk)||(!m_bFinishLoadTrans))
        return NULL;

    if(wIndex<GetBOCount())
        return (char*)(m_pBO+HMI_DBSTRING_SIZE*wIndex);

    return NULL;
}

WORD CDBTranslator::GetSetCount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wSETCount;
	else
		return 0;
}

WORD CDBTranslator::GetSysSetCount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wSysSETCount;
	else
		return 0;
}

WORD CDBTranslator::GetReCount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wRepCount;
	else 
		return 0;
}

WORD CDBTranslator::GetTCCount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wTCCount;
	else
		return 0;
}

WORD CDBTranslator::GetSWCount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wSWCount;
	else
		return 0;
}

WORD CDBTranslator::GetCFGCount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wCFGCount;
	else
		return 0;
}

WORD CDBTranslator::GetRMCount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wRMCount;
	else
		return 0;
}

WORD CDBTranslator::GetAICount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wAICount;
	else
		return 0;
}

WORD CDBTranslator::GetBICount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wBICount;
	else
		return 0;
}

WORD CDBTranslator::GetCICount()
{

    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wCICount;
	else
		return 0;
}

WORD CDBTranslator::GetBOCount()
{
    if((!m_bFinishLoadTrans))
        return 0;

	if(m_pDBHead)
		return m_pDBHead->wBOCount;
	else
		return 0;
}

DWORD CDBTranslator::GetwVersion()
{
    if((!m_bFinishLoadTrans))
        return 0;

    return m_pFileHead.wVersion;
}

char* CDBTranslator::GetsDeviceType()
{
    return sDeviceType;
}
