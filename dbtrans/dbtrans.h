/*************************************************************************
* 
*   版权所有(C) 天津凯发电气股份有限公司(KeyVia).
* 
*************************************************************************/

/*************************************************************************
* 
*   文件名称：
*			DBTrans.h
* 
*   软件模块：多语言支持
*
* 
*	描述 数据库字符串翻译
* 
* 
* 
*   函数  
*	long Load(const BYTE* pFilebuf, DWORD dwLen) 加载数据库翻译
*	long UnLoad() 卸载数据库字符串翻译，选中中文的时候序号调用该函数
*	const char* GetSetTr(WORD wIndex); 读取定值译文
*	const char* GetSysSetTr(WORD wIndex); 读取辅助定值译文
*	const char* GetReTr(WORD wInf); //通过inf号读取报告名称译文
*	const char* GetTCTr(WORD wIndex); 读取传动译文
*	const char* GetSWTr(WORD wIndex); 读取软压板译文
*	const char* GetCFGTr(WORD wIndex); 读取配置子译文
*	const char* GetRMtr(WORD wIndex); 读保护测量值全称译文
*	读取字符串列表
*	BOOL GetTxtList(WORD wStart, WORD wCount, char* pNameList);
  
*	const char* GetAITr(WORD wIndex);//遥测
*	const char* GetBITr(WORD wIndex); //遥信
*	const char* GetCItr(WORD wIndex); //电度
*	const char* GetBOTr(WORD wIndex); //遥控

*
*	修改历史
* 
*		修改人		修改日期		修改内容
* 
*		kangqian	2011-7-19		初始创建
*		kangqian	2012-2-29		增加遥信电度遥控等，预留字节增多些，总记比原来多20个字节
*************************************************************************/

#ifndef __DBTrans_H
#define __DBTrans_H

#include "global/windowdefault.h"


//20181030 zjm
//#define  HMI_DBSTRING_SIZE 32
#define  HMI_DBSTRING_SIZE 128
#define  DB_B_DBHS    1
#define  DB_L_DBHS    2
//2012-2-27 14:12:14 空间不够用增加20个字节给数据库翻译头
#pragma pack (2)
typedef struct TDBTransHead
{
	WORD wSETCount; //定值
	WORD wSysSETCount; //辅助定值
	WORD wRepCount; //报告
	WORD wCFGCount; //配置
	WORD wSWCount; //压板
	
	WORD wRelayWordCount;
	WORD wRelayFuncTypeCount;
	WORD wRelayTypeCount; //继电器类型个数
	WORD wTxtCount; //名称文本列表
	WORD wTCCount; //传动
	WORD wRMCount; //保护测量值的

	WORD wAICount; //遥测
	WORD wBICount; //遥信
	WORD wCICount; //电度
	WORD wBOCount; //遥控

	WORD wRsv[17]; //2011-9-19 9:22:45 预留以后可以增加其他的翻译项

}TDBTransHead;
struct SysTimeTrans{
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

typedef struct _CommonFileHeadTrans
{
	DWORD dwSize; //文件总长度
    DWORD wVersion; //所用数据库版本号
//	WORD wFlag; //预留
//	DWORD dwMagic; //预留
    BYTE bBigFlag;
    BYTE Rsv;
    //    WORD wBigFlag;
    WORD wSzie;
	SysTimeTrans sysTime; //生成时间
	DWORD dwCheck; //校验码
	//	WORD wResv;
}CommonFileHeadTrans;
#pragma pack()
class CDBTranslator
{
public:
	CDBTranslator();
	long Load(const BYTE* pFilebuf, DWORD dwLen);
	long UnLoad(const BYTE* pFilebuf, DWORD dwLen);
    const char* GetLangCaption();
    bool m_bIsDBTransOk;
    bool m_bIsBigEnd;
	int TransFileType;
	const char* GetSetTr(WORD wIndex);
	WORD GetSetCount();

	const char* GetSysSetTr(WORD wIndex);
	WORD GetSysSetCount();

	const char* GetReTr(WORD wInf); //通过inf号而不是顺序号
	WORD GetReCount();

	const char* GetTCTr(WORD wIndex);
	WORD GetTCCount();

	const char* GetSWTr(WORD wIndex);
	WORD GetSWCount();

	const char* GetCFGTr(WORD wIndex);
	WORD GetCFGCount();
	//返回名称字符列表
        bool GetTxtList(WORD wStart, WORD wCount, char* pNameList);
	
	//2011-9-19 14:39:21
	const char* GetReTrByOrder(WORD wIndex); //通过顺序号返回报告
	const char* GetRelaywordTr(WORD wIndex); //继电器
	const char* GetRWFuncTypeTr(WORD wIndex); //函数
	const char* GetRWTypeTr(WORD wIndex);
	const char* GetRWFuncTypeTrByorder(WORD wIndex);
	
	//2011-11-8 14:18:47
	const char* GetRMTr(WORD wIndex);
	WORD GetRMCount();

	//2012-2-29 10:49:03
	const char* GetAITr(WORD wIndex);
	WORD GetAICount();
	const char* GetBITr(WORD wIndex); //遥信
	WORD GetBICount();
	const char* GetCItr(WORD wIndex); //电度
	WORD GetCICount();
	const char* GetBOTr(WORD wIndex); //遥控
	WORD GetBOCount();
	void  MakeTransHead(const char* str);
    DWORD GetwVersion();
    char* GetsDeviceType();
private:
	CommonFileHeadTrans  m_pFileHead;
	TDBTransHead* m_pDBHead;
	TDBTransHead pDBHead_m;
	const BYTE* m_pSetting;
	const BYTE* m_pSysSetting;
	const BYTE* m_pReport;
	const BYTE* m_pCFG;
	const BYTE* m_pSoftSwitch;
	const BYTE* m_pTxtList;
	const BYTE* m_pTC; //传动

	
	//2011-9-19 14:22:15 
	const BYTE* m_pRelayword; //继电器名称
	const BYTE* m_pRelaywordType; //继电器类型
	const BYTE* m_pRelayFunType; //逻辑方程函数	

	//2011-11-8 14:19:54
	const BYTE* m_pRM;
	
	//2012-2-27 14:18:29 
	const BYTE* m_pAI; //遥测
	const BYTE* m_pBI; //遥信
	const BYTE* m_pCI; //电度
	const BYTE* m_pBO; //遥控

    char sDeviceType[10];
    bool m_bFinishLoadTrans;

};




/**********************/

#endif /* __DBTrans_H */
