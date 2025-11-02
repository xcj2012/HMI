#ifndef COMMONINCLUDE_H
#define COMMONINCLUDE_H
#include <QtGui>
#include <QtNetwork>
#include "windowdefault.h"
#include "dbtrans.h"
#include "windows.h"
#include<QFile>
#include<QMessageBox>
#include<QComboBox>
#include<QFileDialog>
#include<QPrinter>
#include<QPrintDialog>
#include<QTableWidgetItem>
#include<QMenu>
#include<QGridLayout>
#include<QLineEdit>
#include<QSettings>
#include<QDomDocument>
#include<QDomElement>
#include<QTimer>
#include<QProgressBar>
#include<QMap>
#include<QTimer>
#include"inifile.h"
#include<QSettings>
#include<QProgressBar>
#include<QItemDelegate>
#include<QComboBox>
#include<QStandardItem>
#include<QStandardItemModel>
#include<QSpinBox>
#include<QDoubleSpinBox>
//#include<QTest>
#define INTERNATIONAL
#define     DEVICES_PATH                   "/Station/"
#define     MODULELIBRARY_PATH             "/ModuleLibrary/"
#define     OFF_LINE  0x01
#define     ON_LINE  0x02
#define     MAINOS  0x01
#define     NOMAINOS  0x00
#define     PARAFILE  0x02
#define START_UPLOAD 0x01
#define FINISH_UPLOAD 0x02
#define TIMEOUT_UPLOAD 0x03
#define ERROR_UPLOAD 0x04
#define CHINA_DPI 0x02
#define CHINA_SPI 0x01
#define SETTING 0x01
#define CONNECT 0x02
#define CONNECT_COM 0x01
#define CONNECT_TCP 0x02
typedef unsigned short int      uint16;
typedef unsigned long int       uint32;
#define ReversWord(A)  ((((uint16)(A) & 0xff00) >> 8)|(((uint16)(A) & 0x00ff) << 8))
#define ReversDWord(A)  ((((uint32)(A) & 0xff000000) >> 24)|(((uint32)(A) & 0x00ff0000) >> 8) |\
    (((uint32)(A) & 0x0000ff00) << 8) | (((uint32)(A) & 0x000000ff) << 24))
#define CONVERTFLOAT		_ConvertFloat
#define CONVERTDWORD		_ConvertDword
#define CONVERTWORD		_ConvertWord

#define START_DOWNLOAD 0x01
#define FINISH_DOWNLOAD 0x02
#define TIMEOUT_DOWNLOAD 0x03
#define ERROR_DOWNLOAD 0x04
#define NEXT_DOWNLOAD 0x05
#define FILE_QUERY 0x06
#define From_Device2Local 0x01
#define From_Local2Device 0x02
#define TYPE_COMBOX 0x01
#define TYPE_LINEDIT 0x02;
#define INDEX_TYPE 0x01
#define INDEX_NAME 0x02
#define INDEX_BAUD 0x03
#define INDEX_STOP 0x04
#define INDEX_DATA 0x05
#define INDEX_PROVITY 0x06
#define MAX_AI_NUM 100
#define ADDRMAP_NULL 0
#define ADDRMAP_IEC104 1
#define ADDRMAP_MODBUS 2
//#define     PACKAGE_FILE
using namespace std;
//文件传输操作类型
enum EFileOperateType
{
    OPT_FILE_READ_TRANSPORT = 0,        //透明传输读取
    OPT_FILE_READ_START,
    OPT_FILE_READ_END,
    OPT_FILE_WRITE_TRANSPORT,
    OPT_FILE_WRITE_START,
    OPT_FILE_WRITE_END,
};


//HMI升级   类别: 0 - 应用程序  1 - 主接线图   2 - 多语言   3 - 重启
enum EFileType
{
    FT_KF1300 = 0,      //应用程序
    FT_MAINWIRE,        //主接线图
    FT_LANGUAGE,        //多语言
    FT_RESETHMI,        //重启
};

//传送类型
#define STARTFRAME      0    //开始帧
#define STOPFRAME       1    //结束帧
#define NORMALFRAME     2    //正常帧
#define RESETHMIFRAME   3    //重启HMI
#define CONNECTHMIFRAME   4    //连接HMI

#define PRE_TRANSTPFILEFRAME_MAXLENGTH     512       //透明文件传输帧 每帧的最大长度


//共用的每帧的结构个数
#define PREFRAME_MAXCOUNT      40

//文件传输帧 每帧的最大长度
#define PRE_FILEFRAME_MAXLENGTH     1024

//测量源有效标识
#define SOURCEVALIED     0x55AA33CC

//配置文件的 各类数据的偏移量
#define    PASSWORD_OFFSET         0
#define    PASSWORD_LENGTH         25
#define    LANGUAGE_OFFSET         25
#define    LANGUAGE_LENGTH         2
#define    COMMUNICATION_OFFSET    27

//主接线图对话框中  小窗的宽\高
#define     MAX_SMALLFRAME_WIDTH    50
#define     MIN_SMALLFRAME_HEIGTH   50
#define LOWORD(l)           ((WORD)((DWORD)(l) & 0xffff))
#define HIWORD(l)           ((WORD)((DWORD)(l) >> 16))
#define LOBYTE(w)           ((BYTE)((DWORD)(w) & 0xff))
#define HIBYTE(w)           ((BYTE)((DWORD)(w) >> 8))
#define LHBYTE(w)           ((BYTE)(HIBYTE(LOWORD((DWORD)(w)))))
#define LLBYTE(w)           ((BYTE)(LOBYTE(LOWORD((DWORD)(w)))))
#define HHBYTE(w)           ((BYTE)(HIBYTE(HIWORD((DWORD)(w)))))
#define HLBYTE(w)           ((BYTE)(LOBYTE(HIWORD((DWORD)(w)))))
#define     DEVICE_KF1300    0x1000001
#define     DEVICE_KF1300S   0x1000002
#define     DEVICE_KF6500S   0x1000004
#define     DEVICE_KF6520    0x1000008
#define     DEVICE_KF6530   0x1000010
#define     DEVICE_KF6521   0x1000020
#define     DEVICE_KF6531   0x1000040
#define     DEVICE_KF6533   0x1000080
#define     DEVICE_KF6534   0x1000100
#define     DEVICE_KF6535   0x1000200
#define     DEVICE_KF6560   0x1000400
#define     DEVICE_KF6561   0x1000800
#define     DEVICE_KF6570   0x1001000
#define     DEVICE_KF6580   0x1002000
#define     DEVICE_KF6581   0x1004000
#define     DEVICE_KF1300V2    0x1008000
#define     STR_KF1300    "KF1300"
#define     STR_DCP3L    "DCP3L"
#define     STR_DCP3    "DCP3"
#define     STR_KF1305S   "KF1305S"
#define     STR_KF6500S   "KF6500S"
#define     STR_KF6520    "KF6520"
#define     STR_KF6530   "KF6530"
#define     STR_KF6521   "KF6521"
#define     STR_KF6531   "KF6531"
#define     STR_KF6533   "KF6533"
#define     STR_KF6534   "KF6534"
#define     STR_KF6535   "KF6535"
#define     STR_KF6560   "KF6560"
#define     STR_KF6561   "KF6561"
#define     STR_KF6570   "KF6570"
#define     STR_KF6580   "KF6580"
#define     STR_KF6581   "KF6581"
#define     STR_KF1300V2    "KF1300V2"

#define    DEV_DCP3L 0x01
#define    DEV_DCP3 0x02
#define    DEV_KF65 0x04
#define    DEV_KF65S 0x08
//发送\接受消息信息结构
struct TRXMessage
{
    BYTE   type;     //接受还是发送  0: 发送  1 接受
    BYTE   id;       //对象,代表该消息是什么类型的消息
    BYTE   reserve1;
    BYTE   reserve2;
    QByteArray    data;
};


struct TFileTransmitMessage         //wen jian chuan shu
{
    char fileName[32];
    DWORD fileLength;
    WORD frameCount;
    WORD CRC;
    bool  isDownload;
    bool res1;
    WORD  res2;
};

//通信方式
enum TCommunicationType {
    NetConnect,
    SerialConnect
};

//用户基本
enum TUserClass
{
    GucessUser,
    AdvancedUser,
    AdministratorUser,
    SupperUser,
};
enum Time_Zone {
    GERMANY= 37,
    PAKISTAN =70,
    CHINA =80,
};
struct UserPassword
{
    char			chNormalPassWord [8];		//普通密码
    char			chAdminPassWord [8];		//管理员密码
    UserPassword()
    {
        memset(this->chAdminPassWord,0,8);
        memset(this->chAdminPassWord,0,8);
    }
};

//全局变量
extern QString           strCurrentModuleName;      //Current module name
extern QString           strCurrentDeviceName;      //Current device name
extern QString           strCurrentDeviceType;
extern QString           strCurrentModuleType;
extern QString           strOnline_ModuleType;

extern int           iCurrentModuleType;
//extern QString           CurrentDeviceType;
extern int               DownAndUpLength;      //Current device name
extern volatile  bool    isConnectedToService;                  //是否连接到服务器
extern volatile  TCommunicationType    communicationType;       //连接方式        0-网口; 1-串口
extern TFileTransmitMessage g_fileTransmitMessage;

//upload file data buffer
extern BYTE  uploadFileData[0xFFFFFF];
//Download file data buffer
extern BYTE  DownloadFileData[0xFFFFFF];

//User class
extern TUserClass  currentUserType;
extern char  admintUserPassword[9];
extern char  advancedUserPassword[9];
extern char  normalUserPassword[9];
extern QByteArray  Fun_author;
//Language id
extern QString currentLanguage;
extern int iLanguageID;
//DB transltor
extern CDBTranslator g_dbTranslator;
extern BYTE dbTransatorBuf[0xFFFFFF];

//transltor
extern QTranslator *g_appTranslator;

extern int TimeZone_I;
extern int Little_Flag;
extern QString LOCLALOAD_PATH;
extern BYTE CheckBuf[0xFFFFFF];
extern QString Upload_FilePath;
extern QString Upload_DirPath;
extern QString OneKey_BackUpPath;
extern QString OneKey_RestorePath;
extern QString Upload_HMIPath;
extern QString Upload_MimicPath;
extern QString Upload_MPUPath;
extern QString Upload_IECPath;
extern QString Upload_CIDPath;
extern int MainOS_Flag;
extern UserPassword Online_Pwd;
extern QTimeZone localPosition;
extern QString g_FilePath;
extern bool g_online;
/*********************通信方面的全局变量或宏**************************/

//帧的起始码
#define FRAMESTARTCODE      0X68

// 功能码定义
#define FUN_OK			00		//确认
#define FUN_IDLE		01		//空闲
#define FUN_READ		02		//读取指定对象
#define	FUN_READSPE		03		//读取特定对象
#define FUN_FROZEN		07		//冻结电度
#define FUN_FROZENZERO		08		//冻结电度并清零
#define FUN_READPARA		12		//读指定对象的属性
#define	FUN_WRITEVALUE		13		//写指定数据对象的值
#define FUN_WRITEWPARA		14		//写指定数据对象的属性
#define FUN_CREATENEW		15		//创建新的数据对象集
#define	FUN_DELETE		16		//删除数据对象集
#define FUN_SET			17		//替代指定数据对象的值
#define	FUN_CANCELSET		18		//取消替代指定数据对象的值
#define	FUN_SELECT		20		//选择指定的数据对象
#define FUN_SELECTVALUE		21		//带值的对象选择
#define FUN_OPERATE		22		//操作指定的数据对象
#define FUN_CANCELSELECT	23		//取消指定数据对象的选择操作
#define FUN_DIROPER		24		//直接操作指定的数据对象

#define FUN_READFILE		31		//读文件操作
#define FUN_WRITEFILE		32		//写文件操作
#define FUN_DELETEFILE		33		//删除文件操作
#define FUN_DATAREPORT		40		//数据对象值报告
#define FUN_READPTRREPORT	41		//基于读指针的事项查询
#define FUN_WRITEPTRPEPORT	42		//基于写指针的事项查询服务
#define FUN_BUFFERREPORT	43		//基于缓冲区偏移量的事项查询服务
#define FUN_TIMEREPORT		44		//基于时标的事项查询服务
#define	FUN_COMMON		50		//通用功能吗
#define FUN_ANSWER		0x80		//基于时标的事项查询服务


//对象定义
#define OBJ_NULL		0		//空
#define OBJ_AI			1		//遥测
#define OBJ_AIQUA		2		//带品质的遥测
#define OBJ_AIBURST		3		//变化的遥测
#define	OBJ_BI			8		//单点遥信
#define	OBJ_BIGROUP		10		//成组单点遥信
#define OBJ_BIQUE		11		//带品质描述的单点遥信
#define OBJ_BIDOUBLE		12		//双点遥信
#define OBJ_BIDOUBLEQUA		13		//带品质描述的双点遥信
#define OBJ_BIBRUST		14		//单点变化遥信
#define OBJ_BIDOUBLEBRUST	15		//双点变化遥信
#define OBJ_BISEQ		16		//单点的事项顺序记录
#define OBJ_BIDOUBLESEQ		17		//双点的事项顺序记录
#define OBJ_CI			20		//电度计数值
#define OBJ_CIQUA		21		//带品质描述的电度计数值
#define OBJ_RM		22		//保护遥测
#define OBJ_RMQUA		22		//带品质的保护遥测
#define	OBJ_HISTORY		26		//历史数据
#define OBJ_BO			30		//单点遥控数据
#define OBJ_BODOUBLE		31		//双点遥控数据
#define OBJ_AO			32		//遥调
#define OBJ_TQ			34		//同期
#define OBJ_OUTPUT		35		//传动
#define OBJ_COMCOMMON		36		//通用对象  定值复制、手动录波、模拟报告等
#define	OBJ_SET                 40		//保护定值
#define OBJ_CURRENTSETAREA	41		//当前保护定值区号
#define OBJ_SOFTBOARD		42		//保护软压板
#define OBJ_PUBLICSET           43              //公共定值
#define OBJ_CF			44		//系数
#define OBJ_BB			45		//变比
#define OBJ_RELAYALARM		46		//保护告警报告
#define	OBJ_RELAYSTART		47		//保护事项
#define	OBJ_RELAYACTION		48		//保护动作报告
#define OBJ_MEMORYUNIT		50		//存贮单元
#define OBJ_OPERATEEVENT	51		//操作事件
#define OBJ_ERRORMSG		52		//异常信息
#define OBJ_VERSION		53		//系版本信息
#define OBJ_NETCONFIG		54		//网络配置
#define OBJ_SAFEMSG		55		//平安报文 心跳报文
#define OBJ_DEVICESTATUE	56		//设备状态
#define OBJ_PORTFRAME		57		//规约报文
#define OBJ_DEVICEINFO      58
#define OBJ_CLOCK		60		//相对时钟
#define OBJ_ABSCLOCK		61		//绝对时钟
#define OBJ_FILEDATA		62		//文件数据
#define	OBJ_FILEDISP		63		//文件描述
#define OBJ_VARIAL		64		//变量类型
#define OBJ_MODTYPE		65		//系数整定类型
#define OBJ_REBOOT		66		//系统复位
#define	OBJ_TTRANSPORT		67		//透明数据
#define OBJ_FILELIST   68	//录波目录
#define OBJ_LICENSE   69	//License
#define OBJ_INCHANNELSOURCE	70		//模拟输入通道源
#define	OBJ_CFGWORD		75		//读取配置字
#define OBJ_INCHANNELRANGE	71		//模拟输入通道范围      // 模拟通道校正
#define OBJ_PARAMCONFIG		80		//系统配置参数
#define OBJ_MAPBIT		81		//镜像位
#define OBJ_TZCOUNTER		82		//跳闸次数
#define OBJ_FL                  83		//测距

