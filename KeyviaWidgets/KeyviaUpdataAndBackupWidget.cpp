#include "KeyviaUpdataAndBackupWidget.h"



KeyviaUpdataAndBackupWidget::KeyviaUpdataAndBackupWidget(QWidget *parent) :
    QWidget(parent)
{

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    bloadUpdataFolder=false;
    bFocusInTable=false;
    bSkipMPUListFocus=false;
    bSkipHMIListFocus=false;
    bSkipBackUpListFocus=false;
    bSkipBackUpFromMpuListFocus=false;
    bstartGetHmiMD5AndUpdatatree=false;
    bstartGetHmiTarGz=false;
    bHaveGetFileFinish=true;
    bGettingFileList=false;
    blistupdatefromupdata=true;
    isUpdateTimeOutCount=0;
    UpdateRetryCount=0;
    pre=0;
    retryCount=0;
    bStartFromMainwindows=false;
    bOpenUpdatePage=true;
    connect(this,SIGNAL(sendGetHmibinFileBodySignaltoMPUSignal(int,int,QString)),this,SLOT(sendGetHmibinFileBodySignaltoMPUSlot(int,int,QString)));

    setBackUpRefreshButtonTimer=new QTimer(this);
    connect(setBackUpRefreshButtonTimer,SIGNAL(timeout()),this,SLOT(setBackUpRefreshButtonEnable()));
    creatWidget();
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;

#ifdef ENABLESYNCDEVICE
    pRemoteCloneWidget=new KeyviaRemoteCloneWidget(this);
    pRemoteCloneWidget->setFixedSize(390,510);
    pRemoteCloneWidget->move(30,100);
    pRemoteCloneWidget->hide();
#endif

//    bStartRestorDataTask=true;

}
KeyviaUpdataAndBackupWidget::~KeyviaUpdataAndBackupWidget()
{

    bOpenUpdatePage=false;
    emit stopTransimitFileSignal();
    pRemoteCloneWidget->close();
    bStartCloneData=false;
    bStartCloneDataTask=false;
    bStartRestorData=false;
    bStartRestorDataTask=false;
}

void KeyviaUpdataAndBackupWidget::creatWidget()
{

    initLoadImage();

    QDir mmcblk1p6local("/mnt/mmcblk1p6");
    localPath="/usr/local/";
    if(mmcblk1p6local.exists())
    {
        backupPath="/usr/mmcblk1p7/usr/local/";
    }
    else
    {
        backupPath="/usr/mmcblk1p6/usr/local/";
    }

    m_pChildProcessBar = new QProgressBar;
    m_pChildProcessBar->setRange(0,100);
    m_pChildProcessBar->setMinimum(0);
    m_pChildProcessBar->setMaximum(100);
    m_pChildProcessBar->setValue(0);
    m_pChildProcessBar->setVisible(false);
    m_pChildProcessBar->setGeometry(240,300,150,30);

    m_pParentProcessBar = new QProgressBar;
    m_pParentProcessBar->setRange(0,100);
    m_pParentProcessBar->setMinimum(0);
    m_pParentProcessBar->setMaximum(100);
    m_pParentProcessBar->setValue(0);
    m_pParentProcessBar->setVisible(false);
    m_pParentProcessBar->setGeometry(240,260,150,30);

    m_pBackupProcessBar = new QProgressBar;
    m_pBackupProcessBar->hide();
    m_pBackupProcessBarTimer=new QTimer(this);
    connect(m_pBackupProcessBarTimer,SIGNAL(timeout()),this,SLOT(ParentProcessBarTimerSlot()));
    progressbarcount=0;


    HMIUpdataProcessBarLabel=new QLabel();
    HMIUpdataProcessBarLabel->hide();
    m_pHMIUpdataProcessBar = new QProgressBar;
    m_pHMIUpdataProcessBar->hide();
    m_pHMIUpdataProcessBarTimer=new QTimer(this);
    connect(m_pHMIUpdataProcessBarTimer,SIGNAL(timeout()),this,SLOT(HMIUpdataProcessBarTimerSlot()));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaNoteBoxSetRange(int)),this,SLOT(setHMIProcessBarRange(int)));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaNoteBoxSetValue(int)),this,SLOT(setHMIProcessBarValue(int)));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(FinishDownloadfileFromUSB()),this,SLOT(setHideHmiProcessBar()));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(fileCheckerrorSignal()),this,SLOT(fileCheckerrorSlot()));

    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(stopTransimitFileSignalFromCfileUpAndDwonThread()),this,SLOT(stopProcessBarByStopTransmitFromCfileUpAndDwonThread()));

    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaUpdataFileSetValue(int,int)),this,SLOT(KeyviaUpdataFileSetValueSlot(int,int)));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaUpdataFileSetRange(int,int)),this,SLOT(KeyviaUpdataFileSetRangeSlot(int,int)));

    MPUUpdataProcessBarLabel=new QLabel();
    MPUUpdataProcessBarLabel->hide();
    m_pMPUUpdataProcessBar = new QProgressBar;
    m_pMPUUpdataProcessBar->hide();
    m_pMPUUpdataProcessBarTimer=new QTimer(this);
    connect(m_pMPUUpdataProcessBarTimer,SIGNAL(timeout()),this,SLOT(MPUUpdataProcessBarTimerSlot()));

    progressbarcount=0;
    progressbarcurrent=0;
    Compresslength=0;
    UpdataTreelength=0;

    QPalette paWhite;
    paWhite.setColor(QPalette::Background,QColor(0xf0,0xf0,0xf0));

    QPalette paBack;
    paBack.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B));

    QFont ft;
    ft.setPointSize(15);

    QVBoxLayout *mainVLayout = new QVBoxLayout(this);
    setGeometry(0,0,480,570);
    setLayout(mainVLayout);


    UpdataAndBackup = new QTabWidget(this);
#ifdef Q_OS_LINUX
    UpdataAndBackup->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                    QTabBar::tab{height:45}\
                                    QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                    QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                    QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                    ");
#else
    UpdataAndBackup->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                    QTabBar::tab{height:45}\
                                    QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                    QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                    QTabBar QToolButton:focus{background-color:rgb(288,170,85)}\
                                    ");
#endif

    mainVLayout->addWidget(UpdataAndBackup);

    MPUUpdataWidget = new QWidget(this);
    HMIUpdataWidget = new QWidget(this);
    BackUpWidget = new QWidget(this);
    SyncWidget = new QWidget(this);

    UpdataAndBackup->addTab(MPUUpdataWidget,tr("MPU Update"));
    UpdataAndBackup->addTab(HMIUpdataWidget,tr("HMI Update"));
#ifdef Q_OS_LINUX
    UpdataAndBackup->addTab(BackUpWidget,tr("BackUp"));
#else
    UpdataAndBackup->addTab(BackUpWidget,tr("MPU->USB"));
#endif

#ifdef ENABLESYNCDEVICE
    if(bDebugMode)
      UpdataAndBackup->addTab(SyncWidget,tr("Device Sync"));
#endif

    if(!bDebugMode)
       SyncWidget->hide();

#ifdef Q_OS_WIN
    HMIBackupToPCWidget = new QWidget(this);
    UpdataAndBackup->addTab(HMIBackupToPCWidget,tr("HMI->PC"));
#endif

#ifdef Q_OS_LINUX
    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_B_2)+");"
                                   +"color: rgb("+QString::number(TITLE_NAME_COLOR_R_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_G_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_B_2)+");";
        MPUUpdataWidget->setStyleSheet(setStyleSheetstr);
        HMIUpdataWidget->setStyleSheet(setStyleSheetstr);
        BackUpWidget->setStyleSheet(setStyleSheetstr);

#ifdef ENABLESYNCDEVICE
        SyncWidget->setStyleSheet(setStyleSheetstr);
#endif
    }
#else
    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_R_2)+");"
                                   +"color: rgb("+QString::number(TITLE_NAME_COLOR_B_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_G_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_R_2)+");";
        MPUUpdataWidget->setStyleSheet(setStyleSheetstr);
        HMIUpdataWidget->setStyleSheet(setStyleSheetstr);
        BackUpWidget->setStyleSheet(setStyleSheetstr);

        HMIBackupToPCWidget->setStyleSheet(setStyleSheetstr);

#ifdef ENABLESYNCDEVICE
        SyncWidget->setStyleSheet(setStyleSheetstr);
#endif

    }
#endif


    MPUUpdataLayout = new QVBoxLayout();
    MPUUpdataWidget->setLayout(MPUUpdataLayout);
    HMIUpdataLayout = new QVBoxLayout();
    HMIUpdataWidget->setLayout(HMIUpdataLayout);
    BackupLayout = new QVBoxLayout();
    BackUpWidget->setLayout(BackupLayout);

#ifdef ENABLESYNCDEVICE
    SyncLayout = new QVBoxLayout();
    SyncWidget->setLayout(SyncLayout);
#endif

    HMIUpdataLayout->installEventFilter(this);
    MPUUpdataWidget->installEventFilter(this);
    MPUUpdataWidget->setObjectName("MPUUpdata");

    MPUUpdataWidget->setPalette(paWhite);
    MPUUpdataWidget->setAutoFillBackground(true);
    HMIUpdataWidget->setPalette(paWhite);
    HMIUpdataWidget->setAutoFillBackground(true);
    BackUpWidget->setPalette(paWhite);
    BackUpWidget->setAutoFillBackground(true);

#ifdef ENABLESYNCDEVICE
    SyncWidget ->setPalette(paWhite);
    SyncWidget->setAutoFillBackground(true);
#endif

    pBtnUSBstatus  = new QPushButton(this);
    pBtnUSBstatus->setStyleSheet("border:2px groove gray;border-radius:10px;padding:2px 4px;");
    pBtnUSBstatus->setFixedSize(QSize(40,40));
    pBtnUSBstatus->setIcon(PixmapImageUSBdown);
    pBtnUSBstatus->setIconSize(QSize(40,40));
    pBtnUSBstatus->setGeometry(415,60,40,40);
    pBtnUSBstatus->setFocusPolicy(Qt::NoFocus);


    pBtnUSBstatus->hide();

    initMPUUpdataWidget();
    initHMIUpdataWidget();
    initBackupWidget();
#ifdef Q_OS_WIN
    iniBackupToPCWidget();
#endif

#ifdef ENABLESYNCDEVICE
    initSyncWidget();
#endif

    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread,SIGNAL(Rxd_getUpdataAndBackupMessage(TRXMessage)),this, SLOT(receiveUPDTBCUPMessage(TRXMessage)));

    connect(this,SIGNAL(sendUPDTBCUPMessage(TRXMessage)),
                ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));

    connect(UpdataAndBackup,SIGNAL(currentChanged(int)),this,SLOT(currentTabChanger(int)));


    if(!bStartFromMainwindows)
    {
        QTimer::singleShot(10,this,SLOT(listUpdataDir()));
        QTimer::singleShot(1000,this,SLOT(listParaDir()));

    }

    QTimer *RefreshFileName =new QTimer(this);
    connect(RefreshFileName,SIGNAL(timeout()),this,SLOT(listdirByTimer()));

    QTimer *RefreshCheck =new QTimer(this);
    connect(RefreshCheck,SIGNAL(timeout()),this,SLOT(UpdateTimeOutCheck()));
    connect(RefreshCheck,SIGNAL(timeout()),this,SLOT(HMIUpdateTimeOutCheck()));
    RefreshCheck->start(1000);
}
void KeyviaUpdataAndBackupWidget::currentTabChanger(int index)
{
   if(!bDebugMode)
    return;

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(index!=3)
       pRemoteCloneWidget->hide();
//    else
//       pRemoteCloneWidget->show();

}



void KeyviaUpdataAndBackupWidget::listdirByTimer()
{
    char DirNameTemp[32]="update";
    memset(DirName,0,32);
    memcpy(DirName,DirNameTemp,32);
    listDirMessage();
}
#ifdef Q_OS_WIN
void KeyviaUpdataAndBackupWidget::iniBackupToPCWidget()
{

    fileType=2;
    bWaitforHMIFile=false;
    bStartBackupHMIFile=false;
    bStartReadBackupHMIFile=false;
    reTransimitCountHMIToPC=0;
    iTimeoutHMIToPC=0;
    bEnableFastTransmit=false;
    bdSkipReadMultiplue=true;
    bConnctToHMI=false;
    bStartTransMessageWithHMI=false;


    QVBoxLayout *LiveToHMIVLayout = new QVBoxLayout();
    HMIBackupToPCWidget->setLayout(LiveToHMIVLayout);

    QGroupBox *pBackupToPCGBox = new QGroupBox(HMIBackupToPCWidget);
    LiveToHMIVLayout->addWidget(pBackupToPCGBox);

    pBackupToPCGBox->setTitle(tr("HMI->PC"));
    pBackupToPCGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                  ");
    QVBoxLayout *BackupToPCGBoxVLayout = new QVBoxLayout();
    BackupToPCGBoxVLayout->setContentsMargins(0,0,0,0);

    pBackupToPCGBox->setLayout(BackupToPCGBoxVLayout);

    QHBoxLayout *connectToHMIHLayout = new QHBoxLayout();

    pConnectToHMIPushButton=new QPushButton(HMIBackupToPCWidget);
    pConnectToHMIPushButton->setText(tr("Link To HMI"));
    pConnectToHMIPushButton->setFixedWidth(120);
    pConnectToHMIPushButton->setProperty("connect",false);

    label_Time =new QLabel(HMIBackupToPCWidget);
    label_Time->setFixedWidth(280);
    label_Time->setAlignment(Qt::AlignCenter);
    label_Time->setText("HMI "+tr("Disconnect"));


    connectToHMIHLayout->addStretch();
    connectToHMIHLayout->addWidget(pConnectToHMIPushButton);
    connectToHMIHLayout->addStretch();


    QHBoxLayout *labelHLayout = new QHBoxLayout();
    labelHLayout->addStretch();
    labelHLayout->addWidget(label_Time);
    labelHLayout->addStretch();



    QHBoxLayout *backupFromHMItoPCHLayout = new QHBoxLayout();
    label_Backup_Path =new QLabel(HMIBackupToPCWidget);
    label_Backup_Path->setText(tr("Backup Path:"));
    label_Backup_Path->setFixedWidth(80);

    pBackupPathLineEdit =new QLineEdit(HMIBackupToPCWidget);


    pbackupFromHMItoPCBrowsePushButton=new QPushButton(HMIBackupToPCWidget);
    pbackupFromHMItoPCBrowsePushButton->setText(tr("Browse"));
    pbackupFromHMItoPCBrowsePushButton->setFixedWidth(60);

    pbackupFromHMItoPCStartPushButton=new QPushButton(HMIBackupToPCWidget);
    pbackupFromHMItoPCStartPushButton->setText(tr("Start"));
    pbackupFromHMItoPCStartPushButton->setFixedWidth(60);

    backupFromHMItoPCHLayout->addSpacing(20);
    backupFromHMItoPCHLayout->addWidget(label_Backup_Path);
    backupFromHMItoPCHLayout->addWidget(pBackupPathLineEdit);
    backupFromHMItoPCHLayout->addWidget(pbackupFromHMItoPCBrowsePushButton);
    backupFromHMItoPCHLayout->addWidget(pbackupFromHMItoPCStartPushButton);
    backupFromHMItoPCHLayout->addSpacing(10);


    QHBoxLayout *screenShotHLayout = new QHBoxLayout();
    label_screenShot_Path =new QLabel(HMIBackupToPCWidget);
    label_screenShot_Path->setText(tr("Screen Shot:"));
    label_screenShot_Path->setFixedWidth(80);

    pScreenShotLineEdit =new QLineEdit(HMIBackupToPCWidget);

    pScreenShotBrowsePushButton=new QPushButton(HMIBackupToPCWidget);
    pScreenShotBrowsePushButton->setText(tr("Browse"));
    pScreenShotBrowsePushButton->setFixedWidth(60);

    pScreenShotStartPushButton=new QPushButton(HMIBackupToPCWidget);
    pScreenShotStartPushButton->setText(tr("Start"));
    pScreenShotStartPushButton->setFixedWidth(60);

    screenShotHLayout->addSpacing(20);
    screenShotHLayout->addWidget(label_screenShot_Path);
    screenShotHLayout->addWidget(pScreenShotLineEdit);
    screenShotHLayout->addWidget(pScreenShotBrowsePushButton);
    screenShotHLayout->addWidget(pScreenShotStartPushButton);
    screenShotHLayout->addSpacing(10);




    QHBoxLayout *hmiLogHLayout = new QHBoxLayout();
    label_HMI_Log_Path =new QLabel(HMIBackupToPCWidget);
    label_HMI_Log_Path->setText(tr("HMI Log:"));
    label_HMI_Log_Path->setFixedWidth(80);

    pHMILogLineEdit =new QLineEdit(HMIBackupToPCWidget);

    pHMILogBrowsePushButton=new QPushButton(HMIBackupToPCWidget);
    pHMILogBrowsePushButton->setText(tr("Browse"));
    pHMILogBrowsePushButton->setFixedWidth(60);

    pHMILogStartPushButton=new QPushButton(HMIBackupToPCWidget);
    pHMILogStartPushButton->setText(tr("Start"));
    pHMILogStartPushButton->setFixedWidth(60);

    hmiLogHLayout->addSpacing(20);
    hmiLogHLayout->addWidget(label_HMI_Log_Path);
    hmiLogHLayout->addWidget(pHMILogLineEdit);
    hmiLogHLayout->addWidget(pHMILogBrowsePushButton);
    hmiLogHLayout->addWidget(pHMILogStartPushButton);
    hmiLogHLayout->addSpacing(10);


    QHBoxLayout *checkBoxAHLayout = new QHBoxLayout();
    QHBoxLayout *checkBoxBHLayout = new QHBoxLayout();
    QHBoxLayout *checkBoxCHLayout = new QHBoxLayout();
    QHBoxLayout *SyncMIMICcheckBoxHLayout = new QHBoxLayout();


    checkBoxA=new QCheckBox(HMIBackupToPCWidget);
    checkBoxB=new QCheckBox(HMIBackupToPCWidget);
    checkBoxC=new QCheckBox(HMIBackupToPCWidget);
    SyncMIMICcheckBox=new QCheckBox(HMIBackupToPCWidget);

    checkBoxA->setChecked(true);

    checkBoxA->setText(tr("Backup HMI Para"));
    checkBoxB->setText(tr("Backup HMI MIMIC"));
    checkBoxC->setText(tr("Backup HMI Main APP"));
    SyncMIMICcheckBox->setText(tr("Sync MIMIC"));

    checkBoxAHLayout->addSpacing(20);
    checkBoxAHLayout->addWidget(checkBoxA);
    checkBoxAHLayout->addStretch();

    checkBoxBHLayout->addSpacing(20);
    checkBoxBHLayout->addWidget(checkBoxB);
    checkBoxBHLayout->addStretch();

    checkBoxCHLayout->addSpacing(20);
    checkBoxCHLayout->addWidget(checkBoxC);
    checkBoxCHLayout->addStretch();

    SyncMIMICcheckBoxHLayout->addSpacing(20);
    SyncMIMICcheckBoxHLayout->addWidget(SyncMIMICcheckBox);
    SyncMIMICcheckBoxHLayout->addStretch();


    QHBoxLayout *enableFastTransmitHLayout = new QHBoxLayout();

    checkBoxFastTransmit=new QCheckBox(HMIBackupToPCWidget);
    checkBoxFastTransmit->setText(tr("Enable Fast Transmit"));
    checkBoxFastTransmit->setChecked(true);
    enableFastTransmitHLayout->addSpacing(20);
    enableFastTransmitHLayout->addWidget(checkBoxFastTransmit);
    enableFastTransmitHLayout->addStretch();


    BackupToPCGBoxVLayout->addLayout(connectToHMIHLayout);
    BackupToPCGBoxVLayout->addLayout(labelHLayout);
    BackupToPCGBoxVLayout->addSpacing(10);

    BackupToPCGBoxVLayout->addLayout(backupFromHMItoPCHLayout);
    BackupToPCGBoxVLayout->addLayout(checkBoxAHLayout);
    BackupToPCGBoxVLayout->addLayout(checkBoxBHLayout);
    BackupToPCGBoxVLayout->addLayout(checkBoxCHLayout);
    BackupToPCGBoxVLayout->addLayout(SyncMIMICcheckBoxHLayout);
    BackupToPCGBoxVLayout->addLayout(enableFastTransmitHLayout);

    BackupToPCGBoxVLayout->addSpacing(10);
    BackupToPCGBoxVLayout->addLayout(screenShotHLayout);

    BackupToPCGBoxVLayout->addSpacing(10);
    BackupToPCGBoxVLayout->addLayout(hmiLogHLayout);

    ScreenLiveNote =new QLabel(HMIBackupToPCWidget);
    ScreenLiveNote->setFixedWidth(260);
    ScreenLiveNote->setWordWrap(true);
    ScreenLiveNote->setText(tr("Remote Screen:"));

    pScreenLivePushButton=new QPushButton(HMIBackupToPCWidget);
    pScreenLivePushButton->setText(tr("Show"));
    pScreenLivePushButton->setFixedWidth(60);

    QHBoxLayout *ScreenLiveHLayout = new QHBoxLayout();
    ScreenLiveHLayout->addSpacing(20);
    ScreenLiveHLayout->addWidget(ScreenLiveNote);
    ScreenLiveHLayout->addWidget(pScreenLivePushButton);
    ScreenLiveHLayout->addStretch();



    labelNote =new QLabel(HMIBackupToPCWidget);
    labelNote->setFixedWidth(400);
    labelNote->setWordWrap(true);
    QHBoxLayout *labelNoteHLayout = new QHBoxLayout();
    labelNoteHLayout->addSpacing(20);
    labelNoteHLayout->addWidget(labelNote);
    labelNoteHLayout->addStretch();

    progressBar=new QProgressBar(HMIBackupToPCWidget);
    progressBar->setHidden(true);
    progressBar->setValue(0);
    progressBar->setFixedWidth(400);
    QHBoxLayout *progressBarHLayout = new QHBoxLayout();
    progressBarHLayout->addSpacing(20);
    progressBarHLayout->addWidget(progressBar);
    progressBarHLayout->addStretch();

    BackupToPCGBoxVLayout->addSpacing(10);
    BackupToPCGBoxVLayout->addLayout(ScreenLiveHLayout);
    BackupToPCGBoxVLayout->addStretch();
    BackupToPCGBoxVLayout->addLayout(progressBarHLayout);
    BackupToPCGBoxVLayout->addLayout(labelNoteHLayout);

    pbackupFromHMItoPCStartPushButton->setEnabled(false);
    pScreenShotStartPushButton->setEnabled(false);
    pScreenLivePushButton->setEnabled(false);
    pHMILogStartPushButton->setEnabled(false);


#ifdef Q_OS_LINUX

    if(iColorStyle=2)
    {
    pConnectToHMIPushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                           QPushButton:disabled{color:rgb(128,128,128);}\
                                           QPushButton:focus{background-color:rgb(85,170,255);}");
    pbackupFromHMItoPCBrowsePushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                                      QPushButton:disabled{color:rgb(128,128,128);}\
                                                      QPushButton:focus{background-color:rgb(85,170,255);}");
    pbackupFromHMItoPCStartPushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
    pScreenShotStartPushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
    pScreenShotBrowsePushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                               QPushButton:disabled{color:rgb(128,128,128);}\
                                               QPushButton:focus{background-color:rgb(85,170,255);}");
    pScreenLivePushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
    pHMILogBrowsePushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
    pHMILogStartPushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
    }
#else
    if(iColorStyle==2)
    {
    pConnectToHMIPushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(255,170,85);}");
    pbackupFromHMItoPCBrowsePushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(255,170,85);}");
    pbackupFromHMItoPCStartPushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                                     QPushButton:focus{background-color:rgb(255,170,85);}");
    pScreenShotStartPushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                              QPushButton:disabled{color:rgb(128,128,128);}\
                                              QPushButton:focus{background-color:rgb(255,170,85);}");
    pScreenShotBrowsePushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                               QPushButton:disabled{color:rgb(128,128,128);}\
                                               QPushButton:focus{background-color:rgb(255,170,85);}");
    pScreenLivePushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                         QPushButton:disabled{color:rgb(128,128,128);}\
                                         QPushButton:focus{background-color:rgb(255,170,85);}");

    pHMILogBrowsePushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                           QPushButton:disabled{color:rgb(128,128,128);}\
                                           QPushButton:focus{background-color:rgb(255,170,85);}");
    pHMILogStartPushButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                          QPushButton:disabled{color:rgb(128,128,128);}\
                                          QPushButton:focus{background-color:rgb(255,170,85);}");
    }
#endif

    connect(pbackupFromHMItoPCBrowsePushButton,SIGNAL(clicked(bool)),this,SLOT(on_pushButton_HMI_Browse_clicked()));
    connect(pbackupFromHMItoPCStartPushButton,SIGNAL(clicked(bool)),this,SLOT(on_pushButton_HMI_Start_clicked()));

    connect(pScreenShotBrowsePushButton,SIGNAL(clicked(bool)),this,SLOT(on_pushButton_ScreenShot_Browse_clicked()));
    connect(pScreenShotStartPushButton,SIGNAL(clicked(bool)),this,SLOT(on_pushButton_ScreenShot_Start_clicked()));

    connect(pHMILogBrowsePushButton,SIGNAL(clicked(bool)),this,SLOT(on_pushButton_HMILog_Browse_clicked()));
    connect(pHMILogStartPushButton,SIGNAL(clicked(bool)),this,SLOT(on_pushButton_HMILog_Start_clicked()));

    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_transptTransimiteMessage(TRXMessage)), this, SLOT(getTransimiteMessage(TRXMessage)));
    connect(pConnectToHMIPushButton,SIGNAL(clicked(bool)),this,SLOT(connectHMI()));
    connect(pScreenLivePushButton,SIGNAL(clicked(bool)),this,SLOT(showScreenLive()));


    connect(SyncMIMICcheckBox,SIGNAL(clicked(bool)),this,SLOT(checkBoxFilter()));
    connect(checkBoxA,SIGNAL(clicked(bool)),this,SLOT(checkBoxSeFilter()));
    connect(checkBoxB,SIGNAL(clicked(bool)),this,SLOT(checkBoxSeFilter()));
    connect(checkBoxC,SIGNAL(clicked(bool)),this,SLOT(checkBoxSeFilter()));

    QTimer *timeoutTaskTimer=new QTimer(HMIBackupToPCWidget);
    connect(timeoutTaskTimer,SIGNAL(timeout()),this,SLOT(timeOutSendHeatBeat()));
    connect(timeoutTaskTimer, SIGNAL(timeout()), this, SLOT(WaitforHMIFile()));
    connect(timeoutTaskTimer, SIGNAL(timeout()), this, SLOT(timeOutforHMIFile()));
    connect(timeoutTaskTimer, SIGNAL(timeout()), this, SLOT(timeOutforRefreshFrameListHMIFile()));

    timeoutTaskTimer->start(1000);

    lastTimeMSecsGetHeatBeat=QDateTime::currentDateTime().toMSecsSinceEpoch();

}
void KeyviaUpdataAndBackupWidget::checkBoxFilter()
{


    if(SyncMIMICcheckBox->isChecked())
    {
        checkBoxA->setChecked(false);
        checkBoxB->setChecked(false);
        checkBoxC->setChecked(false);

        backPathName=pBackupPathLineEdit->text();
        pBackupPathLineEdit->setText(QDir::currentPath()+"/updata.tar.gz");
        pbackupFromHMItoPCBrowsePushButton->setEnabled(false);

        if(bConnctToHMI)
         pbackupFromHMItoPCStartPushButton->setEnabled(true);
    }

}

