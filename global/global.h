#ifndef GLOBAL_H
#define GLOBAL_H
#include "windowdefault.h"
#include <QDateTime>
#include <QItemDelegate>
#include <QMessageBox>
#include <QTextCodec>
#include "keyviacommontype.h"
#include "dbtrans/dbtrans.h"
#include "mainwindow.h"

#include "moduleObject/moduleobject.h"
#include "KeyviaWidgets/passwddialog.h"
#include "KeyviaWidgets/keyvianotebox.h"
#include "KeyviaWidgets/keyviapasswordinput.h"
#include "KeyviaWidgets/keyviadoublespinbox.h"
#include <locale.h>
#include "KeyviaWidgets/keyvialineedit.h"
#include "input/frmnum.h"

#include "signal.h"

extern QMutex Mutex;
extern QMutex HMILogMutex;

#define MIN_SETTING_CFG_VERSION    32
#define MIN_ETH4_RUND_CFG_VERSION    38


#define HMI_VERSION  "1.22.24-0184"
#define HMI_VERSION_NUMBER 184

#define MIN_MPU_VERSION 10115
#define MIN_MPU_VERSION_STR "V1.0.115"

#define MIN_MPU_VERSION_OF_DCP3VLD 10088
#define MIN_MPU_VERSION_OF_DCP3VLD_STR "V1.0. 88"
//#define HMI_VERSION  "ü，ö ，ä， ß"
#define BTN_ROW 5
#define BTN_COLUMN 4

#define KeyviaTestShowRXData 0
//#define CONFIG_PATH      "E:/kf_QT_workspace/kf2310hmiV1.1/HMI/build-newtest-qt5_5-Debug/config"
//#define PNG_PATH      "E:/kf_QT_workspace/kf2310hmiV1.1/HMI/build-newtest-qt5_5-Debug/config/BMP/"
//#define MAINWIRING_PICTURE "E:/kf_QT_workspace/kf2310hmiV1.1/HMI/build-newtest-qt5_5-Debug/config/Mainwire/mainwire.bmp"
//#define MAINWIRING_FRAME "E:/kf_QT_workspace/kf2310hmiV1.1/HMI/build-newtest-qt5_5-Debug/config/Mainwire/Frame/"
#define CONFIG_RELATIVE_PATH      "/config/"
#define CONFIG_MIMIC_PATH      "mimic/"
#define CONFIG_DEL_FILE_PATH         "/delfile"
#define CONFIG_DEL_FILE_NAMETEMP     "/files.temp"
#define CONFIG_DEL_FILE_SH           "/del.sh"
#define CONFIG_LANGUAGE_PATH   "/config/Lan/"
#define CONFIG_HELP_PATH   "/config/Help/"
//定义接线图文件名称的头
#define CONFIG_MIMICNAME_TITLE     "DCP3_Feeder_"
#define CONFIG_MIMICNAME_TITLE_2     "DCP3_Frame_"
#define CONFIG_MIMICNAME_TITLE_3     "DCP3_Income_"
#define CONFIG_MIMICNAME_TITLE_4     "DCP3_VLD_"
#define CONFIG_MIMICNAME_TITLE_5     "DCP3_CSD_"

#define PNG_RELATIVE_PATH      "/config/BMP/"
#define PNG_RELATIVE_PATH_2      "/config/BMP2/"
#define PNG_HELP_PATH      "/config/Help/"
#define MAINWIRING_RELATIVE_PICTURE "/config/Mainwire/mainwire.bmp"
#define MAINWIRING_RELATIVE_FRAME "/config/Mainwire/Frame/"

#define DBFILE_PARACONF      QString("ParaConf.DAR")
#define DBFILE_PARADISP      QString("ParaDisp.DAR")
#define DBFILE_RELAYDISP     QString("RelayDisp.DAR")
#define DBFILE_RELAYDATA     QString("RelayData.DAR")
#define DBFILE_NAMEDEFINE    QString("NameDefine.DAR")
#define DBFILE_DBLANG        QString("DB_lang.DAR")
#ifdef Q_OS_LINUX
#define KF_BGR_COLOR
#else
#ifdef KF_BGR_COLOR
#undef KF_BGR_COLOR
#endif
#endif

#define NO_USE_MIMIC
#undef  NO_USE_MIMIC

#define NO_USB_LCDOFF
#undef  NO_USB_LCDOFF


#define USE_WATCHDOG
//#undef  USE_WATCHDOG


#define ENABLESYNCDEVICE


#define CONVERTFLOAT		_ConvertFloat
#define CONVERTDWORD		_ConvertDword
#define CONVERTWORD         _ConvertWord

#define KeyviaTime    QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
//#define KeyviaDebug() qDebug()<<endl<<"["<<KeyviaTime<<"][FILE:"<<__FILE__<<",LINE"<<__LINE__<<",FUNC"<<__FUNCTION__<<"]"<<endl
#define KeyviaDebug() qDebug()<<endl<<"[FILE:"<<__FILE__<<",LINE"<<__LINE__<<",FUNC"<<__FUNCTION__<<"]"<<endl

/*#define KeyviaPosition Mutex.lock();\
//                       sLastFunction=QString(__FILE__)+",LINE"+QString::number(__LINE__)+",FUNC:"+__FUNCTION__;\
                      Mutex.unlock();*/

#define KeyviaTestSkipFile 0

#define GETHMIBINFILEBODY 1
#define GETHMIBINFILEINFO 2

#define USEWINDOWFORCE    3

