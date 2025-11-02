#ifndef KeyviaUpdataAndBackupWidget_H
#define KeyviaUpdataAndBackupWidget_H

#include <QWidget>
#include <QtWidgets>
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyvialabel.h"
#include "global/global.h"
#include "KeyviaWidgets/keyviadoublespinbox.h"

#include <QtXlsx/QtXlsx>
#include "QtXlsx/xlsxdocument.h"
#include "QtXlsx/xlsxformat.h"
#include "QtXlsx/xlsxcellrange.h"
#include "QtXlsx/xlsxchart.h"





#define  BYTESPERNAME 32

#ifdef Q_OS_WIN
#define STARTFRAMEHMITOPC      10    //开始帧
#define STOPFRAMEHMITOPC       11    //结束帧
#define NORMALFRAMEHMITOPC     12    //正常帧
#define RESETHMIFRAMEHMITOPC   13    //重启HMI
#define CONNECTHMIFRAMEHMITOPC 14    //连接HMI
#define PRESETFRAMEHMITOPC     15    //预处理
#define WAITFRAMEHMITOPC       16    //等待
#define PRE_TRANSTPFILEFRAME_MAXLENGTH     512
#define PRE_TRANSTPFILEFRAME_MULTI_LENGTH  30
#endif



#ifdef Q_OS_WIN
class CTransScreenFrame : public QLabel
{
    Q_OBJECT

public:
    CTransScreenFrame();
public slots:
    void receiveTransptTransimiteMessage(TRXMessage message);
    void getSrcDstPortSlot(WORD SrcPort,WORD DstPort);
    void refreshScreenColor(TRXMessage message);
private:
    WORD wSrcPort;
    WORD wDesPort;
    bool bGetPorts;
    BYTE bLocalScreenShotDataSlice[6][8];
    bool bSendMessageToHMI;
    bool bNeedScreenData;
    QPixmap *pixTmp;

    qint64  lastDateTimeMSecs;

    short buf2[80*80];
    bool  bMousePressEvent;
    WORD  wMouseX;
    WORD  wMouseY;

signals:
    void sendTrdansptTransimiteFile(TRXMessage);

private slots:
    void getScreenUpdates();
    void getScreenData();
    void refreshTimer();
    void sendScreenPoint();
private:
    void mousePressEvent(QMouseEvent *event);
};





class CTransLEDFrame : public QLabel
{
    Q_OBJECT

public:
    CTransLEDFrame();
    void updataLEDstatus(TRXMessage message);
private:
    QPixmap *pixTmp;
    BYTE dataLocal[16];
    QList<QColor> pColorList;
    BYTE  ledHZCount;
    QPainter *pPainter;
    bool  refreshData;
    bool  bMessageReveivedMark;
    int   iMessageReveivedTimeOut;
    bool  bHasCreatThis;
    bool  bRefreshThis;
    bool  bLCDON;

private slots:
    void refreshLEDstatus();

};

class CTransScreenDialog : public QDialog
{
    Q_OBJECT
public slots:
    void receiveTransptTransimiteMessage(TRXMessage message);
public:
    explicit CTransScreenDialog(QWidget *parent = 0);
    ~CTransScreenDialog();
private slots:
    void connectHMI();
    void TimeOut();
signals:
    void Rxd_transptTransimiteMessage(TRXMessage);
    void sendTrdansptTransimiteFile(TRXMessage);
    void getSrcDstPort(WORD,WORD);
    void refreshScreenColorSignal(TRXMessage);
private:
    WORD wSrcPort;
    WORD wDesPort;
    QPushButton *pushButton_connect;
    bool bConnectToHMI;
    bool bSendConnectMessageToHMI;
    int  iSendConnectMessageToHMICount;
    CTransLEDFrame *LEDframe;
    bool bHasCreatThis;

};

#endif






struct filelistinfo{
    QString filename;
    int     start;
    int     end;
};