void KeyviaUpdataAndBackupWidget::checkBoxSeFilter()
{
    if((checkBoxA->isChecked())||(checkBoxB->isChecked())||(checkBoxC->isChecked()))
    {

        if(SyncMIMICcheckBox->isChecked())
        {
            SyncMIMICcheckBox->setChecked(false);
            pBackupPathLineEdit->setText(backPathName);
        }

       pbackupFromHMItoPCBrowsePushButton->setEnabled(true);

       if((pBackupPathLineEdit->text()!="")&&(bConnctToHMI))
           pbackupFromHMItoPCStartPushButton->setEnabled(true);
       else
           pbackupFromHMItoPCStartPushButton->setEnabled(false);
    }
}

void KeyviaUpdataAndBackupWidget::on_pushButton_HMI_Start_clicked()
{
    fileName= "updata.tar.gz";

    labelNote->setText(tr("Start Backup HMI")+"...");


    checkBoxA->setEnabled(false);
    checkBoxB->setEnabled(false);
    checkBoxC->setEnabled(false);
    SyncMIMICcheckBox->setEnabled(false);

    pBackupPathLineEdit->setEnabled(true);

    PresetBackupHMIFile();
}

/************************************************************************/
/*添加日期 2023 07 07  DU ***********************************/
/*单帧超时 HMI-->PC    *************************************/
/************************************************************************/
void KeyviaUpdataAndBackupWidget::timeOutforHMIFile()
{

    if(!bConnctToHMI)
        return;

    if(!bStartBackupHMIFile)//没有透明传输时，函数无效
        return;

    if(bEnableFastTransmit)//滑窗传输时，函数无效
        return;

    if(iTimeoutHMIToPC>10)//超时次数超过10次，即30秒无数据接收，报失败
    {
        labelNote->setText(tr("Time Out"));
        progressBar->setHidden(true);
        progressBar->setValue(0);
        bStartTransMessageWithHMI=false;
        return;

        if(pBackupPathLineEdit->text()!="")
            pbackupFromHMItoPCStartPushButton->setEnabled(false);

        if(pScreenShotLineEdit->text()!="")
            pScreenShotStartPushButton->setEnabled(false);

        if(pHMILogLineEdit->text()!="")
            pHMILogStartPushButton->setEnabled(false);


        pScreenLivePushButton->setEnabled(false);

    }

    if (reTransimitCountHMIToPC > 2)//无数据时间超过3秒，进入超时重传
    {
        iTimeoutHMIToPC++;

        reTransimitCountHMIToPC = 0;

        if (transimiteFrameType == STARTFRAMEHMITOPC)
        {
            startBackupHMIFile();
        }
        else if (transimiteFrameType == STOPFRAMEHMITOPC)
        {

            stopBackupHMIFile();
        }
        else if (transimiteFrameType == PRESETFRAMEHMITOPC)
        {
            PresetBackupHMIFile();
        }
        else if (transimiteFrameType == NORMALFRAMEHMITOPC)
        {
            NextHMItFile();
        }
    }
    else
    {
        reTransimitCountHMIToPC++;
    }
}

void KeyviaUpdataAndBackupWidget::on_pushButton_HMI_Browse_clicked()
{
    QFileDialog *FileDialog = new QFileDialog(this);
    QString defaultPath = QDir::currentPath();
    FileDialog->setWindowTitle(tr("Browse backup folder"));
    FileDialog->setDirectory(defaultPath);
    FileDialog->setFilter(QDir::NoDotAndDotDot);
    FileDialog->setAcceptMode(QFileDialog::AcceptSave);

    FileDialog->setVisible(true);
    QStringList filters;
    filters << "HMI Files (*.tar.gz)";
    FileDialog->setNameFilters(filters);
    if(FileDialog->exec()==QDialog::Accepted)
    {
        if(FileDialog->selectedFiles().size() == 0)
            return;
        QString name= FileDialog->selectedFiles().first();
        if (!name.endsWith(".tar.gz",Qt::CaseInsensitive))
            name.append(".tar.gz");
        pBackupPathLineEdit->setText(name);
        if(bConnctToHMI)
           pbackupFromHMItoPCStartPushButton->setEnabled(true);
    }
    delete FileDialog;
}

void KeyviaUpdataAndBackupWidget::on_pushButton_HMILog_Browse_clicked()
{
    QFileDialog *FileDialog = new QFileDialog(this);
    QString defaultPath = QDir::currentPath();
    FileDialog->setWindowTitle(tr("Browse HMI Log folder"));
    FileDialog->setDirectory(defaultPath);
    FileDialog->setFilter(QDir::NoDotAndDotDot);
    FileDialog->setAcceptMode(QFileDialog::AcceptSave);

    FileDialog->setVisible(true);
    QStringList filters;
    filters << "HMI Log Files (*.tar.gz)";
    FileDialog->setNameFilters(filters);
    if(FileDialog->exec()==QDialog::Accepted)
    {
        if(FileDialog->selectedFiles().size() == 0)
            return;
        QString name= FileDialog->selectedFiles().first();
        if (!name.endsWith(".tar.gz",Qt::CaseInsensitive))
            name.append(".tar.gz");

        pHMILogLineEdit->setText(name);

        if(bConnctToHMI)
           pHMILogStartPushButton->setEnabled(true);
    }
    delete FileDialog;
}

void KeyviaUpdataAndBackupWidget::on_pushButton_ScreenShot_Browse_clicked()
{
    QFileDialog *FileDialog = new QFileDialog(this);
    QString defaultPath = QDir::currentPath();
    FileDialog->setWindowTitle(tr("Browse ScreenShot folder"));
    FileDialog->setDirectory(defaultPath);
    FileDialog->setFilter(QDir::NoDotAndDotDot);
    FileDialog->setAcceptMode(QFileDialog::AcceptSave);

    FileDialog->setVisible(true);
    QStringList filters;
    filters << "ScreenShot Files (*.png)";
    FileDialog->setNameFilters(filters);
    if(FileDialog->exec()==QDialog::Accepted)
    {
        if(FileDialog->selectedFiles().size() == 0)
            return;
        QString name= FileDialog->selectedFiles().first();
        if (!name.endsWith(".png",Qt::CaseInsensitive))
            name.append(".png");

        pScreenShotLineEdit->setText(name);

        if(bConnctToHMI)
           pScreenShotStartPushButton->setEnabled(true);
    }
    delete FileDialog;
}

void KeyviaUpdataAndBackupWidget::on_pushButton_ScreenShot_Start_clicked()
{


    labelNote->setText(tr("Start Screen Shot")+"...");

    pbackupFromHMItoPCStartPushButton->setEnabled(false);
    pScreenShotStartPushButton->setEnabled(false);
    pHMILogStartPushButton->setEnabled(false);

    transimiteFrameType = STARTFRAMEHMITOPC;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;
    message.data.resize(12);

    message.data[0] = 0;
    message.data[1] = 02;
    //目的端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //源端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 0x2a;
    message.data[7] = 0;

    message.data[8] = fileType;
    message.data[9] = OPT_FILE_HMI_SCREEN_SHOT;

    message.data[10] = LOBYTE(PRE_TRANSTPFILEFRAME_MAXLENGTH);
    message.data[11] = HIBYTE(PRE_TRANSTPFILEFRAME_MAXLENGTH);

    pScreenShotLineEdit->setEnabled(false);

    emit sendUPDTBCUPMessage(message);
}

void KeyviaUpdataAndBackupWidget::on_pushButton_HMILog_Start_clicked()
{

    labelNote->setText(tr("Start Export HMI Log")+"...");

    pbackupFromHMItoPCStartPushButton->setEnabled(false);
    pScreenShotStartPushButton->setEnabled(false);
    pHMILogStartPushButton->setEnabled(false);

    transimiteFrameType = STARTFRAMEHMITOPC;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;
    message.data.resize(12);

    message.data[0] = 0;
    message.data[1] = 02;
    //目的端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //源端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 0x2a;
    message.data[7] = 0;

    message.data[8] = fileType;
    message.data[9] = OPT_FILE_HMI_LOG;

    message.data[10] = LOBYTE(PRE_TRANSTPFILEFRAME_MAXLENGTH);
    message.data[11] = HIBYTE(PRE_TRANSTPFILEFRAME_MAXLENGTH);


    pHMILogLineEdit->setEnabled(false);

    pScreenShotBrowsePushButton->setEnabled(false);
    pbackupFromHMItoPCBrowsePushButton->setEnabled(false);
    pHMILogBrowsePushButton->setEnabled(false);

    emit sendUPDTBCUPMessage(message);
}


void KeyviaUpdataAndBackupWidget::timeOutSendHeatBeat()
{

    if(!bConnctToHMI)
        return;

    if(bStartTransMessageWithHMI)
    {
        label_Time->setText(tr("Transfer Data"));
        return;
    }

    if((QDateTime::currentDateTime().toMSecsSinceEpoch()-lastTimeMSecsGetHeatBeat)>15000)
    {
        label_Time->setText("HMI "+tr("Disconnect"));
        pConnectToHMIPushButton->setText(tr("Link To HMI"));
        pConnectToHMIPushButton->setProperty("connect",false);
        progressBar->setHidden(true);
        progressBar->setValue(0);

        pbackupFromHMItoPCStartPushButton->setEnabled(false);
        pScreenShotStartPushButton->setEnabled(false);
        pScreenLivePushButton->setEnabled(false);
        pHMILogStartPushButton->setEnabled(false);

        checkBoxA->setEnabled(true);
        checkBoxB->setEnabled(true);
        checkBoxC->setEnabled(true);
        SyncMIMICcheckBox->setEnabled(true);

        pBackupPathLineEdit->setEnabled(true);
        pScreenShotLineEdit->setEnabled(true);
        pHMILogLineEdit->setEnabled(true);

        pScreenShotBrowsePushButton->setEnabled(true);
        pbackupFromHMItoPCBrowsePushButton->setEnabled(true);
        pHMILogBrowsePushButton->setEnabled(true);


    }

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;

    message.data.resize(10);
    message.data[0] = 0;
    message.data[1] = 02;
    //源端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //目的端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 2;
    message.data[7] = 2;

    message.data[8] = 2;
    message.data[9] = OPT_HEATBEAT_HMITOPC;

    emit sendUPDTBCUPMessage(message);
}
/************************************************************************/
/*添加日期 2023 07 07  DU ***********************************/
/*开始透明传输 HMI-->PC    *************************************/
/************************************************************************/
void KeyviaUpdataAndBackupWidget::startBackupHMIFile()
{

    transimiteFrameType = STARTFRAMEHMITOPC;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;
    message.data.resize(50);

    message.data[0] = 0;
    message.data[1] = 02;
    //目的端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //源端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 0x2a;
    message.data[7] = 0;

    message.data[8] = fileType;
    message.data[9] = OPT_FILE_READ_START;

    char name[32];
    memset(name, 0, 32);
    memcpy(name, fileName.data(), fileName.size());
    memcpy(message.data.data() + 10, name, 32);

    message.data[42] = 0;
    message.data[43] = 0;
    message.data[44] = 0;
    message.data[45] = 0;
    message.data[46] = LOBYTE(PRE_TRANSTPFILEFRAME_MAXLENGTH);
    message.data[47] = HIBYTE(PRE_TRANSTPFILEFRAME_MAXLENGTH);
    message.data[48] = 0;
    message.data[49] = 0;

    emit sendUPDTBCUPMessage(message);


    bStartReadBackupHMIFile=true;
}
/************************************************************************/
/*添加日期 2023 07 07  DU ***********************************/
/*获取下一组数据  HMI-->PC  *************************************/
/************************************************************************/
void KeyviaUpdataAndBackupWidget::NextHMItFileMultiple()
{

    /*bFrameList记载每一段的状态，其中
     * 第一位:hasTransimit
     * 第二位:hasRecived
     * 剩余部分:超时计数
     * 初始变量为0
     *
     * 变量获取方法
     * bool hasTransimit=((int)(((bFrameList.at(i))&0x1))&&0x1);
     * bool hasRecived=  ((int)(((bFrameList.at(i))&0x2)>>1)&&0x1);
     * int  timoutcount= (int) (((bFrameList.at(i))&0xFC)>>2);
     */

    transimiteFrameType = NORMALFRAMEHMITOPC;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;

    message.data.resize(11);
    message.data[0] = 0;
    message.data[1] = 02;
    //源端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //目的端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 0;
    message.data[7] = 0;

    message.data[8] = fileType;
    message.data[9] = OPT_FILE_READ_TRANSPORT_MULTIPLE_FRAME;


    BYTE n=0;
    QByteArray data;
    data.resize(2);

    //添加待获取的段号
    for(int i=0;i<bFrameList.length();i++)
    {
        if(n>=PRE_TRANSTPFILEFRAME_MULTI_LENGTH)
          break;

        bool hasRecived=  ((int)(((bFrameList.at(i))&0x2)>>1)&&0x1);

        if(!hasRecived)
        {
           data[0]=LOBYTE(i);
           data[1]=HIBYTE(i);
           message.data.append(data);
           n++;
        }
    }



    message.data[6] = 2*n+3;
    message.data[7] = 0;

    //段数
    message.data[10] = n;

    emit sendUPDTBCUPMessage(message);
}

/************************************************************************/
/*添加日期 2023 07 07  DU ***********************************/
/*获取下一帧数据  HMI-->PC  *************************************/
/************************************************************************/
void KeyviaUpdataAndBackupWidget::NextHMItFile()
{

    transimiteFrameType = NORMALFRAMEHMITOPC;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;

    message.data[0] = 0;
    message.data[1] = 02;
    //源端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //目的端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 4;
    message.data[7] = 0;

    message.data[8] = fileType;
    message.data[9] = OPT_FILE_READ_TRANSPORT;

    message.data[10] = LOBYTE(wCurrentFrameidFromHMI);
    message.data[11] = HIBYTE(wCurrentFrameidFromHMI);

    emit sendUPDTBCUPMessage(message);
}
/************************************************************************/
/*添加日期 2023 07 07  DU ***********************************/
/*停止透明传输 HMI-->PC    *************************************/
/************************************************************************/
void KeyviaUpdataAndBackupWidget::stopBackupHMIFile()
{
    transimiteFrameType = STOPFRAMEHMITOPC;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;
    message.data.resize(50);

    message.data[0] = 0;
    message.data[1] = 02;
    //目的端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //源端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 0x2a;
    message.data[7] = 0;

    message.data[8] = fileType;
    message.data[9] = OPT_FILE_READ_END;

    char name[32];
    memset(name, 0, 32);
    memcpy(name, fileName.data(), fileName.size());
    memcpy(message.data.data() + 10, name, 32);

    message.data[42] = 0;
    message.data[43] = 0;
    message.data[44] = 0;
    message.data[45] = 0;
    message.data[46] = LOBYTE(PRE_TRANSTPFILEFRAME_MAXLENGTH);
    message.data[47] = HIBYTE(PRE_TRANSTPFILEFRAME_MAXLENGTH);
    message.data[48] = 0;
    message.data[49] = 0;

    emit sendUPDTBCUPMessage(message);

}
/************************************************************************/
/*添加日期 2023 07 07  DU ***********************************/
/*准备备份文件 HMI-->PC    *************************************/
/************************************************************************/
void KeyviaUpdataAndBackupWidget::PresetBackupHMIFile()
{
    transimiteFrameType = PRESETFRAMEHMITOPC;

    pbackupFromHMItoPCStartPushButton->setEnabled(false);
    pScreenShotStartPushButton->setEnabled(false);
    pHMILogStartPushButton->setEnabled(false);

    bStartBackupHMIFile=true;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;
    message.data.resize(42);


    bool backupPara=checkBoxA->isChecked();
    bool backupMimc=checkBoxB->isChecked();
    bool backupMainAPP=checkBoxC->isChecked();


    if(SyncMIMICcheckBox->isChecked())
    {
        backupPara=false;
        backupMimc=true;
        backupMainAPP=false;
        SyncMIMICcheckBox->setEnabled(false);
    }

    message.data[0] = 0;
    message.data[1] = 02;
    //目的端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //源端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 0x22;
    message.data[7] = 0;

    message.data[8] = 0;
    message.data[9] = OPT_FILE_PREPARE;
    message.data[10] = BYTE(backupPara);//是否备份参数
    message.data[11] = BYTE(backupMimc);//是否备份主接线图
    message.data[12] = BYTE(backupMainAPP);//是否备份程序
    message.data[13] = 1;
    message.data[14] = 0;
    BYTE ch = 0;
    for(int i =0;i<27;i++)
        message.data[15+i] =(ch);

    emit sendUPDTBCUPMessage(message);

}

/************************************************************************/
/*添加日期 2023 07 07  DU ***********************************/
/*等待文件准备好 轮询 1秒一次 HMI-->PC    *************************************/
/************************************************************************/
void KeyviaUpdataAndBackupWidget::WaitforHMIFile()
{
    if(!bConnctToHMI)
        return;

    if(!bWaitforHMIFile)//接收到“准备文件的报文”后，bWaitforHMIFile=true
        return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;
    message.data.clear();

    message.data[0] = 0;
    message.data[1] = 02;
    //目的端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //源端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 0x2;
    message.data[7] = 0;

    message.data[8] = 0;                                     //文件类型
    message.data[9] = OPT_FILE_PREPARE_ECHO;	 //等待文件准备好

    emit sendUPDTBCUPMessage(message);

}

/************************************************************************/
/*添加日期 2023 07 07  DU ***********************************/
/*滑窗超时 HMI-->PC    *************************************/
/************************************************************************/
void KeyviaUpdataAndBackupWidget::timeOutforRefreshFrameListHMIFile()
{

    if(!bConnctToHMI)
        return;

    if(!bStartReadBackupHMIFile)//没有透明传输时，函数无效
        return;

    if(!bEnableFastTransmit)//非滑窗传输时，函数无效
        return;


    //获取小于PRE_TRANSTPFILEFRAME_MULTI_LENGTH个未接收报文
    int n=0;
    for(int i=0;i<bFrameList.length();i++)
    {
     if(n>PRE_TRANSTPFILEFRAME_MULTI_LENGTH)
         break;

     bool hasTransimit=((int)(((bFrameList.at(i))&0x1))&&0x1);
     bool hasRecived=  ((int)(((bFrameList.at(i))&0x2)>>1)&&0x1);
     int  timoutcount= ((int)(((bFrameList.at(i))&0xFC)>>2));

     if((hasTransimit)&&(!hasRecived))
     {
       if(timoutcount>10)//超时10秒后，本段标记为未发送
           bFrameList[i]=0;
       else
           bFrameList[i]+=4;//超时加1

       n++;
     }
    }

    qint64 currentDateTimeMSecs = QDateTime::currentDateTime().toMSecsSinceEpoch();

    if((currentDateTimeMSecs-lastDateTimeMSecs)>400)//上次接收到报文时间，超过400ms进入重传，512个字节理论时间是46ms
    {
       for(int i=0;i<bFrameList.length();i++)
       {
           if(((int)(((bFrameList.at(i))&0x2)>>1)&&0x1)==0)
           {
               NextHMItFileMultiple();
               return;
           }
       }

       stopBackupHMIFile();//如果没有待接收的数据，停止文件传输
    }

    if(iTimeoutHMIToPC>10)//超时次数超过10次，即30秒无数据接收，报失败
    {
        labelNote->setText(tr("Time Out"));

        bStartTransMessageWithHMI=false;
    }

    if (reTransimitCountHMIToPC > 2)//无数据时间超过3秒，进入超时重传
    {
        iTimeoutHMIToPC++;

        reTransimitCountHMIToPC = 0;
    }
    else
    {
        reTransimitCountHMIToPC++;
    }


}