#define TASKCLONE(Fun,bNeed,bSend)  if(pcloneParaStatus.bNeed){\
                                         if(!pcloneParaStatus.bSend)\
                                            Fun();\
                                        else\
                                          {\
                                             if(pcloneParaStatus.timeout>=2)\
                                                Fun();\
                                             else\
                                                 pcloneParaStatus.timeout++;\
                                            }\
                                        return;\
                                       }
extern bool  bTimeBeyond2037;
extern qint64 u64_KeyviaTimeBaseTaskCount;
//全局变量
extern int accessTimeRemain;
extern QString currentLogInName;
extern QString currentLogInPassWord;
extern bool bReadyRemoteAccess;
extern QByteArray encryptedKey;
extern int runningflag;
extern bool isdcp3vld;
extern bool isdcp3rcm;
extern bool isdcp3v2;
extern int iColorStyle;
extern QString dbLangFileName;
extern WORD CheckNameDefineCrc;
extern WORD CheckNameDefineCrcNew;
extern WORD CheckParaConfCrcNew;
extern WORD CheckRelayDispCrcNew;
extern WORD CheckwavedatafileCrc;
extern WORD CheckDBlangCrcNew;
extern ScreenROT         screenrot;                  //记录旋转角度
extern QString           strCurrentModuleName;      //Current module name
extern QString           strCurrentDeviceName;      //Current device name
extern QString           strCurrentDeviceDir;       //Current device path
extern QString           strMPUVersion;
extern volatile  TCommunicationType    communicationType;       //连接方式        0-网口; 1-串口
extern volatile  bool    isConnectedToService;                  //是否连接到服务器
extern CModuleObj *moduleobject;
extern QTranslator * pTrans;
extern QByteArray qByteArrayCurrentLanguage;
//HMIVers
extern BYTE bHMI_FPGA_VER;
extern BYTE bHMI_PCB_VER;
extern BYTE bHMI_UBOOT_VER;
extern BYTE MPUVersion;
//License
extern bool bHaveGetVersion;
extern int  iTryTimesGetVersion;
extern int  iMPUVersion;
extern QString  iMPUVersionStr;
extern WORD wMPUParaConfCheck ;
extern WORD wMPURelayDispCheck ;
extern WORD wLocalParaConfCheck ;
extern WORD wLocalRelayDispCheck ;
extern bool bSwitchToRecovery;
extern bool bHaveGetLicense;
extern bool bHaveGetDeviceType;
extern bool bLicenseRight;
extern BYTE bLicense[8];
extern bool bReady61850;
extern bool bReady104;
extern bool bReadyProfnet;
extern int  iReadyRedundancenetNet;//冗余网络
extern bool bReadyWeb;
extern bool bReadyUsb;
extern bool bReadyAO;
extern bool bReadySSD;
extern long long llredaysetting;
extern bool bIRIGBValid_Invalid;
extern WORD wLicenseProFunCount;
extern WORD wReportActionMax;
extern WORD wReportAlarmMax;
extern WORD wReportProtectionMax;
extern BYTE bProFunStatues[6];
extern QMutex pNetMutex;
//communication Protocal List
extern QStringList strList_communication_protocal;

extern QStringList strList_AI_AIRange_Type;
extern QStringList strList_AI_AIRange_Polarity;
extern QStringList strList_AI_AIMap_AI;
extern bool bAnalysisDispFile;

extern QStringList strList_AO_ChannelRange_AIMap;
extern QStringList strList_AO_ChannelRange_Polarity;

extern QStringList strList_Config_RC_Attribute;
//Language id
class KeyviaLanguagesDataClass;
extern KeyviaLanguagesDataClass *languagelist;
extern TLanguageType currentLanguage;

extern QList<QObject *> noteboxList;

//mimic local_remote
extern  bool bHaveGetLocalRemote;
extern  int  iLocal_Remote;

extern  bool bHaveGetControlModeLocalRemote;
extern  int  iControlModeLocalRemote;
extern  bool bRefreshLCDBackLightOffTimer;

extern  bool bSKipRefreshLCDBackLightOffOnce;

//link type
extern int iLinkType;
extern int iRemoteIPA;
extern int iRemoteIPB;
extern int iRemoteIPC;
extern int iRemoteIPD;
extern int iRemotePort;
extern int iLocalIPA;
extern int iLocalIPB;
extern int iLocalIPC;
extern int iLocalIPD;


extern bool disableWatchDog;


//mimic key
extern MiminQuickKey mimic_quick_key;
extern int itransmit_file_to_usb_key;
extern int LED_test_key;
extern int iShowUpdatePageOnMain;
//LCD ini
extern  bool bVisableLocalRemoteSwitch;
extern  bool bVisableLocalRemoteLed;
extern  bool bVisableTemputerl;
extern  bool bVisableActiveGroup;
extern  bool bVisableMimicOpConfirmCheckBox;

extern  bool bHaveShowedMimic;
extern  bool bShowMimic;
extern  bool bShowTime;
extern  bool bBackLightOff;
extern  int  iTimeShowMimic;
extern  int  iTimeBackLightOff;
extern  int  iBackLightLeave;
extern bool bHaveGetaActiveArea;
extern WORD wActiveArea; //当前定值区

extern bool bHaveDownLoadDar;
extern bool bUartTest;
extern bool bKeysTest;
extern TFileTransmitMessage g_fileTransmitMessage;
//upload file data buffer
extern BYTE  uploadFileData[0x5FFFFF];

extern char  ReadWaveDataName[32];
//Download file data buffer
extern BYTE  DownloadFileData[0xFFFFF];
extern BYTE  uploadFileDataFlag[0x5FFFFF];