#define OBJ_ENV                 86		//
#define OBJ_RC                87		//测距

//标识定义
#define ID_OK                   0                //确认帧
#define ID_GETABSCLOCK          1               //获得绝对时钟
#define ID_SETABSCLOCK          2                //设置绝对时钟
#define ID_NETCONFIG            3                //网络配置
#define ID_GETAI                4                //读取遥测
#define ID_SETAI                5                //设置遥测
#define ID_SETAITEST            6                //设置遥测测试
#define ID_CANCELAITEST         7                //取消遥测测试
#define ID_GETBI                8                //读取遥信
#define ID_SETBI                9                //设置遥信
#define ID_GETBIPARAM           10                //读取遥信
#define ID_SETBIPARAM           11                //设置遥信
#define ID_SETBITEST            12               //设置遥信测试
#define ID_CANCELBITEST         13               //取消遥信测试

#define ID_DEVICETYPE			18				  //装置类型
#define ID_MODULERESET          19               //模块重启
#define ID_MODULEVERSION        20               //模块版本
#define ID_MODULESTATUS         21               //模块状态
#define ID_GETCOMMADDRESS       22               //读取通信地址
#define ID_SETCOMMADDRESS       23               //设置通信地址
#define ID_GETSYSTEMCTRLWORD    24               //读取系统控制字
#define ID_SETSYSTEMCTRLWORD    25               //设置系统控制字

#define ID_GETCI                26               //读取电镀
#define ID_SETCI                27               //设置单个电镀
#define ID_GETBO                28               //读取遥控
#define ID_SETBO                29               //设置遥控
#define ID_GETBOPara            30               //读取遥控属性
#define ID_SETBOPara            31               //设置遥控属性

#define ID_GETSET               32               //获取定值
#define ID_SETSET               33               //设置定值
#define ID_GETCFG               34               //获取配置字
#define ID_SETCFG               35               //设置配置字
#define ID_GETSETAREA           36               //获得定值区
#define ID_SETSETAREA           37               //设置定值区
#define ID_COPYSETAREA          38               //复制定值区


#define ID_GETCF                39               //获得系数
#define ID_SETCF                40               //设置系数
#define ID_GETFL                41               //获得测距
#define ID_SETFL                42               //设置测距

#define ID_GETPUBLICSET         50               //获取公共定值
#define ID_SETPUBLICSET         51               //设置公共定值

#define ID_GETSW                60               //获取软压板
#define ID_SETSW                61               //设置软压板
#define ID_GETINCHNNELRANGE     70               //获取输入通道范围
#define ID_SETINCHNNELRANGE     71               //设置输入通道范围
#define ID_GETINCHNNELSOURCE    72               //获取输入通道源
#define ID_SETINCHNNELSOURCE    73               //设置输入通道源
#define ID_GETINCHNNELMANUAL    74               //获取输入通道手动校正
#define ID_SETINCHNNELMANUAL    75               //设置输入通道手动校正
#define ID_GETCHNNELAUTO        76               //获取通道自动校正  输入\输出
#define ID_CALIBRCHNNELAUTO     77               //校正
#define ID_SETCHNNELAUTO        78               //设置通道自动校正  输入\输出

#define ID_GETOUTCHNNELPARAM     80               //获取输出通道属性
#define ID_SETOUTCHNNELPARAM     81               //设置输出通道属性

#define ID_GETMAPBIT            85                //镜像为
#define ID_SETMAPBIT            86                //镜像为

#define ID_TESTREPORT           90                //模拟报告
#define ID_TESTRECORD           91                //模拟录波
#define ID_CLEARREPORT          92                //报告清除
#define ID_TESTTC               93                //传动
#define ID_PORTPROTOCOL         94                //模块端口报文
#define ID_PORTBUFFER           95                //模块端口缓冲区数据

#define ID_TRIPREPORT           100               //动作报告
#define ID_ALARMREPORT          101               //告警报告
#define ID_PROTECTEVENT         102               //保护事项
#define ID_OPERATOREVENT        103               //操作事项
#define ID_SOE                  104               //SOE
#define ID_BITEVENT             105               //变位事项
#define ID_HISTORYDATA          106               //历史数据
#define ID_RUNLOG               107               //运行日志
#define ID_TRIPCOUNT            108               //动作次数
#define ID_TRIPCOUNTCLEAR       109               //动作次数清零

#define ID_READFILE             110               //上装文件
#define ID_WRITEFILE            111               //下载文件


#define ID_TRANSPREADFILE             112           //透明传输上装文件
#define ID_TRANSPWRITEFILE            113           //透明传输下装文件
#define ID_HMIREADFILE                114           //向HMI上装文件
#define ID_HMIWRITEFILE               115           //向HMI下装文件
#define ID_REMOTESELECT             116           //遥控选择
#define ID_SELECTEXEC            117           //遥控执行
#define ID_SELECTCANCEL                118           //预置取消
#define ID_GETRM                119           //保护测量量
#define ID_SETRM                120                //设置保护遥测
#define ID_SETRMTEST            121                //设置保护遥测测试
#define ID_CANCELRMTEST         122                //取消保护遥测测试
#define ID_GETCHANNELCHOSE      123					//读取通道关联
#define ID_SETCHANNELCHOSE      124					//设置通道关联
#define ID_GETTIMESETTING      125					//get Time setting
#define ID_SETTIMESETTING      126					//set Time setting
#define ID_GetTIMEANDDST      127					//set Time setting
#define ID_SetTIMEANDDST      128
#define ID_GETDBI                129                //读取双遥信
#define ID_DPISOE                  130               //DPI  SOE
#define ID_GetRecord_List                  131               //Get Record file list
#define ID_LICENSE_VER        132               //License
#define ID_ENVIRONMENT        133               //environment
#define ID_HEARTBEAT        134               //Heart beat
#define ID_GETRCATTRIBUTE        135               //RC Attribute
#define ID_SETRCATTRIBUTE        136               //RC Attribute

#define ID_LENTHERR      1					//文件长度错
#define ID_MeMRYEER      2					//内存分配错
#define ID_READERR      3					//文件读取错
#define ID_WRITEERR      4					//文件写入错
#define ID_TiMEERR      5					//超时错
#define ID_CRCERR      6					//校验错
#define ID_ABORTERR      7					//强制中断
#define ID_UNKWONFILE      8					//强制中断
//帧头的格式
struct TxFrameHead
{
    BYTE    startCode;		//起始字节
    BYTE    lengthLow;		//帧长低字节
    BYTE    LengthHigh;		//帧长高字节
    BYTE    destinationAddrLow;		//目的地址
    BYTE    destinationAddrHigh;	//目的地址
    BYTE    sourceAddrLow;         //目的地址
    BYTE    sourceAddrHigh;        //目的地址
    BYTE    transmissionControl;  //传输层控制字节
    BYTE    APPControl;          //应用层控制字节
};

//帧头的格式
struct RxFrameHead
{
    BYTE    start;		//起始字节
    BYTE    lengthLow;		//帧长低字节
    BYTE    LengthHigh;		//帧长高字节
    BYTE    destinationAddrLow;		//目的地址
    BYTE    destinationAddrHigh;		//目的地址
    BYTE    sourceAddrLow;         //目的地址
    BYTE    sourceAddrHigh;        //目的地址
    BYTE    transmissionControl;  //传输层控制字节
    BYTE    APPControl;          //应用层控制字节
    BYTE    functionCode;	//功能码
    BYTE    moduleStatus;	//子站状态
    BYTE    objectType;		//对象类型
    BYTE    limitWord;	//对象限定词
    BYTE    Range;			//变程
};



//模块对象


#define		ES_MAX_LINE		254
#define		MAX_FD_NUM		32              //错误的gesh
#define		KF65_MAX_FD_NUM		48              //错误的
#define		MAX_CFG_NUM		16              //配置字个数
#define		KF13V2_MAX_CFG_NUM	16              //配置字个数
#define		KF65_MAX_CFG_NUM	32              //配置字个数
#define		KF13V1_CFG_NUM		16              //配置字个数
#define         KF13_MAX_GROUP_NUM           16          //定值区个数
#define         KF13S_MAX_GROUP_NUM           16          //定值区个数
#define         KF65_MAX_GROUP_NUM           16          //定值区个数
#define		NAME_MAX_LEN		128
#define		SYMBOL_MAX_LEN		16
#define		UNIT_MAX_LEN		8
#define		PUB_MAX_CFG_NUM	32              //
#define		SET_MAX_RSV_NUM	16              //
#define         KF13S_MAX_NAME_NUM           32          //
#define         KF65S_MAX_NAME_NUM           20          //
#define         KF65V2_MAX_NAME_NUM           20          //
#define         KF13V1_MAX_NAME_NUM           32          //
#define         KF13V2_MAX_NAME_NUM           32          //
#define		KF13S_SET_RSV_NUM	3              //
#define		KF65S_SET_RSV_NUM	3              //
#define         KF65V2_SET_RSV_NUM           3          //
#define         KF13V1_SET_RSV_NUM           3          //
#define         KF13V2_SET_RSV_NUM           3          //
#define         VER_MAX_NUM          16          //
//*************************************************
//
//以下为保护装置专用数据结构
//
//*************************************************
struct TSYSTIME{
    WORD        Year;                   /*年*/
    BYTE        Month;                  /*月*/
    BYTE        Day;                    /*日*/
    BYTE        Hour;                   /*时*/
    BYTE        Minute;                 /*分*/
    BYTE        Second;                 /*秒*/
    BYTE 		Week;					/*星期*/
    WORD		MSecond;				/*毫秒*/
};


//文件头,用于描述文件的版本、存盘时间等信息
struct TFileHead{
    DWORD		dwSize;			//总长度
    DWORD		wVersion;		//版本号
    //        WORD		wFlag;			//D0：	=1 需要同步模块文件，
    //                                                //	=0 不需同步模块文件
    //                                                //D1：	=1 已同步模块，
    //                                                //	=0 未同步模块
    DWORD		dwMagic;		//修改掩码,记录文件是否进行过修改
    TSYSTIME	sysTime;		//修改时间
    //char cVer[10];
    WORD		dwRev;
    DWORD		dwCheck;		//文件头校验，采用CRC校验
};
//文件头,用于OS文件的版本、存盘时间等信息
struct TFileHead_OS{
    DWORD		dwSize;			//总长度
    char		Version[VER_MAX_NUM];		//版本号
    //        WORD		wFlag;			//D0：	=1 需要同步模块文件，
    //                                                //	=0 不需同步模块文件
    //                                                //D1：	=1 已同步模块，
    //                                                //	=0 未同步模块
    DWORD		dwMagic;		//修改掩码,记录文件是否进行过修改
    TSYSTIME	sysTime;		//修改时间
    WORD		dwRev;
    DWORD		dwCheck;		//文件头校验，采用CRC校验
    TFileHead_OS()
    {
        memset(this,0,sizeof(TFileHead_OS));
    }
};
struct FILE_LEN{
    char        name[32];                   /*年*/
    DWORD        Len;                  /*月*/
    FILE_LEN()
    {
        memset(this, 0, sizeof(FILE_LEN));
    }
};
//常规参数文件配置表
struct TParaConfigTable{
    DWORD		dwDevID;			//设备ID
    char		strHostName[16];		//主机名
    WORD		wAddress;			//本设备地址
    WORD		wMainAddr;			//上位机地址
    WORD		wTYPE;				//模块类型
    WORD		wCRC;				//程序CRC码
    char		chPassWord1[8];			//密码1
    char		chPassWord2[8];			//密码2
    DWORD		dwControl;                              //D0=1遥控允许
    //D1=1 遥调允许
    //D2=1 对钟允许
    //D3=1 遥测上传乘系数
    //D4=1 电度上传乘系数
    //D5=1 异常数据主动上报
    //D6=1 电度定时上发主站
    //D7=1 是否产生操作事件
    WORD		wAIFCycle;			//电度冻结周期(分钟)
    WORD		wCIFCycle;			//遥测冻结周期(分钟)
    WORD		wDICount;			//直接模拟采样点个数
    WORD		wDAICount;			//直接数字采样点个数
    WORD		wAICount;			//遥测个数
    WORD		wBICount;			//遥信个数
    WORD		wDBICount;			//双点遥信个数
    WORD		wCICount;			//电度个数
    WORD		wSPICount;			//SPI个数
    WORD		wBCDCount;			//BCD个数
    WORD		wBOCount;			//遥控个数
    WORD		wAOCount;			//遥调个数
    WORD		wSerCount;			//串口个数
    WORD		wCanCount;			//CAN网端口个数
    WORD		wEthCount;			//以太网端口个数
    WORD		nLanguageNo;
    WORD		Rsv[12];			//备用
};


//KF13系列保护描述文件配置表
struct T130_RelayDispTable{
    WORD		wInChannelSrcCount;			//通道源个数
    WORD		wInChannelCount;			//通道个数
    WORD		wOutChannelCount;			//输出通道
    WORD		wCFCount;				//系数个数
    WORD		wSWCount;				//软压板
    WORD		wConfigWordCount;			//配置字个数
    WORD		wSETCount;				//定值个数
    WORD		wPublicSETCount;			//辅助定值个数
    WORD		wRMCount;				//测量值个数
    WORD		wRECount;				//保护动作个数
    WORD		wDataNameCount;				//数据名称个数
    WORD		wTCCount;				//传动个数
    WORD		wAnalogChannelCount;			//录波模拟通道个数
    WORD		wDigitalChannelCount;			//录波数字通道个数
    WORD		wMapBitObjCount;			//镜像位对象个数
    WORD		Rsv[5];					//备用
};

