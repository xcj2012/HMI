#ifndef RECEIVEOBJECT_H
#define RECEIVEOBJECT_H
#include <QThread>
#include <QTcpSocket>
#include "global/global.h"

#if defined(Q_OS_WIN)
#include "qt_qextserialport/win_qextserialport.h"
#endif

#ifdef Q_OS_LINUX
#include "qt_qextserialport/posix_qextserialport.h"
#endif

class keyviaTcpSocket;


class CTcpReceiveThread : public QThread
{
    Q_OBJECT

public:
#if defined(Q_OS_WIN)
    CTcpReceiveThread(TCommunicationType type, keyviaTcpSocket  *pNet, Win_QextSerialPort *pSerial);
#endif
#ifdef Q_OS_LINUX
    CTcpReceiveThread(TCommunicationType type, keyviaTcpSocket  *pNet, Posix_QextSerialPort *pSerial);
#endif

    bool quitFlag;
protected:
    void  run();
    QByteArray SearchOneFrame(QByteArray inData, DWORD *pResout);
    void  handFrame(QByteArray data);
private slots:
    void  stop();
    void  stopRead();
    void  startRead();
    void  readDataSlot();
signals:
    void  showReceiveMessageToProtocolWidget(TRXMessage data);
    void  sendMessage(TRXMessage message);
    void  sendMessage2();
    void  sendHeatBeat();
    void  Rxd_OK_setNetconfigMessage(TRXMessage);
    void  Rxd_ABSclockMessage(TRXMessage);
    void  Rxd_clockMessage(TRXMessage);
    void  Rxd_setClockMessage(TRXMessage);
    void  DataRead();
    //遥测  遥信 电度
    void  Rxd_AIMessage(TRXMessage);
    void  Rxd_RMMessage(TRXMessage);
    void  Rxd_BIMessage(TRXMessage);
    void  Rxd_DPIMessage(TRXMessage);
    void  Rxd_BIParamMessage(TRXMessage);
    void  Rxd_CIMessage(TRXMessage);
    void  Rxd_BOMessage(TRXMessage);
    void  Rxd_CFMessage(TRXMessage);
    void  Rxd_FLMessage(TRXMessage);
    void  Rxd_BOStatusMessage(TRXMessage);

    //报告
    void  Rxd_tripReportMessage(TRXMessage);
    void  Rxd_alarmReportMessage(TRXMessage);
    void  Rxd_protectEventMessage(TRXMessage);
    void  Rxd_operatorEventMessage(TRXMessage);
    void  Rxd_SOEMessage(TRXMessage);
    void  Rxd_DSOEMessage(TRXMessage);
    void  Rxd_bitEventMessage(TRXMessage);
    void  Rxd_runLogMessage(TRXMessage);
    void  Rxd_historyDataMessage(TRXMessage);
    void  Rxd_tripCountMessage(TRXMessage);
    void  Rxd_VersionMessage(TRXMessage);
    void  Rxd_DeviceTypeMessage(TRXMessage);
    void  Rxd_moduleStatusMessage(TRXMessage);

    //系统配置消息 包括: 密码/以太网/串口/CAN/模块地址/系统控制字等信息
    void  Rxd_SystemCfgMessage(TRXMessage);

    //定值
    void  Rxd_SETAreaMessage(TRXMessage);
    void  Rxd_SETMessage(TRXMessage);
    void  Rxd_configWordMessage(TRXMessage);
    void  Rxd_SETCopyMessage(TRXMessage);

    //公共定值
    void  Rxd_publicSETMessage(TRXMessage);

    //软压板
    void  Rxd_SWMessage(TRXMessage);

    //模拟量输入测量范围
    void  Rxd_inChannelRangeMessage(TRXMessage);

    //模拟量输入测量源
    void  Rxd_inChannelSourceMessage(TRXMessage);

    //模拟量输入通道手动校正
    void  Rxd_inChannelManualMessage(TRXMessage);

    //模拟量输出参数设置
    void  Rxd_outchannelParamMessage(TRXMessage);

