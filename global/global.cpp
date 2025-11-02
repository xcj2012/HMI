#include "global.h"


//注册消息传递类
int TRxGZ = qRegisterMetaType<TRXMessage>("TRXMessage");
int transimitGZ = qRegisterMetaType<TFileTransmitMessage>("TFileTransmitMessage");
int wordGZ = qRegisterMetaType<WORD>("WORD");
int RelayMessageGZ = qRegisterMetaType<RelaySignals>("RelaySignals");
int input_eventGZ = qRegisterMetaType<input_event>("input_event");

QMutex Mutex;
QMutex HMILogMutex;
int runningflag;
bool isdcp3vld;
bool isdcp3rcm;
bool isdcp3v2;
ScreenROT screenrot;                  //记录旋转角度
TLanguageType currentLanguage;

bool  bTimeBeyond2037=false;

qint64 u64_KeyviaTimeBaseTaskCount=0;

//User class
TUserClass  currentUserType;
QString strMPUVersion;

int accessTimeRemain;
QString currentLogInName;
QString currentLogInPassWord;
bool bReadyRemoteAccess;

NetCTimePara netTimePara;
QTranslator * pTrans;
BYTE bHMI_FPGA_VER;
BYTE bHMI_PCB_VER;
BYTE bHMI_UBOOT_VER;
bool bComIsBusy;
bool bHaveGetVersion = false;
int  iTryTimesGetVersion = 0;
int  iMPUVersion=0;
QString  iMPUVersionStr="";
WORD wMPUParaConfCheck = 0xFFFF;
WORD wMPURelayDispCheck = 0xFFFF;
WORD wLocalParaConfCheck = 0xFFFF ;
WORD wLocalRelayDispCheck = 0xFFFF;
bool bHaveGetLicense = false;
bool bHaveGetDeviceType=false;
bool bLicenseRight = false;
BYTE bLicense[8] = {0,0,0,0,0,0,0,0};
bool bReady61850 = false;
bool bReady104 = false;
bool bReadyProfnet = false;
int  iReadyRedundancenetNet;
bool bReadyWeb = false;
bool bReadyUsb = false;
bool bReadyAO = false;
bool bReadySSD = false;
long long llredaysetting=0;
bool bIRIGBValid_Invalid = false;
WORD wLicenseProFunCount = 0;
BYTE bProFunStatues[6] = {0,0,0,0,0,0};

QByteArray encryptedKey;//远程克隆
RemoteCloneStruct uRemoteCloneSet;
RemoteCloneString sRemoteCloneString;

QList<QString>    sRemoteCloneStringList;

BYTE   timeZone = 80;//时区
bool   bUseSummerTime = false;//夏令时
BYTE  bSntpMode[4];  //sntp 模式
BYTE  bSntpIP1[4];   //sntp时钟服务器1
BYTE  bSntpIP2[4];   //sntp时钟服务器2
BYTE  bSntpIP3[4];   //sntp时钟服务器3

bool bHaveGetaActiveArea = false;
WORD wActiveArea; //当前定值区

QStringList sMimicNamesList; //接线图的名称列表
QString     strCurrentMimicName;
KeyviaLanguagesDataClass *languagelist;
QByteArray qByteArrayCurrentLanguage("", 5);

bool bHaveDownLoadDar;
bool bUartTest;
bool bKeysTest;

bool  bHaveGetUsersPassword;
char  admintUserPassword[9];
char  advancedUserPassword[9];
char  normalUserPassword[9];
//DB Translator
CDBTranslator g_dbTranslator;
BYTE dbTransatorBuf[0x7FFFF];

//uplaod or downlaod file data buffer and message
TFileTransmitMessage g_fileTransmitMessage;
BYTE  uploadFileData[0x5FFFFF];
BYTE  DownloadFileData[0xFFFFF];
BYTE  uploadFileDataFlag[0x5FFFFF];
QMutex pNetMutex;
char  ReadWaveDataName[32];

MiminQuickKey mimic_quick_key;
int  itransmit_file_to_usb_key=0;
int  LED_test_key=0;
bool bVisableLocalRemoteSwitch;
bool bVisableLocalRemoteLed;
bool bVisableTemputerl;
bool bVisableActiveGroup;
bool bVisableMimicOpConfirmCheckBox;
BYTE MPUVersion;
int  iLocal_Remote;
bool bGethmistatus;

bool     bGetStatusFromRecovery=false;

//link type
int iLinkType;
int iRemoteIPA;
int iRemoteIPB;
int iRemoteIPC;
int iRemoteIPD;
int iRemotePort;
int iLocalIPA;
int iLocalIPB;
int iLocalIPC;
int iLocalIPD;

bool disableWatchDog;

bool bHaveShowedMimic;
bool bShowMimic;
bool bShowTime=false;
bool bBackLightOff = false;
int  iTimeShowMimic;
int  iTimeBackLightOff;
int  iBackLightLeave;
bool isShowMessageFromReport;
QList<QString> urgentMessageList;
bool bOpenUpdatePage;
bool bDownloadDisturbance;
bool bleaveDisturbance;
bool isConnectToMpu;
bool bHaveGetLocalRemote;
bool bHaveSetNetConfig;

QList<HMILogTranslateStruct> sLogTranslateList;

bool bHaveGetControlModeLocalRemote;
int  iControlModeLocalRemote;

bool bRefreshLCDBackLightOffTimer;
QString     strCurrentModuleName;  //当前模块名称
QString     strCurrentDeviceName;   //当前设备名称
QString     strCurrentDeviceDir;    //当前设备路径
volatile TCommunicationType    communicationType;
volatile  bool    isConnectedToService;       //是否连接到服务器

QString dbLangFileName;

QStringList strList_communication_protocal;

QStringList strList_AI_AIRange_Type;
QStringList strList_AI_AIRange_Polarity;
QStringList strList_AI_AIMap_AI;
bool bAnalysisDispFile=false;

QStringList strList_Config_RC_Attribute;
QStringList strList_AO_ChannelRange_AIMap;
QStringList strList_AO_ChannelRange_Polarity;


QList<QObject *> noteboxList;

bool bSKipRefreshLCDBackLightOffOnce;


QList<CloneDataStruct>    sRemoteCloneParaList;

QList<bool *>       bRemoteCloneList;
QList<QByteArray>   bRemoteCloneDataList;
bool                bStartCloneData;
bool                bStartCloneDataTask;
bool                bStartRestorData;
bool                bStartRestorDataTask;
bool                bSwitchToRecovery;
CModuleObj *moduleobject;

QWidget * pKeyviaMainWindow;
QWidget * pKeyviaReport;
frmNum  * pNumWidget;
frmNum  * pNumPass;

int     iColorStyle=1;
int     SupperCapatitorNextTime=59;
QList<QString> SupperCapacitorList;
bool    bDebugMode=false;
bool    bStartTestReport=false;
bool    bsavefiletousb=false;
WORD    CheckNameDefineCrc=0;
WORD    CheckNameDefineCrcNew=0;
WORD    CheckParaConfCrcNew=0;
WORD    CheckRelayDispCrcNew=0;
WORD    CheckDBlangCrcNew=0;
TFileHead CheckNameDefineHead;
WORD    CheckwavedatafileCrc=0;

bool    Screentype=false;
WORD    wReportActionMax=0;
WORD    wReportAlarmMax=0;
WORD    wReportProtectionMax=0;

bool    stopRsponseKeyEvent=false;
bool    stopRsponseALLEvent=false;
bool    showPlotTest=false;
long    CheckNameDefineLastModifiedTime=0;
TFileHead parahead;
TFileHead relayhead;
bool      bUseNet;
bool      bSkipHMIQN;
bool      bSkipDBlang;
bool      bMainShow;
bool      bNameDefineIsExist;
bool      bInScreenShow;
bool      bUsenIndex;

QList<HMILogFileInfo>   HMILogFileInfoList;
QList<HMILogMessage>    HMILogFileMessageList;
bool      bHMILogFileInfoListRefresh;
bool      bStartHMIRefreshLogFileList;
bool      refreshHMILog;
//bool      refreshMPULog;

bool    bSysTimeFirstReady;


bool    bGetNamedefine;
bool    bStartGetNamedefine;

bool    bGetParaConf;
bool    bStartGetParaConf;

bool    bGetRelayDisp;
bool    bStartGetRelayDisp;

bool    bGetDBLang;
bool    bStartGetDBLang;

bool    bGetHMIQn;
bool    bStartGetHMIQn;

bool    bStartGetDisturbance;
int     iShowUpdatePageOnMain;

QList<TRXMessage> TXMessageList;
bool    bsendMessageToSerial;
bool    breadMessageFromSerial;
int     bGetProtectionErrorMessage=0;
QByteArray TXFrameData;
QString sLastFunction;


quint64  u64_SendMessageCount;
quint64  u64_SendMessageErrorCount;
quint64  u64_ReceivedMessageCount;
quint64  u64_ReceivedMessageErrorCount;

quint64  u64_SendMessageFrames;
quint64  u64_SendMessageErrorFrames;
quint64  u64_ReceivedMessageFrames;
quint64  u64_ReceivedMessageErrorFrames;
quint64  u64_ReceivedMessageMissBytes;

bool     bBoostMessageWhenTestUart;


bool     bSkipUploadNamedefine=false;
bool     bSkipUploadParaconf=false;
bool     bSkipUploadRelayDsip=false;

