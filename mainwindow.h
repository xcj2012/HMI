#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>


#include <QtWidgets>
#include "global/global.h"
#include "KeyviaWidgets/keyvialabel.h"
#include "moduleObject/moduleobject.h"

#include "communication/receiveObject.h"
#include "communication/sendObject.h"
#include "communication/cfileupaanddownlthread.h"
#include "communication/qt_qextserialport/keyvianet.h"

#include "KeyviaWidgets/keyvianotebox.h"
#include "KeyviaWidgets/keyviapasswordinput.h"

#include "KeyviaWidgets/keyviatimebase.h"

#include "mytestdialog.h"
#include "menu/keyviamenu.h"
#ifdef Q_OS_LINUX
#include "unix_widgets/keyviakey.h"
#include "unix_widgets/keyvialed.h"
#include  <QDBusConnection>
#include  <QtDBus/QtDBus>
#include "communication/hmilog.h"
#include "execinfo.h"
#include "signal.h"
#endif





#define NO_USE_UPDATA 0
#define RGB565TO1555(rgb) ((unsigned short)((unsigned short)(rgb & 0xf800)>>11 | ((unsigned short)(rgb & 0x7c0) >> 1)|((unsigned short)(rgb & 0x1f) << 10)))

#define CONVERTQBYTETOINT(n) ((QString(result.at((n)*2))).append(QString(result.at((n)*2+1)))).toInt()

struct input_event;

class KeyviaMenu;
class KeyviaButton;
class KeyviaMenusWidget;
class KeyviaComWidget;
class KeyviaLabel;
class KeyviaLabelForVirtualLED;
class CModuleObj;
class CTcpReceiveThread;
class CSendObject;
class Win_QextSerialPort;
class KeyviaTimeBase;
class KeyviaFrameBase;
#ifdef Q_OS_LINUX
class KeyviaLed;
#endif
class KeyviaKey;
class KeyviaLanguagesDataClass;
#ifdef Q_OS_LINUX
class CHmiLogObject;
#endif

class KeyviavirtualPushButton;


struct SerialPortSetting
{
    BYTE comId;
    BaudRateType BaudRate;
    DataBitsType DataBits;
    ParityType Parity;
    StopBitsType StopBits;
    FlowType FlowControl;
};
struct NetPortSetting
{
    BYTE ipaddr_1;
    BYTE ipaddr_2;
    BYTE ipaddr_3;
    BYTE ipaddr_4;
    WORD wPort;
};

struct btnDateStruce2 {
    QPushButton *pButton;
    //QLabel *pLabel;
    KeyviaLabel *pLabel;
    QString Name;
    QString onImagePath;
    QString leaveImagePath;
    QString normalImagePath;
    QString connectSlot;
    QString connectSignalStart;
    QString connectSignalStop;
};




class CTransimitFile;
namespace Ui {
class MainWindow;
}



class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();
    //virtual void  keyPressEvent(QKeyEvent *event);

    QHBoxLayout *mainwindowlayout;         //记录当前布局

    KeyviaFrameBase *currentWidget;             //当前窗口
    KeyviaFrameBase *preWidget;             //上一个窗口
    QHBoxLayout *menuslayout;           //导航界面布局
    QHBoxLayout *comlayout;             //通用界面布局

    KeyviaMenusWidget *pmenuswidget;    //导航界面窗口
    KeyviaComWidget *comWidget;         //通用界面窗口
    class frmNum          *lfrmNum;

    KeyviaComWidget * widgetlist[16];

    KeyviaMenu * menus2;
    KeyviaTimeBase *pKeyviaHmiTime;

    volatile    NetPortSetting  netPortParam;
    volatile    SerialPortSetting serialPortParam;

    KeyviaFrameBase *reportwidget;
    /*连接到服务器的网络参数*/
    //ServerNetSetting  servernet;
    /*网络结构，tcp套接字*/
    keyviaTcpSocket  *pTcpSocket;
    /*串口结构*/
#if defined(Q_OS_WIN)
    Win_QextSerialPort  *pSerialCom;