//KF65系列保护描述文件配置表
struct T650_RelayDispTable{
    WORD		wSWCount;				//软压板
    WORD		wConfigWordCount;			//配置字个数
    WORD		wSETCount;				//定值个数
    WORD		wSETAreaCount;				//定值个数
    WORD		wPublicSETCount;			//辅助定值个数
    WORD            wRTCount;                               //变比个数
    WORD		wCFCount;				//系数个数
    WORD		wRMCount;				//测量值个数
    WORD		wRECount;				//保护动作个数
    WORD            wRWCount;                               //继电器字个数
    WORD		wDataNameCount;				//数据名称个数
    WORD		wTCCount;				//传动个数
    WORD		wMapBitObjCount;			//镜像位对象个数
    WORD            wFLCount;                               //测距子所个数
    WORD		Rsv[2];					//备用
};
struct Pub_RelayDispTable{
    WORD		wInChannelSrcCount;			//通道源个数
    WORD		wInChannelCount;			//通道个数
    WORD		wOutChannelCount;			//输出通道
    WORD		wCFCount;				//系数个数
    WORD		wSWCount;				//软压板
    WORD		wConfigWordCount;			//配置字个数
    WORD		wSETCount;				//定值个数
    WORD		wPublicSETCount;			//辅助定值个数
    WORD		wRMCount;				//测量值个数
    WORD		wRECount;				//保护动作个数
    WORD		wDataNameCount;				//数据名称个数
    WORD		wTCCount;				//传动个数
    WORD		wAnalogChannelCount;			//录波模拟通道个数
    WORD		wDigitalChannelCount;			//录波数字通道个数
    WORD		wMapBitObjCount;			//镜像位对象个数
    WORD		wSETAreaCount;				//定值个数
    WORD            wRTCount;                               //变比个数
    WORD            wRWCount;                               //继电器字个数
    WORD            wFLCount;                               //测距子所个数
    WORD		Rsv[5];					//备用
    int            iDeviceType;
    Pub_RelayDispTable()
    {
        memset(this,0,sizeof(Pub_RelayDispTable));
    }
    void Convert(T650_RelayDispTable m_disp)
    {
        memcpy((char*)&this->Rsv,(char*)&m_disp.Rsv,2);
        this->wCFCount =m_disp.wCFCount;
        this->wConfigWordCount =m_disp.wConfigWordCount;
        this->wDataNameCount =m_disp.wDataNameCount;
        this->wFLCount =m_disp.wFLCount;
        this->wMapBitObjCount =m_disp.wMapBitObjCount;
        this->wPublicSETCount =m_disp.wPublicSETCount;
        this->wRECount =m_disp.wRECount;
        this->wRMCount =m_disp.wRMCount;
        this->wRTCount =m_disp.wRTCount;
        this->wRWCount =m_disp.wRWCount;
        this->wSETAreaCount =m_disp.wSETAreaCount;
        this->wSETCount =m_disp.wSETCount;
        this->wSWCount =m_disp.wSWCount;
        this->wTCCount =m_disp.wTCCount;
    }
    void Convert(T130_RelayDispTable m_disp)
    {
        memcpy((char*)&this->Rsv,(char*)&m_disp.Rsv,5);
        this->wAnalogChannelCount =m_disp.wAnalogChannelCount;
        this->wCFCount =m_disp.wCFCount;
        this->wConfigWordCount =m_disp.wConfigWordCount;
        this->wDataNameCount =m_disp.wDataNameCount;
        this->wDigitalChannelCount =m_disp.wDigitalChannelCount;
        this->wInChannelCount =m_disp.wInChannelCount;
        this->wInChannelSrcCount =m_disp.wInChannelSrcCount;
        this->wMapBitObjCount =m_disp.wMapBitObjCount;
        this->wOutChannelCount =m_disp.wOutChannelCount;
        this->wPublicSETCount =m_disp.wPublicSETCount;
        this->wRECount =m_disp.wRECount;
        this->wRMCount =m_disp.wRMCount;
        this->wSETCount =m_disp.wSETCount;
        this->wSWCount =m_disp.wSWCount;
        this->wTCCount =m_disp.wTCCount;
    }
    T130_RelayDispTable GetT130_DispTable()
    {
        T130_RelayDispTable m_disp;
        memcpy((char*)&m_disp.Rsv,(char*)&this->Rsv,5);
        m_disp.wAnalogChannelCount =this->wAnalogChannelCount;
        m_disp.wCFCount =this->wCFCount;
        m_disp.wConfigWordCount =this->wConfigWordCount;
        m_disp.wDataNameCount =this->wDataNameCount;
        m_disp.wDigitalChannelCount =this->wDigitalChannelCount;
        m_disp.wInChannelCount =this->wInChannelCount;
        m_disp.wInChannelSrcCount =this->wInChannelSrcCount;
        m_disp.wMapBitObjCount =this->wMapBitObjCount;
        m_disp.wOutChannelCount =this->wOutChannelCount;
        m_disp.wPublicSETCount =this->wPublicSETCount;
        m_disp.wRECount =this->wRECount;
        m_disp.wRMCount =this->wRMCount;
        m_disp.wSETCount =this->wSETCount;
        m_disp.wSWCount =this->wSWCount;
        m_disp.wTCCount =this->wTCCount;
        return m_disp;
    }
    T650_RelayDispTable GetT650_DispTable()
    {
        T650_RelayDispTable m_disp;
        memcpy((char*)&m_disp.Rsv,(char*)&this->Rsv,2);
        m_disp.wCFCount =this->wCFCount;
        m_disp.wConfigWordCount =this->wConfigWordCount;
        m_disp.wDataNameCount =this->wDataNameCount;
        m_disp.wFLCount =this->wFLCount;
        m_disp.wMapBitObjCount =this->wMapBitObjCount;
        m_disp.wPublicSETCount =this->wPublicSETCount;
        m_disp.wRECount =this->wRECount;
        m_disp.wRMCount =this->wRMCount;
        m_disp.wRTCount =this->wRTCount;
        m_disp.wRWCount =this->wRWCount;
        m_disp.wSETAreaCount =this->wSETAreaCount;
        m_disp.wSETCount =this->wSETCount;
        m_disp.wSWCount =this->wSWCount;
        m_disp.wTCCount =this->wTCCount;
        return m_disp;
    }
};
typedef struct
{

    //    WORD		wDICount;			//直接模拟采样点个数
    //    WORD		wDAICount;			//直接数字采样点个数
    WORD		wAICount;			//遥测个数
    WORD		wBICount;			//遥信个数
    WORD		wDBICount;			//双点遥信个数
    WORD		wCICount;			//电度个数
    //  WORD		wSPICount;			//SPI个数
    //    WORD		wBCDCount;			//BCD个数
    WORD		wBOCount;			//遥控个数
    WORD		wInChannelCount;			//通道个数
    WORD		wOutChannelCount;			//输出通道
    WORD		wRMCount;				//测量值个数
    //WORD		wDataNameCount;				//数据名称个数
    WORD		wTCCount;				//传动个数
    WORD		wAnalogChannelCount;			//录波模拟通道个数
    WORD		wDigitalChannelCount;			//录波数字通道个数
    WORD		wSize;			//字符宽度
    WORD			Rsv[3];			//备用,预留3 WORD
    //    WORD            wRWCount;                               //继电器字个数
}TNameConfigTable;
//保护数据文件目录
typedef struct
{
    WORD			nSW;				//软压板个数
    WORD			nCFG;				//配置字个数
    WORD			nSET;				//定值个数
    WORD			nSETArea;			//定值区个数
    WORD			nSETAreaCur;		//当前定值区号
    WORD			nSETAreaCurB;		//当前定值区号反码
    WORD			nSystemSET;			//辅助定值个数
    WORD			nRT;				//变比个数
    WORD			nCF;				//系数个数
    WORD			Rsv[7];			//备用,预留14个字节
}T65_TRelayDataTable;
//保护数据文件配置表
struct T13_TRelayDataTable{
    WORD		wInChannelSrcCount;		//通道源类型个数
    WORD		wInChannelCount;		//通道个数
    WORD		wCFCount;			//系数个数
    WORD		wSWCount;			//软压板个数
    WORD		wCFGCount;			//配置字个数
    WORD		wSETCount;			//定值个数
    WORD		wSETAreaCount;                  //定值区个数
    WORD		wSETAreaCurCount;		//当前定值区号
    WORD		wSETAreaCurBCount;		//当前定值区号反码
    WORD		wPublicSETCount;		//辅助定值个数
    WORD		Rsv[6];                         //备用,预留14个字节
};
struct Pub_TRelayDataTable{
    WORD			nRT;				//变比个数
    WORD		wInChannelSrcCount;		//通道源类型个数
    WORD		wInChannelCount;		//通道个数
    WORD		wCFCount;			//系数个数
    WORD		wSWCount;			//软压板个数
    WORD		wCFGCount;			//配置字个数
    WORD		wSETCount;			//定值个数
    WORD		wSETAreaCount;                  //定值区个数
    WORD		wSETAreaCurCount;		//当前定值区号
    WORD		wSETAreaCurBCount;		//当前定值区号反码
    WORD		wPublicSETCount;		//辅助定值个数
    WORD		Rsv[7];                         //备用,预留14个字节
    int            iDeviceType;
    Pub_TRelayDataTable()
    {
        memset(this,0,sizeof(Pub_TRelayDataTable));
    }
    void Convert(T65_TRelayDataTable m_disp)
    {
        memcpy((char*)&this->Rsv,(char*)&m_disp.Rsv,7);
        this->wCFCount =m_disp.nCF;
        this->wCFGCount =m_disp.nCFG;
        this->nRT =m_disp.nRT;
        this->wSETCount =m_disp.nSET;
        this->wSETAreaCount =m_disp.nSETArea;
        this->wSETAreaCurCount =m_disp.nSETAreaCur;
        this->wSETAreaCurBCount =m_disp.nSETAreaCurB;
        this->wSWCount =m_disp.nSW;
        this->wPublicSETCount =m_disp.nSystemSET;

    }
    T65_TRelayDataTable GetT65_DataTable()
    {
        T65_TRelayDataTable m_disp;
        memcpy((char*)&m_disp.Rsv,(char*)&this->Rsv,7);
        m_disp.nCF =this->wCFCount;
        m_disp.nCFG =this->wCFGCount;
        m_disp.nRT =this->nRT;
        m_disp.nSET =this->wSETCount;
        m_disp.nSETArea=this->wSETAreaCount ;
        m_disp.nSETAreaCur =this->wSETAreaCurCount;
        m_disp.nSETAreaCurB =this->wSETAreaCurBCount;
        m_disp.nSW =this->wSWCount;
        m_disp.nSystemSET=this->wPublicSETCount ;
        return m_disp;

    }
    void Convert(T13_TRelayDataTable m_disp)
    {
        memcpy((char*)&this->Rsv,(char*)&m_disp.Rsv,6);
        this->wCFCount =m_disp.wCFCount;
        this->wCFGCount =m_disp.wCFGCount;
        this->wInChannelCount =m_disp.wInChannelCount;
        this->wInChannelSrcCount =m_disp.wInChannelSrcCount;
        this->wPublicSETCount =m_disp.wPublicSETCount;
        this->wSETAreaCount =m_disp.wSETAreaCount;
        this->wSETAreaCurBCount =m_disp.wSETAreaCurBCount;
        this->wSETAreaCurCount =m_disp.wSETAreaCurCount;
        this->wSETCount =m_disp.wSETCount;
        this->wSWCount =m_disp.wSWCount;
    }
    T13_TRelayDataTable GetT13_DataTable()
    {
        T13_TRelayDataTable m_disp;
        memcpy((char*)&m_disp.Rsv,(char*)&this->Rsv,6);
        m_disp.wCFCount =this->wCFCount;
        m_disp.wCFGCount =this->wCFGCount;
        m_disp.wInChannelCount =this->wInChannelCount;
        m_disp.wInChannelSrcCount =this->wInChannelSrcCount;
        m_disp.wPublicSETCount =this->wPublicSETCount;
        m_disp.wSETAreaCount =this->wSETAreaCount;
        m_disp.wSETAreaCurBCount =this->wSETAreaCurBCount;
        m_disp.wSETAreaCurCount =this->wSETAreaCurCount;
        m_disp.wSETCount =this->wSETCount;
        m_disp.wSWCount =this->wSWCount;
        return m_disp;
    }
};

//参数描述文件配置表
struct TParaDispTable{
    WORD		wAICount;		//遥测个数
    WORD		wBICount;		//遥信个数
    WORD		wCICount;            //电度个数
    WORD		wBOCount;		//遥控个数
    WORD		wAOCount;		//遥调个数
    WORD		Rsv[11];	//备用,预留14个字节
};

//绝对时钟
struct TAbsTime{
    DWORD Lo;
    WORD Hi;
};

//基本配置表
typedef struct
{
    DWORD	dwInitFlag;			//初始化标志
    DWORD	dwNetAIP;			//A网IP地址
    DWORD	dwNetAMask;			//A网IP掩码
    DWORD	dwNetAGWIP;			//A网网关IP地址
    DWORD	dwNetBIP;			//B网IP地址
    DWORD	dwNetBMask;			//B网IP掩码
    DWORD	dwNetBGWIP;			//B网网关IP地址
    WORD	wNetAddress;		//组网地址
    char	chPassWord1[8];		//密码1
    char	chPassWord2[8];		//密码2
    WORD	wCheck;				//校验
}TBasicConfig;
//relayevent指针目录表
typedef struct
{
    WORD					nMaxRalayAction;			//保护动作事件存储容量
    WORD					nRelayActionT;				//保护动作事件尾指针
    WORD					nRelayActionH;				//保护动作事件头指针
    WORD					nRelayActionLEDR;			//保护动作事件LED读指针
    WORD					nRelayActionNet1R;			//保护动作事件NET1读指针
    WORD					nRelayActionNet2R;			//保护动作事件NET2读指针
    WORD					nMaxRalayAlarm;				//保护告警事件存储容量
    WORD					nRelayAlarmT;				//保护告警事件尾指针
    WORD					nRelayAlarmH;				//保护告警事件头指针
    WORD					nRelayAlarmLEDR;			//保护告警事件LED读指针
    WORD					nRelayAlarmNet1R;			//保护告警事件NET1读指针
    WORD					nRelayAlarmNet2R;			//保护告警事件NET2读指针
    WORD					nDistCnt;					//扰动数据计数器
    WORD					Rsv[7];						//备份
}TRelayEventPtrList;

//故障电量结构
struct FD_struct
{
    WORD					nFDIndex;				//故障电量索引
    float					fFDdata;					//故障电量数值
};

//告警故障公用结构
struct TRelayEventHead
{
    WORD					nINF;						//INF
    WORD					bStatus;					//状态。1：动作产生；0：动作复归
    WORD					FD_Num;				//故障电量个数
    TAbsTime				stTime;				//发生时间
    FD_struct				FD_vector[50];           //故障电量列表

};
//保护告警报告结构定义

struct TAlarmEventStruct
{
    WORD					nSection;					//分报告个数
    WORD					wFaultNo;					//故障编号
    TRelayEventHead         TAlarmEvent;

};

//保护动作报告结构定义

struct TRelayEventStruct
{
    WORD					nSection;					//分报告个数
    WORD					wFaultNo;					//故障编号
    QVector<TRelayEventHead> RelayEventVect;

};
//basicevent指针目录表
typedef struct
{
    WORD					nMaxSOE;			//SOE存储容量
    WORD					nSOET;				//SOE尾指针
    WORD					nSOEH;				//SOE头指针
    WORD					nMaxOptRecord;			//操作记录存储容量
    WORD					nOptRecordT;			//操作记录尾指针
    WORD					nOptRecordH;			//操作记录头指针
    WORD					nMaxRelayStart;			//操作记录存储容量
    WORD					nRelayStartT;			//操作记录尾指针
    WORD					nRelayStartH;			//操作记录头指针
    WORD					nDPIT;				//SOE尾指针
    WORD					nDPIH;				//SOE头指针
    WORD					Rsv[5];						//备份
}TbasicEventPtrList;
//SOE结构定义

struct TEventBI
{
    WORD					wNo;						//遥信序号
    //BYTE					bStatus;					//变位后状态。0x00：分 0xFF：合
    BYTE					bStatus;					//变位后状态。0x00：分 0xFF：合
    TAbsTime					stTime;				//发生时间
};
//操作记录数据格式