uint8_t CommunicationQuality[928] = {
    0x59, 0xCE, 0xB8, 0xF3, 0xA7, 0x3A, 0x1B, 0x7F, 0x76, 0xC7, 0x13, 0x05, 0x43, 0xD5, 0x51, 0xBC,
    0x39, 0xB8, 0x1B, 0xDA, 0xFE, 0xDD, 0xA9, 0x68, 0x0B, 0x7C, 0xED, 0x1C, 0xE1, 0x44, 0xC4, 0x45,
    0x29, 0x4F, 0x0A, 0x1F, 0x7A, 0x2F, 0xB0, 0xA0, 0x43, 0x5E, 0x3B, 0x9E, 0x31, 0x0A, 0x3F, 0xD0,
    0x78, 0x54, 0xD7, 0x0B, 0xE7, 0xA2, 0x27, 0x4B, 0xA1, 0x07, 0x4C, 0xDF, 0x6A, 0xD9, 0x78, 0xC5,
    0x66, 0xA7, 0x77, 0x0F, 0xB0, 0x61, 0xE3, 0x66, 0xA8, 0x12, 0xD7, 0x7D, 0x6A, 0x87, 0x4D, 0x09,
    0x3A, 0x1B, 0x88, 0x0B, 0x65, 0x19, 0xB2, 0x91, 0x67, 0xF8, 0x8C, 0xAF, 0xBC, 0x4F, 0xDA, 0x4D,
    0x4E, 0xBD, 0xEC, 0x22, 0xD3, 0xCB, 0x62, 0xE5, 0x89, 0xDA, 0xA0, 0x17, 0x2F, 0xAB, 0x07, 0xE3,
    0x25, 0x34, 0xD1, 0x09, 0x10, 0x20, 0x55, 0x41, 0x68, 0xCD, 0xE1, 0x91, 0x62, 0x22, 0x13, 0x0B,
    0x72, 0xFC, 0xC9, 0xD6, 0x06, 0xAF, 0x8F, 0x97, 0x9C, 0xB2, 0x44, 0x04, 0xD6, 0x95, 0x2C, 0xC1,
    0xB4, 0x4D, 0x4F, 0xD5, 0x8F, 0xD7, 0x4A, 0xC3, 0x88, 0x01, 0xF2, 0xB0, 0xFB, 0x15, 0x79, 0x13,
    0xB9, 0x54, 0x62, 0x51, 0xFA, 0x0D, 0x01, 0x57, 0xEC, 0x1A, 0xE2, 0x81, 0x48, 0xAA, 0x2F, 0x69,
    0x3A, 0x16, 0x8D, 0xE7, 0xA3, 0xA5, 0x03, 0xE8, 0x79, 0x96, 0xDB, 0x5C, 0x3E, 0x2E, 0x9C, 0xDB,
    0xDD, 0x35, 0xFD, 0xD8, 0xFA, 0x2E, 0x82, 0xE5, 0xD9, 0x95, 0x90, 0x70, 0x82, 0x92, 0xB9, 0x83,
    0xD7, 0x44, 0x0F, 0x58, 0x1E, 0x33, 0xA4, 0x62, 0x45, 0x92, 0x29, 0x87, 0x6C, 0x37, 0x3C, 0xC2,
    0xEB, 0x16, 0xDA, 0xDA, 0xE1, 0x9A, 0x12, 0x67, 0x14, 0x2C, 0x57, 0x56, 0x16, 0xB8, 0xA5, 0x9C,
    0x06, 0x8F, 0xCA, 0xE6, 0xE5, 0xEC, 0x87, 0x46, 0xC8, 0x7E, 0x61, 0xC9, 0xE5, 0xBF, 0x4F, 0x84,
    0x45, 0xF2, 0xA6, 0x67, 0x21, 0xA5, 0xE2, 0x65, 0x25, 0x69, 0xB4, 0x5A, 0x28, 0xCE, 0x02, 0xA7,
    0x90, 0xB5, 0xA8, 0x75, 0xF4, 0x05, 0xB6, 0x10, 0x35, 0x68, 0xF7, 0xDB, 0x18, 0x97, 0x7F, 0xC5,
    0x21, 0x4A, 0x87, 0x30, 0x3B, 0xDF, 0x59, 0x4A, 0xE5, 0x5D, 0x98, 0x4A, 0xF1, 0xC6, 0x94, 0xF9,
    0x96, 0xF5, 0x88, 0x87, 0xD8, 0xEE, 0xF3, 0x1D, 0x0F, 0xE2, 0xDA, 0x1E, 0x06, 0x57, 0xA8, 0x8E,
    0x08, 0x1E, 0x14, 0x8E, 0x4A, 0x20, 0x12, 0xE8, 0x06, 0x9B, 0x68, 0x18, 0x42, 0xDA, 0xD1, 0xCB,
    0x0E, 0x96, 0x3C, 0xC8, 0x35, 0x65, 0xB3, 0xB0, 0xAD, 0x02, 0x67, 0x14, 0x47, 0xD6, 0xDD, 0xC8,
    0x58, 0x75, 0xD7, 0x7D, 0x79, 0x03, 0xDB, 0xF2, 0x08, 0xBA, 0x7E, 0xD6, 0x78, 0x07, 0xE8, 0x3B,
    0xBB, 0xDF, 0x89, 0x86, 0xBF, 0x64, 0x1F, 0x70, 0xC0, 0xE0, 0x70, 0xE2, 0x87, 0xB4, 0x65, 0xC5,
    0x43, 0x5A, 0xD3, 0x1E, 0x88, 0x67, 0xB6, 0x03, 0xC2, 0x57, 0xA5, 0x41, 0x8A, 0x89, 0xB5, 0x49,
    0xBD, 0x1D, 0xA9, 0xB2, 0xC1, 0x2E, 0x10, 0x68, 0x46, 0x9B, 0x3E, 0x57, 0x86, 0xD5, 0x36, 0xB7,
    0xCF, 0x5C, 0xFB, 0xB4, 0xCD, 0x6F, 0x5B, 0x15, 0xDF, 0x11, 0x20, 0xB2, 0x81, 0xE7, 0x4E, 0xDC,
    0x82, 0xA0, 0x4B, 0x64, 0x1B, 0xC6, 0x1A, 0x04, 0x14, 0xD4, 0x8B, 0x5F, 0x15, 0x5D, 0x7F, 0x35,
    0x56, 0x8E, 0x38, 0x27, 0xAF, 0x83, 0xB3, 0x87, 0xDF, 0x8B, 0xA3, 0x2D, 0x7B, 0x6A, 0x79, 0x3D,
    0xCE, 0xBD, 0x11, 0xD3, 0x3D, 0xF7, 0x81, 0x18, 0x52, 0x32, 0x86, 0x8C, 0x1E, 0xB5, 0xA3, 0xBB,
    0x05, 0x06, 0x64, 0x83, 0x2B, 0xCD, 0xDE, 0xA1, 0x94, 0x6E, 0xD7, 0x55, 0xA8, 0x1D, 0x32, 0x98,
    0x3A, 0x4E, 0x90, 0x60, 0x2E, 0xCF, 0x3D, 0x59, 0x7F, 0x5D, 0x52, 0x98, 0x1A, 0x0E, 0xB5, 0xA9,
    0x59, 0xCE, 0xB8, 0xF3, 0xA7, 0x3A, 0x1B, 0x7F, 0x76, 0xC7, 0x13, 0x05, 0x43, 0xD5, 0x51, 0xBC,
    0x39, 0xB8, 0x1B, 0xDA, 0xFE, 0xDD, 0xA9, 0x68, 0x0B, 0x7C, 0xED, 0x1C, 0xE1, 0x44, 0xC4, 0x45,
    0x29, 0x4F, 0x0A, 0x1F, 0x7A, 0x2F, 0xB0, 0xA0, 0x43, 0x5E, 0x3B, 0x9E, 0x31, 0x0A, 0x3F, 0xD0,
    0x78, 0x54, 0xD7, 0x0B, 0xE7, 0xA2, 0x27, 0x4B, 0xA1, 0x07, 0x4C, 0xDF, 0x6A, 0xD9, 0x78, 0xC5,
    0x66, 0xA7, 0x77, 0x0F, 0xB0, 0x61, 0xE3, 0x66, 0xA8, 0x12, 0xD7, 0x7D, 0x6A, 0x87, 0x4D, 0x09,
    0x3A, 0x1B, 0x88, 0x0B, 0x65, 0x19, 0xB2, 0x91, 0x67, 0xF8, 0x8C, 0xAF, 0xBC, 0x4F, 0xDA, 0x4D,
    0x4E, 0xBD, 0xEC, 0x22, 0xD3, 0xCB, 0x62, 0xE5, 0x89, 0xDA, 0xA0, 0x17, 0x2F, 0xAB, 0x07, 0xE3,
    0x25, 0x34, 0xD1, 0x09, 0x10, 0x20, 0x55, 0x41, 0x68, 0xCD, 0xE1, 0x91, 0x62, 0x22, 0x13, 0x0B,
    0x72, 0xFC, 0xC9, 0xD6, 0x06, 0xAF, 0x8F, 0x97, 0x9C, 0xB2, 0x44, 0x04, 0xD6, 0x95, 0x2C, 0xC1,
    0xB4, 0x4D, 0x4F, 0xD5, 0x8F, 0xD7, 0x4A, 0xC3, 0x88, 0x01, 0xF2, 0xB0, 0xFB, 0x15, 0x79, 0x13,
    0xB9, 0x54, 0x62, 0x51, 0xFA, 0x0D, 0x01, 0x57, 0xEC, 0x1A, 0xE2, 0x81, 0x48, 0xAA, 0x2F, 0x69,
    0x3A, 0x16, 0x8D, 0xE7, 0xA3, 0xA5, 0x03, 0xE8, 0x79, 0x96, 0xDB, 0x5C, 0x3E, 0x2E, 0x9C, 0xDB,
    0xDD, 0x35, 0xFD, 0xD8, 0xFA, 0x2E, 0x82, 0xE5, 0xD9, 0x95, 0x90, 0x70, 0x82, 0x92, 0xB9, 0x83,
    0xD7, 0x44, 0x0F, 0x58, 0x1E, 0x33, 0xA4, 0x62, 0x45, 0x92, 0x29, 0x87, 0x6C, 0x37, 0x3C, 0xC2,
    0xEB, 0x16, 0xDA, 0xDA, 0xE1, 0x9A, 0x12, 0x67, 0x14, 0x2C, 0x57, 0x56, 0x16, 0xB8, 0xA5, 0x9C,
    0x06, 0x8F, 0xCA, 0xE6, 0xE5, 0xEC, 0x87, 0x46, 0xC8, 0x7E, 0x61, 0xC9, 0xE5, 0xBF, 0x4F, 0x84,
    0x45, 0xF2, 0xA6, 0x67, 0x21, 0xA5, 0xE2, 0x65, 0x25, 0x69, 0xB4, 0x5A, 0x28, 0xCE, 0x02, 0xA7,
    0x90, 0xB5, 0xA8, 0x75, 0xF4, 0x05, 0xB6, 0x10, 0x35, 0x68, 0xF7, 0xDB, 0x18, 0x97, 0x7F, 0xC5,
    0x21, 0x4A, 0x87, 0x30, 0x3B, 0xDF, 0x59, 0x4A, 0xE5, 0x5D, 0x98, 0x4A, 0xF1, 0xC6, 0x94, 0xF9,
    0x96, 0xF5, 0x88, 0x87, 0xD8, 0xEE, 0xF3, 0x1D, 0x0F, 0xE2, 0xDA, 0x1E, 0x06, 0x57, 0xA8, 0x8E,
    0x08, 0x1E, 0x14, 0x8E, 0x4A, 0x20, 0x12, 0xE8, 0x06, 0x9B, 0x68, 0x18, 0x42, 0xDA, 0xD1, 0xCB,
    0x0E, 0x96, 0x3C, 0xC8, 0x35, 0x65, 0xB3, 0xB0, 0xAD, 0x02, 0x67, 0x14, 0x47, 0xD6, 0xDD, 0xC8,
    0x58, 0x75, 0xD7, 0x7D, 0x79, 0x03, 0xDB, 0xF2, 0x08, 0xBA, 0x7E, 0xD6, 0x78, 0x07, 0xE8, 0x3B,
    0xBB, 0xDF, 0x89, 0x86, 0xBF, 0x64, 0x1F, 0x70, 0xC0, 0xE0, 0x70, 0xE2, 0x87, 0xB4, 0x65, 0xC5,
    0x43, 0x5A, 0xD3, 0x1E, 0x88, 0x67, 0xB6, 0x03, 0xC2, 0x57, 0xA5, 0x41, 0x8A, 0x89, 0xB5, 0x49,
    0xBD, 0x1D, 0xA9, 0xB2, 0xC1, 0x2E, 0x10, 0x68, 0x46, 0x9B, 0x3E, 0x57, 0x86, 0xD5, 0x36, 0xB7
};

QKeyEvent keyPressF1(QEvent::KeyPress, Qt::Key_F1, Qt::NoModifier);
QKeyEvent keyPressF2(QEvent::KeyPress, Qt::Key_F2, Qt::NoModifier);
QKeyEvent keyPressF3(QEvent::KeyPress, Qt::Key_F3, Qt::NoModifier);
QKeyEvent keyPressF4(QEvent::KeyPress, Qt::Key_F4, Qt::NoModifier);
QKeyEvent keyPressUP(QEvent::KeyPress, Qt::Key_Up, Qt::NoModifier);
QKeyEvent keyPressDOWN(QEvent::KeyPress, Qt::Key_Down, Qt::NoModifier);
QKeyEvent keyPressLEFT(QEvent::KeyPress, Qt::Key_Left, Qt::NoModifier);
QKeyEvent keyPressRIGHT(QEvent::KeyPress, Qt::Key_Right, Qt::NoModifier);
QKeyEvent keyPressENTER(QEvent::KeyPress, Qt::Key_Enter, Qt::NoModifier);
QKeyEvent keyPressBACK(QEvent::KeyPress, Qt::Key_Backspace, Qt::NoModifier);
QKeyEvent keyPressTAB(QEvent::KeyPress, Qt::Key_Tab, Qt::NoModifier);
QKeyEvent keyPressCHANNELUP(QEvent::KeyPress, Qt::Key_ChannelUp, Qt::NoModifier);
QKeyEvent keyPressCHANNELDOWN(QEvent::KeyPress, Qt::Key_ChannelDown, Qt::NoModifier);


KeyviaTransparentBackupStruct TransparentBackupFiles;

/**************************************************************
 函数名称:LPC校验
 输入:
        origianlValue    :陪码(0或0xFF)
        data         :要校验的数据的起始地址
        dataSize     :要校验的数据的个数
输出:LPC校验结果
功能: 标准LPC校验算法
**************************************************************/


QString GetCorrectUnicode(const QByteArray &ba)
{
    QTextCodec::ConverterState state;
    QTextCodec *codec=QTextCodec::codecForName("UTF-8");
    QString text = codec->toUnicode(ba.constData(),ba.size(),&state);
    if(state.invalidChars > 0)
    {
        text = QTextCodec::codecForName("GBK")->toUnicode(ba);
    }
    else
    {
        text = ba;
    }
    return text;
}
QString loadQStringDateFromGBK(const char *gbksource)
{
    QTextCodec *codec=QTextCodec::codecForName("GB2312");
    QString str=codec->toUnicode(gbksource,strlen(gbksource));
    return str;
}
QString loadQStringDateFromGBK(const char *gbksource ,int count)
{
    QTextCodec *codec=QTextCodec::codecForName("GB2312");
    QString str=codec->toUnicode(gbksource,count);
    return str;
}
QString loadQStringDateFromUTF8(const char *gbksource)
{
    //    KeyviaDebug() << "load loadQStringDateFromUTF8";
    QTextCodec *codec=QTextCodec::codecForName("UTF8");
    QString str=codec->toUnicode(gbksource,strlen(gbksource));
    return str;
}
QString loadQStringDateFromUTF8(const char *gbksource ,int count)
{
    QTextCodec *codec=QTextCodec::codecForName("UTF8");
    QString str=codec->toUnicode(gbksource,count);
    return str;
}