#endif
#ifdef Q_OS_LINUX
    Posix_QextSerialPort  *pSerialCom;
#endif

    QThread *keysThread;
    QThread *ledsThread;
#ifdef Q_OS_LINUX
    KeyviaKey *keys;
    KeyviaLed *leds;
#else
    QLabel *keys;
#endif

private:
    virtual bool event(QEvent *e);

public:
    QString spinBoxTempCurrentValue;
    QString spinBoxTempPriValue;
    QString qslastTimeSettingBeingChanged;

    CSendObject   *pSendObject;
    CTcpReceiveThread *pTcpReceiveThread;
    CTransimitFile *pTransimitObject;
    QThread  *pThread;
    QThread  *pReCoveryThread;

    //bool f;

    QStringList strWidgetNameList;

    struct btnDateStruce2 btnsInfo[16];

    QImage  ImageClose;
    QPixmap PixmapClose;
    bool    bImageClose;

    QImage  ImageHome;
    QPixmap PixmapHome;
    bool    bImageHome;


    QPixmap PixmapBackGround;
    QPixmap PixmapLocalRemoteL;
    QPixmap PixmapLocalRemoteR;
    QPixmap PixmapLocalRemoteGreen;
    QPixmap PixmapLocalRemoteGray;

    QIcon IconDown;
    QIcon IconUp;
    int currentSelectBtn;

    //choise Mimic Diaglog
    QList<QIcon> IconMimicsList;

    bool bMenuInited;
//    bool bMainShow;

    void  (MainWindow::* menuTextRollStartList[16])();
    void  (MainWindow:: *menuTextRollStopList[16])();

    bool  bfristTimeGetNamedefine;
    bool  bfristTimeGetParaConfig;
    bool  bfristTimeGetRelayDsip;
    bool  bfristTimeGetDBlang;
    bool  bGetLcdini;


    bool  bshowUpgradeMPUMessage;
    bool  bshowUpdate;
    bool  bshowNoteWait;
    int   retrygetdevicenamefromNamedefine;
    int   retrygetdevicenamefromParaconf;
    int   retrygetdevicenamefromRelayDisp;
    int   resettouchpadCount;

    KeyviaNoteBox *transmitBMPtoUSBBox;

    int iSKipRefreshLCDBackLightOffTimer;

    QByteArray imgDataTest;
    QPushButton *hideMainButton;

    deviceStatus recovery_status;

    KeyviaNoteBox *SynchronizingMessage;
    bool bAppentStartLog;

public:
    //CModuleObj *moduleobject;

    void  SendNetconfig();
    void  initLanguageFile();
    void  saveLanguageFile();
    void  loadCurrentUseMimic();
    void  loadLcdini();
    void  saveKeyMimic();
    void  loadKeyMimic();
    void  initMainWidget();
    void  refreshMainButton();

    void  sendLocalHMIconfigToWindows();
    void  checkEMMCHealth();
    void  syncfiles(QString path);
    WORD  DAE_CheckCRC16(BYTE * pbBufferStart, DWORD iLength ,bool bReverse);
    QByteArray  Message_Check_CRC_16(TRXMessage message);

private:
    void  loadUserPasswordData();
    void  newKeyviaMenus();              //新建导航窗口
    void  deleteKeyviaMenus();           //删除导航窗口

    void  MainWindowShowWidget(QWidget *showWidget);   //显示界面
    void  MainWindowHideCurrentWidget();   //隐藏界面

    void  getLocalDarCheck();
    void  setLocalDarFilePath();
    void  updateConfigFile();


    void  initNetConfig();
    void  initSerialConfig();


    void  initMimicNames();
    void  initItemDate();
    void  initLoadImage();
    void  checkUpdataStatus(int *ok);
    void  appendStartUpLog();

protected:
    //事件过滤器，控件焦点改变时发送消息
    bool eventFilter(QObject *obj, QEvent *event);
public slots:

    //void  showTemperature(QString text);
    void  selectItemEvent(int select);
    void  initGlobalData();
    void  reinitReport2Dialog();
    void  readHMIconfigWhenUseWindows();
    void  syncConfigHMItoPC();