struct OperateRecord
{
    WORD					nClass;						//操作类别
    TAbsTime					absTime;					//操作时间
    DWORD					dwDevName;				//操作对象 	发生操作事件的设备名
    DWORD 					dwOperator;				//操作源 操作任务号或端口号
    DWORD 					dwValue;				//操作值
    DWORD 					dwAttr;				//操作属性
};
//模拟量直接采样点参数
struct	TDAIPara
{
    WORD    wLineNo;		//线路号
    WORD    wClass;		//属性字	D0：	=0定义为交流采样回路
    //		=1定义为直流直接采样点
    //D1：	=0该回路采用两表法采集
    //	=1该回路使用三表法采集
    //D2：	=0两表法时采用相接入
    //	=1两表法时采用线接入
    //D3：	=0该回路不使用共PT方式
    //	=1该回路使用共PT方式
    //D4：	=0共PT时不进行PT切换
    //	=1共PT时进行PT切换
    //D5：	=0直流量单端输入
    //	=1直流量双端输入
    //D6：	=0双端第一点
    //	=1双端第二点
    //D7~8：	=0：0~20ma
    //	=1：4~20ma；
    //D9~D15：备用
};


//数字量直接采样点参数
struct	TDIPara{
    WORD	wClass;			//属性字;D0~3 类型:
    //	=0	无效
    //	=1	单点遥信
    //	=2	双点遥信
    //	=3	SPI 信息 如变压器分接头位置
    //	=4	BCD码信息，如水位信息
    //	=5	脉冲输入
    //	=6   内部遥信
    //	=7   虚遥信
    //	=  8~15保留
    //	D4~7:		保留
    //	D8~15
    //	=0	双点遥信的第一点
    //	=!0	双点遥信第二点或计数点号
    WORD	wFilterTime;            //去抖时间,以毫秒为单位
    BYTE	bInDINo;		//内部遥信的板内序号,从0开始,D4~7，第一路内部遥信为信号复归
    BYTE	bInDIBoardNo;		//内部遥信所在的板号,从0开始
    WORD	wRsv;			//预留
};


//遥测参数
struct TAIPara{
    WORD	wNameIndex;			//名称
    char	strSymbol[8];			//简称
    char	strFirUnit[6];			//一次一段遥测单位
    char	strFirUnit2[6];			//一次二段遥测单位
    char	strFirUnit3[6];			//一次三段遥测单位
    char	strSecUnit[6];			//二次单位
    BYTE	nFirDec1;			//一次 一段遥测小数位数
    BYTE	nFirDec2;			//一次 二段遥测小数位数
    BYTE	nFirDec3;			//一次 三段遥测小数位数
    BYTE	nDataRate2;
    BYTE	nDataRate3;
    BYTE	nSecDec;			//二次小数位数
    WORD	wRatioIndex;			//变比
    WORD	wControl;			//控制字
    //D0=1区有效
    //D1=1上上限越限检查
    //D2=1上限越限检查
    //D3=1下限越限检查
    //D4=1下下限越限检查
    //D5=1模块乘系数
    //D6=1管理机乘系数
    short	a;				//参数	Y=a*x/b+c;
    short	b;
    short	c;
    WORD	wDeadLine;			//死区
    //D15=1相对值(单位为千分)
    //D15=0绝对值
    long	lHiUpLimit;			//上上限
    long	lUpLimit;			//上限
    long	lDownLimit;			//下限
    long	lLowDownLimit;			//下下限
    long	lDispLimit12;			//显示分段界限1,2
    long	lDispLimit13;			//显示分段界限2,3
    WORD	nCFIndex;			//系数序号
    WORD	WRsv[3];			//预留
};


//遥信参数
struct	T130_BIPara{
    char    strCHName[32];
    char	 strSymbol[8];		//简称
    WORD	wControl;		//控制字
    //D0	=1：模块产生不带时标的事件数据
    //D1	=1：模块产生带时标的事件数据
    //D2	=1：模块进行取反操作
    //D3	=1：需参与判断事故总遥信
    //D4	=1：是事故总遥信
    //D5	=1：是虚拟遥信
    //D6~7	:	备用
    //D8	=1：管理机产生不带时标的事件数据
    //D9	=1：管理机产生带时标的事件数据
    //D10	=1：管理机进行取反操作
    //D11	=1：管理机进行自动复归
    //D12~15:	备用
    WORD	wMaptoDiNo;		//映射到DI的序号
};
//双遥信参数
struct	T130_DBIPara{
    char    strCHName[32];
    char	 strSymbol[8];		//简称
    WORD 	wControl;		//控制字
    //D0	=1：模块产生不带时标的事件数据
    //D1	=1：模块产生带时标的事件数据
    //D2	=1：模块进行取反操作
    //D3	=1：需参与判断事故总遥信
    //D4	=1：是事故总遥信
    //D5	=1：是虚拟遥信
    //D6~7	:	备用
    //D8	=1：管理机产生不带时标的事件数据
    //D9	=1：管理机产生带时标的事件数据
    //D10	=1：管理机进行取反操作
    //D11	=1：管理机进行自动复归
    //D12~15:	备用
    WORD	wMaptoDiNo;		//映射到DI的序号
    WORD wFilterTime;         //遥信去抖
};
struct	T650_BIPara{
    char	 strSymbol[8];		//简称
    WORD	wNameIndex;				//名称
    WORD	wControl;		//控制字
    //D0	=1：模块产生不带时标的事件数据
    //D1	=1：模块产生带时标的事件数据
    //D2	=1：模块进行取反操作
    //D3	=1：需参与判断事故总遥信
    //D4	=1：是事故总遥信
    //D5	=1：是虚拟遥信
    //D6~7	:	备用
    //D8	=1：管理机产生不带时标的事件数据
    //D9	=1：管理机产生带时标的事件数据
    //D10	=1：管理机进行取反操作
    //D11	=1：管理机进行自动复归
    //D12~15:	备用
    WORD	wMaptoDiNo;		//映射到DI的序号
};
struct	T650_DBIPara{
    char    strCHName[32];
    char 	strSymbol[8];		//简称
    WORD 	wControl;		//控制字
    //D0	=1：模块产生不带时标的事件数据
    //D1	=1：模块产生带时标的事件数据
    //D2	=1：模块进行取反操作
    //D3	=1：需参与判断事故总遥信
    //D4	=1：是事故总遥信
    //D5	=1：是虚拟遥信
    //D6~7	:	备用
    //D8	=1：管理机产生不带时标的事件数据
    //D9	=1：管理机产生带时标的事件数据
    //D10	=1：管理机进行取反操作
    //D11	=1：管理机进行自动复归
    //D12~15:	备用
    WORD  wMaptoDiNo;		//映射到DI的序号
    WORD wFilterTime;         //遥信去抖
};
struct	Pub_BIPara{
    char    strCHName[128];
    char	 strSymbol[8];		//简称
    WORD	wNameIndex;				//名称
    WORD	wControl;		//控制字
    //D0	=1：模块产生不带时标的事件数据
    //D1	=1：模块产生带时标的事件数据
    //D2	=1：模块进行取反操作
    //D3	=1：需参与判断事故总遥信
    //D4	=1：是事故总遥信
    //D5	=1：是虚拟遥信
    //D6~7	:	备用
    //D8	=1：管理机产生不带时标的事件数据
    //D9	=1：管理机产生带时标的事件数据
    //D10	=1：管理机进行取反操作
    //D11	=1：管理机进行自动复归
    //D12~15:	备用
    WORD	wMaptoDiNo;		//映射到DI的序号
    int            iDeviceType;
    Pub_BIPara()
    {
        memset(this,0,sizeof(Pub_BIPara));
    }
    void Convert(T130_BIPara m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        this->wControl=m_disp.wControl;
        this->wMaptoDiNo=m_disp.wMaptoDiNo;
    }
    T130_BIPara GetT13_BIPara()
    {
        T130_BIPara m_disp;
        memcpy(m_disp.strCHName,this->strCHName,32);
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        m_disp.wControl=this->wControl;
        m_disp.wMaptoDiNo=this->wMaptoDiNo;
        return m_disp;
    }
    void Convert(T650_BIPara m_disp)
    {
        QString str ="DI"+QString::number(m_disp.wMaptoDiNo);
        memcpy(this->strCHName,str.toStdString().data(),20);
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        this->wControl=m_disp.wControl;
        this->wMaptoDiNo=m_disp.wMaptoDiNo;
        this->wNameIndex=m_disp.wNameIndex;
    }
    T650_BIPara GetT65_BIPara()
    {
        T650_BIPara m_disp;
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        m_disp.wControl=this->wControl;
        m_disp.wMaptoDiNo=this->wMaptoDiNo;
        m_disp.wNameIndex=this->wNameIndex;
        return m_disp;
    }
};
struct	Pub_DBIPara{
    char    strCHName[128];
    char	 strSymbol[8];		//简称
    WORD	wNameIndex;				//名称
    WORD	wControl;		//控制字
    //D0	=1：模块产生不带时标的事件数据
    //D1	=1：模块产生带时标的事件数据
    //D2	=1：模块进行取反操作
    //D3	=1：需参与判断事故总遥信
    //D4	=1：是事故总遥信
    //D5	=1：是虚拟遥信
    //D6~7	:	备用
    //D8	=1：管理机产生不带时标的事件数据
    //D9	=1：管理机产生带时标的事件数据
    //D10	=1：管理机进行取反操作
    //D11	=1：管理机进行自动复归
    //D12~15:	备用
    WORD	wMaptoDiNo;		//映射到DI的序号
    WORD wFilterTime;         //遥信去抖
    int            iDeviceType;
    Pub_DBIPara()
    {
        memset(this,0,sizeof(Pub_DBIPara));
    }
    void Convert(T130_DBIPara m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        this->wControl=m_disp.wControl;
        this->wMaptoDiNo=m_disp.wMaptoDiNo;
        this->wFilterTime=m_disp.wFilterTime;
    }
    T130_DBIPara GetT130_DBIPara()
    {
        T130_DBIPara m_disp;
        memcpy(m_disp.strCHName,this->strCHName,32);
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        m_disp.wControl=this->wControl;
        m_disp.wMaptoDiNo=this->wMaptoDiNo;
        m_disp.wFilterTime=this->wFilterTime;
        return m_disp;
    }
    void Convert(T650_DBIPara m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        this->wControl=m_disp.wControl;
        this->wMaptoDiNo=m_disp.wMaptoDiNo;
        this->wFilterTime=m_disp.wFilterTime;
    }
    T650_DBIPara GetT650_DBIPara()
    {
        T650_DBIPara m_disp;
        memcpy(m_disp.strCHName,this->strCHName,32);
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        m_disp.wControl=this->wControl;
        m_disp.wMaptoDiNo=this->wMaptoDiNo;
        m_disp.wFilterTime=this->wFilterTime;
        return m_disp;

    }
};
//电度参数,固定显示2位小数点
struct	T130_CIPara{
    char    strCHName[32];			//中文名称
    char	strSymbol[8];			//简称
    char	strUnit[8];			//单位
    WORD	wControl;			//控制字
    //D0：	=1脉冲电度
    //	=0积分电度
    //D1	=1产生带时标的冻结数据
    //D3~D5	冻结周期,5分钟为单位
    short	a;				//Y=a*x/b
    short	b;
    WORD	wMaptoDiNo;			//映射到DI的序号
    DWORD	dwConst;			//脉冲常数
    WORD	wRvs[2];			//备用
};

struct	T650_CIPara{
    char	strSymbol[8];			//简称
    char	strUnit[8];			//单位
    WORD	wNameIndex;
    WORD    wControl;                       //控制字
    //D0：	=1脉冲电度
    //	=0积分电度
    //D1	=1产生带时标的冻结数据
    //D3~D5	冻结周期,5分钟为单位
    DWORD	dwConst;			//脉冲常数
    short	a;				//Y=a*x/b
    short	b;
    WORD	wMaptoDiNo;			//映射到DI的序号
    WORD	wRvs;                           //备用
};
struct	Pub_CIPara{
    char    strCHName[32];			//中文名称
    char 	strSymbol[32];			//简称
    char	 strUnit[8];			//单位
    WORD	wNameIndex;
    WORD    wControl;                       //控制字
    //D0：	=1脉冲电度
    //	=0积分电度
    //D1	=1产生带时标的冻结数据
    //D3~D5	冻结周期,5分钟为单位
    DWORD	dwConst;			//脉冲常数
    short	a;				//Y=a*x/b
    short	b;
    WORD	wMaptoDiNo;			//映射到DI的序号
    WORD	wRvs[2];                           //备用
    int            iDeviceType;
    Pub_CIPara()
    {
        memset(this,0,sizeof(Pub_CIPara));
    }
    void Convert(T130_CIPara m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        memcpy(this->strUnit,m_disp.strUnit,8);
        memcpy((char*)&this->wRvs,(char*)&m_disp.wRvs,2);
        this->a=m_disp.a;
        this->b=m_disp.b;
        this->dwConst=m_disp.dwConst;
        this->wControl=m_disp.wControl;
        this->wMaptoDiNo=m_disp.wMaptoDiNo;
    }
    T130_CIPara GetT130_CIPara()
    {
        T130_CIPara m_disp;
        memcpy(m_disp.strCHName,this->strCHName,32);
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        memcpy(m_disp.strUnit,this->strUnit,8);
        memcpy((char*)&m_disp.wRvs,(char*)&this->wRvs,2);
        m_disp.a=this->a;
        m_disp.b=this->b;
        m_disp.dwConst=this->dwConst;
        m_disp.wControl=this->wControl;
        m_disp.wMaptoDiNo=this->wMaptoDiNo;
        return m_disp;
    }
    void Convert(T650_CIPara m_disp)
    {
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        memcpy(this->strUnit,m_disp.strUnit,8);
        memcpy(this->wRvs,(char*)&m_disp.wRvs,1);
        this->a=m_disp.a;
        this->b=m_disp.b;
        this->dwConst=m_disp.dwConst;
        this->wControl=m_disp.wControl;
        this->wMaptoDiNo=m_disp.wMaptoDiNo;
        this->wNameIndex=m_disp.wNameIndex;
    }
    T650_CIPara GetT650_CIPara()
    {
        T650_CIPara m_disp;
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        memcpy(m_disp.strUnit,this->strUnit,8);
        m_disp.wRvs=this->wRvs[0];
        m_disp.a=this->a;
        m_disp.b=this->b;
        m_disp.dwConst=this->dwConst;
        m_disp.wControl=this->wControl;
        m_disp.wMaptoDiNo=this->wMaptoDiNo;
        m_disp.wNameIndex=this->wNameIndex;
        return m_disp;

    }
};
//遥控参数
struct	T130_BOPara{
    char	 strCHName[32];			//中文名称
    char 	strSymbol[8];			//简称
    DWORD	dwControl;			//控制字
    WORD	wSwitchNo;			//开关号,对应的继电器号
    WORD	wRelayNo;			//继电器字偏移,保护虚遥控有效
    WORD	wLastTime;			//动作持续时间,单位：ms
    WORD	wRsv[3];
    T130_BOPara()
    {
        memset(this,0,sizeof(T130_BOPara));
    }
};

