#ifndef KEYVIACOMMONTYPE_H
#define KEYVIACOMMONTYPE_H
#include "windowdefault.h"
#include <QVector>


//发送\接受消息信息结构
struct TRXMessage
{
   BYTE   type;     //接受还是发送  0: 发送  1 接受
   BYTE   id;       //对象,代表该消息是什么类型的消息
   BYTE   reserve1; //消息为多帧传输时使用
   BYTE   reserve2;
   QByteArray    data;
};
struct RelaySignals{
    int   type;
    QByteArray  value;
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
struct input_event_keyvia
{
    unsigned short type;
    unsigned short code;
    unsigned int value;
};

struct HMILogMessage
{
    BYTE        type;
    BYTE        id;       //对象,代表该消息是什么类型的消息
    BYTE        level;
    BYTE        result;
    uint         count;
    long long   Time;
    char        title[64];
    char        details[2240];
};

struct HMILogStruct
{
    uint                   objType;
    uint                   index;
    uint                   value1;
    char                   value2[32];
    uint                   value3;
    uint                   res;
};

struct HMILogTranslateStruct
{
    int         index;
    char        translate[128];
};


#define LOG_LEVEL_L                    1
#define LOG_LEVEL_M                    2
#define LOG_LEVEL_H                    3



#define LOG_INDEX_BASE                 0
#define LOG_CUT_BASE                   999
#define LOG_VALUE_BASE                 1000

#define LOG_TYPE_LOCAL                 0

#define LOG_DATABASE_GETRM                              1
#define LOG_DATABASE_GETBI                              2
#define LOG_DATABASE_GETBO                              3
#define LOG_DATABASE_GETDBI                             4
#define LOG_DATABASE_GETSYSTEMSET                       5
#define LOG_DATABASE_GETTC                              6
#define LOG_DATABASE_AI_AIRANGE_TYPE                    7
#define LOG_DATABASE_AI_AIRANGE_POLARITY                8
#define LOG_DATABASE_STRLIST_AO_CHANNELRANGE_POLARITY   9
#define LOG_DATABASE_GETRETRBYORDER                     10
#define LOG_DATABASE_GETCI                              11
#define LOG_DATABASE_GETCOMSET                          12
#define LOG_DATABASE_GETSET                             13

#define NAME_MAX_LEN           128

/*********************通信方面的全局变量或宏**************************/
//共用的每帧的结构个数
#define PREFRAME_MAXCOUNT      40

//文件传输帧 每帧的最大长度
//#define PRE_FILEFRAME_MAXLENGTH     512

#if defined(Q_OS_WIN)

#define PRE_FILEFRAME_MAXLENGTH     960

#else

#define PRE_FILEFRAME_MAXLENGTH     512

#endif

//测量源有效标识
#define SOURCEVALIED     0x55AA33CC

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
#define	FUN_COMMON		    50		//通用功能吗
#define FUN_ANSWER		    0x80		//基于时标的事项查询服务

#define	FUN_ACCESS		    55		//通用功能吗


#define FUN_BCUPANDUPDTMPUTOUSB     51
#define FUN_BCUPANDUPDTUSBTOMPU     52


#define DIRECT_HMI_TO_WINDOWS    1
#define DIRECT_WINDOWS_TO_HMI    2

#define OPT_FILE_READ_TRANSPORT    0        //透明传输读取
#define OPT_FILE_READ_START        1
#define OPT_FILE_READ_END          2
#define OPT_FILE_WRITE_TRANSPORT   3
#define OPT_FILE_WRITE_START       4
#define OPT_FILE_WRITE_END         5
#define OPT_FILE_PREPARE           7
#define OPT_FILE_PREPARE_ECHO      8
#define OPT_FILE_READ_TRANSPORT_MULTIPLE_FRAME      10
#define OPT_FILE_TEST_LINK_FRAME   11
#define OPT_FILE_HMI_SCREEN_SHOT   12
#define OPT_FILE_HMI_LOG           13
#define OPT_FILE_SCREEN_TRANS     16
#define OPT_UPDATE_SCREEN_TRANS   17
#define OPT_HEATBEAT_HMITOPC      18


#define FT_KF1300   0      //应用程序
#define FT_MAINWIRE 1        //主接线图
#define FT_LANGUAGE 2        //多语言
#define FT_RESETHMI 3        //重启

#define FT_FILE_CLASS 0        //
#define SCREEN_SHOT 0        //

//对象类型定义
#define OBJ_NULL		0		//空
#define OBJ_AI			1		//遥测
#define OBJ_AIQUA		2		//带品质的遥测
#define OBJ_AIBURST		3		//变化的遥测
#define OBJ_AIPARA      4
#define	OBJ_BI			8		//单点遥信
#define	OBJ_DBI			9		//双点遥信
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
#define OBJ_BOSTATUS	27		//单点遥控数据
#define OBJ_BO			30		//单点遥控数据
#define OBJ_BODOUBLE		31		//双点遥控数据
#define OBJ_AO			32		//遥调
#define OBJ_TQ			34		//同期
#define OBJ_OUTPUT		35		//传动
#define OBJ_COMCOMMON		36		//通用对象  定值复制、手动录波、模拟报告等
#define OBJ_LEDS        37          //ledstatus
#define OBJ_BOWITHLOCK        38          //BOwithlock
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
#define OBJ_CLOCK           60		//time and Summer/timezone
#define OBJ_ABSCLOCK		61		//only time
#define OBJ_FILEDATA		62		//文件数据
#define	OBJ_FILEDISP		63		//文件描述
#define OBJ_VARIAL		64		//变量类型
#define OBJ_MODTYPE		65		//系数整定类型
#define OBJ_REBOOT		66		//系统复位
#define	OBJ_TTRANSPORT		67		//透明数据

#define	OBJ_LICENSE		69		//LICENSE
#define OBJ_INCHANNELSOURCE	70		//模拟输入通道源
#define	OBJ_CFGWORD		75		//读取配置字
#define OBJ_INCHANNELRANGE	71		//模拟输入通道范围      // 模拟通道校正
#define OBJ_PARAMCONFIG		80		//系统配置参数
#define OBJ_MAPBIT		81		//镜像位
#define OBJ_TZCOUNTER		82		//跳闸次数
#define OBJ_FL                  83		//测距

#define OBJ_HARDWAREINFO     86      //hardware info
#define OBJ_RC               87      //?
#define OBJ_RemoteLocal     90      //RemoteLocal
#define OBJ_RemoteLocalControlMode     91      //RemoteLocalControlMode


#define OBJ_HMICONFIG        98      //HMI config
#define OBJ_FUNCTIONKEY      111     //Function key
#define OBJ_HMICONFIGWINDOWS 112      //HMI config
#define OBJ_HMIUPDATABYPC    113     //HMI UPDATA BYPC
#define OBJ_GOOSESTATUS      115     //Goose Status
#define OBJ_GETFILECRC       120     //Skip file when start up

#define OBJ_ACCESS           121     //
#define OBJ_HMI_START        122     //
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

#define ID_UPDATAFILE             130               //yunchengqidong xiewenjian
//#define ID_WRITEFILE            131               //下载文件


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

#define ID_GETCLOCK          127                //获得时钟含时区和夏令时
#define ID_SETCLOCK          128                //设置时钟含时区和夏令时

#define ID_LEDS              132                //Lesstatus
#define ID_GETLICENSE        133                //get license
#define ID_GETHARDWAREINFO      134                //get hardwareinfo.

#define ID_FUNKEY_PRESSDE     135               //
#define ID_MAINWIREINGBO      136               //
#define ID_GETREMOTELOCAL     137               //
#define ID_GETREMOTELOCALCONTROLMODE     138               //
#define ID_SETREMOTELOCAL     139               //
#define ID_SETREMOTELOCALCONTROLMODE     140               //
#define ID_GETRCATTRIBUTE      142
#define ID_SETRCATTRIBUTE      143

#define ID_LENTHERR      1					//文件长度错
#define ID_MeMRYEER      2					//内存分配错
#define ID_READERR      3					//文件读取错
#define ID_WRITEERR      4					//文件写入错
#define ID_TiMEERR      5					//超时错
#define ID_CRCERR      6					//校验错
#define ID_ABORTERR      7					//强制中断
#define ID_UNKWONFILE      8					//未知文件


#define ID_ONEKEYBACKUPTOUSB        144
#define ID_SAVEWAVELOGTOUSB         145
#define ID_LISTDIR                  146
#define ID_UPDATAFROMUSB            147
#define ID_HMICONFIGFROMMPU         148
#define ID_HMICONFIGTOMPU           149
#define ID_UPDATEHMIFROMPC          150
#define ID_FUNCTIONKEY              151
#define ID_READCRCOFFILES           152
#define ID_WINDOWSWRITECONFIGTOHMI  153
#define ID_WINDOWSREADCONFIGFROMHMI 154

#define ID_GOOSESTATUS              155
#define ID_CLEANKEEPONTIME          156

#define ID_GETBOSTATUS              157
#define ID_GETDPI                   158
#define ID_DSOE                     159               //DSOE

#define  ID_GETAIPARA               160


#define ID_GETMIMIC                 161
#define ID_GETLAN                   162


#define ID_ACCESS                   163

#define ID_GETSAFEMESG              164

#define ID_HMI_START                165

#define HMILOG_ACK                  1
#define HMILOG_APENDLOG             2
#define HMILOG_READLOG              3
#define HMILOG_READLOGLIST          4
#define HMILOG_READLOGLISTFORCE     5
#define HMILOG_SEQ                  6
#define HMILOG_RECOVERY             7
#define HMILOG_SKIPFILE             8
#define HMILOG_GETSKIPFILE          9

#define HMILOG_ACK_ID_OK            1
#define HMILOG_ACK_ID_ERROR         2

#define HMILOG_LOGOK                1
#define HMILOG_LOGERROR             2
#define HMILOG_LOGLISTNOCHANGE      3



#define SIGNAL_FILE                     1
#define SIGNAL_CLONEPROGRESSBARVALUEU   2
#define SIGNAL_CLONEPRONOTESTR          3

struct HMILogFileInfo
{
   int         position;
   int         index;
   int         fileName;
   int         size;
};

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
//绝对时钟
struct TAbsTime{
        DWORD Lo;
        WORD Hi;
};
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
    WORD					Rsv[7];						//备份
}TbasicEventPtrList;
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
//SOE结构定义