private slots:
    void  Connetc_state(QAbstractSocket::SocketState);
    void  skipUploadNamedefineslot();
    void  skipUploadBDLangslot();
    void  skipUploadparaSlot();
    void  skipUploadrelaySlot();
    bool  checkDispIsMatchDecive();
    void  saveScreenToUsbSlot(int number);
    void  LedTestSlot(int number);
    void  setTimeoutKeyviaNoteBox();
    void  resetUploadFileFlagSlot();
    void  service_listen();
    void  service_get_recovery_message(QByteArray str);
    void  service_get_device_status();

    void  service_get(QString st);
    void  recivedreadHMIconfigFromMPU();
    void  recivedResetTouchpadSlot();
    void  recivedsetHMIconfigFromMPU(TRXMessage getmessage);
    void  recivedReadconfigFromHMIinWindows(TRXMessage getmessage);

    void  recivedUpdateHMIfromPC(TRXMessage message);
    void  showUrgentMessage(QString messagestr);
    void  recivedFunKeyMessageSlot(TRXMessage);
    void  refreshUrgentMessageByQueuen();
    void  closeUrgentMessage();
    void  hideUpdateFlag();
    void  sendScreenToUsbSlot();
    void  CheckUpdateSHfile();
    void  markStartUPApp();

    void  clearMarkSKipRefreshLCDBackLightOff();
    void  testReportPage();
    void mainWindowTimerSlot();
public slots:

    //更新DB数据库语言
    void  SwitchDBLanguage();

    bool updateGlobaldata();
    void  openSerial();
    void  closeSerial();
    void  openNet();
    //通信错误
    //void  communicationError(TRXMessage message);
    void  communicationError();

    //建立通信连接
    void  establishCommunication();
    //断开通信连接
    void  disestablishCommunication();
    //连接到了服务器
    void  connectedService();
    //断开了服务器
    void  dicconnectedService();
    void  closeNet();
    void  clearWindow();                  //清空窗口
    void  closedWidget();                 //打开的窗口自己完成关闭
    void  showTinyMenu();                 //显示导航界面2
    void  refreshKeyviaMenus();           //重建导航窗口
    void  showKeyviaMenus();              //显示导航界面到窗口
    void  hideKeyviaMenus();              //不显示导航界面
    bool  showComWidget(QString cfgname); //显示通用界面到窗口，配置文件为cfgname
    bool  showComWidget();                //显示通用界面到窗口，通过信号发送者的objectname获取配置文件

    //显示窗口界面
    bool showWidget(DataClassType widgettype,PTR pdataclass = NULL);

    void  showMenusDialog();
    void  showMeasurmentDialog();
    void  showDIDialog();
    void  showSettingsDialog();
    void  showReportDialog();
    void  showAIDialog();
    void  showAODialog();
    void  showConfigurationDialog();
    void  showCommunicationDialog();
    void  showTestsDialog();
    void  showPasswordDialog();
    void  showLanguageDialog();
    void  showTimeDialog();
    void  showRunningDialog();
    void  showStatersDialog();
    void  showMainWiringDialog();
    void  showUpdateDialog();
    void  showAboutDialog();
    void  showHelpDialog();

    void  showMeasurment2Dialog();
    void  showDI2Dialog();
    void  showSettings2Dialog();
    void  showReport2Dialog();
    void  showAI2Dialog();
    void  showAO2Dialog();
    void  showConfiguration2Dialog();
    void  showCommunication2Dialog();
    void  showTests2Dialog();
    void  showPassword2Dialog();
    void  showLanguage2Dialog();
    void  showTime2Dialog();
    void  showRunning2Dialog();
    void  showStaters2Dialog();
    void  showMainWiring2Dialog();
    void  showUpdate2Dialog();
    void  showUpdateFromPcDialog();
    void  showAbout2Dialog();
    void  showHelp2Dialog();
    void  showMimicDialog();
    void  firstShowMimicDialog();

    void  hidenMain();
    void  showMain();
    void  showMainByPC();

    void  setTitleTime(QString time);
    void  selectItem();
    void  showTemperature(QString text);
    void  receiveKeyEvent(input_event ev);

    void  refreshLanguageFile();
    void  updataLanguageMenu();
    void  saveCurrentUseMimic();
    void  refreshMPULanguageFile();
    void  updataMPULanguageMenu();
    void  receiveTestMessage(TRXMessage);
    void  ReceveMessage(TRXMessage);
    void  testTime(QString time);
    void  testTime2();
    void  LRFocusIn();
    void  LRFocusOut();
    void  restartMimicTimeByEvent();
    void  restartMimicTimeBytimer();
    void  reLoadImage();
    void  setHideKeyviaNoteBox();
    void  showErrOfFailedSaveImageSlot();
    void  showMainDelay();
    void  service_set_time_status(QDateTime time);