struct	T650_BOPara{
    char	 strSymbol[8];			//简称
    DWORD	dwControl;			//控制字
    WORD    wNameIndex;
    WORD	wSwitchNo;			//开关号,对应的继电器号
    WORD	wRelayNo;			//继电器字偏移,保护虚遥控有效
    WORD	wLastTime;			//动作持续时间,单位：ms
    T650_BOPara()
    {
        memset(this,0,sizeof(T650_BOPara));
    }
};
struct	Pub_BOPara{
    char 	strCHName[32];			//中文名称
    char 	strSymbol[32];			//简称
    DWORD	dwControl;			//控制字
    WORD    wNameIndex;
    WORD	wSwitchNo;			//开关号,对应的继电器号
    WORD	wRelayNo;			//继电器字偏移,保护虚遥控有效
    WORD	wLastTime;			//动作持续时间,单位：ms
    WORD	wRsv[3];
    int            iDeviceType;
    Pub_BOPara()
    {
        memset(this,0,sizeof(Pub_BOPara));
    }
    void Convert(T130_BOPara m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        memcpy((char*)&this->wRsv,(char*)&m_disp.wRsv,3);
        this->dwControl=m_disp.dwControl;
        this->wLastTime=m_disp.wLastTime;
        this->wRelayNo=m_disp.wRelayNo;
        this->wSwitchNo=m_disp.wSwitchNo;
    }
    T130_BOPara GetT130_BOPara()
    {
        T130_BOPara m_disp;
        memcpy(m_disp.strCHName,this->strCHName,32);
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        memcpy((char*)&m_disp.wRsv,(char*)&this->wRsv,3);
        m_disp.dwControl=this->dwControl;
        m_disp.wLastTime=this->wLastTime;
        m_disp.wRelayNo=this->wRelayNo;
        m_disp.wSwitchNo=this->wSwitchNo;
        return m_disp;
    }
    void Convert(T650_BOPara m_disp)
    {
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        this->dwControl=m_disp.dwControl;
        this->wLastTime=m_disp.wLastTime;
        this->wRelayNo=m_disp.wRelayNo;
        this->wSwitchNo=m_disp.wSwitchNo;
        this->wNameIndex=m_disp.wNameIndex;
    }
    T650_BOPara GetT650_BOPara()
    {
        T650_BOPara m_disp;
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        m_disp.dwControl=this->dwControl;
        m_disp.wLastTime=this->wLastTime;
        m_disp.wRelayNo=this->wRelayNo;
        m_disp.wSwitchNo=this->wSwitchNo;
        m_disp.wNameIndex=this->wNameIndex;
        return m_disp;
    }
};

//遥调参数
struct	T130_AOPara{
    char		strCHName[32];
    char		strSymbol[8];		//简称
    WORD		wCtrlWord;		//控制字
    WORD		wCHIndex;		//关联输入通道序号
    short		a;			//参数
    short		b;
    short		c;
    WORD		wRsv;			//备用
};

struct	T650_AOPara{
    char		strSymbol[8];		//简称
    WORD            wNameIndex;
    WORD		wCtrlWord;		//控制字
    WORD		wREId;                  //关联输入通道序号
    short		a;			//参数
    short		b;
    short		c;
};
struct	Pub_AOPara{
    char		strCHName[32];
    char		strSymbol[32];		//简称
    WORD            wNameIndex;
    WORD		wCtrlWord;		//控制字
    WORD		wCHIndex;		//关联输入通道序号
    WORD		wREId;                  //关联输入通道序号
    short		a;			//参数
    short		b;
    short		c;
    WORD		wRsv;			//备用
    int            iDeviceType;
    Pub_AOPara()
    {
        memset(this,0,sizeof(Pub_AOPara));
    }
    void Convert(T130_AOPara m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        this->wCtrlWord=m_disp.wCtrlWord;
        this->wCHIndex=m_disp.wCHIndex;
        this->a=m_disp.a;
        this->b=m_disp.b;
        this->c=m_disp.c;
        this->wRsv=m_disp.wRsv;
    }
    T130_AOPara GetT130_AOPara()
    {
        T130_AOPara m_disp;
        memcpy(m_disp.strCHName,this->strCHName,32);
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        m_disp.wCtrlWord=this->wCtrlWord;
        m_disp.wCHIndex=this->wCHIndex;
        m_disp.a=this->a;
        m_disp.b=this->b;
        m_disp.c=this->c;
        m_disp.wRsv=this->wRsv;
        return m_disp;
    }
    void Convert(T650_AOPara m_disp)
    {
        memcpy(this->strSymbol,m_disp.strSymbol,8);
        this->wCtrlWord=m_disp.wCtrlWord;
        this->a=m_disp.a;
        this->b=m_disp.b;
        this->c=m_disp.c;
        this->wREId=m_disp.wREId;
        this->wNameIndex=m_disp.wNameIndex;
    }
    T650_AOPara GetT650_AOPara()
    {
        T650_AOPara m_disp;
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        m_disp.wCtrlWord=this->wCtrlWord;
        m_disp.a=this->a;
        m_disp.b=this->b;
        m_disp.c=this->c;
        m_disp.wREId=this->wREId;
        m_disp.wNameIndex=this->wNameIndex;
        return m_disp;

    }
};

//串口参数
struct	TSerialPara{
    WORD	wPortID;		//端口标识,对应的端口ID号,类型+编号
    WORD	wFlag;			//D0~D1 数据位
    //	=0	8位数据
    //	=1	7位数据
    //	=2	6位数据
    //	=3	5位数据
    //D2~D3	校验位
    //	=0	无校验
    //	=1	偶校验
    //	=2	奇校验
    //D4	停止位
    //	=0	1位停止位
    //	=1	2位停止位
    //D5~D6 流控制位
    //	=0	无
    //	=1	RTS
    //	=2	DTR
    //D7	通信方式
    //	=0	RS232
    //	=1	RS485
    //其他位保留
    BYTE	byBaud;			//0--NoUse
    //1--150
    //2--300
    //3--600
    //4--1200
    //5--2400
    //6--4800
    //7--9600
    //8--19200
    //9--38400
    BYTE	byDriver;		//规约号,该端口对应的规约编号
    BYTE	byRTSOnDelay;		//RTS开启延时
    BYTE	byRTSOffDelay;		//RTS关闭延时
    BYTE	byRsv[4];		//保留
};



//CAN网参数
struct	TCanBusPara{
    WORD	wPortID;		//端口标识,对应的端口ID号,类型+编号
    WORD	wBaud;			//波特率,通信速率，以K为单位
    DWORD	dwMask;			//数据掩码,该端口对应的数据掩码，用于双网分流等控制
    BYTE	byDriver;		//规约号,该端口对应的规约编号
    BYTE	byRsv[7];		//保留
};


//以太网参数
struct	TEthPortPara{
    WORD		wPortID;		//端口标识,对应的端口ID号,类型+编号
    WORD		wDriver;		//规约号,该端口对应的规约编号
    DWORD		dwMask;			//数据掩码,该端口对应的数据掩码，用于双网分流等控制
    DWORD		dwSideIP;		//对方IP地址
    DWORD		dwSideMask;		//对方IP子网掩码
    DWORD		dwSidePort;		//对方IP端口
    DWORD		dwSelfIP;		//自己IP地址
    DWORD		dwSelfMask;		//自己IP子网掩码
    DWORD		dwSelfPort;		//自己IP端口
    DWORD		dwMode;			//通信模式
    //D0	=0作为服务器端
    //		=1作为客户端
    //D1	=0使用TCP方式
    //		=1使用UDP方式
    //D31	=0 备机状态禁止发送
    //		=1备机状态允许发送
    DWORD		dwGateWay1;		//第一路网关IP
    DWORD		dwGateWay2;		//第二路网关IP
    DWORD		dwDHCPIP;		//DHCP主机IP
    char		chUser1[16];		//一级用户名
    char		chPassword1[16];	//一级登陆密码
    char		chUser2[16];		//二级用户名
    char		chPassword2[16];	//二级登陆密码
    char		chUser3[16];		//三级用户名
    char		chPassword3[16];	//三级登陆密码
    char		chUser4[16];		//四级用户名
    char		chPassword4[16];	//四级登陆密码
    DWORD		dwRsv[4];		//保留
};

//通道源描述
struct TChannelSrc_Disp
{
    char  strCHName[32];
};

//通道描述
struct	TChannel_Disp
{
    char	strCHName[32];
    char	strUnit[8];		//测量单位
    DWORD	dwCtrlWord;		//控制字
    WORD	wMeasureRange;		//测量量程
    WORD	wChannelType;		//通道类型	0~3分别对应AI1/AI2/CI1/CI2
    WORD	wRangeMax;
    WORD	wRangeMin;
    WORD	wRsv[4];		//保留
};

struct  TOutputCH_Disp
{
    char		strSymbol[8];
    WORD		wControl;
    WORD		wCHIndex;
    WORD		wRange;
    WORD		wRangeMax;
    WORD		wRangeMin;
    WORD		wRsv[11];
};

//配置字描述
struct	T130_CFG_Disp{
    char	strCHName[32];		//名称,用于液晶显示和维护软件查看
};

struct	T650_CFG_Disp{
    char	strCHName[20];		//名称,用于液晶显示和维护软件查看
};
struct	Pub_CFG_Disp{
    char	strCHName[NAME_MAX_LEN];		//名称,用于液晶显示和维护软件查看
    int iDeviceType;
    int iName_len;
    void SetName(char *dat)
    {
        memset(strCHName,0,NAME_MAX_LEN);
        switch (iDeviceType) {
        case DEVICE_KF1300:
            memcpy(strCHName,dat,KF13V1_MAX_NAME_NUM);
            iName_len=KF13V1_MAX_NAME_NUM;
            break;
        case DEV_DCP3:
            memcpy(strCHName,dat,KF13V2_MAX_NAME_NUM);
            iName_len=KF13V2_MAX_NAME_NUM;
            break;
        case DEV_DCP3L:
            memcpy(strCHName,dat,KF13S_MAX_NAME_NUM);
            iName_len=KF13S_MAX_NAME_NUM;
            break;
        case DEVICE_KF6500S:
            memcpy(strCHName,dat,KF65S_MAX_NAME_NUM);
            iName_len=KF65S_MAX_NAME_NUM;
            break;
        default:
            memcpy(strCHName,dat,KF65V2_MAX_NAME_NUM);
            iName_len=KF65V2_MAX_NAME_NUM;
            break;
        }
    }
    QString GetName()
    {
        QString str;
        str.append(this->strCHName);
        return str;
    }
};


//定值描述
struct	T130_SET_Disp{
    char			strCHName[32];                  //中文名称		用于液晶显示和维护软件查看
    char			strSymbol[16];                  //简称
    float			fMaxValue;			//最大值
    float			fMinValue;			//最小值
    char			strUnit[8];			//单位
    WORD			wCFG;				//关联配置字个数
    BYTE			byCfgList[MAX_CFG_NUM];         //配置字表
    WORD			wItemStart;			//定值描述条目起始
    WORD			wItemNum;			//定值描述条目个数
    WORD			wDec;				//小数点位数		液晶显示用
    WORD			wCFIndex;			//系数序号
    WORD			wRsv[3];			//保留

};
struct	TDCP3L_SET_Disp{
    char			strCHName[32];                  //中文名称		用于液晶显示和维护软件查看
    char			strSymbol[16];                  //简称
    float			fMaxValue;			//最大值
    float			fMinValue;			//最小值
    char			strUnit[8];			//单位
    WORD			wCFG;				//关联配置字个数
    WORD			wItemStart;			//定值描述条目起始
    WORD			wItemNum;			//定值描述条目个数
    BYTE			byCfgList[MAX_CFG_NUM];         //配置字表
    WORD			wDec;				//小数点位数		液晶显示用
    WORD			wCFIndex;			//系数序号
    WORD			wRsv[3];			//保留

};
struct	T650_SET_Disp{
    char			strCHName[20];                  //中文名称		用于液晶显示和维护软件查看
    char			strSymbol[16];                  //简称
    float			fMaxValue;			//最大值
    float			fMinValue;			//最小值
    char			strUnit[8];			//单位
    WORD			wCFG;				//关联配置字个数
    WORD			wItemStart;			//定值描述条目起始
    WORD			wItemNum;			//定值描述条目个数
    BYTE			byCfgList[KF65_MAX_CFG_NUM];         //配置字表
    WORD			wDec;				//小数点位数		液晶显示用

    WORD			wCFIndex;			//系数序号
    WORD			wRsv[3];			//保留
};

//公共定值描述
struct	T130_PublicSET_Disp{
    char			strCHName[32];		//中文名称	用于液晶显示和维护软件查看
    char			strSymbol[16];		//简称
    float			fMaxValue;		//最大值
    float			fMinValue;		//最小值
    char			strUnit[8];		//单位
    WORD			wItemStart;		//定值描述条目起始
    WORD			wItemNum;		//定值描述条目个数
    WORD			wDec;			//小数点位数		液晶显示用
    WORD			wCFIndex;		//系数序号
    BYTE			byRsv[4];
};

struct	T650_PublicSET_Disp{
    char			strCHName[20];		//中文名称	用于液晶显示和维护软件查看
    char			strSymbol[16];		//简称
    float			fMaxValue;		//最大值
    float			fMinValue;		//最小值
    char			strUnit[8];		//单位
    WORD			wItemStart;		//定值描述条目起始
    WORD			wItemNum;		//定值描述条目个数
    BYTE			wDec;			//小数点位数		液晶显示用
    BYTE			wCFIndex;		//系数序号
    BYTE			byRsv[6];
};
struct	Pub_PublicSET_Disp{
    char			strCHName[32];		//中文名称	用于液晶显示和维护软件查看
    char			strSymbol[32];		//简称
    float			fMaxValue;		//最大值
    float			fMinValue;		//最小值
    char			strUnit[8];		//单位
    WORD			wItemStart;		//定值描述条目起始
    WORD			wItemNum;		//定值描述条目个数
    BYTE			wDec;			//小数点位数		液晶显示用
    BYTE			wCFIndex;		//系数序号
    BYTE			byRsv[6];
    int            iDeviceType;

    Pub_PublicSET_Disp()
    {
        memset(this,1,sizeof(Pub_PublicSET_Disp));
    }
    void Convert(T650_PublicSET_Disp m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,20);
        memcpy(this->strSymbol,m_disp.strSymbol,16);
        memcpy(this->strUnit,m_disp.strUnit,8);
        memcpy((char*)&this->byRsv,(char*)&m_disp.byRsv,6);
        this->fMaxValue=m_disp.fMaxValue;
        this->fMinValue=m_disp.fMinValue;
        this->wCFIndex=m_disp.wCFIndex;
        this->wDec=m_disp.wDec;
        this->wItemNum=m_disp.wItemNum;
        this->wItemStart=m_disp.wItemStart;

    }
    T650_PublicSET_Disp GetT650_PubSet()
    {
        T650_PublicSET_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,20);
        memcpy(m_disp.strSymbol,this->strSymbol,16);
        memcpy(m_disp.strUnit,this->strUnit,8);
        memcpy((char*)&m_disp.byRsv,(char*)&this->byRsv,6);
        m_disp.fMaxValue=this->fMaxValue;
        m_disp.fMinValue=this->fMinValue;
        m_disp.wCFIndex=this->wCFIndex;
        m_disp.wDec=this->wDec;
        m_disp.wItemNum=this->wItemNum;
        m_disp.wItemStart=this->wItemStart;
        return m_disp;

    }
    void Convert(T130_PublicSET_Disp m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->strSymbol,m_disp.strSymbol,16);
        memcpy(this->strUnit,m_disp.strUnit,8);
        memcpy((char*)&this->byRsv,(char*)&m_disp.byRsv,4);
        this->fMaxValue=m_disp.fMaxValue;
        this->fMinValue=m_disp.fMinValue;
        this->wCFIndex=m_disp.wCFIndex;
        this->wDec=m_disp.wDec;
        this->wItemNum=m_disp.wItemNum;
        this->wItemStart=m_disp.wItemStart;
    }
    T130_PublicSET_Disp GetT130_PubSet()
    {
        T130_PublicSET_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,32);
        memcpy(m_disp.strSymbol,this->strSymbol,16);
        memcpy(m_disp.strUnit,this->strUnit,8);
        memcpy((char*)&m_disp.byRsv,(char*)&this->byRsv,4);
        m_disp.fMaxValue=this->fMaxValue;
        m_disp.fMinValue=this->fMinValue;
        m_disp.wCFIndex=this->wCFIndex;
        m_disp.wDec=this->wDec;
        m_disp.wItemNum=this->wItemNum;
        m_disp.wItemStart=this->wItemStart;
        return m_disp;

    }
};