float _ConvertFloat(float fIn)
{
    BYTE	*pTemp,byTemp;

    pTemp = (BYTE *)&fIn;

    byTemp = pTemp[0];
    pTemp[0] = pTemp[3];
    pTemp[3] = byTemp;

    byTemp = pTemp[1];
    pTemp[1] = pTemp[2];
    pTemp[2] = byTemp;

    return *(float *)pTemp;
}
DWORD _ConvertDword(DWORD fIn)
{
    BYTE	*pTemp,byTemp;

    pTemp = (BYTE *)&fIn;

    byTemp = pTemp[0];
    pTemp[0] = pTemp[3];
    pTemp[3] = byTemp;

    byTemp = pTemp[1];
    pTemp[1] = pTemp[2];
    pTemp[2] = byTemp;

    return *(DWORD *)pTemp;
}
WORD _ConvertWord(WORD fIn)
{
    BYTE	*pTemp,byTemp;

    pTemp = (BYTE *)&fIn;

    byTemp = pTemp[0];
    pTemp[0] = pTemp[1];
    pTemp[1] = byTemp;
    return *(WORD *)pTemp;
}
//char * GBKToUTF8(const std::string& strGBK)
//{
//      WCHAR * str1;

//    int n = MultiByteToWideChar(936  , 0, strGBK.c_str(), -1, NULL, 0);
//    str1 = new WCHAR[n];
//    MultiByteToWideChar(936  , 0, strGBK.c_str(), -1, str1, n);
//    n = WideCharToMultiByte(CP_UTF8, 0, str1, -1, NULL, 0, NULL, NULL);
//    char * str2 = new char[n];
//    WideCharToMultiByte(CP_UTF8, 0, str1, -1, str2, n, NULL, NULL);
//    return str2;
//}
//char * GBKToUTF8(const std::string& strGBK)
//{
//      WCHAR * str1;

//      setlocale(LC_ALL,"zh_CN.GB18030");
//    //int n = MultiByteToWideChar(936  , 0, strGBK.c_str(), -1, NULL, 0);

//    int n =  mbstowcs(str1, strGBK.c_str(),20);
//    str1 = new WCHAR[n];
//    mbstowcs(str1, strGBK.c_str(),n);
//    //n = WideCharToMultiByte(CP_UTF8, 0, str1, -1, NULL, 0, NULL, NULL);
//    char * str2 = new char[n];
//    n = wcstombs(str2,str1,20);

//    wcstombs(str2,str1,n);
//    return str2;
//}
//密码加密算法
/*密码共8个字节
  每个字节的相同位置bit组成一个字节(顺序为从低到高)
  例如 密码为 12345678
    0 0011 0000
    1 0011 0001
    2 0011 0010
    3 0011 0011
    4 0011 0100
    5 0011 0101
    6 0011 0110
    7 0011 0111

    密文为
    1010 1010
    0110 0110
    0001 1110
    1111 1111
    1111 1111
    0000 0000
    0000 0000
*/
void  encodePassword(char *password, char *code, int size)
{
    memset(code, 0, size);
    for(int i = 0; i < size; i++)
    {
        for(int j = 0; j < 8; j++)
        {
            code[i] |= (((password[j]>>i)&0x01) << j);
        }
    }
    code[8] = '\0';
}

//密码解密算法
void  decodingPassword(char *code, char *password, int size)
{
    memset(password, 0, size);
    for(int i = 0; i < size; i++)
    {
        for(int j = 0; j < 8; j++)
        {
            password[j] |= (((code[i]>>j)&0x01) << i);
        }
    }
}

quint8 LPC(quint8* data, quint16 dataSize, quint8 origianlValue)
{
    register quint32 i;
    register quint8 result = origianlValue;

    for(i = 0; i < dataSize; i++)
        result ^= data[i];

    return result;
}

//提示框
int NoteBox(QString title, QString context,QWidget *parent, QMessageBox::Icon icon, QMessageBox::StandardButtons buttons)
{
    (void)icon;
    (void)buttons;
    //return QMessageBox::critical(parent, title, context, buttons);
    //return QMessageBox::information(NULL, title, context, buttons);


    QMessageBox *infoNote = new QMessageBox(QMessageBox::Information,title,context,QMessageBox::Close,parent);


    ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(infoNote);



    infoNote->setButtonText(QMessageBox::Close,QObject::tr("Close"));

#ifdef Q_OS_LINUX
    infoNote->setStyleSheet("QPushButton{border-width:2px;height:35px;}"
                            "QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    infoNote->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif


    infoNote->show();



    return 0;
}

int NoteBoxDeleteLater(QString title, QString context,QWidget *parent, QMessageBox::Icon icon, QMessageBox::StandardButtons buttons)
{
    (void)icon;
    (void)buttons;
    //return QMessageBox::critical(parent, title, context, buttons);
    //return QMessageBox::information(NULL, title, context, buttons);

    QMessageBox *infoNote = new QMessageBox(QMessageBox::Information,title,context,QMessageBox::Close,parent);
    infoNote->setButtonText(QMessageBox::Close,QObject::tr("Close"));


    ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(infoNote);

#ifdef Q_OS_LINUX
    infoNote->setStyleSheet("QPushButton{border-width:2px;height:35px;}"
                            "QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    infoNote->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif


    infoNote->show();


     QTimer::singleShot(3000,infoNote,SLOT(close()));

    return 0;
}

int ConfirmNoteBox(QString title, QString context,QWidget *parent, QMessageBox::Icon icon, QMessageBox::StandardButtons buttons)
{
    (void)icon;
    return QMessageBox::critical(parent, title, context, buttons);
    //return QMessageBox::information(NULL, title, context, buttons);
}
int NoteBox2( QString context,QWidget* parent)
{

    KeyviaNoteBox *notebox = new KeyviaNoteBox(parent);
    notebox->setGeometry(40,200,300,150);
    notebox->setText(context);
    notebox->show();
    return -1;
}

int NoteBox3(QString cfgname,int type, QString context,QWidget* parent)
{

    KeyviaNoteBox2 *notebox = new KeyviaNoteBox2(parent);

    notebox->initImages(cfgname,type);
    notebox->setGeometry(250,0,200,250);
    notebox->setText(context);
    notebox->show();
    return -1;

}
KeyviaPassWordInput * PassWdConform(QWidget* parent)
{
    KeyviaPassWordInput *notebox = new KeyviaPassWordInput(parent);
    notebox->setGeometry(40,200,300,150);
    notebox->show();
    return notebox;
}
// CRC校验
WORD CheckSum(BYTE* pData, DWORD length)
{
    WORD wResult = 0x55AA;

    if(pData == NULL)
        return 0;
    for(DWORD i = 0; i< length; i++)
        wResult += pData[i];

    return ~wResult;
}

//QByteArray 转int（） 直接转化
int bytesToInt(QByteArray bytes)
{
    int addr = bytes[0] & 0x000000FF;
    addr |= ((bytes[1] << 8) & 0x0000FF00);
    addr |= ((bytes[2] << 16) & 0x00FF0000);
    addr |= ((bytes[3] << 24) & 0xFF000000);

    return addr;
}

//int转QByteArray
QByteArray  intToByte(int number)
{
    QByteArray abyte0;
    abyte0.resize(4);
    abyte0[0] = (uchar)  (0x000000ff & number);
    abyte0[1] = (uchar) ((0x0000ff00 & number) >> 8);
    abyte0[2] = (uchar) ((0x00ff0000 & number) >> 16);
    abyte0[3] = (uchar) ((0xff000000 & number) >> 24);
    return abyte0;
}

//float转QByteArray
QByteArray  floatToByte(float value)
{
    //  DWORD dwTemp;
    //   dwTemp =*(DWORD*)&value;

    DWORD *valuetemp;
    valuetemp=(DWORD*)&value;


    return dwordToByte(*valuetemp);
}

//DWORD转QByteArray
QByteArray  dwordToByte(DWORD value)
{
    QByteArray abyte0;
    abyte0.resize(4);
    abyte0[0] = (uchar)  (0x000000ff & value);
    abyte0[1] = (uchar) ((0x0000ff00 & value) >> 8);
    abyte0[2] = (uchar) ((0x00ff0000 & value) >> 16);
    abyte0[3] = (uchar) ((0xff000000 & value) >> 24);
    return abyte0;
}

DWORD  wordToDword(WORD LOValue, WORD HIValue)
{
    DWORD result;
    DWORD dwLO, dwHI;
    dwLO = ((DWORD)LOValue)&0x0000FFFF;
    dwHI = (((DWORD)HIValue)<<16)&0xFFFF0000;
    result = dwHI|dwLO;
    return result;
}

//long to BYTE
QByteArray  longToByte(long value)
{
    QByteArray abyte0;
    abyte0.resize(4);
    abyte0[0] = (char)  (0x000000ff & value);
    abyte0[1] = (char) ((0x0000ff00 & value) >> 8);
    abyte0[2] = (char) ((0x00ff0000 & value) >> 16);
    abyte0[3] = (char) ((0xff000000 & value) >> 24);
    return abyte0;
}

QByteArray  wordToByte(WORD value)
{
    QByteArray abyte0;
    abyte0.resize(2);
    abyte0[0] = (uchar)  (0x00ff & value);
    abyte0[1] = (uchar) ((0xff00 & value) >> 8);
    return abyte0;
}

DWORD ReversDWord(DWORD dwSource, bool bIsRevers)
{
    if (!bIsRevers)
        return dwSource;

    DWORD by1,by2,by3,by4;
    DWORD dw;
    by1 = ((0xFF000000&dwSource)>>24)&0x000000FF;
    by2 = ((0x00FF0000&dwSource)>>8)&0x0000FF00;
    by3 = ((0x0000FF00&dwSource)<<8)&0x00FF0000;
    by4 = ((0x000000FF&dwSource)<<24)&0xFF000000;
    dw = by4|by3|by2|by1;

    return dw;
}

float Reversfloat(float fSource, bool bIsRevers)
{
    if (!bIsRevers)
        return fSource;

    DWORD dw;
    float * f;
    f = &fSource;

    DWORD *fSourcetemp;
    fSourcetemp=(DWORD*)&fSource;


    dw = ReversDWord(*fSourcetemp, bIsRevers);
    f = (float*)&dw;
    return *f;
}

//获得时间字符串  根据数据
QString GetTimeStringFormData(char *data, int size)
{
    (void)size;
    quint64  allTime = 0;
    QDateTime  dataTime;
    QString timeString;
    int msec;


    WORD highTime = MAKEWORD(data[4], data[5]);
    DWORD lowTime = MAKEDWORD(MAKEWORD(data[0], data[1]), MAKEWORD(data[2], data[3]));

    allTime = highTime;
    allTime <<= 32;
    allTime += lowTime;

    if(allTime == 0)
    {
        timeString="NULL";
        return timeString;
    }

    //allTime -=  8*3600*1000;     //与格林时间相差8小时

    dataTime.setMSecsSinceEpoch(allTime);
    timeString =  dataTime.toString("yyyy/MM/dd hh:mm:ss:");
    msec = dataTime.time().msec();
    timeString += QString::number(msec, 10);

    return timeString;
}

//判读该版本是否为KF65系列
bool  isKF65Device(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(4);

    if (shortName == "KF65")
        return true;
    else
        return false;
}

//判读该版本是否为KF13系列
bool  isKF13Device(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(4);

    if (shortName == "KF13")
        return true;
    else
        return false;
}

//判读该版本是否为KF1300
bool  isKF1300Device(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(6);

    if (shortName == "KF1300")
        return true;
    else
        return false;
}

//判读该版本是否为KF6571
bool  isKF6571Device(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(6);

    if (shortName == "KF6571")
        return true;
    else
        return false;
}

//判读该版本是否为KF1305
bool  isKF1305Device(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(6);

    if (shortName == "KF1305")
        return true;
    else
        return false;
}
void     sleep(int sec)
{
    QTime t;
    t.start();
    while(t.elapsed()<sec)
        QCoreApplication::processEvents();
}
KeyviaCenterModel::KeyviaCenterModel(QObject *parent)
    :QStandardItemModel(parent)
{
    Column_AlignLeft_list.clear();

}
KeyviaCenterModel::KeyviaCenterModel(int row ,int column,QObject *parent)
    :QStandardItemModel(parent)
{
    (void)row;
    (void)column;
    Column_AlignLeft_list.clear();
}
void   KeyviaCenterModel::addAlignLeftColumn(int column)
{
    //添加列
    Column_AlignLeft_list.append(column);
}
void   KeyviaCenterModel::delAlignLeftColumn(int column)
{
    //删除列
    while(Column_AlignLeft_list.removeOne(column))
    {

    }
}
void   KeyviaCenterModel::clearMarkLine()
{
    //清理待标记的列表
    while(MarkLineRowList.length()>0)
    {
        QModelIndex s;
        s=index(MarkLineRowList.at(0),MarkLineColumnList.at(0));

        MarkLineRowList.removeFirst();
        MarkLineColumnList.removeFirst();

        if(MarkLineRowList.at(0)>rowCount())
            return;

        data(s,Qt::BackgroundColorRole);

    }
}
void   KeyviaCenterModel::clearMarkLine(int row,int column)
{
    //清理待标记的列表
    for(int i=0;i<MarkLineRowList.length();i++)
    {

        if((MarkLineRowList.at(i)==row)&&(MarkLineColumnList.at(i)==column))
        {
            MarkLineRowList.removeAt(i);
            MarkLineColumnList.removeAt(i);

            QModelIndex s;
            s=index(row,column);

            if(row>rowCount())
                return;

            data(s,Qt::BackgroundColorRole);
            return;
        }
    }

}

void   KeyviaCenterModel::addMarkLine(int row,int column)
{

    //添加待标记的列表
    for(int i=0;i<MarkLineRowList.length();i++)
    {
        if((MarkLineRowList.at(i)==row)&&(MarkLineColumnList.at(i)==column))
        {
            return;
        }
    }

    MarkLineRowList.append(row);
    MarkLineColumnList.append(column);

    if(row>rowCount())
        return;

    //更新颜色
    QModelIndex s;
    s=index(row,column);
    data(s,Qt::BackgroundColorRole);
}

QVariant KeyviaCenterModel::data(const QModelIndex &index,int role ) const
{
    //主要用来更改颜色
    QVariant value = QStandardItemModel::data(index,role);

    if(Qt::TextAlignmentRole == role)
    {
        value = (Qt::AlignCenter);
        for(int i = 0 ; i < Column_AlignLeft_list.length();i++)
        {
            if(index.column() == Column_AlignLeft_list.at(i))
            {
                value = (int)(Qt::AlignLeft)|(Qt::AlignVCenter);
            }
            else
            {
            }
        }
    }
    else if(Qt::BackgroundColorRole == role)
    {
        //data(s,Qt::BackgroundColorRole);这行在这里处理，读取MarkLineRowList，更改颜色

        bool bMark=false;

        for(int i=0;i<MarkLineRowList.length();i++)
        {
            if((MarkLineRowList.at(i)==index.row())&&(MarkLineColumnList.at(i)==index.column()))
            {
                bMark=true;
                break;
            }
        }

        if(bMark)
            value = QColor(50,200,50);
        else if(index.row()%2 == 0)
            value = QColor(255,255,255);
        else if(index.row()%2 == 1)
            value = QColor(230,230,230);
    }

    return value;
}

KeyviaItemText::KeyviaItemText(QObject *parent)
    :QItemDelegate(parent)
{

}

QWidget * KeyviaItemText::createEditor(QWidget *parent, QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)option;
    (void)index;
    QLineEdit *editor = new QLineEdit(parent);
    editor->setText("mytext");
    editor->installEventFilter((MainWindow *)pKeyviaMainWindow);
    return editor;
}
void  KeyviaItemText::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString  text = index.model()->data(index,Qt::EditRole).toString();
    QLineEdit *lineEdit = static_cast<QLineEdit*>(editor);
    lineEdit->setText(text);
    //lineEdit->setText("text");
}
void  KeyviaItemText::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    QLineEdit  *LineEdit = static_cast<QLineEdit*>(editor);
    QString text = LineEdit->text();
    //QString text = "LineEdit->text()";

    model->setData(index,text,Qt::EditRole);
}
void  KeyviaItemText::updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    editor->setGeometry(option.rect);
}