void KeyviaUpdataAndBackupWidget::getTransimiteMessage(TRXMessage message)
{


    if(message.id != ID_HMIWRITEFILE)
        return;
    if(message.data.length()<11)
        return;


    BYTE b_Type_a=0;
    BYTE b_Type_b=0;
    BYTE b_Trans_Type=0;
    int  i_Length_From_Message=0;
    if(message.data.length()>22)
    {
        b_Type_a=message.data[13];
        b_Type_b=message.data[14];
        b_Trans_Type=message.data[22];
        i_Length_From_Message=MAKEWORD(message.data[19],message.data[20]);
    }

    BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
    BYTE code =(BYTE)message.data.at(message.data.length()-1);

    //报文校验错误
    if(chackCode!=code)
      return;

    WORD wOperaType=MAKEWORD(message.data[13],message.data[14]);

    if (wOperaType == Fun2)
    {

        wDesPort=MAKEWORD(message.data[15],message.data[16]);
        wSrcPort=MAKEWORD(message.data[17],message.data[18]);
        bConnctToHMI=true;

        if(pBackupPathLineEdit->text()!="")
            pbackupFromHMItoPCStartPushButton->setEnabled(true);

        if(pScreenShotLineEdit->text()!="")
            pScreenShotStartPushButton->setEnabled(true);

        if(pHMILogLineEdit->text()!="")
            pHMILogStartPushButton->setEnabled(true);



        pConnectToHMIPushButton->setText(tr("Disconnct"));
        pConnectToHMIPushButton->setProperty("connect",true);
        pScreenLivePushButton->setEnabled(true);

        label_Time->setText(tr("HMI")+" "+tr("Live"));

        emit getSrcDstPort(wSrcPort,wDesPort);

//                        KeyviaDebug()<<"m_wDesPort"+QString::number(wDesPort);;
//                        KeyviaDebug()<<"m_wSrcPort"+QString::number(wSrcPort);;
    }

    if(!bConnctToHMI)
        return;

    emit RXDTransimiteMessage(message);

    if((0 == b_Type_a)&&(0x01 == b_Type_b)&&(OPT_HEATBEAT_HMITOPC == b_Trans_Type))
    {
        quint64 *tmpTime;

        tmpTime=(quint64*)(message.data.data()+23);

        QString QSTime=QDateTime::fromMSecsSinceEpoch(*tmpTime).date().toString("yyyy-MM-dd") + QDateTime::fromMSecsSinceEpoch(*tmpTime).time().toString(" hh:mm:ss");

        if(!pScreenLivePushButton->isEnabled())
            pScreenLivePushButton->setEnabled(true);


        label_Time->setText(tr("HMI")+" "+tr("Live")+":"+QSTime);

        lastTimeMSecsGetHeatBeat=QDateTime::currentDateTime().toMSecsSinceEpoch();

        if(!pConnectToHMIPushButton->property("connect").toBool())
        {
            pConnectToHMIPushButton->setText(tr("Disconnct"));
            pConnectToHMIPushButton->setProperty("connect",true);
        }


    }
    //开始备份报文的回复
    else  if((0 == b_Type_a)&&(0x01 == b_Type_b)&&(OPT_FILE_PREPARE == b_Trans_Type))
    {
        if(i_Length_From_Message<34)//长度过短
            return;

        //开始准备，定时获取准备好报文
        bWaitforHMIFile=true;

        //计数器清零
        reTransimitCountHMIToPC=0;
        iTimeoutHMIToPC=0;


        labelNote->setText(tr("HMI File Transimit:")+tr("Start"));

        //记录“开始准备”的时刻

        return;
    }
    else if((0 == b_Type_a)&&(0x01 == b_Type_b)&&(OPT_FILE_PREPARE_ECHO == b_Trans_Type))
    {
        if(!bWaitforHMIFile)
            return;

        //计数器清零
        reTransimitCountHMIToPC=0;
        iTimeoutHMIToPC=0;

        if(i_Length_From_Message<2)//长度过短
            return;

        if(int(message.data[23])==0x1)
        {
            bWaitforHMIFile=false;
            startBackupHMIFile();
        }

        //从“开始准备”起计算花费时间
        //        qint64 currentDateTimeMSecs = QDateTime::currentDateTime().toMSecsSinceEpoch();
        //        int   iCostTimeSinceStart=(currentDateTimeMSecs-startTransDateTimeMSecs)/1000;
        labelNote->setText(tr("HMI File Transimit:")+tr("Waiting For File Ready"));
        return;
    }
    else if((0 == b_Type_a)&&(0x01 == b_Type_b)&&(OPT_FILE_READ_START == b_Trans_Type))
    {

        if(i_Length_From_Message<43)//长度过短
            return;

        BYTE status=message.data[23];

        if(status!=0x0)//判断状态
        {
            labelNote->setText(tr("HMI File Transimit:")+tr("File Read Error"));
            return;
        }

        //定时器清零
        reTransimitCountHMIToPC=0;
        iTimeoutHMIToPC=0;

        char fileName[32];
        memset(fileName,0,32);
        memcpy(fileName,message.data.data()+24,32);

        QString name=QString::fromUtf8(fileName);



        if (name.endsWith(".tar.gz",Qt::CaseInsensitive))
        {
            //查看返回的文件名，如果错误则报错返回
            if(name=="updata.tar.gz")
            {
                pathName=pBackupPathLineEdit->text();
            }
            else if(name=="hmilog.tar.gz")
            {
                pathName=pHMILogLineEdit->text();
            }
        }
        else if(name.endsWith(".png",Qt::CaseInsensitive))
        {
            if(name=="screenShot.png")
            {
                pathName=pScreenShotLineEdit->text();
            }
        }
        else
        {
            labelNote->setText(tr("HMI File Transimit:")+tr("Start Transimit Message Error"));
            return;
        }

        bStartReadBackupHMIFile=true;

        //获取文件长度、单帧长度、CRC
        iFileLengthFromHMI=MAKEDWORD(MAKEWORD(message.data[56],message.data[57]),MAKEWORD(message.data[58],message.data[59]));
        iFileFrameLengthFromHMI=MAKEWORD(message.data[60],message.data[61]);
        wFileCRCFromHMI=MAKEWORD(message.data[62],message.data[63]);

        //防止报文错误
        if((iFileLengthFromHMI==0)
                ||(iFileFrameLengthFromHMI==0)
                ||(wFileCRCFromHMI==0))
        {
            labelNote->setText(tr("HMI File Transimit:")+tr("Start Transimit Message Error"));
            return;
        }

        //计算段数、最后一帧数据长度
        wCurrentFrameidFromHMI=0;
        wTotalFrameFromHMI=iFileLengthFromHMI/iFileFrameLengthFromHMI;
        wLastFrameLengthFromHMI=iFileLengthFromHMI%iFileFrameLengthFromHMI;

        //清理缓冲区
        receiveData.clear();
        labelNote->setText(tr("HMI File Transimit:")+tr("Start Transimit"));
        progressBar->setRange(0,wTotalFrameFromHMI);
        bEnableFastTransmit=checkBoxFastTransmit->isChecked();


        //是否启用滑窗
        if(!bEnableFastTransmit)
            NextHMItFile();
        else
        {
            bFrameList.clear();

            //生成状态list
            for(int i=0;i<wTotalFrameFromHMI;i++)
                bFrameList.append(0);

            if(wLastFrameLengthFromHMI!=0)
                bFrameList.append(0);

            //文件长度是否超过缓冲区长度
            if(iFileLengthFromHMI<0xFFFFFF)
                receiveData.resize(iFileLengthFromHMI);
            else
            {
                labelNote->setText(tr("HMI File Transimit:")+tr("File Size Exceed"));
                return;
            }

            /*bFrameList记载每一段的状态，其中
                * 第一位:hasTransimit
                * 第二位:hasRecived
                * 剩余部分:超时计数
                * 初始变量为0
                *
                * 变量获取方法
                * bool hasTransimit=((int)(((bFrameList.at(i))&0x1))&&0x1);
                * bool hasRecived=  ((int)(((bFrameList.at(i))&0x2)>>1)&&0x1);
                * int  timoutcount= (int) (((bFrameList.at(i))&0xFC)>>2);
                */

            NextHMItFileMultiple();
        }
        //记录开始读数据时间，计算传输速度用

        startTransDateTimeMSecs = QDateTime::currentDateTime().toMSecsSinceEpoch();
        startGetMessageTimeMSecs = QDateTime::currentDateTime().toMSecsSinceEpoch();
        lastDateTimeMSecs=startGetMessageTimeMSecs;

        bStartTransMessageWithHMI=true;

        return;
    }
    else if((0 == b_Type_a)&&(0x01 == b_Type_b)&&(OPT_FILE_READ_TRANSPORT_MULTIPLE_FRAME == b_Trans_Type))
    {

        //可能是BUG，HMI发出一帧数据，维护软件收到两帧，所以取第二帧数据
        if(bdSkipReadMultiplue)
        {
            bdSkipReadMultiplue=false;
            return;
        }
        bdSkipReadMultiplue=true;

        //判断如果有未接收的报文，进入下一组
        for(int i=0;i<bFrameList.length();i++)
        {
            if(((int)(((bFrameList.at(i))&0x2)>>1)&&0x1)==0)
            {
                NextHMItFileMultiple();
                return;
            }
        }
    }
    else if((0 == b_Type_a)&&(0x01 == b_Type_b)&&(OPT_FILE_READ_TRANSPORT == b_Trans_Type))
    {
        if(i_Length_From_Message<24)//长度过短
            return;

        //计数器清零
        reTransimitCountHMIToPC=0;
        iTimeoutHMIToPC=0;

        //当前帧
        wCurrentFrameidFromHMI=MAKEWORD(message.data[23],message.data[24]);

        progressBar->setHidden(false);

        //是否启用滑窗
        if(!bEnableFastTransmit)
        {

            if(wCurrentFrameidFromHMI < (wTotalFrameFromHMI))   //整数定长帧范围内处理   帧号从0开始
            {
                receiveData.append(message.data.mid(25,iFileFrameLengthFromHMI));
            }
            else if(wCurrentFrameidFromHMI == (wTotalFrameFromHMI))   //最后一帧  帧号从0开始
            {
                if (0 != wLastFrameLengthFromHMI)
                {
                    receiveData.append(message.data.mid(25,wLastFrameLengthFromHMI));
                }

                stopBackupHMIFile();
                return;
            }


            //更新进度条
            progressBar->setValue(wCurrentFrameidFromHMI+1);

            //更新下载进度，速度等信息
            qint64 currentDateTimeMSecs = QDateTime::currentDateTime().toMSecsSinceEpoch();
            int costTime=(int)(currentDateTimeMSecs-startGetMessageTimeMSecs);
            lastDateTimeMSecs=currentDateTimeMSecs;

            if((iFileFrameLengthFromHMI!=0)&&(costTime!=0))
            {
                float speed=(float)wCurrentFrameidFromHMI*(float)iFileFrameLengthFromHMI/((float)costTime*1000/1024);
                int   iCostTimeSinceStart=(currentDateTimeMSecs-startTransDateTimeMSecs)/1000;
                int   iRemainTime=0;

                if((wTotalFrameFromHMI-wCurrentFrameidFromHMI)!=0)
                    if(wCurrentFrameidFromHMI!=0)
                        iRemainTime=(int)(((float)(currentDateTimeMSecs-startGetMessageTimeMSecs)/(float)wCurrentFrameidFromHMI)*((float)wTotalFrameFromHMI-(float)wCurrentFrameidFromHMI)/1000);

                if(iCostTimeSinceStart>0)
                    labelNote->setText(tr("HMI File Transimit:")\
                                           +QString::number((int)(wCurrentFrameidFromHMI)*(int)(iFileFrameLengthFromHMI)/1024)\
                                           +"KB/"+QString::number((int)(wTotalFrameFromHMI)*(int)(iFileFrameLengthFromHMI)/1024)\
                                           +"KB"\
                                           +"  "+tr("Speed:")+QString::number(speed,'f',2)+"KB/s"\
                                           +"  "+tr("Cost:")+QString::number(iCostTimeSinceStart/60)+"m"+QString::number(iCostTimeSinceStart%60)+"s"\
                                           +"  "+tr("Remain:")+QString::number(iRemainTime/60)+"m"+QString::number(iRemainTime%60)+"s");
            }

            //标记下一帧
            if(wCurrentFrameidFromHMI!=wTotalFrameFromHMI)
                wCurrentFrameidFromHMI++;

            NextHMItFile();
        }
        else
        {
            //qDebug()<<"wCurrentFrameidFromHMI"<<wCurrentFrameidFromHMI<<wTotalFrameFromHMI;

            //计算从第一帧数据到现在花费的时间
            qint64 currentDateTimeMSecs = QDateTime::currentDateTime().toMSecsSinceEpoch();
            int costTime=(int)(currentDateTimeMSecs-startGetMessageTimeMSecs);
            lastDateTimeMSecs=currentDateTimeMSecs;



            /*bFrameList记载每一段的状态，其中
                     * 第一位:hasTransimit
                     * 第二位:hasRecived
                     * 剩余部分:超时计数
                     * 初始变量为0
                     *
                     * 变量获取方法
                     * bool hasTransimit=((int)(((bFrameList.at(i))&0x1))&&0x1);
                     * bool hasRecived=  ((int)(((bFrameList.at(i))&0x2)>>1)&&0x1);
                     * int  timoutcount= (int) (((bFrameList.at(i))&0xFC)>>2);
                     */
            if(wCurrentFrameidFromHMI<bFrameList.length())
                bFrameList[wCurrentFrameidFromHMI]=0x02;//标记已获取该数据，并且重置超时为0

            //更新进度条
            if(progressBar->value()<wCurrentFrameidFromHMI+1)
                progressBar->setValue(wCurrentFrameidFromHMI+1);


            //更新下载进度，速度等信息
            if((iFileFrameLengthFromHMI!=0)&&(costTime!=0))
            {
                float speed=(float)wCurrentFrameidFromHMI*(float)iFileFrameLengthFromHMI/((float)costTime*1000/1024);
                int   iCostTimeSinceStart=(currentDateTimeMSecs-startTransDateTimeMSecs)/1000;
                int   iRemainTime=0;

                if((wTotalFrameFromHMI-wCurrentFrameidFromHMI)!=0)
                    if(wCurrentFrameidFromHMI!=0)
                        iRemainTime=(int)(((float)(currentDateTimeMSecs-startGetMessageTimeMSecs)/(float)wCurrentFrameidFromHMI)*((float)wTotalFrameFromHMI-(float)wCurrentFrameidFromHMI)/1000);

                if(iCostTimeSinceStart>0)
                    labelNote->setText(tr("HMI File Transimit:")\
                                           +QString::number((int)(wCurrentFrameidFromHMI)*(int)(iFileFrameLengthFromHMI)/1024)\
                                           +"KB/"+QString::number((int)(wTotalFrameFromHMI)*(int)(iFileFrameLengthFromHMI)/1024)\
                                           +"KB"\
                                           +"  "+tr("Speed:")+QString::number(speed,'f',2)+"KB/s"\
                                           +"  "+tr("Cost:")+QString::number(iCostTimeSinceStart/60)+"m"+QString::number(iCostTimeSinceStart%60)+"s"\
                                           +"  "+tr("Remain:")+QString::number(iRemainTime/60)+"m"+QString::number(iRemainTime%60)+"s");
            }

            if(wCurrentFrameidFromHMI < (wTotalFrameFromHMI))   //整数定长帧范围内处理   帧号从0开始
            {

                   memcpy(receiveData.data()+wCurrentFrameidFromHMI*iFileFrameLengthFromHMI,message.data.data()+25,iFileFrameLengthFromHMI);

            }
            else if(wCurrentFrameidFromHMI == (wTotalFrameFromHMI))   //最后一帧  帧号从0开始
            {
                if (0 != wLastFrameLengthFromHMI)
                {

                      memcpy(receiveData.data()+wCurrentFrameidFromHMI*iFileFrameLengthFromHMI,message.data.data()+25,wLastFrameLengthFromHMI);
                }
                return;
            }
        }
        return;
    }
    else if((0 == b_Type_a)&&(0x01 == b_Type_b)&&(OPT_FILE_READ_END == b_Trans_Type))
    {
        if(i_Length_From_Message<42)//长度过短
            return;

        //清理计数器
        reTransimitCountHMIToPC=0;
        iTimeoutHMIToPC=0;
        bStartTransMessageWithHMI=false;

        if(pBackupPathLineEdit->text()!="")
            pbackupFromHMItoPCStartPushButton->setEnabled(true);

        if(pScreenShotLineEdit->text()!="")
            pScreenShotStartPushButton->setEnabled(true);

        if(pHMILogLineEdit->text()!="")
            pHMILogStartPushButton->setEnabled(true);

        progressBar->setHidden(true);
        progressBar->setValue(0);

        //校验获取的数据
        if(wFileCRCFromHMI==CheckSum((BYTE *)(receiveData.data()),iFileLengthFromHMI))
        {
            QFile file(pathName);

            if(file.open(QIODevice::WriteOnly))
            {
                file.write(receiveData);
                file.close();
            }
            labelNote->setText(tr("HMI File Fault:")+pathName+tr("Write File Error"));

            labelNote->setText(tr("HMI File Finish:")+pathName);
        }
        else
            labelNote->setText(tr("HMI File Fault:")+pathName+tr("CRC Error"));

        //标记文件传输完成
        bStartBackupHMIFile=false;
        bStartReadBackupHMIFile=false;


        lastTimeMSecsGetHeatBeat=QDateTime::currentDateTime().toMSecsSinceEpoch();

        if(SyncMIMICcheckBox->isChecked())
        {
            if(extractTarGz("updata.tar.gz",QDir::currentPath()+"/tmpfolder/"))
               labelNote->setText(tr("Sync MIMIC Success"));
            else
               labelNote->setText(tr("Sync MIMIC Fail")+tr("Permission Denied,Please close the folder and try again, or extract the files from updata.tar to the corresponding folder manually"));
        }

        checkBoxA->setEnabled(true);
        checkBoxB->setEnabled(true);
        checkBoxC->setEnabled(true);
        SyncMIMICcheckBox->setEnabled(true);

        pBackupPathLineEdit->setEnabled(true);
        pScreenShotLineEdit->setEnabled(true);
        pHMILogLineEdit->setEnabled(true);

        pScreenShotBrowsePushButton->setEnabled(true);
        pbackupFromHMItoPCBrowsePushButton->setEnabled(true);
        pHMILogBrowsePushButton->setEnabled(true);

        return;
    }

}

bool KeyviaUpdataAndBackupWidget::extractTarGz(QString fileName, QString dstPath)
{
    if(fileName.length()<8 || fileName.right(7)!=".tar.gz")
    {
        return false;
    }
    if(dstPath.length() == 0)
    {
        return false;
    }

    QProcess p;
    //1.使用Windows命令行（路径表示方法"\\"），gzip.exe、7za.exe
    //解压gz格式

    QFile tmpfile(QDir::currentPath()+"/updata.tar");
    if(tmpfile.exists())
        p.execute("del "+QDir::currentPath()+"/updata.tar -y");

    p.execute(QDir::currentPath() + "/config/Lan/7za.exe e "
              +QDir::currentPath() + "/updata.tar.gz "
              +"-o"+QDir::currentPath() + " -aoa");

    //压缩包文件名剥离".gz"
    fileName = fileName.left(fileName.length()-3);

    QString tmpPath=QDir::currentPath()+"/tmpfolder/";
    QDir updataMimicfolder(tmpPath);
    updataMimicfolder.removeRecursively();
    if(!updataMimicfolder.mkpath(tmpPath))
    {
        NoteBox(QString(""),tr("Make Path Error"),this,QMessageBox::Information);
        return false;
    }
    p.execute(QDir::currentPath() + "/config/Lan/7za.exe x "
              +QDir::currentPath() + "/updata.tar "
              +"-o"+QDir::currentPath() + "/tmpfolder -aoa");


    tmpPath=QDir::currentPath()+"/mimic/";
    QDir delMimicfolder(tmpPath);
    delMimicfolder.removeRecursively();
    if(!delMimicfolder.mkpath(tmpPath))
    {
        NoteBox(QString(""),tr("Make Path Error"),this,QMessageBox::Information);
        return false;
    }
    if(!copyDirectory(QDir::currentPath()+"/tmpfolder/file/mimic/",QDir::currentPath()+"/mimic/",true))
    {
        return false;
    }

    QFile::remove(fileName);

    tmpPath=QDir::currentPath()+"/tmpfolder/";
    QDir updataMimicfolder2(tmpPath);
    updataMimicfolder2.removeRecursively();
    QFile tmpfile2(QDir::currentPath()+"/updata.tar");
    if(tmpfile2.exists())
        p.execute("del "+QDir::currentPath()+"/updata.tar -y");

    return true;
}
bool KeyviaUpdataAndBackupWidget::copyDirectory(QString srcPath, QString dstPath, bool coverFileIfExist)
{
    QDir srcDir(srcPath);
    QDir dstDir(dstPath);
    if (!dstDir.exists()) { //目的文件目录不存在则创建文件目录
        if (!dstDir.mkdir(dstDir.absolutePath()))
            return false;
    }
    QFileInfoList fileInfoList = srcDir.entryInfoList();
    foreach(QFileInfo fileInfo, fileInfoList) {
        if (fileInfo.fileName() == "." || fileInfo.fileName() == "..")
            continue;

        if (fileInfo.isDir()) {    // 当为目录时，递归的进行copy
            if (!copyDirectory(fileInfo.filePath(),dstDir.filePath(fileInfo.fileName()),coverFileIfExist))
                return false;
        }
        else {            //当允许覆盖操作时，将旧文件进行删除操作
            if (coverFileIfExist && dstDir.exists(fileInfo.fileName())) {
                dstDir.remove(fileInfo.fileName());
            }

            if (!QFile::copy(fileInfo.filePath(), dstDir.filePath(fileInfo.fileName()))) {
                return false;
            }
        }
    }
    return true;
}
void KeyviaUpdataAndBackupWidget::showScreenLive()
{
    CTransScreenDialog *ScreenLive=new CTransScreenDialog();
    connect(this,SIGNAL(RXDTransimiteMessage(TRXMessage)),ScreenLive,SLOT(receiveTransptTransimiteMessage(TRXMessage)));
    connect(ScreenLive,SIGNAL(sendTrdansptTransimiteFile(TRXMessage)),this,SIGNAL(sendUPDTBCUPMessage(TRXMessage)));
    connect(this,SIGNAL(getSrcDstPort(WORD,WORD)),ScreenLive,SIGNAL(getSrcDstPort(WORD,WORD)));
    emit ScreenLive->getSrcDstPort(wSrcPort,wDesPort);
    pScreenLivePushButton->setEnabled(false);
    connect(ScreenLive,SIGNAL(destroyed(QObject*)),this,SLOT(setScreenLivePushButtonEnabled()));
    this->parentWidget()->hide();
    ScreenLive->exec();
}
void KeyviaUpdataAndBackupWidget::setScreenLivePushButtonEnabled()
{
    pScreenLivePushButton->setEnabled(true);
    this->parentWidget()->show();
}
//透明传输  连接HMI
void KeyviaUpdataAndBackupWidget::connectHMI()
{

    if(!pConnectToHMIPushButton->property("connect").isValid())
       return;

    if(pConnectToHMIPushButton->property("connect").toBool())
    {
        stopBackupHMIFile();

        pConnectToHMIPushButton->setText(tr("Link To HMI"));
        pConnectToHMIPushButton->setProperty("connect",false);
        label_Time->setText("HMI "+tr("Disconnect"));
        pScreenLivePushButton->setEnabled(false);
        bConnctToHMI=false;

        pbackupFromHMItoPCStartPushButton->setEnabled(false);
        pScreenShotStartPushButton->setEnabled(false);
        pScreenLivePushButton->setEnabled(false);
        pHMILogStartPushButton->setEnabled(false);

        checkBoxA->setEnabled(true);
        checkBoxB->setEnabled(true);
        checkBoxC->setEnabled(true);
        SyncMIMICcheckBox->setEnabled(true);

        pBackupPathLineEdit->setEnabled(true);
        pScreenShotLineEdit->setEnabled(true);
        pHMILogLineEdit->setEnabled(true);

        pScreenShotBrowsePushButton->setEnabled(true);
        pbackupFromHMItoPCBrowsePushButton->setEnabled(true);
        pHMILogBrowsePushButton->setEnabled(true);

        progressBar->setValue(0);
        progressBar->setHidden(true);

        labelNote->setText("");
        bStartTransMessageWithHMI=false;

        return;
    }


    TRXMessage message;
    message.type = 0;
    message.id = ID_TRANSPWRITEFILE;

    //操作类型
    message.data[0] = 0;
    message.data[1] = 0;

    //目的地址
    message.data[2] = 0;
    message.data[3] = 0;

    //源地址
    message.data[4] = 0;
    message.data[5] = 0;

    //数据长度
    message.data[6] = 0;
    message.data[7] = 0;

    emit sendUPDTBCUPMessage(message);

    lastTimeMSecsGetHeatBeat=QDateTime::currentDateTime().toMSecsSinceEpoch();
}


#endif
void KeyviaUpdataAndBackupWidget::initMPUUpdataWidget()
{

    QGroupBox *pMPUUpdataGBox = new QGroupBox(this);
    MPUUpdataLayout->addWidget(pMPUUpdataGBox);
    pMPUUpdataGBox->setTitle(tr("MPU Updata"));

    pMPUUpdataGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                  ");
    QHBoxLayout *keyMPUUpdataHLayout = new QHBoxLayout();
    QVBoxLayout *keyMPUUpdataVLayout = new QVBoxLayout();
    keyMPUUpdataVLayout->addLayout(keyMPUUpdataHLayout);
    pMPUUpdataGBox->setLayout(keyMPUUpdataVLayout);
    keyMPUUpdataHLayout->setContentsMargins(0,0,0,0);

    pBtnMPUUpdata  = new QPushButton(MPUUpdataWidget);
    pBtnMPUUpdata->setText(tr("Start"));
#ifdef Q_OS_LINUX
    pBtnMPUUpdata->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                  QPushButton:disabled{color:rgb(128,128,128);}\
                                   QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnMPUUpdata->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                  QPushButton:disabled{color:rgb(128,128,128);}\
                                   QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pBtnMPUUpdata->setFixedWidth(100);
    keyMPUUpdataHLayout->addStretch();
    keyMPUUpdataHLayout->addSpacing(20);
    keyMPUUpdataHLayout->addWidget(pBtnMPUUpdata);
    keyMPUUpdataHLayout->addSpacing(20);
    keyMPUUpdataHLayout->addStretch();

    connect(pBtnMPUUpdata,SIGNAL(clicked(bool)),this,SLOT(sendUpdataToUSBMessage()));

    QLabel *MPUUpdataInfoLabel = new QLabel(this);
    MPUUpdataInfoLabel->setWordWrap(true);
    keyMPUUpdataHLayout->addStretch();
    keyMPUUpdataHLayout->addWidget(MPUUpdataInfoLabel);
    keyMPUUpdataHLayout->addStretch();
    MPUUpdataInfoLabel->setText(tr("Step 1:Select file\nStep 2:Click \"Start\""));

    QComboBox *MPUUpdatacomBox = new QComboBox(MPUUpdataWidget);
    MPUUpdatacomBox->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);
    MPUUpdatacomBox->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 50px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 30px;"
                               "}");
    MPUUpdatacomBox->setFixedHeight(30);

    MPUUpdatacomBox->addItem(icon,tr("All Files"));
    MPUUpdatacomBox->addItem(icon,".os");
    MPUUpdatacomBox->addItem(icon,".DAR .bin");
    MPUUpdatacomBox->addItem(icon,".plc");
    MPUUpdatacomBox->addItem(icon,".DBbhs .bhs");
    MPUUpdatacomBox->addItem(icon,".ccd .cid");
    MPUUpdatacomBox->addItem(icon,".xml .ini .txt");

    connect(MPUUpdatacomBox,SIGNAL(currentTextChanged(QString)),this,SLOT(selectMPUUpdataFileType(QString)));


    QLabel *MPUUpdataTypePre = new QLabel;
    MPUUpdataTypePre->setText(tr("File type filter:"));
    QLabel *MPUUpdataFileNamePre = new QLabel;
    MPUUpdataFileNamePre->setText(tr("File Selected:"));
    MPUUpdataName = new QLabel;
    MPUUpdataName->setText(tr("NULL"));

    QHBoxLayout *MPUUpdataTypeHLayout = new QHBoxLayout();
    MPUUpdataTypeHLayout->addSpacing(30);
    MPUUpdataTypeHLayout->addWidget(MPUUpdataTypePre);
    MPUUpdataTypeHLayout->addSpacing(5);
    MPUUpdataTypeHLayout->addWidget(MPUUpdatacomBox);
    MPUUpdataTypeHLayout->addStretch();

    MPUUpdataTypePre->hide();
    MPUUpdatacomBox->hide();

    QHBoxLayout *MPUUpdataFileNameHLayout = new QHBoxLayout();
    MPUUpdataFileNameHLayout->addSpacing(30);
    MPUUpdataFileNameHLayout->addWidget(MPUUpdataFileNamePre);
    MPUUpdataFileNameHLayout->addSpacing(5);
    MPUUpdataFileNameHLayout->addWidget(MPUUpdataName);
    MPUUpdataFileNameHLayout->addStretch();


    QHBoxLayout *MPUUpdataProcessBarHLayout = new QHBoxLayout();
    MPUUpdataProcessBarHLayout->addSpacing(30);
    MPUUpdataProcessBarHLayout->addWidget(MPUUpdataProcessBarLabel);
    MPUUpdataProcessBarHLayout->addWidget(m_pMPUUpdataProcessBar);

    keyMPUUpdataVLayout->addSpacing(10);
    keyMPUUpdataVLayout->addLayout(MPUUpdataTypeHLayout);
    keyMPUUpdataVLayout->addLayout(MPUUpdataFileNameHLayout);
    keyMPUUpdataVLayout->addLayout(MPUUpdataProcessBarHLayout);


    MPUFileListModel = new KeyviaCenterModel(this);
    MPUFileListGroupTableWidget=new KeyviaTableView;
    MPUFileListGroupTableWidget->installEventFilter(this);
    MPUFileListGroupTableWidget->setModel(MPUFileListModel);
    MPUFileListGroupTableWidget->setStyleSheet("background-color: rgb(255,255,255);color:rgb(0,0,0)");
    MPUUpdataLayout->addWidget(MPUFileListGroupTableWidget);
    QStringList headers;
    headers<<tr("No.")<<tr("Files in USB Disk");
    MPUFileListModel->setColumnCount(2);
    MPUFileListModel->setRowCount(0);
    MPUFileListModel->setHorizontalHeaderLabels(headers);
    MPUFileListGroupTableWidget->setColumnWidth(0,50);

    MPUFileListGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    MPUFileListGroupTableWidget->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    MPUFileListGroupTableWidget->verticalHeader()->setHidden(true);
    MPUFileListGroupTableWidget->hideColumn(0);
    MPUFileListGroupTableWidget->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    MPUFileListGroupTableWidget->horizontalHeader()->setStretchLastSection(true);
    connect(MPUFileListGroupTableWidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(selectMPUUpdataFileList(QModelIndex,QModelIndex)));

    QHBoxLayout *MPURefreshHLayout = new QHBoxLayout();
    MPURefreshButton=new QPushButton;
    MPURefreshButton->setText(tr("Refresh From Update"));
    MPURefreshButton->setFixedHeight(40);
    MPURefreshButton2=new QPushButton;
    MPURefreshButton2->setText(tr("Refresh From Backup"));
    MPURefreshButton2->setFixedHeight(40);
    MPURefreshHLayout->addStretch();
    MPURefreshHLayout->addWidget(MPURefreshButton);
    MPURefreshHLayout->addSpacing(20);
    MPURefreshHLayout->addWidget(MPURefreshButton2);
    MPURefreshHLayout->addStretch();
    MPUUpdataLayout->addLayout(MPURefreshHLayout);

#ifdef Q_OS_LINUX
    MPURefreshButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
    MPURefreshButton2->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    MPURefreshButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(255,170,85);}");
    MPURefreshButton2->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    connect(MPURefreshButton,SIGNAL(clicked(bool)),this,SLOT(listUpdataDir()));
    connect(MPURefreshButton2,SIGNAL(clicked(bool)),this,SLOT(listUpdataDirFromBackup()));



}