class KeyviaUpdataAndBackupWidget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaUpdataAndBackupWidget(QWidget *parent = 0);
    ~KeyviaUpdataAndBackupWidget();
    QLabel *pdownloadText;
    QGroupBox *downloadGroupBox;
    QTabWidget *pdownloadTab;
    KeyviaTableWidget *pwaveTable;
    KeyviaTableWidget *pparaTable;
    QPushButton *pBtnDownLoad;
    QPushButton *pBtnRefreshDownLoad;


    QTabWidget *puploadTab;
    QGroupBox *uploadGroupBox;
    QLabel *puploadText;
    KeyviaTableWidget *pMPUTable;
    KeyviaTableWidget *pHMITable;
    KeyviaTableWidget *pUSB2HMITable;
    QPushButton *pBtnUpLoad;
    QPushButton *pBtnRefreshUpLoad;

    KeyviaTableWidget *MPU2usbTable;
    KeyviaTableWidget *usb2MPUTable;
    KeyviaTableWidget *usb2HMITable;
    bool bStartFromMainwindows;

private:

    QProgressBar *m_pChildProcessBar;
    QProgressBar *m_pParentProcessBar;
    int           m_updatatimer;
    QString       localPath;
    QString       backupPath;
    int           progressbarcount;
    int           updatabarccount;
    int           progressbarcurrent;
    int           Compresslength;
    int           UpdataTreelength;

    QTabWidget    *UpdataAndBackup;
    QWidget       *MPUUpdataWidget;
    QWidget       *HMIUpdataWidget;
    QWidget       *BackUpWidget;

    QVBoxLayout   *MPUUpdataLayout;
    QVBoxLayout   *HMIUpdataLayout;
    QVBoxLayout   *BackupLayout;

    QImage        ImageUSBdown;
    QImage        ImageUSBup;
    QPixmap       PixmapImageUSBdown;
    QPixmap       PixmapImageUSBup;
    QPushButton  *pBtnUSBstatus;

    int         ptrLineEditBackUpNameEditor;

#ifdef ENABLESYNCDEVICE
    QWidget       *SyncWidget;
    QVBoxLayout   *SyncLayout;
    QPushButton   *pSyncServerUpdata;
    QPushButton   *pSyncRestore;
    QLineEdit     *pSyncPassWordLineEdit;
    KeyviaRemoteCloneWidget *pRemoteCloneWidget;
#endif





    QLabel       *MPUUpdataName;
    QLabel       *HMIUpdataName;

    KeyviaTableView   *BackUpFileListGroupTableWidget;
    KeyviaCenterModel *BackUpFileListModel;

    KeyviaTableView   *BackUpFileListFromMPUGroupTableWidget;
    KeyviaCenterModel *BackUpFileListFromMPUModel;



    KeyviaTableView   *MPUFileListGroupTableWidget;
    KeyviaCenterModel *MPUFileListModel;

    KeyviaTableView   *HMIFileListGroupTableWidget;
    KeyviaCenterModel *HMIFileListModel;

    QTimer            *m_pBackupProcessBarTimer;
    QProgressBar      *m_pBackupProcessBar;
    QLabel            *ParentProcessBarLabel;

    QTimer            *m_pHMIUpdataProcessBarTimer;
    QProgressBar      *m_pHMIUpdataProcessBar;
    QLabel            *HMIUpdataProcessBarLabel;


    QTimer            *m_pMPUUpdataProcessBarTimer;
    QProgressBar      *m_pMPUUpdataProcessBar;
    QLabel            *MPUUpdataProcessBarLabel;

    QLabel            *BackupNameSelectFromMPU;

    int                ProcessBarCount;

    char DirName[32];
    QString UpdataFileName;
    bool bloadUpdataFolder;
    QPushButton *MPURefreshButton;
    QPushButton *MPURefreshButton2;
    QPushButton *HMIRefreshButton;
    QPushButton *HMIRefreshButton2;
    QPushButton *BackUpRefreshButton;
    QPushButton *pBtnMPUUpdata;
    QPushButton *pBtnHMIUpdata;
    QPushButton *pBtnBackUp;

    bool bSkipMPUListFocus;
    bool bSkipHMIListFocus;
    bool bSkipBackUpListFocus;
    bool bSkipBackUpFromMpuListFocus;

    int  md5fileLength;
    bool bstartGetHmiMD5AndUpdatatree;
    bool bstartGetHmiTarGz;
    bool bHaveGetFileFinish;
    bool bGettingFileList;
    bool blistupdatefromupdata;
    int  isUpdateTimeOutCount;
    int  UpdateRetryCount;
    int  pre;
    QList<filelistinfo> updatafilelist;
    QList<QString>      fileNameList;
    QTimer *setBackUpRefreshButtonTimer;
    bool bFocusInTable;
    int retryCount;