KeyviaItemCustomForGroupSetting::KeyviaItemCustomForGroupSetting(QObject *parent )
    :QItemDelegate(parent)
{

    thisparent = parent;
    dMaxValue = 1000000;
    dMinValue = -1000000;
    idecimal = 2;
}
void  KeyviaItemCustomForGroupSetting::setMaxValue(double dMax)
{
    dMaxValue = dMax;
}
void  KeyviaItemCustomForGroupSetting::setMinValue(double dMin)
{
    dMinValue = dMin;
}
void  KeyviaItemCustomForGroupSetting::setRangeValue(double dMin,double dMax,int decimal)
{
    dMinValue = dMin;
    dMaxValue = dMax;
    idecimal = decimal;
}
void  KeyviaItemCustomForGroupSetting::setDecimal(int decimal)
{
    (void)decimal;

    idecimal = 2;
}
QWidget * KeyviaItemCustomForGroupSetting::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                        const QModelIndex &index) const
{
    (void)option;
    //pNumWidget->showforwardback();
    //int row = ((KeyviaSettings3Widget *) parent)->comsetwidget->currentIndex().row();
    int row = index.row();
    if(row < 0)
        row = 0;

    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        enable=true;
    else
    {
        if(iMPUVersion>=10118)
            enable=true;
    }


    if(enable)
    {
        if(((MyTabItem3Widget *)(thisparent))->bFunctionFrameOvercurrent1||((MyTabItem3Widget *)(thisparent))->bFunctionFrameOvercurrent2)
        {
            if(((MyTabItem3Widget *)(thisparent))->zoneEnableLine==row)
            {
                emit ((MyTabItem3Widget *)(thisparent))->zoneEnableSignal();
            }
            else if(((MyTabItem3Widget *)(thisparent))->ActionModeLine==row)
            {
                emit ((MyTabItem3Widget *)(thisparent))->ActionModeSignal();
            }
        }
    }

    int lDec = ((MyTabItem3Widget *)(thisparent))->m_ModelAttributeT->item(row,5)->text().toInt();
    double dMinValuetemp= ((MyTabItem3Widget *)(thisparent))->m_ModelAttributeT->item(row,3)->text().toDouble();

    double dTempDec = 1;
    for(int i = 0 ; i < lDec; i ++)
    {
        dTempDec *=0.1;
    }

    KeyviaDoubleSpinBox *editor2 = new KeyviaDoubleSpinBox(parent);

    if(Screentype)
        editor2->setButtonSymbols(QAbstractSpinBox::NoButtons);

    editor2->installEventFilter((MainWindow *)pKeyviaMainWindow);

    int MaxTemp;
    int MinTemp;
    MaxTemp=2147483647;
    if(dMinValuetemp<0)
    {
        MinTemp=-2147483647;
    }
    else
    {
        MinTemp=0;
    }
    editor2->setRange(MinTemp,MaxTemp);

    editor2->setDecimals(lDec);

    return editor2;
}

void  KeyviaItemCustomForGroupSetting::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString  text = index.model()->data(index,Qt::EditRole).toString();

    KeyviaDoubleSpinBox *editor2 = static_cast<KeyviaDoubleSpinBox*>(editor);
    editor2->setValue(text.toDouble());

    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        enable=true;
    else
    {
        if(iMPUVersion>=10118)
            enable=true;
    }


    if(enable)
    {
        if(((MyTabItem3Widget *)(thisparent))->bFunctionFrameOvercurrent1||((MyTabItem3Widget *)(thisparent))->bFunctionFrameOvercurrent2)
        {
            int row = index.row();
            if(row < 0)
                row = 0;

            if(((MyTabItem3Widget *)(thisparent))->zoneEnableLine==row)
            {
                emit ((MyTabItem3Widget *)(thisparent))->zoneSet->setzonedata(text);
            }
            if(((MyTabItem3Widget *)(thisparent))->ActionModeLine==row)
            {
                emit ((MyTabItem3Widget *)(thisparent))->ActionMode->setActionModedata(text);

            }
        }
    }

}
void  KeyviaItemCustomForGroupSetting::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    //pNumWidget->hideforwardback();
    KeyviaDoubleSpinBox *editor2 = static_cast<KeyviaDoubleSpinBox*>(editor);
    QString text = QString::number(editor2->value());

    double textValue;
    int row = index.row();
    if(row < 0)
        row = 0;
    double dMaxValuetemp = ((MyTabItem3Widget *)(thisparent))->m_ModelAttributeT->item(row,4)->text().toDouble();
    double dMinValuetemp= ((MyTabItem3Widget *)(thisparent))->m_ModelAttributeT->item(row,3)->text().toDouble();

    textValue=text.toDouble();

    if(textValue<dMinValuetemp)
    {
        text = QString::number(dMinValuetemp);
        model->setData(index,text,Qt::EditRole);
        return;
    }
    if(textValue>dMaxValuetemp)
    {
        text = QString::number(dMaxValuetemp);
        model->setData(index,text,Qt::EditRole);
        return;
    }

    model->setData(index,text,Qt::EditRole);
}
void  KeyviaItemCustomForGroupSetting::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    editor->setGeometry(option.rect);
}




KeyviaItemCustomForGeneralSetting::KeyviaItemCustomForGeneralSetting(QObject *parent )
    :QItemDelegate(parent)
{

    thisparent=parent;
    dMaxValue = 1000000;
    dMinValue = -1000000;
    idecimal = 2;
}
void  KeyviaItemCustomForGeneralSetting::setMaxValue(double dMax)
{
    dMaxValue = dMax;
}
void  KeyviaItemCustomForGeneralSetting::setMinValue(double dMin)
{
    dMinValue = dMin;
}
void  KeyviaItemCustomForGeneralSetting::setRangeValue(double dMin,double dMax,int decimal)
{
    dMinValue = dMin;
    dMaxValue = dMax;
    idecimal = decimal;
}
void  KeyviaItemCustomForGeneralSetting::setDecimal(int decimal)
{
    (void)decimal;
    idecimal = 2;
}
QWidget * KeyviaItemCustomForGeneralSetting::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                          const QModelIndex &index) const
{
    (void)option;

    int row = index.row();
    if(row < 0)
        row = 0;

    int lDec = (int)(moduleobject->KF130_publicSETList.at(row).wDec);
    double dMinValuetemp= (double)(moduleobject->KF130_publicSETList.at(row).fMinValue);
    double dTempDec = 1;
    for(int i = 0 ; i < lDec; i ++)
    {
        dTempDec *=0.1;
    }

    KeyviaDoubleSpinBox *editor2 = new KeyviaDoubleSpinBox(parent);

    if(Screentype)
        editor2->setButtonSymbols(QAbstractSpinBox::NoButtons);

    editor2->installEventFilter((MainWindow *)pKeyviaMainWindow);
    int MaxTemp;
    int MinTemp;
    MaxTemp=2147483647;
    if(dMinValuetemp<0)
    {
        MinTemp=-2147483647;
    }
    else
    {
        MinTemp=0;
    }
    editor2->setRange(MinTemp,MaxTemp);

    editor2->setDecimals(lDec);

    return editor2;
}

void  KeyviaItemCustomForGeneralSetting::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString text = index.model()->data(index,Qt::EditRole).toString();

    KeyviaDoubleSpinBox *editor2 = static_cast<KeyviaDoubleSpinBox*>(editor);


    editor2->setValue(text.toDouble());

}
void  KeyviaItemCustomForGeneralSetting::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{
    int row = index.row();
    if(row < 0)
        row = 0;

    int lDec = (int)(moduleobject->KF130_publicSETList.at(row).wDec);



    double dMaxValuetemp = ((KeyviaSettings3Widget *)(thisparent))->m_Model->item(row,6)->text().toDouble();
    double dMinValuetemp= ((KeyviaSettings3Widget *)(thisparent))->m_Model->item(row,5)->text().toDouble();

    KeyviaDoubleSpinBox *editor2 = static_cast<KeyviaDoubleSpinBox*>(editor);
    QString text = QString::number(editor2->value(),'f', lDec);

    double textValue=text.toDouble();

    if(textValue<dMinValuetemp)
    {
        text = QString::number(dMinValuetemp);
        model->setData(index,text,Qt::EditRole);
        emit exitFromGeneralSettingSignal(index.row(),index.column());
        return;
    }
    if(textValue>dMaxValuetemp)
    {
        text = QString::number(dMaxValuetemp);
        model->setData(index,text,Qt::EditRole);
        emit exitFromGeneralSettingSignal(index.row(),index.column());
        return;
    }

    model->setData(index,text,Qt::EditRole);


    //pNumWidget->hideforwardback();

    //    KeyviaDoubleSpinBox *editor2 = static_cast<KeyviaDoubleSpinBox*>(editor);
    //    QString text = QString::number(editor2->value(),'f', lDec);

    //    double textValue;
    //    textValue=text.toFloat();

    //    if(textValue<dMinValue)
    //    {
    //        text = QString::number(dMinValue,'f', lDec);
    //        model->setData(index,text,Qt::EditRole);
    //        return;
    //    }
    //    if(textValue>dMaxValue)
    //    {
    //        text = QString::number(dMaxValue,'f', lDec);
    //        model->setData(index,text,Qt::EditRole);
    //        return;
    //    }
    //    model->setData(index,text,Qt::EditRole);

    emit exitFromGeneralSettingSignal(index.row(),index.column());

}
void  KeyviaItemCustomForGeneralSetting::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    editor->setGeometry(option.rect);
}