void KeyviaUpdataAndBackupWidget::initHMIUpdataWidget()
{



    QGroupBox *pHMIUpdataGBox = new QGroupBox(this);
    HMIUpdataLayout->addWidget(pHMIUpdataGBox);
    pHMIUpdataGBox->setTitle(tr("HMI Updata"));

    pHMIUpdataGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                  ");
    QHBoxLayout *keyHMIUpdataHLayout = new QHBoxLayout();
    QVBoxLayout *keyHMIUpdataVLayout = new QVBoxLayout();
    keyHMIUpdataVLayout->addLayout(keyHMIUpdataHLayout);
    pHMIUpdataGBox->setLayout(keyHMIUpdataVLayout);
    keyHMIUpdataHLayout->setContentsMargins(0,0,0,0);

    pBtnHMIUpdata  = new QPushButton(MPUUpdataWidget);
    pBtnHMIUpdata->setText(tr("Start"));
#ifdef Q_OS_LINUX
    pBtnHMIUpdata->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                  QPushButton:disabled{color:rgb(128,128,128);}\
                                 QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnHMIUpdata->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                  QPushButton:disabled{color:rgb(128,128,128);}\
                                 QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pBtnHMIUpdata->setFixedWidth(100);
    connect(pBtnHMIUpdata,SIGNAL(clicked(bool)),this,SLOT(loadHmiUpdataFiles()));

    keyHMIUpdataHLayout->addStretch();
    keyHMIUpdataHLayout->addSpacing(20);
    keyHMIUpdataHLayout->addWidget(pBtnHMIUpdata);
    keyHMIUpdataHLayout->addSpacing(20);
    keyHMIUpdataHLayout->addStretch();

    QLabel *HMIUpdataInfoLabel = new QLabel(this);
    HMIUpdataInfoLabel->setWordWrap(true);
    keyHMIUpdataHLayout->addStretch();
    keyHMIUpdataHLayout->addWidget(HMIUpdataInfoLabel);
    keyHMIUpdataHLayout->addStretch();
    HMIUpdataInfoLabel->setText(tr("Step 1:Select file\nStep 2:Click \"Start\""));

    QLabel *HMIUpdataFileNamePre = new QLabel;
    HMIUpdataFileNamePre->setText(tr("File Selected:"));
    HMIUpdataName = new QLabel;
    HMIUpdataName->setText(tr("NULL"));


    QHBoxLayout *HMIUpdataFileNameHLayout = new QHBoxLayout();
    HMIUpdataFileNameHLayout->addSpacing(30);
    HMIUpdataFileNameHLayout->addWidget(HMIUpdataFileNamePre);
    HMIUpdataFileNameHLayout->addSpacing(5);
    HMIUpdataFileNameHLayout->addWidget(HMIUpdataName);
    HMIUpdataFileNameHLayout->addStretch();

    QHBoxLayout *HMIUpdataProcessBarHLayout = new QHBoxLayout();
    HMIUpdataProcessBarHLayout->addSpacing(30);
    HMIUpdataProcessBarHLayout->addWidget(HMIUpdataProcessBarLabel);
    HMIUpdataProcessBarHLayout->addWidget(m_pHMIUpdataProcessBar);


    QHBoxLayout *HMIDifferentialUpdataParentProcessBarHLayout = new QHBoxLayout();
    HMIDifferentialUpdataParentProcessBarHLayout->addSpacing(30);
    HMIDifferentialUpdataParentProcessBarHLayout->addWidget(m_pParentProcessBar);
    HMIDifferentialUpdataParentProcessBarHLayout->addSpacing(30);

    QHBoxLayout *HMIDifferentialUpdataChildProcessBarHLayout = new QHBoxLayout();
    HMIDifferentialUpdataChildProcessBarHLayout->addSpacing(30);
    HMIDifferentialUpdataChildProcessBarHLayout->addWidget(m_pChildProcessBar);
    HMIDifferentialUpdataChildProcessBarHLayout->addSpacing(30);

    keyHMIUpdataVLayout->addSpacing(10);
    keyHMIUpdataVLayout->addLayout(HMIUpdataFileNameHLayout);
    keyHMIUpdataVLayout->addLayout(HMIUpdataProcessBarHLayout);

    keyHMIUpdataVLayout->addLayout(HMIDifferentialUpdataParentProcessBarHLayout);
    keyHMIUpdataVLayout->addLayout(HMIDifferentialUpdataChildProcessBarHLayout);


    HMIFileListModel = new KeyviaCenterModel(this);
    HMIFileListGroupTableWidget=new KeyviaTableView;
    HMIFileListGroupTableWidget->installEventFilter(this);
    HMIFileListGroupTableWidget->setModel(HMIFileListModel);
    HMIFileListGroupTableWidget->setStyleSheet("background-color: rgb(255,255,255);color:rgb(0,0,0)");
    HMIUpdataLayout->addWidget(HMIFileListGroupTableWidget);
    QStringList headers;
    headers<<tr("No.")<<tr("Files in USB Disk");
    HMIFileListModel->setColumnCount(2);
    HMIFileListModel->setRowCount(0);
    HMIFileListModel->setHorizontalHeaderLabels(headers);
    HMIFileListGroupTableWidget->setColumnWidth(0,50);

    HMIFileListGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    HMIFileListGroupTableWidget->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    HMIFileListGroupTableWidget->verticalHeader()->setHidden(true);
    HMIFileListGroupTableWidget->hideColumn(0);
    //增宽滑动条的宽度
    HMIFileListGroupTableWidget->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    HMIFileListGroupTableWidget->horizontalHeader()->setStretchLastSection(true);
    connect(HMIFileListGroupTableWidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(selectHMIUpdataFileList(QModelIndex,QModelIndex)));

    QHBoxLayout *HMIRefreshHLayout = new QHBoxLayout();
    HMIRefreshButton=new QPushButton;
    HMIRefreshButton->setText(tr("Refresh From Update"));
    HMIRefreshButton->setFixedHeight(40);
    HMIRefreshButton2=new QPushButton;
    HMIRefreshButton2->setText(tr("Refresh From Backup"));
    HMIRefreshButton2->setFixedHeight(40);
    HMIRefreshHLayout->addStretch();
    HMIRefreshHLayout->addWidget(HMIRefreshButton);
    HMIRefreshHLayout->addSpacing(20);
    HMIRefreshHLayout->addWidget(HMIRefreshButton2);
    HMIRefreshHLayout->addStretch();
    HMIUpdataLayout->addLayout(HMIRefreshHLayout);

 #ifdef Q_OS_LINUX
    HMIRefreshButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
    HMIRefreshButton2->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                      QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    HMIRefreshButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(255,170,85);}");
    HMIRefreshButton2->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                      QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    connect(HMIRefreshButton,SIGNAL(clicked(bool)),this,SLOT(listUpdataDir()));
    connect(HMIRefreshButton2,SIGNAL(clicked(bool)),this,SLOT(listUpdataDirFromBackup()));





}

void KeyviaUpdataAndBackupWidget::initBackupWidget()
{



    QGroupBox *pBackUpGBox = new QGroupBox(this);
    BackupLayout->addWidget(pBackUpGBox);
    pBackUpGBox->setTitle(tr("BackUp"));

    pBackUpGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                  ");
    QHBoxLayout *keyBackUpHLayout = new QHBoxLayout();
    QVBoxLayout *keyBackUpVLayout = new QVBoxLayout();
    keyBackUpVLayout->addLayout(keyBackUpHLayout);
    pBackUpGBox->setLayout(keyBackUpVLayout);
    keyBackUpHLayout->setContentsMargins(0,0,0,0);

    pBtnBackUp  = new QPushButton(BackUpWidget);
    pBtnBackUp->setText(tr("Start"));
#ifdef Q_OS_LINUX
    pBtnBackUp->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                               QPushButton:disabled{color:rgb(128,128,128);}\
                              QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnBackUp->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                               QPushButton:disabled{color:rgb(128,128,128);}\
                              QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pBtnBackUp->setFixedSize(90,40);
    keyBackUpHLayout->addStretch();
    keyBackUpHLayout->addSpacing(10);
    keyBackUpHLayout->addWidget(pBtnBackUp);
    keyBackUpHLayout->addSpacing(10);
    keyBackUpHLayout->addStretch();

    QLabel *BackUpInfoLabel = new QLabel(this);
    BackUpInfoLabel->setFixedWidth(300);
    BackUpInfoLabel->setWordWrap(true);
    keyBackUpHLayout->addStretch();
    keyBackUpHLayout->addWidget(BackUpInfoLabel);
    keyBackUpHLayout->addStretch();
    BackUpInfoLabel->setText(tr("Step 1:Select file\nStep 2:Click \"Start\"\nThe file name will appear in the list when the backup is complete"));

    BackUpInfoLabel->setFixedHeight(90);

    KeyviaDoubleSpinBox *pLineEditBackUpNameEditor = new KeyviaDoubleSpinBox(this);
    ptrLineEditBackUpNameEditor=(int)pLineEditBackUpNameEditor;

    pLineEditBackUpNameEditor->setObjectName("Doublespinbox");

    if(Screentype)
      pLineEditBackUpNameEditor->setButtonSymbols(QAbstractSpinBox::NoButtons);

    pLineEditBackUpNameEditor->setFixedWidth(160);
    pLineEditBackUpNameEditor->adjustSize();
    pLineEditBackUpNameEditor->setDecimals(0);
    pLineEditBackUpNameEditor->setRange(0,999999999);
    pLineEditBackUpNameEditor->installEventFilter((MainWindow *)pKeyviaMainWindow);
    QString strname;
    QDateTime time = QDateTime::currentDateTime();
    strname=time.toString("yyMMddhh");
    pLineEditBackUpNameEditor->setValue(strname.toDouble());

    QLabel *pLineEditBackUpNamePre = new QLabel;
    pLineEditBackUpNamePre->setText(tr("The backup has been successfully completed"));
    QLabel *pLineEditBackUpNameFromMpuPre = new QLabel;
    pLineEditBackUpNameFromMpuPre->setText(tr("File Selected:"));
    pLineEditBackUpNameFromMpuPre->hide();
    BackupNameSelectFromMPU=new QLabel;
//    BackupNameSelectFromMPU->setText(tr("NULL"));
    BackupNameSelectFromMPU->setText("");
    BackupNameSelectFromMPU->setWordWrap(true);
    BackupNameSelectFromMPU->setFixedSize(380,50);

    QHBoxLayout *BackUpNameEditHLayout = new QHBoxLayout();
    QHBoxLayout *BackUpNamefromMpuHLayout = new QHBoxLayout();

    BackUpNameEditHLayout->addSpacing(20);
    BackUpNameEditHLayout->addWidget(pLineEditBackUpNamePre);
    BackUpNameEditHLayout->addSpacing(5);
    BackUpNameEditHLayout->addWidget(pLineEditBackUpNameEditor);

    BackUpNamefromMpuHLayout->addSpacing(10);
    BackUpNamefromMpuHLayout->addWidget(pLineEditBackUpNameFromMpuPre);
    BackUpNamefromMpuHLayout->addSpacing(5);
    BackUpNamefromMpuHLayout->addWidget(BackupNameSelectFromMPU);
    BackUpNamefromMpuHLayout->addStretch();



    ParentProcessBarLabel = new QLabel;
    ParentProcessBarLabel->setText(tr("The backup has been successfully completed"));
    BackUpNameEditHLayout->addWidget(ParentProcessBarLabel);
    ParentProcessBarLabel->hide();
    BackUpNameEditHLayout->addWidget(m_pBackupProcessBar);
    ProcessBarCount=0;

    pLineEditBackUpNameEditor->hide();
    pLineEditBackUpNamePre->hide();

    keyBackUpVLayout->addSpacing(10);
    keyBackUpVLayout->addLayout(BackUpNameEditHLayout);
    keyBackUpVLayout->addLayout(BackUpNamefromMpuHLayout);

    QHBoxLayout *GroupTableHLLayout=new QHBoxLayout;

    BackUpFileListModel = new KeyviaCenterModel(this);
    BackUpFileListGroupTableWidget=new KeyviaTableView;
    BackUpFileListGroupTableWidget->installEventFilter(this);
    BackUpFileListGroupTableWidget->setModel(BackUpFileListModel);
    BackUpFileListGroupTableWidget->setStyleSheet("background-color: rgb(255,255,255);color:rgb(0,0,0)");
    QStringList headers;
    headers<<tr("No.")<<tr("Files in USB Disk");
    BackUpFileListModel->setColumnCount(2);
    BackUpFileListModel->setRowCount(0);
    BackUpFileListModel->setHorizontalHeaderLabels(headers);
    BackUpFileListGroupTableWidget->setColumnWidth(0,50);
    BackUpFileListGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectItems);
    BackUpFileListGroupTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    BackUpFileListGroupTableWidget->verticalHeader()->setHidden(true);
    BackUpFileListGroupTableWidget->hideColumn(0);
    BackUpFileListGroupTableWidget->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {""width: 30px;""}");
    BackUpFileListGroupTableWidget->horizontalHeader()->setStretchLastSection(true);



    BackUpFileListFromMPUModel = new KeyviaCenterModel(this);
    BackUpFileListFromMPUGroupTableWidget=new KeyviaTableView;
    BackUpFileListFromMPUGroupTableWidget->installEventFilter(this);
    BackUpFileListFromMPUGroupTableWidget->setModel(BackUpFileListFromMPUModel);
    BackUpFileListFromMPUGroupTableWidget->setStyleSheet("background-color: rgb(255,255,255);color:rgb(0,0,0)");
    QStringList headers2;
    headers2<<tr("No.")<<tr("Files in Device");
    BackUpFileListFromMPUModel->setColumnCount(2);
    BackUpFileListFromMPUModel->setRowCount(0);
    BackUpFileListFromMPUModel->setHorizontalHeaderLabels(headers2);
    BackUpFileListFromMPUGroupTableWidget->setColumnWidth(0,50);
    BackUpFileListFromMPUGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectItems);
    BackUpFileListFromMPUGroupTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    BackUpFileListFromMPUGroupTableWidget->verticalHeader()->setHidden(true);
    BackUpFileListFromMPUGroupTableWidget->hideColumn(0);
    BackUpFileListFromMPUGroupTableWidget->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {""width: 30px;""}");
    BackUpFileListFromMPUGroupTableWidget->horizontalHeader()->setStretchLastSection(true);

    GroupTableHLLayout->addWidget(BackUpFileListFromMPUGroupTableWidget);
    GroupTableHLLayout->addWidget(BackUpFileListGroupTableWidget);
    BackupLayout->addLayout(GroupTableHLLayout);

    QHBoxLayout *BackUpRefreshHLayout = new QHBoxLayout();
    BackUpRefreshButton=new QPushButton;
    BackUpRefreshButton->setText(tr("Refresh"));
    BackUpRefreshButton->setFixedHeight(40);
    BackUpRefreshHLayout->addStretch();
    BackUpRefreshHLayout->addWidget(BackUpRefreshButton);
    BackUpRefreshHLayout->addStretch();
    BackupLayout->addLayout(BackUpRefreshHLayout);

#ifdef Q_OS_LINUX
    BackUpRefreshButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                        QPushButton:disabled{color:rgb(128,128,128);}\
                                        QPushButton:focus{background-color:rgb(85,170,255);}");

#else
    BackUpRefreshButton->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                        QPushButton:disabled{color:rgb(128,128,128);}\
                                        QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    connect(BackUpRefreshButton,SIGNAL(clicked(bool)),this,SLOT(listParaDir()));
    connect(BackUpFileListFromMPUGroupTableWidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(selectBackupFileList(QModelIndex,QModelIndex)));
    connect(pBtnBackUp,SIGNAL(clicked(bool)),this,SLOT(sendOnykeyBackupMessage()));


}

void KeyviaUpdataAndBackupWidget::selectMPUUpdataFileType(QString types)
{

    qDebug()<<types;

}
void KeyviaUpdataAndBackupWidget::selectMPUUpdataFileList(QModelIndex scurrent,QModelIndex spre)
{

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)spre;
    UpdataFileName="";
    QModelIndex s2;
    s2=MPUFileListModel->index(scurrent.row(),1,QModelIndex());
    QString str=s2.data().toString();
    MPUUpdataName->setText(str);
    UpdataFileName=str;


}

void KeyviaUpdataAndBackupWidget::selectHMIUpdataFileList(QModelIndex scurrent,QModelIndex spre)
{


    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)spre;
    UpdataFileName="";
    QModelIndex s2;
    s2=HMIFileListModel->index(scurrent.row(),1,QModelIndex());
    QString str=s2.data().toString();
    HMIUpdataName->setText(str);
    UpdataFileName=str;

}

void KeyviaUpdataAndBackupWidget::selectBackupFileList(QModelIndex scurrent,QModelIndex spre)
{

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)spre;
    QModelIndex s2;
    s2=BackUpFileListFromMPUModel->index(scurrent.row(),1,QModelIndex());
    QString str=s2.data().toString();

    QString StrShows;



    int dotcut=str.indexOf(".");
    QString  suffixtmp=str.right(str.length()-dotcut);

    if(str=="hmibackup.tar.gz")
    {
        StrShows=tr("Backup:")+tr("HMI Configuration");
    }
    else if(str=="hmilog.tar.gz")
    {
        StrShows=tr("Backup:")+tr("HMI Log");
    }
    else if(str=="relaydata.dar")
    {
        StrShows=tr("Backup:")+tr("Protection Settings");
    }
    else if(suffixtmp==".os")
    {
        StrShows=tr("Backup:")+tr("MPU firmware");
    }
    else if(str=="paraconf.dar")
    {
        StrShows=tr("Backup:")+tr("Property of RC,BI,and Communication congfiguration");
    }
    else if(str=="relaydisp.dar")
    {
        StrShows=tr("Backup:")+tr("AI/AO Channel property and mapping,Settings upper and lower limits");
    }
    else if(str=="logic.plc")
    {
        StrShows=tr("Backup:")+tr("Logic");
    }
    else if(str=="hmiqn.dar")
    {
        StrShows=tr("Backup:")+tr("Switches Properties on  Minic");
    }
    else if(str=="namedefine.dar")
    {
        StrShows=tr("Backup:")+tr("Names of Userdefined,such as RM,DI,DO...");
    }
    else if(str=="addrmap.dar")
    {
        StrShows=tr("Backup:")+tr("Address mappping in Modbus ,for Compatible with DCP2");
    }
    else if(str=="db_lang_zh-cn.dar")
    {
        StrShows=tr("Backup:")+tr("Language file");
    }
    else if(str=="license.lic")
    {
        StrShows=tr("Backup:")+tr("License file");
    }
    else if(str=="setting.ini")
    {
        StrShows=tr("Backup:")+tr("Settings mapping in 104 protocol ");
    }
    else if(str=="protocol.ini")
    {
        StrShows=tr("Backup:")+tr("Dual network communication mode settings for 104 and maintenance protocol");
    }
    else if((suffixtmp==".cid")||(suffixtmp==".ccd")||(suffixtmp==".icd")||(suffixtmp==".cid")||(str=="ieccfg.xml"))
    {
        StrShows=tr("Backup:")+tr("IEC61850 related file");
    }
    else
    {
        StrShows=tr("Backup:")+tr("File:")+str;
    }


    BackupNameSelectFromMPU->setText(StrShows);
    BackupNameSelectFromMPU->setProperty("name",str);

}

void KeyviaUpdataAndBackupWidget::initLoadImage()
{


    QString pathImageUSBup;
    QString pathImageUSBdown;
    if(iColorStyle==1)
    {
        pathImageUSBup = QDir::currentPath() + PNG_RELATIVE_PATH +QString("USBgreen.png");
        pathImageUSBdown = QDir::currentPath() + PNG_RELATIVE_PATH +QString("USBgray.png");
    }
    else
    {
        pathImageUSBup = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("USBgreen.png");
        pathImageUSBdown = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("USBgray.png");
    }

    if(ImageUSBup.load(pathImageUSBup))
    {
#ifdef KF_BGR_COLOR
        PixmapImageUSBup=QPixmap::fromImage(ImageUSBup.rgbSwapped());
#else
        PixmapImageUSBup=QPixmap::fromImage(ImageUSBup);
#endif
    }

    if(ImageUSBdown.load(pathImageUSBdown))
    {
#ifdef KF_BGR_COLOR
        PixmapImageUSBdown=QPixmap::fromImage(ImageUSBdown.rgbSwapped());
#else
        PixmapImageUSBdown=QPixmap::fromImage(ImageUSBdown);
#endif
    }


}

void KeyviaUpdataAndBackupWidget::setUsbUp()
{

    pBtnUSBstatus->setIcon(PixmapImageUSBup);

}

void KeyviaUpdataAndBackupWidget::setUsbDown()
{

    pBtnUSBstatus->setIcon(PixmapImageUSBdown);

}

void KeyviaUpdataAndBackupWidget::listBackupDir()
{

    bloadUpdataFolder=false;

    char DirNameTemp[32]="backup";
    memset(DirName,0,32);
    memcpy(DirName,DirNameTemp,32);

    listDirMessage();

}
void KeyviaUpdataAndBackupWidget::listUpdataDir()
{



    blistupdatefromupdata=true;
    bloadUpdataFolder=false;
    char DirNameTemp[32]="update";
    memset(DirName,0,32);
    memcpy(DirName,DirNameTemp,32);
    MPUFileListModel->removeRows(0,MPUFileListModel->rowCount());
    HMIFileListModel->removeRows(0,HMIFileListModel->rowCount());

    listDirMessage();

}

void KeyviaUpdataAndBackupWidget::listUpdataDirFromBackup()
{

    blistupdatefromupdata=false;
    bloadUpdataFolder=false;
    char DirNameTemp[32]="backup";
    char DirNameTemp2[32]="update";
    memset(DirName,0,32);
    memcpy(DirName,DirNameTemp,32);
    MPUFileListModel->removeRows(0,MPUFileListModel->rowCount());
    HMIFileListModel->removeRows(0,HMIFileListModel->rowCount());
    listDirMessage();
    memcpy(DirName,DirNameTemp2,6);

}

void KeyviaUpdataAndBackupWidget::listParaDir()
{

    bloadUpdataFolder=false;
    char DirNameTemp[32]="para";
    memset(DirName,0,32);
    memcpy(DirName,DirNameTemp,32);

    BackUpRefreshButton->setEnabled(false);
    BackUpFileListFromMPUModel->removeRows(0,BackUpFileListFromMPUModel->rowCount());
    BackUpFileListModel->removeRows(0,BackUpFileListModel->rowCount());

    listDirMessage();

    QTimer::singleShot(1000,this,SLOT(listMeasRcdDir()));


}

void KeyviaUpdataAndBackupWidget::listMeasRcdDir()
{


    bloadUpdataFolder=false;
    char DirNameTemp[32]="measrcd";
    memset(DirName,0,32);
    memcpy(DirName,DirNameTemp,32);
    listDirMessage();

    qDebug()<<"send measrcd";

    QTimer::singleShot(1000,this,SLOT(listIecDir()));

}
void KeyviaUpdataAndBackupWidget::listIecDir()
{
    bloadUpdataFolder=false;
    char DirNameTemp[32]="iec";
    memset(DirName,0,32);
    memcpy(DirName,DirNameTemp,32);
    listDirMessage();
}

void KeyviaUpdataAndBackupWidget::listDirMessage()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_LISTDIR;
    message.data.resize(32);
    memcpy(message.data.data(), DirName, 32);
    emit sendUPDTBCUPMessage(message);

}


bool KeyviaUpdataAndBackupWidget::creatHMILogXlsxFile()
{


    QFile file("/usr/updata/hmilog.xlsx");
    if(file.exists())
        file.remove();

    QFile file2("/usr/updata/hmilog.tar.gz");
    if(file2.exists())
        file2.remove();


    QXlsx::Document doc("/usr/updata/hmilog.xlsx");

    doc.write(1,1,"                "+tr("Time"));
    doc.write(1,2,"                      "+tr("Title"));
    doc.write(1,3,"                                                           "+tr("Details"));


    for(int i=0;i<HMILogFileMessageList.length();i++)
    {
        QDateTime dateTime;
        dateTime.setMSecsSinceEpoch(HMILogFileMessageList[i].Time);


        if(HMILogFileMessageList[i].Time!=0)
            doc.write(i+2,1,dateTime.date().toString("yyyy-MM-dd") + dateTime.time().toString(" hh:mm:ss"));
        else
            doc.write(i+2,1,tr("NULL"));

        QByteArray title;
        title.resize(64);
        memcpy(title.data(),&(HMILogFileMessageList[i].title),64);
        QString str(title);
        doc.write(i+2,2,str);

        QByteArray details;
        details.resize(2240);
        memcpy(details.data(),&(HMILogFileMessageList[i].details),2240);
        QString str2(details);

        doc.write(i+2,3,str2);

        m_pBackupProcessBar->setValue(0+60*i/HMILogFileMessageList.length());


        doc.setColumnWidth(i+1,1,20);
        doc.setColumnWidth(i+2,2,25);
        doc.setColumnWidth(i+3,3,200);

        QCoreApplication::processEvents(QEventLoop::AllEvents, 5);
    }


    QDateTime dateTime = QDateTime::currentDateTime();


    QString str=tr("Keyvia HMI Log")+dateTime.date().toString("yy-MM-dd") + dateTime.time().toString(" hh-mm-ss");

    doc.renameSheet("Sheet1",str);

    if(!doc.save())
        return false;

    QFile updatafilesh("/usr/updata/tarfile.sh");
    updatafilesh.open(QIODevice::WriteOnly);
    updatafilesh.write("cd /usr/updata\n");
    updatafilesh.write("tar -zcvf hmilog.tar.gz hmilog.xlsx\n");
    updatafilesh.close();

    QProcess::execute("sync");

    int ok=QProcess::execute("sh /usr/updata/tarfile.sh");

    if(ok!=0)
        return false;
    return true;

}