//系数描述
struct	TCF_Disp{
    char		strSymbol[8];		//简称
    WORD		wCof;			//放大倍数
    WORD		wRet;
};


//保护测量值描述
struct	T130_RM_Disp
{
    char		strCHName[32];		//简称
    char		strSymbol[16];		//简称
    char		strUnit[8];		//单位
    DWORD		dwCtrlWord;		//控制字
    WORD		wDec;			//小数位数
    WORD		wIndex;			//全局序号，故障电量全局大表，用作搜索键值，不用下到装置里
    WORD		wAttr;			//数值类型,10进制还是16进制等
    WORD		wCHIndex;		//通道索引
    WORD		wCFIndex;		//系数序号
    WORD		wRsv[3];		//备用
};


struct	T650_RM_Disp
{
    char		strSymbol[8];		//简称
    char		strFirUnit[6];		//一次单位
    char		strSecUnit[6];		//二次单位
    //    DWORD		dwCtrlWord;		//控制字
    //    WORD		wDec;			//小数位数

    BYTE		byFirDec;		//一次小数位数
    BYTE		bySecDec;		//二次小数位数
    WORD		wIndex;			//全局序号，故障电量全局大表，用作搜索键值，不用下到装置里
    WORD		wRTIndex;		//变比索引号
    WORD		wAttr;			//数值类型,10进制还是16进制等
    WORD		wCFIndex;		//系数序号
    //    WORD		wCHIndex;		//通道索引
    BYTE		byFirRate;		//一次数据的进制位数
    BYTE		wRsv[5];		//备用
};
struct Pub_RM_Disp{
    char		strCHName[32];		//简称
    char		strSymbol[32];		//简称
    char		strFirUnit[32];		//一次单位
    char		strSecUnit[32];		//二次单位
    BYTE		byFirDec;		//一次小数位数
    BYTE		bySecDec;		//二次小数位数
    WORD		wIndex;			//全局序号，故障电量全局大表，用作搜索键值，不用下到装置里
    WORD		wRTIndex;		//变比索引号
    DWORD		dwCtrlWord;		//控制字

    WORD		wAttr;			//数值类型,10进制还是16进制等
    WORD		wCFIndex;		//系数序号
    WORD		wCHIndex;		//通道索引
    BYTE		byFirRate;		//一次数据的进制位数
    WORD		wDec;			//小数位数
    BYTE		wRsv[5];		//备用
    int            iDeviceType;

    Pub_RM_Disp()
    {
        memset(this,0,sizeof(Pub_RM_Disp));
    }
    void Convert(T650_RM_Disp m_disp)
    {

        memcpy(this->strSymbol,m_disp.strSymbol,8);
        memcpy(this->strFirUnit,m_disp.strFirUnit,6);
        memcpy(this->strSecUnit,m_disp.strSecUnit,6);
        memcpy((char*)&this->wRsv,(char*)&m_disp.wRsv,5);
        this->byFirDec= m_disp.byFirDec;
        this->byFirRate= m_disp.byFirRate;
        this->bySecDec= m_disp.bySecDec;
        this->dwCtrlWord=0;
        this->wAttr= m_disp.wAttr;
        this->wCFIndex= m_disp.wCFIndex;
        //this->wCHIndex= m_disp.wCHIndex;
        this->wIndex= m_disp.wIndex;
        this->wRTIndex= m_disp.wRTIndex;

    }
    T650_RM_Disp GetT650_RM_Disp()
    {
        T650_RM_Disp m_disp;
        memcpy(m_disp.strSymbol,this->strSymbol,8);
        memcpy(m_disp.strFirUnit,this->strFirUnit,6);
        memcpy(m_disp.strSecUnit,this->strSecUnit,6);
        memcpy((char*)&m_disp.wRsv,(char*)&this->wRsv,5);
        m_disp.byFirDec= this->byFirDec;
        m_disp.byFirRate= this->byFirRate;
        m_disp.bySecDec= this->bySecDec;
        m_disp.wAttr= this->wAttr;
        m_disp.wCFIndex= this->wCFIndex;
        m_disp.wIndex= this->wIndex;
        m_disp.wRTIndex= this->wRTIndex;
        return m_disp;

    }
    void Convert(T130_RM_Disp m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->strSymbol,m_disp.strSymbol,16);
        memcpy(this->strSecUnit,m_disp.strUnit,8);
        memcpy((char*)&this->wRsv,(char*)&m_disp.wRsv,3);
        this->dwCtrlWord= m_disp.dwCtrlWord;
        this->wAttr= m_disp.wAttr;
        this->wCFIndex= m_disp.wCFIndex;
        this->wCHIndex= m_disp.wCHIndex;
        this->wDec= m_disp.wDec;
        this->wIndex= m_disp.wIndex;
    }
    T130_RM_Disp GetT130_RM_Disp()
    {
        T130_RM_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,32);
        memcpy(m_disp.strSymbol,this->strSymbol,16);
        memcpy(m_disp.strUnit,this->strSecUnit,8);
        memcpy((char*)&m_disp.wRsv,(char*)&this->wRsv,3);
        m_disp.dwCtrlWord= this->dwCtrlWord;
        m_disp.wAttr= this->wAttr;
        m_disp.wCFIndex= this->wCFIndex;
        m_disp.wCHIndex= this->wCHIndex;
        m_disp.wDec= this->wDec;
        m_disp.wIndex= this->wIndex;
        return m_disp;

    }
};
//传动参数
struct T130_TC_Disp{
    char	 strCHName[32];
};

struct T650_TC_Disp{
    char strCHName[20];
};
struct Pub_TC_Disp{
    char 	strCHName[32];		//软压板字，每位对应一个软压板
    int            iDeviceType;
    Pub_TC_Disp()
    {
        memset(this,0,sizeof(Pub_TC_Disp));
    }
    void Convert(T650_TC_Disp m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,20);
    }
    void Convert(T130_TC_Disp m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
    }

};
//镜像位对象描述
struct TMapBitObj_Disp
{
    char strStationName[20];	//变电所名称
    WORD wControl;
    BYTE bySelfAddr;
    BYTE bySideAddr;
    DWORD dwSideIp;			//IP地址
    DWORD dwBaud;			//波特率
    BYTE  bySMBStart;
    BYTE  bySMBNum;
    BYTE  byRMBStart;
    BYTE  byRMBNum;
    DWORD dwRsv;
};

//保护动作描述
struct T130_RE_Disp{
    char		strCHName[32];		//报告名称
    WORD		wInf;			//报告序号
    WORD		wFD;			//故障电量个数
    WORD		wFDList[MAX_FD_NUM];	//故障电量索引表
    WORD		wRMList[MAX_FD_NUM];	//保护测量值索引表,便于LED获取保护测量值描述信息
};

struct T650_RE_Disp{
    char		strCHName[20];              //报告名称
    WORD		wInf;                       //报告序号
    WORD		wFD;                        //故障电量个数
    WORD		wRMList[KF65_MAX_FD_NUM];	//保护测量值索引表,便于LED获取保护测量值描述信息
};
struct Pub_RE_Disp{
    char		strCHName[32];              //报告名称
    WORD		wInf;                       //报告序号
    WORD		wFD;                        //故障电量个数
    WORD		wFDList[MAX_FD_NUM];	//故障电量索引表
    WORD		wRMList[KF65_MAX_FD_NUM];	//保护测量值索引表,便于LED获取保护测量值描述信息
    int            iDeviceType;
    Pub_RE_Disp()
    {
        memset(this,0,sizeof(Pub_RE_Disp));
    }
    void Convert(T650_RE_Disp m_disp)
    {

        memcpy(this->strCHName,m_disp.strCHName,20);
        memcpy((char*)&this->wRMList,(char*)&m_disp.wRMList,KF65_MAX_FD_NUM);
        this->wInf=m_disp.wInf;
        this->wFD=m_disp.wFD;
    }
    T650_RE_Disp GetT650_RE_Disp()
    {
        T650_RE_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,20);
        memcpy((char*)&m_disp.wRMList,(char*)&this->wRMList,KF65_MAX_FD_NUM);
        m_disp.wInf=this->wInf;
        m_disp.wFD=this->wFD;
        return m_disp;
    }
    void Convert(T130_RE_Disp m_disp)
    {

        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy((char*)&this->wRMList,(char*)&m_disp.wRMList,KF65_MAX_FD_NUM);
        memcpy((char*)&this->wFDList,(char*)&m_disp.wFDList,MAX_FD_NUM);
        this->wInf=m_disp.wInf;
        this->wFD=m_disp.wFD;
    }
    T130_RE_Disp GetT130_RE_Disp()
    {
        T130_RE_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,32);
        memcpy((char*)&m_disp.wRMList,(char*)&this->wRMList,KF65_MAX_FD_NUM);
        memcpy((char*)&m_disp.wFDList,(char*)&this->wFDList,MAX_FD_NUM);
        m_disp.wInf=this->wInf;
        m_disp.wFD=this->wFD;
        return m_disp;

    }
};

//软压板数据
struct T130_SW_Disp{
    char	strCHName[32];		//软压板字，每位对应一个软压板
};

struct T650_SW_Disp{
    char 	strCHName[20];		//软压板字，每位对应一个软压板
};
struct Pub_SW_Disp{
    char 	strCHName[32];		//软压板字，每位对应一个软压板
    int            iDeviceType;
    Pub_SW_Disp()
    {
        memset(this,0,sizeof(Pub_SW_Disp));
    }
    void Convert(T650_SW_Disp m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,20);
    }
    void Convert(T130_SW_Disp m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,32);
    }
};
//继电器字描述,待讨论
struct	TRW_Disp{
};

//录波参数描述
struct T130_Dist_Disp{
    char 	strDevName[64];			//	装置名称
    WORD	wSampleRate; 			//	采样频率
    WORD	wSysFrequency;			//	系统频率
    DWORD	dwTotalSampleNum;		//	每次录波采样点数
    DWORD	dwPrevSampleNum;		//	触发前采样点数
    WORD	wRecordCapacity; 		//	总录波容量
    WORD	wRvs;
};

struct T650_Dist_Disp{
    char 	strDevName[64];			//	装置名称
    WORD	wSampleRate; 			//	采样频率
    WORD	wSysFrequency;			//	系统频率
    DWORD	dwTotalSampleNum;		//	每次录波采样点数
    DWORD	dwPrevSampleNum;		//	触发前采样点数
    WORD	wRecordCapacity; 		//	总录波容量
    WORD	wAnalogChannelNum;		//	模拟通道个数
    WORD	wDigitalChannelNum; 		//	数字通道个数
    WORD	wRvs;
};
struct Pub_Dist_Disp{
    char 	strDevName[64];			//	装置名称
    WORD	wSampleRate; 			//	采样频率
    WORD	wSysFrequency;			//	系统频率
    DWORD	dwTotalSampleNum;		//	每次录波采样点数
    DWORD	dwPrevSampleNum;		//	触发前采样点数
    WORD	wRecordCapacity; 		//	总录波容量
    WORD	wAnalogChannelNum;		//	模拟通道个数
    WORD	wDigitalChannelNum; 		//	数字通道个数
    WORD	wRvs;
    int            iDeviceType;
    Pub_Dist_Disp()
    {
        memset(this,0,sizeof(Pub_Dist_Disp));
    }
    void Convert(T650_Dist_Disp m_disp)
    {
        memcpy(this->strDevName,m_disp.strDevName,64);
        this->wSampleRate=m_disp.wSampleRate;
        this->wSysFrequency=m_disp.wSysFrequency;
        this->dwTotalSampleNum=m_disp.dwTotalSampleNum;
        this->dwPrevSampleNum=m_disp.dwPrevSampleNum;
        this->wRecordCapacity=m_disp.wRecordCapacity;
        this->wAnalogChannelNum=m_disp.wAnalogChannelNum;
        this->wDigitalChannelNum=m_disp.wDigitalChannelNum;
        this->wRvs=m_disp.wRvs;
    }
    T650_Dist_Disp GetT650_Dist_Disp()
    {
        T650_Dist_Disp m_disp;
        memcpy(m_disp.strDevName,this->strDevName,64);
        m_disp.wSampleRate=this->wSampleRate;
        m_disp.wSysFrequency=this->wSysFrequency;
        m_disp.dwTotalSampleNum=this->dwTotalSampleNum;
        m_disp.dwPrevSampleNum=this->dwPrevSampleNum;
        m_disp.wRecordCapacity=this->wRecordCapacity;
        m_disp.wAnalogChannelNum=this->wAnalogChannelNum;
        m_disp.wDigitalChannelNum=this->wDigitalChannelNum;
        m_disp.wRvs=this->wRvs;
        return m_disp;
    }
    void Convert(T130_Dist_Disp m_disp)
    {
        memcpy(this->strDevName,m_disp.strDevName,64);
        this->wSampleRate=m_disp.wSampleRate;
        this->wSysFrequency=m_disp.wSysFrequency;
        this->dwTotalSampleNum=m_disp.dwTotalSampleNum;
        this->dwPrevSampleNum=m_disp.dwPrevSampleNum;
        this->wRecordCapacity=m_disp.wRecordCapacity;
        this->wRvs=m_disp.wRvs;
    }
    T130_Dist_Disp GetT130_Dist_Disp()
    {
        T130_Dist_Disp m_disp;
        memcpy(m_disp.strDevName,this->strDevName,64);
        m_disp.wSampleRate=this->wSampleRate;
        m_disp.wSysFrequency=this->wSysFrequency;
        m_disp.dwTotalSampleNum=this->dwTotalSampleNum;
        m_disp.dwPrevSampleNum=this->dwPrevSampleNum;
        m_disp.wRecordCapacity=this->wRecordCapacity;
        m_disp.wRvs=this->wRvs;
        return m_disp;

    }
};
//模拟通道参数
struct T130_AC_Disp
{
    char	strName[16];		//	通道名称
    char	strUnit[8];		//	数据单位
    WORD	wChannelIndex;		//	测量值索引
    WORD	wCompressMultiple;	//	压缩倍率
    BYTE	byRsv[4];		//	备用
};
struct T650_AC_Disp
{
    char	strName[16];		//	通道名称
    char	strUnit[8];		//	数据单位
    WORD	wChannelIndex;		//	通道索引
    WORD	wCoefIndex;		//	系数索引
    WORD	wRTIndex;		//	变比索引
    WORD	wCompressMultiple;	//	压缩倍率
    float	wCFRatio;               //	系数比率
    BYTE	byRsv[8];		//	备用
};