private:

    bool  bshowedSynchronizing;


    QMessageBox *VoidLicensemessage;
    QMessageBox *reloadMainMessage;
    QMessageBox *MakeBackUpFilemessage;
    int  timeOutCountHideMakeBackUpFilemessage;

    int  timeOutCountLinkStatusToPC;
    int  timeOutTmpCountLinkStatusToPC;

    bool  bfirstVoidLicensemessage;
    bool  bVoidLicensemessageshow;
    QTimer *preturnmimicTimer;
    bool  bcanBeRestartReturnmimicTimer;
    int   timesofNoChangeOfProessBar;
    int   timesofRetryReloadDarFiles;
    bool  bshowDlgofRetryMessage;
    int   valueofProessBar;
    bool  showmimicByKey;
    bool  bshowTime;
    bool  mainButtonHasFocus;
    bool  skipOnceBecauseMessageUpgradeMPU;
    bool  MessageOfSynchronizingisFocusIn;
    QTimer *repaintThis;
    QMessageBox *message; //show message
    QMessageBox *urgentMessageFromReport;
    QTimer *refreshHMIQnTimer;
    KeyviaFrameBase *SecondPage;
    bool  bfirstFinishUploadFile;
    bool  bstartUploadFiles;

    QMutex messageMutex;

    bool  b_show_report_test;


public:
    bool  bSpinboxKeyOp;
    QByteArray buffer;
signals:
    //只有串口使用,  网口有自己专门的信号机制
    void  startCommunication();
    void  stopCommunication();

    void  closeItem();

    //void  (MainWindow::* menuTextRollStartList)();
    //void  (MainWindow:: *menuTextRollStopList[16])();
    //void  (MainWindow::* mytestsignal)();
    void  MenuTextroll_0_start();
    void  MenuTextroll_0_stop();
    void  MenuTextroll_1_start();
    void  MenuTextroll_1_stop();
    void  MenuTextroll_2_start();
    void  MenuTextroll_2_stop();
    void  MenuTextroll_3_start();
    void  MenuTextroll_3_stop();
    void  MenuTextroll_4_start();
    void  MenuTextroll_4_stop();
    void  MenuTextroll_5_start();
    void  MenuTextroll_5_stop();
    void  MenuTextroll_6_start();
    void  MenuTextroll_6_stop();
    void  MenuTextroll_7_start();
    void  MenuTextroll_7_stop();
    void  MenuTextroll_8_start();
    void  MenuTextroll_8_stop();
    void  MenuTextroll_9_start();
    void  MenuTextroll_9_stop();
    void  MenuTextroll_10_start();
    void  MenuTextroll_10_stop();
    void  MenuTextroll_11_start();
    void  MenuTextroll_11_stop();
    void  MenuTextroll_12_start();
    void  MenuTextroll_12_stop();
    void  MenuTextroll_13_start();
    void  MenuTextroll_13_stop();
    void  MenuTextroll_14_start();
    void  MenuTextroll_14_stop();
    void  MenuTextroll_15_start();
    void  MenuTextroll_15_stop();


    void  test(TRXMessage);
    void  sendNetConfigMessage(TRXMessage);
    void  sendHMIconfigMessage(TRXMessage);
    void  sendHMIStartMessage(TRXMessage);
    void  focusChanged(QWidget *, QWidget *);
    //void  focusOut(QWidget *, QWidget *);
    void  restartMimicTime();
    void  startMimicTime();
    void  stopMimicTime();
    void  refreshLcdLightOffTime();
    void  startLcdLightOffTime();
    void  stopLcdLightOffTime();
    void  signalshowMimicDialog();

    void  repaintfromMain();
    void  plotSignalToTestPage();
    void  startLedsTestSignal();
    void  apendHMIlog(int,QString,QString);
    void  apendHMIlog(int,int,QByteArray,QByteArray);
    void  stopTransimitFileSignal();

    void  rePaintMimicSignal();
    void  ev_siganl(input_event);

    void  CloseAuthWindowSignal();
    void  skipDownLoadFile();
    void  skipDownLoadFile(bool);