void KeyviaUpdataAndBackupWidget::sendOnykeyBackupMessage()
{




//   QString BacupNameSelect=BackupNameSelectFromMPU->text();

    QString BacupNameSelect=BackupNameSelectFromMPU->property("name").toString();

   if((BacupNameSelect==tr("Preparing hmibackup.tar.gz"))||(BacupNameSelect==tr("Saving hmibackup.tar.gz to USB"))||(BacupNameSelect==tr("Backup failed!")))
   {
       return;
   }
    if(BacupNameSelect=="")
    {
        NoteBox(tr(""),tr("Please select a file first"),this,QMessageBox::Information);
        return;
    }

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    pBtnBackUp->setEnabled(false);



    isUpdateTimeOutCount=0;
    emit hideButtonSignal();

    if(BacupNameSelect=="main.os")
    {
        char DirNameTemp[32]="main.os";
        memset(DirName,0,32);
        memcpy(DirName,DirNameTemp,32);
    }
    else if(BacupNameSelect=="hmibackup.tar.gz")
    {
#ifdef Q_OS_WIN
        return;
#endif
        BackupNameSelectFromMPU->setText(tr("Preparing hmibackup.tar.gz"));

        ParentProcessBarLabel->hide();
        m_pBackupProcessBar->setRange(0,30);
        m_pBackupProcessBar->show();
        ProcessBarCount=0;
        m_pBackupProcessBar->setValue(0);
        m_pBackupProcessBarTimer->start(400);


        ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
        ((KeyviaFrameBase*)(this->parentWidget()))->disableReleaseReturenKey=true;
        if(!creatHMIBackupFiles())
        {
            ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
            ((KeyviaFrameBase*)(this->parentWidget()))->disableReleaseReturenKey=false;
            BackupNameSelectFromMPU->setText(tr("Backup failed!"));
            return;
        }
        ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
        ((KeyviaFrameBase*)(this->parentWidget()))->disableReleaseReturenKey=false;

        QString fileName("hmibackup.tar.gz");
        TFileTransmitMessage fileParam;
        QByteArray array = fileName.toLatin1();
        memset(fileParam.fileName, 0, 32);
        memcpy(fileParam.fileName, array.data(), array.size());

        QFile backfile("/usr/updata/hmibackup.tar.gz");
        backfile.open(QIODevice::ReadOnly);
        QByteArray backTemp;
        backTemp= backfile.readAll();
        backfile.close();
        memcpy(DownloadFileData,backTemp.data(),backfile.size());

        WORD	wTmp = 0x55AA;
        for(int i=0; i < backTemp.size(); i++)
        {
            wTmp += DownloadFileData[i];
        }
        wTmp=~wTmp;


        fileParam.isDownload = true;
        fileParam.fileLength=backfile.size();
        fileParam.CRC=wTmp;

        emit setTransmitThreadStatus(true);
        qDebug()<<"";
        startUploadFile(fileParam);


        BackupNameSelectFromMPU->setText(tr("Saving hmibackup.tar.gz to USB"));
        m_pBackupProcessBarTimer->stop();
        m_pBackupProcessBar->setValue(0);

        QByteArray title;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+10,0,"",0));


        QByteArray log;
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+11,0,"",0));

        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


        return;
    }
    else if(BacupNameSelect=="hmilog.tar.gz")
    {

#ifdef Q_OS_WIN
        return;
#endif

        BackupNameSelectFromMPU->setText(tr("Preparing hmilog.tar.gz"));

        ParentProcessBarLabel->hide();
        m_pBackupProcessBar->setRange(0,30);
        m_pBackupProcessBar->show();
        ProcessBarCount=0;
        m_pBackupProcessBar->setValue(0);
        m_pBackupProcessBarTimer->start(400);


        ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
        ((KeyviaFrameBase*)(this->parentWidget()))->disableReleaseReturenKey=true;
        if(!creatHMILogXlsxFile())
        {
            ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
            ((KeyviaFrameBase*)(this->parentWidget()))->disableReleaseReturenKey=false;
            BackupNameSelectFromMPU->setText(tr("Backup hmilog failed!"));
            return;
        }
        ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
        ((KeyviaFrameBase*)(this->parentWidget()))->disableReleaseReturenKey=false;


        QDateTime dateTime=QDateTime::currentDateTime();


        QString fileName="hmilog"+dateTime.date().toString("yyMMdd") + dateTime.time().toString("hhmmss")+".tar.gz";


//        QString fileName("hmilog.tar.gz");
        TFileTransmitMessage fileParam;
        QByteArray array = fileName.toLatin1();
        memset(fileParam.fileName, 0, 32);
        memcpy(fileParam.fileName, array.data(), array.size());

        QFile backfile("/usr/updata/hmilog.tar.gz");
        backfile.open(QIODevice::ReadOnly);
        QByteArray backTemp;
        backTemp= backfile.readAll();
        backfile.close();
        memcpy(DownloadFileData,backTemp.data(),backfile.size());

        WORD	wTmp = 0x55AA;
        for(int i=0; i < backTemp.size(); i++)
        {
            wTmp += DownloadFileData[i];
        }
        wTmp=~wTmp;


        fileParam.isDownload = true;
        fileParam.fileLength=backfile.size();
        fileParam.CRC=wTmp;

        emit setTransmitThreadStatus(true);
        qDebug()<<"";
        startUploadFile(fileParam);


        BackupNameSelectFromMPU->setText(tr("Saving hmilog.tar.gz to USB"));
        m_pBackupProcessBarTimer->stop();
        m_pBackupProcessBar->setValue(0);


        QByteArray title;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+10,0,"",0));


        QByteArray log;
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+12,0,"",0));

        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


        return;
    }
    else if(BacupNameSelect=="relaydata.dar")
    {

        char DirNameTemp[32]="relaydata.dar";
        memset(DirName,0,32);
        memcpy(DirName,DirNameTemp,32);
    }
    else
    {
        QByteArray array = BacupNameSelect.toLatin1();
        memset(DirName,0,32);
        memcpy(DirName,array.data(), array.size());
    }


    TRXMessage message;
    message.type = 0;
    message.id = ID_ONEKEYBACKUPTOUSB;
    message.data[0]=3;
    message.data[1]=0;
    message.data.resize(34);
    memcpy(message.data.data()+2, DirName, 32);
    emit sendUPDTBCUPMessage(message);


    ParentProcessBarLabel->hide();
    m_pBackupProcessBar->setRange(0,30);
    m_pBackupProcessBar->show();
    ProcessBarCount=0;
    m_pBackupProcessBar->setValue(0);
    m_pBackupProcessBarTimer->start(200);



    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+10,0,"",0));


    QByteArray log;
    QByteArray str(DirName);
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+10,0,str,LOG_INDEX_BASE+16));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);



}
void KeyviaUpdataAndBackupWidget::HMIUpdataProcessBarTimerSlot()
{


    if(ProcessBarCount>3000)
    {
        emit showButtonSignal();
        HMIUpdataProcessBarLabel->setText(tr("Backup failed!"));
        HMIUpdataProcessBarLabel->show();
        m_pHMIUpdataProcessBar->hide();
        m_pHMIUpdataProcessBarTimer->stop();
        ProcessBarCount=0;
        return;
    }
    else
      ProcessBarCount++;

    if(m_pHMIUpdataProcessBar->value()<m_pHMIUpdataProcessBar->maximum()-1)
       m_pHMIUpdataProcessBar->setValue(m_pHMIUpdataProcessBar->value()+1);

}

void KeyviaUpdataAndBackupWidget::MPUUpdataProcessBarTimerSlot()
{

    if(ProcessBarCount>3000)
    {
        emit showButtonSignal();
        MPUUpdataProcessBarLabel->setText(tr("Backup failed!"));
        MPUUpdataProcessBarLabel->show();
        m_pMPUUpdataProcessBar->hide();
        m_pMPUUpdataProcessBarTimer->stop();
        ProcessBarCount=0;
        return;
    }
    else
      ProcessBarCount++;

    if(m_pMPUUpdataProcessBar->value()<m_pMPUUpdataProcessBar->maximum()-1)
    {
       m_pMPUUpdataProcessBar->setValue(m_pMPUUpdataProcessBar->value()+1);
    }

}

void KeyviaUpdataAndBackupWidget::ParentProcessBarTimerSlot()
{

    if(ProcessBarCount>3000)
    {
        emit showButtonSignal();
        ParentProcessBarLabel->setText(tr("Backup failed!"));
        ParentProcessBarLabel->show();
        m_pBackupProcessBar->hide();
        m_pBackupProcessBarTimer->stop();
        ProcessBarCount=0;
        return;
    }
    else
      ProcessBarCount++;

    if(m_pBackupProcessBar->value()<29)
       m_pBackupProcessBar->setValue(m_pBackupProcessBar->value()+1);

}
void KeyviaUpdataAndBackupWidget::sendSaveWaveLogToUSBMessage()
{

    isUpdateTimeOutCount=0;
    TRXMessage message;
    char fileName[32]="a.log";
    message.type = 0;
    message.id = ID_SAVEWAVELOGTOUSB;
    message.data[0]=3;
    message.data[1]=0;
    message.data.resize(34);
    memset(message.data.data()+2,0,32);
    memcpy(message.data.data()+2, fileName, 32);
    emit sendUPDTBCUPMessage(message);

}

void KeyviaUpdataAndBackupWidget::sendUpdataToUSBMessage()
{



    if(UpdataFileName=="")
    {
     NoteBox(QString(""),tr("Please select a file first"),this,QMessageBox::Information);
     return;
    }

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    pBtnMPUUpdata->setEnabled(false);
    isUpdateTimeOutCount=0;
    emit hideButtonSignal();
    TRXMessage message;
    QByteArray array = UpdataFileName.toLatin1();
    message.type = 0;
    message.id = ID_UPDATAFROMUSB;
    message.data.resize(66);
    message.data[0]=3;
    message.data[1]=0;
    memset(message.data.data()+2,0,32);
    memcpy(message.data.data()+2, array.data(), array.size());

    QByteArray log;
    if(blistupdatefromupdata)
    {

      char folderName[32]="update";
      memcpy(message.data.data()+34, folderName, 32);

      log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+14,0,"Update",0));
      log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+5,0,UpdataFileName.toLatin1(),0));


//      log.append(tr("Folder:")+"Update\n"+tr("File:")+UpdataFileName);
    }
    else
    {
        char folderName[32]="backup";
        memcpy(message.data.data()+34, folderName, 32);

        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+14,0,"Backup",0));
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+5,0,UpdataFileName.toLatin1(),0));

//        log.append(tr("Folder:")+"Backup\n"+tr("File:")+UpdataFileName);
    }


    emit sendUPDTBCUPMessage(message);
    int dotcut=UpdataFileName.indexOf(".");
    if(UpdataFileName.right(UpdataFileName.length()-dotcut-1)=="os")
    {
        MPUUpdataProcessBarLabel->hide();
        m_pMPUUpdataProcessBar->setRange(0,400);
        m_pMPUUpdataProcessBar->setValue(0);
        m_pMPUUpdataProcessBar->show();
        m_pMPUUpdataProcessBarTimer->start(500);
    }

   else if(UpdataFileName.right(UpdataFileName.length()-dotcut-1)=="bin")
    {
        MPUUpdataProcessBarLabel->hide();
        m_pMPUUpdataProcessBar->setRange(0,380);
        m_pMPUUpdataProcessBar->setValue(0);
        m_pMPUUpdataProcessBar->show();
        m_pMPUUpdataProcessBarTimer->start(500);
    }
    else if(UpdataFileName.right(UpdataFileName.length()-dotcut-1)=="dar")
     {
         MPUUpdataProcessBarLabel->hide();
         m_pMPUUpdataProcessBar->setRange(0,6);
         m_pMPUUpdataProcessBar->setValue(0);
         m_pMPUUpdataProcessBar->show();
         m_pMPUUpdataProcessBarTimer->start(500);
     }

    else
    {
        MPUUpdataProcessBarLabel->hide();
        m_pMPUUpdataProcessBar->setRange(0,30);
        m_pMPUUpdataProcessBar->setValue(0);
        m_pMPUUpdataProcessBar->show();
        m_pMPUUpdataProcessBarTimer->start(500);
    }


    ProcessBarCount=0;
    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+13,0,"",0));
    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

}

void  KeyviaUpdataAndBackupWidget::loadHmiUpdataFiles()
{

    if(UpdataFileName=="")
    {
        NoteBox(QString(""),tr("Please select a file first"),this,QMessageBox::Information);
        return;
    }

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    pBtnHMIUpdata->setEnabled(false);
    isUpdateTimeOutCount=0;
    retryCount=0;
    emit hideButtonSignal();

    QFileInfo HmiUpdataFileName(UpdataFileName);
    if(HmiUpdataFileName.suffix()=="hmibin")
    {
       if(HMI_VERSION_NUMBER<78)
       {
           QString setStyleSheetstr;
#ifdef Q_OS_LINUX
            setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200);}";
#else
            setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80);}";
#endif

           QString messagestr;
           messagestr=tr("HMI     :")+QString::number(HMI_VERSION_NUMBER)+tr("\nRequired: 1.21.0078")+tr("\nPlease Upgrade HMI");
           QMessageBox message;

           ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);

           message.setText(messagestr);
           message.setIcon(QMessageBox::Warning);
           message.removeButton(message.button(QMessageBox::Close));
           message.removeButton(message.button(QMessageBox::Ok));
           message.addButton(QMessageBox::Close);
           message.setButtonText(QMessageBox::Close,tr("Close"));
           message.setStyleSheet(setStyleSheetstr);
           message.exec();
           return;
       }

       if(blistupdatefromupdata)
       {
           QByteArray title;
           title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+15,0,"",0));

           QByteArray log;
           log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+14,0,"Update",0));
           log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+5,0,UpdataFileName.toLatin1(),0));


           emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
       }
       else
       {
           QByteArray title;
           title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+15,0,"",0));

           QByteArray log;
           log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+14,0,"Backup",0));
           log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+5,0,UpdataFileName.toLatin1(),0));

           emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
       }
       creatLocalCheckFile();

       return;
    }


    TFileTransmitMessage fileParam;
    memset(fileParam.fileName, 0, 32);

    QByteArray array = UpdataFileName.toLatin1();
    int dotcut=UpdataFileName.indexOf(".");
    QString  suffixtmp=UpdataFileName.right(UpdataFileName.length()-dotcut);

    if(blistupdatefromupdata)
    {
        QByteArray array = UpdataFileName.toLatin1();
        memcpy(fileParam.fileName, array.data(), array.size());


        QByteArray title;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+15,0,"",0));

        QByteArray log;
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+14,0,"Update",0));
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+5,0,UpdataFileName.toLatin1(),0));

        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
    }

    else
    {
        if((suffixtmp==".tar.gz")||(suffixtmp==".hmibin"))
        {
           array.resize(array.size()+1);
           array[array.size()-1]='1';
        }
        memcpy(fileParam.fileName, array.data(), array.size());

        QByteArray title;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+15,0,"",0));

        QByteArray log;
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+14,0,"Backup",0));
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+5,0,UpdataFileName.toLatin1(),0));


        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    }


    fileParam.isDownload = false;
    ProcessBarCount=0;

    if((suffixtmp==".tar.gz")||(suffixtmp==".tar.gz1"))
        emit setTransmitThreadStatus(true,true);
    else
        emit setTransmitThreadStatus(true);

    emit setUpdataDownloadFilefromUSBStatus(true);
    qDebug()<<"";
    emit startUploadFile(fileParam);

    HMIUpdataProcessBarLabel->hide();
    m_pHMIUpdataProcessBar->show();

}