//User class
extern TUserClass  currentUserType;
extern NetCTimePara netTimePara;
extern BYTE  timeZone;//时区
extern bool  bUseSummerTime;//夏令时
extern BYTE  bSntpMode[4];  //sntp 模式
extern BYTE  bSntpIP1[4];   //sntp时钟服务器1
extern BYTE  bSntpIP2[4];   //sntp时钟服务器2
extern BYTE  bSntpIP3[4];   //sntp时钟服务器3
extern QStringList sMimicNamesList; //接线图的名称列表
extern QString     strCurrentMimicName;
extern bool  bHaveGetUsersPassword;
extern char  admintUserPassword[9];
extern char  advancedUserPassword[9];
extern char  normalUserPassword[9];
extern bool bHaveSetNetConfig;
//DB transltor
class CDBTranslator;
extern CDBTranslator g_dbTranslator;
extern BYTE dbTransatorBuf[0x7FFFF];

extern QWidget * pKeyviaMainWindow;
extern QWidget * pKeyviaReport;
extern frmNum  * pNumWidget;
extern frmNum  * pNumPass;
extern bool     Screentype;
extern bool     isConnectToMpu;
extern bool     isShowMessageFromReport;
extern bool     bDebugMode;
extern bool     bStartTestReport;
extern bool     bGetStatusFromRecovery;
extern bool     bsavefiletousb;
extern int      SupperCapatitorNextTime;
extern QList<QString> SupperCapacitorList;
extern QList<QString> urgentMessageList;
extern bool bOpenUpdatePage;
extern bool bDownloadDisturbance;
extern bool bleaveDisturbance;
extern bool stopRsponseKeyEvent;
extern bool stopRsponseALLEvent;
extern bool showPlotTest;
extern long CheckNameDefineLastModifiedTime;
extern TFileHead CheckNameDefineHead;
extern TFileHead parahead;
extern TFileHead relayhead;
extern bool      bUseNet;
extern bool      bComIsBusy;
extern bool      bSkipHMIQN;
extern bool      bSkipDBlang;
extern bool      bMainShow;
extern bool      bNameDefineIsExist;
extern bool      bInScreenShow;
extern bool      bUsenIndex;
extern QList<HMILogFileInfo>   HMILogFileInfoList;
extern QList<HMILogMessage>    HMILogFileMessageList;
extern bool      bHMILogFileInfoListRefresh;
extern bool      bStartHMIRefreshLogFileList;
extern bool      refreshHMILog;
//extern bool      refreshMPULog;
extern bool    bSysTimeFirstReady;
extern bool    bGethmistatus;

extern QList<HMILogTranslateStruct> sLogTranslateList;

extern QKeyEvent keyPressF1;
extern QKeyEvent keyPressF2;
extern QKeyEvent keyPressF3;
extern QKeyEvent keyPressF4;
extern QKeyEvent keyPressUP;
extern QKeyEvent keyPressDOWN;
extern QKeyEvent keyPressLEFT;
extern QKeyEvent keyPressRIGHT;
extern QKeyEvent keyPressENTER;
extern QKeyEvent keyPressBACK;
extern QKeyEvent keyPressTAB;
extern QKeyEvent keyPressCHANNELUP;
extern QKeyEvent keyPressCHANNELDOWN;

extern bool    bGetNamedefine;
extern bool    bStartGetNamedefine;

extern bool    bGetParaConf;
extern bool    bStartGetParaConf;

extern bool    bGetRelayDisp;
extern bool    bStartGetRelayDisp;

extern bool    bGetDBLang;
extern bool    bStartGetDBLang;

extern bool    bGetHMIQn;
extern bool    bStartGetHMIQn;


extern bool    bStartGetDisturbance;

extern QList<TRXMessage> TXMessageList;
extern bool    bsendMessageToSerial;
extern bool    breadMessageFromSerial;
extern QByteArray TXFrameData;
extern QString sLastFunction;
extern int     bGetProtectionErrorMessage;


extern quint64  u64_SendMessageCount;
extern quint64  u64_SendMessageErrorCount;
extern quint64  u64_ReceivedMessageCount;
extern quint64  u64_ReceivedMessageErrorCount;


extern quint64  u64_SendMessageFrames;
extern quint64  u64_SendMessageErrorFrames;
extern quint64  u64_ReceivedMessageFrames;
extern quint64  u64_ReceivedMessageErrorFrames;
extern quint64  u64_ReceivedMessageMissBytes;

extern bool     bBoostMessageWhenTestUart;



extern bool     bSkipUploadNamedefine;
extern bool     bSkipUploadParaconf;
extern bool     bSkipUploadRelayDsip;



extern uint8_t CommunicationQuality[];

struct RemoteCloneString
{
    QString EnableSettings;
    QString EnableSettingsFromAllGroup;
    QString EnableEnergy;
    QString EnableAIRange;
    QString EnableAIMap;
    QString EnableAIManualCalibration;
    QString EnableAOChannelRange;
    QString EnableAOCalibration;
    QString EnableDigitalInput;
    QString EnableRemoteControl;
    QString EnableLRControl;
    QString EnableMimic;
    QString EnableETHCFG;
    QString EnableSerial;
    QString EnableSNTP;
    QString EnableFLoc;
    QString EnableModbusMap;
    QString EnableDeviceAddress;
};



struct CloneDataStruct{
    bool bEnable;
    QString sName;
    int  iGetID;
    int  iSetID;
};

extern QList<CloneDataStruct>    sRemoteCloneParaList;

extern RemoteCloneString sRemoteCloneString;
extern QList<QString>    sRemoteCloneStringList;
extern bool bStartCloneData;
extern bool bStartCloneDataTask;
extern bool bStartRestorData;
extern bool bStartRestorDataTask;
extern QList<QByteArray>   bRemoteCloneDataList;