    //自动校正  输入\输出
    void  Rxd_channelAutoMessage(TRXMessage);

    //测试
    void  Rxd_clearReportMessage(TRXMessage);
    void  Rxd_testReportMessage(TRXMessage);
    void  Rxd_testTCMessage(TRXMessage);
    void  Rxd_testRecordMessage(TRXMessage);

    //高级应用
    void  Rxd_MapbitMessage(TRXMessage);

    void  Rxd_uploadFileMessage(TRXMessage);
    void  Rxd_downloadFileMessage(TRXMessage);
    void  Rxd_downloadFileByMPUMessage(TRXMessage);


    //透明传输
    void  Rxd_transptTransimiteMessage(TRXMessage);

    //模块端口规约
    void  Rxd_portProtocolMessage(TRXMessage);

    //模块端口缓冲区
    void  Rxd_portBufferMessage(TRXMessage);
    //通道选择
    void  Rxd_ChannelChoseMessage(TRXMessage);
    //Time Setting
    //void  Rxd_TimeSetMessage(TRXMessage);

    //Leds
    void  Rxd_LedsMessage(TRXMessage);
    //License
    void  Rxd_LicenseMessage(TRXMessage);
//    //Version
//    void  Rxd_VersionMessage(TRXMessage);
    void  Rxd_HardwareMessage(TRXMessage);
    void  Rxd_getRemoteLocalMessaget(TRXMessage);
    void  Rxd_getRemoteLocalControlModeMessage(TRXMessage);
    void  Rxd_setRemoteLocalMessaget(TRXMessage);
    void  Rxd_setRemoteLocalControlModeMessage(TRXMessage);
    void  Rxd_OnekeybackuptoUSBMessage(TRXMessage);
    void  Rxd_getUpdataAndBackupMessage(TRXMessage);
    void  Rxd_getGooseStatusMessage(TRXMessage);
    void  Rxd_setHMIconfigReadFromMpuMessage(TRXMessage);
    void  Rxd_getconfigFromHMIinWindowsMessage(TRXMessage);
    void  Rxd_setconfigToHMIinWindowsMessage(TRXMessage);
    void  Rxd_setHMIconfigGetFromMpuMessage(TRXMessage);
    void  Rxd_updateHMIfromPCMessage(TRXMessage);
    void  Rxd_recivedFunKeyMessage(TRXMessage);
    void  Rxd_cleanCBKeepOnTimeMessage(TRXMessage);
    void  Rxd_getAccessMessage(TRXMessage);
    void  Rxd_AIParaMessage(TRXMessage);

protected:

    //confim
    void  Rxd_OK_setNetconfig();
    //绝对时钟
    void  Rxd_getABSClock();
    void  Rxd_setABSClock();

    //时钟带时区夏令时
    void  Rxd_getClock();
    void  Rxd_setClock();

    //遥测
    void  Rxd_getAI();
    //保护遥测
    void  Rxd_getRM();
    //遥信
    void  Rxd_getBI();
    void  Rxd_getDPI();
    //遥信参数
    void  Rxd_getBIParam();
    void  Rxd_setBIParam();

    //电度
    void  Rxd_getCI();
    void  Rxd_setCI();

    //遥控
    void  Rxd_setBOPara();
    void  Rxd_getBOPara();
    void  Rxd_setRCAttribute();
    void  Rxd_getRCAttribute();
    void  Rxd_setBO();
    void  Rxd_ControlSelect();
    void  Rxd_SelectExecute();
    void  Rxd_SelectCancel();
    void  Rxd_GetBOstatus();
    void  Rxd_GetSafemsg();
    //事项
    void  Rxd_getTripReport();
    void  Rxd_getAlarmReport();
    void  Rxd_getProtectEvent();
    void  Rxd_getOperatorEvent();
    void  Rxd_getSOE();
    void  Rxd_getDSOE();
    void  Rxd_getBitEvent();
    void  Rxd_getRunLog();
    void  Rxd_getHistoryData();
    void  Rxd_getTripCount();
    void  Rxd_clearTripCount();
    //
    void  Rxd_LedsStatus();
    void  Rxd_RemoteLocal();
    void  Rxd_SetRemoteLocal();
    void  Rxd_GetRemoteLocalControlMode();
    void  Rxd_SetRemoteLocalControlMode();

