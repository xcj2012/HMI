#ifndef MODULEOBJECT_H
#define MODULEOBJECT_H
#define BNEED TRUE

#include "global.h"
#include <QVector>

class  CModuleObj
{
public:
    CModuleObj(void);
public:
    ~CModuleObj(void);
    //   T130_Dist_Disp* pDistD;

    TFileHead		m_ParaConfFileHead;		//参数文件文件头
    TFileHead		m_RelaydispFileHead;		//保护描述文件头
    TFileHead		m_ParaDispFileHead;		//参数描述文件头
    TFileHead		m_NameConfFileHead;		//参数描述文件头
    TFileHead     m_RelayDataFileHead;
    TParaConfigTable	m_ParaConfigTable;		//常规参数配置表
    T130_RelayDispTable	m_T130_RelayDispTable;		//KF65系列保护文件配置表
    T650_RelayDispTable	m_T650_RelayDispTable;		//KF13系列保护文件配置表
    Pub_RelayDispTable m_Pub_RelayDispTable;
    TParaDispTable		m_TParaDispTable;		//参数描述配置表
    TNameConfigTable		m_TNameConfTable;		//Name描述配置表
    TBasicConfig		m_TBasicConfig;			//基本通讯参数
    //常规参数
    QList<TDIPara>                  DIList;			//数字量直接采样点参数链表
    QList<TDAIPara>                 DAIList;		//模拟量直接采样
    QList<TAIPara>                  AIList;			//遥测参数链表
    QList<T130_BIPara>              KF130_BIList;		//遥信参数链表
    QList<T650_BIPara>              KF650_BIList;		//遥信参数链表
    QList<Pub_BIPara>                 Pub_BIList;		//遥信参数链表
    QList<T130_DBIPara>              KF130_DBIList;		//遥信参数链表
    QList<T650_DBIPara>              KF650_DBIList;		//遥信参数链表
    QList<Pub_DBIPara>              Pub_DBIList;		//遥信参数链表
    QList<T130_CIPara>              KF130_CIList;		//电度参数链表
    QList<T650_CIPara>              KF650_CIList;		//电度参数链表
    QList<Pub_CIPara>                   Pub_CIList;		//电度参数链表
    QList<T130_BOPara>              KF130_BOList;		//遥控参数链表
    QList<T650_BOPara>              KF650_BOList;		//遥控参数链表
    QList<Pub_BOPara>               Pub_BOList;		//遥控参数链表
    QList<T130_AOPara>              KF130_AOList;		//遥调参数链表
    QList<T650_AOPara>              KF650_AOList;		//遥调参数链表
    QList<Pub_AOPara>                Pub_AOList;		//遥调参数链表
    QList<TSerialPara>              serialList;		//串口参数链表
    QList<TCanBusPara>              CanBusList;		//Can网链表
    QList<TEthPortPara>             EthPortList;		//以太网链表

    //保护描述
    QList<TChannelSrc_Disp>         inChannelSrcList;		//通道源
    QList<TChannel_Disp>		inChannelList;			//通道
    QList<TOutputCH_Disp>		outChannelList;
    QList<T130_SW_Disp>             KF130_SWList;
    QList<T650_SW_Disp>             KF650_SWList;
    QList<Pub_SW_Disp>            Pub_SWList;
    QList<T130_CFG_Disp>		KF130_configWordList;		//配置字
    QList<T650_CFG_Disp>		KF650_configWordList;		//配置字
    QList<Pub_CFG_Disp>		Pub_ConfigWordList;		//配置字
    QList<T130_SET_Disp>		KF130_SETList;			//定值
    QList<T650_SET_Disp>		KF650_SETList;			//定值
    QList<TDCP3L_SET_Disp>		DCP3L_SETList;			//定值
    QList<Pub_SET_Disp>		Pub_SETList;			//定值
    QList<T130_PublicSET_Disp>      KF130_publicSETList;			//公共定值
    QList<T650_PublicSET_Disp>      KF650_publicSETList;			//公共定值
    QList<Pub_PublicSET_Disp>      Pub_publicSETList;			//公共定值

    QList<TCF_Disp>                 CFList;                         //系数描述
    QList<T130_RM_Disp>             KF130_RMList;				//保护测量值描述
    QList<T650_RM_Disp>             KF650_RMList;				//保护测量值描述
    QList<Pub_RM_Disp>             Pub_RMList;				//保护测量值描述

    QList<T130_RE_Disp>             KF130_REList;				//保护动作描述
    QList<T650_RE_Disp>             KF650_REList;				//保护动作描述
    QList<Pub_RE_Disp>             Pub_REList;				//保护动作描述
    QList<TRW_Disp>                 RWList;                         //继电器字描述，结构待定
    QList<T130_Dist_Disp>		KF130_DistList;			//录波参数描述
    QList<T650_Dist_Disp>		KF650_DistList;			//录波参数描述
    QList<Pub_Dist_Disp>		Pub_DistList;			//录波参数描述