struct RemoteCloneStruct
{
     bool bEnableSettings;                //1
     bool bEnableSettingsFromAllGroup;    //2
     bool bEnableEnergy;                  //3
     bool bEnableAIRange;                 //4
     bool bEnableAIMap;                   //5
     bool bEnableAIManualCalibration;     //6
     bool bEnableAOChannelRange;          //7
     bool bEnableAOCalibration;           //8
     bool bEnableDigitalInput;            //9
     bool bEnableRemoteControl;           //10
     bool bEnableLRControl;               //11
     bool bEnableMimic;                   //12
     bool bEnableETHCFG;                  //14
     bool bEnableSerial;                  //15
     bool bEnableSNTP;                    //16
     bool bEnableFLoc;                    //17
     bool bEnableModbusMap;               //18
     bool bEnableDeviceAddress;           //19
};


extern RemoteCloneStruct uRemoteCloneSet;

extern QList<bool *>   bRemoteCloneList;

/*以下为最小的的数据结构单元*/



struct KeyviaTransparentBackupStruct
{
    BYTE bBackupFileListA;      //参数文件
    BYTE bBackupFileListB;      //主接线图
    BYTE bBackupFileListC;      //主程序
    BYTE bBackupTargetA;        //完全备份
    BYTE bBackupTargetB;        //增量备份
    WORD wMAXLENGTH;
    BYTE bPrepared;
    BYTE Reserve[24];
};

extern KeyviaTransparentBackupStruct TransparentBackupFiles;

//大小结构体
struct KeyviaSizeStructData
{
    /*尺寸大小*/
    int w;      //宽度
    int h;      //高度
};
//基本颜色结构体
struct KeyviaColorStructData
{
    /*三原色*/
    BYTE r;
    BYTE g;
    BYTE b;
    BYTE reserve;
};
//区域结构体
struct KeyviaGeometryStructData
{
    /*位置坐标*/
    int x;
    int y;
    int w;
    int h;
};
//边距结构体
struct KeyviaMarginsStructData
{
    /*边距*/
    int left;
    int top;
    int right ;
    int bottom;
};
//框架结构体
struct KeyviaFrameStructData
{
    /*框架数据结构体*/
    KeyviaGeometryStructData geometry;
    KeyviaColorStructData    backcolor;
};

/*以下为数据结构*/

//定义标签结构label
struct KeyviaLableStructData
{
    KeyviaFrameStructData frame;          /*控件区域*/
    KeyviaColorStructData pacolor;        /*文字颜色*/
    int         ftpointsize;              /*字号*/
    QString     string;                   /*文字*/
};
//定义窗口的结构体
struct KeyviaScreenStructData
{
    struct KeyviaSizeStructData        size;            /*窗口大小*/
    struct KeyviaColorStructData       backgroundcolor; /*背景色*/
};

//定义标题的数据结构
struct KeyviaTitleStructData
{
    /*标题的数据结构体*/
    KeyviaFrameStructData frame;
    KeyviaLableStructData name;
    KeyviaLableStructData time;
};
//定义按钮数据结构类
class KeyviaBtnStructDataClass;
class KeyviaBtnStructDataClass
{
public:
    KeyviaGeometryStructData geometry;
    QString                  string;
    QString                  name;
};

//列表中字符串单元lineedit的数据结构类
class KeyviaTableLineEditItemDataClass;
class KeyviaTableLineEditItemDataClass
{
public:
    QString         name;       //控件名称
    int             alignmentflag;      //对齐方式 查看Qt::AlignmentFlag left=0x0001 right=0x0002 hcenter=0x0004 hJustify=0x0008
                                        //                             top=0x0020 bottom=0x0040 vcenter=0x0080 vBaseline=0x0100

    int             borderwidth;        //边框宽度
    int             borderradius;       //边框倒角半径
    /*待修正*/
    QString         borderlinemode;         //边框线条模式


    QString         string;                    //文字内容
    //int             height;                    //高
    int             ftpointsize;               //字号
    bool            font_bold;                 //黑体
    bool            font_italic;               //斜体
    bool            font_large;                //加粗
    QString         font;                      //字体
    struct KeyviaColorStructData    bordercolor;   //边框颜色
    struct KeyviaColorStructData    selectioncolor;//选中态颜色
    struct KeyviaColorStructData    backcolor; //背景颜色
    struct KeyviaColorStructData    textcolor; //文字颜色
};
//列表中字符串单元item数据结构类
class KeyviaTableStringItemDataClass;
class KeyviaTableStringItemDataClass
{
public:
    QString         name;       //控件名称
    int             alignmentflag;      //对齐方式 查看Qt::AlignmentFlag left=0x0001 right=0x0002 hcenter=0x0004 hJustify=0x0008
                                        //                             top=0x0020 bottom=0x0040 vcenter=0x0080 vBaseline=0x0100

    QString         string;                    //文字内容
    int             ftpointsize;               //字号
    struct KeyviaColorStructData    backcolor; //背景颜色
    struct KeyviaColorStructData    textcolor; //文字颜色
};

//列表中字符串单元label的数据结构类
class KeyviaTableLabelItemDataClass;
class KeyviaTableLabelItemDataClass
{
public:
    QString         name;       //控件名称
    int             alignmentflag;      //对齐方式 查看Qt::AlignmentFlag left=0x0001 right=0x0002 hcenter=0x0004 hJustify=0x0008
                                        //                             top=0x0020 bottom=0x0040 vcenter=0x0080 vBaseline=0x0100