    //获得模块版本
    void  Rxd_getModuleVersion();
    //获得模块信息
    void  Rxd_getModuleType();
    //模块状态  通信\镜像位状态
    void  Rxd_getModuleStatus();

    //通信地址
    void  Rxd_getSystemParameter();
    void  Rxd_setSystemParameter();

    //通用参数  清除报告\模拟报告\手动录波等等
    void  Rxd_commonParameter();

    //传动
    void  Rxd_setTC();
    void  Rxd_setMimicBo();

    //定值区
    void  Rxd_getSETArea();
    void  Rxd_setSETArea();

    //定值
    void  Rxd_getSET();
    void  Rxd_setSET();

    //配置字
    void  Rxd_getConfigWord();
    void  Rxd_setConfigWord();

    //公共定值
    void  Rxd_getPublicSET();
    void  Rxd_setPublicSET();

    //软压板
    void  Rxd_getSW();
    void  Rxd_setSW();

    //系数
    void  Rxd_getCF();
    void  Rxd_setCF();

    //测距
    void  Rxd_getFL();
    void  Rxd_setFL();


    //模拟量输入范围
    void  Rxd_getInChannelRange();
    void  Rxd_setInChannelRange();

    //模拟量输入源
    void  Rxd_getInChannelSource();
    void  Rxd_setInChannelSource();

    //模拟量输入通道手动校正
    void  Rxd_getInChannelManual();
    void  Rxd_setInChannelManual();

    //模拟量输出通道设置
    void  Rxd_getOutChannelParam();
    void  Rxd_setOutChannelParam();

    //模拟量通道自动校正   输入\输出
    void  Rxd_getChannelAuto();
    void  Rxd_setChannelAuto();
    void  Rxd_calibrChannelAuto();

    //镜像位
    void  Rxd_getMapbit();
    void  Rxd_setMapbit();

    //文件上装
    void  Rxd_uploadFile();

    //文件下载
    void  Rxd_downloadFile();

    //beidong wenjian xiazai
    void  Rxd_uploadFilebyMPU();

    //透明传输
    void  Rxd_transptTransimite();

    //模块端口规约
    void  Rxd_portProtocol();

    //模块端口缓冲区
    void  Rxd_portBuffer();
    //通道选择
    void  Rxd_getChannelChose();
    void  Rxd_setChannelChose();
    void  Rxd_getAIPara();
    //Time setting
    //void  Rxd_GetTimeSetting();
    //void  Rxd_SetTimeSetting();

    //Lisense
    void  Rxd_getLicense();
//    //Versions
//    void  Rxd_getVersion();
    //get HardwareInfo
    void  Rxd_getHardwareInfo();
    //void  Rxd_getRemoteLocal();


    void Rxd_getOnekeybackuptoUSBInfo();
    void Rxd_getSaveWavelogInfo();
    void Rxd_getUpdataFromUSBInfo();
    void Rxd_getDirListInfo();
    void Rxd_setHMIconfig();
    void Rxd_getHMIconfig();
    void Rxd_setConfigToHMIconfig();
    void Rxd_getConfigFromHMI();
    void Rxd_getGooseStatus();
    void Rxd_updateHMIfromPC();
    void Rxd_recivedFunKey();
    void Rxd_cleanCBKeepOnTime();
    void Rxd_getAccess();

private:
    char lpc(QByteArray data,int size);
    QByteArray frameData;
    QByteArray protocolData;
    bool runningFlag;
    WORD length;
    int len;

    RxFrameHead *frameHead;
    keyviaTcpSocket   *pNetPort;
#if defined(Q_OS_WIN)
    Win_QextSerialPort *pSerialPort;
#endif
#ifdef Q_OS_LINUX
    Posix_QextSerialPort *pSerialPort;
#endif
    TCommunicationType comType;
    QMutex pSocketReadMutex;
};
#endif // RECEIVEOBJECT_H