void  KeyviaUpdataAndBackupWidget::receiveUPDTBCUPMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;




    QByteArray data = message.data;

    if(message.id==ID_WRITEFILE)
    {
        BYTE wFrameLen = MAKEWORD(data[1], data[2]);
        BYTE OpType=data[14];

        if((0x3F == data[11]) && (0x34 == wFrameLen) && (0x4 == data[13]))
        {
            pBtnBackUp->setEnabled(true);

            if((int)OpType!=0)
            {
                ParentProcessBarLabel->hide();
                m_pBackupProcessBar->hide();
                m_pBackupProcessBarTimer->stop();
                showErr(OpType);
//                BackupNameSelectFromMPU->setText(tr("NULL"));
                BackupNameSelectFromMPU->setText("");
                return;
            }
            ParentProcessBarLabel->setText(tr("Backup successful"));

            listDirMessage();

            ParentProcessBarLabel->show();
            m_pBackupProcessBar->hide();
            m_pBackupProcessBarTimer->stop();
            ProcessBarCount=0;

//            BackupNameSelectFromMPU->setText(tr("NULL"));
            BackupNameSelectFromMPU->setText("");
        }



    }
    if(message.id==ID_ONEKEYBACKUPTOUSB)
    {
        BYTE OpType=data[14];
        ParentProcessBarLabel->setText(tr("Backup successful"));
        ParentProcessBarLabel->show();

        pBtnBackUp->setEnabled(true);

        m_pBackupProcessBar->hide();
        m_pBackupProcessBarTimer->stop();
        ProcessBarCount=0;

        char DirNameTemp[32]="backup";
        memset(DirName,0,32);
        memcpy(DirName,DirNameTemp,32);
        listDirMessage();

//        BackupNameSelectFromMPU->setText(tr("NULL"));

        if((int)OpType!=0)
        {
            ParentProcessBarLabel->hide();
            m_pBackupProcessBar->hide();
            m_pBackupProcessBarTimer->stop();
            showErr(OpType);
            return;
        }
    }
    if(message.id==ID_UPDATAFROMUSB)
    {
        pBtnMPUUpdata->setEnabled(true);
        pBtnHMIUpdata->setEnabled(true);
        BYTE OpType=data[14];
        if((int)OpType!=0)
        {
            MPUUpdataProcessBarLabel->hide();
            m_pMPUUpdataProcessBar->hide();
            m_pMPUUpdataProcessBarTimer->stop();

            HMIUpdataProcessBarLabel->hide();
            m_pHMIUpdataProcessBar->hide();
            m_pHMIUpdataProcessBarTimer->stop();
            showErr(OpType);
            return;
        }
        else
        {
            int dotcut=UpdataFileName.indexOf(".");
            QString  suffixtmp=UpdataFileName.right(UpdataFileName.length()-dotcut);



            if((suffixtmp==".os")
                    ||(suffixtmp==".DAR")
                    ||(suffixtmp==".bin")
                    ||(suffixtmp==".dbbhs")
                    ||(suffixtmp==".bhs")
                    ||(suffixtmp==".ccd")
                    ||(suffixtmp==".cid")
                    ||(suffixtmp==".xml")
                 // ||(suffixtmp==".plc")
                    ||(suffixtmp==".ini")
                    ||(suffixtmp==".txt")
                    ||(suffixtmp==".lic")
                    ||(suffixtmp==".dar"))
            {
                m_pMPUUpdataProcessBar->hide();
                m_pMPUUpdataProcessBarTimer->stop();
                MPUUpdataProcessBarLabel->setText(tr("Updata Successful,Please Restart Manually"));
                MPUUpdataProcessBarLabel->show();

            }
            else if(suffixtmp==".plc")
            {

                m_pMPUUpdataProcessBar->hide();
                m_pMPUUpdataProcessBarTimer->stop();
                MPUUpdataProcessBarLabel->setText(tr("Updata Successful"));
                MPUUpdataProcessBarLabel->show();
            }
            else
            {
                m_pHMIUpdataProcessBar->hide();
                m_pHMIUpdataProcessBarTimer->stop();
                HMIUpdataProcessBarLabel->setText(tr("Updata Successful"));
                HMIUpdataProcessBarLabel->show();
            }
        }
    }

    if(message.id==ID_LISTDIR)
    {



        if(QString(DirName)=="para")
        {
            if((int)data[12]!=7)
                return;
            BYTE Start = data[13];
            BYTE Count = data[14];
            char cFileName[BYTESPERNAME+1];
            char Suffix[BYTESPERNAME+1];
            int  rouCount=0;
#ifdef Q_OS_LINUX
            int n=4;
#else
            int n=1;
#endif

            if((int)Start==0)
            {

               BackUpFileListFromMPUModel->removeRows(0,BackUpFileListFromMPUModel->rowCount());
               QModelIndex s;
               QString str="main.os";

               rouCount=BackUpFileListFromMPUModel->rowCount();
               BackUpFileListFromMPUModel->insertRow(rouCount);
               s = BackUpFileListFromMPUModel->index(rouCount,0,QModelIndex());
               BackUpFileListFromMPUModel->setData(s,1);
               s = BackUpFileListFromMPUModel->index(rouCount,1,QModelIndex());
               BackUpFileListFromMPUModel->setData(s,str);
               BackUpFileListFromMPUGroupTableWidget->setRowHeight(0,50);
               BackUpFileListFromMPUModel->item(rouCount,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
#ifdef Q_OS_LINUX
               str="hmibackup.tar.gz";
               rouCount=BackUpFileListFromMPUModel->rowCount();
               BackUpFileListFromMPUModel->insertRow(rouCount);
               s = BackUpFileListFromMPUModel->index(rouCount,0,QModelIndex());
               BackUpFileListFromMPUModel->setData(s,2);
               s = BackUpFileListFromMPUModel->index(rouCount,1,QModelIndex());
               BackUpFileListFromMPUModel->setData(s,str);
               BackUpFileListFromMPUGroupTableWidget->setRowHeight(rouCount,60);
               BackUpFileListFromMPUModel->item(rouCount,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

               str="hmilog.tar.gz";
               rouCount=BackUpFileListFromMPUModel->rowCount();
               BackUpFileListFromMPUModel->insertRow(rouCount);
               s = BackUpFileListFromMPUModel->index(rouCount,0,QModelIndex());
               BackUpFileListFromMPUModel->setData(s,2);
               s = BackUpFileListFromMPUModel->index(rouCount,1,QModelIndex());
               BackUpFileListFromMPUModel->setData(s,str);
               BackUpFileListFromMPUGroupTableWidget->setRowHeight(rouCount,60);
               BackUpFileListFromMPUModel->item(rouCount,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
#endif
               str="relaydata.dar";
               rouCount=BackUpFileListFromMPUModel->rowCount();
               BackUpFileListFromMPUModel->insertRow(rouCount);
               s = BackUpFileListFromMPUModel->index(rouCount,0,QModelIndex());
               BackUpFileListFromMPUModel->setData(s,2);
               s = BackUpFileListFromMPUModel->index(rouCount,1,QModelIndex());
               BackUpFileListFromMPUModel->setData(s,str);
               BackUpFileListFromMPUGroupTableWidget->setRowHeight(rouCount,60);
               BackUpFileListFromMPUModel->item(rouCount,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
            }
            else
               n=BackUpFileListFromMPUModel->rowCount();



            if(message.data.length()!=Count*BYTESPERNAME+15+1)
            {
               NoteBox(QString(""),tr("Message Error"),this,QMessageBox::Information);
               return;
            }
            
            for(int i=0;i<Count;i++)
            {

                memset(cFileName,0,BYTESPERNAME+1);
                memset(Suffix,0,BYTESPERNAME+1);
                memcpy(cFileName,message.data.data()+i*BYTESPERNAME+15,BYTESPERNAME);

                for(int j=0;j<BYTESPERNAME;j++)
                {
                    if((int)data[i*BYTESPERNAME+15+j]==46)
                    {
                            QModelIndex s;
                            QString str=QString(cFileName);

                            if(str=="relaydata.dar")
                                continue;

                            BackUpFileListFromMPUModel->insertRow(n);
                            s = BackUpFileListFromMPUModel->index(n,0,QModelIndex());
                            BackUpFileListFromMPUModel->setData(s,n+1);
                            s = BackUpFileListFromMPUModel->index(n,1,QModelIndex());
                            BackUpFileListFromMPUModel->setData(s,str);
                            BackUpFileListFromMPUGroupTableWidget->setRowHeight(n,50);
                            BackUpFileListFromMPUModel->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
                            n++;
                            break;

                    }
                }
            }


        }

        if(QString(DirName)=="iec")
        {
            if((int)data[12]!=7)
                return;
            BYTE Start = data[13];

            BYTE Count = data[14];
            char cFileName[BYTESPERNAME+1];
            char Suffix[BYTESPERNAME+1];
            int n=1;
            if((int)Start==0)
            {
                n=BackUpFileListFromMPUModel->rowCount();
            }
            else if((int)Start!=0)
               n=BackUpFileListFromMPUModel->rowCount();

            if(message.data.length()!=Count*BYTESPERNAME+15+1)
            {
               NoteBox(QString(""),tr("Message Error"),this,QMessageBox::Information);
               return;
            }

            for(int i=0;i<Count;i++)
            {

                memset(cFileName,0,BYTESPERNAME+1);
                memset(Suffix,0,BYTESPERNAME+1);
                memcpy(cFileName,message.data.data()+i*BYTESPERNAME+15,BYTESPERNAME);

                for(int j=0;j<BYTESPERNAME;j++)
                {
                    if((int)data[i*BYTESPERNAME+15+j]==46)
                    {
                            QModelIndex s;
                            QString str=QString(cFileName);

                            if(str=="relaydata.dar")
                                continue;

                            BackUpFileListFromMPUModel->insertRow(n);
                            s = BackUpFileListFromMPUModel->index(n,0,QModelIndex());
                            BackUpFileListFromMPUModel->setData(s,n+1);
                            s = BackUpFileListFromMPUModel->index(n,1,QModelIndex());
                            BackUpFileListFromMPUModel->setData(s,str);
                            BackUpFileListFromMPUGroupTableWidget->setRowHeight(n,50);
                            BackUpFileListFromMPUModel->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
                            n++;
                            break;

                    }
                }
            }
            QTimer::singleShot(1,this,SLOT(listBackupDir()));
            setBackUpRefreshButtonTimer->start(5000);
        }

qDebug()<<QString(DirName);

        if(QString(DirName)=="measrcd")
        {
            if((int)data[12]!=7)
                return;
            BYTE Start = data[13];

            BYTE Count = data[14];
            char cFileName[BYTESPERNAME+1];
            char Suffix[BYTESPERNAME+1];
            int n=1;
            if((int)Start==0)
            {
                n=BackUpFileListFromMPUModel->rowCount();
            }
            else if((int)Start!=0)
               n=BackUpFileListFromMPUModel->rowCount();

            if(message.data.length()!=Count*BYTESPERNAME+15+1)
            {
               NoteBox(QString(""),tr("Message Error"),this,QMessageBox::Information);
               return;
            }

            qDebug()<<"measrcd";

            for(int i=0;i<Count;i++)
            {

                memset(cFileName,0,BYTESPERNAME+1);
                memset(Suffix,0,BYTESPERNAME+1);
                memcpy(cFileName,message.data.data()+i*BYTESPERNAME+15,BYTESPERNAME);

                for(int j=0;j<BYTESPERNAME;j++)
                {
                    if((int)data[i*BYTESPERNAME+15+j]==46)
                    {
                            QModelIndex s;
                            QString str=QString(cFileName);

                            if(str=="relaydata.dar")
                                continue;

                            BackUpFileListFromMPUModel->insertRow(n);
                            s = BackUpFileListFromMPUModel->index(n,0,QModelIndex());
                            BackUpFileListFromMPUModel->setData(s,n+1);
                            s = BackUpFileListFromMPUModel->index(n,1,QModelIndex());
                            BackUpFileListFromMPUModel->setData(s,str);
                            BackUpFileListFromMPUGroupTableWidget->setRowHeight(n,50);
                            BackUpFileListFromMPUModel->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
                            n++;
                            break;

                    }
                }
            }
            //QTimer::singleShot(1,this,SLOT(listBackupDir()));
           // setBackUpRefreshButtonTimer->start(5000);
        }

        if(QString(DirName)=="update")
        {
            if((int)data[12]!=7)
                return;
            BYTE Start = data[13];
            BYTE Count = data[14];


            char cFileName[BYTESPERNAME+1];
            char Suffix[BYTESPERNAME+1];
            if((int)Start==0)
            {
                for(int i=0;i<MPUFileListModel->rowCount();i++)
                    MPUFileListModel->removeRows(0,MPUFileListModel->rowCount());
                for(int i=0;i<HMIFileListModel->rowCount();i++)
                    HMIFileListModel->removeRows(0,HMIFileListModel->rowCount());
            }
            int n1=MPUFileListModel->rowCount();
            int n2=HMIFileListModel->rowCount();

            if(message.data.length()!=Count*BYTESPERNAME+15+1)
            {
               NoteBox(QString(""),tr("Message Error"),this,QMessageBox::Information);
               return;
            }

            for(int i=0;i<Count;i++)
            {
                memset(cFileName,0,BYTESPERNAME+1);
                memset(Suffix,0,BYTESPERNAME+1);
                memcpy(cFileName,message.data.data()+i*BYTESPERNAME+15,BYTESPERNAME);
                QString str=QString(cFileName);

                for(int j=0;j<BYTESPERNAME;j++)
                {
                    if((int)data[i*BYTESPERNAME+15+j]==46)
                    {
                        memcpy(Suffix,message.data.data()+i*BYTESPERNAME+15+j,BYTESPERNAME+1-j-1);

                        int filetype=0;
                        filetype=fileFilter(Suffix);

                        if(filetype==1)
                        {
                            QModelIndex s;
                           QString str=QString(cFileName);

                            MPUFileListModel->insertRow(n1);
                            s = MPUFileListModel->index(n1,0,QModelIndex());
                            MPUFileListModel->setData(s,n1+1);
                            s = MPUFileListModel->index(n1,1,QModelIndex());
                            MPUFileListModel->setData(s,str);
                            MPUFileListGroupTableWidget->setRowHeight(n1,50);
                            MPUFileListModel->item(n1,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
                            n1++;
                            break;
                        }

                        if(filetype==2)
                        {

                            QModelIndex s;
                            QString str=QString::fromUtf8(cFileName);

                            HMIFileListModel->insertRow(n2);
                            s = HMIFileListModel->index(n2,0,QModelIndex());
                            HMIFileListModel->setData(s,n2+1);
                            s = HMIFileListModel->index(n2,1,QModelIndex());
                            HMIFileListModel->setData(s,str);
                            HMIFileListGroupTableWidget->setRowHeight(n2,50);
                            HMIFileListModel->item(n2,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
                            n2++;
                            break;
                        }

                    }
                }
            }
        }
        if(QString(DirName)=="backup")
        {

            if((int)data[12]!=7)
                return;

            BYTE Start = data[13];

            BYTE Count = data[14];
            char cFileName[BYTESPERNAME+1];
            char Suffix[BYTESPERNAME+1];
            int n=(int)Start;

            if((int)Start==0)
            {
                BackUpFileListModel->removeRows(0,BackUpFileListModel->rowCount());
            }

            if(message.data.length()!=Count*BYTESPERNAME+15+1)
            {
               NoteBox(QString(""),tr("Message Error"),this,QMessageBox::Information);
               return;
            }

            for(int i=0;i<Count;i++)
            {
                memset(cFileName,0,BYTESPERNAME+1);
                memset(Suffix,0,BYTESPERNAME+1);
                memcpy(cFileName,message.data.data()+i*BYTESPERNAME+15,BYTESPERNAME);
                QString str=QString(cFileName);

                for(int j=0;j<BYTESPERNAME;j++)
                {
                    if((int)data[i*BYTESPERNAME+15+j]==46)
                    {
                        QModelIndex s;
                        QString str=QString(cFileName);

                        BackUpFileListModel->insertRow(n);
                        s = BackUpFileListModel->index(n,0,QModelIndex());
                        BackUpFileListModel->setData(s,n+1);
                        s = BackUpFileListModel->index(n,1,QModelIndex());
                        BackUpFileListModel->setData(s,str.toUtf8());
                        BackUpFileListGroupTableWidget->setRowHeight(n,50);
                        BackUpFileListModel->item(n,1)->setFlags(Qt::ItemIsEnabled);
                        n++;
                        break;
                    }
                }
            }

           BackUpRefreshButton->setEnabled(true);
           setBackUpRefreshButtonTimer->stop();

        }
    }

}

void KeyviaUpdataAndBackupWidget::setBackUpRefreshButtonEnable()
{

    BackUpRefreshButton->setEnabled(true);
    setBackUpRefreshButtonTimer->stop();


}

void KeyviaUpdataAndBackupWidget::showErr(BYTE OpType)
{


        MPURefreshButton->setEnabled(true);
        MPURefreshButton2->setEnabled(true);
        pBtnHMIUpdata->setEnabled(true);
        pBtnMPUUpdata->setEnabled(true);
        pBtnBackUp->setEnabled(true);
        BackUpRefreshButton->setEnabled(true);


    switch (OpType) {
    case 1:
        NoteBox(QString(""),tr("File length exception"),this,QMessageBox::Information);
        break;
    case 2:
        NoteBox(QString(""),tr("Memory allocation exception"),this,QMessageBox::Information);
        break;
    case 3:
        NoteBox(QString(""),tr("File read exception"),this,QMessageBox::Information);
        break;
    case 4:
        NoteBox(QString(""),tr("File Writing to USB Exception"),this,QMessageBox::Information);
        break;
    case 5:
        NoteBox(QString(""),tr("File transfer timeout interruption"),this,QMessageBox::Information);
        break;
    case 6:
        NoteBox(QString(""),tr("File Check Error"),this,QMessageBox::Information);
        break;
    case 7:
        NoteBox(QString(""),tr("Forced interruption"),this,QMessageBox::Information);
        break;
    case 8:
        NoteBox(QString(""),tr("USB disk not inserted"),this,QMessageBox::Information);
        break;
    default:
        break;
    }


}

int KeyviaUpdataAndBackupWidget::fileFilter(char *Suffix)
{

    QString suffixtmp=QString(Suffix);


    if((suffixtmp==".os")
            ||(suffixtmp==".DAR")
            ||(suffixtmp==".bin")
            ||(suffixtmp==".dbbhs")
        //  ||(suffixtmp==".bhs")
            ||(suffixtmp==".ccd")
            ||(suffixtmp==".cid")
            ||(suffixtmp==".xml")
            ||(suffixtmp==".plc")
            ||(suffixtmp==".ini")
            ||(suffixtmp==".txt")
            ||(suffixtmp==".lic")
            ||(suffixtmp==".dar"))
    {
        return 1;
    }

    if((suffixtmp==".tar.gz")
            ||(suffixtmp==".hmibin"))
    {
        return 2;
    }


    return 0;
}



bool KeyviaUpdataAndBackupWidget::creatLocalCheckFile()
{

//     delete LocalTree if exists

    QFile LocalTree("/usr/updata/LocalTree");
    if(LocalTree.exists())
    {
        LocalTree.remove();
    }

    //iTimeShowMimic=-1;

//get number of folders for ProgressBar

    QFile upgradesh("/usr/local/upgrade.sh");
    if(upgradesh.exists())
        upgradesh.remove();
    QFile updatafilesh("/usr/local/updatafile.sh");
    if(updatafilesh.exists())
        updatafilesh.remove();

    if(FindFile(localPath)==-1)
    {
        return false;
    }

    m_pParentProcessBar->setRange(0,100);
    m_pParentProcessBar->setValue(1);
    m_pParentProcessBar->setVisible(true);

    m_pChildProcessBar->setRange(0,progressbarcount);
    m_pChildProcessBar->setMinimum(0);
    m_pChildProcessBar->setMaximum(progressbarcount);
    m_pChildProcessBar->setVisible(true);

    // init ProgressBar
    m_pParentProcessBar->setValue(1);

    bHaveDCP3File=false;


    //     1~sync working partation to backup partation ,2~creat LocalTree

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    ((KeyviaFrameBase*)(this->parentWidget()))->disableReleaseReturenKey=true;
    if(syncFile(localPath)==-1)
    {
        ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
        ((KeyviaFrameBase*)(this->parentWidget()))->disableReleaseReturenKey=false;
        return false;
    }
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
    ((KeyviaFrameBase*)(this->parentWidget()))->disableReleaseReturenKey=false;

    m_pParentProcessBar->setValue(10);

    sentGettingHmibinFileInfoSignalToMPU();



    return true;
}

int KeyviaUpdataAndBackupWidget::FindFile(const QString& filePath)
{




        QDir dir(filePath);
        if (!dir.exists())
        {
            return -1;
        }
        dir.setFilter(QDir::Dirs|QDir::Files|QDir::NoDotAndDotDot);
        dir.setSorting(QDir::DirsFirst);
        QFileInfoList list = dir.entryInfoList();
        if(list.size()< 1 )
        {
            return -1;
        }
        int i=0;
        do{
            QFileInfo fileInfo = list.at(i);
            bool bisDir = fileInfo.isDir();
            if(bisDir)
            {
                progressbarcount++;
                FindFile(fileInfo.filePath());
            }
            i++;
        }while(i < list.size());




        return i;

}




int KeyviaUpdataAndBackupWidget::syncFile(const QString& filePath)
{


//synic file from working partition to backup partition
    QDir dir(filePath);
    if (!dir.exists()) {
        return -1;
    }
    dir.setFilter(QDir::Dirs|QDir::Files|QDir::NoDotAndDotDot);
    dir.setSorting(QDir::DirsFirst);
    QFileInfoList list = dir.entryInfoList();
    if(list.size()< 1 ) {
        return -1;
    }
    int i=0;

//    qDebug()<<1;

    do{
        QFileInfo fileInfo = list.at(i);
        bool bisDir = fileInfo.isDir();
        if(bisDir) {
            syncFile(fileInfo.filePath());

        }
        else{
            QStringList currentFilelist;
            currentFilelist=fileInfo.filePath().split("/local/");
            QString fileSuffixInfo=fileInfo.suffix();

//            qDebug()<<2;


            if(fileSuffixInfo!="back")
            {
                QString synSrcPath=fileInfo.filePath();
                QString synDstPath=backupPath+currentFilelist[1];
                QFile synSrc(synSrcPath);
                QFile synDst(synDstPath);
                // case : file is not exists
                if(!synDst.exists())
                {
                    QStringList templist;
                    QString     tempname=fileInfo.fileName();
                    templist=synDstPath.split(tempname);

                    QDir tempDir(templist[0]);

                    if(!tempDir.exists())
                    {
                        tempDir.mkpath(templist[0]);
                    }


                    int first=synDstPath.lastIndexOf("/");
                    QString DstfloderName=synDstPath.left(first);
                    QDir Dstfloder(DstfloderName);
                    if(!Dstfloder.exists())
                        Dstfloder.mkpath(DstfloderName);

                    if(!QFile::copy(synSrcPath, synDstPath))
                    {
                        QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Sync When Copy File "+synDstPath+" err !", QMessageBox::Ok);

                        ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&messageb);

                        if(messageb.exec() == QMessageBox::Ok)
                        {
                            return false;
                        }

                        return false;
                    }

                }
                //case : file is exists
                //get md5
                synSrc.open(QIODevice::ReadOnly);
                synDst.open(QIODevice::ReadOnly);
                QByteArray baSrc = QCryptographicHash::hash(synSrc.readAll(), QCryptographicHash::Md5);
                QByteArray baDst = QCryptographicHash::hash(synDst.readAll(), QCryptographicHash::Md5);
                synSrc.close();
                synDst.close();

                QString SrcMD5=baSrc.toHex().constData();
                QString DstMD5=baDst.toHex().constData();

                QString MD5ofLocalFilepath;
                MD5ofLocalFilepath=SrcMD5+"\t/usr/updata/file/"+currentFilelist[1]+"\n";
                QFile LocalTree("/usr/updata/LocalTree");

                LocalTree.open(QIODevice::Append);
                LocalTree.write(MD5ofLocalFilepath.toLatin1());
                LocalTree.close();

                //check srcfile and dst file
                if(SrcMD5!=DstMD5)
                {
                    QString synDstBackPath=synDstPath+".back";
                    QFile synDstBack(synDstBackPath);

                    if(synDstBack.exists())
                    {
                        synDstBack.remove();
                    }

                    synDst.rename(synDstPath,synDstBackPath);

                    if(!QFile::copy(synSrcPath, synDstPath))
                    {
                        QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Sync When copy File to"+synDstPath+" err !", QMessageBox::Ok);
                        ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&messageb);

                        if(messageb.exec() == QMessageBox::Ok)
                        {

                            return false;
                        }

                        return false;
                    }


                    synSrc.open(QIODevice::ReadOnly);
                    synDst.open(QIODevice::ReadOnly);
                    QByteArray ba2Src = QCryptographicHash::hash(synSrc.readAll(), QCryptographicHash::Md5);
                    QByteArray ba2Dst = QCryptographicHash::hash(synDst.readAll(), QCryptographicHash::Md5);
                    synSrc.close();
                    synDst.close();

                    QString Src2MD5=ba2Src.toHex().constData();
                    QString Dst2MD5=ba2Dst.toHex().constData();
                    if(Src2MD5!=Dst2MD5)
                    {
                        QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Sync When check File "+synDstPath+" check err !", QMessageBox::Ok);
                        ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&messageb);

                        if(messageb.exec() == QMessageBox::Ok)
                        {
                            return false;
                        }
                        return false;
                    }
                }
            }
        }
        i++;

            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);

    } while(i < list.size());

    progressbarcurrent++;
    m_pChildProcessBar->setVisible(true);
    m_pChildProcessBar->setValue(progressbarcurrent);

    return i;
}

void KeyviaUpdataAndBackupWidget::sentGettingHmibinFileInfoSignalToMPU()
{


   qDebug()<<"sentGettingHmibinFileInfoSignalToMPU 1";

    TFileTransmitMessage fileParam;
    memset(fileParam.fileName, 0, 32);


    if(blistupdatefromupdata)
    {
    QByteArray array = UpdataFileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());
    }
    else
    {
        QByteArray array = UpdataFileName.toLatin1();
        int dotcut=UpdataFileName.indexOf(".");
        QString  suffixtmp=UpdataFileName.right(UpdataFileName.length()-dotcut);

        if(suffixtmp==".hmibin")
        {
           array.resize(array.size()+1);
           array[array.size()-1]='1';
        }
        qDebug()<<array;
        memcpy(fileParam.fileName, array.data(), array.size());
    }



    fileParam.res2=GETHMIBINFILEINFO;


    fileParam.isDownload = false;
    ProcessBarCount=0;


//    emit setTransmitThreadStatus(true);
//    emit setUpdataDownloadFilefromUSBStatus(true);
    emit startUploadFile(fileParam);
    qDebug()<<"";
    emit GettingHmibinFileInfoSignal(GETHMIBINFILEINFO,UpdataFileName,"Info");


}


bool KeyviaUpdataAndBackupWidget::getIncrementalFileList()
{


    QFile DstFileList("/usr/updata/UpdataTree");
    QFile SrcFileList("/usr/updata/UpdatatreeTemp");
    QFile comparedFileList("/usr/updata/LocalTree");
    QFile md5List("/usr/updata/md5");

    QStringList SrcFileListTemp;
    QStringList comparedFileListTemp;
    QStringList md5Temp;

    int SrcCount=0,DstCount=0,Md5Count=0;

    if(DstFileList.exists())
    {
        DstFileList.remove();
        DstFileList.setFileName("/usr/updata/UpdataTree");
    }
    else
    {
        DstFileList.setFileName("/usr/updata/UpdataTree");
    }
    if(!SrcFileList.exists())
        return false;
    if(!comparedFileList.exists())
        return false;
    if(!md5List.exists())
        return false;

    if(md5List.size()<60)
        return false;

    if(SrcFileList.isOpen())
        SrcFileList.close();

    if(comparedFileList.isOpen())
        comparedFileList.close();
    if(md5List.isOpen())
        md5List.close();

    md5List.open(QIODevice::ReadOnly);

    SrcFileList.open(QIODevice::ReadOnly);
    comparedFileList.open(QIODevice::ReadOnly);

    while(!SrcFileList.atEnd())
    {
        SrcFileListTemp.append(SrcFileList.readLine());
        SrcCount++;
    }
    while(!comparedFileList.atEnd())
    {
        comparedFileListTemp.append(comparedFileList.readLine());
        DstCount++;
    }
    while(!md5List.atEnd())
    {
        md5Temp.append(md5List.readLine());
        Md5Count++;
    }

    SrcFileList.close();
    comparedFileList.close();
    md5List.close();

    m_pChildProcessBar->setRange(0,SrcCount);
    m_pChildProcessBar->setMaximum(SrcCount);
    m_pChildProcessBar->setVisible(true);

    DstFileList.open(QIODevice::Append);
    for(int i=0;i<SrcCount;i++)
    {
        QString StringSrcTemp = SrcFileListTemp[i];
        QStringList StringSrcListTemp;
        StringSrcListTemp=StringSrcTemp.split("\t");
        QString SrcPath=(StringSrcListTemp[1].split("\n"))[0];
        
        QTime delayTime = QTime::currentTime().addMSecs(1);

        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }

        m_pChildProcessBar->setValue(i);

        bool fileishere=false;

        for(int j=0;j<DstCount;j++)
        {
            QString StringDstTemp = comparedFileListTemp[j];
            QStringList StringDstListTemp;
            StringDstListTemp=StringDstTemp.split("\t");
            QString DstPath=(StringDstListTemp[1].split("\n"))[0];


            if(SrcPath==DstPath)
            {
                fileishere=true;

                if(StringSrcListTemp[0]!=StringDstListTemp[0])
                {
                    QString tmp=StringSrcListTemp[0]+"\t"+SrcPath+"\n";
                    DstFileList.write(tmp.toLatin1());

                    for(int k=0;k<Md5Count;k++)
                    {
                        QString StringMd5Temp = md5Temp[k];
                        QStringList StringMd5ListTemp;
                        StringMd5ListTemp=StringMd5Temp.split("\t");


                        if(StringMd5ListTemp[0]==StringSrcListTemp[0])
                        {

                            QString filename=StringMd5ListTemp[0];

                            bool ishere=false;
                            for(int ii=0;ii<updatafilelist.length();ii++)
                            {
                                if(updatafilelist[ii].filename==filename)
                                {
                                    ishere=true;
                                    break;
                                }
                            }

                            if(!ishere)
                            {
                                QString start=StringMd5ListTemp[1];
                                QString end=StringMd5ListTemp[2];

                                filelistinfo fileinfo;
                                fileinfo.filename=filename;
                                fileinfo.start=start.toInt()+32+md5fileLength+UpdataTreelength;
                                fileinfo.end=end.toInt()+32+md5fileLength+UpdataTreelength;
                                updatafilelist.append(fileinfo);

                            }
                        }

                    }

                }
            }


        }

        if(!fileishere)
        {

            for(int k=0;k<Md5Count;k++)
            {
                QString StringMd5Temp = md5Temp[k];
                QStringList StringMd5ListTemp;
                StringMd5ListTemp=StringMd5Temp.split("\t");


                if(StringMd5ListTemp[0]==StringSrcListTemp[0])
                {

                    QString filename=StringMd5ListTemp[0];
                    QString start=StringMd5ListTemp[1];
                    QString end=StringMd5ListTemp[2];

                    filelistinfo fileinfo;
                    fileinfo.filename=filename;
                    fileinfo.start=start.toInt()+32+md5fileLength+UpdataTreelength;
                    fileinfo.end=end.toInt()+32+md5fileLength+UpdataTreelength;
                    updatafilelist.append(fileinfo);
                }
            }
            QString tmp=StringSrcListTemp[0]+"\t"+SrcPath+"\n";
            DstFileList.write(tmp.toLatin1());
        }
    }
    DstFileList.close();
    m_pParentProcessBar->setRange(0,updatafilelist.length()+50);
    m_pParentProcessBar->setValue((updatafilelist.length()+50)/5);

    return true;
}

bool KeyviaUpdataAndBackupWidget::creatHMIBackupFiles()
{



    QDir updatafolder("/usr/updata/file/");
    updatafolder.removeRecursively();
    updatafolder.mkpath("/usr/updata/file/");


    fileNameList.clear();
    QTime delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }
    QDir lcdinifolder("/usr/updata/file/config/");
    if(!lcdinifolder.mkpath("/usr/updata/file/config/"))
    {
        NoteBox(QString(""),tr("Make Path Error"),this,QMessageBox::Information);
        return false;
    }

    QFile lcdini("/usr/local/config/lcd.ini");
    if(!lcdini.copy("/usr/updata/file/config/lcd.ini"))
    {
        NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
        return false;
    }
    fileNameList.append("/usr/updata/file/config/lcd.ini");

    QDir laninifolder("/usr/updata/file/config/Lan");
    if(!laninifolder.mkpath("/usr/updata/file/config/Lan/"))
    {
        NoteBox(QString(""),tr("Make Path Error"),this,QMessageBox::Information);
        return false;
    }
    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }
    QFile lanini("/usr/local/config/Lan/language.ind");
    if(!lanini.copy("/usr/updata/file/config/Lan/language.ind"))
    {
        NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
        return false;
    }
    fileNameList.append("/usr/updata/file/config/Lan/language.ind");


    QFile qmFile(QString("/usr/local/config/Lan/lang_") + qByteArrayCurrentLanguage + ".qm");
    if(qmFile.copy("/usr/updata/file/config/Lan/lang_"+ qByteArrayCurrentLanguage + ".qm"))
    {
        fileNameList.append("/usr/updata/file/config/Lan/lang_"+ qByteArrayCurrentLanguage + ".qm");
    }

    QDir mimicfolder("/usr/updata/file/mimic/");
    if(!mimicfolder.mkpath("/usr/updata/file/mimic/"))
    {
        NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
        return false;
    }

    QFile mimic("/usr/local/mimic/currentUseMimic.ind");
    if(!mimic.copy("/usr/updata/file/mimic/currentUseMimic.ind"))
    {
        NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
        return false;
    }
    fileNameList.append("/usr/updata/file/mimic/currentUseMimic.ind");
    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }
    QFile keymimic("/usr/local/mimic/KeyMimic.ind");
    if(!keymimic.copy("/usr/updata/file/mimic/KeyMimic.ind"))
    {
        NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
        return false;
    }
    fileNameList.append("/usr/updata/file/mimic/KeyMimic.ind");

    QDir tslibfolder("/usr/updata/file/tslib1.7/etc/");
    if(!tslibfolder.mkpath("/usr/updata/file/tslib1.7/etc/"))
    {
        NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
        return false;
    }
    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }


    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }
    QFile updatatree("/usr/updata/UpdataTree");
    if(updatatree.exists())
    {
        updatatree.remove();
    }



    QDir updataMimicfolder("/usr/updata/file/mimic/"+strCurrentMimicName);
    updataMimicfolder.removeRecursively();
    if(!updataMimicfolder.mkpath("/usr/updata/file/mimic/"+strCurrentMimicName))
    {
        NoteBox(QString(""),tr("Make Path Error"),this,QMessageBox::Information);
        return false;
    }
    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }

    if(!copyDir("/usr/local/mimic/"+strCurrentMimicName,"/usr/updata/file/mimic/"+strCurrentMimicName, true))
    {
        NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
        return false;
    }

    QDir updatapublicfolder("/usr/local/mimic/public/");
    if(updatapublicfolder.exists())
    {
        QDir updatapublicfolder2("/usr/updata/file/mimic/public/");
        if(!updatapublicfolder2.exists())
            updatapublicfolder2.mkpath("/usr/updata/file/mimic/public/");

        if(!copyDir("/usr/local/mimic/public/","/usr/updata/file/mimic/public/", true))
        {
            NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
            return false;
        }
    }

    QDir updataprivatefolder("/usr/local/mimic/private/");
    if(updataprivatefolder.exists())
    {
        QDir updataprivatefolder2("/usr/updata/file/mimic/private/");
        if(!updataprivatefolder2.exists())
            updataprivatefolder2.mkpath("/usr/updata/file/mimic/private/");

        if(!copyDir("/usr/local/mimic/private/","/usr/updata/file/mimic/private/", true))
        {
            NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
            return false;
        }
    }


    QFile mimicPNG1("/usr/local/mimic/"+strCurrentMimicName+".PNG");
    if(mimicPNG1.exists())
    {
        if(!mimicPNG1.copy("/usr/updata/file/mimic/"+strCurrentMimicName+".PNG"))
        {
            NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
            return false;
        }
        fileNameList.append("/usr/updata/file/mimic/"+strCurrentMimicName+".PNG");
    }
    else
    {
        QFile mimicPNG2("/usr/local/mimic/"+strCurrentMimicName+".png");
        if(!mimicPNG2.copy("/usr/updata/file/mimic/"+strCurrentMimicName+".png"))
        {
            NoteBox(QString(""),tr("Copy File Error"),this,QMessageBox::Information);
            return false;
        }
        fileNameList.append("/usr/updata/file/mimic/"+strCurrentMimicName+".png");
    }



    QByteArray md5;
    updatatree.open(QIODevice::ReadWrite);

    for(int i=0;i<fileNameList.length();i++)
    {
        QFile file(fileNameList[i]);
        file.open(QIODevice::ReadOnly);
        QTime delayTime = QTime::currentTime().addMSecs(10);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
        }
        md5= QCryptographicHash::hash(file.readAll(), QCryptographicHash::Md5);
        file.close();
        updatatree.write(md5.toHex()+"\t"+fileNameList[i].toLatin1()+"\n");
    }

    updatatree.close();

    QProcess::execute("sync");

    QFile updatafile("/usr/updata/file/updatafile");
    updatafile.open(QIODevice::ReadWrite);
    updatafile.close();

    QFile updatafilesh("/usr/updata/tarfile.sh");
    updatafilesh.open(QIODevice::WriteOnly);
    updatafilesh.write("cd /usr/updata\n");
    updatafilesh.write("tar -zcvf hmibackup.tar.gz file UpdataTree\n");
    updatafilesh.close();

    QProcess::execute("sync");

    int ok=QProcess::execute("sh /usr/updata/tarfile.sh");

    if(ok!=0)
        return false;

    updatafilesh.remove();
    updatatree.remove();

    return true;

}

bool KeyviaUpdataAndBackupWidget::copyDir(const QString &source, const QString &destination, bool override)
{


    QDir directory(source);
    if (!directory.exists())
    {
        return false;
    }


    QString srcPath = QDir::toNativeSeparators(source);
    if (!srcPath.endsWith(QDir::separator()))
        srcPath += QDir::separator();
    QString dstPath = QDir::toNativeSeparators(destination);
    if (!dstPath.endsWith(QDir::separator()))
        dstPath += QDir::separator();


    bool error = false;
    QStringList fileNames = directory.entryList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden);
    for (QStringList::size_type i=0; i != fileNames.size(); ++i)
    {
        QString fileName = fileNames.at(i);
        QString srcFilePath = srcPath + fileName;
        QString dstFilePath = dstPath + fileName;
        QFileInfo fileInfo(srcFilePath);

        if(fileInfo.suffix()=="back")
            continue;
        if(fileInfo.suffix()=="bak")
            continue;

        QTime delayTime = QTime::currentTime().addMSecs(10);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
        }

        if (fileInfo.isFile() || fileInfo.isSymLink())
        {
            if (override)
            {
                QFile::setPermissions(dstFilePath, QFile::WriteOwner);
            }
            QFile::copy(srcFilePath, dstFilePath);
            fileNameList.append(dstFilePath);
        }
        else if (fileInfo.isDir())
        {
            QDir dstDir(dstFilePath);
            dstDir.mkpath(dstFilePath);
            if (!copyDir(srcFilePath, dstFilePath, override))
            {
                error = true;
            }
        }
    }



    return !error;
}

