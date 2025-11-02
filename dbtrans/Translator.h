/*************************************************************************
* 
*   版权所有(C) 天津凯发电气股份有限公司(KeyVia).
* 
*************************************************************************/

/*************************************************************************
* 
*   文件名称：
*			Translator.h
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
*			char* GetTrString(char* pContext, char* str, char* comment) 	得到上下文为pContext的字符串str的翻译字符串		
*
*	修改历史
* 
*		修改人		修改日期		修改内容
* 
*		kangqian	2009-11-18		初始创建
* 
*************************************************************************/


#ifndef __Translator_H
#define __Translator_H
#include "global/global.h"
#define  MAX_LANGNUM  16 //同时加载的最大翻译文件数
#define  TRANS_TITLE_SIZE 14 
typedef struct  THashFileHead
{
    WORD nKeyCount; //关键字个数
    WORD nHashCount; //hash数组大小
    WORD nType; //使用的hash算法
    char szLangCaption[TRANS_TITLE_SIZE]; //译文标题 2010-8-31，该为14字节，使结构按4字节对齐
}THashFileHead;

typedef struct THmiHashNode
{
    DWORD nKeyValue; //hash关键字
    WORD nAddress; //目标字符串地址
    WORD nSrcAddress; //源字符串地址，如果关键字重复就需要保存源字符串
}TmiHashNode;
struct TSysTimeTrans{
    WORD        Year;                   /*年*/
    BYTE        Month;                  /*月*/
    BYTE        Day;                    /*日*/
    BYTE        Hour;                   /*时*/
    BYTE        Minute;                 /*分*/
    BYTE        Second;                 /*秒*/
    BYTE 		Week;					/*星期*/
    WORD		MSecond;				/*毫秒*/
    BYTE        wsr[2];
};

typedef struct _TCommonFileHeadTrans
{
    DWORD dwSize; //文件总长度
    DWORD wVersion; //所用数据库版本号
//	WORD wFlag; //预留
    BYTE bLittleFlag;
    BYTE Rsv;
    //    WORD wBigFlag;
    WORD wSzie;
//    DWORD dwMagic; //预留
    TSysTimeTrans sysTime; //生成时间
    DWORD dwCheck; //校验码
}TCommonFileHeadTrans;
class CTranslator
{
    TCommonFileHeadTrans *m_pCommonFileHead; //通用文件头

    THashFileHead *m_pHashHead; //指向hash表头

    THmiHashNode *m_pHashNode; //指向hash表首节点
    char* m_LangString; //指向译文字符串部分的开始， 译文字符串基地址

    WORD* m_pFileCheck; //指向校验码

    int m_nKeyCount; //关键字个数
    int m_nHashSize; //hash表大小
    DWORD  JSHash(const  char   * str); //计算字符串str的哈希值
    int GetHashTablePos(DWORD dwKey, const char* strSrc,const char* strcmpStr); //得到哈希值为dwKey的位置
    int m_nCurLangIndex; //当前使用的语言序号

    char m_szLanCaption[16];
    BYTE* m_pBufHead; //缓冲区头指针
        bool m_bIsTransOk; //翻译文件是否正常
    WORD CalCheckSum(BYTE *pBuf,DWORD nLen);
    LONG CheckCommonFileHead();
    LONG CheckFile();

public:
    void  UnLoad();
    const char* GetTrString(const char* str);
    const char* GetTrString(const char* pContext, const char* str, const char* comment,int& nResult);
    LONG Load(const BYTE* pFileBuf, DWORD dwLenength);
    LONG LoadFile(const BYTE* LanName);
    void  SetCurLang(int nLangIndex);
    const char* GetLangCaption();
        bool GetTransStatus();
        bool m_bFinishLoadTrans;

    CTranslator();
    ~CTranslator();
};
/**********************/

#endif /* __Translator_H */