struct Pub_AC_Disp
{
    char	 strName[16];		//	通道名称
    char 	strUnit[8];		//	数据单位
    WORD	wChannelIndex;		//	通道索引
    WORD	wCoefIndex;		//	系数索引
    WORD	wRTIndex;		//	变比索引
    WORD	wCompressMultiple;	//	压缩倍率
    float	wCFRatio;               //	系数比率
    BYTE	byRsv[8];		//	备用
    int            iDeviceType;
    Pub_AC_Disp()
    {
        memset(this,0,sizeof(Pub_AC_Disp));
    }
    void Convert(T650_AC_Disp m_disp)
    {
        memcpy(this->strName,m_disp.strName,16);
        memcpy(this->strUnit,m_disp.strUnit,8);
        memcpy((char*)&this->byRsv,(char*)&m_disp.byRsv,8);
        this->wChannelIndex=m_disp.wChannelIndex;
        this->wCoefIndex=m_disp.wCoefIndex;
        this->wRTIndex=m_disp.wRTIndex;
        this->wCompressMultiple=m_disp.wCompressMultiple;
        this->wCFRatio=m_disp.wCFRatio;
    }
    T650_AC_Disp Get_T650_AC_Disp()
    {
        T650_AC_Disp m_disp;
        memcpy(m_disp.strName,this->strName,16);
        memcpy(m_disp.strUnit,this->strUnit,8);
        memcpy((char*)&m_disp.byRsv,(char*)&this->byRsv,8);
        m_disp.wChannelIndex=this->wChannelIndex;
        m_disp.wCoefIndex=this->wCoefIndex;
        m_disp.wRTIndex=this->wRTIndex;
        m_disp.wCompressMultiple=this->wCompressMultiple;
        m_disp.wCFRatio=this->wCFRatio;
        return m_disp;
    }
    void Convert(T130_AC_Disp m_disp)
    {
        memcpy(this->strName,m_disp.strName,16);
        memcpy(this->strUnit,m_disp.strUnit,8);
        memcpy((char*)&this->byRsv,(char*)&m_disp.byRsv,4);
        this->wChannelIndex=m_disp.wChannelIndex;
        this->wCompressMultiple=m_disp.wCompressMultiple;
    }
    T130_AC_Disp Get_T130_AC_Disp()
    {
        T130_AC_Disp m_disp;
        memcpy(m_disp.strName,this->strName,16);
        memcpy(m_disp.strUnit,this->strUnit,8);
        memcpy((char*)&m_disp.byRsv,(char*)&this->byRsv,4);
        m_disp.wChannelIndex=this->wChannelIndex;
        m_disp.wCompressMultiple=this->wCompressMultiple;
        return m_disp;

    }
};

//数字通道参数
struct T130_DC_Disp
{
    char	 strCHName[16];		//通道名称
    WORD	wRelayMacro;		//继电器字宏
    WORD	wRsv;			//预留字
};

struct T650_DC_Disp
{
    char	 strCHName[8];		//通道名称
    WORD	wRelayMacro;		//继电器字宏
    WORD	wRsv;			//预留字
};
struct Pub_DC_Disp
{
    char	 strCHName[32];		//通道名称
    WORD	wRelayMacro;		//继电器字宏
    WORD	wRsv;			//预留字
    int            iDeviceType;
    Pub_DC_Disp()
    {
        memset(this,0,sizeof(Pub_DC_Disp));
    }
    void Convert(T650_DC_Disp m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,16);
        this->wRelayMacro=m_disp.wRelayMacro;
        this->wRsv=m_disp.wRsv;
    }
    T650_DC_Disp Get_T650_DC_Disp()
    {
        T650_DC_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,16);
        m_disp.wRelayMacro=this->wRelayMacro;
        m_disp.wRsv=this->wRsv;
        return m_disp;
    }
    void Convert(T130_DC_Disp m_disp)
    {
        memcpy(this->strCHName,m_disp.strCHName,8);
        this->wRelayMacro=m_disp.wRelayMacro;
        this->wRsv=m_disp.wRsv;
    }
    T130_DC_Disp Get_T130_DC_Disp()
    {
        T130_DC_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,8);
        m_disp.wRelayMacro=this->wRelayMacro;
        m_disp.wRsv=this->wRsv;
        return m_disp;

    }
};
//测距
struct TFL_Disp
{
    WORD	wControl;		//控制字
    BYTE    byNetAddr;		//子网通信地址
    BYTE    byFLNo;                 //测距编号
    DWORD   dwMNetIP;               //主网IP地址
    DWORD   dwSNetIP;               //子网IP地址
    DWORD   dwRsv;                  //预留字
};


//名称表
struct TDataName_Disp
{
    char strSymbol[20];		//通道名称
};

//配置字数据
struct TCFG_Data{
    DWORD	dwData[8];	//位顺序由低到高，字节顺序由低到高，有效位个数由实际配置字位个数定
};


//通道源有效标示
struct TCHS_Data{
    DWORD  dwValue;
};

//通道零漂
struct TCHLP_Data{
    long  lZerlDrift;
};

//通道零点偏移
struct TCHLPOFF_Data
{
    long lZerlDriftOffset;
};

//通道满值
struct TCHFV_Data
{
    long lFullValue;
};

//软压板值
struct TSW_Data
{
    DWORD dwValue;
    DWORD dwReValue;
};

//测量系数
struct TMCoef_Data
{
    long lMeasureCoef;
};


//定值数据，16套定值分浮点和定点两份进行存储，即存储32套定值。
struct TSET_Data{
    float		fSetData;
};

//辅助定值
struct TPublicSET_Data{
    float fSysSetData;
};



//运行记录
struct TRecordBlock{
    WORD		nCharSize;			//记录长度
    char		szRecordMsg[ES_MAX_LINE];	//记录体ES_MAX_LINE=254
};



//常规描述
struct	TParaDispAll{
    char strCHName[32];		//名称
};


//模块状态数据结构
struct TModuleStatus
{
    DWORD   Module_Addr;            //模块地址
    DWORD	Module_Type;            //模块类型
    DWORD	Yx_Num;			//遥信个数
    DWORD	Yc_Num;			//遥测个数
    DWORD	Yk_Num;			//遥控个数
    DWORD	Kwh_Num;		//电度个数
    DWORD	Yt_Num;			//遥调个数
    DWORD	Tq_Num;			//同期个数
    DWORD	Port_ID;		//端口ID
};
struct Time_Debounce
{
    WORD   wTime;            //数字量输入消颤周期

};
struct Para_5A
{
    LONG   lPare;            //模拟量输入系数

};
struct Para_1A
{
    LONG   lPare;            //模拟量输入系数

};
//设备描述对象
struct TNetCfg{
    char	      		strDevType[16];		//设备类型
    WORD				nAI;					//遥测个数
    WORD				nBI;					//遥信个数
    WORD				nCI;					//电度个数
    WORD				nBO;					//遥控个数
    WORD				nSerNum;			//串口个数
    WORD				nCanNum;			//CAN网端口个数
    WORD				nEthNum;			//以太网端口个数
    WORD				nSW;					//软压板个数
    WORD				nCFG;					//配置字个数
    WORD				nSET;					//定值个数
    WORD				nSETArea;				//定值区个数
    WORD				nSETAreaCur;			//当前定值区号
    WORD				nSystemSET;			//辅助定值个数
    WORD				nCF;					//系数个数
    WORD				nRM;					//保护测量值个数
    WORD				nRE;					//保护动作个数
    WORD				nTC;						//传动个数
    WORD				nLanguageNo;			//语言编号
    WORD				nMBO;					//镜像位对象个数
};
/**********************公共函数**************************/
struct KF65_TrelayDataTable
{
    WORD nSW;           //软压板个数
    WORD nCFG;          //配置字个数
    WORD nSET;          //定值个数
    WORD nSETArea;      //定值区个数
    WORD nSETAreaCur;   //当前定值区号
    WORD nSETAreaCurB;  //当前定值区号反码
    WORD nSystemSET;    //辅助定值个数
    WORD nRT;           //变比个数
    WORD nCF;           //系数个数
    WORD Rsv[7];        //备用
};
struct KF13_TrelayDataTable
{

    WORD nChannelSrc;       //通道源个数
    WORD nChannel;      //通道个数
    WORD nCF;           //系数个数
    WORD nSW;           //软压板个数
    WORD nCFG;          //配置字个数
    WORD nSET;          //定值个数
    WORD nSETArea;      //定值区个数
    WORD nSETAreaCur;   //当前定值区号
    WORD nSETAreaCurB;  //当前定值区号反码
    WORD nSystemSET;    //辅助定值个数

    WORD Rsv[6];        //备用
};
struct TrelayDataTable
{
    WORD nChannelSrc;       //通道源个数
    WORD nChannel;      //通道个数
    WORD nCF;           //系数个数
    WORD nSW;           //软压板个数
    WORD nCFG;          //配置字个数
    WORD nSET;          //定值个数
    WORD nSETArea;      //定值区个数
    WORD nSETAreaCur;   //当前定值区号
    WORD nSETAreaCurB;  //当前定值区号反码
    WORD nSystemSET;    //辅助定值个数
    WORD nRT;           //变比个数
    WORD Rsv[7];        //备用
    int            iDeviceType;
    TrelayDataTable()
    {
        memset(this,0,sizeof(TrelayDataTable));
    }
    void Convert(KF65_TrelayDataTable DataTable)
    {
        memcpy((char*)&this->Rsv,(char*)&DataTable.Rsv,7);
        this->nCF =DataTable.nCF;
        this->nSW =DataTable.nSW;
        this->nCFG =DataTable.nCFG;
        this->nSET =DataTable.nSET;
        this->nSETArea =DataTable.nSETArea;
        this->nSETAreaCurB =DataTable.nSETAreaCurB;
        this->nSystemSET =DataTable.nSystemSET;
        this->nRT =DataTable.nRT;
        this->nCF =DataTable.nCF;
    }
    KF65_TrelayDataTable GetKF65_DataTable()
    {
        KF65_TrelayDataTable m_disp;
        memcpy((char*)&m_disp.Rsv,(char*)&this->Rsv,7);
        m_disp.nCF =this->nCF;
        m_disp.nSW =this->nSW;
        m_disp.nCFG =this->nCFG;
        m_disp.nSET =this->nSET;
        m_disp.nSETArea =this->nSETArea;
        m_disp.nSETAreaCurB =this->nSETAreaCurB;
        m_disp.nSystemSET =this->nSystemSET;
        m_disp.nRT =this->nRT;
        m_disp.nCF =this->nCF;
        return m_disp;
    }
    void Convert(KF13_TrelayDataTable DataTable)
    {
        memcpy((char*)&this->Rsv,(char*)&DataTable.Rsv,6);
        this->nChannelSrc =DataTable.nChannelSrc;
        this->nChannel =DataTable.nChannel;
        this->nCF =DataTable.nCF;
        this->nSW =DataTable.nSW;
        this->nCFG =DataTable.nCFG;
        this->nSET =DataTable.nSET;
        this->nSETArea =DataTable.nSETArea;
        this->nSETAreaCurB =DataTable.nSETAreaCurB;
        this->nSystemSET =DataTable.nSystemSET;

    }
    KF13_TrelayDataTable GetKF13_DataTable()
    {
        KF13_TrelayDataTable m_disp;
        memcpy((char*)&m_disp.Rsv,(char*)&this->Rsv,6);
        m_disp.nChannelSrc =this->nChannelSrc;
        m_disp.nChannel =this->nChannel;
        m_disp.nCF =this->nCF;
        m_disp.nSW =this->nSW;
        m_disp.nCFG =this->nCFG;
        m_disp.nSET =this->nSET;
        m_disp.nSETArea =this->nSETArea;
        m_disp.nSETAreaCurB =this->nSETAreaCurB;
        m_disp.nSystemSET =this->nSystemSET;
        return m_disp;

    }
};
struct File_Info //OS文件，文件列表 单结构
{

    char name[32];       //文件名称