    QList<T130_AC_Disp>             KF130_ACList;				//模拟通道描述
    QList<T650_AC_Disp>             KF650_ACList;				//模拟通道描述
    QList<Pub_AC_Disp>             Pub_ACList;				//模拟通道描述

    QList<T130_DC_Disp>             KF130_DCList;				//数字通道描述
    QList<T650_DC_Disp>             KF650_DCList;				//数字通道描述
    QList<Pub_DC_Disp>             Pub_DCList;				//数字通道描述

    QList<TDataName_Disp>		DataNameList;			//名称表描述
    QList<T130_TC_Disp>             KF130_TCList;				//传动描述d
    QList<T650_TC_Disp>             KF650_TCList;				//传动描述d
    QList<Pub_TC_Disp>             Pub_TCList;				//传动描述d
    QList<TMapBitObj_Disp>		MBOList;			//镜像位描述
    QList<TFL_Disp>                 FLList;                         //测距

    //保护数据
    QVector<TCHS_Data>                 channelSrcDataList;		//辅助数据
    QVector<TMCoef_Data>		 CFDataList;			//系数
    QVector<TCHLP_Data>		 LPDataList;                     //零漂
    QVector<TCHLPOFF_Data>             LPOffDataList;                  //零漂偏移
    QVector<TCHFV_Data>		 fullValueDataList;		//满值
    QVector<TSW_Data>                  SWDataList;			//软压板
    QVector<TSET_Data>                 SETDataList[KF13_MAX_GROUP_NUM];	//定值数据
    QVector<TPublicSET_Data>           Pub_SETDataList;		//辅助数据

    //常规描述
    QList<TParaDispAll>              BIDispList;			//遥信参数描述链表
    QList<TParaDispAll>              AIDispList;			//遥测参数描述链表
    QList<TParaDispAll>              CIDispList;			//电度参数描述链表
    QList<TParaDispAll>              BODispList;			//遥控参数描述链表
    QList<TParaDispAll>              AODispList;			//遥调参数描述链表
    QVector<Time_Debounce>						 BITimeList;			//数字量输入消颤周期
    QVector<Para_5A>							 Para5AList;			//5A系数
    QVector<Para_1A>							 Para1AList;			//1A系数
    QString moduleFilePath;