signals:
    void  sendUPDTBCUPMessage(TRXMessage);
    void  startUploadFile(TFileTransmitMessage);
    void  reStartUploadFile(TFileTransmitMessage);
    void  UsbUp();
    void  UsbDown();
    void  setTransmitThreadStatus(bool);
    void  setTransmitThreadStatus(bool,bool);
    void  setUpdataDownloadFilefromUSBStatus(bool);
    void  GettingHmibinFileInfoSignal(int,QString,QString);
    void  getHmiBinfileBodySignal(int,int);
    void  sendGetHmibinFileBodySignaltoMPUSignal(int start,int end,QString currentTarName);
    void  hideButtonSignal();
    void  showButtonSignal();
    void  stopTransimitFileSignal();

private:
    void  creatWidget();
    bool  updataHMIFiles();
    int   FindFile(const QString& filePath);
    int   syncFile(const QString& filePath);
    bool  getIncrementalFileList();
    bool  bHaveDCP3File;
    void  initLoadImage();

    void  initBackupWidget();
    void  initMPUUpdataWidget();
    void  initHMIUpdataWidget();
    int   fileFilter(char *Suffix);
    void  showErr(BYTE OpType);


#ifdef ENABLESYNCDEVICE
private slots:
    void initSyncWidget();
    void startSyncServerSlot();
    void syncPassWordLineEditChanged();
    void iniDataList();
#endif

public:

public slots:
    void receiveKeyEvent(input_event ev);
    void haveGetHmibinFileInfoSlot(int,int);
    void updatefromPCSlot(QString name);
private slots:
    void sendOnykeyBackupMessage();
    void listDirMessage();
    void listBackupDir();
    void listUpdataDir();
    void listUpdataDirFromBackup();
    void listParaDir();
    void listIecDir();

    void listMeasRcdDir();
    void sendSaveWaveLogToUSBMessage();
    void setProgressBar();
    void fileCheckerrorSlot();


    bool creatLocalCheckFile();
    void setUsbUp();
    void setUsbDown();

    void selectMPUUpdataFileType(QString types);
    void selectMPUUpdataFileList(QModelIndex s,QModelIndex s2);
    void selectHMIUpdataFileList(QModelIndex s,QModelIndex s2);
    void selectBackupFileList(QModelIndex s,QModelIndex s2);

    void receiveUPDTBCUPMessage(TRXMessage message);
    void listdirByTimer();
    void loadHmiUpdataFiles();
    void sendUpdataToUSBMessage();
    void ParentProcessBarTimerSlot();
    void HMIUpdataProcessBarTimerSlot();
    void MPUUpdataProcessBarTimerSlot();
    void setHideHmiProcessBar();
    void setHMIProcessBarValue(int value);
    void setHMIProcessBarRange(int range);
    void KeyviaUpdataFileSetValueSlot(int value1,int value2);
    void KeyviaUpdataFileSetRangeSlot(int value1,int value2);

    void sentGettingHmibinFileInfoSignalToMPU();
    void haveGetHmibinFileBody(bool,QString finishedfilename);
    void sendGetHmibinFileBodySignaltoMPUSlot(int start,int end,QString currentTarName);
    void sendGetHmibinFileListSignaltoMPUSlot();
    void UpdateTimeOutCheck();

    bool creatHMIBackupFiles();
    void hideButtonSlot();
    void showButtonSlot();
    bool copyDir(const QString &source, const QString &destination, bool override);
    void HMIUpdateTimeOutCheck();
    void stopProcessBarByStopTransmitFromCfileUpAndDwonThread();
    void setBackUpRefreshButtonEnable();
    bool creatHMILogXlsxFile();
    void currentTabChanger(int index);
    void startRestorSlot();