struct SOE_Struct
{
    WORD					wNo;						//遥信序号
    BYTE					bStatus;					//变位后状态。0x00：分 0xFF：合
    TAbsTime					stTime;				//发生时间
};

struct SOE_Cache_Struct
{
    char					cColumnAt1[64];
    char					cColumnAt2[16];
    char					cColumnAt3[64];
};


struct DSOE_Struct
{
    WORD					wNo;						//遥信序号
    BYTE					bStatus;					//
    TAbsTime					stTime;				//发生时间
};

//操作记录数据格式

struct OperateRecord
{
    WORD					nClass;						//操作类别
    TAbsTime				absTime;					//操作时间
    DWORD					dwDevName;				//操作对象 	发生操作事件的设备名
    DWORD 					dwOperator;				//操作源 操作任务号或端口号
    DWORD 					dwValue;				//操作值
    DWORD 					dwAttr;				//操作属性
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

//以下为配置文件结构
//*************************************************
//
//以下为保护装置专用数据结构
//
//*************************************************

//模块对象


#define		ES_MAX_LINE                 254
#define		MAX_FD_NUM                  32           //错误的gesh
#define		KF65_MAX_FD_NUM             48           //错误的
#define		MAX_CFG_NUM                 16           //配置字个数
#define		KF65_MAX_CFG_NUM            32           //配置字个数

#define     KF13_MAX_GROUP_NUM          16          //定值区个数
#define     KF65_MAX_GROUP_NUM          16          //定值区个数
#define     MAX_NAME_LEN                64          //作用域:keyviacommontype.h 功能:定义strname长度
#define     ADDITIVE_NAME_LEN           32          //作用域:moduleobject.cpp 功能:在32位strname基础上增加的位数，如变为64位strname时此值应为32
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
       // WORD		wFlag;			//D0：	=1 需要同步模块文件，
                                                //	=0 不需同步模块文件
                                                //D1：	=1 已同步模块，
                                                //	=0 未同步模块
        DWORD		dwMagic;		//修改掩码,记录文件是否进行过修改
        TSYSTIME	sysTime;		//修改时间
        BYTE        bFlagNew1;
        BYTE        bFlagNew2;
        WORD		wrsv;
        WORD		wCheck;		//文件头校验，采用CRC校验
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

//网络时钟参数
struct NetCTimePara
{
    DWORD		timezone;					//时区
    DWORD		sntptimemode;			    //sntp对钟模式
    DWORD		sntptimeserver[3];		    //sntp时钟服务器1\2\3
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
    WORD        wSystemSETCount;
    WORD        wReportCount;
    WORD		wSize;			//字符宽度
    WORD        wDOGOCount;   //开出、Goose 开出总个数 2022.5.9 dcl
    BYTE        wVLEDCount;   //VLED总个数 2022.5.18 dcl
    BYTE        byteRsv;
    WORD		Rsv[1];			//备用,预留3 WORD
    //    WORD            wRWCount;                               //继电器字个数
}TNameConfigTable;
//参数描述文件配置表
struct TParaDispTable{
        WORD		wAICount;		//遥测个数
        WORD		wBICount;		//遥信个数
        WORD		wCICount;            //电度个数
        WORD		wBOCount;		//遥控个数
        WORD		wAOCount;		//遥调个数
        WORD		Rsv[11];	//备用,预留14个字节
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
        char    strCHName[MAX_NAME_LEN];
        char	strSymbol[8];		//简称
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

//遥信参数
struct	T130_DBIPara{
        char    strCHName[MAX_NAME_LEN];
        char	strSymbol[8];		//简称
        WORD	wControl;		//控制字
        WORD	wMaptoDiNo;		//映射到DI的序号
        WORD    wFilterTime;    //遥信去抖
};

struct	T650_BIPara{
        char	strSymbol[8];		//简称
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

//电度参数,固定显示2位小数点
struct	T130_CIPara{
        char    strCHName[MAX_NAME_LEN];			//中文名称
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

//遥控参数
struct	T130_BOPara{
        char	strCHName[MAX_NAME_LEN];			//中文名称
        char	strSymbol[8];			//简称
        DWORD	dwControl;			//控制字
        WORD	wSwitchNo;			//开关号,对应的继电器号
        WORD	wRelayNo;			//继电器字偏移,保护虚遥控有效
        WORD	wLastTime;			//动作持续时间,单位：ms
        WORD	wRsv[3];
};

struct	T650_BOPara{
        char	strSymbol[8];			//简称
        DWORD	dwControl;			//控制字
        WORD    wNameIndex;
        WORD	wSwitchNo;			//开关号,对应的继电器号
        WORD	wRelayNo;			//继电器字偏移,保护虚遥控有效
        WORD	wLastTime;			//动作持续时间,单位：ms
};

//遥调参数
struct	T130_AOPara{
        char		strCHName[MAX_NAME_LEN];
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

//串口参数
struct	TFaultLocationPara{
        WORD	bMode;

