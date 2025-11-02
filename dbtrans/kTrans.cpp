/*************************************************************************
* 
*   版权所有(C) 天津凯发电气股份有限公司(KeyVia).
* 
*************************************************************************/

/*************************************************************************
* 
*   文件名称：
*			kTrans.cpp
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
*		kangqian	2010-7-1		初始创建
* 
*************************************************************************/
#include "kTrans.h"
#include "global/global.h"
#include "Translator.h"

CTranslator g_Trans;


/****************************************************************************************
 * 功能描述: 得到翻译字符串
 * 参数说明:
 *			- const char* pzSrc 源字符串
 *			- const char* pzContext 源字符串上下文
 * 返回代码:
 * 其它:
 *****************************************************************************************/
const char* Outtr(const char* pzSrc, const char* pzContext)
{
    int nResult;
    return g_Trans.GetTrString(pzContext, pzSrc, NULL, nResult);
}


/****************************************************************************************
 * 功能描述: 装载译文数据
 * 注意：在调用该函数之前需要 先调用系统的读文件函数把译文数据从翻译文件读取到pbuf中，文件长度保存到dwFileLength
 * 参数说明: pbuf和dwFileLength都是输入参数， 调用函数前要正确初始化
 *			- const char* pbuf 传入指向保存了翻译数据的指针
 *			- DWORD dwFileLength 传入译文数据的长度
 * 返回代码:
 * 其它:
 *****************************************************************************************/
LONG TR_Load(const BYTE* pbuf, DWORD dwFileLength)
{
    if((pbuf == NULL)|| dwFileLength == 0)
    {
        //错误提示
        return -1;
    }
    return g_Trans.Load(pbuf, dwFileLength);
}

bool TR_UnLoad(const BYTE* pbuf, DWORD dwFileLength)
{
    memset((void  *)pbuf, 0, dwFileLength);
    g_Trans.UnLoad();
    return TRUE;
}
/****************************************************************************************
 * 功能描述: 预览译文名称
 * 参数说明:
 *			-[in] const char* pbuf  传入译文头指针
 *			-[out] const char* pszTitle 返回的译文名称字符串,至少14个字节的空间
 * 返回代码: 0 成功 其他失败
 * 其它: 要得到某个译文文件的名称，首先从译文文件读取MULTILANG_PREVIEW_SIZE大小的数据
 *		到pbuf， 之后调用TR_PerviewLangTitle， 返回的译文名称保存在pszTitle中
 *****************************************************************************************/
LONG TR_PerviewLangTitle(const char* pbuf,  char* pszTitle)
{
    THashFileHead* pHashHead = (THashFileHead*)(pbuf+sizeof(TCommonFileHeadTrans));
    memcpy(pszTitle, pHashHead->szLangCaption,  TRANS_TITLE_SIZE);
    return 0;
}


/****************************************************************************************
 * 功能描述: 得到当前装载的译文的标题
 * 参数说明: -[out] const char* pszTitle 返回的译文名称字符串,至少14个字节的空间
 * 返回代码: 0 成功 其他失败
 * 其它: 调用过TR_Load以后才可以调用该函数返回装载的译文的标题
 *****************************************************************************************/
LONG TR_GetCurLangTitle( char* pszTitle)
{
    memcpy(pszTitle, g_Trans.GetLangCaption(),  TRANS_TITLE_SIZE);
    return 0;
}
WORD g_CalCheckSum(const BYTE *pBuf,DWORD nLen)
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