KeyviaItemSpanBoxValueWithLimit::KeyviaItemSpanBoxValueWithLimit(QObject *parent )
    :QItemDelegate(parent)
{
    iMaxValue = 32767;
    iMinValue = -32768;
    dMaxValue = 1000000;
    dMinValue = -1000000;
    idecimal = 2;
    spanBoxtype  = KeyviaIntSpan;
}
void  KeyviaItemSpanBoxValueWithLimit::setMaxValue(int iMax)
{
    iMaxValue = iMax;
}
void  KeyviaItemSpanBoxValueWithLimit::setMaxValue(double dMax)
{
    dMaxValue = dMax;
}
void  KeyviaItemSpanBoxValueWithLimit::setMinValue(int iMin)
{
    iMinValue = iMin;
}
void  KeyviaItemSpanBoxValueWithLimit::setMinValue(double dMin)
{
    dMinValue = dMin;
}
void  KeyviaItemSpanBoxValueWithLimit::setRangeValue(int iMin,int iMax)
{
    iMinValue = iMin;
    iMaxValue = iMax;
}
void  KeyviaItemSpanBoxValueWithLimit::setRangeValue(double dMin,double dMax,int decimal)
{
    dMinValue = dMin;
    dMaxValue = dMax;
    idecimal = decimal;
}
void  KeyviaItemSpanBoxValueWithLimit::setDecimal(int decimal)
{
    (void)decimal;
    idecimal = 2;
}

void  KeyviaItemSpanBoxValueWithLimit::setType(SpanType   type)
{
    spanBoxtype = type;
}
QWidget * KeyviaItemSpanBoxValueWithLimit::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                        const QModelIndex &index) const
{
    (void)option;
    (void)index;
    // pNumWidget->showforwardback();
    QSpinBox *editor1 = new QSpinBox(parent);
    editor1->installEventFilter((MainWindow *)pKeyviaMainWindow);
    editor1->setRange(iMinValue,iMaxValue);
    QDoubleSpinBox *editor2 = new QDoubleSpinBox(parent);
    editor2->installEventFilter((MainWindow *)pKeyviaMainWindow);
    editor2->setRange(dMinValue,dMaxValue);
    editor2->setDecimals(idecimal);

    if(KeyviaIntSpan == spanBoxtype)
        return editor1;
    else if(KeyviaDoubleSpan == spanBoxtype)
        return editor2;
    else
        return editor1;
}

void  KeyviaItemSpanBoxValueWithLimit::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString  text = index.model()->data(index,Qt::EditRole).toString();
    if(KeyviaIntSpan == spanBoxtype)
    {
        QSpinBox *editor1 = static_cast<QSpinBox*>(editor);
        editor1->setValue(text.toInt());
    }
    else  if(KeyviaDoubleSpan == spanBoxtype)
    {
        QDoubleSpinBox *editor2 = static_cast<QDoubleSpinBox*>(editor);
        editor2->setValue(text.toInt());
    }
    else
    {
        QSpinBox *editor1 = static_cast<QSpinBox*>(editor);
        editor1->setValue(text.toInt());
    }

}
void  KeyviaItemSpanBoxValueWithLimit::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{
    // pNumWidget->hideforwardback();
    QString text;
    if(KeyviaIntSpan == spanBoxtype)
    {
        QSpinBox *editor1 = static_cast<QSpinBox*>(editor);
        text = QString::number(editor1->value());
    }
    else  if(KeyviaDoubleSpan == spanBoxtype)
    {
        QDoubleSpinBox *editor2 = static_cast<QDoubleSpinBox*>(editor);
        text = QString::number(editor2->value());
    }
    else
    {
        QSpinBox *editor1 = static_cast<QSpinBox*>(editor);
        text = QString::number(editor1->value());
    }

    model->setData(index,text,Qt::EditRole);
}
void  KeyviaItemSpanBoxValueWithLimit::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    editor->setGeometry(option.rect);
}




KeyviaItemIntSpanBoxValueWithLimit::KeyviaItemIntSpanBoxValueWithLimit(QObject *parent )
    :QItemDelegate(parent)
{
    iMaxValue = 32767;
    iMinValue = -32768;
}
void  KeyviaItemIntSpanBoxValueWithLimit::setMaxValue(int iMax)
{
    iMaxValue = iMax;
}
void  KeyviaItemIntSpanBoxValueWithLimit::setMinValue(int iMin)
{
    iMinValue = iMin;
}
void  KeyviaItemIntSpanBoxValueWithLimit::setRangeValue(int iMin,int iMax)
{
    iMinValue = iMin;
    iMaxValue = iMax;
}
QWidget * KeyviaItemIntSpanBoxValueWithLimit::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                           const QModelIndex &index) const
{
    (void)option;
    (void)index;
    //pNumWidget->showforwardback();
    KeyviaSpinBox *editor = new KeyviaSpinBox(parent);
    editor->setObjectName("spinbox");

    if(Screentype)
        editor->setButtonSymbols(QAbstractSpinBox::NoButtons);

    //editor->setText("mytext");
    editor->installEventFilter((MainWindow *)pKeyviaMainWindow);

    //    connect(editor,SIGNAL(valueChanged(QString)),(MainWindow *)pKeyviaMainWindow,SLOT(SpinBoxvalueChanged(QString)));
    //    connect(editor,SIGNAL(editingFinished()),(MainWindow *)pKeyviaMainWindow,SLOT(SpinBoxeditingFinished()));
    //QRegExp rx("^(0|[1-9][0-9]{0,3})(?:\.\d(0,2})?$|^\t?$");
    //QRegExp rx("^(-?[0]|-?[1-9][0-9]{0,5})(?:\.\d{1,4})?$|(^\t?$)");
    //    QRegExp rx("((25[0-5]|2[0-4]\\d|1\\d\\d|\\d\\d|\\d)\\.){3}(25[0-5]|2[0-4]\\d|1\\d\\d|\\d\\d|\\d)");
    //    QRegExpValidator *pReg = new QRegExpValidator(rx);
    //    editor->setValidator(pReg);


    //    QValidator *validator = new QDoubleValidator(0, 9999,2 ,QDoubleSpinBox); //输入范围0-10000
    //    editor->setValidator(validator);
    //editor->setRange(0,9999.99);
    return editor;
}

void  KeyviaItemIntSpanBoxValueWithLimit::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString  text = index.model()->data(index,Qt::EditRole).toString();
    KeyviaSpinBox *lineEdit = static_cast<KeyviaSpinBox*>(editor);
    int MaxTemp;
    int MinTemp;
    MaxTemp=2147483647;
    if(iMinValue<0)
    {
        MinTemp=-2147483647;
    }
    else
    {
        MinTemp=0;
    }
    lineEdit->setRange(MinTemp,MaxTemp);

    lineEdit->setValue(text.toInt());
    //lineEdit->setText("text");
}
void  KeyviaItemIntSpanBoxValueWithLimit::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{
    //pNumWidget->hideforwardback();
    KeyviaSpinBox  *LineEdit = static_cast<KeyviaSpinBox*>(editor);
    QString text = QString::number(LineEdit->value());
    //QString text = "LineEdit->text()";


    double textValue;
    textValue=text.toDouble();
    if(textValue<iMinValue)
    {
        text = QString::number(iMinValue);
        model->setData(index,text,Qt::EditRole);
        return;
    }
    if(textValue>iMaxValue)
    {
        text = QString::number(iMaxValue);
        model->setData(index,text,Qt::EditRole);
        return;
    }

    model->setData(index,text,Qt::EditRole);
}
void  KeyviaItemIntSpanBoxValueWithLimit::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    //(void)option;
    (void)index;
    //    KeyviaDebug() << "btn updateEditorGeometry";
    //    QRect myrect = option.rect;
    //    myrect.setHeight(myrect.height()*2);
    editor->setGeometry(option.rect);
}



KeyviaItemIntSpanBoxValue::KeyviaItemIntSpanBoxValue(QObject *parent )
    :QItemDelegate(parent)
{
}

QWidget * KeyviaItemIntSpanBoxValue::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                  const QModelIndex &index) const
{


    (void)option;
    (void)index;
    KeyviaSpinBox *editor = new KeyviaSpinBox(parent);
    editor->setObjectName("spinbox");
    //pNumWidget->showforwardback();

    if(Screentype)
        editor->setButtonSymbols(QAbstractSpinBox::NoButtons);

    //editor->setText("mytext");
    editor->installEventFilter((MainWindow *)pKeyviaMainWindow);
    //    connect(editor,SIGNAL(valueChanged(QString)),(MainWindow *)pKeyviaMainWindow,SLOT(SpinBoxvalueChanged(QString)));
    //    connect(editor,SIGNAL(editingFinished()),(MainWindow *)pKeyviaMainWindow,SLOT(SpinBoxeditingFinished()));

    //QRegExp rx("^(0|[1-9][0-9]{0,3})(?:\.\d(0,2})?$|^\t?$");
    //QRegExp rx("^(-?[0]|-?[1-9][0-9]{0,5})(?:\.\d{1,4})?$|(^\t?$)");
    //    QRegExp rx("((25[0-5]|2[0-4]\\d|1\\d\\d|\\d\\d|\\d)\\.){3}(25[0-5]|2[0-4]\\d|1\\d\\d|\\d\\d|\\d)");
    //    QRegExpValidator *pReg = new QRegExpValidator(rx);
    //    editor->setValidator(pReg);


    //    QValidator *validator = new QDoubleValidator(0, 9999,2 ,QDoubleSpinBox); //输入范围0-10000
    //    editor->setValidator(validator);
    //editor->setRange(0,9999.99);
    return editor;
}

void  KeyviaItemIntSpanBoxValue::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString  text = index.model()->data(index,Qt::EditRole).toString();
    KeyviaSpinBox *lineEdit = static_cast<KeyviaSpinBox*>(editor);
    lineEdit->setRange(0,2147483647);
    lineEdit->setValue(text.toInt());
    //lineEdit->setText("text");
}
void  KeyviaItemIntSpanBoxValue::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{
    //pNumWidget->hideforwardback();
    KeyviaSpinBox  *LineEdit = static_cast<KeyviaSpinBox*>(editor);

    QString text = QString::number(LineEdit->value());

    double textValue;
    textValue=text.toDouble();
    if(textValue>65535)
    {
        text = QString::number(65535);
        model->setData(index,text,Qt::EditRole);
        return;
    }
    //QString text = "LineEdit->text()";

    model->setData(index,text,Qt::EditRole);
}
void  KeyviaItemIntSpanBoxValue::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    // (void)option;
    (void)index;
    //    KeyviaDebug() << "btn updateEditorGeometry";
    //    QRect myrect = option.rect;
    //    myrect.setHeight(myrect.height()*2);
    editor->setGeometry(option.rect);

}

KeyviaItemText_EngergyValue::KeyviaItemText_EngergyValue(QObject *parent )
    :QItemDelegate(parent)
{
}