        WORD	wLocalPortB;
        WORD	wLocalPortC;

        WORD	wRemotePortB;
        BYTE    bIP4B;
        BYTE    bIP3B;
        BYTE    bIP2B;
        BYTE    bIP1B;
        BYTE    bMask4B;
        BYTE    bMask3B;
        BYTE    bMask2B;
        BYTE    bMask1B;
        WORD	bRoteB;
        WORD	bNetB;

        WORD	wRemotePortC;
        BYTE    bIP4C;
        BYTE    bIP3C;
        BYTE    bIP2C;
        BYTE    bIP1C;
        BYTE    bMask4C;
        BYTE    bMask3C;
        BYTE    bMask2C;
        BYTE    bMask1C;
        WORD	bRoteC;
        WORD	bNetC;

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

//以太网配置参数
struct TEthCFGDat{
    WORD		wPortID;		//端口标识,对应的端口ID号,类型+编号
    BYTE		byprotocol;		//规约号,该端口对应的规约编号
    BYTE        byMode;         //通讯模式
                                //D1	=0使用TCP方式
                                //		=1使用UDP方式
    BYTE        byIPPart[4];    //peer IP
    WORD        wPortNum;       //端口号
};



//通道源描述
struct TChannelSrc_Disp
{
     char  strCHName[MAX_NAME_LEN];
};

//通道描述
struct	TChannel_Disp
{
        char	strCHName[MAX_NAME_LEN];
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
    char	strCHName[MAX_NAME_LEN];		//名称,用于液晶显示和维护软件查看
};

struct	T650_CFG_Disp{
    char	strCHName[20];		//名称,用于液晶显示和维护软件查看
};



//定值描述
struct	T130_SET_Disp{
        char			strCHName[MAX_NAME_LEN];                  //中文名称		用于液晶显示和维护软件查看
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

struct	T650_SET_Disp{
        char			strCHName[20];                  //中文名称		用于液晶显示和维护软件查看
        char			strSymbol[16];                  //简称
        float			fMaxValue;			//最大值
        float			fMinValue;			//最小值
        char			strUnit[8];			//单位
        WORD			wCFG;				//关联配置字个数
        BYTE			byCfgList[KF65_MAX_CFG_NUM];         //配置字表
        WORD			wItemStart;			//定值描述条目起始
        WORD			wItemNum;			//定值描述条目个数
        WORD			wDec;				//小数点位数		液晶显示用
        WORD			wCFIndex;			//系数序号
        WORD			wRsv[3];			//保留
};

//公共定值描述
struct	T130_PublicSET_Disp{
        char			strCHName[MAX_NAME_LEN];		//中文名称	用于液晶显示和维护软件查看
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

//系数描述
struct	TCF_Disp{
        char		strSymbol[8];		//简称
        WORD		wCof;			//放大倍数
        WORD		wRet;
};


//保护测量值描述
struct	T130_RM_Disp
{
        char		strCHName[MAX_NAME_LEN];		//简称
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
        BYTE		byFirDec;		//一次小数位数
        BYTE		bySecDec;		//二次小数位数
        WORD		wIndex;			//全局序号，故障电量全局大表，用作搜索键值，不用下到装置里
        WORD		wRTIndex;		//变比索引号
        WORD		wAttr;			//数值类型,10进制还是16进制等
        WORD		wCFIndex;		//系数序号
        BYTE		byFirRate;		//一次数据的进制位数
        BYTE		wRsv[5];		//备用
};

//保护动作描述
struct T130_RE_Disp{
        char		strCHName[MAX_NAME_LEN];		//报告名称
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
//软压板数据
struct T130_SW_Disp{
        char	strCHName[MAX_NAME_LEN];		//软压板字，每位对应一个软压板
};

struct T650_SW_Disp{
        char	strCHName[20];		//软压板字，每位对应一个软压板
};

struct DeviceNameStr{
        char    DeviceNameFromMPU[17];
        char	NameDefineName[11];
        char	ParaConfName[11];
        char	RelayDispName[11];
        bool    loadlocal;
        bool    bfinish;
        bool    bGetDeviceNameFromMPU;
        bool    bGetNameDefineName;
        bool    bGetParaConfName;
        bool    bGetRelayDispName;
};

//继电器字描述,待讨论
struct	TRW_Disp{
};
//录波参数描述
struct T130_Dist_Disp{
        char 	strDevName[MAX_NAME_LEN];			//	装置名称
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

//数字通道参数
struct T130_DC_Disp
{
        char	strCHName[16];		//通道名称
        WORD	wRelayMacro;		//继电器字宏
        WORD	wRsv;			//预留字
};

struct T650_DC_Disp
{
        char	strCHName[8];		//通道名称
        WORD	wRelayMacro;		//继电器字宏
        WORD	wRsv;			//预留字
};
//传动参数
struct T130_TC_Disp{
        char	strCHName[MAX_NAME_LEN];
};

struct T650_TC_Disp{
        char	strCHName[20];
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








//数据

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


//常规描述
struct	TParaDispAll{
        char strCHName[32];		//名称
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

struct GooseStatus
{
    BYTE   number;
    char   strName[30];
    BYTE   status;

};

//网络时钟参数
struct TBILCConfigPara
{
    WORD		wQnBIcount;
    WORD		wQnLCcount;
    WORD        wQnMapcount;
    WORD        Res[4];
};

struct HMIBIConfigPara
{
    WORD		wQn;
    WORD		wQnNO;
    WORD		wQnOFF;
};
struct HMILCConfigPara
{
    WORD		wQn;
    WORD		wQnClose;
    WORD		wQnTrip;
};

struct HMIBILCConfigMap
{
    char		str[8];
    WORD 		wQn;
};

struct VLDSettingRedefine
{
    char        Name[64];
    char        Value[16];
    char        Unit[64];
    int         index;
};

struct VLDSettingRedefineDelete
{
    char        Name[64];
    char        Value[16];
    int         wWhichLineToDDelete;
    int         iSetNumber;
    int         iSetsshowFrameNumber;
};

const quint8 abCrc16Hi[] =
{
   0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00,
   0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1,
   0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
   0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
   0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01,
   0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
   0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80,
   0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
   0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00,
   0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
   0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80,
   0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
   0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01,
   0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1,
   0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
   0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
   0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01,
   0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1,
   0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80,
   0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40
};


const quint8 abCrc16Lo[] =
{
   0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05,
   0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA,
   0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA,
   0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC, 0x14, 0xD4, 0xD5, 0x15,
   0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3, 0x11, 0xD1, 0xD0, 0x10, 0xF0,
   0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35,
   0x34, 0xF4, 0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B,
   0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA,
   0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27,
   0xE7, 0xE6, 0x26, 0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60,
   0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64,
   0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB,
   0x69, 0xA9, 0xA8, 0x68, 0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE,
   0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5, 0x77, 0xB7,
   0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0, 0x50, 0x90, 0x91,
   0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54,
   0x9C, 0x5C, 0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99,
   0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E,
   0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C, 0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46,
   0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80, 0x40
};

#define APP_GET_STATUS              1
#define APP_HAS_GET_TIME            2

struct AppMessage
{
   BYTE        type;
   char        message[128];
};

struct deviceStatus
{
    BYTE StartUP;
    BYTE StartType;
    BYTE ScreenType;
    BYTE StartPartion;
    BYTE HasGetTime;
};
#endif // KEYVIACOMMONTYPE_H