signals:
    void  startUploadFile(TFileTransmitMessage);
    void  startTransmitFileToUSB(TFileTransmitMessage);
    void  startTransmitFileToWindows(TFileTransmitMessage);
    void  setTransmitThreadStatus(bool);
    void  setTransmitThreadStatus(bool,bool);

    void  LRimgLoadsuccess();
    void  showreport();
    void  setProgressBarVisible(bool);
    void  setProgressBarName(QString);
    void  setProgressBarBtnshow(bool);

    void  settransmitBMPProgressBarVisible(bool);
    void  settransmitBMPProgressBarName(QString);
    void  settransmitBMPProgressBarBtnshow(bool);

    void  hidenMainsignal();
    void  reUpLoadDarfiles();


    void  setProcessBarTimeoutSlotSignal();
    void  urgentMessageListisEmptySignal();
    void  updatefromPCsignal(QString);

    void  signalLightOffDialog();

    void  relayCloneProgressBarValue(int,int,bool);
    void  relayProgressBarValue(int,int);
    void  relayCloneNoteString(QString);

    void  relaySignalFromMainWindow(RelaySignals);

public slots:
    void  uploadNameDefine();
    void  checkCRCfromFiles();
    void  uploadRelayDisp();
    void  uploadParaConf();
    void  uploadHMIQnFiles();
    void  uploadDBlangFiles();
    void  uploadMPULanguageFiles(QString lan);
    void  uploadDarEndFiles();
    void  finishUploadFile(bool ok);
    void  ShowEnableButton();
    void  deletHMIlogFlagAfterStartUp();
    void  RepaintMain();
    void  setTimeFlag();
    void  timeOutReconnectToMPU();
    void  receiveHeatBeat();
    void  ReconnectToMPU();
    bool  unParkDBlangFiles();
    void  startUploadFiles();
    void  addTXMessageToList(TRXMessage message);
    void  closeMessageBoxSlot(QObject *infoNote);
    void  appendMessageBoxSlot(QObject *infoNote);
    void  relaySignalBetweenDifferentThreads(RelaySignals signal);
private:
    Ui::MainWindow *ui;

    QImage  ImageTemp_R1;
    QImage  ImageTemp_R2;
    QImage  ImageTemp_R1_2;
    QImage  ImageTemp_R2_2;
    int     iProcessBarTimeoutCount;
    int     iProcessBarPre;
    bool    bfinishRefreshFiles;
    int     countOfReceiveHeatBeat;
    bool    bFinishLoadMain;

    QList<RelaySignals> relaySingalList;
    QPushButton *relayQPushButton;

#ifdef Q_OS_LINUX
    CHmiLogObject *hmilog;

#endif

private slots:
    void    finishUploadDBLangFile();
    void    uploadDarFileList();
    static void    signal_handler(int signo);
    void    ShowMakeBackUpFilemessage(bool show);
    void    setMakeBackUpFilemessageText(QString text);
    void    timeOutHideBackUpFilemessage();
    void    timeOutShowLinkStatusToPC();
    void    receivedMessageLinkToPC();
    void    sendRelaySignalFromMainWindow();

    void    recovery_return_status(AppMessage Message);

};

#endif // MAINWINDOW_H