QWidget * KeyviaItemText_EngergyValue::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                    const QModelIndex &index) const
{
    (void)option;
    (void)index;
    //pNumWidget->showforwardback();
    KeyviaDoubleSpinBox *editor = new KeyviaDoubleSpinBox(parent);

    if(Screentype)
        editor->setButtonSymbols(QAbstractSpinBox::NoButtons);

    // editor->setObjectName("Doublespinbox");
    //editor->setText("mytext");
    editor->installEventFilter((MainWindow *)pKeyviaMainWindow);
    // connect(editor,SIGNAL(valueChanged(QString)),(MainWindow *)pKeyviaMainWindow,SLOT(SpinBoxvalueChanged(QString)));
    // connect(editor,SIGNAL(editingFinished()),(MainWindow *)pKeyviaMainWindow,SLOT(SpinBoxeditingFinished()));

    //QRegExp rx("^(0|[1-9][0-9]{0,3})(?:\.\d(0,2})?$|^\t?$");
    //QRegExp rx("^(-?[0]|-?[1-9][0-9]{0,5})(?:\.\d{1,4})?$|(^\t?$)");
    //    QRegExp rx("((25[0-5]|2[0-4]\\d|1\\d\\d|\\d\\d|\\d)\\.){3}(25[0-5]|2[0-4]\\d|1\\d\\d|\\d\\d|\\d)");
    //    QRegExpValidator *pReg = new QRegExpValidator(rx);
    //    editor->setValidator(pReg);


    //    QValidator *validator = new QDoubleValidator(0, 9999,2 ,QDoubleSpinBox); //输入范围0-10000
    //    editor->setValidator(validator);
    editor->setRange(0,2147483647);
    return editor;
}

void  KeyviaItemText_EngergyValue::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString  text = index.model()->data(index,Qt::EditRole).toString();
    KeyviaDoubleSpinBox *lineEdit = static_cast<KeyviaDoubleSpinBox*>(editor);
    lineEdit->setValue(text.toDouble());
    //lineEdit->setText("text");
}
void  KeyviaItemText_EngergyValue::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{
    //pNumWidget->hideforwardback();
    KeyviaDoubleSpinBox  *LineEdit = static_cast<KeyviaDoubleSpinBox*>(editor);
    QString text = QString::number(LineEdit->value());

    double textValue;
    textValue=text.toDouble();
    if(textValue<0)
    {
        text = QString::number(0,'f',2);
        model->setData(index,text,Qt::EditRole);
        return;
    }
    if(textValue>=max)
    {
        text = QString::number(max,'f',2);
        model->setData(index,text,Qt::EditRole);
        return;
    }
    //QString text = "LineEdit->text()";

    model->setData(index,text,Qt::EditRole);
}

void  KeyviaItemText_EngergyValue::setmax(double inputmax)
{
    max=inputmax;
}
void  KeyviaItemText_EngergyValue::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    //(void)option;
    (void)index;
    //    KeyviaDebug() << "btn updateEditorGeometry";
    //    QRect myrect = option.rect;
    //    myrect.setHeight(myrect.height()*2);
    editor->setGeometry(option.rect);

}


KeyviaItemText2::KeyviaItemText2(QObject *parent )
    :QItemDelegate(parent)
{
}

QWidget * KeyviaItemText2::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                        const QModelIndex &index) const
{
    (void)option;
    (void)index;
    QLineEdit *editor = new QLineEdit(parent);
    editor->setText("mytext");
    editor->installEventFilter((MainWindow *)pKeyviaMainWindow);
    return editor;
}

void  KeyviaItemText2::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString  text = index.model()->data(index,Qt::EditRole).toString();
    QLineEdit *lineEdit = static_cast<QLineEdit*>(editor);
    lineEdit->setText(text);
    //lineEdit->setText("text");
}
void  KeyviaItemText2::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{
    QLineEdit  *LineEdit = static_cast<QLineEdit*>(editor);
    QString text = LineEdit->text();
    //QString text = "LineEdit->text()";

    model->setData(index,text,Qt::EditRole);
}
void  KeyviaItemText2::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    //    KeyviaDebug() << "btn updateEditorGeometry";
    //    QRect myrect = option.rect;
    //    myrect.setHeight(myrect.height()*2);
    editor->setGeometry(option.rect);

}



KeyviaItemBtn::KeyviaItemBtn(QObject *parent )
    :QItemDelegate(parent)
{
    //    KeyviaDebug() << "btn KeyviaItemBtn";
    QPushButton *editor = new QPushButton();
    editor->setText("abc");

}

QWidget * KeyviaItemBtn::createEditor(QWidget * parent, QStyleOptionViewItem &option,
                                      const QModelIndex &index) const
{
    (void)option;
    (void)index;
    //    KeyviaDebug() << "btn createEditor";
    QPushButton *editor = new QPushButton(parent);
    editor->setText("123");
    return editor;
}

void  KeyviaItemBtn::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    //    KeyviaDebug() << "btn EditorData";
    QString  str = index.model()->data(index).toString();
    QPushButton *ptbn = static_cast<QPushButton *>(editor);
    ptbn->setText(str);
    ptbn->setText("234");


}
void  KeyviaItemBtn::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{
    (void)editor;
    (void)model;
    (void)index;

    //    KeyviaDebug() << "btn setModelData";
}
void  KeyviaItemBtn::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    //    KeyviaDebug() << "btn updateEditorGeometry";
    editor->setGeometry(option.rect);

}

KeyviaItemComboboxConfigRemoteControlAttribute::KeyviaItemComboboxConfigRemoteControlAttribute(QObject *parent )
    :QItemDelegate(parent)
{
}

QWidget * KeyviaItemComboboxConfigRemoteControlAttribute::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                                       const QModelIndex &index) const
{
    (void)option;
    (void)index;
    QComboBox *editor = new QComboBox(parent);
    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);
    editor->addItem(icon,strList_Config_RC_Attribute.at(0));
    editor->addItem(icon,strList_Config_RC_Attribute.at(1));

    return editor;
}

void  KeyviaItemComboboxConfigRemoteControlAttribute::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);

    int i = box->findText(str);
    box->setCurrentIndex(i);

}
void  KeyviaItemComboboxConfigRemoteControlAttribute::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{
    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();

    model->setData(index,str);

}
void  KeyviaItemComboboxConfigRemoteControlAttribute::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    editor->setGeometry(option.rect);

}


KeyviaItemComboboxOFF_ON::KeyviaItemComboboxOFF_ON(QObject *parent )
    :QItemDelegate(parent)
{
}

QWidget * KeyviaItemComboboxOFF_ON::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{
    (void)option;
    (void)index;

    QComboBox *editor = new QComboBox(parent);
    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);
    editor->addItem(icon,tr("OFF"));
    editor->addItem(icon,tr("ON"));

    int row = index.row();
    if(row < 0)
        row = 65535;

    if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
        if(2==moduleobject->GetCFGMaxReduceMin(row))
            editor->addItem(icon,tr("Test"));

    return editor;
}

void  KeyviaItemComboboxOFF_ON::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);

    int i = box->findText(str);
    box->setCurrentIndex(i);
}
void  KeyviaItemComboboxOFF_ON::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();

    model->setData(index,str);

    emit exitFromKeyviaItemComboboxOFF_ONSignal(index.row(),index.column());


}
void  KeyviaItemComboboxOFF_ON::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;

    editor->setGeometry(option.rect);

}

KeyviaItemComboboxYes_No::KeyviaItemComboboxYes_No(QObject *parent )
    :QItemDelegate(parent)
{
}

QWidget * KeyviaItemComboboxYes_No::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{
    (void)index;
    (void)option;
    QComboBox *editor = new QComboBox(parent);
    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);
    editor->addItem(icon,tr("Yes"));
    editor->addItem(icon,tr("No"));


    return editor;
}

void  KeyviaItemComboboxYes_No::setEditorData(QWidget *editor, const QModelIndex &index) const
{

    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);

    int i = box->findText(str);
    box->setCurrentIndex(i);
}
void  KeyviaItemComboboxYes_No::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();
    model->setData(index,str);

}
void  KeyviaItemComboboxYes_No::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    editor->setGeometry(option.rect);
}


KeyviaItemComboboxEnable_Disable::KeyviaItemComboboxEnable_Disable(QObject *parent )
    :QItemDelegate(parent)
{
}

QWidget * KeyviaItemComboboxEnable_Disable::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                         const QModelIndex &index) const
{
    (void)option;
    (void)index;
    QComboBox *editor = new QComboBox(parent);
    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);
    editor->addItem(icon,tr("Enable"));
    editor->addItem(icon,tr("Disable"));

    return editor;
}

void  KeyviaItemComboboxEnable_Disable::setEditorData(QWidget *editor, const QModelIndex &index) const
{

    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);

    int i = box->findText(str);
    box->setCurrentIndex(i);
}
void  KeyviaItemComboboxEnable_Disable::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();
    model->setData(index,str);

}
void  KeyviaItemComboboxEnable_Disable::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    editor->setGeometry(option.rect);
}



KeyviaItemComboboxAction_Alarm::KeyviaItemComboboxAction_Alarm(QObject *parent )
    :QItemDelegate(parent)
{
}

QWidget * KeyviaItemComboboxAction_Alarm::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                       const QModelIndex &index) const
{

    (void)option;
    (void)index;
    QComboBox *editor = new QComboBox(parent);
    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);
    editor->addItem(icon,tr("Action"));
    editor->addItem(icon,tr("Alarm"));

    return editor;
}

void  KeyviaItemComboboxAction_Alarm::setEditorData(QWidget *editor, const QModelIndex &index) const
{

    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);

    int i = box->findText(str);
    box->setCurrentIndex(i);
}
void  KeyviaItemComboboxAction_Alarm::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();
    model->setData(index,str);

}
void  KeyviaItemComboboxAction_Alarm::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    editor->setGeometry(option.rect);
}



global::global()
{
    rot = ROT0;
}
void  global::setRot(ScreenROT screenrot)
{
    rot = screenrot;
}
ScreenROT global::getRot()
{
    return rot;
}


KeyviaSettingZoneWidget::KeyviaSettingZoneWidget(QWidget *parent)
{
    (void) parent;

    setContentsMargins(0,0,0,0);
    QVBoxLayout *KeyviaSettingZoneVLayout = new QVBoxLayout();
    KeyviaSettingZoneVLayout->setContentsMargins(0,0,0,0);
    setLayout(KeyviaSettingZoneVLayout);

    memset(zoneDataByBit,0,16);

    QHBoxLayout *floor1=new QHBoxLayout();
    QHBoxLayout *floor2=new QHBoxLayout();
    QHBoxLayout *floor3=new QHBoxLayout();
    QHBoxLayout *floor4=new QHBoxLayout();
    QHBoxLayout *floorNote=new QHBoxLayout();
    QHBoxLayout *floor5=new QHBoxLayout();

    KeyviaSettingZoneVLayout->addLayout(floor1);
    KeyviaSettingZoneVLayout->addLayout(floor2);
    KeyviaSettingZoneVLayout->addLayout(floor3);
    KeyviaSettingZoneVLayout->addLayout(floor4);
    KeyviaSettingZoneVLayout->addLayout(floorNote);
    KeyviaSettingZoneVLayout->addLayout(floor5);


    for(int i=0;i<15;i++)
    {
        button[i]=new QPushButton(this);
        button[i]->installEventFilter(this);
        button[i]->setObjectName(QString::number(i));
        button[i]->setFixedSize(95,95);
        button[i]->setStyleSheet("QPushButton::focus{border: 3px solid blue;padding:-1;};");

        connect(button[i],SIGNAL(clicked(bool)),this,SLOT(buttonPressed()));
    }

    for(int i=0;i<4;i++)
    {
        floor1->addWidget(button[i]);
    }
    for(int i=0;i<4;i++)
    {
        floor2->addWidget(button[i+4]);
    }
    for(int i=0;i<4;i++)
    {
        floor3->addWidget(button[i+8]);
    }
    for(int i=0;i<3;i++)
    {
        floor4->addWidget(button[i+12]);
    }
    floor4->addStretch();

    QPushButton *save=new QPushButton(this);
    QPushButton *cancel=new QPushButton(this);
    floor5->addStretch();
    floor5->addWidget(save);
    floor5->addSpacing(35);
    floor5->addWidget(cancel);
    floor5->addStretch();

    save->setFixedSize(95,45);
    cancel->setFixedSize(95,45);

    save->setText(tr("OK"));
    cancel->setText(tr("Cancel"));

    note=new QLabel(this);
    floorNote->addStretch();
    floorNote->addWidget(note);
    floorNote->addStretch();

    connect(save,SIGNAL(clicked(bool)),this,SLOT(buttonSavePressed()));
    connect(cancel,SIGNAL(clicked(bool)),this,SLOT(buttonCancelPressed()));



}

void KeyviaSettingZoneWidget::buttonSavePressed()
{
    zoneData=0;
    for(int i=0;i<15;i++)
        zoneData|=(zoneDataByBit[i]<<i);
    emit SavePressedSignal(zoneData);
    this->hide();

}
void KeyviaSettingZoneWidget::buttonCancelPressed()
{
    emit CancelPressedSignal();
    this->hide();
}