    WORD m_wAnalogChannelNum;
    WORD m_wDigitalChannelNum;
    TbasicEventPtrList m_BaciscEventPtrList;
    TRelayEventPtrList m_RelayEventPtrList;
    QVector<TRelayEventStruct>    RelayEventList;
    QVector<TAlarmEventStruct>	AlarmEventList;
    QVector<TEventBI>			SoeList;
    QVector<TEventBI>			DPIList;
    QVector<OperateRecord>		OperateRecList;
    TFileHead  m_BaciscEventHead;
    TFileHead  m_RelayEvetntHear;
    T13_TRelayDataTable m13_TRelayDataTable;
    T65_TRelayDataTable m65_TRelayDataTable;
    QString MainOS_name;
    QFile MainOS_file;
    QFile Reports_file;
    QList<NameConf> NameDataList;
    QMap<QString ,Block_Info> Language_map;

public:
    void setModulePath(QString strPath);
    // void updateModuleObejct(QString strPath);
    bool updateModuleObejct(QString strPath);
    void analysisParaFile();
    void analysisDispFile();
    void analysisDataFile();
    bool UpdateParaDispData();
    void clearAllList();
    bool analysisMainFile();
    bool analysisReportsFile();
    void analysisParaFile_FromOS(int iseek);
    void analysisDispFile_FromOS(int iseek);
    void analysisDataFile_FromOS(int iseek);
    void analysisNameConfFile_FromOS(int iseek);
    void analysisParaDispFile_FromOS(int iseek);
    void analysisBhsFile_FromOS(int iseek);
    void analysisDBbhsFile_FromOS(int iseek,int len);
    void analysisDBbhsFile(QString filename);
    //bacicEvent文件
    void analysisBasiceventFile(int iseek,int len);
    //RelayEvent文件
    void analysisRelayeventFile(int iseek,int len);
    void clearNameDataList();
    void RewriteNameList();
    void RewriteFile();
    void RewriteMainOSFile();
    void RewriteParaFile_FromOS(int iseek,int len);
    void RewriteDataFile_FromOS(int iseek,int len);
    void RewriteNameConfFile_FromOS(int iseek,int len);
    void LoadDBTranslation(int);
public:
    TFileHead ReversFileHead(char* );
    void ReversBasicConfig(char*);
    TbasicEventPtrList ReversBasicEventPtr(char*);
    TRelayEventPtrList ReversRelayEventPrt(char*);
    void KF65_ReadRelayEvent(char*);
    void KF65_ReadAlarmEvent(char*);
    void KF13_ReadRelayEvent(char*);
    void KF13_ReadAlarmEvent(char*);
    TParaConfigTable ReversParaConfigTable(char *);
    TDIPara* ReversDIPara(char* );
    TDAIPara* ReversDAIPara(char* );
    TAIPara* ReversAIPara(char* );
    T130_BIPara* KF130_ReversBIPara(char* );
    T650_BIPara* KF650_ReversBIPara(char* );
    T130_DBIPara* KF130_ReversDBIPara(char* );
    T650_DBIPara* KF650_ReversDBIPara(char* );
    T130_CIPara* KF130_ReversCIPara(char* );
    T650_CIPara* KF650_ReversCIPara(char* );
    T130_BOPara* KF130_ReversBOPara(char* );
    T650_BOPara* KF650_ReversBOPara(char* );
    T130_AOPara* KF130_ReversAOPara(char* );
    T650_AOPara* KF650_ReversAOPara(char* );
    TSerialPara* ReversSerialPara(char* );
    TCanBusPara* ReversCanBusPara(char* );
    TEthPortPara* ReversEthPortPara(char* );
    //常规参数描述
    TParaDispTable ReversParaDispTable(char *data);
    TNameConfigTable  ReversNameConfigTable(char *data);
    TParaDispAll* ReversBIParaDisp(char* data);
    void analysisParaDispFile();
    void analysisParaDispFile(QString filepath);
    //Eeprom文件
    bool analysisEepromFile();
    //bacicEvent文件
    void analysisBasiceventFile();
    //RelayEvent文件
    void analysisRelayeventFile();
    //保护描述文件
    TChannelSrc_Disp *ReverInChannelSrcDisp(char* );
    TChannel_Disp* ReversInChannelDisp(char* );
    TOutputCH_Disp* ReversOutChannelDisp(char* );
    T130_RelayDispTable KF130_ReversRelayDispTable(char*);
    T650_RelayDispTable KF650_ReversRelayDispTable(char*);
    T130_SET_Disp* KF130_ReversSETDisp(char* );
    TDCP3L_SET_Disp* DCP3L_ReversSETDisp(char* );
    T130_PublicSET_Disp* KF130_ReversPublicSETDisp(char*);
    T130_CFG_Disp* KF130_ReversCFGDisp(char* );
    T130_RM_Disp* KF130_ReversRMDisp(char* );
    T130_RE_Disp* KF130_ReversREDisp(char* );
    T130_SW_Disp* KF130_ReversSWDisp(char* );
    T130_TC_Disp* KF130_ReversTCDisp(char* );
    T130_Dist_Disp* KF130_ReversDistDisp(char* );
    T130_AC_Disp* KF130_ReversACDisp(char* );
    T130_DC_Disp* KF130_ReversDCDisp(char* );
    TCF_Disp* ReversCFDisp(char* );
    TDataName_Disp* ReversDataNameDisp(char* );
    TMapBitObj_Disp* ReversMBODisp(char* );
    TFL_Disp* ReversFLDisp(char* );
    T650_CFG_Disp* KF650_ReversCFGDisp(char* );
    T650_SET_Disp* KF650_ReversSETDisp(char* );
    T650_PublicSET_Disp* KF650_ReversPublicSETDisp(char*);
    T650_RM_Disp* KF650_ReversRMDisp(char* );
    T650_RE_Disp* KF650_ReversREDisp(char* );
    T650_SW_Disp* KF650_ReversSWDisp(char* );
    T650_TC_Disp* KF650_ReversTCDisp(char* );
    T650_Dist_Disp* KF650_ReversDistDisp(char* );
    T650_AC_Disp* KF650_ReversACDisp(char* );
    T650_DC_Disp* KF650_ReversDCDisp(char* );
    T13_TRelayDataTable T13_ReversRelayDataTable(char*);
    T65_TRelayDataTable T65_ReversRelayDataTable(char*);
    TMCoef_Data* ReversCFData(char* );
    TCHS_Data* ReversCHSData(char* );
    TCHLP_Data* ReversCHLPData(char* );
    TCHLPOFF_Data* ReversCHLPOffData(char* );
    TCHFV_Data* ReversCHFVData(char* );
    TSW_Data* ReversSWData(char *);
    TSET_Data* ReversSETData(char* );
    TPublicSET_Data* ReversPublicSETData(char* data);
    Para_5A* ReversCoef5AData(char* );
    Para_1A* ReversCoef1AData(char* );

public:
    void LoadModuleObejct(QString strPath);
    void WritePara( );
    void WriteDisp( );
    void WriteData( );
    void writeParaDispFile();
    //void writeDPIPara();
    QString GetAIName(int index,bool *ok);
    QString GetBIName(int index,bool *ok);
    QString GetDBIName(int index,bool *ok);
    QString GetCIName(int index,bool *ok);
    QString GetBOName(int index,bool *ok);
    QString GetInChannelName(int index,bool *ok);
    QString GetOutChannelName(int index,bool *ok);
    QString GetRMName(int index,bool *ok);
    QString GetTCName(int index,bool *ok);
    QString GetAIChannelName(int index,bool *ok);
    QString GetDIChannelName(int index,bool *ok);
};

#endif // MODULEOBJECT_H