    QString         string;                    //文字内容
    int             ftpointsize;               //字号
    struct KeyviaColorStructData    backcolor; //背景颜色
    struct KeyviaColorStructData    textcolor; //文字颜色
};
//列表中下拉列表框单元的数据结构
class KeyviaTableComItemDataClass;
class KeyviaTableComItemDataClass
{
public:
    QString                 name;       //控件名称
    QStringList             items;      //下拉列表
};
//列表中按钮单元的数据结构类
class KeyviaTableBtnItemDataClass;
class KeyviaTableBtnItemDataClass
{
public:
    QString                 name;       //控件名称
    QString                 string;     //文字内容

};
typedef struct KeyviaLanguageStruct
{
    QString                 code;
    QString                 qmfile;
    QString                 dbtrfile;
    QString                 showText;
} language;


class KeyviaLanguagesDataClass
{
public:
    QList <struct KeyviaLanguageStruct > langList;
};
//列表中的单元格数据结构类
class KeyviaTableItemDataClass;
class KeyviaTableItemDataClass
{
public:
    QString         name;       //控件名称
    TableItemType   type;       //单元格类型
    int             column;     //列号
    int             row;        //行号
    KeyviaTableComItemDataClass comdata;
    KeyviaTableBtnItemDataClass Btndata;
    KeyviaTableStringItemDataClass Stringdata;
    KeyviaTableLineEditItemDataClass Lineeditdata;
    KeyviaTableLabelItemDataClass   Labeldata;
};
//列表的数据结构类
class KeyviaTableDataClass;
class KeyviaTableDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //列表位置大小
    int rowcount;                       //行数
    int columncount;                    //列数
    QList <int> columnswidth;           //列宽
    QList <int> rowshight;              //行高
    struct KeyviaColorStructData    headcolor; //表头颜色
    int   headftsize;                   //表头文字大小
    int headsheight;					//表头高度
    int rowsheaderheight;               //行表头宽度
    bool rowsheadershow;
    bool columnheadershow;
    QStringList  heads;              	//记录列头

    QList <KeyviaTableItemDataClass *> itemslist; //记录
    //QList <KeyviaTableStringItemDataClass *> stringitems;   //记录字符串型单元格
    //QList <KeyviaTableComItemDataClass *> comboboxitems;    //记录下拉类表型单元格
    //QList <KeyviaTableBtnItemDataClass *> btnitems;         //记录按钮类型单元格
};

//列表AI的行数据结构类
class KeyviaTableAIRowDataClass;
class KeyviaTableAIRowDataClass
{
public:
    QString name;
    QString abbr;
    QString unit;
    int     dec;            //小数点位置
    int     AINumber;       //在规约中序号，从0开始/*xiugai*/
    int     rowNumber;      //记录行号
};
//列表AI的数据结构类
class KeyviaTableAIDataClass;
class KeyviaTableAIDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //列表位置大小
    int aicount;                        //ai总个数
    int aistart;                        //ai的起始序号
    int rowcount;                       //行数
    int columncount;                    //列数
    QList <int> columnswidth;           //列宽
    QList <int> rowshight;              //行高
    struct KeyviaColorStructData    headcolor; //表头颜色
    int   headftsize;                   //表头文字大小
    int headsheight;					//表头高度
    int rowsheaderheight;               //行表头宽度
    bool rowsheadershow;
    bool columnheadershow;
    QStringList  heads;              	//记录列头


    QList<TableAIColumnType> columntypes;//记录列的类型
    QList <KeyviaTableAIRowDataClass *> rowslist; //以行为最小单元记录
};
//列表BI的行数据结构类
class KeyviaTableBIRowDataClass;
class KeyviaTableBIRowDataClass
{
public:
    QString name;
    int     BINumber;       //在规约中序号，从1开始
    int     rowNumber;      //记录行号
};
//列表BI的数据结构类
class KeyviaTableBIDataClass;
class KeyviaTableBIDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //列表位置大小
    int bicount;                        //bi总个数
    int bistart;                        //bi的起始序号
    int rowcount;                       //行数
    int columncount;                    //列数
    QList <int> columnswidth;           //列宽
    QList <int> rowshight;              //行高
    struct KeyviaColorStructData    headcolor; //表头颜色
    int   headftsize;                   //表头文字大小
    int headsheight;					//表头高度
    int rowsheaderheight;               //行表头宽度
    bool rowsheadershow;
    bool columnheadershow;
    QStringList  heads;              	//记录列头

    QList<TableBIColumnType> columntypes;//记录列的类型
    QList <KeyviaTableBIRowDataClass *> rowslist; //以行为最小单元记录
};
//列表BI的数据结构类
class KeyviaSettingsDataClass;
class KeyviaSettingsDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};

//列表事项的数据结构类
class KeyviaReportDataClass;
class KeyviaReportDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//Input的数据结构类
class KeyviaAnalogInputDataClass;
class KeyviaAnalogInputDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//output的数据结构类
class KeyviaAnalogOutputDataClass;
class KeyviaAnalogOutputDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//param
class KeyviaParmDataClass;
class KeyviaParmDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//通讯的数据结构类
class KeyviaCommunityDataClass;
class KeyviaCommunityDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//测试的数据结构类
class KeyviaTestDataClass;
class KeyviaTestDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//密码数据结构类
class KeyviaPasswordDataClass;
class KeyviaPasswordDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};