bool KeyviaUpdataAndBackupWidget::updataHMIFiles()
{


    QDir updatafolder("/usr/updata/file/");
    updatafolder.removeRecursively();
    updatafolder.mkpath("/usr/updata/file/");
    QFile UpdatatreeTempfile("/usr/updata/UpdataTree");

    UpdatatreeTempfile.open(QIODevice::ReadOnly);

    updatabarccount=0;
    while(!UpdatatreeTempfile.atEnd())
    {
        QString StringTemp = UpdatatreeTempfile.readLine();
        updatabarccount++;
    }
    UpdatatreeTempfile.close();

    UpdatatreeTempfile.open(QIODevice::ReadOnly);

    m_pChildProcessBar->setRange(0,updatabarccount); //设置进度条最小值和最大值(取值范围)
    m_pChildProcessBar->setMinimum(0); //设置进度条最小值
    m_pChildProcessBar->setMaximum(updatabarccount); //设置进度条最大值
    m_pChildProcessBar->setVisible(true);

    m_pParentProcessBar->setValue(75);

    int i=0;
    while(!UpdatatreeTempfile.atEnd())
    {
        i++;
        m_pChildProcessBar->setValue(i);
        QTime delayTime = QTime::currentTime().addMSecs(1);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }

        QString StringTemp =  UpdatatreeTempfile.readLine();
        QStringList StringFileListTemp=StringTemp.split("\t");
        QString SrcFileName="/usr/updata/tartempfolder/"+StringFileListTemp[0];
        QString DstNameTemp=(StringFileListTemp[1].split("\n"))[0];
        QStringList DstNameSplitTemp=DstNameTemp.split("/usr/updata/file");
        QString DstFileName="/usr/updata/file/"+DstNameSplitTemp[1];

        int first=DstFileName.lastIndexOf("/");
        QString DstfloderName=DstFileName.left(first);
        QDir Dstfloder(DstfloderName);
        if(!Dstfloder.exists())
            Dstfloder.mkpath(DstfloderName);

        if(!QFile::copy(SrcFileName, DstFileName))
        {
            QProcess::execute("sync");

            if(!QFile::copy(SrcFileName, DstFileName))
            {
                isUpdateTimeOutCount=0;
                QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Write File "+DstFileName+" err !"+SrcFileName, QMessageBox::Ok);
                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&messageb);
                if(messageb.exec() == QMessageBox::Ok)
                {
                    return false;
                }
                return false;
            }
        }
        else
        {
            KeyviaDebug()<<"updata successful"<<DstFileName;
        }
    }


    QFile upgradesh("/usr/updata/upgrade.sh");
    if(upgradesh.exists())
        upgradesh.remove();
    QFile updatafilesh("/usr/updata/updatafile.sh");
    if(updatafilesh.exists())
        updatafilesh.remove();
    QFile md5sh("/usr/updata/md5.sh");
    if(md5sh.exists())
        md5sh.remove();

    if(!QFile::copy("/usr/updata/file/updatafile.sh", "/usr/updata/updatafile.sh"))
    {
        KeyviaDebug()<<"copy updatafile.sh failed";
    }
    if(!QFile::copy("/usr/updata/file/upgrade.sh", "/usr/updata/upgrade.sh"))
    {
        KeyviaDebug()<<"copy updatafile.sh failed";
    }
    if(!QFile::copy("/usr/updata/file/md5.sh", "/usr/updata/md5.sh"))
    {
        KeyviaDebug()<<"copy md5.sh failed";
    }

    QProcess::execute("sync");
    QProcess::startDetached("sh /usr/updata/updatafile.sh");

    m_pParentProcessBar->setVisible(false);
    m_pChildProcessBar->setVisible(false);

    return true;
}
void KeyviaUpdataAndBackupWidget::setHMIProcessBarRange(int range)
{

    m_pHMIUpdataProcessBar->setRange(0,range);
    m_pBackupProcessBar->setRange(0,range);

}
void KeyviaUpdataAndBackupWidget::setHMIProcessBarValue(int value)
{

    m_pHMIUpdataProcessBar->setValue(value);
    m_pBackupProcessBar->setValue(value);

    isUpdateTimeOutCount=0;


}

void KeyviaUpdataAndBackupWidget::KeyviaUpdataFileSetValueSlot(int value1,int value2)
{

    m_pChildProcessBar->setValue(m_pChildProcessBar->maximum()-value2+value1);

}
void KeyviaUpdataAndBackupWidget::KeyviaUpdataFileSetRangeSlot(int value1,int value2)
{

    m_pChildProcessBar->setRange(0,value2-value1);

}

void KeyviaUpdataAndBackupWidget::setHideHmiProcessBar()
{

    pBtnMPUUpdata->setEnabled(true);
    pBtnHMIUpdata->setEnabled(true);

    emit showButtonSignal();
    m_pHMIUpdataProcessBar->hide();
    HMIUpdataProcessBarLabel->setText(tr("Transfer completed, please wait"));
    HMIUpdataProcessBarLabel->setWordWrap(true);
    HMIUpdataProcessBarLabel->show();



}

void KeyviaUpdataAndBackupWidget::setProgressBar()
{

    m_pChildProcessBar->setValue(m_updatatimer);
    if(m_updatatimer>99)
    {
        m_pChildProcessBar->setMinimum(0); //设置进度条最小值
        m_pChildProcessBar->setMaximum(0); //设置进度条最大值
    }
    else
    {
       m_updatatimer=m_updatatimer+1;
    }

}


bool KeyviaUpdataAndBackupWidget::eventFilter(QObject *obj, QEvent *event)
{

    if(
             obj == HMIFileListGroupTableWidget
            ||obj == MPUFileListGroupTableWidget
            ||obj == BackUpFileListGroupTableWidget
            ||obj == BackUpFileListFromMPUGroupTableWidget)
    {

        if(event->type() == QEvent::FocusIn)
        {
            bFocusInTable=true;
        }

        if(event->type() == QEvent::FocusAboutToChange)
        {
            if(HMIFileListGroupTableWidget->hasFocus())
            {
                MPUFileListGroupTableWidget->clearFocus();
                BackUpFileListGroupTableWidget->clearFocus();
                BackUpFileListFromMPUGroupTableWidget->clearFocus();

            }
            else if(MPUFileListGroupTableWidget->hasFocus())
            {
                HMIFileListGroupTableWidget->clearFocus();
                BackUpFileListGroupTableWidget->clearFocus();
                BackUpFileListFromMPUGroupTableWidget->clearFocus();

            }
            else if(BackUpFileListGroupTableWidget->hasFocus())
            {
                HMIFileListGroupTableWidget->clearFocus();
                MPUFileListGroupTableWidget->clearFocus();
                BackUpFileListFromMPUGroupTableWidget->clearFocus();

            }
            else if(BackUpFileListFromMPUGroupTableWidget->hasFocus())
            {
                HMIFileListGroupTableWidget->clearFocus();
                MPUFileListGroupTableWidget->clearFocus();
                BackUpFileListGroupTableWidget->clearFocus();
            }
        }

        if(event->type() == QEvent::KeyRelease)
        {
            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);
            if(key_event->key() == Qt::Key_Tab)
            {

                if(HMIFileListGroupTableWidget->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = HMIFileListModel->index(0,1,QModelIndex());
                        HMIFileListGroupTableWidget->setCurrentIndex(s);
                        HMIFileListGroupTableWidget->selectRow(HMIFileListGroupTableWidget->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInTable=false;
                        HMIFileListGroupTableWidget->clearSelection();
                        HMIRefreshButton->setFocus();
                        return true;
                    }
                    return true;
                }
                else if(MPUFileListGroupTableWidget->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = MPUFileListModel->index(0,1,QModelIndex());
                        MPUFileListGroupTableWidget->setCurrentIndex(s);
                        MPUFileListGroupTableWidget->selectRow(MPUFileListGroupTableWidget->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInTable=false;
                        MPUFileListGroupTableWidget->clearSelection();
                        MPURefreshButton->setFocus();
                        return true;
                    }
                    return true;
                }
                else if(BackUpFileListFromMPUGroupTableWidget->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = BackUpFileListFromMPUModel->index(0,1,QModelIndex());
                        BackUpFileListFromMPUGroupTableWidget->setCurrentIndex(s);
                        BackUpFileListFromMPUGroupTableWidget->selectRow(BackUpFileListFromMPUGroupTableWidget->currentIndex().row());
                        return true;
                    }else
                    {
                        bFocusInTable=false;
                        BackUpFileListFromMPUGroupTableWidget->clearSelection();

                        BackUpFileListGroupTableWidget->setFocus();
                        QModelIndex s;
                        s = BackUpFileListModel->index(0,1,QModelIndex());
                        BackUpFileListGroupTableWidget->setCurrentIndex(s);
                        BackUpFileListGroupTableWidget->selectRow(BackUpFileListGroupTableWidget->currentIndex().row());

                        return true;
                    }
                    return true;
                }
                else if(BackUpFileListGroupTableWidget->hasFocus())
                {

                        bFocusInTable=false;
                        BackUpFileListGroupTableWidget->clearSelection();
                        BackUpRefreshButton->setFocus();
                        return true;
                }
            }
        }

    }

        return QWidget::eventFilter(obj,event);
}
void KeyviaUpdataAndBackupWidget::keyReleaseEvent(QKeyEvent *event)
{


   switch (event->key())
   {
   case Qt::Key_ChannelUp:
   case Qt::Key_ChannelDown:
       break;
   case Qt::Key_Tab://数字键盘的Tab键

       break;
   case Qt::Key_Return://数字键盘的Enter键

   case Qt::Key_Enter://Enter键
      break;
   case Qt::Key_Left:
      break;
   case Qt::Key_Right:
      break;
   case Qt::Key_Up:
      break;
   case Qt::Key_Down:
      break;
   case Qt::Key_Stop:
      break;
   case Qt::Key_Open:
       break;

       default:
       break;
   }
   QWidget::keyReleaseEvent(event);

}

void  KeyviaUpdataAndBackupWidget::receiveKeyEvent(input_event ev)
{

    //捕获释放态
    if(ev.value != 0) return ;
    if(ev.type != 1) return;

    switch(ev.code)
    {
    case KEY_F1:

        break;
    case KEY_F2:

        break;
    case KEY_F3:

        break;
    case KEY_F4:

        break;
    case KEY_STOP:

        break;
    case KEY_OPEN:

        break;


    case KEY_CHANNELUP:

        break;
    case KEY_CHANNELDOWN:

        break;


    case KEY_LEFT:

        break;
    case KEY_RIGHT:

        break;
    case KEY_UP:

        break;
    case KEY_DOWN:

        break;
    case KEY_ENTER:
        break;

    case KEY_FRAMEBACK:

        break;
    case KEY_TAB:


        break;
    default:
        return;
    }


}

void  KeyviaUpdataAndBackupWidget::haveGetHmibinFileInfoSlot(int md5fileLengthFromMpu,int UpdataTreelengthFromMpu)
{



    md5fileLength=md5fileLengthFromMpu;
    UpdataTreelength=UpdataTreelengthFromMpu;
    bstartGetHmiMD5AndUpdatatree=true;

    filelistinfo fileinfo;
    fileinfo.filename="md5";
    fileinfo.start=32;
    fileinfo.end=32+md5fileLength+UpdataTreelength;
    updatafilelist.append(fileinfo);


    sendGetHmibinFileListSignaltoMPUSlot();


//   qDebug()<<"haveGetHmibinFileInfoSlot"<<bHaveGetFileFinish<<bstartGetHmiMD5AndUpdatatree;
}

void  KeyviaUpdataAndBackupWidget::sendGetHmibinFileListSignaltoMPUSlot()
{

    if(UpdateRetryCount>2)
    {
        NoteBox(QString(""),tr("Please check if the .hmibin file is damaged"),this,QMessageBox::Information);
        updatafilelist.clear();
        m_pChildProcessBar->hide();
        m_pParentProcessBar->hide();
        return;
    }

//    qDebug()<<"sendGetHmibinFileListSignaltoMPUSlot"<<updatafilelist.length()<<bHaveGetFileFinish<<bstartGetHmiMD5AndUpdatatree;

    if(updatafilelist.length()!=0)
    {
        if((bHaveGetFileFinish)&&(bstartGetHmiMD5AndUpdatatree))
        {
            bHaveGetFileFinish=false;
            emit sendGetHmibinFileBodySignaltoMPUSignal(updatafilelist[0].start,updatafilelist[0].end,updatafilelist[0].filename);
            m_pParentProcessBar->setValue(m_pParentProcessBar->value()+1);
        }
        QTimer::singleShot(100,this,SLOT(sendGetHmibinFileListSignaltoMPUSlot()));
    }
    else
    {
        if(bGettingFileList)
        {
            bGettingFileList=false;
            m_pChildProcessBar->hide();
            m_pParentProcessBar->hide();
            updataHMIFiles();
        }
    }

}


void  KeyviaUpdataAndBackupWidget::sendGetHmibinFileBodySignaltoMPUSlot(int start,int end,QString currentTarName)
{

//    qDebug()<<"sendGetHmibinFileBodySignaltoMPUSlot 2";

//    TFileTransmitMessage fileParam;
//    memset(fileParam.fileName, 0, 32);
//    if(blistupdatefromupdata)
//    {
//        QByteArray array = UpdataFileName.toLatin1();
//        memcpy(fileParam.fileName, array.data(), array.size());
//    }
//    else
//    {
//        QByteArray array = UpdataFileName.toLatin1();
//        int dotcut=UpdataFileName.indexOf(".");
//        QString  suffixtmp=UpdataFileName.right(UpdataFileName.length()-dotcut);

//        if(suffixtmp==".hmibin")
//        {
//            array.resize(array.size()+1);
//            array[array.size()-1]='1';
//        }
//        memcpy(fileParam.fileName, array.data(), array.size());
//    }


//    fileParam.isDownload = false;
    ProcessBarCount=0;
    isUpdateTimeOutCount=0;


    emit GettingHmibinFileInfoSignal(GETHMIBINFILEBODY,UpdataFileName,currentTarName);

//    emit setTransmitThreadStatus(true);
//    emit setUpdataDownloadFilefromUSBStatus(true);
//    emit startUploadFile(fileParam);

    emit getHmiBinfileBodySignal(start,end);

}
void  KeyviaUpdataAndBackupWidget::haveGetHmibinFileBody(bool flag,QString finishedfilename)
{


    bHaveGetFileFinish=true;

//    qDebug()<<"haveGetHmibinFileBody 111111111";

    if(flag)
    {
        UpdateRetryCount=0;
        updatafilelist.removeFirst();
        if(finishedfilename=="md5")
        {
            QDir updatafolder("/usr/updata/tartempfolder/");
            updatafolder.removeRecursively();
            updatafolder.mkpath("/usr/updata/tartempfolder/");

            bool ok=getIncrementalFileList();

            if(!ok)
            {

                NoteBox(QString(""),tr("Transfer failed. Please close this page and try again"),this,QMessageBox::Information);
                return;
            }
            sendGetHmibinFileListSignaltoMPUSlot();
            bGettingFileList=true;
            m_pParentProcessBar->setValue(m_pParentProcessBar->value()+3);
        }
    }
    else
    {
            UpdateRetryCount++;

    }


}

void  KeyviaUpdataAndBackupWidget::UpdateTimeOutCheck()
{

    if(m_pChildProcessBar->isHidden())
        return;

    if(isUpdateTimeOutCount<40)
    {
        int current = m_pChildProcessBar->value();
        if(pre==current)
        {
            isUpdateTimeOutCount++;
        }
        else
        {
            isUpdateTimeOutCount=0;
            pre=current;
        }

    }
    else
    {
        pBtnMPUUpdata->setEnabled(true);
        pBtnHMIUpdata->setEnabled(true);
        pBtnBackUp->setEnabled(true);

        m_pChildProcessBar->hide();
        m_pParentProcessBar->hide();
        NoteBox(QString(""),tr("Time Out"),this,QMessageBox::Information);
        emit setTransmitThreadStatus(false);
    }

}
void  KeyviaUpdataAndBackupWidget::stopProcessBarByStopTransmitFromCfileUpAndDwonThread()
{
}

void  KeyviaUpdataAndBackupWidget::HMIUpdateTimeOutCheck()
{


    if(m_pHMIUpdataProcessBar->isHidden())
        return;
    if(isUpdateTimeOutCount<40)
    {
        int current = m_pHMIUpdataProcessBar->value();
        if(pre==current)
        {
            isUpdateTimeOutCount++;
        }
        else
        {
            isUpdateTimeOutCount=0;
            pre=current;

        }
        return;
    }
    else
    {
        isUpdateTimeOutCount=0;

        pBtnMPUUpdata->setEnabled(true);
        pBtnHMIUpdata->setEnabled(true);
        pBtnBackUp->setEnabled(true);

        if(retryCount>5)
        {
            retryCount=0;

            qDebug()<<"retry Get File"<<UpdataFileName;
            TFileTransmitMessage fileParam;
            memset(fileParam.fileName, 0, 32);

            if(blistupdatefromupdata)
            {
                QByteArray array = UpdataFileName.toLatin1();
                memcpy(fileParam.fileName, array.data(), array.size());
            }

            else
            {
                QByteArray array = UpdataFileName.toLatin1();
                int dotcut=UpdataFileName.indexOf(".");
                QString  suffixtmp=UpdataFileName.right(UpdataFileName.length()-dotcut);

                if((suffixtmp==".tar.gz")||(suffixtmp==".hmibin"))
                {
                   array.resize(array.size()+1);
                   array[array.size()-1]='1';
                }
                memcpy(fileParam.fileName, array.data(), array.size());

                if((suffixtmp==".tar.gz")||(suffixtmp==".tar.gz1"))
                   emit setUpdataDownloadFilefromUSBStatus(true);
            }





            fileParam.isDownload = false;
            ProcessBarCount=0;


#ifdef Q_OS_LINUX
            QString setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200);}";
#else
            QString setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80);}";
#endif

            QString messagestr;
            QMessageBox message;
            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
            messagestr=tr("Time Out \nRetry?");
            message.setText(messagestr);
            message.setIcon(QMessageBox::Warning);
            message.removeButton(message.button(QMessageBox::Cancel));
            message.removeButton(message.button(QMessageBox::Ok));
            message.addButton(QMessageBox::Cancel);
            message.addButton(QMessageBox::Ok);
            message.setButtonText(QMessageBox::Cancel,tr("Cancel"));
            message.setButtonText(QMessageBox::Ok,tr("Ok"));
            message.setStyleSheet(setStyleSheetstr);

            if(message.exec() == QMessageBox::Ok)
            {
                emit reStartUploadFile(fileParam);
                HMIUpdataProcessBarLabel->hide();
                m_pHMIUpdataProcessBar->show();
                m_pMPUUpdataProcessBar->hide();

            }
            else
            {
                HMIUpdataProcessBarLabel->hide();
                m_pHMIUpdataProcessBar->hide();
            }
        }
        else
        {
            retryCount++;
        }
    }




}
void  KeyviaUpdataAndBackupWidget::fileCheckerrorSlot()
{

            m_pHMIUpdataProcessBar->hide();
#ifdef Q_OS_LINUX
            QString setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200);}";
#else
            QString setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80);}";
#endif

            QString messagestr;
            QMessageBox message;

            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);

            messagestr=tr("File is Corrupted \nRetry?");
            message.setText(messagestr);
            message.setIcon(QMessageBox::Warning);
            message.removeButton(message.button(QMessageBox::Cancel));
            message.removeButton(message.button(QMessageBox::Ok));
            message.addButton(QMessageBox::Cancel);
            message.addButton(QMessageBox::Ok);
            message.setButtonText(QMessageBox::Cancel,tr("Cancel"));
            message.setButtonText(QMessageBox::Ok,tr("Ok"));
            message.setStyleSheet(setStyleSheetstr);

            if(message.exec() == QMessageBox::Ok)
            {
                loadHmiUpdataFiles();
                HMIUpdataProcessBarLabel->hide();
                m_pHMIUpdataProcessBar->show();

            }
            else
            {
                HMIUpdataProcessBarLabel->hide();
                m_pHMIUpdataProcessBar->hide();
            }

}


void  KeyviaUpdataAndBackupWidget::updatefromPCSlot(QString name)
{

    if(bBackLightOff == true)
    {
        bBackLightOff = false;
#ifdef Q_OS_LINUX
        QString strSH = QString("echo 0 > /sys/class/graphics/fb0/blank");
        system(strSH.toLocal8Bit());
#endif

    }

    UpdataAndBackup->setCurrentWidget(HMIUpdataWidget);
    UpdataFileName=name;

    loadHmiUpdataFiles();


}
void  KeyviaUpdataAndBackupWidget::hideButtonSlot()
{


}
void  KeyviaUpdataAndBackupWidget::showButtonSlot()
{


}













#ifdef Q_OS_WIN


//bmp文件的文件头
BYTE sg_BHeader[54] = {
    0x42, 0x4D, 0x36, 0x58, 0x02, 0x00, 0x00, 0x00,  0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x28, 0x00,
    0x00, 0x00, 0x40, 0x01, 0x00, 0x00, 0xF0, 0x00,  0x00, 0x00, 0x01, 0x00, 0x10, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,  0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

#define OPT_FILE_SCREEN_TRANS     16
#define OPT_FILE_SCREEN_REQUIRE   17

#define OPT_FILE_SCREEN_CURSOR     1
#define OPT_FILE_SCREEN_DATA       2
#define OPT_FILE_SCREEN_LED_DATA   3
#define OPT_FILE_SCREEN_COLOR      4
#define OPT_FILE_SCREEN_LCD_ONOFF  5

/*********************************************************************************************
*函数名 : CTransScreenFrame
*函数功能描述 : 远程投屏，创建一个新的Label，使用pixmap绘制图片的方式更新屏幕
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
CTransScreenFrame::CTransScreenFrame()
{

    pixTmp=new QPixmap(480, 640);
    pixTmp->fill(QColor(100,100,100));

    setPixmap(*pixTmp);

    bGetPorts=false;
    bSendMessageToHMI=false;
    bNeedScreenData=false;
    memset(bLocalScreenShotDataSlice,0,48);
    typedef unsigned char UCHAR;

    int m_Width=80;
    int m_Height=80;
    sg_BHeader[0x02] = (UCHAR)(m_Width * m_Height * 2 + 0x36) & 0xff;
    sg_BHeader[0x03] = (UCHAR)((m_Width * m_Height * 2 + 0x36) >> 8) & 0xff;
    sg_BHeader[0x04] = (UCHAR)((m_Width * m_Height * 2 + 0x36) >> 16) & 0xff;
    sg_BHeader[0x05] = (UCHAR)((m_Width * m_Height * 2 + 0x36) >> 24) & 0xff;
    sg_BHeader[0x12] = (UCHAR)m_Width & 0xff;
    sg_BHeader[0x13] = (UCHAR)(m_Width >> 8) & 0xff;
    sg_BHeader[0x14] = (UCHAR)(m_Width >> 16) & 0xff;
    sg_BHeader[0x15] = (UCHAR)(m_Width >> 24) & 0xff;
    sg_BHeader[0x16] = (UCHAR)m_Height & 0xff;
    sg_BHeader[0x17] = (UCHAR)(m_Height >> 8) & 0xff;
    sg_BHeader[0x18] = (UCHAR)(m_Height >> 16) & 0xff;
    sg_BHeader[0x19] = (UCHAR)(m_Height >> 24) & 0xff;


    QTimer *pTimerGetScreenData=new QTimer(this);
    connect(pTimerGetScreenData,SIGNAL(timeout()),this,SLOT(refreshTimer()));
    connect(pTimerGetScreenData,SIGNAL(timeout()),this,SLOT(getScreenData()));
    pTimerGetScreenData->start(100);


    QTimer *pTimerRefreshUpdates=new QTimer(this);
    connect(pTimerRefreshUpdates,SIGNAL(timeout()),this,SLOT(getScreenUpdates()));
    pTimerRefreshUpdates->start(100);

}



/*********************************************************************************************
*函数名 : receiveTransptTransimiteMessage
*函数功能描述 : 接收报文处理函数，
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransScreenFrame::receiveTransptTransimiteMessage(TRXMessage message)
{

    if(message.id != ID_HMIWRITEFILE)
      return;

    BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
    BYTE code =(BYTE)message.data.at(message.data.length()-1);

    if(chackCode!=code)
        return;

    BYTE b_Type_a=0;
    BYTE b_Type_b=0;
    BYTE b_Trans_Type=0;
    //int  i_Length_From_Message=0;
    if(message.data.length()>22)
    {
        b_Type_a=message.data[13];
        b_Type_b=message.data[14];
        b_Trans_Type=message.data[22];
        //i_Length_From_Message=MAKEWORD(message.data[19],message.data[20]);
    }

    if(b_Type_a!=00)
        return;

    if(b_Type_b!=01)
        return;



    if(OPT_FILE_SCREEN_TRANS == b_Trans_Type)
    {


        //鼠标事件的返回帧，将光标位置清零
        if(message.data.at(23)==OPT_FILE_SCREEN_CURSOR)
        {
            wMouseX=0;
            wMouseY=0;
            return;
        }
        //收到屏幕数据
        if(message.data.at(23)==OPT_FILE_SCREEN_DATA)
        {

        int currentSize=24;
        //标记超时时间
        lastDateTimeMSecs = QDateTime::currentDateTime().toMSecsSinceEpoch();

        /*分解每一块数据。为了减少调度造成的速度损失，将N个块的数据放到了一帧里面，数据结构是：
         *块x（6*8）
         *块y（6*8）
         *当前块的序号
         *当前块的报文长度
         *数据体
         *总长度不超过900字节
         */

        while((message.data.length()-currentSize)>2)
        {
           int x=message.data.at(currentSize++);
           int y=message.data.at(currentSize++);
           BYTE receivedFrame=message.data.at(currentSize++);

           WORD length=MAKEWORD((BYTE)(message.data.at(currentSize++)),(BYTE)(message.data.at(currentSize++)));

           QByteArray bufferTempCompress;
           QByteArray bufferTempUnCompress;

           bufferTempCompress=message.data.mid(currentSize,length);
           bufferTempUnCompress=qUncompress(bufferTempCompress);

           currentSize+=length;


           //检查解压缩后的长度，防止错误报文
           if(bufferTempUnCompress.size()<1600)
               return;

           //更新本地序号矩阵
           bLocalScreenShotDataSlice[x][y]=receivedFrame;

           //将黑白色映射成16位彩色
           int n=0;
           unsigned short cc=0;

           for(int i = 0; i < 80; i++)
           {
               for(int j = 0; j < 80; j++)
               {
                   cc=((bufferTempUnCompress[n/4]&(0x3<<((n%4)*2)))>>((n%4)*2))<<3;
                   buf2[(j) * (80)+i]=(cc<<10)|(cc<<5)|cc;
                   n++;
               }
           }


           //处理成标准BMP格式

           char *p2 = (char *)buf2;
           QByteArray imgtemp;
           imgtemp.resize(sizeof(sg_BHeader)+sizeof(buf2));
           memcpy(imgtemp.data(),sg_BHeader,sizeof(sg_BHeader));
           memcpy(imgtemp.data()+sizeof(sg_BHeader),p2,sizeof(buf2));


           QImage PixmapTempBmp;
           PixmapTempBmp.loadFromData(imgtemp,"bmp");

           QPainter Painter(pixTmp);

           //绘制BMP模式的图片
           Painter.drawImage(x*80,y*80,PixmapTempBmp);

           setPixmap(*pixTmp);
           update();

           }


    }

    }
}