public slots:

protected:
    bool eventFilter(QObject *obj, QEvent *event);
    virtual void keyReleaseEvent(QKeyEvent *event);


#ifdef Q_OS_WIN
private:
    QWidget       *HMIBackupToPCWidget;
    QPushButton   *pConnectToHMIPushButton;
    QPushButton   *pbackupFromHMItoPCStartPushButton;
    QPushButton   *pbackupFromHMItoPCBrowsePushButton;

    QPushButton   *pScreenShotBrowsePushButton;
    QPushButton   *pScreenShotStartPushButton;
    QPushButton   *pScreenLivePushButton;

    QPushButton   *pHMILogBrowsePushButton;
    QPushButton   *pHMILogStartPushButton;


    QCheckBox     *checkBoxA;
    QCheckBox     *checkBoxB;
    QCheckBox     *checkBoxC;
    QCheckBox     *SyncMIMICcheckBox;
    QCheckBox     *checkBoxFastTransmit;

    WORD          wDesPort;
    WORD          wSrcPort;
    bool          bConnctToHMI;
    bool          bStartTransMessageWithHMI;
    bool          bStartReadBackupHMIFile;
    bool          bStartBackupHMIFile;
    bool          bEnableFastTransmit;
    bool          bWaitforHMIFile;
    bool          bdSkipReadMultiplue;

    QList<BYTE>   bFrameList;
    quint64       lastTimeMSecsGetHeatBeat;
    quint64       lastDateTimeMSecs;
    quint64       startTransDateTimeMSecs;
    quint64       startGetMessageTimeMSecs;
    QLabel        *label_Time;
    QLabel        *label_Backup_Path;
    QLabel        *label_screenShot_Path;
    QLabel        *labelNote;
    QLabel        *ScreenLiveNote;

    QLabel        *label_HMI_Log_Path;

    QLineEdit     *pBackupPathLineEdit;
    QLineEdit     *pScreenShotLineEdit;
    QLineEdit     *pHMILogLineEdit;
    WORD          transimiteFrameType;
    BYTE          fileType;
    int           iTimeoutHMIToPC;
    int           reTransimitCountHMIToPC;

    QByteArray    fileName;
    QByteArray    receiveData;
    QProgressBar *progressBar ;

    WORD          wCurrentFrameidFromHMI;
    WORD          wLastFrameLengthFromHMI;
    WORD          wTotalFrameFromHMI;

    int           iFileLengthFromHMI;
    int           iFileFrameLengthFromHMI;
    WORD          wFileCRCFromHMI;
    QString       pathName;
    QString       backPathName;

private slots:
    void iniBackupToPCWidget();
    void connectHMI();
    void showScreenLive();
    void setScreenLivePushButtonEnabled();
    void getTransimiteMessage(TRXMessage message);
    void timeOutSendHeatBeat();
    void startBackupHMIFile();
    void NextHMItFileMultiple();
    void NextHMItFile();
    void stopBackupHMIFile();
    void timeOutforRefreshFrameListHMIFile();

    void on_pushButton_HMI_Browse_clicked();
    void on_pushButton_HMI_Start_clicked();

    void on_pushButton_ScreenShot_Browse_clicked();
    void on_pushButton_ScreenShot_Start_clicked();

    void on_pushButton_HMILog_Browse_clicked();
    void on_pushButton_HMILog_Start_clicked();

    void PresetBackupHMIFile();
    void WaitforHMIFile();
    void timeOutforHMIFile();
    void checkBoxFilter();
    void checkBoxSeFilter();

    bool extractTarGz(QString fileName, QString dstPath);
    bool copyDirectory(QString srcPath, QString dstPath, bool coverFileIfExist);
signals:
    void RXDTransimiteMessage(TRXMessage);
    void getSrcDstPort(WORD,WORD);
#endif


};

#endif // KeyviaUpdataAndBackupWidget_H