//语言数据结构类
class KeyviaLanguageDataClass;
class KeyviaLanguageDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//时间数据结构类
class KeyviaTimeDataClass;
class KeyviaTimeDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//设备信息结构类
class KeyviaDeviceStatusDataClass;
class KeyviaDeviceStatusDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//主接线图数据结构类
class KeyviaMainWireDataClass;
class KeyviaMainWireDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//文件传输数据结构类
class KeyviaFileTranslateDataClass;
class KeyviaFileTranslateDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};
//关于数据结构类
class KeyviaAboutDataClass;
class KeyviaAboutDataClass
{
public:
    QString                 name;       //控件名称
    KeyviaFrameStructData   frame;      //tab位置大小
};

//定义信号槽链接的结构类
class KeyviaConnectDataClass;
class KeyviaConnectDataClass
{
public:
    QString    name;                        //记录链接的名字

    KeyviaObjectType signalObjType;         //信号体的控件类型
    QString    signalObjName;               //信号体的名称
    QString    signal;                      //信号量

    KeyviaObjectType slotObjType;           //槽结构体的控件类型
    QString    slotObjName;                 //槽结构体的名称
    QString    slot;                        //槽

};


//main.cpp的配置文件结构类
class KeyviaScreenDataClass;
class KeyviaScreenDataClass
{
public:
    ScreenROT rot;                  //记录旋转角度
    KeyviaSizeStructData screen;    //记录窗口的大小
    bool    windowframeless;        //记录是否有边框，true为无边框，false为有边框
};
//导航界面的导航按钮的配置文件结构类
class KeyviaMenuItemDataClass;
class KeyviaMenuItemDataClass
{
public:
    QString                 name;       //控件名称唯一
    KeyviaFrameStructData   frame;      //列表位置大小

    QString                 picUp;      //弹起时图片
    QString                 picDown;    //按下时图片
    KeyviaColorStructData   pacolor;        /*文字颜色*/
    QString                 text;       //显示的名称
    int                     ftsize;     //字体大小
    int                     lablehight; //lable高度
};
//导航界面的配置文件结构类
class KeyviaMenusWidgetDataClass;
class KeyviaMenusWidgetDataClass
{
public:
    struct KeyviaScreenStructData screenstructdata;        //窗口
    struct KeyviaTitleStructData titlestructdata;          //标题栏
    QList<KeyviaMenuItemDataClass *> menuitemsdatalist;    //导航按钮表
    QList<KeyviaConnectDataClass *> connectsdatalist;      //信号槽链接表
};
class KeyviaComWidgetDataClass;
class KeyviaComWidgetDataClass
{
public:
    struct KeyviaScreenStructData screenstructdata;        //窗口
    struct KeyviaTitleStructData titlestructdata;          //标题栏
    QList<KeyviaBtnStructDataClass *> btnsdatalist;        //按钮链表
    QList<KeyviaTableDataClass *> tablesdatalist;          //列表框链表
    QList<KeyviaTableAIDataClass *> tableaisdatalist;      //列表ai链表
    QList<KeyviaTableBIDataClass *> tablebisdatalist;      //列表bi链表
    QList<KeyviaSettingsDataClass * > settingslist;        //定值链表
    QList<KeyviaConnectDataClass *> connectsdatalist;      //信号槽链接表
    QList<KeyviaReportDataClass * > reportslist;           //事项报告
    QList<KeyviaAnalogInputDataClass * > analoginputdatalist;       //AI
    QList<KeyviaAnalogOutputDataClass * > analogoutputdatalist;     //AO
    QList<KeyviaParmDataClass * > paramdatalist;                    //param
    QList<KeyviaCommunityDataClass * > communitydatalist;           //通讯
    QList<KeyviaTestDataClass * > testdatalist;                     //测试
    QList<KeyviaPasswordDataClass * > passworddatalist;             //密码
    QList<KeyviaLanguageDataClass * > languagedatalist;             //语言
    QList<KeyviaTimeDataClass * > timedatalist;                     //时间
    QList<KeyviaDeviceStatusDataClass * > deviacestatusdatalist;        //设备信息
    QList<KeyviaMainWireDataClass * > mainwiredatalist;             //主接线图
    QList<KeyviaFileTranslateDataClass * > filetranslatedatalist;   //文件传输
    QList<KeyviaAboutDataClass * > aboutdatalist;                   //关于
};

class KeyviaGlobalDataClass;
class KeyviaGlobalDataClass
{
public:
    QString devicesDir;    //记录设备文件地址
    QString deviceName;    //设备名称
    QString moduleName;    //模块名称
};
class KeyviaMainWireSwitchDataClass;
class KeyviaMainWireSwitchDataClass
{
public:
    int iBIType;
    int iNegative;
    int iBIOnId;
    int iBIOffId;
    int iBOType;
    int iBOOpenId;
    int iBOCloseId;
    int iBitmapType;
    int iBitmapGroup;
    int iColorOn;
    int iColorOff;
    int iColorErr;
    int x;
    int y;
    int hideLabel;
    int xfix;
    int yfix;
    int NameX;
    int NameY;
    int NameFont;
    int FocusDisable;
};
struct KeyviaHelpButtonDataStruct;
struct KeyviaHelpButtonDataStruct
{
    int iLinkable;
    QString sThisButtonStr;
    QString sLinkToNextPictureStr;
    int ix0;
    int iy0;
    int ix1;
    int iy1;
};
class KeyviaMainWireAIDataClass;
class KeyviaMainWireAIDataClass
{
public:
    int iAIType;
    int iAIId;
    int iDisType;
    int iFont;
    int x;
    int y;
    int iFontSize;
};
class KeyviaMainWireFrameDataClass;
class KeyviaMainWireFrameDataClass
{
public:
    QString sEquipType;
    QString sBmpFile;
    QString sBDFile;
    QString sTitle;
    QString sImgMD5;
    QList<KeyviaMainWireSwitchDataClass * > switchdatalist;   //开关量列表
    QList<KeyviaMainWireAIDataClass * > aidatalist;           //AI列表
};
class KeyviaHelpButtonListDataClass;
class KeyviaHelpButtonListDataClass
{
public:
    QList<KeyviaHelpButtonDataStruct * > HelpButtonlist;   //开关量列表
};
//char * GBKToUTF8(const std::string& strGBK);
QString GetCorrectUnicode(const QByteArray &ba);
QString loadQStringDateFromGBK(const char *gbksource);
QString loadQStringDateFromGBK(const char *gbksource ,int count);
QString loadQStringDateFromUTF8(const char *gbksource);
QString loadQStringDateFromUTF8(const char *gbksource ,int count);
void  encodePassword(char *password, char *code, int size);
void  decodingPassword(char *code, char *password, int size);