void CTransScreenFrame::refreshScreenColor(TRXMessage message)
{
    int currentSize=24+16+2;

    lastDateTimeMSecs = QDateTime::currentDateTime().toMSecsSinceEpoch();

    /*报文格式
     * x起始坐标
     * y起始坐标
     * 宽度
     * 高度
     * 颜色
     */
    while((message.data.length()-currentSize)>3)
    {
       int x=MAKEWORD((BYTE)(message.data.at(currentSize++)),(BYTE)(message.data.at(currentSize++)));
       int y=MAKEWORD((BYTE)(message.data.at(currentSize++)),(BYTE)(message.data.at(currentSize++)));
       int w=MAKEWORD((BYTE)(message.data.at(currentSize++)),(BYTE)(message.data.at(currentSize++)));
       int h=MAKEWORD((BYTE)(message.data.at(currentSize++)),(BYTE)(message.data.at(currentSize++)));
       WORD color=MAKEWORD((BYTE)(message.data.at(currentSize++)),(BYTE)(message.data.at(currentSize++)));

       WORD B=(color&0xf800)>>8;
       WORD G=(color&0x7c0)>>3;
       WORD R=(color&0x1f)<<3;

       QBrush brush;   //画刷。填充几何图形的调色板，由颜色和填充风格组成
       brush.setColor(QColor(R,G,B));
       brush.setStyle(Qt::SolidPattern);
       QPainter painter(pixTmp);   //可在QPaintDevice上绘制各种图形。QPaintDevice有之类QWidget、QImage、QOpenGLPaintDevice等

       painter.setBrush(brush);

       //如果宽高比过大，只绘制首位两处（主接线图的超长图片）
       if(h>4*w)
       {
         painter.drawRect(x+w/7,y+w/5,2*w/3,2*w/3);
         painter.drawRect(x+w/7,y+h-4*w/5,2*w/3,2*w/3);
       }
       else
         painter.drawRect(x+w/6,y+h/6,2*w/3,2*h/3);

       setPixmap(*pixTmp);
    }

}

/*********************************************************************************************
*函数名 : refreshTimer
*函数功能描述 : 如果本页被隐藏，关闭本网页
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransScreenFrame::refreshTimer()
{

    if(this->isHidden())
        this->close();

}
/*********************************************************************************************
*函数名 : mousePressEvent
*函数功能描述 : 获取鼠标点击事件
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransScreenFrame::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        bMousePressEvent=true;

        wMouseX = event->x();
        wMouseY = event->y();

        sendScreenPoint();

    }

    QLabel::mousePressEvent(event);
}

void CTransScreenFrame::getScreenData()
{
}
/*********************************************************************************************
*函数名 : getScreenUpdates
*函数功能描述 : 获取最新的屏幕数据
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransScreenFrame::getScreenUpdates()
{

    if(!bGetPorts)
        return;

    if(((QDateTime::currentDateTime().toMSecsSinceEpoch()-lastDateTimeMSecs)>300)&&bSendMessageToHMI)
    {
        bSendMessageToHMI=false;
        lastDateTimeMSecs = QDateTime::currentDateTime().toMSecsSinceEpoch();
    }

    if(bSendMessageToHMI)
        return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;
    message.data.resize(59);
    memset(message.data.data(),0,59);

    message.data[0] = 0;
    message.data[1] = 02;
    //目的端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //源端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 51;
    message.data[7] = 0;

    message.data[8] = 0x0;
    message.data[9] = OPT_FILE_SCREEN_REQUIRE;

    message.data[10]= OPT_FILE_SCREEN_DATA;


    //将本地序号矩阵发给HMI，HMI收到后组织报文将最新的数据发回维护软件
    memcpy(message.data.data()+11,bLocalScreenShotDataSlice,48);


    emit sendTrdansptTransimiteFile(message);

    bSendMessageToHMI=true;
}
/*********************************************************************************************
*函数名 : sendScreenPoint
*函数功能描述 : 发送鼠标点击事件
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransScreenFrame::sendScreenPoint()
{

    if(!bGetPorts)
        return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;
    message.data.resize(15);
    memset(message.data.data(),0,15);

    message.data[0] = 0;
    message.data[1] = 02;
    //目的端口号
    message.data[2] = LOBYTE(wDesPort);
    message.data[3] = HIBYTE(wDesPort);

    //源端口号
    message.data[4] = LOBYTE(wSrcPort);
    message.data[5] = HIBYTE(wSrcPort);

    //数据长度
    message.data[6] = 7;
    message.data[7] = 0;

    message.data[8] = 0x0;
    message.data[9] = OPT_FILE_SCREEN_REQUIRE;

    message.data[10]=OPT_FILE_SCREEN_CURSOR;

    if(bMousePressEvent)
    {
        message.data[11]=LOBYTE(wMouseX);
        message.data[12]=HIBYTE(wMouseX);

        message.data[13]=LOBYTE(wMouseY);
        message.data[14]=HIBYTE(wMouseY);
    }

    emit sendTrdansptTransimiteFile(message);

}
/*********************************************************************************************
*函数名 : getSrcDstPortSlot
*函数功能描述 : 接收源地址，目的地址槽函数
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransScreenFrame::getSrcDstPortSlot(WORD SrcPort,WORD DstPort)
{
    bGetPorts=true;
    wSrcPort=SrcPort;
    wDesPort=DstPort;
}


/*********************************************************************************************
*函数名 : CTransLEDFrame
*函数功能描述 : 构造LED透传图
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
CTransLEDFrame::CTransLEDFrame()
{

    bHasCreatThis=false;

    pixTmp=new QPixmap(20, 640);
    pixTmp->fill(QColor(100,100,100));
    memset(&dataLocal,0,16);

    setPixmap(*pixTmp);

    QPainter Painter(pixTmp);

    for(int i=0;i<16;i++)
    {
        Painter.setPen(QPen(QColor(0,0,0), 10));
        Painter.drawPoint(10,40*i+20);

        pColorList.append(Painter.pen().color());

        QTime dieTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < dieTime )
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents);
        }
    }

    iMessageReveivedTimeOut=65535;
    setPixmap(*pixTmp);

    refreshData=false;
    bLCDON=false;

    bHasCreatThis=true;

    bRefreshThis=false;

    QTimer *timeout=new QTimer(this);
    connect(timeout,SIGNAL(timeout()),this,SLOT(refreshLEDstatus()));
    timeout->start(125);
}
/*********************************************************************************************
*函数名 : updataLEDstatus
*函数功能描述 : 报文处理函数，取出报文中的LED数据
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransLEDFrame::updataLEDstatus(TRXMessage message)
{
    if(!bHasCreatThis)
        return;

    if(message.data.length()>40)
    {
        if(iMessageReveivedTimeOut>200)
           iMessageReveivedTimeOut=0;

        refreshData=true;
        memcpy(dataLocal,message.data.data()+24,16);

        if(message.data.at(24+17)==1)
           bLCDON=true;
        else
           bLCDON=false;

        refreshData=false;

    }
}

/*********************************************************************************************
*函数名 : refreshLEDstatus
*函数功能描述 : 刷新LED状态，包括LED闪烁、LED赋彩色
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransLEDFrame::refreshLEDstatus()
{

    if(!bHasCreatThis)
        return;

    if(bRefreshThis)
        return;

    bRefreshThis=true;


    QPainter Painter(pixTmp);
    if(iMessageReveivedTimeOut>240)
    {
        //如果30秒没收到报文，超时，亮 红+黑
        if((iMessageReveivedTimeOut%8)<5)
            Painter.setPen(QPen(QColor(255,0,0), 10));
        else
            Painter.setPen(QPen(QColor(0,0,0), 10));

        if(iMessageReveivedTimeOut>247)
           iMessageReveivedTimeOut=241;
        else
           iMessageReveivedTimeOut++;
    }
    else
    {
        //没有超时
        //如果亮屏，亮 绿+白
        //如果息屏，亮 绿+黑
        if((iMessageReveivedTimeOut%8)<4)
            Painter.setPen(QPen(QColor(0,255,0), 10));
        else
            if(bLCDON)
               Painter.setPen(QPen(QColor(255,255,255), 10));
            else
               Painter.setPen(QPen(QColor(0,0,0), 10));

           iMessageReveivedTimeOut++;
    }


    bool bRefreshColor=false;

    if(pColorList.at(0)!=Painter.pen().color())
    {
       Painter.drawPoint(10,20);
       pColorList[0]=Painter.pen().color();
       bRefreshColor=true;
    }

    if(refreshData)
    {
        bRefreshThis=false;
        return;
    }


    for(int i=1;i<16;i++)
    {
        BYTE Data=dataLocal[i];
        BYTE ledHZ = (Data>>1 &0x7);
        BYTE ledTmpColor = (Data >>4 & 0xF);

        //LED状态处理，第一位为 0 显示黑色
        if((Data & (BYTE)0x01) == 0x0)
            Painter.setPen(QPen(QColor(0,0,0), 10));
        else
        {

            //LED状态处理，第一位不是 0 显示根据报文赋值红橙黄绿青蓝紫
            switch(ledTmpColor)
            {
            case 0:
                    Painter.setPen(QPen(QColor(255,0,0), 10));

                break;
            case 1:
                    Painter.setPen(QPen(QColor(255,128,0), 10));

                break;
            case 2:
                    Painter.setPen(QPen(QColor(255,255,0), 10));

                break;
            case 3:
                    Painter.setPen(QPen(QColor(0,255,0), 10));

                break;
            case 4:
                    Painter.setPen(QPen(QColor(0,255,255), 10));
                break;
            case 5:
                    Painter.setPen(QPen(QColor(0,0,255), 10));

                break;
            case 6:
                    Painter.setPen(QPen(QColor(128,0,255), 10));

                break;
            case 7:
                    Painter.setPen(QPen(QColor(255,0,255), 10));

                break;
            default:
                break;
            }
        }

        //根据闪烁，点亮或者关闭显示
        if(ledHZ==1)//1 hz
        {
            if((ledHZCount%8)<4)
                Painter.setPen(QPen(QColor(0,0,0), 10));
        }
        else  if(ledHZ==2)//2 hz
        {
            if((ledHZCount%4)<2)
                Painter.setPen(QPen(QColor(0,0,0), 10));
        }
        else  if(ledHZ==3)//4 hz
        {
            if((ledHZCount%2)<1)
                Painter.setPen(QPen(QColor(0,0,0), 10));
        }




        if(pColorList.at(i)!=Painter.pen().color())
        {
           Painter.drawPoint(10,40*i+20);
           pColorList[i]=Painter.pen().color();
           bRefreshColor=true;
        }
        else
        {
            continue;
        }

        //防止崩溃
        int svalue =  2;
        QTime dieTime = QTime::currentTime().addMSecs(svalue);
        while( QTime::currentTime() < dieTime )
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents);
        }
    }

    if(bRefreshColor)
       setPixmap(*pixTmp);

    bRefreshThis=false;
}


/*********************************************************************************************
*函数名 : CTransScreenDialog
*函数功能描述 : 构造HMI Screen页面
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
CTransScreenDialog::CTransScreenDialog(QWidget *parent) :QDialog(parent)
{
    bHasCreatThis=false;

    CTransScreenFrame *frame=new CTransScreenFrame;
    connect(this, SIGNAL(Rxd_transptTransimiteMessage(TRXMessage)), frame, SLOT(receiveTransptTransimiteMessage(TRXMessage)));
    connect(frame,SIGNAL(sendTrdansptTransimiteFile(TRXMessage)),this,SIGNAL(sendTrdansptTransimiteFile(TRXMessage)));
    connect(this, SIGNAL(getSrcDstPort(WORD,WORD)), frame, SLOT(getSrcDstPortSlot(WORD,WORD)));
    connect(this,SIGNAL(refreshScreenColorSignal(TRXMessage)),frame,SLOT(refreshScreenColor(TRXMessage)));

    frame->setParent(this);
    frame->show();
    frame->move(20,0);

    frame->setScaledContents(true);

    LEDframe=new CTransLEDFrame;
    LEDframe->setParent(this);
    LEDframe->show();
    LEDframe->move(0,0);

    bSendConnectMessageToHMI=false;
    bConnectToHMI=true;
    bHasCreatThis=true;

    QTimer *pConnectToHMITimeout=new QTimer(this);
    connect(pConnectToHMITimeout,SIGNAL(timeout()),this,SLOT(TimeOut()));
    pConnectToHMITimeout->start(1000);
}

CTransScreenDialog::~CTransScreenDialog()
{

}

/*********************************************************************************************
*函数名 : TimeOut
*函数功能描述 : 如果点击鼠标后5秒内没有连接到HMI，重连HMI
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransScreenDialog::TimeOut()
{
    if(this->isHidden())
    {
        this->~QDialog();
    }

    if(!bHasCreatThis)
        return;

    if(!bSendConnectMessageToHMI)
        return;

    if(bConnectToHMI)
        return;

    if(iSendConnectMessageToHMICount<5)
        iSendConnectMessageToHMICount++;
    else
    {
        iSendConnectMessageToHMICount=0;
//        connectHMI();
    }


}
/*********************************************************************************************
*函数名 : connectHMI
*函数功能描述 : 连接HMI报文
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransScreenDialog::connectHMI()
{
    if(!bHasCreatThis)
        return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_TRANSPWRITEFILE;

    //操作类型
    message.data[0] = 0;
    message.data[1] = 0;

    //目的地址
    message.data[2] = 0;
    message.data[3] = 0;

    //源地址
    message.data[4] = 0;
    message.data[5] = 0;

    //数据长度
    message.data[6] = 0;
    message.data[7] = 0;

    emit sendTrdansptTransimiteFile(message);

//    pushButton_connect->setEnabled(false);


    bSendConnectMessageToHMI=true;
    iSendConnectMessageToHMICount=0;
//    bConnectToHMI=false;

}
/*********************************************************************************************
*函数名 : receiveTransptTransimiteMessage
*函数功能描述 : 接收报文
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransScreenDialog::receiveTransptTransimiteMessage(TRXMessage message)
{



    if(!bHasCreatThis)
        return;

    if(message.id != ID_HMIWRITEFILE)
      return;

    BYTE b_Type_a=0;
    BYTE b_Type_b=0;
    BYTE b_Trans_Type=0;
    int  i_Length_From_Message=0;
    if(message.data.length()>22)
    {
        b_Type_a=message.data[13];
        b_Type_b=message.data[14];
        b_Trans_Type=message.data[22];
        i_Length_From_Message=MAKEWORD(message.data[19],message.data[20]);
    }

    BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
    BYTE code =(BYTE)message.data.at(message.data.length()-1);

    //报文校验错误
    if(chackCode!=code)
      return;

    emit Rxd_transptTransimiteMessage(message);

   //透明传输文件 HMI->维护软件
   //开始备份报文的回复
    if((0 == b_Type_a)&&(0x01 == b_Type_b)&&(16 == b_Trans_Type))
    {
        if(message.data.at(23)==OPT_FILE_SCREEN_LED_DATA)
        {
            if(message.data.length()<42)
                return;

            LEDframe->updataLEDstatus(message);
            emit refreshScreenColorSignal(message);
            return;
        }
    }
    else if ((0x10 == b_Type_a)&&(0x00 ==b_Type_b))
    {
        wDesPort = MAKEWORD(message.data[15], message.data[16]);
        wSrcPort = MAKEWORD(message.data[17], message.data[18]);
        emit getSrcDstPort(wSrcPort,wDesPort);
        iSendConnectMessageToHMICount=0;
        bSendConnectMessageToHMI=false;
    }
}

#endif


#ifdef ENABLESYNCDEVICE
void KeyviaUpdataAndBackupWidget::initSyncWidget()
{

 /***************************/
    QGroupBox *pSyncSRCGBox = new QGroupBox(this);

    pSyncSRCGBox->setTitle(tr("Device Backup"));

    pSyncSRCGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                  ");

    QVBoxLayout *keySyncSRCVLayout = new QVBoxLayout();
    pSyncSRCGBox->setLayout(keySyncSRCVLayout);
    pSyncSRCGBox->setContentsMargins(0,0,0,0);

    QHBoxLayout *keySyncSRCHLayout = new QHBoxLayout();
    QVBoxLayout *keySyncServerVLayout = new QVBoxLayout();


    pSyncServerUpdata  = new QPushButton(pSyncSRCGBox);
    pSyncServerUpdata->setText(tr("Backup"));
    pSyncServerUpdata->setEnabled(false);
#ifdef Q_OS_LINUX
    pSyncServerUpdata->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                  QPushButton:disabled{color:rgb(128,128,128);}\
                                   QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pSyncServerUpdata->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                  QPushButton:disabled{color:rgb(128,128,128);}\
                                   QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pSyncServerUpdata->setFixedWidth(100);

    pSyncRestore  = new QPushButton(pSyncSRCGBox);
    pSyncRestore->setText(tr("Restore"));
    pSyncRestore->setEnabled(false);
#ifdef Q_OS_LINUX
    pSyncRestore->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(85,170,255);}");
                                 #else
    pSyncRestore->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                     QPushButton:disabled{color:rgb(128,128,128);}\
                                     QPushButton:focus{background-color:rgb(255,170,85);}");
                                 #endif
    pSyncRestore->setFixedWidth(100);

//    pSyncRestore->hide();

    keySyncServerVLayout->addStretch();
    keySyncServerVLayout->addSpacing(20);
    keySyncServerVLayout->addWidget(pSyncServerUpdata);
    keySyncServerVLayout->addSpacing(20);
    keySyncServerVLayout->addWidget(pSyncRestore);
    keySyncServerVLayout->addStretch();

    connect(pSyncServerUpdata,SIGNAL(clicked(bool)),this,SLOT(startSyncServerSlot()));

    connect(pSyncRestore,SIGNAL(clicked(bool)),this,SLOT(startRestorSlot()));

    QVBoxLayout *keySyncSRCLabelVLayout = new QVBoxLayout();

    QLabel *pSyncSRCInfoLabel = new QLabel(this);
    pSyncSRCInfoLabel->setFixedWidth(260);
    pSyncSRCInfoLabel->setWordWrap(true);
    keySyncSRCLabelVLayout->addStretch();
    keySyncSRCLabelVLayout->addWidget(pSyncSRCInfoLabel);
    keySyncSRCLabelVLayout->addStretch();
    pSyncSRCInfoLabel->setText(tr("Set a 4 Digit At Least Password Frist"));

    QHBoxLayout *keySyncPassWordHLayout = new QHBoxLayout();

    pSyncPassWordLineEdit =new QLineEdit(pSyncSRCGBox);
    QLabel *pSyncLineEditInfoLabel = new QLabel(this);

#ifdef Q_OS_LINUX
    pSyncPassWordLineEdit->setStyleSheet("QLineEdit{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                  QLineEdit:disabled{color:rgb(128,128,128);}\
                                   QLineEdit:focus{background-color:rgb(85,170,255);}");
#else
    pSyncPassWordLineEdit->setStyleSheet("QLineEdit{background-color:rgb(255,255,255);color:rgb(0,0,0);}\
                                  QLineEdit:disabled{color:rgb(128,128,128);}\
                                   QLineEdit:focus{background-color:rgb(255,170,85);}");
#endif

    keySyncPassWordHLayout->addSpacing(10);
    keySyncPassWordHLayout->addWidget(pSyncLineEditInfoLabel);
    keySyncPassWordHLayout->addSpacing(10);
    keySyncPassWordHLayout->addWidget(pSyncPassWordLineEdit);
    keySyncPassWordHLayout->addStretch();

    keySyncSRCHLayout->addSpacing(10);
    keySyncSRCHLayout->addLayout(keySyncServerVLayout);
    keySyncSRCHLayout->addSpacing(10);
    keySyncSRCHLayout->addLayout(keySyncSRCLabelVLayout);
    keySyncSRCHLayout->addStretch();


    pSyncLineEditInfoLabel->setWordWrap(true);
    pSyncLineEditInfoLabel->setText(tr("File Password")+":");

    keySyncSRCVLayout->addStretch();
    keySyncSRCVLayout->addLayout(keySyncPassWordHLayout);
    keySyncSRCVLayout->addLayout(keySyncSRCHLayout);
    keySyncSRCVLayout->addStretch();
/********************************/
    SyncLayout->addWidget(pSyncSRCGBox);
    SyncLayout->addStretch();

    pSyncPassWordLineEdit->installEventFilter((MainWindow *)pKeyviaMainWindow);
    connect(pSyncPassWordLineEdit,SIGNAL(textChanged(QString)),this,SLOT(syncPassWordLineEditChanged()));


}
void KeyviaUpdataAndBackupWidget::syncPassWordLineEditChanged()
{
    if(pSyncPassWordLineEdit->text().length()<=3)
    {
        if(pSyncServerUpdata->isEnabled())
        {
           pSyncServerUpdata->setEnabled(false);
           pSyncRestore->setEnabled(false);
        }
        return;
    }
    if(!pSyncServerUpdata->isEnabled())
    {
       pSyncServerUpdata->setEnabled(true);

       pSyncRestore->setEnabled(true);
    }


}
void KeyviaUpdataAndBackupWidget::startSyncServerSlot()
{

    if(!bDebugMode)
    return;

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();


    encryptedKey=pSyncPassWordLineEdit->text().toLatin1();

    iniDataList();

    pRemoteCloneWidget->initProgressBarValue();
    pRemoteCloneWidget->refreshButtonText();
    pRemoteCloneWidget->show();

}

void KeyviaUpdataAndBackupWidget::startRestorSlot()
{

    if(!bDebugMode)
    return;

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();


    encryptedKey=pSyncPassWordLineEdit->text().toLatin1();

    bStartRestorDataTask=true;

    pRemoteCloneWidget->initProgressBarValue();
    pRemoteCloneWidget->show();

}



void KeyviaUpdataAndBackupWidget::iniDataList()
{

   uRemoteCloneSet.bEnableAIManualCalibration=true;
   uRemoteCloneSet.bEnableAIMap=true;
   uRemoteCloneSet.bEnableAIRange=true;
   uRemoteCloneSet.bEnableAOCalibration=true;
   uRemoteCloneSet.bEnableAOChannelRange=true;
   uRemoteCloneSet.bEnableDeviceAddress=true;
   uRemoteCloneSet.bEnableDigitalInput=true;
   uRemoteCloneSet.bEnableEnergy=true;
   uRemoteCloneSet.bEnableETHCFG=true;
   uRemoteCloneSet.bEnableFLoc=true;
   uRemoteCloneSet.bEnableLRControl=true;
   uRemoteCloneSet.bEnableMimic=false;
   uRemoteCloneSet.bEnableModbusMap=true;
   uRemoteCloneSet.bEnableRemoteControl=true;
   uRemoteCloneSet.bEnableSerial=true;
   uRemoteCloneSet.bEnableSettings=true;
   uRemoteCloneSet.bEnableSettingsFromAllGroup=false;
   uRemoteCloneSet.bEnableSNTP=true;



   sRemoteCloneStringList.clear();
   bRemoteCloneList.clear();


   sRemoteCloneString.EnableSettings=tr("Settings for Current Group");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableSettings);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableSettings));

   sRemoteCloneString.EnableSettingsFromAllGroup=tr("Settings for All Groups");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableSettingsFromAllGroup);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableSettingsFromAllGroup));

   sRemoteCloneString.EnableEnergy=tr("Energy");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableEnergy);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableEnergy));

   sRemoteCloneString.EnableAIRange=tr("AI Range");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableAIRange);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableAIRange));

   sRemoteCloneString.EnableAIMap=tr("AI Map");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableAIMap);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableAIMap));

   sRemoteCloneString.EnableAIManualCalibration=tr("AI Manual Calibration");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableAIManualCalibration);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableAIManualCalibration));

   sRemoteCloneString.EnableAOChannelRange=tr("AO Channel Range");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableAOChannelRange);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableAOChannelRange));

   sRemoteCloneString.EnableAOCalibration=tr("AO Calibration");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableAOCalibration);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableAOCalibration));

   sRemoteCloneString.EnableDigitalInput=tr("Digital Input");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableDigitalInput);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableDigitalInput));

   sRemoteCloneString.EnableRemoteControl=tr("Remote Control");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableRemoteControl);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableRemoteControl));

   sRemoteCloneString.EnableLRControl=tr("L/R Control");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableLRControl);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableLRControl));

   sRemoteCloneString.EnableMimic=tr("Mimic+LCD+language");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableMimic);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableMimic));

   sRemoteCloneString.EnableETHCFG=tr("ETH CFG");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableETHCFG);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableETHCFG));

   sRemoteCloneString.EnableSerial=tr("Serial");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableSerial);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableSerial));

   sRemoteCloneString.EnableSNTP=tr("SNTP");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableSNTP);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableSNTP));

   sRemoteCloneString.EnableFLoc=tr("FLoc");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableFLoc);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableFLoc));

   sRemoteCloneString.EnableModbusMap=tr("Modbus Map");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableModbusMap);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableModbusMap));

   sRemoteCloneString.EnableDeviceAddress=tr("Device Address");
   sRemoteCloneStringList.append(sRemoteCloneString.EnableDeviceAddress);
   bRemoteCloneList.append(&(uRemoteCloneSet.bEnableDeviceAddress));

}


#endif