    DWORD len  ;      //文件长度
};
struct	Pub_SET_Disp{
    char			strCHName[NAME_MAX_LEN];                  //中文名称		用于液晶显示和维护软件查看
    char			strSymbol[SYMBOL_MAX_LEN];                  //简称
    float			fMaxValue;			//最大值
    float			fMinValue;			//最小值
    char			strUnit[UNIT_MAX_LEN];			//单位
    WORD			wCFG;				//关联配置字个数
    BYTE			byCfgList[PUB_MAX_CFG_NUM];         //配置字表
    WORD			wItemStart;			//定值描述条目起始
    WORD			wItemNum;			//定值描述条目个数
    WORD			wDec;				//小数点位数		液晶显示用
    WORD			wCFIndex;			//系数序号
    WORD			wRsv[SET_MAX_RSV_NUM];			//保留
    int            iDeviceType;
    int            iName_len;
    int            iCfg_len;
    int            iRsv_len;
    Pub_SET_Disp()
    {
        memset(this,0,sizeof(Pub_SET_Disp));
    }
    void SetName(char *dat)
    {
        memset(strCHName,0,NAME_MAX_LEN);
        switch (iDeviceType) {
        case DEVICE_KF1300:
            memcpy(strCHName,dat,KF13V1_MAX_NAME_NUM);
            iName_len=KF13V1_MAX_NAME_NUM;
            break;
        case DEV_DCP3:
            memcpy(strCHName,dat,KF13V2_MAX_NAME_NUM);
            iName_len=KF13V2_MAX_NAME_NUM;
            break;
        case DEV_DCP3L:
            memcpy(strCHName,dat,KF13S_MAX_NAME_NUM);
            iName_len=KF13S_MAX_NAME_NUM;
            break;
        case DEVICE_KF6500S:
            memcpy(strCHName,dat,KF65S_MAX_NAME_NUM);
            iName_len=KF65S_MAX_NAME_NUM;
            break;
        default:
            memcpy(strCHName,dat,KF65V2_MAX_NAME_NUM);
            iName_len=KF65V2_MAX_NAME_NUM;
            break;
        }
    }
    void SetCfgList(BYTE *dat)
    {
        memset(byCfgList,0,PUB_MAX_CFG_NUM);
        switch (iDeviceType) {
        case DEVICE_KF1300:
            memcpy(byCfgList,dat,KF13V1_CFG_NUM);
            iCfg_len=KF13V1_CFG_NUM;
            break;
        case DEV_DCP3:
            memcpy(byCfgList,dat,KF13V2_MAX_CFG_NUM);
            iCfg_len=KF13V2_MAX_CFG_NUM;
            break;
        case DEV_DCP3L:
            memcpy(byCfgList,dat,MAX_CFG_NUM);
            iCfg_len=MAX_CFG_NUM;
            break;
        case DEVICE_KF6500S:
            memcpy(byCfgList,dat,KF65_MAX_CFG_NUM);
            iCfg_len=KF65_MAX_CFG_NUM;
            break;
        default:
            memcpy(byCfgList,dat,KF65_MAX_CFG_NUM);
            iCfg_len=KF65_MAX_CFG_NUM;
            break;
        }
    }
    void SetRsvList(WORD *dat)
    {
        memset(wRsv,0,SET_MAX_RSV_NUM);
        switch (iDeviceType) {
        case DEVICE_KF1300:
            memcpy(wRsv,dat,KF13V1_SET_RSV_NUM);
            iRsv_len=KF13V1_SET_RSV_NUM;
            break;
        case DEV_DCP3:
            memcpy(wRsv,dat,KF13V2_SET_RSV_NUM);
            iRsv_len=KF13V2_SET_RSV_NUM;
            break;
        case DEV_DCP3L:
            memcpy(wRsv,dat,KF13S_SET_RSV_NUM);
            iRsv_len=KF13S_SET_RSV_NUM;
            break;
        case DEVICE_KF6500S:
            memcpy(wRsv,dat,KF65S_SET_RSV_NUM);
            iRsv_len=KF65S_SET_RSV_NUM;
            break;
        default:
            memcpy(wRsv,dat,KF65V2_SET_RSV_NUM);
            iRsv_len=KF65V2_SET_RSV_NUM;
            break;
        }
    }
    void Convert(T130_SET_Disp m_disp)
    {
        //        this->SetName(m_disp.strCHName);
        //        this->SetCfgList(m_disp.byCfgList);
        //        this->SetRsvList(m_disp.wRsv);
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->byCfgList,m_disp.byCfgList,MAX_CFG_NUM);
        memcpy(this->wRsv,m_disp.wRsv,3*sizeof(WORD));
        memcpy(this->strSymbol,m_disp.strSymbol,SYMBOL_MAX_LEN);
        memcpy(this->strUnit,m_disp.strUnit,UNIT_MAX_LEN);
        this->fMaxValue =m_disp.fMaxValue;
        this->fMinValue =m_disp.fMinValue;
        this->wCFG =m_disp.wCFG;
        this->wItemStart =m_disp.wItemStart;
        this->wItemNum =m_disp.wItemNum;
        this->wDec =m_disp.wDec;
        this->wCFIndex =m_disp.wCFIndex;
    }
    T130_SET_Disp Get_T130_SET_Disp( )
    {
        T130_SET_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,KF13V2_MAX_NAME_NUM);
        memcpy((char*)&m_disp.wRsv,(char*)&this->wRsv,KF13S_SET_RSV_NUM);
        memcpy(m_disp.byCfgList,this->byCfgList,MAX_CFG_NUM);
        memcpy(m_disp.strSymbol,this->strSymbol,SYMBOL_MAX_LEN);
        memcpy(m_disp.strUnit,this->strUnit,UNIT_MAX_LEN);
        m_disp.fMaxValue =this->fMaxValue;
        m_disp.fMinValue =this->fMinValue;
        m_disp.wCFG =this->wCFG;
        m_disp.wItemStart =this->wItemStart;
        m_disp.wItemNum =this->wItemNum;
        m_disp.wDec =this->wDec;
        m_disp.wCFIndex =this->wCFIndex;
        return m_disp;
    }
    void Convert(TDCP3L_SET_Disp m_disp)
    {
        //        this->SetName(m_disp.strCHName);
        //        this->SetCfgList(m_disp.byCfgList);
        //        this->SetRsvList(m_disp.wRsv);
        memcpy(this->strCHName,m_disp.strCHName,32);
        memcpy(this->byCfgList,m_disp.byCfgList,MAX_CFG_NUM);
        memcpy(this->wRsv,m_disp.wRsv,3*sizeof(WORD));
        memcpy(this->strSymbol,m_disp.strSymbol,SYMBOL_MAX_LEN);
        memcpy(this->strUnit,m_disp.strUnit,UNIT_MAX_LEN);
        this->fMaxValue =m_disp.fMaxValue;
        this->fMinValue =m_disp.fMinValue;
        this->wCFG =m_disp.wCFG;
        this->wItemStart =m_disp.wItemStart;
        this->wItemNum =m_disp.wItemNum;
        this->wDec =m_disp.wDec;
        this->wCFIndex =m_disp.wCFIndex;
    }
    TDCP3L_SET_Disp Get_TDCP3L_SET_Disp( )
    {
        TDCP3L_SET_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,KF13V2_MAX_NAME_NUM);
        memcpy((char*)&m_disp.wRsv,(char*)&this->wRsv,KF13S_SET_RSV_NUM);
        memcpy(m_disp.byCfgList,this->byCfgList,MAX_CFG_NUM);
        memcpy(m_disp.strSymbol,this->strSymbol,SYMBOL_MAX_LEN);
        memcpy(m_disp.strUnit,this->strUnit,UNIT_MAX_LEN);
        m_disp.fMaxValue =this->fMaxValue;
        m_disp.fMinValue =this->fMinValue;
        m_disp.wCFG =this->wCFG;
        m_disp.wItemStart =this->wItemStart;
        m_disp.wItemNum =this->wItemNum;
        m_disp.wDec =this->wDec;
        m_disp.wCFIndex =this->wCFIndex;
        return m_disp;
    }
    void Convert(T650_SET_Disp m_disp)
    {
        //        this->SetName(m_disp.strCHName);
        //        this->SetCfgList(m_disp.byCfgList);
        //        this->SetRsvList(m_disp.wRsv);
        memcpy(this->strCHName,m_disp.strCHName,20);
        memcpy(this->byCfgList,m_disp.byCfgList,KF65_MAX_CFG_NUM);
        memcpy(this->wRsv,m_disp.wRsv,3*sizeof(WORD));
        memcpy(this->strSymbol,m_disp.strSymbol,SYMBOL_MAX_LEN);
        memcpy(this->strUnit,m_disp.strUnit,UNIT_MAX_LEN);
        this->fMaxValue =m_disp.fMaxValue;
        this->fMinValue =m_disp.fMinValue;
        this->wCFG =m_disp.wCFG;
        this->wItemStart =m_disp.wItemStart;
        this->wItemNum =m_disp.wItemNum;
        this->wDec =m_disp.wDec;
        this->wCFIndex =m_disp.wCFIndex;
    }
    T650_SET_Disp Get_T650_SET_Disp()
    {
        T650_SET_Disp m_disp;
        memcpy(m_disp.strCHName,this->strCHName,KF65V2_MAX_NAME_NUM);
        memcpy((char*)&m_disp.wRsv,(char*)&this->wRsv,KF13S_SET_RSV_NUM);
        memcpy(m_disp.byCfgList,this->byCfgList,KF65_MAX_CFG_NUM);
        memcpy(m_disp.strSymbol,this->strSymbol,SYMBOL_MAX_LEN);
        memcpy(m_disp.strUnit,this->strUnit,UNIT_MAX_LEN);
        m_disp.fMaxValue =this->fMaxValue;
        m_disp.fMinValue =this->fMinValue;
        m_disp.wCFG =this->wCFG;
        m_disp.wItemStart =this->wItemStart;
        m_disp.wItemNum =this->wItemNum;
        m_disp.wDec =this->wDec;
        m_disp.wCFIndex =this->wCFIndex;
        return m_disp;

    }
};
struct NameConf //NameConf文件，
{

    char name[NAME_MAX_LEN];       //文件名称


    WORD Rsv[2]  ;      //备用
    NameConf()
    {
        memset(this,0,sizeof(NameConf));
    }
};
typedef unsigned long   Elf32_Addr;
typedef unsigned short  Elf32_Half;
typedef unsigned long   Elf32_Off;
typedef long            Elf32_Sword;
typedef unsigned long   Elf32_Word;
#define EI_NIDENT	16
typedef struct {
    unsigned char	e_ident[EI_NIDENT];
    Elf32_Half	e_type;			/* ET_XXX */
    Elf32_Half	e_machine;		/* EM_XXX */
    Elf32_Word	e_version;		/* EV_XXX */
    Elf32_Addr	e_entry;
    Elf32_Off	e_phoff;
    Elf32_Off	e_shoff;
    Elf32_Word	e_flags;		/* EF_XXX */
    Elf32_Half	e_ehsize;
    Elf32_Half	e_phentsize;
    Elf32_Half	e_phnum;
    Elf32_Half	e_shentsize;
    Elf32_Half	e_shnum;
    Elf32_Half	e_shstrndx;
} Elf32_Ehdr;
struct TSysTime{
    quint16       Year;
    quint8        Month;
    quint8        Day;
    quint8        Hour;
    quint8        Minute;
    quint8        Second;
    quint8        Week;
    quint16       MSecond;
};
#define USE_INF_LEN     126
struct FileInf{
    quint16 wCheckSum;
    TSysTime CompileTime;
    TSysTime CreateTime;
    char Soft1[4];
    char Soft2[4];
    char Soft3[4];
    char Soft4[4];
    char HardWareVer1[2];
    char HardWareVer2[2];
    char HardWareVer3[2];
    char HardWareVer4[2];
    char UserInf[USE_INF_LEN];
    quint32 Res[8];
};
struct ST_CheckInf
{
    quint16 wCheckSum;		//初始编译的应用程序文件的16位累加和校验码（初值0x55aa）
    TSysTime CompileTime;		//文件编译时间，为初始编译的应用程序文件的创建时间
    TSysTime CreateTime;	//文件处理时间，即新文件生成时间
    char Soft1[4];
    char Soft2[4];
    char Soft3[4];
    char Soft4[4];
    char HardWareVer1[2];	//硬件版本号，包含4个字段。
    char HardWareVer2[2];
    char HardWareVer3[2];
    char HardWareVer4[2];
    char UserInf[126];	//最终用户描述信息，如：北京十五号地铁线
    quint32 Res[8];	//备用,注意第一个备用内容为校验长度（包括文件开始16个字节）
};
struct Language_Info
{
    int index;
    QString name;
    QString addr;
    bool current;
    QString icon;
    bool DCP_Load;
    bool KF_Load;
};
struct Block_Info
{
    int seek;
    int size;
};
struct AddrMapConfigTable
{
    WORD nAI;
    WORD nSPI;
    WORD nDPI;
    WORD nCI;
    WORD nBO;
    WORD wAddrMapProType;
    WORD Rsv[2];
};
//struct EthlinkConfig_V1_S
//{
//    BYTE		  byNetCardNo;		//网卡编号
//    BYTE		  byLinkNo;			//连接编号
//    BYTE			byDriver;				//规约编号，同上
//    BYTE			byMode;				//控制模式,
//    // D0	=1,作为客户端,=0作为服务器端
//    // D1	=1,使用UDP方式,=0使用TCP方式
//    DWORD		dwSideIP;		//对端IP地址
//    WORD		wSidePort;	//对端 端口号
//} EthlinkConfig_V1;
//struct EthlinkConfig_V2_S
//{
//    BYTE		  byNetCardNo;		//网卡编号
//    BYTE		  byLinkNo;			//连接编号
//    BYTE			byDriver;				//规约编号，同上
//    BYTE			byMode;				//控制模式,
//    // D0	=1,作为客户端,=0作为服务器端
//    // D1	=1,使用UDP方式,=0使用TCP方式
//    DWORD		dwSideIP;		//对端IP地址
//    WORD		wSidePort;	//对端 端口号
//    DWORD		dwSidemask;		//对端掩码
//    DWORD		dwGatewap;		//本侧
//} EthlinkConfig_V2;
//删除给定的目录
bool deleteDir(const QString dirName);
char * GBKToUTF8(const std::string& strGBK);
void encodePassword(char *password, char *code, int size);
void decodingPassword(char *code, char *password, int size);

//QString GBKToUTF8(QString strGBK);
//LPC校验
quint8 LPC(quint8* data, quint16 dataSize, quint8 origianlValue = 0);
WORD CheckSum(BYTE* pData, DWORD length);

int NoteBox(QString title, QString context, QMessageBox::Icon icon = QMessageBox::Warning, QMessageBox::StandardButtons  buttons = QMessageBox::Ok | QMessageBox::Cancel);


//QByteArray 转int（） 直接转化
int bytesToInt(QByteArray bytes);


//int转QByteArray
QByteArray  intToByte(int number);
QByteArray  floatToByte(float value);
QByteArray  dwordToByte(DWORD value);
DWORD  wordToDword(WORD LOValue, WORD HIValue);
QByteArray  wordToByte(WORD value);
QByteArray  longToByte(long value);

//DWORD ReversDWord(DWORD dwSource, bool bIsRevers=true);

float _ConvertFloat(float fIn);
DWORD _ConvertDword(DWORD fIn);
WORD _ConvertWord(WORD fIn);
//获得时间字符串  根据数据
QString GetTimeStringFormData(char *data, int size);

//判读该版本是否为KF13系列
bool  isKF13Device(QString name);

//判读该版本是否为KF65系列
bool  isKF65Device(QString name);

//判读是否为KF6571设备
bool  isKF6571Device(QString name);

bool  isKF1300Device(QString name);
bool  isKF1305ADevice(QString name);

bool  isKF1305Device(QString name);
bool  isKF6500SDevice(QString name);
void    sleep(int sec);
WORD CheckSum333(char* pData, DWORD length);
int CheckFileCRC(QString filename);
void ReadFileIni();
void WriteFileIni();
DWORD helpCalcCRC16(const void* pBuf, DWORD dwLen, bool bWrite);
void helpWriteCRC16(void* pBuf, DWORD dwCRC);
DWORD helpReadCRC16(const void* pBuf);
DWORD helpConvertCRC16(DWORD dwCRC);
extern  TNetCfg DeviceCfg;
extern  int Function_ver;

WORD MakeWord_Fun(char* pData);
DWORD MakeDWord_Fun(char* pData);
QString GetCorrectUnicode(const QByteArray &ba);
int GetProtocol_byString(QString);
QString GetString_byProtocol(int);
class SPICombobox :public QItemDelegate
{
    Q_OBJECT

public:
    explicit SPICombobox(QObject *parent = 0);
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;
    QStringList spis;
    int type;
    int Index;
    void setEditorData(QWidget *editor, const QModelIndex &index) const;
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const;

    void updateEditorGeometry(QWidget *editor,
                              const QStyleOptionViewItem &option, const QModelIndex &index) const;
};
class Limit_Edit :public QItemDelegate
{
    Q_OBJECT

public:
    explicit Limit_Edit(QObject *parent = 0);
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;
    int wMin;
    int wMax;
    void setEditorData(QWidget *editor, const QModelIndex &index) const;
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const;

    void updateEditorGeometry(QWidget *editor,
                              const QStyleOptionViewItem &option, const QModelIndex &index) const;
};
extern float Max_value;
extern float Min_Value;
extern int n_dec;
class Value_Edit :public QItemDelegate
{
    Q_OBJECT

public:
    explicit Value_Edit(QObject *parent = 0);
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;
    void setEditorData(QWidget *editor, const QModelIndex &index) const;
    void setModelData(QWidget *editor, QAbstractItemModel *model,
                      const QModelIndex &index) const;

    void updateEditorGeometry(QWidget *editor,
                              const QStyleOptionViewItem &option, const QModelIndex &index) const;
};
QString GetABSTimeFormData(TAbsTime stTime);
DWORD ReversDWord_Fun(DWORD wdata,BOOL bIsBigEnd);
WORD ReversWord_Fun(WORD wdata,BOOL bIsBigEnd);

#endif // COMMONINCLUDE_H