quint8 LPC(quint8* data, quint16 dataSize, quint8 origianlValue = 0);

int NoteBox(QString title, QString context,QWidget* = NULL, QMessageBox::Icon icon = QMessageBox::Warning,
            QMessageBox::StandardButtons  buttons = QMessageBox::Ok | QMessageBox::Cancel );
int NoteBoxDeleteLater(QString title, QString context,QWidget* = NULL, QMessageBox::Icon icon = QMessageBox::Warning,
            QMessageBox::StandardButtons  buttons = QMessageBox::Ok | QMessageBox::Cancel );

int ConfirmNoteBox(QString title, QString context,QWidget* = NULL, QMessageBox::Icon icon = QMessageBox::Warning,
            QMessageBox::StandardButtons  buttons = QMessageBox::Ok | QMessageBox::Cancel );
int NoteBox2( QString context,QWidget* parent);
int NoteBox3(QString cfgname,int type,QString context,QWidget* parent);

void showHexData(QByteArray data);

QByteArray ConvertHMILogToQByteArray(int objType,int index,int value1,QByteArray value2,int value3);


class KeyviaPassWordInput;
KeyviaPassWordInput * PassWdConform(QWidget* parent);
WORD CheckSum(BYTE* pData, DWORD length);

float _ConvertFloat(float fIn);
DWORD _ConvertDword(DWORD fIn);
WORD _ConvertWord(WORD fIn);

//int转QByteArray
QByteArray  intToByte(int number);
QByteArray  floatToByte(float value);
QByteArray  dwordToByte(DWORD value);
DWORD  wordToDword(WORD LOValue, WORD HIValue);
QByteArray  wordToByte(WORD value);
QByteArray  longToByte(long value);

DWORD ReversDWord(DWORD dwSource, bool bIsRevers=true);

float Reversfloat(float fSource, bool bIsRevers=true);

//获得时间字符串  根据数据
QString GetTimeStringFormData(char *data, int size);


//判读该版本是否为KF13系列
bool  isKF13Device(QString name);

//判读该版本是否为KF65系列
bool  isKF65Device(QString name);

//判读是否为KF6571设备
bool  isKF6571Device(QString name);

bool  isKF1300Device(QString name);
bool  isKF1305Device(QString name);
void     sleep(int sec);


class KeyviaCenterModel :public QStandardItemModel
{

    Q_OBJECT
public:
    explicit KeyviaCenterModel(QObject *parent = NULL);

    explicit KeyviaCenterModel(int row ,int column,QObject *parent = NULL);

    QVariant data(const QModelIndex &index,int role = Qt::DisplayPropertyRole) const;
private:
    QList <int> Column_AlignLeft_list;
    QList <int> MarkLineRowList;
    QList <int> MarkLineColumnList;
public:
    void   addAlignLeftColumn(int column);
    void   delAlignLeftColumn(int column);
    void   addMarkLine(int row,int column);
    void   clearMarkLine();
    void   clearMarkLine(int row,int column);
private slots:
signals:
    void   currentItemChangedSignal(int row,int column);
};
//class KeyviaCenterModel;
class KeyviaItemText :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemText(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent, QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};
class KeyviaItemCustomForGroupSetting :public QItemDelegate
{

    Q_OBJECT


public:

    QObject *thisparent;
    double dMaxValue;
    double dMinValue;
    int  idecimal;
public:
    explicit KeyviaItemCustomForGroupSetting(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;
public:

    void  setMaxValue(double dMax);
    void  setMinValue(double dMin);
    void  setDecimal(int decimal);
    void  setRangeValue(double dMin,double dMax,int decimal= 2);

};


class KeyviaItemCustomForGeneralSetting :public QItemDelegate
{

    Q_OBJECT


public:

    double dMaxValue;
    double dMinValue;
    int  idecimal;
public:
    explicit KeyviaItemCustomForGeneralSetting(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;
public:

    void  setMaxValue(double dMax);
    void  setMinValue(double dMin);
    void  setDecimal(int decimal);
    void  setRangeValue(double dMin,double dMax,int decimal= 2);
private:
    QObject *thisparent;
signals:
    void  exitFromGeneralSettingSignal(int row,int column) const;

};



class KeyviaItemSpanBoxValueWithLimit :public QItemDelegate
{

    Q_OBJECT

public:
    enum SpanType
    {
        KeyviaIntSpan,
        KeyviaDoubleSpan,
    };
private:
    int iMaxValue;
    int iMinValue;
    double dMaxValue;
    double dMinValue;
    int  idecimal;
    SpanType   spanBoxtype; //0: QSpinBox  1:QDouble
public:
    explicit KeyviaItemSpanBoxValueWithLimit(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;
public:
    void  setMaxValue(int iMax);
    void  setMinValue(int iMin);
    void  setRangeValue(int iMin,int iMax);
    void  setMaxValue(double dMax);
    void  setMinValue(double dMin);
    void  setDecimal(int decimal);
    void  setRangeValue(double dMin,double dMax,int decimal= 2);
    void  setType(SpanType   type);

};


class KeyviaItemIntSpanBoxValueWithLimit :public QItemDelegate
{