void KeyviaSettingZoneWidget::setzonedata(QString text)
{
    zoneData=text.toLongLong();

    QString stylestrDown="QPushButton::focus{border: 3px solid blue;padding:-1;};";
    QString stylestrUP="QPushButton::focus{border: 3px solid blue;padding:-1;} QPushButton{color: rgba(255, 255, 255, 255);background-color: rgba(128, 128, 128, 255);border:0px solid blue;border-radius:2px;padding-left:0px;padding-top:0px;};";


    for(int i=0;i<15;i++)
    {
        if(((zoneData>>i)&0x1)==1)
        {
            zoneDataByBit[i]=1;
            button[i]->setText(QString("%1").arg(i, 2, 10, QLatin1Char('0'))+tr("\nEnable"));
            button[i]->setStyleSheet(stylestrDown);
        }
        else
        {
            zoneDataByBit[i]=0;
            button[i]->setText(QString("%1").arg(i, 2, 10, QLatin1Char('0'))+tr("\nDisable"));
            button[i]->setStyleSheet(stylestrUP);
        }
    }

    note->setText(QString::number(zoneData));
}
void KeyviaSettingZoneWidget::buttonPressed()
{

    QPushButton *btn = (QPushButton *)sender();
    int objectName = btn->objectName().toInt();

    QString stylestrDown="QPushButton::focus{border: 3px solid blue;padding:-1;};";
    QString stylestrUP="QPushButton::focus{border: 3px solid blue;padding:-1;} QPushButton{color: rgba(255, 255, 255, 255);background-color: rgba(128, 128, 128, 255);border:0px solid red;border-radius:2px;padding-left:0px;padding-top:0px;} ";


    if(objectName<15)
    {
        if((button[objectName]->text()==(QString("%1").arg(objectName, 2, 10, QLatin1Char('0'))+tr("\nEnable"))))
        {
            zoneDataByBit[objectName]=0;
            button[objectName]->setText(QString("%1").arg(objectName, 2, 10, QLatin1Char('0'))+tr("\nDisable"));
            button[objectName]->setStyleSheet(stylestrUP);
        }
        else
        {
            zoneDataByBit[objectName]=1;
            button[objectName]->setText(QString("%1").arg(objectName, 2, 10, QLatin1Char('0'))+tr("\nEnable"));
            button[objectName]->setStyleSheet(stylestrDown);
        }
    }

    zoneData=0;
    for(int i=0;i<15;i++)
        zoneData|=(zoneDataByBit[i]<<i);
    note->setText(QString::number(zoneData));

}

bool KeyviaSettingZoneWidget::eventFilter(QObject *obj, QEvent *event)
{

    return QWidget::eventFilter(obj,event);
}






KeyviaSettingActionModeLineWidget::KeyviaSettingActionModeLineWidget(QWidget *parent)
{
    (void) parent;

    setContentsMargins(0,0,0,0);
    QVBoxLayout *KeyviaSettingZoneVLayout = new QVBoxLayout();
    KeyviaSettingZoneVLayout->setContentsMargins(0,0,0,0);
    setLayout(KeyviaSettingZoneVLayout);

    memset(ActionModeByBit,0,16);

    QHBoxLayout *floor1=new QHBoxLayout();
    QHBoxLayout *floor2=new QHBoxLayout();
    QHBoxLayout *floor3=new QHBoxLayout();
    QHBoxLayout *floor4=new QHBoxLayout();
    QHBoxLayout *floorNote=new QHBoxLayout();
    QHBoxLayout *floor5=new QHBoxLayout();

    KeyviaSettingZoneVLayout->addLayout(floor1);
    KeyviaSettingZoneVLayout->addLayout(floor2);
    KeyviaSettingZoneVLayout->addLayout(floor3);
    KeyviaSettingZoneVLayout->addLayout(floor4);
    KeyviaSettingZoneVLayout->addLayout(floorNote);
    KeyviaSettingZoneVLayout->addLayout(floor5);

    for(int i=0;i<15;i++)
    {
        button[i]=new QPushButton(this);
        button[i]->installEventFilter(this);
        button[i]->setObjectName(QString::number(i));
        button[i]->setFixedSize(95,95);
        button[i]->setStyleSheet("QPushButton::focus{border: 3px solid blue;padding:-1;};");

        connect(button[i],SIGNAL(clicked(bool)),this,SLOT(buttonPressed()));
    }

    for(int i=0;i<4;i++)
    {
        floor1->addWidget(button[i]);
    }
    for(int i=0;i<4;i++)
    {
        floor2->addWidget(button[i+4]);
    }
    for(int i=0;i<4;i++)
    {
        floor3->addWidget(button[i+8]);
    }
    for(int i=0;i<3;i++)
    {
        floor4->addWidget(button[i+12]);
    }
    floor4->addStretch();

    QPushButton *save=new QPushButton(this);
    QPushButton *cancel=new QPushButton(this);
    floor5->addStretch();
    floor5->addWidget(save);
    floor5->addSpacing(35);
    floor5->addWidget(cancel);
    floor5->addStretch();

    save->setFixedSize(95,45);
    cancel->setFixedSize(95,45);

    save->setText(tr("OK"));
    cancel->setText(tr("Cancel"));

    note=new QLabel(this);
    floorNote->addStretch();
    floorNote->addWidget(note);
    floorNote->addStretch();


    connect(save,SIGNAL(clicked(bool)),this,SLOT(buttonSavePressed()));
    connect(cancel,SIGNAL(clicked(bool)),this,SLOT(buttonCancelPressed()));

    connect((MainWindow *)pKeyviaMainWindow,SIGNAL(hidenMainsignal()),this,SLOT(buttonCancelPressed()));

}

void KeyviaSettingActionModeLineWidget::buttonSavePressed()
{
    ActionMode=0;
    for(int i=0;i<15;i++)
        ActionMode|=(ActionModeByBit[i]<<i);
    emit SavePressedSignal(ActionMode);
    this->hide();
}
void KeyviaSettingActionModeLineWidget::buttonCancelPressed()
{
    emit CancelPressedSignal();
    this->hide();
}

void KeyviaSettingActionModeLineWidget::setActionModedata(QString text)
{
    ActionMode=text.toLongLong();

    QString stylestrDown="QPushButton::focus{border: 3px solid blue;padding:-1;};";
    QString stylestrUP="QPushButton::focus{border: 3px solid blue;padding:-1;} QPushButton{color: rgba(255, 255, 255, 255);background-color: rgba(128, 128, 128, 255);border:0px solid white;border-radius:2px;padding-left:3px;padding-top:3px;} ";


    for(int i=0;i<15;i++)
    {
        if(((ActionMode>>i)&0x1)==1)
        {
            ActionModeByBit[i]=1;
            button[i]->setText(QString("%1").arg(i, 2, 10, QLatin1Char('0'))+tr("\nAR"));
            button[i]->setStyleSheet(stylestrUP);
        }
        else
        {
            ActionModeByBit[i]=0;
            button[i]->setText(QString("%1").arg(i, 2, 10, QLatin1Char('0'))+tr("\nTR"));
            button[i]->setStyleSheet(stylestrDown);
        }


    }

    note->setText(QString::number(ActionMode));
}
void KeyviaSettingActionModeLineWidget::buttonPressed()
{

    QPushButton *btn = (QPushButton *)sender();
    int objectName = btn->objectName().toInt();

    QString stylestrDown="QPushButton::focus{border: 3px solid blue;padding:-1;};";
    QString stylestrUP="QPushButton::focus{border: 3px solid blue;padding:-1;} QPushButton{color: rgba(255, 255, 255, 255);background-color: rgba(128, 128, 128, 255);border:0px solid white;border-radius:2px;padding-left:3px;padding-top:3px;} ";

    if(objectName<15)
    {
        if((button[objectName]->text()==(QString("%1").arg(objectName, 2, 10, QLatin1Char('0'))+tr("\nAR"))))
        {
            ActionModeByBit[objectName]=0;
            button[objectName]->setText(QString("%1").arg(objectName, 2, 10, QLatin1Char('0'))+tr("\nTR"));
            button[objectName]->setStyleSheet(stylestrDown);
        }
        else
        {
            ActionModeByBit[objectName]=1;
            button[objectName]->setText(QString("%1").arg(objectName, 2, 10, QLatin1Char('0'))+tr("\nAR"));
            button[objectName]->setStyleSheet(stylestrUP);
        }
    }

    ActionMode=0;
    for(int i=0;i<15;i++)
        ActionMode|=(ActionModeByBit[i]<<i);

    note->setText(QString::number(ActionMode));

}



KeyviaSwitchEaddrWidget::KeyviaSwitchEaddrWidget(QWidget *parent)
{
    (void) parent;

    setContentsMargins(0,0,0,0);
    QVBoxLayout *KeyviaSettingZoneVLayout = new QVBoxLayout();
    KeyviaSettingZoneVLayout->setContentsMargins(0,0,0,0);
    setLayout(KeyviaSettingZoneVLayout);

    memset(bDataBit,0,4);

    QHBoxLayout *floor1=new QHBoxLayout();
    QHBoxLayout *floorNote=new QHBoxLayout();
    QHBoxLayout *floor5=new QHBoxLayout();

    KeyviaSettingZoneVLayout->addLayout(floor1);
    KeyviaSettingZoneVLayout->addLayout(floorNote);
    KeyviaSettingZoneVLayout->addLayout(floor5);

    for(int i=0;i<4;i++)
    {
        button[i]=new QPushButton(this);
        button[i]->installEventFilter(this);
        button[i]->setObjectName(QString::number(i));
        button[i]->setFixedSize(95,95);
        button[i]->setStyleSheet("QPushButton::focus{border: 3px solid blue;padding:-1;};");

        connect(button[i],SIGNAL(clicked(bool)),this,SLOT(buttonPressed()));
    }

    for(int i=0;i<4;i++)
    {
        floor1->addWidget(button[i]);
    }

    QPushButton *save=new QPushButton(this);
    QPushButton *cancel=new QPushButton(this);
    floor5->addStretch();
    floor5->addWidget(save);
    floor5->addSpacing(35);
    floor5->addWidget(cancel);
    floor5->addStretch();

    save->setFixedSize(95,45);
    cancel->setFixedSize(95,45);

    save->setText(tr("OK"));
    cancel->setText(tr("Cancel"));

    note=new QLabel(this);
    floorNote->addStretch();
    floorNote->addWidget(note);
    floorNote->addStretch();


    connect(save,SIGNAL(clicked(bool)),this,SLOT(buttonSavePressed()));
    connect(cancel,SIGNAL(clicked(bool)),this,SLOT(buttonCancelPressed()));

    connect((MainWindow *)pKeyviaMainWindow,SIGNAL(hidenMainsignal()),this,SLOT(buttonCancelPressed()));

}


KeyviaPushButton::KeyviaPushButton(QWidget *parent)
{
    setContentsMargins(0,0,0,0);
    QVBoxLayout *KeyviaPushButtonVLayout = new QVBoxLayout();
    KeyviaPushButtonVLayout->setContentsMargins(0,0,0,0);
    setLayout(KeyviaPushButtonVLayout);

    stylestrUp="QPushButton::focus{border: 0px solid blue;padding:-1;} QPushButton{color:rgba(0, 0, 0, 255);background-color: rgba(255, 255, 255, 255);border:0px solid white;border-radius:2px;padding-left:3px;padding-top:3px;} ";
    stylestrDown="QPushButton::focus{border: 0px solid blue;padding:-1;} QPushButton{color:rgba(255, 255, 255, 255);background-color: rgba(0, 0, 0, 255);border:0px solid white;border-radius:2px;padding-left:3px;padding-top:3px;} ";


    PushButton=new QPushButton(parent);
    KeyviaPushButtonVLayout->addWidget(PushButton);

    connect(PushButton,SIGNAL(clicked(bool)),this,SLOT(pressedButtonSlot()));
}
bool KeyviaPushButton::eventFilter(QObject *obj, QEvent *event)
{

    return QWidget::eventFilter(obj,event);
}
void KeyviaPushButton::setText(bool enable,QString text)
{
    if(enable)
        enableText=text;
    else
        disableText=text;
}
void KeyviaPushButton::setData(bool enable)
{
    if(enable)
    {
        PushButton->setText(enableText);
        PushButton->setStyleSheet(stylestrUp);
    }
    else
    {
        PushButton->setText(disableText);
        PushButton->setStyleSheet(stylestrDown);
    }
}
void KeyviaPushButton::pressedButtonSlot()
{

    if(PushButton->text()==enableText)
    {
        PushButton->setText(disableText);
        PushButton->setStyleSheet(stylestrDown);
    }
    else
    {
        PushButton->setText(enableText);
        PushButton->setStyleSheet(stylestrUp);
    }
}
bool KeyviaPushButton::readData()
{
    if(PushButton->text()==enableText)
        return true;
    else
        return false;
}

