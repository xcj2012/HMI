#ifndef SENDOBJECT_H
#define SENDOBJECT_H
#include "QtGui"
#include <QTcpSocket>
#include "global/global.h"
//#include "fprotocolwidget.h"
#if defined(Q_OS_WIN)
#include "qt_qextserialport/win_qextserialport.h"
#endif

#ifdef Q_OS_LINUX
#include "qt_qextserialport/posix_qextserialport.h"
#endif


class keyviaTcpSocket;

class CSendObject : public QThread
{
   Q_OBJECT

public:
#if defined(Q_OS_WIN)
   CSendObject(TCommunicationType type,keyviaTcpSocket  *pNetPort, Win_QextSerialPort *pSerialPort);
#endif
#ifdef Q_OS_LINUX
   CSendObject(TCommunicationType type,keyviaTcpSocket  *pNetPort, Posix_QextSerialPort *pSerialPort);
#endif
   ~CSendObject();

signals:
   void  showSendMessageToProtocolWidget(TRXMessage message);

public slots:
   void  sendMessageToService(TRXMessage message);
   int  sendMessageToServiceByList(TRXMessage message);
protected:
   void run();
private:
   int combinationFrame(BYTE id, BYTE reserve1 = 0);
   void  MakeHead(quint8 AppControlCode);
   bool  MakeTail(void);

   QByteArray Message_Check_CRC_16(TRXMessage message);

    //确认帧
   void  OK(BYTE receiveSeq);            //参数为需要确认的 帧的序列号
   void  netConfig(BYTE receiveSeq);   //网络配置

   //获得\设置 相对时间
   void  getABSClock();
   void  setABSClock();

   //获得\设置 时间含时区夏令时
   void  getClock();
   void  setClock();

   //HMI START
   void  set_HMI_Start();
   //遥测
   void  getAI();
   void  setAI();

   //遥测测试
   void  setAITest();
   void  cancelAITest();
   //65保护遥测
   void  getRM();
   void  setRM();

   //65保护遥测测试
   void  setRMTest();
   void  cancelRMTest();
   //遥信
   void  getBI();
   void  setBI();
   void  getDPI();

   //遥信参数
   void  getBIParam();
   void  setBIParam(BYTE);

   //遥信测试
   void  setBITest();
   void  cancelBITest();

   //电度
   void  getCI();
   void  setCI();

   //遥控
   void  getBOPara();
   void  setBOPara();
   void  getBO();
   void  setBO();
   void  BOSelect();
   void  BOExecutive();
   void  SelectCancel();
   void  getBOStatus();

   void  getRCPara();
   void  setRCPara();
     //定值
   void  getSETArea();
   void  setSETArea();
   void  getSET();
   void  setSET(BYTE reserve);

   //配置字
   void  getConfigWord();
   void  setConfigWord();

   //公共定值
   void  getPublicSET();
   void  setPublicSET(BYTE);

   //软压板
   void  getSW();
   void  setSW();

   //系数
   void  getCF();
   void  setCF(BYTE reserve);

   //测距
   void  getFL();
   void  setFL(BYTE reserve);

   //输入通道测量范围
   void  getInChannelRange();
   void  setInChannelRange();

   //输入通道测量源
   void  getInChannelSource();
   void  setInChannelSource();

   //模拟量通道手动校正
   void  getInChannelManual();
   void  setInChannelManual();

   //自动校正  输入\输出
   void  getChannelAuto();
   void  setChannelAuto();
   void  calibrChannelAuto();

   //获得输出通道属性
   void  getOutChannelParam();
   void  setOutChannelParam();


   //事项
   void  getTripReport();
   void  getAlarmReport();
   void  getProtectEvent();
   void  getOperatorEvent();
   void  getSOE();
   void  getDSOE();
   void  getBitEvent();
   void  getRunLog();
   void  getHistoryData();
   void  getTripCount();
   void  clearTripCount();

   //模块版本
   void  getModuleVersion();

   //模块模块状态 /通信/镜像位状态等等
   void  getModuleStatus();

    //模块重启
   void  setModuleReset();

   //系统参数  模块地址\网络地址\串口\密码等等
   void  getSystemParater();
   void  setSystemParater();

   //通用参数  报告清除\手动录波\模拟报告等等
   void  getCommonParater();
   void  setCommonParater();

   //传动
   void  setTC();
   void  setMimicBo();

   //镜像位
   void  getMapbit();
   void  setMapbit(BYTE);

   //文件上装
   void  upLoadFile();

   //文件下载
   void  downLoadFile();

   //透明传输
   void  transptTransimiteFile();

   //模块规约
   void  getModulePortProtocol();

   //模块端口缓冲区
   void  getModulePortBuffer();
   //检查装置类型
   void  chekDeviceType();
   void  getChannelChose();
   void  setChannelChose();
   void  getTimeSetting();
   void  setTimeSetting();

   //Get License
   void  getLicense();

   //Get Hardware
   void  getHardwareInfo();

   //get RemoteLocalControlMode
   void  getRemoteLocalControlMode();
   void  setRemoteLocalControlMode();
   void  setRemoteLocal();
   void  getRemoteLocal();


   void  setOnekeybcuptousb();
   void  setSaveWavelogtousb();
   void  setUpdataFromUSB();
   void  sendHMIconfig();
   void  repetHMIconfig();
   void  getlistdir();
   void  repetUpdateHMIfromPC();
   void  readCRCWhenStartFromMPU();
   void  windowsWriteConfigToHMI();
   void  windowsReadConfigFromHMI();
   void  getGooseMessage();
   void  cleanCBKeepOnTime();
   void  getAIPara();
   void  getSafeMesg();
   void  getAccessMesg();

private:
   QMutex mutex;
   QByteArray frameData;
   QByteArray customData;
   WORD frameSize;
   BYTE txSequenceId;
   keyviaTcpSocket   *pNetPort;
   bool bAddMessageList;

   QMutex Mutex;
   QMutex pSocketReadMutex;

   long long CRC_0x68_Count;
   long long CRC_All_Count;

   TCommunicationType comType;
#if defined(Q_OS_WIN)
    Win_QextSerialPort *pSerialPort;
#endif

#ifdef Q_OS_LINUX
    Posix_QextSerialPort *pSerialPort;
#endif

};



#endif // SENDOBJECT_H