    Q_OBJECT
private:
    int iMaxValue;
    int iMinValue;
public:
    explicit KeyviaItemIntSpanBoxValueWithLimit(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;
public:
    void  setMaxValue(int iMax);
    void  setMinValue(int iMin);
    void  setRangeValue(int iMin,int iMax);

};



class KeyviaItemIntSpanBoxValue :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemIntSpanBoxValue(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};

class KeyviaItemText_EngergyValue :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemText_EngergyValue(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;
    void  setmax(double inputmax);
private:
    double max;
};
class KeyviaItemText2 :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemText2(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};

class KeyviaItemBtn :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemBtn(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent, QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

signals:
    void  pBtnClicked();
};

class KeyviaItemComboboxConfigRemoteControlAttribute :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemComboboxConfigRemoteControlAttribute(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};

class KeyviaItemComboboxOFF_ON :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemComboboxOFF_ON(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;
signals:
    void  exitFromKeyviaItemComboboxOFF_ONSignal(int row,int column) const;

};

class KeyviaItemComboboxYes_No :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemComboboxYes_No(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};
class KeyviaItemComboboxEnable_Disable :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemComboboxEnable_Disable(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};

class KeyviaItemComboboxAction_Alarm :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemComboboxAction_Alarm(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};
class global
{
public:
    global();
private:
    ScreenROT rot;
public:
    void  setRot(ScreenROT screenrot);
    ScreenROT getRot();
};

class KeyviaSettingZoneWidget: public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaSettingZoneWidget(QWidget *parent = 0);
private:
    QPushButton *button[16];
    long long zoneData;
    BYTE zoneDataByBit[16];
    QLabel *note;

protected:
    bool eventFilter(QObject *obj, QEvent *event);
public:
    void setzonedata(QString text);
public slots:
    void buttonPressed();
    void buttonSavePressed();
    void buttonCancelPressed();
signals:
    void SavePressedSignal(long long zoneData);
    void CancelPressedSignal();

};

class KeyviaSettingActionModeLineWidget: public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaSettingActionModeLineWidget(QWidget *parent = 0);
private:
    QPushButton *button[16];
    long long ActionMode;
    BYTE ActionModeByBit[16];
    QLabel *note;

public:
    void setActionModedata(QString text);
private slots:
    void buttonPressed();
    void buttonSavePressed();
    void buttonCancelPressed();
signals:
    void SavePressedSignal(long long zoneData);
    void CancelPressedSignal();
};

class KeyviaSwitchEaddrWidget: public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaSwitchEaddrWidget(QWidget *parent = 0);
private:
    QPushButton *button[4];
    BYTE         bDataBit[16];
    QLabel      *note;
};

class KeyviaPushButton: public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaPushButton(QWidget *parent = 0);
protected:
    bool eventFilter(QObject *obj, QEvent *event);
public:
    QPushButton *PushButton;
    void setText(bool enable,QString text);
    void setData(bool enable);
    bool readData();

private:
    QString enableText;
    QString disableText;
    QString stylestrUp;
    QString stylestrDown;
private slots:
    void pressedButtonSlot();
};



class KeyviaRemoteCloneWidget: public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaRemoteCloneWidget(QWidget *parent = 0);
    void refreshButtonText();
    void initProgressBarValue();
private:
    QPushButton *button[32];
    QProgressBar *ProgressBar[32];
    QProgressBar *fileProgressBar;
    QLabel    *fileProgressBarNote;
    QHBoxLayout *Layouts[6];

    QPushButton *pPreButton;
    QPushButton *pNextButton;
    QPushButton *pStartButton;
    QPushButton *pExitButton;

    long long ActionMode;
    int       iCurrentPage;

    QLabel    *note;

    QString stylestrDown;
    QString stylestrUP;
private slots:
    void refreshButtonHidenShow();
    void buttonPressed();
    void StartButtonPressed();
    void preButtonPressed();
    void NextButtonPressed();
    void ExitButtonPressed();
    void setProgressBarValue(int index,int value,bool color);
    void setCloneNoteString(QString str);
    void setFileProgressBarValue(int value,int max);
};


class KeyviavirtualPushButton: public QPushButton
{
    Q_OBJECT
public:
    explicit KeyviavirtualPushButton(QWidget *parent = 0);
public slots:
    void getInputMessage(input_event ev);
private:
    input_event ev_inner;
private slots:
    void emit_ev_siganl_slot();
signals:
    void ev_siganl(input_event);
};










typedef struct {
    char magic[2];       /* Magic number 0x1f8b */
    char method;         /* Compression method */
    char flags;          /* Flags (compression flags and
                                      decoding flags) */
    char mtime[4];       /* File modification time */
    char extra_flags;    /* Extra flags (not used) */
    char os;             /* Operating system */
    char extra[10];      /* Extra field (variable size) */
    char extra_len;      /* Extra field length (below) */
    char name[100];      /* Original file name (variable size) */
    char name_len;       /* Original file name length (below) */
    char comment[100];   /* Comment (variable size) */
    char comment_len;    /* Comment length (below) */
    char hcrc;           /* Header CRC (not used) */
    char data[100];      /* Compressed data block (variable size) */
    char data_len;       /* Compressed data block length (below) */
} gz_header;





#endif // GLOBAL_H
