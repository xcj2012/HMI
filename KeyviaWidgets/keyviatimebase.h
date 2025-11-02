#ifndef KEYVIATIMEBASE_H
#define KEYVIATIMEBASE_H

#include <QWidget>
#include "global/global.h"


class KeyviaTimeBase : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaTimeBase(QWidget *parent = 0);

    QDateTime dateTime;

    //NetCTimePara netCTimepara;//网络时钟参数

    bool bNetTimeParaReady;
    bool bRedundancenetNetReady;
//    bool bSysTimeFirstReady;

    QTimer *pTimer;
    QTimer *pSysTimer;  //用于与系统对时
    QTimer *pSysFirstTimer;  //用于与系统对时
    QTimer *pGetNetTimeParaTimer;
    QTimer *pGetRedundancenetNetTimer;
    QTimer *pGetLicenseTimer;
    QTimer *pGetDeviceTypeTimer;
    QTimer *pGetVersionTimer;
    QTimer *pGetActiveAreaTimer;
    QTimer *pGetUsersPasswordTimer;
    QTimer *pLoadDarFilesTimer;
    QTimer *pSetNetConfigReady;
    QTimer *pGetLocalRemotReady;
    QTimer *pGetLocalRemotControlModeReady;
    QTimer *pSetRunningFlag;
    QTimer *pGetSupperCapatitorTimer;
    QTimer *pWatchDogTimer;
    QTimer *pShowMimicTimer;
    QTimer *pLCDBackLightOffTimer;
    QTimer *pLCDBackLightOffMonitorTimer;
    QTimer *pRebootDeviceColdTimer;
    QTimer *pRebootDeviceHotTimer;
private:
    bool    bStopLCDBackLightOffTimer;
    QDateTime dateTimeTemp;
    quint64 timewhenEmit;
    quint64 timewhenRecive;
    quint64 iProfinetTimeout;
    qint64  timeOffSetToDevice;
    quint64 timewhenSetSystem;
    int     timeOffset;
    QList<QString> SupperCapacitorListPre;
    double  mCpuTotal;
    double  mCpuUse;
    double  cpuRate;
    double  memTotal;
    double  memFree;
    double  memCache;
    int     retryGetVersion;
    int     retryGetDeviceType;
    int     iTimeOutShowMimic;
    int     iTimeOutBackLightOffc;

    uint u32_KeyviaTimeBaseTaskCount;
    bool onTimeBaseTimerTask;
    int     timeWhenDisableWDog;
    bool    hasDisableWDOG;
    bool    bGetAcessInfoFirstTime;

public:
    //本地时钟
    void  getLocalTime();
    void  setLocalTime();

    //系统时钟
    void  getSysTime();
    void  setSysTime(QDateTime *time);
signals:
    void  sendTimeBaseMessage(TRXMessage);
    void  sendGetLicenseMessage(TRXMessage);
    void  sendGetaActiveAreaMessage(TRXMessage);
    void  sendGetUsersPasswordMessage(TRXMessage);
    void  sendSetNetConfigMessage(TRXMessage);
    void  sendGetRemoteLocalControlMode(TRXMessage);
    void  sendSetUsersPasswordMessage(TRXMessage);
    void  sendShowMimic();
    void  getNewLocalRemote();
    void  getLocalRemoteControlMode();
    void  currentTime(QDateTime time);
    void  currentTimeString(QString QStime);
    void  BackLightOffSignal();
public slots:
    void  timeDoneBroadcastTime();
    void  timeDoneGetSysTime();
    void  timeDoneGetNetTimePara();
    void  timeDoneGetSafeMesg();
    void  timeDoneGetRedundancenetNetPara();
    void  timeDoneGetLicense();
    void  timeDoneGetDeviceType();
    void  timeDoneGetVersion();
    void  timeDoneGetActiveArea();
    void  timeDoneShowMimic();
    void  timeDoneLCDBackLightOff();
    void  timeDoneLCDBackLightOffMonitor();
    void  timeDoneUsersPassword();
    void  timeDoneLoadDarFiles();
    void  timeDoneSetNetConfig();
    void  timeDoneGetLocalRemote();
    void  timeDoneGetLocalRemoteControlMode();
    void  GetLocalRemoteControlMode();
    void  timeDoneRebootDeviceCold();
    void  timeDoneRebootDeviceHot();

    void  timeDoneWatchDog();
    void  receiveTimeBaseMessage(TRXMessage);
    void  freshNetTimePara();//刷新网络时钟参数
    void  refreshMimicTime();
    void  startMimicTime();
    void  stopMimicTime();

    void  refreshLcdLightOffTime();
    void  startLcdLightOffTime();
    void  stopLcdLightOffTime();

    void  refreshRebootDeviceColdTime();
    void  stopRebootDeviceColdTime();
    void  refreshRebootDeviceHotTime();
    void  stopRebootDeviceHotTime();

    void  GetSupperCapatitorSlot();
    void  getHardWareInfo();
    bool  getMemUsage();
    bool  getCpuUsage();

private slots:
    void KeyviaTimeBaseTask();
    void timeDoneRefreshAccess();



};

#endif // KEYVIATIMEBASE_H