LONG g_CheckFile(const BYTE* pFileBuf)
{
    TCommonFileHeadTrans* pCommonFileHead;
    TCommonFileHeadTrans CommonFileHead_temp,CommonFileHead;
    pCommonFileHead = (TCommonFileHeadTrans*)pFileBuf;
    //char *str;
    memset(&CommonFileHead,0,sizeof(TCommonFileHeadTrans));
    memset(&CommonFileHead_temp,0,sizeof(TCommonFileHeadTrans));
    memcpy(&CommonFileHead,pFileBuf,sizeof(TCommonFileHeadTrans));
    //CommonFileHead.bLittleFlag=0;
    //if(CommonFileHead.bLittleFlag==0)
    if(CommonFileHead.bLittleFlag==0)
    {
//        CommonFileHead.dwSize=CONVERTDWORD( CommonFileHead.dwSize);
//        CommonFileHead.wVersion=CONVERTWORD( CommonFileHead.wVersion);
//        CommonFileHead.wSzie=CONVERTWORD( CommonFileHead.wSzie);
//        CommonFileHead.dwCheck=CONVERTDWORD( CommonFileHead.dwCheck);
    }

    if(pCommonFileHead == NULL)
        return 1;
    if(pCommonFileHead->dwSize == 0)
        return 1;

    //1.检查文件头校验码是否正确
    //计算文件头校验码是否正确
    WORD wCheck = g_CalCheckSum((unsigned char *)pCommonFileHead, sizeof(TCommonFileHeadTrans)-4);
    DWORD dwCheck = wordToDword(wCheck, 0);
   //KeyviaDebug() << "g_CheckFile  2";
    if(CommonFileHead.bLittleFlag==0)
    {
        //pCommonFileHead->dwCheck=CONVERTDWORD(pCommonFileHead->dwCheck);
        //pCommonFileHead->dwSize=CONVERTDWORD(pCommonFileHead->dwSize);
    }
    //KeyviaDebug() << "g_CheckFile  3";
    //KeyviaDebug() << "CommonFileHead.dwCheck" << QString::number(CommonFileHead.dwCheck,16) ;
    //KeyviaDebug() << "dwCheck" << QString::number(dwCheck,16);
    if(CommonFileHead.dwCheck!=dwCheck)
        return 2;
    if (dwCheck == CommonFileHead.dwCheck)
    {
        //2.检查文件校验码
        //计算文件校验码
        //KeyviaDebug() << "pCommonFileHead->dwSize" << QString::number(pCommonFileHead->dwSize,16);
        wCheck = g_CalCheckSum((unsigned char*)(pCommonFileHead+1),
                               pCommonFileHead->dwSize - 2-sizeof(TCommonFileHeadTrans));

        //KeyviaDebug() << "g_CheckFile  4";
        //@	//2011-3-10 9:32:14 pFileCheck 可能不按word对齐的,所以不直接用word*而是用字节拼合
        char* pFileCheck = ((char*)pCommonFileHead+pCommonFileHead->dwSize -2);
        WORD wFileCheck =  MAKEWORD(pFileCheck[0], pFileCheck[1]);
        if(pCommonFileHead->bLittleFlag!=0)
        {
            //wFileCheck=CONVERTWORD(wFileCheck);
        }
        //wFileCheck=CONVERTWORD(wFileCheck);
        //KeyviaDebug() << "pCommonFileHead->dwSize" << QString::number(pCommonFileHead->dwSize,16) ;
        //KeyviaDebug() << "wFileCheck" << QString::number(wFileCheck,16) ;
        //KeyviaDebug() << "wCheck" << QString::number(wCheck,16) ;
        if(wCheck != wFileCheck)
            return 3;
        if(pCommonFileHead->bLittleFlag==0)
            return 6;
        else
            return 5;
    }
    //    else if (pCommonFileHead->dwCheck==dwCheck)
    //    {
    //        //1.检查文件头校验码是否正确
    //        //计算文件头校验码是否正确
    //        WORD wCheck = g_CalCheckSum((unsigned char *)pCommonFileHead, sizeof(TCommonFileHeadTrans)-4);
    //        DWORD dwCheck = wordToDword(wCheck, 0);

    //        if(dwCheck != pCommonFileHead->dwCheck)
    //            return 2;

    //        //2.检查文件校验码
    //        //计算文件校验码
    //        wCheck = g_CalCheckSum((unsigned char*)(pCommonFileHead+1),
    //                               pCommonFileHead->dwSize - 2-sizeof(TCommonFileHeadTrans));

    //        //@	//2011-3-10 9:32:14 pFileCheck 可能不按word对齐的,所以不直接用word*而是用字节拼合
    //        char* pFileCheck = ((char*)pCommonFileHead+pCommonFileHead->dwSize -2);
    //        WORD wFileCheck =  MAKEWORD(pFileCheck[0], pFileCheck[1]);

    //        if(wCheck != wFileCheck)
    //            return 3;
    //        return 6;
    //    }
    return 0;
}