QByteArray ConvertHMILogToQByteArray(int objType,int index,int value1,QByteArray value2,int value3)
{
    HMILogStruct log;
    memset(&log,0,sizeof(HMILogStruct));
    log.objType=objType;
    log.index=index;
    log.value1=value1;

    memcpy(log.value2,value2.data(),value2.size()<32?value2.size():32);

    log.value3=value3;

    QByteArray tmp;
    tmp.resize(sizeof(HMILogStruct));
    memcpy(tmp.data(),&log,sizeof(HMILogStruct));

    return tmp;
}


KeyviaRemoteCloneWidget::KeyviaRemoteCloneWidget(QWidget *parent)
{
    (void) parent;

    setContentsMargins(0,0,0,0);
    QVBoxLayout *KeyviaSettingZoneVLayout = new QVBoxLayout();
    KeyviaSettingZoneVLayout->setContentsMargins(0,0,0,0);
    setLayout(KeyviaSettingZoneVLayout);

    KeyviaSettingZoneVLayout->addSpacing(10);

    for(int i=0;i<6;i++)
    {
        QHBoxLayout *floor=new QHBoxLayout();
        Layouts[i]=floor;


        KeyviaSettingZoneVLayout->addLayout(floor);
    }

    QHBoxLayout *floorPreNext=new QHBoxLayout();
    QHBoxLayout *floorNote=new QHBoxLayout();




    iCurrentPage=0;


    for(int i=0;i<6;i++)
        Layouts[i]->addSpacing(10);



    for(int i=0;i<32;i++)
    {
        button[i]=new QPushButton(this);
        button[i]->hide();
        button[i]->installEventFilter(this);
        button[i]->setObjectName(QString::number(i));
        button[i]->setFixedSize(240,60);
        button[i]->setStyleSheet("QPushButton::focus{border: 3px solid blue;padding:-1;};");

        ProgressBar[i]=new QProgressBar(this);
        ProgressBar[i]->setFixedSize(120,60);
        ProgressBar[i]->setRange(0,100);
        ProgressBar[i]->hide();
        ProgressBar[i]->setStyleSheet("QProgressBar{color:white;background-color:rgb(0xf0,0xf0,0xf0)}");
        ProgressBar[i]->setProperty("color",true);

        Layouts[i%6]->addWidget(button[i]);

        if(i/6==0)
            Layouts[i%6]->addSpacing(5);

        Layouts[i%6]->addWidget(ProgressBar[i]);

        connect(button[i],SIGNAL(clicked(bool)),this,SLOT(buttonPressed()));

        connect(((MainWindow *)pKeyviaMainWindow),SIGNAL(relayCloneProgressBarValue(int,int,bool)),this,SLOT(setProgressBarValue(int,int,bool)));
    }


    connect(((MainWindow *)pKeyviaMainWindow),SIGNAL(relayCloneNoteString(QString)),this,SLOT(setCloneNoteString(QString)),Qt::DirectConnection);
    connect(((MainWindow *)pKeyviaMainWindow),SIGNAL(relayProgressBarValue(int,int)),this,SLOT(setFileProgressBarValue(int,int)));

    pPreButton=new QPushButton(this);
    pNextButton=new QPushButton(this);
    pStartButton=new QPushButton(this);
    pExitButton=new QPushButton(this);

    pPreButton->setStyleSheet("QPushButton::focus{border: 3px solid blue;padding:-1;};");
    pNextButton->setStyleSheet("QPushButton::focus{border: 3px solid blue;padding:-1;};");
    pStartButton->setStyleSheet("QPushButton::focus{border: 3px solid blue;padding:-1;};");
    pExitButton->setStyleSheet("QPushButton::focus{border: 3px solid blue;padding:-1;};");

    pPreButton->setText(tr("Pre"));
    pNextButton->setText(tr("Next"));
    pStartButton->setText(tr("Make"));
    pExitButton->setText(tr("Exit"));



    pPreButton->setFixedSize(80,45);
    pNextButton->setFixedSize(80,45);
    pStartButton->setFixedSize(80,45);
    pExitButton->setFixedSize(80,45);

    floorPreNext->addSpacing(20);
    floorPreNext->addWidget(pPreButton);
    floorPreNext->addSpacing(10);
    floorPreNext->addWidget(pStartButton);
    floorPreNext->addSpacing(10);
    floorPreNext->addWidget(pExitButton);
    floorPreNext->addSpacing(10);
    floorPreNext->addWidget(pNextButton);



    QHBoxLayout *floorfileProgressBar=new QHBoxLayout();
    fileProgressBar=new QProgressBar(this);
    fileProgressBar->setFixedSize(260,30);
    fileProgressBar->setRange(0,100);
    fileProgressBar->hide();
    fileProgressBar->setStyleSheet("QProgressBar{color:white;background-color:rgb(0xf0,0xf0,0xf0)}");

    fileProgressBarNote =new QLabel(this);
    fileProgressBarNote->setFixedWidth(100);

    floorfileProgressBar->addStretch();
    floorfileProgressBar->addWidget(fileProgressBar);
    floorfileProgressBar->addWidget(fileProgressBarNote);
    floorfileProgressBar->addStretch();



    KeyviaSettingZoneVLayout->addStretch();
    KeyviaSettingZoneVLayout->addLayout(floorPreNext);
    KeyviaSettingZoneVLayout->addLayout(floorfileProgressBar);
    KeyviaSettingZoneVLayout->addLayout(floorNote);

    note=new QLabel(this);

    floorNote->addSpacing(10);
    floorNote->addWidget(note);
    floorNote->addStretch();

    note->setText(tr("Select The Parameters"));

    stylestrDown="QPushButton::focus{border: 3px solid blue;padding:-1;};";
    stylestrUP="QPushButton::focus{border: 3px solid blue;padding:-1;} QPushButton{color: rgba(255, 255, 255, 255);background-color: rgba(128, 128, 128, 255);border:0px solid blue;border-radius:2px;padding-left:0px;padding-top:0px;};";

    connect(pPreButton,SIGNAL(clicked(bool)),this,SLOT(preButtonPressed()));
    connect(pStartButton,SIGNAL(clicked(bool)),this,SLOT(StartButtonPressed()));
    connect(pNextButton,SIGNAL(clicked(bool)),this,SLOT(NextButtonPressed()));
    connect(pExitButton,SIGNAL(clicked(bool)),this,SLOT(ExitButtonPressed()));

    refreshButtonHidenShow();

}
void KeyviaRemoteCloneWidget::setFileProgressBarValue(int value,int max)
{

    if((value==0)&&(max==0))
    {
        fileProgressBar->hide();
        fileProgressBarNote->setText("");
        return;
    }
    else
        if(fileProgressBar->isHidden())
            fileProgressBar->setHidden(false);

    fileProgressBar->setMaximum(max);
    fileProgressBar->setValue(value);

    fileProgressBarNote->setText(QString::number(value/2)+"KB/"+QString::number(max/2)+"KB");


}
void KeyviaRemoteCloneWidget::initProgressBarValue()
{
    for(int i=0;i<32;i++)
        ProgressBar[i]->setValue(0);

    fileProgressBar->setValue(0);

}

void KeyviaRemoteCloneWidget::refreshButtonText()
{
    refreshButtonHidenShow();
}
void KeyviaRemoteCloneWidget::buttonPressed()
{
    QPushButton *btn = (QPushButton *)sender();
    int objectName = btn->objectName().toInt();

    if(objectName<sRemoteCloneStringList.length())
    {
        bool *enable=bRemoteCloneList.at(objectName);

        if(*enable)
            *enable=false;
        else
            *enable=true;

        if(*enable)
        {
            button[objectName]->setText(sRemoteCloneStringList.at(objectName) +tr("\n√"));
            button[objectName]->setStyleSheet(stylestrDown);

            if(objectName==0)
            {
                button[1]->setText(sRemoteCloneStringList.at(1) +tr("\n×"));
                button[1]->setStyleSheet(stylestrUP);
                bool *enable=bRemoteCloneList.at(1);
                *enable=false;
            }
            else if(objectName==1)
            {
                button[0]->setText(sRemoteCloneStringList.at(0) +tr("\n×"));
                button[0]->setStyleSheet(stylestrUP);
                bool *enable=bRemoteCloneList.at(0);
                *enable=false;
            }

        }
        else
        {
            button[objectName]->setText(sRemoteCloneStringList.at(objectName) +tr("\n×"));
            button[objectName]->setStyleSheet(stylestrUP);


        }
    }

}

void KeyviaRemoteCloneWidget::preButtonPressed()
{

    if(sRemoteCloneStringList.length()==0)
        return;

    int maxPage=1+sRemoteCloneStringList.length()/6;

    iCurrentPage=(iCurrentPage+maxPage-1)%maxPage;

    refreshButtonHidenShow();

}
void KeyviaRemoteCloneWidget::ExitButtonPressed()
{
    this->hide();
}


void KeyviaRemoteCloneWidget::NextButtonPressed()
{

    if(sRemoteCloneStringList.length()==0)
        return;

    int maxPage=1+sRemoteCloneStringList.length()/6;

    iCurrentPage=(iCurrentPage+1)%maxPage;
    refreshButtonHidenShow();

}
void KeyviaRemoteCloneWidget::StartButtonPressed()
{
    bStartCloneData=true;
}

void KeyviaRemoteCloneWidget::refreshButtonHidenShow()
{


    for(int i=0;i<32;i++)
    {

        if(i>=sRemoteCloneStringList.length())
            return;


        if(button[i]->isVisible())
        {
            if((i<iCurrentPage*6)||(i>=(iCurrentPage*6+6)))
            {
                button[i]->hide();
                ProgressBar[i]->hide();
            }
        }
        else
        {
            if((i>=iCurrentPage*6)&&(i<(iCurrentPage*6+6)))
            {
                button[i]->show();
                ProgressBar[i]->show();
            }
        }

        bool *enable=bRemoteCloneList.at(i);

        if(*enable)
        {
            button[i]->setText(sRemoteCloneStringList.at(i) +tr("\n√"));
            button[i]->setStyleSheet(stylestrDown);
        }
        else
        {
            button[i]->setText(sRemoteCloneStringList.at(i) +tr("\n×"));
            button[i]->setStyleSheet(stylestrUP);
        }

    }

}

void KeyviaRemoteCloneWidget::setCloneNoteString(QString str)
{
    note->setText(str);
}

void KeyviaRemoteCloneWidget::setProgressBarValue(int index,int value,bool color)
{
    if(index>sRemoteCloneStringList.length())
        return;

    ProgressBar[index]->setValue(value);


    if((index/6)!=iCurrentPage)
    {
        iCurrentPage=index/6;
        refreshButtonHidenShow();
    }


    if(color)
    {

        if(!(ProgressBar[index]->property("color").toBool()))
        {
            ProgressBar[index]->setProperty("color",true);
            ProgressBar[index]->setStyleSheet("QProgressBar{color::rgb(0xf0,0xf0,0xf0);background-color:rgb(0xf0,0xf0,0xf0)}");
        }
    }
    else
    {
        if((ProgressBar[index]->property("color").toBool()))
        {
            ProgressBar[index]->setProperty("color",false);
            ProgressBar[index]->setStyleSheet("QProgressBar{color::rgb(0x55,0x0,0x55);background-color:rgb(0x55,0x55,0x55)}");
        }
    }

}


void  showHexData(QByteArray data)
{

    QByteArray tmpReDaa=data.toHex();
    for (int i = data.size()*2; i > 0; i--)
    {
        tmpReDaa.insert(i, " ");
        i--;
    }


    qDebug()<<tmpReDaa;

}



KeyviavirtualPushButton::KeyviavirtualPushButton(QWidget *parent)
{
    (void)parent;
    connect(this,SIGNAL(clicked(bool)),this,SLOT(emit_ev_siganl_slot()));
}

void KeyviavirtualPushButton::getInputMessage(input_event ev){
    ev_inner =ev;
    emit click();
}

void KeyviavirtualPushButton::emit_ev_siganl_slot(){
    emit ev_siganl(ev_inner);
}
