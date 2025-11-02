#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "input/frmnum.h"
#include "moduleObject/moduleobject.h"
#include "unix_widgets/keyviakernelcom.h"
#include "updatafilesh.h"
#include "upgradesh.h"
/*********************************************************************************************
*函数名 : MainWindow
*函数功能描述 : 构建主页面，初始化程序的参数
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{


    signal(SIGSEGV,signal_handler);
    signal(SIGABRT,signal_handler);


    u64_SendMessageCount=0;
    u64_SendMessageErrorCount=0;
    u64_ReceivedMessageCount=0;
    u64_ReceivedMessageErrorCount=0;

    u64_SendMessageFrames=0;
    u64_SendMessageErrorFrames=0;
    u64_ReceivedMessageFrames=0;
    u64_ReceivedMessageErrorFrames=0;
    disableWatchDog=false;

    bBoostMessageWhenTestUart=false;
    bGethmistatus=false;

    bSwitchToRecovery=false;

    //accessTimeRemain=60;
    bReadyRemoteAccess=false;
    bAppentStartLog=false;


    relayQPushButton=new QPushButton;
    relayQPushButton->hide();
    connect(relayQPushButton,SIGNAL(clicked(bool)),this,SLOT(sendRelaySignalFromMainWindow()));

    markStartUPApp();

    initGlobalData();
    
#ifdef KF_BGR_COLOR
    QProcess::execute("killall -9 \"psplash\"");//关闭开机进度条程序
#endif

//    return;

    bFinishLoadMain=false;    //构建完成主页面标志字
    bSysTimeFirstReady=false;

    ui->setupUi(this);


    bHaveSetNetConfig = false; //是否发送网络配置帧
    bHaveDownLoadDar = false;   //传输文件标志字，作用：当传输文件时，不弹出主接线图
    isdcp3vld=false;           //MPU是否是DCP3-VLD
    isdcp3v2=false;            //MPU是否时DCP3-V2
    bComIsBusy=false;          //总线是否忙
    bSkipHMIQN=true;          //有定时器检查是否应召HMIQN文件，当第一次启动程序时、进入主接线图页面时、进入配置页面时置否，此时更新HMIQN文件，其他时刻均跳过
    bSkipDBlang=true;
    MPUVersion=0;              //在MPU获取的版本号
    bSpinboxKeyOp=false;       //是否在spinbox内操作键盘，为了解决spinbox控件内点击tab按键不能跳出的问题
    bUsenIndex=false;          //是否在主接线图中使用全局index号
    bfinishRefreshFiles=false;  //等待是否完成了文件更新
    bshowedSynchronizing=false;//是否正在显示文件同步对话框
    bfirstVoidLicensemessage=false;//是否第一次显示license无效
    bVoidLicensemessageshow=false;//是否显示license无效
    bfristTimeGetNamedefine=false;//是否第一次获取namedefine，和下边两个bool变量用来标记是否完成了文件更新
    bfristTimeGetParaConfig=false;
    bfristTimeGetRelayDsip=false;
    bGetLcdini=false;//是否从lcdini文件中获取了参数
    bshowNoteWait=false;//截图到USB时是否正在显示请等待
    bshowTime=false;//是否进入时间设置页面，进入此页面将会停止更新时间
    qslastTimeSettingBeingChanged="";//最新定值更改时间字符串，“关于”页面
    timesofNoChangeOfProessBar=0;//进度条无更新时间计数，用来判断更新文件时是否超时
    timesofRetryReloadDarFiles=0;//进度条重试次数，用来判断重传文件是否超过规定次数
    bSkipUploadNamedefine=false;//标记是否跳过namedefine文件
    showmimicByKey=false;//标记是否使用键盘调出主接线图
    bshowDlgofRetryMessage=true;//是否显示超时重试对话框
    bsavefiletousb=false;//标记是否传送文件到USB
    bsendMessageToSerial=false;
    breadMessageFromSerial=false;
    bstartUploadFiles=false;//标记是否开始读翻译文件，timebase获取完license后经过一段时间开始读文件
    iProcessBarTimeoutCount=0;//进度条超时计数器
    iProcessBarPre=0;//进度条上一次更新的前值
    isConnectToMpu=false;//标记是否和MPU正常通讯
    bshowUpgradeMPUMessage=false;//标记是否正在升级MPU（暂时没有使用）
    isShowMessageFromReport=false;//标记是否显示报告页面（暂时没有使用）
    bOpenUpdatePage=false;//标记是否正在显示升级页面，用来阻止升级页面超时退回到主页面
    bDownloadDisturbance=false;//标记是否正在下载录波文件，用来阻止返回主页面
    bleaveDisturbance=false;//标记是否离开了录波页面，用来实现当离开录波页面后停止传输文件
    bStartGetDisturbance=false;
    bshowUpdate=false;//标记是否显示升级页面，用来阻止返回主接线图
    retrygetdevicenamefromNamedefine=0;//namedefine自动重传计数
    retrygetdevicenamefromParaconf=0;//Paraconf自动重传计数
    retrygetdevicenamefromRelayDisp=0;//RelayDisp自动重传计数
    resettouchpadCount=0;//重置触摸板计数，用来判断触摸板是否损坏（暂时没有使用）
    mainButtonHasFocus=false;//标记是否聚焦了主页上的图标，用来阻止当主页被隐藏时误操作主页上的图标（主要是键盘误操作）
    skipOnceBecauseMessageUpgradeMPU=false;//标记升级mpu时阻止键盘操作回车
    MessageOfSynchronizingisFocusIn=false;//标记同步对话框有没有被聚焦
    bNameDefineIsExist=true;//标记namedefine是否存在（测试用的）
    bInScreenShow=false;//测试用的
    bStartCloneData=false;
    bStartCloneDataTask=false;
    bStartRestorData=false;
    bStartRestorDataTask=false;

    bSKipRefreshLCDBackLightOffOnce=false;
    countOfReceiveHeatBeat=0;


    QFile file("/usr/local/disablewdog");

    if(file.exists())
    {
        QString flagfile = QString("rm -f /usr/local/disablewdog");
        QProcess::startDetached(flagfile);

        disableWatchDog=true;
    }

    //设置背景颜色

    QPalette paMain(this->palette());
    if(iColorStyle==1)
       paMain.setColor(QPalette::Background,QColor(80,120,200));
    else
#ifdef Q_OS_LINUX
        paMain.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_R_2,TITLE_BACK_COLOR_G_2,TITLE_BACK_COLOR_B_2));

#else
        paMain.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_B_2,TITLE_BACK_COLOR_G_2,TITLE_BACK_COLOR_R_2));

#endif

    //标记近地远方状态
    iLocal_Remote = 0;  //0 Local ,1 Remote, other illegal

    pKeyviaMainWindow = this;//保存主页面指针，全局变量
    bMenuInited = false;//暂时没有使用
    bHaveShowedMimic = false;//是否正在显示主接线图，用来更新定时器
    bShowMimic = false;//是否显示主接线图，用来标记是否进入主接线图
    bBackLightOff = false;//背光是否关闭
    bKeysTest = false;//是否正在进行按键测试，用来测试键盘的时候阻止按键操作
    mimic_quick_key = No_KEY_KEYVIA;//主接线图上的快捷键

    wMPUParaConfCheck = 0xFFFF;
    wMPURelayDispCheck = 0xFFFF;
    wLocalParaConfCheck = 0xFFFF ;
    wLocalRelayDispCheck = 0xFFFF;

    iTimeShowMimic = -1;//初始化返回主接线图时间
    iBackLightLeave = 6;//屏幕亮度值
    iTimeBackLightOff = 60000;//初始背光时间

    iShowUpdatePageOnMain=0;

    QPixmapCache::setCacheLimit(1000);//pixmap缓冲区大小，如果不设制可能会出现无法load的情况

    //以下方法打开数字键盘
    lfrmNum = new frmNum();//软键盘 在主线程
    pNumWidget = lfrmNum;//保存软键盘的指针
    lfrmNum->setRot(screenrot);
    pNumWidget->showforwardback();//默认打开光标左移右移按钮

    connect(this,SIGNAL(focusChanged(QWidget*,QWidget*)),lfrmNum,SLOT(focusChanged(QWidget*,QWidget*)));//判断焦点转换，如果从一个空焦点转为控件焦点那么就打开软键盘

    //Keyboard
#ifdef Q_OS_LINUX
    keys = new KeyviaKey();//实体按键在另一个线程，因为需要阻塞读取/dev/input/event2

    QString keydevice = QString("/dev/input/event2");
    if(true == keys->initDevice(keydevice))
    {
        keysThread = new QThread();
        keys->moveToThread(keysThread);
        keys->start(QThread::LowPriority);
    }

    Keyviakernelcom *kernelcom=new Keyviakernelcom();//触摸板监视和重启线程，利用驱动留下的接口重启触摸板
    QThread *kernelcomThread = new QThread();
    kernelcom->moveToThread(kernelcomThread);
    kernelcom->start(QThread::HighPriority);
    connect(kernelcom,SIGNAL(resetTouchpadSignal()),this,SLOT(recivedResetTouchpadSlot()));

    KeyviaScanTouchPad *ScanTouchPad=new KeyviaScanTouchPad();
    ScanTouchPad->start(QThread::HighPriority);

#ifdef Q_OS_LINUX
   // KeyviaShell *keyviaShell=new KeyviaShell();
   // keyviaShell->start();
#endif

    KeyviavirtualPushButton *virtualPushButtonKeys=new KeyviavirtualPushButton(this);
    connect(keys,SIGNAL(sentKeyEvent(input_event)),virtualPushButtonKeys,SLOT(getInputMessage(input_event)));
    connect(virtualPushButtonKeys,SIGNAL(ev_siganl(input_event)),this,SIGNAL(ev_siganl(input_event)));


#else
    keys = new QLabel;
#endif
    //leds

    moduleobject = new CModuleObj();//翻译文件解析
    moduleobject->DeviceNameList.loadlocal=false;
    moduleobject->DeviceNameList.bfinish=false;
    moduleobject->DeviceNameList.bGetDeviceNameFromMPU=false;
    moduleobject->DeviceNameList.bGetNameDefineName=false;
    moduleobject->DeviceNameList.bGetParaConfName=false;
    moduleobject->DeviceNameList.bGetRelayDispName=false;

    char temp[10]="";
    memcpy(moduleobject->DeviceNameList.NameDefineName,temp,10);
    memcpy(moduleobject->DeviceNameList.ParaConfName,temp,10);
    memcpy(moduleobject->DeviceNameList.RelayDispName,temp,10);


    loadUserPasswordData();//默认密码
    updateGlobaldata();     //从globaldata.xml中读取配置文件位置
    setLocalDarFilePath();  //set path;
    getLocalDarCheck();     //检查dar文件是否匹配

    loadLcdini();//更新lcdini记载的参数

//    updateConfigFile();     //更新数据库翻译等翻译文件

    //没有连接到服务器
    isConnectedToService = false;//置标志位

#ifdef Q_OS_LINUX
    if((iLinkType==1))
     communicationType = NetConnect;//linux为串口，windows为网口
    else
     communicationType = SerialConnect;//linux为串口，windows为网口
#else
    communicationType = NetConnect;
#endif
    pTcpSocket = new keyviaTcpSocket(this);//创建tcp socket
    //f =true;
#if defined(Q_OS_WIN)
    QString name = QString("COM2");
    pSerialCom = new Win_QextSerialPort(name,  QextSerialBase::Polling);
#endif
#ifdef Q_OS_LINUX
    QString name = QString("/dev/ttymxc2");
    pSerialCom = new Posix_QextSerialPort(name,  QextSerialBase::Polling);
#endif
#ifdef Q_OS_LINUX
    leds = new KeyviaLed();//LED也在主线程，尝试挪到另一个线程，容易出问题（理想状态下LED和GUI线程分离不影响，实际有很大影响，且容易出现定时器错误），资源消耗不大就留下来了

    connect(kernelcom,SIGNAL(setPinDirectionInput()),leds,SLOT(setPenPinInDirection()),Qt::QueuedConnection);
    connect(kernelcom,SIGNAL(setPinDirectionOutput()),leds,SLOT(setPenPinOutDirection()),Qt::QueuedConnection);
#endif


    pTcpReceiveThread = new CTcpReceiveThread(communicationType, pTcpSocket, pSerialCom);//接收线程
#ifdef Q_OS_LINUX
    connect(pTcpReceiveThread, SIGNAL(Rxd_LedsMessage(TRXMessage)),leds,SLOT(receiveLeds(TRXMessage)),Qt::QueuedConnection);
    connect(pTcpReceiveThread, SIGNAL(sendHeatBeat()),leds,SLOT(receiveHeatBeat()));
#endif
    pTcpReceiveThread->start();


    connect(pTcpSocket, SIGNAL(connected()), pTcpReceiveThread, SLOT(startRead()));
    connect(this, SIGNAL(startCommunication()), pTcpReceiveThread, SLOT(startRead()));
    connect(pTcpSocket, SIGNAL(disconnected()), this, SLOT(dicconnectedService()));
    connect(pTcpSocket, SIGNAL(disconnected()), pTcpReceiveThread, SLOT(stopRead()));
    connect(this, SIGNAL(stopCommunication()), pTcpReceiveThread, SLOT(stopRead()));

    pSendObject = new CSendObject(communicationType, pTcpSocket, pSerialCom);//发送线程

    if (NULL == pSendObject)//如果没有创建成功那么终止运行
    {
        return ;
    }

    pSendObject->start();

    connect(pTcpReceiveThread, SIGNAL(sendMessage(TRXMessage)),this, SLOT(addTXMessageToList(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_setHMIconfigReadFromMpuMessage(TRXMessage)),this, SLOT(recivedreadHMIconfigFromMPU()));
    connect(pTcpReceiveThread, SIGNAL(Rxd_setHMIconfigGetFromMpuMessage(TRXMessage)),this, SLOT(recivedsetHMIconfigFromMPU(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_updateHMIfromPCMessage(TRXMessage)),this, SLOT(recivedUpdateHMIfromPC(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_recivedFunKeyMessage(TRXMessage)),this, SLOT(recivedFunKeyMessageSlot(TRXMessage)));

    connect(pTcpReceiveThread, SIGNAL(Rxd_getconfigFromHMIinWindowsMessage(TRXMessage)),this, SLOT(recivedReadconfigFromHMIinWindows(TRXMessage)));

    connect(this, SIGNAL(sendHMIconfigMessage(TRXMessage)),this, SLOT(addTXMessageToList(TRXMessage)));
    connect(this, SIGNAL(sendHMIStartMessage(TRXMessage)),this, SLOT(addTXMessageToList(TRXMessage)));

    pTransimitObject = new CTransimitFile();//文件下载上传线程

    pTransimitObject->moveToThread(pSendObject->thread());


   // QThread *pLedsThread=new QThread();
#ifdef Q_OS_LINUX
   // leds->moveToThread(pLedsThread);
#endif
   // pLedsThread->start();
   // pLedsThread->setPriority(QThread::HighPriority);


   // pThread = new QThread();
   // pSerialCom->moveToThread(pThread);
   // pThread->start();


/*
    QThread *pTransimitObjectThread=new QThread();
    pSendObject->moveToThread(pTransimitObjectThread);
    pTcpReceiveThread->moveToThread(pTransimitObjectThread);
    pTcpSocket->moveToThread(pTransimitObjectThread);
    pTransimitObject->moveToThread(pTransimitObjectThread);

    pTransimitObjectThread->start();
    pTransimitObjectThread->setPriority(QThread::HighPriority);

*/


//    QThread *pTcpSocketThread=new QThread();
//    pTransimitObject->moveToThread(pTcpSocketThread);
//    pTcpSocketThread->start();
//    pTcpSocketThread->setPriority(QThread::HighPriority);


//    QThread *pReceiveThreadd=new QThread();
//    pTcpReceiveThread->moveToThread(pReceiveThreadd);
//    pReceiveThreadd->start();
//    pReceiveThreadd->setPriority(QThread::LowPriority);

//    QThread *pSendThreadd=new QThread();
//    pSendObject->moveToThread(pSendThreadd);
//    pSendThreadd->start();
//    pSendThreadd->setPriority(QThread::LowPriority);

    connect(pTransimitObject, SIGNAL(sendTransimitMessage(TRXMessage)), this, SLOT(addTXMessageToList(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_uploadFileMessage(TRXMessage)), pTransimitObject, SLOT(ReceveMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_downloadFileMessage(TRXMessage)), pTransimitObject, SLOT(ReceveMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_downloadFileByMPUMessage(TRXMessage)), pTransimitObject, SLOT(ReceveMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_transptTransimiteMessage(TRXMessage)), pTransimitObject, SLOT(ReceveMessage(TRXMessage)));

    connect(pTcpReceiveThread, SIGNAL(Rxd_inChannelManualMessage(TRXMessage)), this, SLOT(ReceveMessage(TRXMessage)));



    connect(pTcpReceiveThread, SIGNAL(sendHeatBeat()),pTransimitObject,SLOT(receiveHeatBeat()));
    connect(pTcpReceiveThread, SIGNAL(sendHeatBeat()),this,SLOT(receiveHeatBeat()));

#ifdef Q_OS_LINUX
    connect(pTransimitObject,SIGNAL(getRemotePoint(WORD,WORD)),ScanTouchPad,SLOT(writePointToTouchPad(WORD,WORD)));
    connect(leds,SIGNAL(receiveLedsMessage(TRXMessage)),pTransimitObject,SLOT(updataLEDstatusToPC(TRXMessage)));
#endif


    //然后再进行文件传输的函数连接

    connect(this, SIGNAL(setTransmitThreadStatus(bool)), this->pTransimitObject,
            SLOT(setTransmitStatus(bool)));
    connect(this, SIGNAL(setTransmitThreadStatus(bool,bool)), this->pTransimitObject,
            SLOT(setTransmitStatus(bool,bool)));

    connect(this, SIGNAL(startUploadFile(TFileTransmitMessage)), this->pTransimitObject,
            SLOT(startTransimitFile(TFileTransmitMessage)));
    connect(this->pTransimitObject, SIGNAL(FinishUploadTransimitFile(bool)),
            this, SLOT(finishUploadFile(bool)));
    connect(this->pTransimitObject, SIGNAL(skipUploadNamedefine()),
            this, SLOT(skipUploadNamedefineslot()));
    connect(this->pTransimitObject, SIGNAL(skipUploadpara()),
            this, SLOT(skipUploadparaSlot()));
    connect(this->pTransimitObject, SIGNAL(skipUploadrelay()),
            this, SLOT(skipUploadrelaySlot()));
    connect(this->pTransimitObject, SIGNAL(skipUploadBDlang()),
            this, SLOT(skipUploadBDLangslot()));

    connect(this, SIGNAL(startTransmitFileToUSB(TFileTransmitMessage)), this->pTransimitObject,
            SLOT(startTransimitFile(TFileTransmitMessage)));
    connect(this, SIGNAL(startTransmitFileToWindows(TFileTransmitMessage)), this->pTransimitObject,
            SLOT(startTransimitFileToWindows(TFileTransmitMessage)));



    currentLanguage = EN;//默认语言是英文
    SwitchDBLanguage();//切换数据库语言

    initLanguageFile();//读取当前是哪种语言，然后刷新


    SynchronizingMessage = new KeyviaNoteBox(this);//文件同步框
    SynchronizingMessage->setGeometry(50,200,360,150);
    SynchronizingMessage->setText(tr("Starting...."));


    SynchronizingMessage->pBtnSave->setObjectName("MessageOfSynchronizing");
    SynchronizingMessage->pBtnSave->installEventFilter(this);

    connect(pTransimitObject, SIGNAL(KeyviaNoteBoxSetRange(int)),SynchronizingMessage,SLOT(setProcessBarRange(int)));
    connect(pTransimitObject, SIGNAL(KeyviaNoteBoxSetValue(int)),SynchronizingMessage,SLOT(setProcessBarValue(int)));
    connect(this, SIGNAL(setProgressBarVisible(bool)),SynchronizingMessage,SLOT(setProcessBarShow(bool)));
    connect(this, SIGNAL(setProgressBarName(QString)),SynchronizingMessage,SLOT(setProcessBarName(QString)));
    connect(this, SIGNAL(setProgressBarBtnshow(bool)),SynchronizingMessage,SLOT(setProcessBarBtnshow(bool)));

    transmitBMPtoUSBBox = new KeyviaNoteBox();//保存截图到USB进度条和提示框
    transmitBMPtoUSBBox->setGeometry(50,200,360,150);
    transmitBMPtoUSBBox->setText(tr("Saving"));
    transmitBMPtoUSBBox->hide();

    connect(pTransimitObject, SIGNAL(KeyviaNoteBoxSetRange(int)),transmitBMPtoUSBBox,SLOT(setProcessBarRange(int)));
    connect(pTransimitObject, SIGNAL(KeyviaNoteBoxSetValue(int)),transmitBMPtoUSBBox,SLOT(setProcessBarValue(int)));
    connect(pTransimitObject, SIGNAL(HideKeyviaNoteBox()),this,SLOT(setHideKeyviaNoteBox()));
    connect(pTransimitObject, SIGNAL(FailedSaveImageToUsb()),this,SLOT(showErrOfFailedSaveImageSlot()));


    connect(this, SIGNAL(settransmitBMPProgressBarVisible(bool)),transmitBMPtoUSBBox,SLOT(setProcessBarShow(bool)));
    connect(this, SIGNAL(settransmitBMPProgressBarName(QString)),transmitBMPtoUSBBox,SLOT(setProcessBarPreName(QString)));
    connect(this, SIGNAL(settransmitBMPProgressBarBtnshow(bool)),transmitBMPtoUSBBox,SLOT(setProcessBarCloseBtnshow(bool)));


    QPalette paMessage(this->palette());
    paMessage.setColor(QPalette::Background,QColor(80,120,200));

    //提示license不正确对话框
    VoidLicensemessage=new QMessageBox(QMessageBox::Warning, "Warning", tr("Void License") , QMessageBox::Close, this);
    VoidLicensemessage->setButtonText(QMessageBox::Close,tr("Close"));
    VoidLicensemessage->hide();
    VoidLicensemessage->setAutoFillBackground(true);
    VoidLicensemessage->setPalette(paMessage);

    MakeBackUpFilemessage=new QMessageBox(QMessageBox::Warning, "Warning", tr("Make") , QMessageBox::Close);
    MakeBackUpFilemessage->setButtonText(QMessageBox::Close,tr("Close"));
    MakeBackUpFilemessage->button(QMessageBox::Close)->hide();
    MakeBackUpFilemessage->hide();
    MakeBackUpFilemessage->setAutoFillBackground(true);
    MakeBackUpFilemessage->setPalette(paMessage);
    MakeBackUpFilemessage->move(140,200);
    timeOutCountHideMakeBackUpFilemessage=0;
    timeOutCountLinkStatusToPC=0;
    timeOutTmpCountLinkStatusToPC=1;


    connect(pTransimitObject,SIGNAL(setMakeBackUpFilemessageVisible(bool)),this,SLOT(ShowMakeBackUpFilemessage(bool)));
    connect(pTransimitObject,SIGNAL(setMakeBackUpFilemessageText(QString)),this,SLOT(setMakeBackUpFilemessageText(QString)));


    //文件更新完成后提示等待几秒
    reloadMainMessage=new QMessageBox(QMessageBox::Warning, "Warning", tr("Waiting ") , QMessageBox::Close, this);
    reloadMainMessage->removeButton(reloadMainMessage->button(QMessageBox::Close));
    reloadMainMessage->hide();
    reloadMainMessage->setAutoFillBackground(true);
    reloadMainMessage->setPalette(paMessage);

    updateConfigFile();     //从配置文件中获取信息
    loadCurrentUseMimic(); //读取当前主接线图

    loadKeyMimic();//更新主接线图上的各个信息条显示隐藏信息
    refreshLanguageFile();//刷新下语言
    initMimicNames();//刷新下主接线图文件集内的主接线图列表


    initLoadImage();//读取主页上的图标并且放在缓冲区

    //时区获取 License

    pKeyviaHmiTime = new KeyviaTimeBase();
    connect(pTcpReceiveThread, SIGNAL(Rxd_OK_setNetconfigMessage(TRXMessage)), pKeyviaHmiTime, SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_getRemoteLocalMessaget(TRXMessage)), pKeyviaHmiTime, SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_setRemoteLocalMessaget(TRXMessage)), pKeyviaHmiTime, SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_DeviceTypeMessage(TRXMessage)), pKeyviaHmiTime, SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pKeyviaHmiTime,SIGNAL(sendGetRemoteLocalControlMode(TRXMessage)),this,SLOT(addTXMessageToList(TRXMessage)));
    connect(pKeyviaHmiTime,SIGNAL(sendSetNetConfigMessage(TRXMessage)),this,SLOT(addTXMessageToList(TRXMessage)));
    connect(pKeyviaHmiTime,SIGNAL(sendSetUsersPasswordMessage(TRXMessage)),this,SLOT(addTXMessageToList(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_VersionMessage(TRXMessage)), pKeyviaHmiTime, SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_HardwareMessage(TRXMessage)),pKeyviaHmiTime,SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_getAccessMessage(TRXMessage)), pKeyviaHmiTime, SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pKeyviaHmiTime,SIGNAL(sendGetLicenseMessage(TRXMessage)),this,SLOT(addTXMessageToList(TRXMessage)));
    connect(pKeyviaHmiTime,SIGNAL(sendGetaActiveAreaMessage(TRXMessage)),this,SLOT(addTXMessageToList(TRXMessage)));
    connect(pKeyviaHmiTime,SIGNAL(sendGetUsersPasswordMessage(TRXMessage)),this,SLOT(addTXMessageToList(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_LicenseMessage(TRXMessage)),pKeyviaHmiTime,SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_SETAreaMessage(TRXMessage)),pKeyviaHmiTime,SLOT(receiveTimeBaseMessage(TRXMessage)));

    connect(pKeyviaHmiTime,SIGNAL(sendTimeBaseMessage(TRXMessage)),this,SLOT(addTXMessageToList(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_SystemCfgMessage(TRXMessage)),pKeyviaHmiTime,SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_clockMessage(TRXMessage)),pKeyviaHmiTime,SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_ABSclockMessage(TRXMessage)),pKeyviaHmiTime,SLOT(receiveTimeBaseMessage(TRXMessage)));
    connect(pTcpReceiveThread, SIGNAL(Rxd_getRemoteLocalControlModeMessage(TRXMessage)),pKeyviaHmiTime,SLOT(receiveTimeBaseMessage(TRXMessage)));

    connect(pKeyviaHmiTime,SIGNAL(BackLightOffSignal()),this,SIGNAL(CloseAuthWindowSignal()));


    connect(this,SIGNAL(signalLightOffDialog()),pKeyviaHmiTime,SLOT(timeDoneLCDBackLightOff()));

    initMainWidget();//创建主页面

    ShowEnableButton();//功能是是否使能升级页面按钮



    connect(this,SIGNAL(refreshLcdLightOffTime()),pKeyviaHmiTime,SLOT(refreshLcdLightOffTime()),Qt::DirectConnection);
    connect(this,SIGNAL(startLcdLightOffTime()),pKeyviaHmiTime,SLOT(startLcdLightOffTime()),Qt::DirectConnection);



#ifdef Q_OS_LINUX
    connect(keys,SIGNAL(sendMessage(TRXMessage)),this, SLOT(addTXMessageToList(TRXMessage)));

    connect(keys,SIGNAL(signalRefreshRebootDeviceCold()),pKeyviaHmiTime,SLOT(refreshRebootDeviceColdTime()));
    connect(keys,SIGNAL(signalStopRebootDeviceCold()),pKeyviaHmiTime,SLOT(stopRebootDeviceColdTime()));

    connect(keys,SIGNAL(signalRefreshRebootDeviceHot()),pKeyviaHmiTime,SLOT(refreshRebootDeviceHotTime()));
    connect(keys,SIGNAL(signalStopRebootDeviceHot()),pKeyviaHmiTime,SLOT(stopRebootDeviceHotTime()));

    connect(keys,SIGNAL(saveScreenToUsbSignal(int)),this,SLOT(saveScreenToUsbSlot(int)));
    connect(keys,SIGNAL(LedTestSignal(int)),this,SLOT(LedTestSlot(int)));
#endif


    connect(this,SIGNAL(restartMimicTime()),pKeyviaHmiTime,SLOT(refreshMimicTime()));
    connect(this,SIGNAL(startMimicTime()),pKeyviaHmiTime,SLOT(startMimicTime()));
    connect(this,SIGNAL(stopMimicTime()),pKeyviaHmiTime,SLOT(stopMimicTime()));
    connect(this,SIGNAL(signalshowMimicDialog()),this,SLOT(showMimicDialog()));
    connect(pKeyviaHmiTime,SIGNAL(sendShowMimic()),this,SLOT(showMimicDialog()));
//    connect(pTcpReceiveThread, SIGNAL(sendHeatBeat()),this,SLOT(firstShowMimicDialog()));



//    preturnmimicTimer = new QTimer(this);//创建返回主接线图定时器
//    connect(preturnmimicTimer, SIGNAL(timeout()), this, SLOT(restartMimicTimeBytimer()));
//    preturnmimicTimer->start(1000);
    bcanBeRestartReturnmimicTimer=false;
    connect(this,SIGNAL(reUpLoadDarfiles()),pTransimitObject,SLOT(retrystartTransimitFileSlot()));

    message=new QMessageBox;//主页面的消息框
    urgentMessageFromReport=new QMessageBox;//突发消息对话框（暂时没有使用）
    urgentMessageFromReport->hide();



    QString setStyleSheetstr;
#ifdef Q_OS_LINUX
    setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200);}";
#else
     setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80);}";
#endif

    urgentMessageFromReport->setIcon(QMessageBox::Warning);
    urgentMessageFromReport->setButtonText(QMessageBox::Close,tr("Close"));
    urgentMessageFromReport->setStyleSheet(setStyleSheetstr);

//    QTimer *refreshUrgentMessageByQueuenTimer=new QTimer;//定时刷新是否有突发消息
//    connect(refreshUrgentMessageByQueuenTimer,SIGNAL(timeout()),this,SLOT(refreshUrgentMessageByQueuen()));
//    refreshUrgentMessageByQueuenTimer->start(1000);

    connect(this,SIGNAL(setProcessBarTimeoutSlotSignal()),this,SLOT(setTimeoutKeyviaNoteBox()));
#ifdef Q_OS_LINUX
    connect(this,SIGNAL(startLedsTestSignal()) ,((MainWindow*)(pKeyviaMainWindow))->leds ,SLOT(keyviaLedTest2()),Qt::DirectConnection);
#endif

//    QTimer *ReconnectToMPUTimer=new QTimer;//定时检查通讯是否中断，中断后需要重连
//    connect(ReconnectToMPUTimer,SIGNAL(timeout()),this,SLOT(timeOutReconnectToMPU()));


//    QTimer *relaySignalTimer=new QTimer;//定时检查通讯是否中断，中断后需要重连
//    connect(relaySignalTimer,SIGNAL(timeout()),this,SLOT(sendRelaySignalFromMainWindow()));
//    relaySignalTimer->start(200);

//    refreshHMIQnTimer=new QTimer;//定时刷新hmiqn（目前仅在进入主接线图和配置页面的时候重读下hmiqn）
//    connect(refreshHMIQnTimer,SIGNAL(timeout()),this,SLOT(uploadHMIQnFiles()));
//    refreshHMIQnTimer->start(1000);


    bGetNamedefine=false;
    bStartGetNamedefine=false;

    bGetParaConf=false;
    bStartGetParaConf=false;

    bGetRelayDisp=false;
    bStartGetRelayDisp=false;


    if(qByteArrayCurrentLanguage=="nouse")
        dbLangFileName= "DB_lang_en-en.dar";
    else
        dbLangFileName = "DB_lang_"+ qByteArrayCurrentLanguage.toUpper()+".dar";

    dbLangFileName = dbLangFileName.toLower();

//    QTimer *uploadDarFileListTimer=new QTimer;//定时刷新数据库翻译文件
//    connect(uploadDarFileListTimer,SIGNAL(timeout()),this,SLOT(uploadDarFileList()));//定时刷新待更新文件
//    connect(uploadDarFileListTimer,SIGNAL(timeout()),this,SLOT(firstShowMimicDialog()));//定时刷新待更新文件
//    connect(uploadDarFileListTimer,SIGNAL(timeout()),this,SLOT(timeOutHideBackUpFilemessage()));//定时刷新待更新文件
//    connect(uploadDarFileListTimer,SIGNAL(timeout()),this,SLOT(timeOutShowLinkStatusToPC()));//定时刷新待更新文件


//    uploadDarFileListTimer->start(1000);

    connect(this, SIGNAL(stopTransimitFileSignal()), pTransimitObject,SLOT(stopTransimitFileSlot()));//连接停止传输文件

    initGlobalData();//初始化全局变量


#ifdef Q_OS_LINUX
    //同步两个分区的文件
    syncfiles("dcp3");
    syncfiles("recoverymode");
    syncfiles("config/lcd.ini");
    syncfiles("mimic/currentUseMimic.ind");
    syncfiles("mimic/KeyMimic.ind");
    syncfiles("config/Lan/lang_zh-cn.qm");
    syncfiles("config/Lan/language.ind");
    syncfiles("log/log.list");
    syncfiles("tslib1.7/etc/pointercal");

    CheckUpdateSHfile();//检查升级脚本是不所最新的，如果不是，那么更新成最新的
#endif


    QTimer::singleShot(10000,this,SLOT(ShowEnableButton()));//10秒后放开主页面图标的点击权限，防止出现更新文件的时候进入字页面导致出问题
    QTimer::singleShot(20000,this,SLOT(deletHMIlogFlagAfterStartUp()));//60秒后放开主页面图标的点击权限，防止出现更新文件的时候进入字页面导致出问题


     bFinishLoadMain=true;//标记程序（主要是主页）已经启动完毕

    hideMainButton=new QPushButton;
    hideMainButton->hide();
    connect(hideMainButton,SIGNAL(clicked(bool)),this,SLOT(showMainByPC()));

#ifdef Q_OS_LINUX

    //和recovery内的日志管理模块通讯
    hmilog=new CHmiLogObject(this);
#ifdef Q_OS_LINUX
    hmilog->intLogTranslateList();
#endif


    QThread *phmilogThread=new QThread();
    hmilog->moveToThread(phmilogThread);
    phmilogThread->start();
    phmilogThread->setPriority(QThread::LowPriority);

    connect(this,SIGNAL(apendHMIlog(int,QString,QString)),hmilog,SLOT(apendHMIlog(int,QString,QString)));
    connect(this,SIGNAL(apendHMIlog(int,int,QByteArray,QByteArray)),hmilog,SLOT(apendHMIlog(int,int,QByteArray,QByteArray)));

    memset(&recovery_status,0,sizeof(deviceStatus));
    //linux下和recovery通讯，用来确定主程序是否正常工作
    QDBusConnection::sessionBus().connect(QString(), QString("/test"), "net.connman", "toMainRepaint", this, SLOT(RepaintMain(void)));
    QDBusConnection::sessionBus().connect(QString(), QString("/appmessage"), "com.appmessage.return", "appmessage", this, SLOT(service_get_recovery_message(QByteArray)));
    service_get_device_status();
    service_listen();

#endif


    connect(pTransimitObject, SIGNAL(receivedMessageFromPC()),this,SLOT(receivedMessageLinkToPC()));

    ui->TitleNameLabel->setText(tr("PC ON LINE"));
    ui->TitleNameLabel->setHidden(true);

    pTcpSocket->start();
    //建立通讯连接
    establishCommunication();//各个通讯线程建立完成后，建立通讯链接
//    ReconnectToMPUTimer->start(1000);


    reportwidget = new KeyviaFrameBase(this);//创建隐藏的报告页面
    reportwidget->hide();
    this->repaint();
    reportwidget->initReport();
    connect(reportwidget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    bMainShow = true;


    QTimer *mainWindowTimer=new QTimer(this);//定时刷新数据库翻译文件
    connect(mainWindowTimer,SIGNAL(timeout()),this,SLOT(mainWindowTimerSlot()));
    mainWindowTimer->start(1000);
    countOfReceiveHeatBeat=0;


    b_show_report_test=false;
    QTimer *testReportPageTimer=new QTimer(this);//定时刷新数据库翻译文件
    connect(testReportPageTimer,SIGNAL(timeout()),this,SLOT(testReportPage()));
    testReportPageTimer->start(1000);

}

void MainWindow::testReportPage()
{

return;
        TRXMessage message;
        message.type = 0;
        message.id = ID_SETINCHNNELMANUAL;

        addTXMessageToList(message);



    return;



    if(!bStartTestReport)
        return;


    if(b_show_report_test)
    {
        b_show_report_test=false;

        reportwidget->hide();
        showMainDelay();
    }
    else
    {
        b_show_report_test=true;
        showReport2Dialog();
    }

}


void MainWindow::mainWindowTimerSlot()
{

    //qDebug()<<"mainWindowTimerSlot";

    service_listen();

    restartMimicTimeBytimer();

    timeOutReconnectToMPU();

    uploadDarFileList();//定时刷新待更新文件
    firstShowMimicDialog();//定时刷新待更新文件
    timeOutHideBackUpFilemessage();//定时刷新待更新文件
    timeOutShowLinkStatusToPC();//定时刷新待更新文件

    refreshUrgentMessageByQueuen();

    uploadHMIQnFiles();

    clearMarkSKipRefreshLCDBackLightOff();

    appendStartUpLog();


    //service_get_device_status();

}

/*********************************************************************************************
*函数名 : signal_handler
*函数功能描述 : 崩溃记录函数，当收到程序崩溃的信号后，进入本函数处理并写入文件
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void MainWindow::signal_handler(int signo)
{

    #ifdef Q_OS_LINUX

    QDateTime datetime = QDateTime::currentDateTime().toLocalTime();
    QString text_stream;
    text_stream = QString("[%1]").arg(datetime.toString("yyyy-MM-dd HH:mm:ss"));
    text_stream += "\r\n";
    text_stream +=QString("[crash HMI version: %1]").arg(HMI_VERSION) ;
    text_stream += "\r\n";
    text_stream +=QString("[crash signal number: %1]").arg(signo) ;
    text_stream += "\r\n";



    const int len=1024;
    void *func[len];
    size_t size=0;
    size_t i;
    char **funs;

    signal(signo,SIG_DFL);
    size=backtrace(func,len);
    funs=(char**)backtrace_symbols(func,size);

    for(i=0;i<size;++i)
    {
        text_stream+=QString::number(i+1)+QString(funs[i])+"\n";

    }
    free(funs);

    text_stream += "\r\n";

    QDir dir("/usr/local/log");
    if(!dir.exists())
    {
        dir.mkpath("/usr/local/log");
    }

    QFile file("/usr/local/log/SystemError.txt");

    if(file.size()>10240)//限制大小为10k，大约可记录50条
    {
        if(file.open(QIODevice::ReadWrite))
        {

            int size=file.size();

            file.seek(size-10240);

            QByteArray FileDate=file.read(10240);
            file.close();

            if(file.open(QIODevice::WriteOnly))
            {
                file.write(FileDate);
                file.close();
            }
        }
    }

    if(file.open(QIODevice::Append))
    {
        file.write(text_stream.toUtf8());

        file.close();
    }

    exit(0);
#else
    (void)signo;
#endif


}


/*********************************************************************************************
*函数名 : ～MainWindow
*函数功能描述 : 析构函数
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
MainWindow::~MainWindow()
{
    delete ui;
}
/*********************************************************************************************
*函数名 : syncfiles
*函数功能描述 : 同步两个分区的文件，保持一致
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::syncfiles(QString path)
{
#ifdef Q_OS_LINUX
    QDir dir("/usr/mmcblk1p6/");//首先判断在哪个文件夹
    if(dir.exists())
    {
        //对比MD5值
        QFile synSrc(QDir::currentPath()+"/"+path);
        QFile synDst("/usr/mmcblk1p6"+QDir::currentPath()+"/"+path);
        synSrc.open(QIODevice::ReadOnly);
        synDst.open(QIODevice::ReadOnly);
        QByteArray baSrc = QCryptographicHash::hash(synSrc.readAll(), QCryptographicHash::Md5);
        QByteArray baDst = QCryptographicHash::hash(synDst.readAll(), QCryptographicHash::Md5);
        synDst.close();
        synSrc.close();

        //如果不一致，同步文件
        if(baSrc!=baDst)
        {
            QProcess::execute("rm /usr/mmcblk1p6"+QDir::currentPath()+"/"+path);
            QProcess::execute("sync");
            synDst.open(QIODevice::WriteOnly);
            synSrc.open(QIODevice::ReadOnly);
            synDst.write(synSrc.readAll());
            synSrc.close();
            synDst.close();

            QProcess::execute("chmod 777 /usr/mmcblk1p6"+QDir::currentPath()+"/"+path);

            qDebug()<<"sync mmcblk1p6 "+QDir::currentPath()+"/"+path;
        }
    }

    //判断是不是在另一个分区
    QDir dir2("/usr/mmcblk1p7/");
    if(dir2.exists())
    {
        QFile synSrc(QDir::currentPath()+"/"+path);
        QFile synDst("/usr/mmcblk1p7"+QDir::currentPath()+"/"+path);
        synSrc.open(QIODevice::ReadOnly);
        synDst.open(QIODevice::ReadOnly);
        QByteArray baSrc = QCryptographicHash::hash(synSrc.readAll(), QCryptographicHash::Md5);
        QByteArray baDst = QCryptographicHash::hash(synDst.readAll(), QCryptographicHash::Md5);
        synDst.close();
        synSrc.close();

        //如果不一致就同步
        if(baSrc!=baDst)
        {
            QProcess::execute("rm /usr/mmcblk1p7"+QDir::currentPath()+"/"+path);
            QProcess::execute("sync");
            synDst.open(QIODevice::WriteOnly);
            synSrc.open(QIODevice::ReadOnly);
            synDst.write(synSrc.readAll());
            synSrc.close();
            synDst.close();

            QProcess::execute("chmod 777 /usr/mmcblk1p7"+QDir::currentPath()+"/"+path);

            qDebug()<<"sync mmcblk1p7 "+QDir::currentPath()+"/"+path;
        }
    }
#else
   (void)path;
#endif
}
/*********************************************************************************************
*函数名 : CheckUpdateSHfile
*函数功能描述 : 检查升级脚本是否需要更新
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::CheckUpdateSHfile()
{
    QProcess ps;
    ps.start("ps -ef");

    if(ps.waitForFinished())//首先不能在升级时检查升级脚本
    {
        QByteArray result = ps.readAll();
        char temp[14];
        memset(temp,'\0',14);

        for(int i=0;i<result.length()-13;i++)
        {
            memcpy(temp,result.data()+i,13);

            if(QString(temp)=="updatafile.sh")
                return;

        }

        //先将存储在updatafilesh数组内的内容拷贝到QByteArray数组内，然后计算MD5，最后如果不一致就同步

        QByteArray updatafileshQBA;
        updatafileshQBA.resize(sizeof(updatafilesh));
        memcpy(updatafileshQBA.data(),updatafilesh,sizeof(updatafilesh));
        QByteArray baSrc = QCryptographicHash::hash(updatafileshQBA, QCryptographicHash::Md5);
        QFile synDst("/usr/updata/updatafile.sh");
        bool ok=false;
        if(!synDst.exists())
        {
             ok=true;
        }
        else
        {
            synDst.open(QIODevice::ReadOnly);
            QByteArray baDst = QCryptographicHash::hash(synDst.readAll(), QCryptographicHash::Md5);
            synDst.close();
            if(baSrc!=baDst)
               ok=true;
        }

        if(ok)
        {


            synDst.open(QIODevice::WriteOnly);
            synDst.write(QByteArray(updatafileshQBA));
            synDst.close();

            QProcess::execute("chmod 777 /usr/updata/updatafile.sh");


            QDir dir("/usr/mmcblk1p6/");
            if(dir.exists())
            {
                QProcess::execute("rm -rf /usr/mmcblk1p6/usr/updata/updatafile.sh");
                QProcess::execute("cp /usr/updata/updatafile.sh /usr/mmcblk1p6/usr/updata/updatafile.sh");
                QProcess::execute("chmod 777 /usr/mmcblk1p6/usr/updata/updatafile.sh");

                qDebug()<<"sync mmcblk1p6 updatafile.sh";
            }
            else
            {
                QProcess::execute("rm -rf /usr/mmcblk1p7/usr/updata/updatafile.sh");
                QProcess::execute("cp /usr/updata/updatafile.sh /usr/mmcblk1p7/usr/updata/updatafile.sh");
                QProcess::execute("chmod 777 /usr/mmcblk1p7/usr/updata/updatafile.sh");

                qDebug()<<"sync mmcblk1p7 updatafile.sh";
            }
        }

        //同样方法处理upgrade文件

        QByteArray upgradeQBA;
        upgradeQBA.resize(sizeof(upgradesh));
        memcpy(upgradeQBA.data(),upgradesh,sizeof(upgradesh));
        QByteArray baSrc2 = QCryptographicHash::hash(upgradeQBA, QCryptographicHash::Md5);
        QFile synDst2("/usr/updata/upgrade.sh");
        ok=false;
        if(!synDst2.exists())
        {
             ok=true;
        }
        else
        {
            synDst2.open(QIODevice::ReadOnly);
            QByteArray baDst2 = QCryptographicHash::hash(synDst2.readAll(), QCryptographicHash::Md5);
            synDst2.close();
            if(baSrc2!=baDst2)
               ok=true;
        }

        if(ok)
        {


            synDst2.open(QIODevice::WriteOnly);
            synDst2.write(QByteArray(upgradeQBA));
            synDst2.close();

            QProcess::execute("chmod 777 /usr/updata/upgrade.sh");


            QDir dir("/usr/mmcblk1p6/");
            if(dir.exists())
            {
                QProcess::execute("rm -rf /usr/mmcblk1p6/usr/updata/upgrade.sh");
                QProcess::execute("cp /usr/updata/upgrade.sh /usr/mmcblk1p6/usr/updata/upgrade.sh");
                QProcess::execute("chmod 777 /usr/mmcblk1p6/usr/updata/upgrade.sh");

                qDebug()<<"sync mmcblk1p6 upgrade.sh";
            }
            else
            {
                QProcess::execute("rm -rf /usr/mmcblk1p7/usr/updata/upgrade.sh");
                QProcess::execute("cp /usr/updata/upgrade.sh /usr/mmcblk1p7/usr/updata/upgrade.sh");
                QProcess::execute("chmod 777 /usr/mmcblk1p7/usr/updata/upgrade.sh");

                qDebug()<<"sync mmcblk1p7 upgrade.sh";
            }
        }

    }

}
/***********************************************************************************************
*函数名 : showTinyMenu
*函数功能描述 : 这个函数没有用
*函数参数 :
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.17
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showTinyMenu()
{

    menus2 = new KeyviaMenu(this);
    menus2->hide();
    mainwindowlayout->addWidget(menus2);

    connect(pKeyviaHmiTime,SIGNAL(currentTimeString(QString)),menus2,SLOT(setTitleTime(QString)));
    //connect(menus2,SIGNAL(menus_signal_getKeyviaTime()),pKeyviaHmiTime,SLOT(timeDone()));
#ifdef Q_OS_LINUX
    connect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
#endif
    menus2->show();
    currentWidget = NULL;
    preWidget = NULL;
}
void  MainWindow::clearWindow()
{

}
/***********************************************************************************************
*函数名 : closedWidget
*函数功能描述 : 窗口控件关闭后，注销currentWidget的值,当调用delete时触发
*函数参数 :
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.17
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::closedWidget()
{
}
/***********************************************************************************************
*函数名 : newKeyviaMenus
*函数功能描述 : 新建导航界面控件
*函数参数 :
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.17
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::newKeyviaMenus()
{
}
/***********************************************************************************************
*函数名 : refreshKeyviaMenus
*函数功能描述 : 刷新导航界面控件
*函数参数 :
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.17
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::refreshKeyviaMenus()
{
}
/***********************************************************************************************
*函数名 : hideKeyviaMenus
*函数功能描述 : 这个函数没有用
*函数参数 :
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.17
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::hideKeyviaMenus()
{
    clearWindow();
}
/***********************************************************************************************
*函数名 : deleteKeyviaMenus
*函数功能描述 : 删除导航界面，删除之前需要隐藏导航界面
*函数参数 :
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.17
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::deleteKeyviaMenus()
{
}

/***********************************************************************************************
*函数名 : showKeyviaMenus
*函数功能描述 : 显示导航菜单，显示之前需要清空窗口其他控件
*函数参数 :
*函数返回值 : false-失败 0-成功
*作者 : zjm
*函数创建日期 : 2017.12.5
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showKeyviaMenus()
{
}

/***********************************************************************************************
*函数名 : showComWidget
*函数功能描述 : 显示通用界面，通过cfgname获取配置文件
*函数参数 : cfgname - 配置文件的名称（例cfgname = ai； 配置文件名称为ai.xml）
*函数返回值 : false-失败 0-成功
*作者 : zjm
*函数创建日期 : 2017.12.5
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool MainWindow::showComWidget(QString cfgname)
{

    (void)cfgname;
        return true;
}
/***********************************************************************************************
*函数名 : showComWidget
*函数功能描述 : 显示通用界面，通过信号发送者的objectName()获取配置参数
*函数参数 : 无
*函数返回值 : false-失败 0-成功
*作者 : zjm
*函数创建日期 : 2017.12.5
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool MainWindow::showComWidget()
{
        return true;
}
/***********************************************************************************************
*函数名 : showWidget
*函数功能描述 : 这个函数没有用
*函数参数 : 无
*函数返回值 : false-失败 0-成功
*作者 : zjm
*函数创建日期 : 2017.12.5
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool MainWindow::showWidget(DataClassType widgettype,PTR pdataclass)
{
    (void)widgettype;
    (void)pdataclass;
        return true;
}
/***********************************************************************************************
*函数名 : MainWindowShowWidget
*函数功能描述 : 这个函数没有用
*函数参数 : 无
*函数返回值 : false-失败 0-成功
*作者 : zjm
*函数创建日期 : 2017.12.5
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::MainWindowShowWidget(QWidget *showWidget)
{

    (void)showWidget;

}
/***********************************************************************************************
*函数名 : MainWindowHideCurrentWidget
*函数功能描述 : 这个函数没有用
*函数参数 : 无
*函数返回值 : false-失败 0-成功
*作者 : zjm
*函数创建日期 : 2017.12.5
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::MainWindowHideCurrentWidget()
{

}
/***********************************************************************************************
*函数名 : updateGlobaldata
*函数功能描述 : 初始化设备名称，并且设置参数文件夹
*函数参数 : 无
*函数返回值 : false-失败 0-成功
*作者 : zjm
*函数创建日期 : 2017.12.5
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool MainWindow::updateGlobaldata()
{


    strCurrentDeviceDir = "Devices";
    strCurrentDeviceName ="KF1300";
    strCurrentModuleName = "1300 - last";
    QString strCurrentModuleName2 = "1300-last";

    QDir Dir(QDir::currentPath() + "/" +strCurrentDeviceDir + "/" +
             strCurrentDeviceName + "/"+strCurrentModuleName2);

    if(Dir.exists())
    {

        Dir.rename(QDir::currentPath() + "/" +strCurrentDeviceDir + "/" +strCurrentDeviceName + "/"+strCurrentModuleName2,
                   QDir::currentPath() + "/" +strCurrentDeviceDir + "/" +strCurrentDeviceName + "/"+strCurrentModuleName);

    }

    QDir Dir2("/usr/local2/Devices/KF1300/1300-last");

    if(Dir2.exists())
    {

        Dir2.rename("/usr/local2/Devices/KF1300/1300-last",
                    "/usr/local2/Devices/KF1300/"+strCurrentModuleName);

    }
    if(Dir.exists()&&Dir2.exists())
    {
        Dir.remove("/usr/local2/Devices/KF1300/1300-last");

        Dir2.rename("/usr/local2/Devices/KF1300/1300-last",
                    "/usr/local2/Devices/KF1300/"+strCurrentModuleName);
    }

    return true;

}
/***********************************************************************************************
*函数名 : getLocalDarCheck
*函数功能描述 : 检查dar文件记载的设备名
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::getLocalDarCheck()
{
    moduleobject->getLocalDarChecks();
}
/***********************************************************************************************
*函数名 : setLocalDarFilePath
*函数功能描述 : 设置dar文件目录
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::setLocalDarFilePath()
{
    moduleobject->setModulePath(QDir::currentPath() + "/" +strCurrentDeviceDir + "/" +
                                strCurrentDeviceName + "/"+strCurrentModuleName);
}
/***********************************************************************************************
*函数名 : updateConfigFile
*函数功能描述 : 更新配置文件
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::updateConfigFile()
{
    initGlobalData();
    moduleobject->updateModuleObejct();  
}
/***********************************************************************************************
*函数名 : initNetConfig
*函数功能描述 : 初始化以太网参数
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::initNetConfig()
{


 #ifdef Q_OS_WIN
    QFile IPConfigFile(QDir::currentPath()+"/ip.txt");

    if(true == IPConfigFile.open(QIODevice::ReadOnly))
    {
        QByteArray IPConfigFileALL;
        IPConfigFileALL=IPConfigFile.readAll();
        IPConfigFile.close();

        int currentLength=0;
        int n=0;
        int ip[4];
        for(int i=0;i<IPConfigFileALL.size();i++)
        {
            char tempByte[2];
            memset(tempByte,0,2);
            memcpy(tempByte,IPConfigFileALL.data()+i,1);

            if((tempByte[0]=='.')||(tempByte[0]==':'))
            {
                if((currentLength!=0)&&(n<4))
                {
                  char temp[currentLength+1];
                  memset(temp,0,currentLength+1);
                  memcpy(temp,IPConfigFileALL.data()+i-currentLength,currentLength);
                  ip[n]=QString(temp).toInt();
                  n++;
                }
                 currentLength=0;
            }
            else
            {
                currentLength++;
            }
        }

        char temp[currentLength+1];
        memset(temp,0,currentLength+1);
        memcpy(temp,IPConfigFileALL.data()+IPConfigFileALL.size()-currentLength,currentLength);

        netPortParam.ipaddr_1 = ip[0];
        netPortParam.ipaddr_2 = ip[1];
        netPortParam.ipaddr_3 = ip[2];
        netPortParam.ipaddr_4 = ip[3];
        netPortParam.wPort = QString(temp).toInt();
    }
    else
    {
        netPortParam.ipaddr_1 = 172;
        netPortParam.ipaddr_2 = 20;
        netPortParam.ipaddr_3 = 10;
        netPortParam.ipaddr_4 = 200;
        netPortParam.wPort = 700;
    }
#else

    netPortParam.ipaddr_1 = iRemoteIPA;
    netPortParam.ipaddr_2 = iRemoteIPB;
    netPortParam.ipaddr_3 = iRemoteIPC;
    netPortParam.ipaddr_4 = iRemoteIPD;
    netPortParam.wPort = iRemotePort;


    QString ConnectToMpuInEthernetAdress="ifconfig eth0 up";

    QProcess::execute(ConnectToMpuInEthernetAdress);

    ConnectToMpuInEthernetAdress="ifconfig eth0 "+QString::number(iLocalIPA)+"."
            +QString::number(iLocalIPB)+"."
            +QString::number(iLocalIPC)+"."
            +QString::number(iLocalIPD)
            +" netmask 255.255.255.0";

    QProcess::execute(ConnectToMpuInEthernetAdress);

#endif
}
/***********************************************************************************************
*函数名 : initSerialConfig
*函数功能描述 : 初始化串口参数
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::initSerialConfig()
{
    serialPortParam.comId = 0x01;
    serialPortParam.BaudRate = BAUD115200;
    //serialPortParam.BaudRate = BAUD9600;
    //serialPortParam.BaudRate = BAUD57600;
    //serialPortParam.BaudRate = BAUD38400;
    serialPortParam.DataBits = DATA_8;
    serialPortParam.Parity = PAR_NONE;
    serialPortParam.StopBits = STOP_1;
}
/***********************************************************************************************
*函数名 : openSerial
*函数功能描述 : 打开串口
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::openSerial()
{

    initSerialConfig();

    if(NULL == pSerialCom)
    {

        communicationError();
        return;
    }
    pSerialCom->setBaudRate(serialPortParam.BaudRate);             //波特率设置，我们设置为9600

    pSerialCom->setDataBits(serialPortParam.DataBits);              //数据位设置，我们设置为8位数据位

    pSerialCom->setParity(serialPortParam.Parity);              //奇偶校验设置，我们设置为无校验

    pSerialCom->setStopBits(serialPortParam.StopBits);               //停止位设置，我们设置为1位停止位

    pSerialCom->setFlowControl(FLOW_XONXOFF);                   //数据流控制设置，我们设置为软件数据流控制 Mod 2025 10 31

    pSerialCom->setTimeout(50);
    if (true == pSerialCom->open(QIODevice::ReadWrite))  //以读写方式打开串口
    {
        //qDebug()<<"openSerial"<<pSerialCom->isWritable();

        countOfReceiveHeatBeat=0;

        isConnectedToService=true;
        isConnectToMpu=true;

    }
    else
    {

        communicationError();
        return;
    }
}
/***********************************************************************************************
*函数名 : closeSerial
*函数功能描述 : 关闭串口
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::closeSerial()
{
    pSerialCom->close();
    isConnectedToService=false;
    isConnectToMpu=false;

    qDebug()<<"closeSerial";
}
/***********************************************************************************************
*函数名 : openNet
*函数功能描述 : 连接到对端IP和端口
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::openNet()
{
    initNetConfig();
    QString strip = QString("%1.%2.%3.%4").arg(netPortParam.ipaddr_1).arg(netPortParam.ipaddr_2).arg(netPortParam.ipaddr_3).arg(netPortParam.ipaddr_4);

    pTcpSocket->connectToPeer(strip, netPortParam.wPort);

}
/***********************************************************************************************
*函数名 : closeNet
*函数功能描述 : 关闭以太网tcp连接
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::closeNet()
{
    pTcpSocket->disconnectFromHost();
}

/***********************************************************************************************
*函数名 : establishCommunication
*函数功能描述 : 开始通讯
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::establishCommunication()
{

    if(communicationType == NetConnect)
    {

#ifdef Q_OS_LINUX
       // closeSerial();
#endif
        if(false == isConnectedToService)
        {
            openNet();

        }
    }
    else
    {

#ifdef Q_OS_LINUX
        //closeNet();
#endif

        if(false == isConnectedToService)
        {
            openSerial();
            emit startCommunication();
        }
    }
}

/***********************************************************************************************
*函数名 : connectedService
*函数功能描述 : 连接到了对端ip+端口后发送网络配置帧
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::connectedService()
{
    return;
}
/***********************************************************************************************
*函数名 : disestablishCommunication
*函数功能描述 : 断开通讯链接（一般用在重新连接）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::disestablishCommunication()
{
    if(communicationType == NetConnect)
    {
        closeNet();
    }
    else
    {
        //closeSerial();
        dicconnectedService();
        emit stopCommunication();
    }
}

/***********************************************************************************************
*函数名 : dicconnectedService
*函数功能描述 : 断开服务器后，断开函数连接
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::dicconnectedService()
{
    isConnectedToService = false;
}
/***********************************************************************************************
*函数名 : ReceveMessage
*函数功能描述 : 测试用，现在没用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::ReceveMessage(TRXMessage message)
{

    return;

    if(!bMainShow)
        return;

    if(message.id == ID_GETINCHNNELMANUAL)
    {

        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != moduleobject->m_T130_RelayDispTable.wInChannelCount) || (0x20 == (data[10]&0x20)))
        {
            NoteBox(tr(""),tr("error "),this,QMessageBox::Information);
            return;
        }


        long lLPValue;
        WORD wFullValue;
        QModelIndex s;
        for(int i = 0; i < wCount; i++)
        {


            memcpy(&lLPValue, data.data()+17+i*6, 4);
            wFullValue = MAKEWORD(data[21 + i*6], data[22 + i*6]);

            //qDebug()<<lLPValue<<wFullValue;


            if((lLPValue>32767)||(lLPValue<-32768))
            {
                NoteBox(tr("Warning"), tr("Data Error"));
                return;
            }

            if((wFullValue>32767))
            {
                NoteBox(tr("Warning"), tr("Data Error"));
                return;
            }

        }


        QByteArray cacheAIRManual = data.mid(17, data.size() - 17 -1);

        {
        TRXMessage message;
        message.type = 0;
        message.id = ID_SETINCHNNELMANUAL;
        message.data.resize(4);
        message.data[0] = 0;
        message.data[1] = 0;
        message.data[2] = LOBYTE(moduleobject->m_T130_RelayDispTable.wInChannelCount);
        message.data[3] = HIBYTE(moduleobject->m_T130_RelayDispTable.wInChannelCount);
        message.data.append(cacheAIRManual);

        //qDebug()<<moduleobject->m_T130_RelayDispTable.wInChannelCount;

        addTXMessageToList(message);
        }




    }

}
/***********************************************************************************************
*函数名 : receiveTestMessage
*函数功能描述 : 测试用，现在没用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::receiveTestMessage(TRXMessage message)
{
    (void)message;
    return;
}
/***********************************************************************************************
*函数名 : SendNetconfig
*函数功能描述 : 发送网络配置帧
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::SendNetconfig()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_NETCONFIG;
    emit sendNetConfigMessage(message);
}
/***********************************************************************************************
*函数名 : communicationError
*函数功能描述 : 通讯失败后notbox报错
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::communicationError()
{
    NoteBox2(tr("Communication error!"),this);
}
/***********************************************************************************************
*函数名 : Connetc_state
*函数功能描述 : 通讯失败后断开连接（以太网通讯）
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::Connetc_state(QAbstractSocket::SocketState state)
{
    if(QAbstractSocket::UnconnectedState==state)
        stopCommunication();
}
/***********************************************************************************************
*函数名 : checkUpdataStatus
*函数功能描述 : 测试用，没做用
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::checkUpdataStatus(int *ok)
{

    QFileInfo file2("/usr/updata/step1done");
    QFileInfo file3("/usr/updata/step2done");
    if(file2.exists()==true)
    {
        //KeyviaDebug()<<"****************************************/usr/updata/step1done";
        QString flagfile = QString("rm -f /usr/updata/step1done");
        QProcess::startDetached(flagfile);
        *ok=1;
    }
    if(file3.exists()==true)
    {
        //KeyviaDebug()<<"****************************************/usr/updata/step2done";
        QString flagfile = QString("rm -f /usr/updata/step2done");
        QProcess::startDetached(flagfile);
        *ok=2;
    }


}
/***********************************************************************************************
*函数名 : SwitchDBLanguage
*函数功能描述 : 切换语言，没做用
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

void  MainWindow::SwitchDBLanguage()
{
}
/***********************************************************************************************
*函数名 : loadUserPasswordData
*函数功能描述 : 初始化密码
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::loadUserPasswordData()
{
    currentUserType = NoLoginUser;
    normalUserPassword[0] = 0;
    normalUserPassword[1] = 0;
    normalUserPassword[2] = 0;
    normalUserPassword[3] = 0;
    normalUserPassword[4] = 0;
    normalUserPassword[5] = 0;
    normalUserPassword[6] = 0;
    normalUserPassword[7] = 0;
    normalUserPassword[8] = 0;

    advancedUserPassword[0] = 1;
    advancedUserPassword[1] = 1;
    advancedUserPassword[2] = 1;
    advancedUserPassword[3] = 1;
    advancedUserPassword[4] = 1;
    advancedUserPassword[5] = 1;
    advancedUserPassword[6] = 1;
    advancedUserPassword[7] = 1;
    advancedUserPassword[8] = 1;

    admintUserPassword[0] = 2;
    admintUserPassword[1] = 2;
    admintUserPassword[2] = 2;
    admintUserPassword[3] = 2;
    admintUserPassword[4] = 2;
    admintUserPassword[5] = 2;
    admintUserPassword[6] = 2;
    admintUserPassword[7] = 2;
    admintUserPassword[8] = 0;


}
/***********************************************************************************************
*函数名 : showMenusDialog
*函数功能描述 : 该函数停用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showMenusDialog()
{
    //KeyviaMenu *widget = new KeyviaMenu(this);
    mainwindowlayout->removeWidget(currentWidget);
    delete currentWidget;
    currentWidget = NULL;
    menus2->show();
    mainwindowlayout->addWidget(menus2);
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),currentWidget,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
#endif

    sleep(1);
    if(preWidget != NULL)
    {
        delete preWidget;
        preWidget = NULL;
    }

}
/***********************************************************************************************
*函数名 : showMeasurmentDialog
*函数功能描述 : 构建Measurment页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showMeasurmentDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initMeasurement();

    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showDIDialog
*函数功能描述 : 构建DI页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showDIDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initDI();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showSettingsDialog
*函数功能描述 : 构建定值页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showSettingsDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initSettings();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showReportDialog
*函数功能描述 : 构建报告&事项页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showReportDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase();
    widget->initReport();

    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showAIDialog
*函数功能描述 : 构建AI页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showAIDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initAI();

    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showAODialog
*函数功能描述 : 构建AO页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showAODialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initAO();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showConfigurationDialog
*函数功能描述 : 构建配置页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showConfigurationDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initConfiguration();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showCommunicationDialog
*函数功能描述 : 构建通讯页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showCommunicationDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initCommunication();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showTestsDialog
*函数功能描述 : 构建测试页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showTestsDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initTests();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showPasswordDialog
*函数功能描述 : 构建密码页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showPasswordDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initPassword();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showLanguageDialog
*函数功能描述 : 构建语言页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showLanguageDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initLanguage();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showTimeDialog
*函数功能描述 : 构建日期页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showTimeDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initTime();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showRunningDialog
*函数功能描述 : 构建状态页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showRunningDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initRunning();

    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showStatersDialog
*函数功能描述 : 构建关于页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showStatersDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initStaters();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showMainWiringDialog
*函数功能描述 : 构建主接线图于页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showMainWiringDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initMainWiring();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showUpdateDialog
*函数功能描述 : 构建升级页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showUpdateDialog()
{
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initUpdate();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}
/***********************************************************************************************
*函数名 : showHelpDialog
*函数功能描述 : 构建帮助页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showHelpDialog()
{
        KeyviaFrameBase *widget = new KeyviaFrameBase(this);
        widget->initHelp();

        mainwindowlayout->removeWidget(menus2);
        menus2->hide();
#ifdef Q_OS_LINUX
        disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
        connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //    //delete currentWidget;
        mainwindowlayout->addWidget(widget);
        widget->show();

}
/***********************************************************************************************
*函数名 : showAboutDialog
*函数功能描述 : 构建关于页面并显示（停用）
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showAboutDialog()
{


    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initAbout();


    mainwindowlayout->removeWidget(menus2);
    menus2->hide();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),menus2,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),widget,SLOT(receiveKeyEvent(input_event)));
#endif
    //delete currentWidget;
    mainwindowlayout->addWidget(widget);
    widget->show();
    preWidget = currentWidget;
    currentWidget = widget;
}

/***********************************************************************************************
*函数名 : eventFilter
*函数功能描述 : 事件过滤器，主要是用来调用软键盘
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{

    static QObject* oldobj = NULL;
    static QObject* oldoldobj = NULL;

    if(oldobj == oldoldobj)
    {
        oldobj = NULL;
    }

    if(event->type() == QEvent::Destroy)
    {
        if(obj->objectName()=="messageOfUpgradeMPU")
        {
            skipOnceBecauseMessageUpgradeMPU=true;
        }
    }

    if(obj->objectName()=="MessageOfSynchronizing")
    {
        if(event->type() == QEvent::FocusIn)
        {
            MessageOfSynchronizingisFocusIn=true;
        }
    }

    if(obj->inherits("QLineEdit"))
    {
        if(event->type() == QEvent::FocusIn)
        {
            emit focusChanged((QWidget*)oldobj,(QWidget*)obj);
            oldoldobj = oldobj;
            oldobj = obj;
        }
        if(event->type() == QEvent::FocusOut)
        {
            emit focusChanged(NULL,NULL);
        }
        else if(event->type() == QEvent::Hide)
        {
            emit focusChanged(NULL,NULL);
        }
        else if(event->type() == QEvent::MouseButtonPress)
        {
            emit focusChanged(NULL,(QWidget*)obj);
        }
    }
    else if(obj->inherits("QTimeEdit")||obj->inherits("QDoubleSpinBox")
            ||obj->inherits("QSpinBox")/*||obj->inherits("KeyviaTableWidget")*/)
    {

        if(QEvent::Show==event->type())
        {
            bSpinboxKeyOp=true;
        }

        if(event->type() == QEvent::FocusIn)
        {
            emit focusChanged((QWidget*)oldobj,(QWidget*)obj);
            oldoldobj = oldobj;
            oldobj = obj;

        }
        if(event->type() == QEvent::FocusOut)
        {
            emit focusChanged(NULL,NULL);
        }
        else if(event->type() == QEvent::Hide)
        {

            emit focusChanged(NULL,NULL);
        }
        else if(event->type() == QEvent::MouseButtonPress)
        {
            emit focusChanged(NULL,(QWidget*)obj);
        }
    }
    else
    {
        emit focusChanged(NULL,NULL);
    }
    return QWidget::eventFilter(obj, event);
}
/***********************************************************************************************
*函数名 : testTime
*函数功能描述 : 测试用
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::testTime(QString time)
{
    (void)time;
    //KeyviaDebug()<<time;
}
/***********************************************************************************************
*函数名 : testTime2
*函数功能描述 : 测试用
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::testTime2()
{
    KeyviaDebug()<<"test2";
}
/***********************************************************************************************
*函数名 : checkCRCfromFiles
*函数功能描述 : 检验翻译文件的crc校验码是否正确
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::checkCRCfromFiles()
{
    QString fileFullPath= QDir::currentPath() + "/" +strCurrentDeviceDir + "/" +strCurrentDeviceName + "/"+strCurrentModuleName+"/"+DBFILE_NAMEDEFINE;
    QFile namedefinefile(fileFullPath);

    if(namedefinefile.open(QIODevice::ReadOnly))
    {
        char NameDefineHeadChar[namedefinefile.size()];
        namedefinefile.seek(sizeof(TFileHead));
        namedefinefile.read(NameDefineHeadChar,namedefinefile.size()-sizeof(TFileHead)-2);
        namedefinefile.close();

        CheckNameDefineCrcNew=DAE_CheckCRC16((BYTE *)NameDefineHeadChar,namedefinefile.size()-sizeof(TFileHead)-2,true);
    }


    QString ParaConffileFullPath= QDir::currentPath() + "/" +strCurrentDeviceDir + "/" +strCurrentDeviceName + "/"+strCurrentModuleName+"/"+DBFILE_PARACONF;
    QFile ParaConffile(ParaConffileFullPath);

    if(ParaConffile.open(QIODevice::ReadOnly))
    {
        char ParaConfHeadChar[ParaConffile.size()];
        ParaConffile.seek(sizeof(TFileHead));
        ParaConffile.read(ParaConfHeadChar,ParaConffile.size()-sizeof(TFileHead)-2);
        ParaConffile.close();

        CheckParaConfCrcNew=DAE_CheckCRC16((BYTE *)ParaConfHeadChar,ParaConffile.size()-sizeof(TFileHead)-2,true);
    }


    QString RelayDispfileFullPath= QDir::currentPath() + "/" +strCurrentDeviceDir + "/" +strCurrentDeviceName + "/"+strCurrentModuleName+"/"+DBFILE_RELAYDISP;
    QFile RelayDispfile(RelayDispfileFullPath);

    if(RelayDispfile.open(QIODevice::ReadOnly))
    {
        char RelayDispHeadChar[RelayDispfile.size()];
        RelayDispfile.seek(sizeof(TFileHead));
        RelayDispfile.read(RelayDispHeadChar,RelayDispfile.size()-sizeof(TFileHead)-2);
        RelayDispfile.close();

        CheckRelayDispCrcNew=DAE_CheckCRC16((BYTE *)RelayDispHeadChar,RelayDispfile.size()-sizeof(TFileHead)-2,true);
    }

    QString DBlangfileFullPath= QDir::currentPath() + "/config/Lan/db_lang.tar.gz";
    QFile DBlangfilefile(DBlangfileFullPath);


    if((DBlangfilefile.exists())&&(DBlangfilefile.open(QIODevice::ReadOnly)))
    {
        char DBlangHeadChar[PRE_FILEFRAME_MAXLENGTH];
        DBlangfilefile.read(DBlangHeadChar,PRE_FILEFRAME_MAXLENGTH);
        DBlangfilefile.close();

        CheckDBlangCrcNew=DAE_CheckCRC16((BYTE *)DBlangHeadChar,PRE_FILEFRAME_MAXLENGTH,true);
    }

}
void  MainWindow::startUploadFiles()
{
    bstartUploadFiles=true;
}


/***********************************************************************************************
*函数名 : uploadDarFiles
*函数功能描述 : 开机开始读取翻译文件
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::uploadNameDefine()
{

    checkCRCfromFiles();
#ifdef Q_OS_LINUX
    emit setTransmitThreadStatus(true,false);
#else
    emit setTransmitThreadStatus(true,false);
#endif
    TFileTransmitMessage fileParam;
    QString fileName = DBFILE_NAMEDEFINE;
    fileName = fileName.toLower();

    //首先判断文件的时间戳是不是和记录的文件戳（一开始想增加根据时间戳判断是否需要更新的功能，后来没有用到，这部分代码没有删除）

    QString fileFullPath= QDir::currentPath() + "/" +strCurrentDeviceDir + "/" +strCurrentDeviceName + "/"+strCurrentModuleName+"/"+DBFILE_NAMEDEFINE;
    QFile namedefinefile(fileFullPath);

    QFileInfo namedefinefileInfo(fileFullPath);

    CheckNameDefineLastModifiedTime=namedefinefileInfo.lastModified().toMSecsSinceEpoch();

    QProcess::execute("sync");

    //获取文件的lpc校验码

    if(namedefinefile.open(QIODevice::ReadOnly))
    {
        WORD wResult = 0x55AA;
        char *cc=new char;
        for(int i = 0; i< namedefinefile.size(); i++)
        {
            namedefinefile.seek(i);
            namedefinefile.read(cc, 1);
            wResult += BYTE(*cc);
        }
        namedefinefile.close();
        CheckNameDefineCrc=wResult;
    }

    //获取文件的CRC校验码（记录在文件头里面，原来文件用的是LPC校验后来发现LPC有时候发现不了文件有更新，所以改成了在文件头添加了crc校验码）
    if(namedefinefile.open(QIODevice::ReadOnly))
    {
        char NameDefineHeadChar[sizeof(TFileHead)];
        namedefinefile.seek(0);
        namedefinefile.read(NameDefineHeadChar, sizeof(TFileHead));
        CheckNameDefineHead=moduleobject->ReversFileHead(NameDefineHeadChar);
        namedefinefile.close();
    }



    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());

    fileParam.isDownload = false;

    //开启进度条用来指示文件读取进度
//    emit setProgressBarVisible(true);
    emit setProgressBarName(tr("NameDefine"));
    SynchronizingMessage->show();

    bStartGetNamedefine=true;

    qDebug()<<"";

    startUploadFile(fileParam);

    bStartGetNamedefine=true;

}
/***********************************************************************************************
*函数名 : uploadDar1Files
*函数功能描述 : 开机读取relaydisp文件
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::uploadParaConf()
{
    if(bStartGetParaConf)
        return;

    bStartGetParaConf=true;


#ifdef Q_OS_LINUX
    emit setTransmitThreadStatus(true,false);
#else
    emit setTransmitThreadStatus(true,false);
#endif

    TFileTransmitMessage fileParam;
    //QString fileName = "RelayDisp.DAR";
    QString fileName = DBFILE_PARACONF;
    fileName = fileName.toLower();

    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());

    fileParam.isDownload = false;

//    emit setProgressBarVisible(true);
    emit setProgressBarName(tr("ParaConf"));


   //KeyviaDebug()<<fileName;
    startUploadFile(fileParam);

}
void  MainWindow::uploadRelayDisp()
{

    if(bStartGetRelayDisp)
        return;

    bStartGetRelayDisp=true;

#ifdef Q_OS_LINUX
    emit setTransmitThreadStatus(true,false);
#else
    emit setTransmitThreadStatus(true,false);
#endif
    TFileTransmitMessage fileParam;
    QString fileName = DBFILE_RELAYDISP;
    fileName = fileName.toLower();

    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());

    fileParam.isDownload = false;

    emit setProgressBarName(tr("RelayDisp"));


    startUploadFile(fileParam);

}

/***********************************************************************************************
*函数名 : uploadHMIQnFiles
*函数功能描述 : 定时刷新，当有需要更新的时候更新hmiqn
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::uploadHMIQnFiles()
{

    if(!isConnectToMpu)
        return;
    if(bComIsBusy)
        return;
    if(bSkipHMIQN)
        return;

    if(bGetHMIQn)
        return;

    if(bStartGetHMIQn)
        return;

    bStartGetHMIQn=true;

    emit setTransmitThreadStatus(true,false);
    TFileTransmitMessage fileParam;
    QString fileName = "HMIQn.dar";
    fileName = fileName.toLower();

    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());


    fileParam.isDownload = false;
    startUploadFile(fileParam);

    bGetHMIQn=false;


}
/***********************************************************************************************
*函数名 : uploadDBlangFiles
*函数功能描述 : 定时刷新，当有需要更新的时候更新数据库翻译文件
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::uploadDBlangFiles()
{
//    if(!isConnectToMpu)
//        return;
//    if(bComIsBusy)
//        return;
//    if(bSkipDBlang)
//        return;

//    connect(this->pTransimitObject, SIGNAL(FinishUploadTransimitFile(bool)),
//            this, SLOT(finishUploadFile(bool)));

    if(bStartGetDBLang)
        return;

    bStartGetDBLang=true;

#ifdef Q_OS_LINUX
    emit setTransmitThreadStatus(true,false);
#else
    emit setTransmitThreadStatus(true,false);
#endif
    TFileTransmitMessage fileParam;
    QString fileName;

    if(qByteArrayCurrentLanguage=="nouse")
        fileName= "DB_lang_en-en.dar";
    else
        fileName = "DB_lang_"+ qByteArrayCurrentLanguage.toUpper()+".dar";

    fileName = fileName.toLower();

    dbLangFileName=fileName;

    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());

    fileParam.isDownload = false;
//    emit setProgressBarVisible(true);
    emit setProgressBarName(tr("DB Lang"));
    SynchronizingMessage->show();

//qDebug()<<"upload DB Lang"<<fileName;
    startUploadFile(fileParam);
}
/***********************************************************************************************
*函数名 : uploadMPULanguageFiles
*函数功能描述 : 更新数据库翻译文件，停用，使用上边的函数代替
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::uploadMPULanguageFiles(QString lan)
{
    emit setTransmitThreadStatus(true,false);
    TFileTransmitMessage fileParam;
    QString fileName = lan;
    fileName = fileName.toLower();

    KeyviaDebug()<< "uploadMPULanguageFiles start " << fileName;
    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());

    fileParam.isDownload = false;

    qDebug()<<"";

//    KeyviaDebug()<<fileName;
    startUploadFile(fileParam);

    bStartGetDBLang=true;
}
/***********************************************************************************************
*函数名 : finishUploadDBLangFile
*函数功能描述 : 读取完数据库翻译文件后更新翻译文件
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::finishUploadDBLangFile()
{
    SynchronizingMessage->hide();
    bHaveDownLoadDar = true;

    emit skipDownLoadFile();

    initGlobalData();
}
/***********************************************************************************************
*函数名 : finishUploadFile
*函数功能描述 : 读取完文件后选择具体的策略（更新下一文件还是完成更新）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::finishUploadFile(bool ok)
{

    if (!ok)
    {
        char name[32];
        memcpy(name, uploadFileData, 32);

        QString strName =  QString(QLatin1String(name));
        if (((strName == ("db_lang_en-en.dar"))&&(qByteArrayCurrentLanguage=="nouse"))
                ||((strName == ("db_lang_"+ qByteArrayCurrentLanguage.toLower()+".dar"))&&(qByteArrayCurrentLanguage!="nouse")))
        {
#ifdef Q_OS_LINUX

            QTimer::singleShot(4000, reloadMainMessage, SLOT(accept()));

            bSkipHMIQN=false;
            SynchronizingMessage->hide();


            if(bGetDBLang)
            {
                return;
            }

            if(!bStartGetDBLang)
                return;


            QTimer::singleShot(4000, this, SLOT(finishUploadDBLangFile()));



            bGetDBLang=true;
            bStartGetDBLang=false;

            reloadMainMessage->show();
#endif
            checkDispIsMatchDecive();

            if((bMainShow)&&(QString::number(iTimeShowMimic) != "-1"))
            {
                QTimer::singleShot(4000, this, SIGNAL(signalshowMimicDialog()));
            }
            updateConfigFile();

                 reinitReport2Dialog();
#ifdef Q_OS_WIN
                 readHMIconfigWhenUseWindows();
#endif
                 refreshMainButton();
                 ShowEnableButton();

        }

    }


    if(ok)
    {
        BYTE *pData = uploadFileData;
        char name[32];
        memcpy(name, uploadFileData, 32);
        QString strName =  QString(QLatin1String(name));

        DWORD dwLength = MAKEDWORD(MAKEWORD(pData[32],pData[33]), MAKEWORD(pData[34], pData[35]));

        if(dwLength>0x5FFFFE)
        {
            qDebug()<<"Get File Length Error";
            return;
        }



        if (strName == "paraconf.dar")
        {

           // KeyviaDebug() << "11111";

            QFile file(QDir::currentPath()+"/" +strCurrentDeviceDir+"/"+strCurrentDeviceName + "/"+ strCurrentModuleName +"/"+DBFILE_PARACONF);
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36, dwLength);
                file.close();
#ifdef Q_OS_LINUX
                 system("sync");

//                 syncfiles(strCurrentDeviceDir+"/"+strCurrentDeviceName + "/"+ strCurrentModuleName +"/"+DBFILE_PARACONF);
#endif

            }
            bGetParaConf=true;
            bStartGetParaConf=false;
        }
        else if (strName == "relaydisp.dar")
        {
            QFile file(QDir::currentPath()+"/" +strCurrentDeviceDir+"/"+strCurrentDeviceName + "/"+ strCurrentModuleName +"/"+DBFILE_RELAYDISP);
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36, dwLength);
                file.close();
                system("sync");

//                syncfiles(strCurrentDeviceDir+"/"+strCurrentDeviceName + "/"+ strCurrentModuleName +"/"+DBFILE_RELAYDISP);
            }

            bGetRelayDisp=true;
            bStartGetRelayDisp=false;

            //KeyviaDebug() << "222222";

        }
        else if (strName == "namedefine.dar")
        {
           //KeyviaDebug() << "******************************************************************************namedefine.dar";
//            emit setProgressBarVisible(false);
            QFile file(QDir::currentPath()+"/" +strCurrentDeviceDir+"/"+strCurrentDeviceName + "/"+ strCurrentModuleName +"/"+DBFILE_NAMEDEFINE);





            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36, dwLength);
                file.close();
#ifdef Q_OS_LINUX
                system("sync");

//                syncfiles(strCurrentDeviceDir+"/"+strCurrentDeviceName + "/"+ strCurrentModuleName +"/"+DBFILE_NAMEDEFINE);
#endif
            }


//            if(true == file.open(QIODevice::ReadOnly))
//            {

//                    WORD wResult = 0x55AA;
//                    char *cc=new char;
//                    for(int i = 0; i< file.size(); i++)
//                    {
//                        file.seek(i);
//                        file.read(cc, 1);
//                        wResult += BYTE(*cc);
//                    }
//                    file.close();

//                    qDebug()<<QString::number(wResult,16);

//            }

            bGetNamedefine=true;
            bStartGetNamedefine=false;

            moduleobject->DeviceNameList.loadlocal=false;

        }
        else if (((strName == ("db_lang_en-en.dar"))&&(qByteArrayCurrentLanguage=="nouse"))
              ||((strName == ("db_lang_"+ qByteArrayCurrentLanguage.toLower()+".dar"))&&(qByteArrayCurrentLanguage!="nouse")))
        {
           // qDebug()<<"finish db lang";

            if(bGetDBLang)
                return;

            if(!bStartGetDBLang)
                return;

            bSkipHMIQN=false;

            bGetDBLang=true;
            bStartGetDBLang=false;


#ifdef Q_OS_LINUX
            QFile file("/usr/updata/"+DBFILE_DBLANG);
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36+28, dwLength-28-2);
                file.close();

                system("sync");
            }

            QFile file2("/usr/local/config/Lan/db_lang.tar.gz");
            if(true == file2.open(QIODevice::ReadWrite))
            {
                file2.resize(0);
                file2.write((char *)pData+36, dwLength);
                file2.close();

                system("sync");
            }

            if(unParkDBlangFiles())
               refreshMPULanguageFile();



#else
            QFile file( QDir::currentPath() + "/config/Lan/dblang.tar.gz");

            qDebug()<<QDir::currentPath() + "/config/Lan/dblang.tar.gz";

            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36+28, dwLength-28-2);
                file.close();
            }
            QProcess p;
            p.execute(QDir::currentPath() + "/config/Lan/7za.exe x "
                      +QDir::currentPath() + "/config/Lan/dblang.tar.gz "
                      +"-o"+QDir::currentPath() + "/config/Lan/ -aoa");

            p.execute(QDir::currentPath() + "/config/Lan/7za.exe x "
                      +QDir::currentPath() + "/config/Lan/updata.tar "
                      +"-o"+QDir::currentPath() + "/config/Lan/ -aoa");

            QFile file2( QDir::currentPath() + "/config/lan/file/config/lan/DCP3_"+qByteArrayCurrentLanguage.toUpper()+".dbbhs");

            QFile file3( QDir::currentPath() + "/config/lan/DCP3_"+qByteArrayCurrentLanguage.toUpper()+".dbbhs");

           // qDebug()<<file3.exists()<<QDir::currentPath() + "/config/lan/DCP3_"+qByteArrayCurrentLanguage.toUpper()+".dbbhs";
            if((file3.exists())&&(file2.exists()))
            {
                file3.remove();
                file2.copy(QDir::currentPath() + "/config/lan/file/config/lan/DCP3_"+qByteArrayCurrentLanguage.toLower()+".dbbhs",QDir::currentPath() + "/config/lan/DCP3_"+qByteArrayCurrentLanguage.toLower()+".dbbhs");
            }
            QTimer::singleShot(4000, this, SLOT(finishUploadDBLangFile()));

            refreshMPULanguageFile();

#endif
            SynchronizingMessage->hide();

#ifdef Q_OS_LINUX
            QTimer::singleShot(4000, reloadMainMessage, SLOT(accept()));
            QTimer::singleShot(4000, this, SLOT(finishUploadDBLangFile()));
            reloadMainMessage->show();
#endif
            checkDispIsMatchDecive();

            if((bMainShow)&&(QString::number(iTimeShowMimic) != "-1"))
            {
                QTimer::singleShot(4000, this, SIGNAL(signalshowMimicDialog()));
            }

            updateConfigFile();
            reinitReport2Dialog();
       #ifdef Q_OS_WIN
            readHMIconfigWhenUseWindows();
       #endif
            refreshMainButton();
            ShowEnableButton();

            this->ui->label->setVisible(false);//刷新虚拟LED的描述


        }


    }
    else
    {
        char name[32];
        memcpy(name, uploadFileData, 32);
        QString strName =  QString(QLatin1String(name));
        if(!bSkipUploadNamedefine)
        {
           KeyviaDebug()<< QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH + strName + "  failed";
        }
        else
        {

            int dotcut=strName.indexOf(".");
            if(strName.right(strName.length()-dotcut-1)=="hmibin")
                return;


            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+9,0,QString(strName).toLatin1(),0));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+9,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        }
    }

}
/***********************************************************************************************
*函数名 : unParkDBlangFiles
*函数功能描述 : 读取完数据库翻译文件后，解压文件并更新（数据库翻译文件就是以前的dbbhs文件直接压缩打包得到）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool  MainWindow::unParkDBlangFiles()
{


    QProcess ps;
    ps.start("ps -ef");

    if(ps.waitForFinished())
    {
        QByteArray result = ps.readAll();
        char temp[14];
        memset(temp,'\0',14);

        for(int i=0;i<result.length()-13;i++)
        {
            memcpy(temp,result.data()+i,13);

            if(QString(temp)=="updatafile.sh")
                return false;

        }
    }




    QFile updatafilesh("/usr/updata/unParkDBlang.sh");
    updatafilesh.open(QIODevice::WriteOnly);
    updatafilesh.write("cd /usr/updata\n");
    updatafilesh.write("rm -rf db_lang_temp.tar.gz\n");
    updatafilesh.write("rm -rf /usr/updata/file\n");
    updatafilesh.write("rm -f /usr/updata/UpdataTree\n");
    updatafilesh.write("mv DB_lang.DAR db_lang_temp.tar.gz\n");
    updatafilesh.write("tar -xzf db_lang_temp.tar.gz\n");
    updatafilesh.close();

    int ok=QProcess::execute("sh /usr/updata/unParkDBlang.sh");
    if(ok!=0)
        return false;


//    gz_header gzHeader;

//    QFile file2("/usr/updata/db_lang_temp.tar.gz");
//    if(file2.open(QIODevice::ReadOnly))
//    {
//        QByteArray tmp=file2.read(sizeof(gz_header));
//         file2.close();

//         memcpy(&gzHeader,tmp.data(),sizeof(gz_header));

//         qDebug()<<QString::fromLatin1(gzHeader.name)<<gzHeader.name_len<<gzHeader.mtime<<gzHeader.hcrc;

//    }


    QFile file("/usr/updata/UpdataTree");
    if(true == file.open(QIODevice::ReadOnly))
    {
        QString fileStr;

        QFile updatafilesh("/usr/updata/unParkDBlang.sh");
        updatafilesh.open(QIODevice::WriteOnly);
        updatafilesh.write("cd /usr/local/config/Lan/\n");



        while(!file.atEnd())
        {



        fileStr=file.readLine();

        int dotcut=fileStr.indexOf("\t");

        QString filePath=fileStr.mid(dotcut+1,44);
        QString fileMD5=fileStr.left(dotcut);

        bool fine=false;

        QString filePath2;
        dotcut=filePath.indexOf("\n");
        filePath2=filePath.left(dotcut);

        QFile DBFile(filePath2);
        QByteArray baSrc;
        if(true == DBFile.open(QIODevice::ReadOnly))
        {
           baSrc = QCryptographicHash::hash(DBFile.readAll(), QCryptographicHash::Md5);
           if(fileMD5==QString(baSrc.toHex()))
               fine=true;

           DBFile.close();
        }

        if(!fine)
        {
            updatafilesh.close();
            continue;
        }

        QByteArray str2;


        QString filePath3;
        dotcut=filePath2.indexOf("/config/");
        filePath3=filePath2.mid(dotcut+8,filePath2.length());
        str2="cp -f /usr/updata/file/config/"+filePath3.toLatin1()+" /usr/local/config/"+filePath3.toLatin1()+"\n"\
                +"chmod 777 /usr/local/config/"+filePath3.toLatin1()+"\n";
        updatafilesh.write(str2);
        }


        updatafilesh.close();

        ok=QProcess::execute("sh /usr/updata/unParkDBlang.sh");
        if(ok!=0)
            return false;


        return true;

    }

    return false;
}
/***********************************************************************************************
*函数名 : uploadDarEndFiles
*函数功能描述 : 完成文件读取后，进行参数刷新
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::uploadDarEndFiles()
{
    return;

    if(!bfinishRefreshFiles)
    {
        QTimer::singleShot(1000,this,SLOT(uploadDarEndFiles()));
        return;
    }

    bfinishRefreshFiles=false;

    updateConfigFile();     //从配置文件中获取信息

    emit hidenMainsignal();


    qDebug()<<"uploadDarEndFiles";

    bfinishRefreshFiles=true;
    bSkipDBlang=false;
    ShowEnableButton();



    if(qByteArrayCurrentLanguage=="nouse")
    {
        SynchronizingMessage->hide();

#ifdef Q_OS_LINUX
        QTimer::singleShot(4000, reloadMainMessage, SLOT(accept()));
        QTimer::singleShot(4000, this, SLOT(finishUploadDBLangFile()));
        reloadMainMessage->show();
#endif
        bSkipHMIQN=false;
        return;
    }

}

void  MainWindow::uploadDarFileList()
{
    if(!bHaveGetLicense)
        return;

    if(!isConnectToMpu)
        return;

    if(bComIsBusy)
        return;

    if(bfinishRefreshFiles)
        return;

    if(!bstartUploadFiles)
        return;



    if(!bGetNamedefine)
    {
        if(bStartGetNamedefine)
            return;


        uploadNameDefine();
        emit setProgressBarVisible(true);
        return;
    }

    if(!bGetParaConf)
    {
        if(bStartGetParaConf)
            return;

        //qDebug()<<"bGetParaConf";

        uploadParaConf();
        emit setProgressBarVisible(true);
        return;
    }

    if(!bGetRelayDisp)
    {
        if(bStartGetRelayDisp)
            return;

        //qDebug()<<"bGetRelayDisp";
        uploadRelayDisp();
        emit setProgressBarVisible(true);
        return;
    }

    if(!bGetDBLang)
    {
        if(bStartGetDBLang)
            return;

        //qDebug()<<"bGetDBLang";

        uploadDBlangFiles();
        emit setProgressBarVisible(true);
        return;
    }

    if(SynchronizingMessage->isVisible())
       emit setProgressBarVisible(false);

}

/***********************************************************************************************
*函数名 : reLoadImage
*函数功能描述 : 重读图片，已停用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

void  MainWindow::reLoadImage()
{
}
/***********************************************************************************************
*函数名 : initLoadImage
*函数功能描述 : 读取主页面的图片，并保存在内存
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::initLoadImage()
{
    bImageHome = false;
    QString pathImageHome;
    if(iColorStyle==1)
    {
        pathImageHome = QDir::currentPath() + PNG_RELATIVE_PATH +QString("QtFrame/home.png");
    }
    else
    {
        pathImageHome = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("QtFrame/home.png");
    }

    if(ImageHome.load(pathImageHome))
    {
        //KeyviaDebug() << "loading";
        bImageHome = true;

#ifdef KF_BGR_COLOR
        //QImage bgr = pImageClose.rgbSwapped();
        PixmapHome=QPixmap::fromImage(ImageHome.rgbSwapped());
#else
        PixmapHome=QPixmap::fromImage(ImageHome);
#endif

    }

    bImageClose = false;
    QString pathImageClose;
    if(iColorStyle==1)
    {
        pathImageClose = QDir::currentPath() + PNG_RELATIVE_PATH +QString("QtFrame/572336.png");
    }
    else
    {
        pathImageClose = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("QtFrame/572336.png");
    }
    if(ImageClose.load(pathImageClose))
    {
        bImageClose = true;
#ifdef KF_BGR_COLOR
        PixmapClose=QPixmap::fromImage(ImageClose.rgbSwapped());
#else
        PixmapClose=QPixmap::fromImage(ImageClose);
#endif

    }

    QImage  ImageBackGround;
    QString backgroundPng;
    if(iColorStyle==1)
    {
        backgroundPng = QDir::currentPath() + PNG_RELATIVE_PATH +QString("BackGround.png");
    }
    else
    {
        backgroundPng = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("BackGround.png");
    }
    if(ImageBackGround.load(backgroundPng))
    {

#ifdef KF_BGR_COLOR
        PixmapBackGround=QPixmap::fromImage(ImageBackGround.rgbSwapped());
#else
        PixmapBackGround=QPixmap::fromImage(ImageBackGround);
#endif

    }

    QString strPng;
    if(iColorStyle==1)
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH +QString("L_R1.png");
    }
    else
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("L_R1.png");
    }
    if(ImageTemp_R1.load(strPng))
    {

#ifdef KF_BGR_COLOR
        PixmapLocalRemoteL=QPixmap::fromImage(ImageTemp_R1.rgbSwapped());
#else
        PixmapLocalRemoteL=QPixmap::fromImage(ImageTemp_R1);
#endif

    }
    if(iColorStyle==1)
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH +QString("L_R2.png");
    }
    else
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("L_R2.png");
    }
    if(ImageTemp_R2.load(strPng))
    {

#ifdef KF_BGR_COLOR
        PixmapLocalRemoteR=QPixmap::fromImage(ImageTemp_R2.rgbSwapped());
#else
        PixmapLocalRemoteR=QPixmap::fromImage(ImageTemp_R2);
#endif

    }
    if(iColorStyle==1)
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH +QString("L_R1_2.png");
    }
    else
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("L_R1_2.png");
    }
    if(!ImageTemp_R1_2.load(strPng))
    {
        return;
    }
    if(iColorStyle==1)
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH +QString("L_R2_2.png");
    }
    else
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("L_R2_2.png");
    }
    if(!ImageTemp_R2_2.load(strPng))
    {
        return;
    }


    QImage  ImageTemp;
    if(iColorStyle==1)
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH +QString("L_Ruse.png");
    }
    else
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("L_Ruse.png");
    }
    if(ImageTemp.load(strPng))
    {

#ifdef KF_BGR_COLOR
        PixmapLocalRemoteGreen=QPixmap::fromImage(ImageTemp.rgbSwapped().scaled(ImageTemp.width(),ImageTemp.height()).scaled(16,16,Qt::KeepAspectRatio,Qt::SmoothTransformation));
#else
        PixmapLocalRemoteGreen=QPixmap::fromImage(ImageTemp.scaled(ImageTemp.width(),ImageTemp.height()).scaled(16,16,Qt::KeepAspectRatio,Qt::SmoothTransformation));
#endif

    }

    if(iColorStyle==1)
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH +QString("L_Runuse.png");
    }
    else
    {
        strPng = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("L_Runuse.png");
    }
    if(ImageTemp.load(strPng))
    {

#ifdef KF_BGR_COLOR
        PixmapLocalRemoteGray=QPixmap::fromImage(ImageTemp.rgbSwapped().scaled(ImageTemp.width(),ImageTemp.height()).scaled(16,16,Qt::KeepAspectRatio,Qt::SmoothTransformation));
#else
        PixmapLocalRemoteGray=QPixmap::fromImage(ImageTemp.scaled(ImageTemp.width(),ImageTemp.height()).scaled(16,16,Qt::KeepAspectRatio,Qt::SmoothTransformation));
#endif

    }

    QString pathUpLeave;
    QString pathUpOn;
    QString pathDownLeave;
    QString pathDownOn;

    if(iColorStyle==1)
    {
        pathUpLeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpUp.png");
        pathUpOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpDown.png");
        pathDownLeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownUp.png");
        pathDownOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownDown.png");
    }
    else
    {
        pathUpLeave = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("/Test/UpUp.png");
        pathUpOn = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("/Test/UpDown.png");
        pathDownLeave = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("/Test/DownUp.png");
        pathDownOn = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("/Test/DownDown.png");
    }


    IconUp.addFile(pathUpLeave,QSize(32,32),QIcon::Normal);
    IconUp.addFile(pathUpOn,QSize(32,32),QIcon::Active);
    IconUp.addFile(pathUpOn,QSize(32,32),QIcon::Selected);


    IconDown.addFile(pathDownLeave,QSize(32,32),QIcon::Normal);
    IconDown.addFile(pathDownOn,QSize(32,32),QIcon::Active);
    IconDown.addFile(pathDownOn,QSize(32,32),QIcon::Selected);



    IconMimicsList.clear();

    int length = sMimicNamesList.length();
    for(int i = 0 ; i< length ;i++)
    {

    }

}
/***********************************************************************************************
*函数名 : initItemDate
*函数功能描述 : 定义每个按钮对应的函数和图片等信息
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::initItemDate()
{
    btnsInfo[0].pButton = this->ui->MenuitempBtn1;
    btnsInfo[0].pLabel = this->ui->MenuitemLabel1;
    btnsInfo[0].Name = QString(tr("Mimic"));
    btnsInfo[0].leaveImagePath = QString("Mimic2Up.png");
    btnsInfo[0].normalImagePath = QString("Mimic2Up.png");
    btnsInfo[0].onImagePath = QString("Mimic2Down.png");
    btnsInfo[0].connectSlot = QString("1showMainWiring2Dialog()");
    btnsInfo[0].connectSignalStart = QString("MenuTextroll_0_start()");
    btnsInfo[0].connectSignalStop = QString("MenuTextroll_0_stop()");


    btnsInfo[1].pButton = this->ui->MenuitempBtn2;
    btnsInfo[1].pLabel = this->ui->MenuitemLabel2;
    btnsInfo[1].Name = QString(tr("Measurement"));
    btnsInfo[1].leaveImagePath = QString("AIUp.png");
    btnsInfo[1].normalImagePath = QString("AIUp.png");
    btnsInfo[1].onImagePath = QString("AIDown.png");
    btnsInfo[1].connectSlot = QString("1showMeasurment2Dialog()");
    btnsInfo[1].connectSignalStart = QString("MenuTextroll_1_start()");
    btnsInfo[1].connectSignalStop = QString("MenuTextroll_1_stop()");


    btnsInfo[2].pButton = this->ui->MenuitempBtn3;
    btnsInfo[2].pLabel = this->ui->MenuitemLabel3;
    btnsInfo[2].Name = QString(tr("DI&DO"));
    btnsInfo[2].leaveImagePath = QString("DigitalInput2Up.png");
    btnsInfo[2].normalImagePath = QString("DigitalInput2Up.png");
    btnsInfo[2].onImagePath = QString("DigitalInput2Down.png");
    btnsInfo[2].connectSlot = QString("1showDI2Dialog()");
    btnsInfo[2].connectSignalStart = QString("MenuTextroll_2_start()");
    btnsInfo[2].connectSignalStop = QString("MenuTextroll_2_stop()");

    btnsInfo[3].pButton = this->ui->MenuitempBtn4;
    btnsInfo[3].pLabel = this->ui->MenuitemLabel4;
    btnsInfo[3].Name = QString(tr("Settings"));
    btnsInfo[3].leaveImagePath = QString("SettingUp.png");
    btnsInfo[3].normalImagePath = QString("SettingUp.png");
    btnsInfo[3].onImagePath = QString("SettingDown.png");
    btnsInfo[3].connectSlot = QString("1showSettings2Dialog()");
    btnsInfo[3].connectSignalStart = QString("MenuTextroll_3_start()");
    btnsInfo[3].connectSignalStop = QString("MenuTextroll_3_stop()");

    btnsInfo[4].pButton = this->ui->MenuitempBtn5;
    btnsInfo[4].pLabel = this->ui->MenuitemLabel5;
    btnsInfo[4].Name = QString(tr("Report&Events"));
    btnsInfo[4].leaveImagePath = QString("ReportUp.png");
    btnsInfo[4].normalImagePath = QString("ReportUp.png");
    btnsInfo[4].onImagePath = QString("ReportDown.png");
    btnsInfo[4].connectSlot = QString("1showReport2Dialog()");
    btnsInfo[4].connectSignalStart = QString("MenuTextroll_4_start()");
    btnsInfo[4].connectSignalStop = QString("MenuTextroll_4_stop()");


    btnsInfo[5].pButton = this->ui->MenuitempBtn6;
    btnsInfo[5].pLabel = this->ui->MenuitemLabel6;
    btnsInfo[5].Name = QString(tr("Analog Input"));
    btnsInfo[5].leaveImagePath = QString("InputUp.png");
    btnsInfo[5].normalImagePath = QString("InputUp.png");
    btnsInfo[5].onImagePath = QString("InputDown.png");
    btnsInfo[5].connectSlot = QString("1showAI2Dialog()");
    btnsInfo[5].connectSignalStart = QString("MenuTextroll_5_start()");
    btnsInfo[5].connectSignalStop = QString("MenuTextroll_5_stop()");

    btnsInfo[6].pButton = this->ui->MenuitempBtn7;
    btnsInfo[6].pLabel = this->ui->MenuitemLabel7;
    btnsInfo[6].Name = QString(tr("Analog OutPut"));
    btnsInfo[6].leaveImagePath = QString("OutUp.png");
    btnsInfo[6].normalImagePath = QString("OutUp.png");
    btnsInfo[6].onImagePath = QString("OutDown.png");
    btnsInfo[6].connectSlot = QString("1showAO2Dialog()");
    btnsInfo[6].connectSignalStart = QString("MenuTextroll_6_start()");
    btnsInfo[6].connectSignalStop = QString("MenuTextroll_6_stop()");

    btnsInfo[7].pButton = this->ui->MenuitempBtn8;
    btnsInfo[7].pLabel = this->ui->MenuitemLabel8;
    btnsInfo[7].Name = QString(tr("Configuration"));
    btnsInfo[7].leaveImagePath = QString("ParamUp.png");
    btnsInfo[7].normalImagePath = QString("ParamUp.png");
    btnsInfo[7].onImagePath = QString("ParamDown.png");
    btnsInfo[7].connectSlot = QString("1showConfiguration2Dialog()");
    btnsInfo[7].connectSignalStart = QString("MenuTextroll_7_start()");
    btnsInfo[7].connectSignalStop = QString("MenuTextroll_7_stop()");

    btnsInfo[8].pButton = this->ui->MenuitempBtn9;
    btnsInfo[8].pLabel = this->ui->MenuitemLabel9;
    btnsInfo[8].Name = QString(tr("Communication"));
    btnsInfo[8].leaveImagePath = QString("ComUp.png");
    btnsInfo[8].normalImagePath = QString("ComUp.png");
    btnsInfo[8].onImagePath = QString("ComDown.png");
    btnsInfo[8].connectSlot = QString("1showCommunication2Dialog()");
    btnsInfo[8].connectSignalStart = QString("MenuTextroll_8_start()");
    btnsInfo[8].connectSignalStop = QString("MenuTextroll_8_stop()");

    btnsInfo[9].pButton = this->ui->MenuitempBtn10;
    btnsInfo[9].pLabel = this->ui->MenuitemLabel10;
    btnsInfo[9].Name = QString(tr("Test"));
    btnsInfo[9].leaveImagePath = QString("TestUp.png");
    btnsInfo[9].normalImagePath = QString("TestUp.png");
    btnsInfo[9].onImagePath = QString("TestDown.png");
    btnsInfo[9].connectSlot = QString("1showTests2Dialog()");
    btnsInfo[9].connectSignalStart = QString("MenuTextroll_9_start()");
    btnsInfo[9].connectSignalStop = QString("MenuTextroll_9_stop()");

    btnsInfo[10].pButton = this->ui->MenuitempBtn11;
    btnsInfo[10].pLabel = this->ui->MenuitemLabel11;
    btnsInfo[10].Name = QString(tr("Password"));
    btnsInfo[10].leaveImagePath = QString("PasswordUp.png");
    btnsInfo[10].normalImagePath = QString("PasswordUp.png");
    btnsInfo[10].onImagePath = QString("PasswordDown.png");
    btnsInfo[10].connectSlot = QString("1showPassword2Dialog()");
    btnsInfo[10].connectSignalStart = QString("MenuTextroll_10_start()");
    btnsInfo[10].connectSignalStop = QString("MenuTextroll_10_stop()");

    btnsInfo[11].pButton = this->ui->MenuitempBtn12;
    btnsInfo[11].pLabel = this->ui->MenuitemLabel12;
    btnsInfo[11].Name = QString(tr("Language"));
    btnsInfo[11].leaveImagePath = QString("LanUp.png");
    btnsInfo[11].normalImagePath = QString("LanUp.png");
    btnsInfo[11].onImagePath = QString("LanDown.png");
    btnsInfo[11].connectSlot = QString("1showLanguage2Dialog()");
    btnsInfo[11].connectSignalStart = QString("MenuTextroll_11_start()");
    btnsInfo[11].connectSignalStop = QString("MenuTextroll_11_stop()");

    btnsInfo[12].pButton = this->ui->MenuitempBtn13;
    btnsInfo[12].pLabel = this->ui->MenuitemLabel13;
    btnsInfo[12].Name = QString(tr("Date&Time"));
    btnsInfo[12].leaveImagePath = QString("TimeUp.png");
    btnsInfo[12].normalImagePath = QString("TimeUp.png");
    btnsInfo[12].onImagePath = QString("TimeDown.png");
    btnsInfo[12].connectSlot = QString("1showTime2Dialog()");
    btnsInfo[12].connectSignalStart = QString("MenuTextroll_12_start()");
    btnsInfo[12].connectSignalStop = QString("MenuTextroll_12_stop()");


    btnsInfo[13].pButton = this->ui->MenuitempBtn14;
    btnsInfo[13].pLabel = this->ui->MenuitemLabel14;
    btnsInfo[13].Name = QString(tr("Update&Backup"));
    btnsInfo[13].leaveImagePath = QString("USBUp.png");
    btnsInfo[13].normalImagePath = QString("USBUp.png");
    btnsInfo[13].onImagePath = QString("USBDown.png");
    btnsInfo[13].connectSlot = QString("1showUpdate2Dialog()");
    btnsInfo[13].connectSignalStart = QString("MenuTextroll_13_start()");
    btnsInfo[13].connectSignalStop = QString("MenuTextroll_13_stop()");


    btnsInfo[14].pButton = this->ui->MenuitempBtn15;
    btnsInfo[14].pLabel = this->ui->MenuitemLabel15;
    btnsInfo[14].Name = QString(tr("Disturbance"));
    btnsInfo[14].leaveImagePath = QString("AboutUp.png");
    btnsInfo[14].normalImagePath = QString("AboutUp.png");
    btnsInfo[14].onImagePath = QString("AboutDown.png");
    btnsInfo[14].connectSlot = QString("1showHelp2Dialog()");
    btnsInfo[14].connectSignalStart = QString("MenuTextroll_15_start()");
    btnsInfo[14].connectSignalStop = QString("MenuTextroll_15_stop()");


    btnsInfo[15].pButton = this->ui->MenuitempBtn16;
    btnsInfo[15].pLabel = this->ui->MenuitemLabel16;
    btnsInfo[15].Name = QString(tr("About"));
    btnsInfo[15].leaveImagePath = QString("Statue2Up.png");
    btnsInfo[15].normalImagePath = QString("Statue2Up.png");
    btnsInfo[15].onImagePath = QString("Statue2Down.png");
    btnsInfo[15].connectSlot = QString("1showStaters2Dialog()");
    btnsInfo[15].connectSignalStart = QString("MenuTextroll_14_start()");
    btnsInfo[15].connectSignalStop = QString("MenuTextroll_14_stop()");



}
/***********************************************************************************************
*函数名 : showTemperature
*函数功能描述 : 显示温度 已停用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showTemperature(QString text)
{
    this->ui->TemperatureLabel->setText(tr("Temperature:")+text +"°C");
}
/***********************************************************************************************
*函数名 : showMeasurment2Dialog
*函数功能描述 :构建测量页面，并显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showMeasurment2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initMeasurement();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();
}
/***********************************************************************************************
*函数名 : showDI2Dialog
*函数功能描述 :构建DI页面，并显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showDI2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initDI();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showSettings2Dialog
*函数功能描述 :构建定值页面，并显示
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showSettings2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initSettings();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showReport2Dialog
*函数功能描述 :显示报告&事项
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showReport2Dialog()
{
    usleep(1);

    hidenMain();
    reportwidget->show();
    reportwidget->showreportnow();
    emit showreport();

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);
//qDebug()<<"showReport2Dialog";
}
/***********************************************************************************************
*函数名 : reinitReport2Dialog
*函数功能描述 :重新构造报告&事项，刷新语言的时候用到，后来发现刷新期间容易操作其他页面导致崩溃，所以设置完语言后直接提示重启HMI程序，此函数就没用了
*函数参数 : 无
*函数返回值 :
*作者 : dcl
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::reinitReport2Dialog()
{
    usleep(1);


    initGlobalData();

    if(NULL!=reportwidget)
       reportwidget->close();

    reportwidget = new KeyviaFrameBase(this);
    reportwidget->hide();
    reportwidget->initReport();

    SynchronizingMessage->hide();

    connect(reportwidget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));


}

/***********************************************************************************************
*函数名 : showAI2Dialog
*函数功能描述 :构建AI页面并且显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showAI2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initAI();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();
}
/***********************************************************************************************
*函数名 : showAO2Dialog
*函数功能描述 :构建AI页面并且显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showAO2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initAO();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showConfiguration2Dialog
*函数功能描述 :构建配置页面并且显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showConfiguration2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initConfiguration();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showCommunication2Dialog
*函数功能描述 :构建通讯页面并且显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showCommunication2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initCommunication();

    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showTests2Dialog
*函数功能描述 :构建测试页面并且显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showTests2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initTests();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    connect(this,SIGNAL(plotSignalToTestPage()),widget,SIGNAL(sendSignalToTestPlotDotSignal()));

    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showPassword2Dialog
*函数功能描述 :构建密码页面并且显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showPassword2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initPassword();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showLanguage2Dialog
*函数功能描述 :构建语言页面并且显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showLanguage2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initLanguage();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showTime2Dialog
*函数功能描述 :构建日期时间页面并且显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showTime2Dialog()
{

    if(bshowTime)
        return;
    bshowTime=true;

    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initTime();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(setTimeFlag()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : setTimeFlag
*函数功能描述 :设定一个标志，当进入时间页面时，停止刷新时间
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::setTimeFlag()
{
   bshowTime=false;
}
/***********************************************************************************************
*函数名 : showRunning2Dialog
*函数功能描述 :构建并显示Running页面，已经停用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showRunning2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initRunning();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();
}
/***********************************************************************************************
*函数名 : showStaters2Dialog
*函数功能描述 :构建并显示关于页面，已经停用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showStaters2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initStaters();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showMainWiring2Dialog
*函数功能描述 :构建并显示主接线图页面
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showMainWiring2Dialog()
{

    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initMimic();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showUpdate2Dialog
*函数功能描述 :构建并显示升级页面
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showUpdate2Dialog()
{
    if(bshowUpdate)
        return;

    bshowUpdate=true;

    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initUpdate();

    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(hideUpdateFlag()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showUpdateFromPcDialog
*函数功能描述 :构建并显示升级页面（从维护软件升级）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showUpdateFromPcDialog()
{
    if(bshowUpdate)
        return;

    bshowUpdate=true;
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initUpdateFromPC();

    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(hideUpdateFlag()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showHelp2Dialog
*函数功能描述 :构建并显示帮助页面
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showHelp2Dialog()
{
    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initHelp();
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),this,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),this,SLOT(receiveKeyEvent(input_event)));
#endif
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();
    widget->show();

}
/***********************************************************************************************
*函数名 : showMimicDialog
*函数功能描述 :构建并显示主接线突页面（自动调出，不是点击主接线图按钮）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showMimicDialog()
{
    if(showmimicByKey)//接收到显示主接线图的报文
    {
        if(bShowMimic)
        {
            //qDebug()<<1;
            return;
        }
    }
    else//如果通过定时器进入此函数，判断条件
    {
        if((bShowMimic)||(bOpenUpdatePage)||(bDownloadDisturbance)||(!bHaveDownLoadDar))//当正在显示主接线图、正在升级、正在下载录波、正在下载dar文件的时候不显示主接线图
        {
           // qDebug()<<2<<bOpenUpdatePage<<bDownloadDisturbance<<bHaveDownLoadDar;
            return;
        }
        if((!bGetLcdini)//当没有获取MPU版本、没有连接到MPU、正在显示升级进度条、消息对话框正在显示时，过1000ms重试
                ||(!bHaveGetVersion)
                ||(!isConnectToMpu)
                ||(bshowUpgradeMPUMessage)
                ||(!message->isHidden())
                )
        {
            //QTimer::singleShot(1000,this,SLOT(showMimicDialog()));
           // qDebug()<<3<<bHaveGetVersion<<isConnectToMpu<<bshowUpgradeMPUMessage;
            return;
        }


        if(!VoidLicensemessage->isHidden())
              return;

        if(false==moduleobject->DeviceNameList.loadlocal)//当没有加载完三个文件的时候不显示（可能会崩溃）
        {
            if(false==moduleobject->DeviceNameList.bfinish)//判断文件的设备名是否已经检查过，V2已经取消了这个功能
            {
                if(!bshowedSynchronizing)//无用代码
                {
                    bshowedSynchronizing=true;
                    //qDebug()<<4;
                    return;
                }
                else
                {
                    qDebug()<<5;
                    return;
                }
            }
        }

        if(iTimeShowMimic==-1)//判断是否禁止返回主接线图
        {
            return;
        }

    }
    usleep(1);
   // qDebug()<<6;
//如果满足全部条件，那么首先隐藏主页面，然后显示主接线图
    emit hidenMainsignal();//隐藏主页面
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    emit stopMimicTime();//取消定时器
    widget->initMimic();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));//当退出主接线图时，显示主页面

    hidenMain();
    widget->show();

    emit CloseAuthWindowSignal();


}
/***********************************************************************************************
*函数名 : showAbout2Dialog
*函数功能描述 :构建并显示关于页面
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showAbout2Dialog()
{

    usleep(1);
    KeyviaFrameBase *widget = new KeyviaFrameBase(this);
    widget->initAbout();
    connect(widget,SIGNAL(destroyed(QObject*)),this,SLOT(showMain()));
    hidenMain();

    widget->show();

}
/***********************************************************************************************
*函数名 : hidenMain
*函数功能描述 :隐藏主页后，断开不必要的连接
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::hidenMain()
{
    bMainShow = false;
    if(bHaveShowedMimic)
        emit   restartMimicTime();

    if(!bShowMimic)
    {
      emit refreshLcdLightOffTime();
    }

    for(int i = 0; i < 16 ; i++)
    {
       btnsInfo[i].pButton->clearFocus();
    }

    disconnect(this,SLOT(receiveKeyEvent(input_event)));

#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),(MainWindow*)pKeyviaMainWindow,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),pNumWidget,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
    connect(keys,SIGNAL(sentKeyEvent(input_event)),(MainWindow*)pKeyviaMainWindow,SLOT(restartMimicTimeByEvent()),Qt::DirectConnection);
#endif
}
void  MainWindow::showMainByPC()
{
    //qDebug()<<"showMainByPC";
   // this->raise();
   // qDebug()<<"showMainByPC";
}

/***********************************************************************************************
*函数名 : showMain
*函数功能描述 :显示主页，当从触摸屏厕所页面退出时延迟500ms显示，其他情况下立刻显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showMain()
{
    if(showPlotTest)
    {
        QTimer::singleShot(500,this,SLOT(showMainDelay()));
        showPlotTest=false;
    }
    else
    {
        QTimer::singleShot(1,this,SLOT(showMainDelay()));
    }

    this->repaint();


}
/***********************************************************************************************
*函数名 : selectItem
*函数功能描述 :没有使用示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::selectItem()
{
    if(!reportwidget->isHidden())
        return;
    if(bHaveShowedMimic)
        emit restartMimicTime();

    for(int i = 0; i < 16 ; i++)
    {
        if((KeyviaButton *)sender() == btnsInfo[i].pButton)
        {
            currentSelectBtn = i;
            break;
        }
    }

    selectItemEvent(currentSelectBtn);
}
/***********************************************************************************************
*函数名 : selectItemEvent
*函数功能描述 :当聚焦到主页上的图标后，下边下面的文字循环显示
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::selectItemEvent(int select)
{
    if(!bFinishLoadMain)
        return;

    for(int i = 0; i < 16 ; i++)
    {
        if(i == select)
        {
            btnsInfo[i].pButton->setFocus();

            (this->* menuTextRollStartList[i])();
        }
        else
        {
            (this->* menuTextRollStopList[i])();
        }
    }
}

/***********************************************************************************************
*函数名 : setTitleTime
*函数功能描述 :设置右上角的日期和时间
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::setTitleTime(QString time)
{
    if(bDebugMode)
    {
       if(this->ui->TitleTimeLabel->font().pointSize()==TITLE_TIME_FT_SIZE)
       {
        QFont ft;
        ft.setPointSize(TITLE_TIME_FT_SIZE_MINI);
        this->ui->TitleTimeLabel->setFont(ft);
       }
    }
    this->ui->TitleTimeLabel->setText(time);



}
/***********************************************************************************************
*函数名 : receiveKeyEvent
*函数功能描述 :处理键盘事件
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::receiveKeyEvent(input_event ev)
{

    //qDebug()<<bMainShow;


    if(ev.value != 0) return ;
    if(ev.type != 1) return;

    if(bHaveShowedMimic)
        emit restartMimicTime();
    emit refreshLcdLightOffTime();

    if(!bFinishLoadMain)
        return;

    if(this->isHidden())
        return;

    if(!bMainShow)
        return;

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
        if((iShowUpdatePageOnMain==0)&&(currentSelectBtn==14))
            currentSelectBtn = (currentSelectBtn-currentSelectBtn%4)+(currentSelectBtn%4 + 4 - 2)%4;
        else
            currentSelectBtn = (currentSelectBtn-currentSelectBtn%4)+(currentSelectBtn%4 + 4 - 1)%4;
#ifdef NO_USE_MIMIC
        if(currentSelectBtn == 0)
            currentSelectBtn = 15;
        selectItemEvent(currentSelectBtn);
#endif

        selectItemEvent(currentSelectBtn);
        break;
    case KEY_RIGHT:
        if((iShowUpdatePageOnMain==0)&&(currentSelectBtn==12))
            currentSelectBtn = (currentSelectBtn-currentSelectBtn%4)+(currentSelectBtn%4 + 4 + 2)%4;
        else
            currentSelectBtn = (currentSelectBtn-currentSelectBtn%4)+(currentSelectBtn%4 + 4 + 1)%4;
#ifdef NO_USE_MIMIC
        if(currentSelectBtn == 0)
            currentSelectBtn = 1;
        selectItemEvent(currentSelectBtn);
#endif
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_UP:
        if((iShowUpdatePageOnMain==0)&&(currentSelectBtn==1))
            currentSelectBtn = (currentSelectBtn+16 -4-4)%16;
        else
            currentSelectBtn = (currentSelectBtn+16 -4 )%16;
#ifdef NO_USE_MIMIC
        if(currentSelectBtn == 0)
            currentSelectBtn = 12;
        selectItemEvent(currentSelectBtn);
#endif

        selectItemEvent(currentSelectBtn);
        break;
    case KEY_DOWN:
        if((iShowUpdatePageOnMain==0)&&(currentSelectBtn==9))
            currentSelectBtn = (currentSelectBtn+16 +4+4)%16;
        else
            currentSelectBtn = (currentSelectBtn+16 +4 )%16;
#ifdef NO_USE_MIMIC
        if(currentSelectBtn == 0)
            currentSelectBtn = 4;
        selectItemEvent(currentSelectBtn);
#endif

        selectItemEvent(currentSelectBtn);
        break;
    case KEY_ENTER:

        if(skipOnceBecauseMessageUpgradeMPU)
        {
            skipOnceBecauseMessageUpgradeMPU=false;
            break;
        }

        if(MessageOfSynchronizingisFocusIn)
        {
            SynchronizingMessage->hide();
            MessageOfSynchronizingisFocusIn=false;
        }



        mainButtonHasFocus=false;
        for(int i = 0; i < 16 ; i++)
        {
            if(btnsInfo[i].pButton->hasFocus())
            {
                mainButtonHasFocus=true;
            }

        }

        if((!bShowMimic)&&(mainButtonHasFocus))
        {
          btnsInfo[currentSelectBtn].pButton->clicked();
        }
        break;

    case KEY_FRAMEBACK:
        break;
    case KEY_TAB:

        break;
    default:
        return;
    }
}

/***********************************************************************************************
*函数名 : event
*函数功能描述 :当与点击时，更新熄屏计数器
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool MainWindow::event(QEvent *e)
{

    if(e->type() == QEvent::MouseButtonPress)
    {
        emit refreshLcdLightOffTime();
    }

   return  QMainWindow::event(e);
}
/***********************************************************************************************
*函数名 : LedTestSlot
*函数功能描述 :当按下的按键为led测试灯的时候，进行led灯测试
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::LedTestSlot(int number)
{
    if(LED_test_key!=number)
      return;

    emit startLedsTestSignal();


}
/***********************************************************************************************
*函数名 : saveScreenToUsbSlot
*函数功能描述 :保存截图到优盘
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::saveScreenToUsbSlot(int number)
{
    (void)number;
    if(bsavefiletousb)
      return;
    bsavefiletousb=true;



    typedef unsigned int UINT;
    typedef unsigned char UCHAR;
    UINT m_Width = 480, m_Height = 640;
    UINT i, j;
    char buf[m_Width*m_Height*2];
    short buf2[m_Width*m_Height];
    QFile fb0("/dev/fb0");
    fb0.open(QIODevice::ReadOnly);
    fb0.read(buf,sizeof(buf));
    fb0.close();
    BYTE sg_BHeader[] = {
        0x42, 0x4D, 0x36, 0x58, 0x02, 0x00, 0x00, 0x00,  0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x28, 0x00,
        0x00, 0x00, 0x40, 0x01, 0x00, 0x00, 0xF0, 0x00,  0x00, 0x00, 0x01, 0x00, 0x10, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,  0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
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

    unsigned short *p = (unsigned short *)buf;
    for(i = 0; i < m_Width; i++)
    {
        for(j = 0; j < m_Height; j++)
        {
            unsigned short *c = p + i * m_Height;
            unsigned short cc;
            cc = RGB565TO1555(*(c + j));
            buf2[(j) * (m_Width)+i]=cc;
        }
    }

    char *p2 = (char *)buf2;
    QByteArray imgtemp;
    imgtemp.resize(sizeof(sg_BHeader)+sizeof(buf));
    memcpy(imgtemp.data(),sg_BHeader,sizeof(sg_BHeader));
    memcpy(imgtemp.data()+sizeof(sg_BHeader),p2,sizeof(buf));

    QImage PixmapTempBmp;
    PixmapTempBmp.loadFromData(imgtemp,"bmp");
    PixmapTempBmp.save(QDir::currentPath()+"/savedscreen.png","png");

    sendScreenToUsbSlot();

}
/***********************************************************************************************
*函数名 : sendScreenToUsbSlot
*函数功能描述 :发送数据到优盘
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::sendScreenToUsbSlot()
{

    if(pTransimitObject->breStartTransimitFile)
    {
        if(!bshowNoteWait)
        {
          bshowNoteWait=true;
          NoteBox(tr("Warning"), tr("Screenshot will be saved after other files are transferred"));
        }
        QTimer::singleShot(1000,this,SLOT(sendScreenToUsbSlot()));
        return;
    }

    bshowNoteWait=false;

    QFile pngfile(QDir::currentPath()+"/savedscreen.png");
    pngfile.open(QIODevice::ReadOnly);

    QByteArray pngTemp;
    pngTemp= pngfile.readAll();

    pngfile.close();
    memcpy(DownloadFileData,pngTemp.data(),pngfile.size());

    WORD	wTmp = 0x55AA;
    for(DWORD i=0; i < pngfile.size(); i++)
    {
        wTmp += DownloadFileData[i];
    }
    wTmp=~wTmp;

    QString fileName =QDateTime::currentDateTime().toString("yyyyMMddHHmmss")+".png";
    transmitBMPtoUSBBox->setText(tr("Save ")+fileName+tr(" to USB disk"));
    transmitBMPtoUSBBox->show();

    TFileTransmitMessage fileParam;
    QByteArray array = fileName.toLatin1();
    memset(fileParam.fileName, 0, 32);
    memcpy(fileParam.fileName, array.data(), array.size());

    fileParam.isDownload = true;
    fileParam.fileLength=pngfile.size();
    fileParam.CRC=wTmp;

    emit setTransmitThreadStatus(true);

    qDebug()<<"";

    startUploadFile(fileParam);

    //startTransmitFileToWindows(fileParam);



    emit settransmitBMPProgressBarVisible(true);
    emit settransmitBMPProgressBarBtnshow(true);
    emit settransmitBMPProgressBarName("");
    emit setProcessBarTimeoutSlotSignal();
}
/***********************************************************************************************
*函数名 : setHideKeyviaNoteBox
*函数功能描述 :显示保存成功对话框
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::setHideKeyviaNoteBox()
{
    bsavefiletousb=false;
    transmitBMPtoUSBBox->hide();
    transmitBMPtoUSBBox->m_pProcessBar->setValue(0);
    NoteBox(tr("Warning"), tr("Save Successful"));
}
/***********************************************************************************************
*函数名 : setTimeoutKeyviaNoteBox
*函数功能描述 :当更新进度条不更新的时候，提示超时，当重试超过规定次数后，显示失败
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::setTimeoutKeyviaNoteBox()
{
    if(!bsavefiletousb)
        return;

    if(!isConnectToMpu)
    {
        QTimer::singleShot(1000,this,SLOT(setTimeoutKeyviaNoteBox()));
        return;
    }

    if(bReadyProfnet)
    {
        if(iProcessBarTimeoutCount>30)
        {
            iProcessBarTimeoutCount=0;
            bsavefiletousb=false;

            transmitBMPtoUSBBox->hide();
            setTransmitThreadStatus(false);
            NoteBox(tr("Warning"), tr("Timeout"));
            return;
        }
    }
    else
    {
        if(iProcessBarTimeoutCount>19)
        {
            iProcessBarTimeoutCount=0;
            bsavefiletousb=false;

            transmitBMPtoUSBBox->hide();
            setTransmitThreadStatus(false);
            NoteBox(tr("Warning"), tr("Timeout"));
            return;
        }

    }
    if(transmitBMPtoUSBBox->m_pProcessBar->value()==iProcessBarPre)
    {
        iProcessBarTimeoutCount++;
    }
    else
    {
        iProcessBarTimeoutCount=0;
    }

    iProcessBarPre=transmitBMPtoUSBBox->m_pProcessBar->value();
    QTimer::singleShot(1000,this,SLOT(setTimeoutKeyviaNoteBox()));

}
/***********************************************************************************************
*函数名 : showErrOfFailedSaveImageSlot
*函数功能描述 :当保存文件到优盘失败的时候，显示保存失败
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::showErrOfFailedSaveImageSlot()
{
    bsavefiletousb=false;
    transmitBMPtoUSBBox->hide();
    NoteBox(tr("Warning"), tr("Save Failed"));
}
/***********************************************************************************************
*函数名 : saveLanguageFile
*函数功能描述 :存盘当前语言
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::saveLanguageFile()
{
    QByteArray currentLanguage("en-gb", 5);
    char BcurrentLan[5];
    memcpy(BcurrentLan, currentLanguage.data(), currentLanguage.size());
    QString filePath =  QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
    QFile fileCfg(filePath);
    if(true == fileCfg.open(QIODevice::ReadWrite))
    {
        fileCfg.seek(0);
        fileCfg.write(BcurrentLan, 5);
        fileCfg.close();
    }

    QDir dir("/usr/mmcblk1p6/");
    if(dir.exists())
    {
        filePath =  "/usr/mmcblk1p6/"+QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
        QFile fileCfg2(filePath);
        if(true == fileCfg2.open(QIODevice::ReadWrite))
        {
            fileCfg2.seek(0);
            fileCfg2.write(BcurrentLan, 5);
            fileCfg2.close();
        }
    }
    else
    {
        filePath =  "/usr/mmcblk1p7/"+QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
        QFile fileCfg2(filePath);
        if(true == fileCfg2.open(QIODevice::ReadWrite))
        {
            fileCfg2.seek(0);
            fileCfg2.write(BcurrentLan, 5);
            fileCfg2.close();
        }
    }
    //KeyviaDebug() << "saveLanguageFile<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<";
}
/***********************************************************************************************
*函数名 : initLanguageFile
*函数功能描述 :读取当前语言并且更新
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::initLanguageFile()
{
    memset(qByteArrayCurrentLanguage.data(), 0, 5);
    QString filePath =  QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
    QFile fileCfg(filePath);
    if(true == fileCfg.open(QIODevice::ReadWrite))
    {
        char pwTmp[5];
        fileCfg.seek(0);
        memset(pwTmp, 0, 5);
        fileCfg.read(pwTmp, 5);

        memcpy(qByteArrayCurrentLanguage.data(),pwTmp,5);
        fileCfg.close();
    }
    xml *myxml = new  xml();
    languagelist = new KeyviaLanguagesDataClass();

    myxml->readWidgetCfg(QString("lan"),LANGUAGETYPE,(PTR)languagelist);
    delete myxml;

    pTrans =  new QTranslator();
    refreshLanguageFile();
//    refreshMPULanguageFile();
}
/***********************************************************************************************
*函数名 : saveCurrentUseMimic
*函数功能描述 :保存当前主接线图
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::saveCurrentUseMimic()
{

    QString filePath =  QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "currentUseMimic.ind";
    QSettings   *currentUseMimicini = new QSettings(filePath,QSettings::IniFormat);
    currentUseMimicini->beginGroup("CurrentMimic");
    currentUseMimicini->setValue("MimicName",strCurrentMimicName);
    currentUseMimicini->endGroup();
    //KeyviaDebug() << "save ing mimic";
    delete currentUseMimicini;

    QDir dir("/usr/mmcblk1p6/");
    if(dir.exists())
    {
        filePath =  "/usr/mmcblk1p6/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "currentUseMimic.ind";
        QSettings   *currentUseMimicini2 = new QSettings(filePath,QSettings::IniFormat);
        currentUseMimicini2->beginGroup("CurrentMimic");
        currentUseMimicini2->setValue("MimicName",strCurrentMimicName);
        currentUseMimicini2->endGroup();
        //KeyviaDebug() << "save ing mimic";
        delete currentUseMimicini2;
    }
    else
    {
        filePath =  "/usr/mmcblk1p7/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "currentUseMimic.ind";
        QSettings   *currentUseMimicini2 = new QSettings(filePath,QSettings::IniFormat);
        currentUseMimicini2->beginGroup("CurrentMimic");
        currentUseMimicini2->setValue("MimicName",strCurrentMimicName);
        currentUseMimicini2->endGroup();
        //KeyviaDebug() << "save ing mimic";
        delete currentUseMimicini2;
    }
}
/***********************************************************************************************
*函数名 : loadCurrentUseMimic
*函数功能描述 :读取当前主接线图
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::loadCurrentUseMimic()
{
    QString filePath =  QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "currentUseMimic.ind";
    QSettings   *currentUseMimicini = new QSettings(filePath,QSettings::IniFormat);

    strCurrentMimicName = currentUseMimicini->value("CurrentMimic/MimicName","").toString();

    delete currentUseMimicini;
}

/***********************************************************************************************
*函数名 : loadLcdini
*函数功能描述 :读取lcdini记载的信息
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::loadLcdini()
{
    QString filePath =  QDir::currentPath() + "/" +CONFIG_RELATIVE_PATH + "lcd.ini";
    QSettings   *lcdini = new QSettings(filePath,QSettings::IniFormat);

    iBackLightLeave = lcdini->value("Lcd/BackLightLeave","").toInt();
    iTimeBackLightOff = lcdini->value("Lcd/TimeBackLightOff","").toInt();
    iTimeShowMimic  = lcdini->value("Lcd/TimeShowMimic","").toInt();
    iColorStyle=lcdini->value("Lcd/ColoStyle","").toInt();
    //itransmit_file_to_usb_key=lcdini->value("Lcd/TransMitFileToUSBkey","").toInt();
    LED_test_key=lcdini->value("Lcd/LEDTest","").toInt();
    iShowUpdatePageOnMain=lcdini->value("Lcd/ShowUpdatePageOnMain","").toInt();

    iLinkType=lcdini->value("Lcd/LinkType","").toInt();
    iRemoteIPA=lcdini->value("Lcd/RemoteIPA","").toInt();
    iRemoteIPB=lcdini->value("Lcd/RemoteIPB","").toInt();
    iRemoteIPC=lcdini->value("Lcd/RemoteIPC","").toInt();
    iRemoteIPD=lcdini->value("Lcd/RemoteIPD","").toInt();
    iRemotePort=lcdini->value("Lcd/RemotePort","").toInt();
    iLocalIPA=lcdini->value("Lcd/LocalIPA","").toInt();
    iLocalIPB=lcdini->value("Lcd/LocalIPB","").toInt();
    iLocalIPC=lcdini->value("Lcd/LocalIPC","").toInt();
    iLocalIPD=lcdini->value("Lcd/LocalIPD","").toInt();

    if((iBackLightLeave==0)&&(iTimeBackLightOff==0)&&(iTimeShowMimic==0)&&(iColorStyle==0)&&(LED_test_key==0))
    {
        QTimer::singleShot(1000,this,SLOT(loadLcdini()));
        qDebug()<<"reload lcd.ini";
        return;
    }

    if((itransmit_file_to_usb_key>4)||(itransmit_file_to_usb_key<0))
        itransmit_file_to_usb_key=0;

    if(iColorStyle!=2)
        iColorStyle=1;
    if(iTimeShowMimic > 1200000)
        iTimeShowMimic = -1;
    if((iTimeShowMimic < 60000)&&(iTimeShowMimic > 0))
        iTimeShowMimic = 60000;

    if((iTimeBackLightOff >=0) && (iTimeBackLightOff<60000))
        iTimeBackLightOff= 60000;

#ifdef NO_USB_LCDOFF
    iTimeBackLightOff = -1;
    iBackLightLeave = 3;
#endif
    delete lcdini;


    QString filePath2 =  QDir::currentPath() + "/" +CONFIG_RELATIVE_PATH + "lcd.ini";
    QSettings   *lcdini2 = new QSettings(filePath2,QSettings::IniFormat);
    lcdini2->beginGroup("Lcd");
    lcdini2->setValue("BackLightLeave",iBackLightLeave);
    lcdini2->setValue("TimeBackLightOff",iTimeBackLightOff);
    lcdini2->setValue("TimeShowMimic",iTimeShowMimic);
    lcdini2->setValue("ColoStyle",iColorStyle);
    //lcdini2->setValue("TransMitFileToUSBkey",itransmit_file_to_usb_key);
    lcdini2->setValue("LEDTest",LED_test_key);
    lcdini2->setValue("ShowUpdatePageOnMain",iShowUpdatePageOnMain);

    lcdini2->setValue("LinkType",iLinkType);
    lcdini2->setValue("RemoteIPA",iRemoteIPA);
    lcdini2->setValue("RemoteIPB",iRemoteIPB);
    lcdini2->setValue("RemoteIPC",iRemoteIPC);
    lcdini2->setValue("RemoteIPD",iRemoteIPD);
    lcdini2->setValue("RemotePort",iRemotePort);
    lcdini2->setValue("LocalIPA",iLocalIPA);
    lcdini2->setValue("LocalIPB",iLocalIPB);
    lcdini2->setValue("LocalIPC",iLocalIPC);
    lcdini2->setValue("LocalIPD",iLocalIPD);


    lcdini2->endGroup();
    //KeyviaDebug() << "save ing lcd config";
    delete lcdini2;
#ifdef Q_OS_LINUX
    system("sync");
    QString strSH = QString("echo ") + QString::number(iBackLightLeave+3) + QString(" > /sys/devices/platform/backlight/backlight/backlight/brightness ");
    system(strSH.toLocal8Bit());
#endif

    ((MainWindow*)(pKeyviaMainWindow))->syncfiles("config/lcd.ini");

    bGetLcdini=true;

}
/***********************************************************************************************
*函数名 : saveKeyMimic
*函数功能描述 :保存主接线图参数（隐藏或显示哪些控件）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::saveKeyMimic()
{

    QString filePath =  QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
    QSettings   *keyMimicini = new QSettings(filePath,QSettings::IniFormat);
    keyMimicini->beginGroup("KeyMimic");
    keyMimicini->setValue("Key",(int)mimic_quick_key);
    keyMimicini->endGroup();
    delete keyMimicini;

    QDir dir("/usr/mmcblk1p6/");
    if(dir.exists())
    {
        filePath =  "/usr/mmcblk1p6/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
        QSettings   *keyMimicini2 = new QSettings(filePath,QSettings::IniFormat);
        keyMimicini2->beginGroup("KeyMimic");
        keyMimicini2->setValue("Key",(int)(mimic_quick_key));
        keyMimicini2->setValue("showActiveGroup",bVisableActiveGroup);
        keyMimicini2->setValue("showTemperature",bVisableTemputerl);
        keyMimicini2->setValue("showLocalRemoteLed",bVisableLocalRemoteLed);
        keyMimicini2->setValue("showLocalRemoteSwitch",bVisableLocalRemoteSwitch);
        keyMimicini2->setValue("showMimicOpConfirm",bVisableMimicOpConfirmCheckBox);
        keyMimicini2->endGroup();
        KeyviaDebug() << "save ing mimic";
        delete keyMimicini2;
    }
    else
    {
        filePath =  "/usr/mmcblk1p7/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
        QSettings   *keyMimicini2 = new QSettings(filePath,QSettings::IniFormat);
        keyMimicini2->beginGroup("KeyMimic");
        keyMimicini2->setValue("Key",(int)(mimic_quick_key));
        keyMimicini2->setValue("showActiveGroup",bVisableActiveGroup);
        keyMimicini2->setValue("showTemperature",bVisableTemputerl);
        keyMimicini2->setValue("showLocalRemoteLed",bVisableLocalRemoteLed);
        keyMimicini2->setValue("showLocalRemoteSwitch",bVisableLocalRemoteSwitch);
        keyMimicini2->setValue("showMimicOpConfirm",bVisableMimicOpConfirmCheckBox);
        keyMimicini2->endGroup();
        KeyviaDebug() << "save ing mimic";
        delete keyMimicini2;
    }

    ((MainWindow*)(pKeyviaMainWindow))->syncfiles("mimic/KeyMimic.ind");
}
/***********************************************************************************************
*函数名 : loadKeyMimic
*函数功能描述 :读取主接线图参数（隐藏或显示哪些控件）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::loadKeyMimic()
{
    QString filePath =  QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
    QSettings   *keyMimicini = new QSettings(filePath,QSettings::IniFormat);

    mimic_quick_key = (MiminQuickKey)keyMimicini->value("KeyMimic/Key","").toInt();
    bVisableActiveGroup = keyMimicini->value("KeyMimic/showActiveGroup","").toBool();
    bVisableTemputerl = keyMimicini->value("KeyMimic/showTemperature","").toBool();
    bVisableLocalRemoteLed = keyMimicini->value("KeyMimic/showLocalRemoteLed","").toBool();
    bVisableLocalRemoteSwitch = keyMimicini->value("KeyMimic/showLocalRemoteSwitch","").toBool();
    bVisableMimicOpConfirmCheckBox=keyMimicini->value("KeyMimic/showMimicOpConfirm","").toBool();
    delete keyMimicini;
}
/***********************************************************************************************
*函数名 : refreshLanguageFile
*函数功能描述 :更新语言（重新刷新翻译文件）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::refreshLanguageFile()
{
    QString qmFileName = "";
    if(QString("nouse") == QString(qByteArrayCurrentLanguage))
    {
//        KeyviaDebug() << "Translate File is not Used,Default:English";
        qApp->removeTranslator(pTrans);
        this->update();
        if(bMenuInited)
            updataLanguageMenu();
        return;
    }
    for(int i = 0 ; i  < languagelist->langList.length() ; i++)
    {

        if( languagelist->langList.at(i).code.toLatin1() == QString(qByteArrayCurrentLanguage))
        {
            qmFileName = QString("lang_") + qByteArrayCurrentLanguage + ".qm";
            break;
        }
    }

    if (qmFileName == "")
    {
        KeyviaDebug() << qByteArrayCurrentLanguage << "is not support now";
        qApp->removeTranslator(pTrans);
        this->update();
        if(bMenuInited)
            updataLanguageMenu();
        return;
    }


    QString filePath = QDir::currentPath() + CONFIG_LANGUAGE_PATH + qmFileName;
    if(true == pTrans->load(filePath))
    {
        //KeyviaDebug() << "load translate OK";
        qApp->removeTranslator(pTrans);
        qApp->installTranslator(pTrans);
        this->update();
        if(bMenuInited)
            updataLanguageMenu();
    }
    else
    {
        KeyviaDebug() << "load translate failed:" << filePath;
    }

    initGlobalData();
    refreshMPULanguageFile();
}
/***********************************************************************************************
*函数名 : updataLanguageMenu
*函数功能描述 :停用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::updataLanguageMenu()
{
    initItemDate();

    for(int i = 0 ; i < 16 ;i ++)
    {
        btnsInfo[i].pLabel->setText(btnsInfo[i].Name);

    }
    //设置字号
    QFont ft;
    ft.setPointSize(TITLE_NAME_FT_SIZE);
    QFontMetrics fm(ft);
    int width;
    QRect rec ;
    for(int i = 0 ; i < 16 ;i ++)
    {

        rec = fm.boundingRect(btnsInfo[i].pLabel->text());
        width = rec.width();
        //KeyviaDebug() << "fm.width :" << QString::number(i) << "  " <<  QString::number(width);
        //KeyviaDebug() << "pLabel->rect() :" << QString::number(i) << "  " <<  QString::number(btnsInfo[i].pLabel->rect().width());
        if(width > btnsInfo[i].pLabel->rect().width()-2)
        {
            btnsInfo[i].pLabel->setAlignment(Qt::AlignLeft);
        }
        else
        {
            btnsInfo[i].pLabel->setAlignment(Qt::AlignHCenter);
        }
    }
}
/***********************************************************************************************
*函数名 : refreshMPULanguageFile
*函数功能描述 :更新数据库翻译文件
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::refreshMPULanguageFile()
{


    QString dbtrFileName = "";
    QString dbtrFileName2 = "";
    if(QString("nouse") == QString(qByteArrayCurrentLanguage))
    {
        g_dbTranslator.UnLoad(dbTransatorBuf, 0x7FFFF);
        return;
    }
    for(int i = 0 ; i  < languagelist->langList.length() ; i++)
    {

        if( languagelist->langList.at(i).code.toLatin1() == QString(qByteArrayCurrentLanguage))
        {
                dbtrFileName = QString("DCP3_") + qByteArrayCurrentLanguage.toUpper() + ".dbbhs";

                dbtrFileName2 = QString("DCP3_") + qByteArrayCurrentLanguage.toLower() + ".dbbhs";

            break;
        }
    }

    if (dbtrFileName == "")
    {
        KeyviaDebug() << qByteArrayCurrentLanguage << "is not support dbbhs now";
        g_dbTranslator.UnLoad(dbTransatorBuf, 0x7FFFF);
        return;
    }

    QString filePath = QDir::currentPath() + CONFIG_LANGUAGE_PATH + dbtrFileName;
    QString filePath2 = QDir::currentPath() + CONFIG_LANGUAGE_PATH + dbtrFileName2;
    QFile fileLan(filePath);
    QFile fileLan2(filePath2);

    if(!fileLan.exists())
    {
        if(!fileLan2.exists())
        {
            dbtrFileName = QString("DCP3_") + qByteArrayCurrentLanguage.toUpper() + ".dbbhs";
            filePath = QDir::currentPath() + CONFIG_LANGUAGE_PATH + dbtrFileName;
            fileLan.setFileName(filePath);
            if(!fileLan.exists())
            {
                dbtrFileName = QString("DCP3_") + qByteArrayCurrentLanguage.toLower() + ".dbbhs";
                filePath2 = QDir::currentPath() + CONFIG_LANGUAGE_PATH + dbtrFileName;
                fileLan2.setFileName(filePath2);

                if(!fileLan2.exists())
                {
                    KeyviaDebug() << dbtrFileName << "open failed!";

//                    NoteBox(tr("Warning"), tr("open dbbhs failed!"));
                    return;
                }
                else
                {
                    dbtrFileName = QString("DCP3_") + qByteArrayCurrentLanguage.toLower() + ".dbbhs";
                    filePath = QDir::currentPath() + CONFIG_LANGUAGE_PATH + dbtrFileName;
                    fileLan.setFileName(filePath);
                }
            }
        }
        else
        {
            filePath = QDir::currentPath() + CONFIG_LANGUAGE_PATH + dbtrFileName2;
            fileLan.setFileName(filePath);
        }

    }


//    qDebug()<<filePath;


    if(true == fileLan.open(QIODevice::ReadWrite))
    {
        if(g_dbTranslator.m_bIsDBTransOk)
            g_dbTranslator.UnLoad(dbTransatorBuf, 0x7FFFF);

        DWORD dwLen = fileLan.size();
        fileLan.read((char*)dbTransatorBuf, dwLen);
        fileLan.close();
        g_dbTranslator.Load(dbTransatorBuf, dwLen);
    }
    else
    {
        KeyviaDebug() << filePath <<"load dbtr translate failed!";
    }


}
/***********************************************************************************************
*函数名 : updataMPULanguageMenu
*函数功能描述 :更新数据库翻译文件 停用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::updataMPULanguageMenu()
{

}
/***********************************************************************************************
*函数名 : initMainWidget
*函数功能描述 :构建主页
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::initMainWidget()
{


    QPalette pal_back(this->palette());
#ifdef Q_OS_LINUX
    if(iColorStyle==1)
     pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B));
    else
     pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_B_2));
#else
    if(iColorStyle==1)
     pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_R));
    else
     pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_R_2));

#endif
    this->setPalette(pal_back);
    this->setAutoFillBackground(true);

    pal_back.setBrush(QPalette::Background,QBrush(PixmapBackGround));
    this->ui->workSpacewidget->setAutoFillBackground(true);
    this->ui->workSpacewidget->setPalette(pal_back);


    //设定标头
    this->ui->TitleWidget->setAutoFillBackground(true);
    this->ui->TitleNameLabel->setText(tr("MENU"));
    this->ui->TitleNameLabel->setText(tr(""));
    //设定背景色
    QPalette pal_title(this->palette());
#ifdef Q_OS_LINUX
    if(iColorStyle==1)
      pal_title.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B));
    else
      pal_title.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_B_2));

#else
    if(iColorStyle==1)
      pal_title.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_R));
    else
      pal_title.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_R_2));
#endif
    this->ui->TitleWidget->setPalette(pal_title);
    //设置字号
    QFont ft;
    ft.setPointSize(TITLE_NAME_FT_SIZE);
    //设置字体颜色
    QPalette pa;
    pa.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R,TITLE_NAME_COLOR_G,TITLE_NAME_COLOR_B)/*Qt::white*/);
    this->ui->TitleNameLabel->setFont(ft);
    this->ui->TitleNameLabel->setPalette(pa);

    //设置字号
    //QFont ft;
    ft.setPointSize(TITLE_TIME_FT_SIZE);
    //设置字体颜色
    pa.setColor(QPalette::WindowText,QColor(TITLE_TIME_COLOR_R,TITLE_TIME_COLOR_G,TITLE_TIME_COLOR_B)/*Qt::white*/);
    this->ui->TitleTimeLabel->setFont(ft);
    this->ui->TitleTimeLabel->setPalette(pa);
    connect( ((MainWindow *)(pKeyviaMainWindow))->pKeyviaHmiTime,SIGNAL(currentTimeString(QString)),
             this,SLOT(setTitleTime(QString)));

    //设置所有按钮的字体
    ft.setPointSize(BUTTON_NAME_FT_SIZE);
#ifdef Q_OS_LINUX
    pa.setColor(QPalette::WindowText,BUTTON_NAME_COLOR);
#else
    pa.setColor(QPalette::WindowText,BUTTON_NAME_COLOR_2);
#endif
    initItemDate();

    menuTextRollStartList[0] = &MainWindow::MenuTextroll_0_start;
    menuTextRollStartList[1] = &MainWindow::MenuTextroll_1_start;
    menuTextRollStartList[2] = &MainWindow::MenuTextroll_2_start;
    menuTextRollStartList[3] = &MainWindow::MenuTextroll_3_start;
    menuTextRollStartList[4] = &MainWindow::MenuTextroll_4_start;
    menuTextRollStartList[5] = &MainWindow::MenuTextroll_5_start;
    menuTextRollStartList[6] = &MainWindow::MenuTextroll_6_start;
    menuTextRollStartList[7] = &MainWindow::MenuTextroll_7_start;
    menuTextRollStartList[8] = &MainWindow::MenuTextroll_8_start;
    menuTextRollStartList[9] = &MainWindow::MenuTextroll_9_start;
    menuTextRollStartList[10] = &MainWindow::MenuTextroll_10_start;
    menuTextRollStartList[11] = &MainWindow::MenuTextroll_11_start;
    menuTextRollStartList[12] = &MainWindow::MenuTextroll_12_start;
    menuTextRollStartList[13] = &MainWindow::MenuTextroll_13_start;
    menuTextRollStartList[14] = &MainWindow::MenuTextroll_14_start;
    menuTextRollStartList[15] = &MainWindow::MenuTextroll_15_start;

    menuTextRollStopList[0] = &MainWindow::MenuTextroll_0_stop;
    menuTextRollStopList[1] = &MainWindow::MenuTextroll_1_stop;
    menuTextRollStopList[2] = &MainWindow::MenuTextroll_2_stop;
    menuTextRollStopList[3] = &MainWindow::MenuTextroll_3_stop;
    menuTextRollStopList[4] = &MainWindow::MenuTextroll_4_stop;
    menuTextRollStopList[5] = &MainWindow::MenuTextroll_5_stop;
    menuTextRollStopList[6] = &MainWindow::MenuTextroll_6_stop;
    menuTextRollStopList[7] = &MainWindow::MenuTextroll_7_stop;
    menuTextRollStopList[8] = &MainWindow::MenuTextroll_8_stop;
    menuTextRollStopList[9] = &MainWindow::MenuTextroll_9_stop;
    menuTextRollStopList[10] = &MainWindow::MenuTextroll_10_stop;
    menuTextRollStopList[11] = &MainWindow::MenuTextroll_11_stop;
    menuTextRollStopList[12] = &MainWindow::MenuTextroll_12_stop;
    menuTextRollStopList[13] = &MainWindow::MenuTextroll_13_stop;
    menuTextRollStopList[14] = &MainWindow::MenuTextroll_14_stop;
    menuTextRollStopList[15] = &MainWindow::MenuTextroll_15_stop;

    QString pathOn;
    QString pathLeave;
    QString pathNoraml;
    for(int i = 0 ; i < 16 ;i ++)
    {
        //设置按钮
        if(iColorStyle==1)
        {
            pathOn =  QDir::currentPath() + PNG_RELATIVE_PATH +btnsInfo[i].onImagePath;
            pathLeave =  QDir::currentPath() + PNG_RELATIVE_PATH + btnsInfo[i].leaveImagePath;
            pathNoraml =  QDir::currentPath() + PNG_RELATIVE_PATH + btnsInfo[i].normalImagePath;
        }
        else
        {
            pathOn =  QDir::currentPath() + PNG_RELATIVE_PATH_2 +btnsInfo[i].onImagePath;
            pathLeave =  QDir::currentPath() + PNG_RELATIVE_PATH_2 + btnsInfo[i].leaveImagePath;
            pathNoraml =  QDir::currentPath() + PNG_RELATIVE_PATH_2 + btnsInfo[i].normalImagePath;
        }

        btnsInfo[i].pLabel->setFont(ft);
        btnsInfo[i].pLabel->setPalette(pa);
        btnsInfo[i].pLabel->setText(btnsInfo[i].Name);
        btnsInfo[i].pButton->setIconSize(QSize(100,100));
        btnsInfo[i].pButton->setStyleSheet("border:none");

        QImage qImageLeave;
        QPixmap qPixmapLeave;
        QImage qImageOn;
        QPixmap qPixmapOn;
        QIcon icon;
        if(qImageLeave.load(pathLeave))
        {
#ifdef KF_BGR_COLOR
            qPixmapLeave=QPixmap::fromImage(qImageLeave.rgbSwapped());
#else
            qPixmapLeave=QPixmap::fromImage(qImageLeave);
#endif

            icon.addPixmap(qPixmapLeave,QIcon::Normal);
        }
        else
        {
            icon.addFile(pathLeave,QSize(100,100),QIcon::Normal);
        }

        if(qImageOn.load(pathOn))
        {
#ifdef KF_BGR_COLOR
            qPixmapOn=QPixmap::fromImage(qImageOn.rgbSwapped());
#else
            qPixmapOn=QPixmap::fromImage(qImageOn);
#endif
            icon.addPixmap(qPixmapOn,QIcon::Active);
            icon.addPixmap(qPixmapOn,QIcon::Selected);
        }
        else
        {
            icon.addFile(pathOn,QSize(100,100),QIcon::Active);
            icon.addFile(pathOn,QSize(100,100),QIcon::Selected);
        }

        btnsInfo[i].pButton->setIcon(icon);
        connect(btnsInfo[i].pButton,SIGNAL(clicked(bool)),this,SLOT(selectItem()));

        connect(btnsInfo[i].pButton,SIGNAL(clicked(bool)),pKeyviaMainWindow,btnsInfo[i].connectSlot.toStdString().c_str());
        connect(pKeyviaMainWindow,(QString("2")+btnsInfo[i].connectSignalStart).toStdString().c_str(),btnsInfo[i].pLabel,SLOT(startscroll()));
        connect(pKeyviaMainWindow,(QString("2")+btnsInfo[i].connectSignalStop).toStdString().c_str(),btnsInfo[i].pLabel,SLOT(stopscroll()));

        btnsInfo[i].pButton->setEnabled(false);

    }
#ifdef NO_USE_MIMIC
    btnsInfo[0].pButton->setEnabled(false);
    btnsInfo[0].pButton->setFocusPolicy(Qt::NoFocus);
#endif

    btnsInfo[15].pButton->setEnabled(true);

    //初始化温度label
    ft.setPointSize(BUTTON_T_FT_SIZE);
    pa.setColor(QPalette::WindowText,BUTTON_T_COLOR);
    this->ui->TemperatureLabel->setFont(ft);
    this->ui->TemperatureLabel->setPalette(pa);

    showTemperature("10");

    currentSelectBtn = 0;
#ifdef NO_USE_MIMIC
    currentSelectBtn = 1;
#endif
    this->ui->TemperatureLabel->setVisible(false);
    selectItemEvent(currentSelectBtn);
    disconnect(this,SLOT(receiveKeyEvent(input_event)) );
#ifdef Q_OS_LINUX
    connect(keys,SIGNAL(sentKeyEvent(input_event)),this,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif


    ft.setPointSize(TITLE_NAME_FT_SIZE);
    QFontMetrics fm(ft);
    int width;
    QRect rec ;
    for(int i = 0 ; i < 16 ;i ++)
    {

        rec = fm.boundingRect(btnsInfo[i].pLabel->text());
        width = rec.width();
        //KeyviaDebug() << "fm.width :" << QString::number(i) << "  " <<  QString::number(width);
        //KeyviaDebug() << "pLabel->rect() :" << QString::number(i) << "  " <<  QString::number(btnsInfo[i].pLabel->rect().width());
        if(width > btnsInfo[i].pLabel->rect().width()-2)
        {
            btnsInfo[i].pLabel->setAlignment(Qt::AlignLeft);

        }
        else
        {
            btnsInfo[i].pLabel->setAlignment(Qt::AlignHCenter);

        }

        btnsInfo[i].pLabel->setScrollMode(KeyviaLabel::SCROOLMODE_ONE_HEAD);

    }

    bMenuInited = true;




}
/***********************************************************************************************
*函数名 : refreshMainWidget
*函数功能描述 :刷新主页（升级时会直接刷新显示缓冲区，导致画面撕裂，刷新主页解决这个问题）
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::refreshMainButton()
{
    for(int i=0;i<16;i++)
    {
        btnsInfo[i].pLabel->repaint();
        btnsInfo[i].pButton->repaint();
    }
}
/***********************************************************************************************
*函数名 : ShowEnableButton
*函数功能描述 :停用
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::ShowEnableButton()
{

   // b_start_test_report=true;

    for(int i=0;i<16;i++)
    {
        btnsInfo[i].pButton->setEnabled(true);
    }

    if(iShowUpdatePageOnMain==0)
    {
        btnsInfo[13].pButton->setEnabled(false);
    }
    else
    {
        btnsInfo[13].pButton->setEnabled(true);
    }
}
void  MainWindow::deletHMIlogFlagAfterStartUp()
{
    QFile file("/usr/local/log/startup.txt");

    if(file.exists())
        file.remove();

}

/***********************************************************************************************
*函数名 : initMimicNames
*函数功能描述  ： 刷新主接线图列表
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::initMimicNames()
{
    QString path =QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH;
    sMimicNamesList.clear();
    QDir dir(path);


    dir.setSorting(QDir::Name);
    dir.setFilter(QDir::Dirs|QDir::NoSymLinks);

    foreach(QFileInfo item, dir.entryInfoList())
    {
        QString name = item.fileName();

        if(name=="."||name==".."||name=="public"||name=="private")
            continue;

        sMimicNamesList.append(name);
    }
}
/***********************************************************************************************
*函数名 : initGlobalData
*函数功能描述  ： 更新全局数据
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::initGlobalData()
{
    strList_communication_protocal.clear();
    strList_communication_protocal << "NULL" <<"KF_Net" << "KF_Maint" << "SHELL" << "IEC103"
                                   <<"IEC101"<<"IEC104" << "Modbus-RTU" << "Modbus-TCP";
    strList_AI_AIRange_Type.clear();
    strList_AI_AIRange_Type << "-20~20mA" << " 4 ~20mA" << tr("Fiber") <<tr("Reserve")<< "-10~10V"<< "4~20mA(S)"<<tr("Invalid");

    strList_AI_AIRange_Polarity.clear();
    strList_AI_AIRange_Polarity << tr("Positive") << tr("Negative");

    strList_AO_ChannelRange_Polarity.clear();
    strList_AO_ChannelRange_Polarity << tr("Bipolar") << tr("Unipolar") ;

    strList_Config_RC_Attribute.clear();
    strList_Config_RC_Attribute  << tr("AutoReset") << tr("Holding");

}

void  MainWindow::markStartUPApp()
{
    QFile file("/usr/local/log/startup.txt");

    if(file.size()>14)//短期重启次数超过三次，强制删除log文件
    {

        QFile updatafilesh("/usr/updata/delLog.sh");
        updatafilesh.open(QIODevice::WriteOnly);
        updatafilesh.write("rm -f /usr/local/log/log.list\n");
        updatafilesh.close();

        QProcess::execute("sh /usr/updata/delLog.sh");
    }

    if(file.open(QIODevice::Append))
    {
        file.write("StartUp");
        file.close();

    }

}
/***********************************************************************************************
*函数名 : firstShowMimicDialog
*函数功能描述  ： 第一次显示主接线突，开机时预防崩溃
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::firstShowMimicDialog()
{
    if(bHaveShowedMimic)//全局变量，当已经显示过一次主接线图后，此函数将不再被执行
        return;

    if( QString::number(iTimeShowMimic) == "-1")//判断是否不返回主接线图
        return;

    if(!bHaveDownLoadDar)//正在读取文件时不返回主接线图
        return;

    if((!bHaveGetLicense)||(!bGetLcdini))//没获取License或者没有获取lcdini参数时不返回主接线图
        return;

    if(!bLicenseRight)//当License错误时先显示提醒，然后再返回主接线图
    {
        if(!bfirstVoidLicensemessage)
        {

            bfirstVoidLicensemessage=true;
            //bVoidLicensemessageshow=true;
#ifdef Q_OS_LINUX
            usleep(1000000);
#endif
            //qDebug()<<bfirstVoidLicensemessage<<bHaveGetLicense<<bLicenseRight;

           // QTimer::singleShot(30000, message, SLOT(VoidLicensemessage()));
            //VoidLicensemessage->show();
            //bVoidLicensemessageshow=false;

            if(!bHaveShowedMimic)
            {
                //KeyviaDebug()<<"3";
                bHaveShowedMimic = true;
                emit signalshowMimicDialog();
            }

        }
    }
    else
    {
        if(!bHaveShowedMimic)
        {
            //KeyviaDebug()<<"4";
            VoidLicensemessage->hide();
            bHaveShowedMimic = true;
            emit signalshowMimicDialog();
        }
    }


}
/***********************************************************************************************
*函数名 : LRFocusOut
*函数功能描述  ： 主接线图上的本地远方图标
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::LRFocusOut()
{
    //KeyviaDebug()<<"LRFocusOut";
#ifdef KF_BGR_COLOR
        PixmapLocalRemoteL=QPixmap::fromImage(ImageTemp_R1.rgbSwapped());
        PixmapLocalRemoteR=QPixmap::fromImage(ImageTemp_R2.rgbSwapped());
#else
        PixmapLocalRemoteL=QPixmap::fromImage(ImageTemp_R1);
        PixmapLocalRemoteR=QPixmap::fromImage(ImageTemp_R2);
#endif
    emit LRimgLoadsuccess();
}
/***********************************************************************************************
*函数名 : LRFocusIn
*函数功能描述  ： 主接线图上的本地远方图标
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::LRFocusIn()
{
    //KeyviaDebug()<<"LRFocusIn";

#ifdef KF_BGR_COLOR
        PixmapLocalRemoteL=QPixmap::fromImage(ImageTemp_R1_2.rgbSwapped());
        PixmapLocalRemoteR=QPixmap::fromImage(ImageTemp_R2_2.rgbSwapped());
#else
        PixmapLocalRemoteL=QPixmap::fromImage(ImageTemp_R1_2);
        PixmapLocalRemoteR=QPixmap::fromImage(ImageTemp_R2_2);
#endif
    emit LRimgLoadsuccess();
}
/***********************************************************************************************
*函数名 : restartMimicTimeByEvent
*函数功能描述  ： 事件驱动刷新主接线图定时器
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void   MainWindow::restartMimicTimeByEvent()
{

 //qDebug()<<"bcanBeRestartReturnmimicTimer";
    bcanBeRestartReturnmimicTimer=true;

//    if(!bSKipRefreshLCDBackLightOffOnce)
//       bRefreshLCDBackLightOffTimer = true;
//    else
//        bSKipRefreshLCDBackLightOffOnce=false;


//    emit plotSignalToTestPage();

}
/***********************************************************************************************
*函数名 : restartMimicTimeByEvent
*函数功能描述  ： 定时器刷新主接线图定时器
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void   MainWindow::restartMimicTimeBytimer()
{

    //qDebug()<<"restartMimicTimeBytimer"<<bHaveShowedMimic<<bcanBeRestartReturnmimicTimer;


    if(bHaveShowedMimic&&bcanBeRestartReturnmimicTimer)
    {
        bcanBeRestartReturnmimicTimer=false;
        emit   restartMimicTime();
    }

    if(SynchronizingMessage->isVisible())
    {
        if (valueofProessBar==SynchronizingMessage->m_pProcessBar->value())
        {
            timesofNoChangeOfProessBar++;
        }
        else
            timesofNoChangeOfProessBar=0;

        valueofProessBar=SynchronizingMessage->m_pProcessBar->value();
    }


    if(timesofNoChangeOfProessBar>10)
    {
        if(timesofRetryReloadDarFiles<3)
        {
            timesofRetryReloadDarFiles++;
            timesofNoChangeOfProessBar=0;

            emit stopTransimitFileSignal();

            QTimer::singleShot(2000,this,SLOT(resetUploadFileFlagSlot()));//立刻重读会出问题：结束传输的返回帧会置isReadyTransmit为false，此时如果开始太快会终止文件传输

            return;
        }
        else
        {
            if(!bshowDlgofRetryMessage)
                return;

            bshowDlgofRetryMessage=false;

            QString str=SynchronizingMessage->m_pProcessBarLabel->text();
            if(str==("DB Lang"))
            {
                SynchronizingMessage->hide();
                return;
            }
#ifdef Q_OS_LINUX
            QString setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200);}";
#else
            QString setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80);}";
#endif

            QString messagestr;
            QMessageBox message;
            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
            messagestr=tr("Update ")+SynchronizingMessage->m_pProcessBarLabel->text()+" "+tr("error!")+"\n"+tr("Retry it?");
            message.setText(messagestr);
            message.setIcon(QMessageBox::Warning);
            message.removeButton(message.button(QMessageBox::Cancel));
            message.removeButton(message.button(QMessageBox::Ok));
            message.addButton(QMessageBox::Cancel);
            message.addButton(QMessageBox::Ok);
            message.setButtonText(QMessageBox::Cancel,tr("Cancel"));
            message.setButtonText(QMessageBox::Ok,tr("Ok"));
            message.setStyleSheet(setStyleSheetstr);

            emit stopTransimitFileSignal();

            QTimer::singleShot(15000,message.button(QMessageBox::Cancel),SLOT(click()));

            if(message.exec() == QMessageBox::Ok)
            {
                timesofRetryReloadDarFiles=0;
                bshowDlgofRetryMessage=true;


                QTimer::singleShot(2000,this,SLOT(resetUploadFileFlagSlot()));//立刻重读会出问题：结束传输的返回帧会置isReadyTransmit为false，此时如果开始太快会终止文件传输


                return;
            }
            SynchronizingMessage->hide();

        }
    }
}

void   MainWindow::resetUploadFileFlagSlot()
{
    bStartGetNamedefine=false;

    bStartGetParaConf=false;

    bStartGetRelayDisp=false;

    bStartGetDBLang=false;
}

/***********************************************************************************************
*函数名 : skipUploadparaSlot
*函数功能描述  ： 跳过传输文件后标记已完成并且开始读取下一个文件
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void   MainWindow::skipUploadparaSlot()
{
   // qDebug()<<"skipUploadparaSlot";
//    SynchronizingMessage->hide();
//    if((!bHaveGetVersion)||(!bGetLcdini)||(!bHaveGetDeviceType))
//    {
//        QTimer::singleShot(1000,this,SLOT(skipUploadparaSlot()));
//        return;
//    }
//    SynchronizingMessage->show();

    moduleobject->DeviceNameList.loadlocal=false;
    bGetParaConf=true;
    bStartGetParaConf=false;
}
/***********************************************************************************************
*函数名 : skipUploadrelaySlot
*函数功能描述  ： 跳过传输文件后标记已完成并且开始读取下一个文件
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void   MainWindow::skipUploadrelaySlot()
{

//    if((!bHaveGetVersion)||(!bGetLcdini)||(!bHaveGetDeviceType))
//    {
//        QTimer::singleShot(1000,this,SLOT(skipUploadrelaySlot()));
//        return;
//    }

    moduleobject->DeviceNameList.loadlocal=true;

    retrygetdevicenamefromNamedefine=0;
    retrygetdevicenamefromParaconf=0;
    retrygetdevicenamefromRelayDisp=0;

    bGetRelayDisp=true;
    bStartGetRelayDisp=false;

}
/***********************************************************************************************
*函数名 : skipUploadNamedefineslot
*函数功能描述  ： 跳过传输文件后标记已完成并且开始读取下一个文件
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void   MainWindow::skipUploadBDLangslot()
{

//    SynchronizingMessage->hide();
//    if((!bHaveGetVersion)||(!bGetLcdini)||(!bHaveGetDeviceType))
//    {
//        QTimer::singleShot(1000,this,SLOT(skipUploadBDLangslot()));
//        return;
//    }

        bGetDBLang=true;
        bStartGetDBLang=false;

}
void   MainWindow::skipUploadNamedefineslot()
{


//    if((!bHaveGetVersion)||(!bGetLcdini)||(!bHaveGetDeviceType))
//    {
//        QTimer::singleShot(1000,this,SLOT(skipUploadNamedefineslot()));
//        return;
//    }

//    SynchronizingMessage->hide();
    bGetNamedefine=true;
    bStartGetNamedefine=false;
    moduleobject->DeviceNameList.loadlocal=false;

}
/***********************************************************************************************
*函数名 : checkDispIsMatchDecive
*函数功能描述  ： 检查参数文件是否和当前设定的设备匹配
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool  MainWindow::checkDispIsMatchDecive()
{
    if(MPUVersion==2)
    {
        moduleobject->DeviceNameList.bfinish=true;
        return true;
    }


    qDebug()<<"checkDispIsMatchDecive";

    if((!bHaveGetVersion)||(!bGetLcdini)||(!bHaveGetDeviceType))
    {
        QTimer::singleShot(1000,this,SLOT(checkDispIsMatchDecive()));
        return false;
    }


    if(!moduleobject->DeviceNameList.bGetNameDefineName)
    {
        int ok=0;
        ok=moduleobject->getDeviceName("/NameDefine.DAR");
        if(ok!=0)
        {
            if(retrygetdevicenamefromNamedefine>5)
            {
               return false;
            }
            QTimer::singleShot(1000,this,SLOT(checkDispIsMatchDecive()));
            retrygetdevicenamefromNamedefine++;
            return false;
        }
    }
    if(!moduleobject->DeviceNameList.bGetParaConfName)
    {
        int ok=0;
        ok=moduleobject->getDeviceName("/ParaConf.DAR");
        if(ok!=0)
        {
            if(retrygetdevicenamefromParaconf>5)
            {
                return false;
            }
            QTimer::singleShot(1000,this,SLOT(checkDispIsMatchDecive()));
            retrygetdevicenamefromParaconf++;
            return false;
        }
    }
    if(!moduleobject->DeviceNameList.bGetRelayDispName)
    {
        int ok=0;
        ok=moduleobject->getDeviceName("/RelayDisp.DAR");

        if(ok!=0)
        {
            if(retrygetdevicenamefromRelayDisp>5)
            {
                return false;
            }
            QTimer::singleShot(1000,this,SLOT(checkDispIsMatchDecive()));
            retrygetdevicenamefromRelayDisp++;
            return false;
        }
    }

    retrygetdevicenamefromNamedefine=0;
    retrygetdevicenamefromParaconf=0;
    retrygetdevicenamefromRelayDisp=0;

    moduleobject->DeviceNameList.bfinish=true;
    bool ok=false;
    QString setStyleSheetstr;
#ifdef Q_OS_LINUX
    setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200);}";
#else
    setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80);}";
#endif



    QString DeviceNameFromMPU(moduleobject->DeviceNameList.DeviceNameFromMPU);
    QString relayTemp(moduleobject->DeviceNameList.RelayDispName);
    if(relayTemp != DeviceNameFromMPU)
    {
        QString messagestr;
        messagestr=tr("RelayDisp.DAR is not match the Device.\n\nRelayDisp:")+relayTemp+"\n"+tr("\nDevice:")+DeviceNameFromMPU;


        message->setText(messagestr);
        message->setIcon(QMessageBox::Warning);
        message->removeButton(message->button(QMessageBox::Close));
        message->removeButton(message->button(QMessageBox::Ok));
        message->addButton(QMessageBox::Close);
        message->setButtonText(QMessageBox::Close,tr("Close"));
        message->setStyleSheet(setStyleSheetstr);
        message->exec();
        ok=false;
    }
    QString NameDefine(moduleobject->DeviceNameList.NameDefineName);
    if(NameDefine !=DeviceNameFromMPU)
    {
        QString messagestr;
        messagestr=tr("NameDefine.DAR is not match the Device.\n\nNameDefine:")+NameDefine+"\n"+tr("\nDevice:")+DeviceNameFromMPU;
        message->setText(messagestr);
        message->setIcon(QMessageBox::Warning);

        message->removeButton(message->button(QMessageBox::Close));
        message->removeButton(message->button(QMessageBox::Ok));

        message->addButton(QMessageBox::Close);
        message->setButtonText(QMessageBox::Close,tr("Close"));
        message->setStyleSheet(setStyleSheetstr);
        message->exec();
        ok=false;
    }
    QString ParaConf(moduleobject->DeviceNameList.ParaConfName);
    if(ParaConf !=DeviceNameFromMPU)
    {
        QString messagestr;
        messagestr=tr("ParaConf.DAR is not match the Device.\n\nParaConf:")+ParaConf+"\n"+tr("\nDevice:")+DeviceNameFromMPU;
        message->setText(messagestr);
        message->setIcon(QMessageBox::Warning);
        message->removeButton(message->button(QMessageBox::Close));
        message->removeButton(message->button(QMessageBox::Ok));
        message->addButton(QMessageBox::Close);
        message->setButtonText(QMessageBox::Close,tr("Close"));
        message->setStyleSheet(setStyleSheetstr);
        message->exec();
        ok=false;
    }
    if(!ok)
      return false;

    return true;

}
/***********************************************************************************************
*函数名 : RepaintMain
*函数功能描述  ： 当recovery检测到主程序崩溃后会有记录，此时程序再次运行起来后会现重启以下HMI程序防止崩溃
*函数参数 : 无
*函数返回值 :
*作者 : zjm
*函数创建日期 :
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  MainWindow::RepaintMain()
{
    QProcess::execute("/usr/local/tslibtest/bin/ts_calibrate -s \"Revived Successfully\" 1");
    QProcess::execute("killall -9 \"dcp3\"");
}
void MainWindow::service_listen()
{
#ifdef Q_OS_LINUX
        QDBusMessage message =QDBusMessage::createSignal("/test", "net.connman", "toRecoveryIamAlive");
        message<<"";
        QDBusConnection::sessionBus().send(message);

       // qDebug()<<"service_listen";
       // QTimer::singleShot(1000,this,SLOT(service_listen()));
#endif
}
void MainWindow::service_get_recovery_message(QByteArray str)
{
    AppMessage Message;
    memset(&Message,0,sizeof(AppMessage));
    memcpy(&Message,str.data(),sizeof(AppMessage));

    switch(Message.type)
    {
    case APP_GET_STATUS:
        recovery_return_status(Message);
        break;
    default:
        break;
    }

}
void MainWindow::recovery_return_status(AppMessage Message)
{
    QByteArray tmp;
    tmp.resize(sizeof(AppMessage));
    memset(tmp.data(),0,tmp.size());
    tmp.fromRawData(Message.message,sizeof(deviceStatus));
    memcpy(&recovery_status,Message.message,sizeof(deviceStatus));
    if(recovery_status.HasGetTime==1) bSysTimeFirstReady=true;

    bGethmistatus=true;
}
void MainWindow::appendStartUpLog()
{
   if(!bGetStatusFromRecovery)
       return;

   if(bAppentStartLog)
       return;

   bAppentStartLog=true;

   if(bHaveDownLoadDar)
       return;

#ifdef Q_OS_LINUX
    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+2,0,"",0));
    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+1,0,"",0),log);
#endif

}

void MainWindow::service_get_device_status()
{

#ifdef Q_OS_LINUX
        QDBusMessage message =QDBusMessage::createSignal("/appmessage", "com.appmessage.run", "appmessage");

        AppMessage Message;
        memset(&Message,0,sizeof(AppMessage));
        Message.type=APP_GET_STATUS;
        QByteArray str;
        str.resize((sizeof(AppMessage)));
        memcpy(str.data(),&Message,sizeof(AppMessage));
        message<<str;
        QDBusConnection::sessionBus().send(message);
#endif
}
void MainWindow::service_set_time_status(QDateTime time)
{

#ifdef Q_OS_LINUX
        QDBusMessage message =QDBusMessage::createSignal("/appmessage", "com.appmessage.run", "appmessage");

        AppMessage Message;
        memset(&Message,0,sizeof(AppMessage));
        Message.type=APP_HAS_GET_TIME;
        QByteArray str;
        str.resize((sizeof(AppMessage)));
        memcpy(str.data(),&Message,sizeof(AppMessage));
        message<<str;
        QDBusConnection::sessionBus().send(message);

        quint64 timeNow=time.toMSecsSinceEpoch();
        TRXMessage messages;
        messages.type = 0;
        messages.id = ID_HMI_START;
        messages.data.resize(7);
        messages.data[0] = recovery_status.StartType;
        messages.data[1] = (BYTE)(timeNow&0xFF);
        messages.data[2] = (BYTE)(timeNow>>8&0xFF);
        messages.data[3] = (BYTE)(timeNow>>16&0xFF);
        messages.data[4] = (BYTE)(timeNow>>24&0xFF);
        messages.data[5] = (BYTE)(timeNow>>32&0xFF);
        messages.data[6] = (BYTE)(timeNow>>40&0xFF);
        emit sendHMIStartMessage(messages);
#endif
}

void MainWindow::service_get(QString st)
{
    qDebug() << "server get: "<< st;
}

void MainWindow::readHMIconfigWhenUseWindows()
{
   // qDebug()<<"readHMIconfigWhenUseWindows";

    if(bInScreenShow)
        return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_WINDOWSREADCONFIGFROMHMI;
    sendHMIconfigMessage(message);
}

void MainWindow::recivedReadconfigFromHMIinWindows(TRXMessage getmessage)
{
   // qDebug()<<"recivedReadconfigFromHMIinWindows";

    if(bInScreenShow)
        return;

    SynchronizingMessage->show();

    char RecivedLanguage[16];
    memset(RecivedLanguage,0,16);
    memcpy(RecivedLanguage,getmessage.data.data()+13,16);

    if(QString(RecivedLanguage)=="en-gb")
    {

        memcpy(qByteArrayCurrentLanguage.data(), "nouse" ,5);
    }
    else
    {
        memcpy(qByteArrayCurrentLanguage.data(), getmessage.data.data()+13 ,5);
    }

    refreshLanguageFile();
    refreshMPULanguageFile();


    char RecivedCurrentMimicName[16];
    memset(RecivedCurrentMimicName,0,16);

    QByteArray temp;
    temp.resize(16);
    strCurrentMimicName="";
    memcpy(temp.data(),getmessage.data.data()+29,15);
    strCurrentMimicName=QString(temp);


    iBackLightLeave=(int)getmessage.data[45];

    iColorStyle=(int)getmessage.data[46]+1;
    LED_test_key= (int)getmessage.data[47];

    switch ((int)getmessage.data[48]) {

    case 0:
        iTimeBackLightOff=-1;
        break;
    case 1:
        iTimeBackLightOff=60000;
        break;
    case 2:
        iTimeBackLightOff=300000;
        break;
    case 3:
        iTimeBackLightOff=600000;
        break;
    case 4:
        iTimeBackLightOff=1200000;
        break;
    case 5:
        iTimeBackLightOff=1800000;
        break;
    case 6:
        iTimeBackLightOff=3600000;
        break;
    case 7:
        iTimeBackLightOff=7200000;
        break;
    case 8:
        iTimeBackLightOff=36000000;
        break;
    default:
        break;
    }

    switch (getmessage.data[49]) {
    case 0:
        iTimeShowMimic=-1;
        break;
    case 1:
        iTimeShowMimic=60000;
        break;
    case 2:
        iTimeShowMimic=300000;
        break;
    case 3:
        iTimeShowMimic=600000;
        break;
    case 4:
        iTimeShowMimic=1200000;
        break;
    default:
        break;
    }


    itransmit_file_to_usb_key  = (int)getmessage.data[50];
    mimic_quick_key=(MiminQuickKey)((int)(getmessage.data[51]));
    bVisableActiveGroup=(bool)((int)getmessage.data[52]);
    bVisableTemputerl =(bool)((int)getmessage.data[53]);
    bVisableLocalRemoteLed=(bool)((int)getmessage.data[54]);
    bVisableLocalRemoteSwitch=(bool)((int)getmessage.data[55]);
    iShowUpdatePageOnMain=(int)getmessage.data[56];

    bVisableMimicOpConfirmCheckBox=(bool)((int)getmessage.data[58]);



//save lcd setting
    QString filePath =  QDir::currentPath() + "/" +CONFIG_RELATIVE_PATH + "lcd.ini";
    QSettings   *lcdini = new QSettings(filePath,QSettings::IniFormat);
    lcdini->beginGroup("Lcd");
    lcdini->setValue("BackLightLeave",iBackLightLeave);
    lcdini->setValue("TimeBackLightOff",iTimeBackLightOff);
    lcdini->setValue("TimeShowMimic",iTimeShowMimic);
    lcdini->setValue("ColoStyle",iColorStyle);
    //lcdini->setValue("TransMitFileToUSBkey",itransmit_file_to_usb_key);
    lcdini->setValue("LEDTest",LED_test_key);
    lcdini->setValue("ShowUpdatePageOnMain",iShowUpdatePageOnMain);

    lcdini->setValue("LinkType",iLinkType);
    lcdini->setValue("RemoteIPA",iRemoteIPA);
    lcdini->setValue("RemoteIPB",iRemoteIPB);
    lcdini->setValue("RemoteIPC",iRemoteIPC);
    lcdini->setValue("RemoteIPD",iRemoteIPD);
    lcdini->setValue("RemotePort",iRemotePort);
    lcdini->setValue("LocalIPA",iLocalIPA);
    lcdini->setValue("LocalIPB",iLocalIPB);
    lcdini->setValue("LocalIPC",iLocalIPC);
    lcdini->setValue("LocalIPD",iLocalIPD);

    lcdini->endGroup();
    delete lcdini;

    ShowEnableButton();

//save  language
    filePath =  QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
    QFile fileCfg(filePath);
    if(true == fileCfg.open(QIODevice::ReadWrite))
    {
        fileCfg.seek(0);
        fileCfg.write(qByteArrayCurrentLanguage.data(), 5);
        fileCfg.close();
    }

    QDir dir("/usr/mmcblk1p6/");
    if(dir.exists())
    {
        filePath =  "/usr/mmcblk1p6/"+QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
        QFile fileCfg2(filePath);
        if(true == fileCfg2.open(QIODevice::ReadWrite))
        {
            fileCfg2.seek(0);
            fileCfg2.write(qByteArrayCurrentLanguage.data(), 5);
            fileCfg2.close();
        }
    }
    else
    {
        filePath =  "/usr/mmcblk1p7/"+QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
        QFile fileCfg2(filePath);
        if(true == fileCfg2.open(QIODevice::ReadWrite))
        {
            fileCfg2.seek(0);
            fileCfg2.write(qByteArrayCurrentLanguage.data(), 5);
            fileCfg2.close();
        }
    }
//save mimic
    filePath =  QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
    QSettings   *keyMimicini = new QSettings(filePath,QSettings::IniFormat);
    keyMimicini->beginGroup("KeyMimic");
    keyMimicini->setValue("Key",(int)(mimic_quick_key));
    keyMimicini->setValue("showActiveGroup",bVisableActiveGroup);
    keyMimicini->setValue("showTemperature",bVisableTemputerl);
    keyMimicini->setValue("showLocalRemoteLed",bVisableLocalRemoteLed);
    keyMimicini->setValue("showLocalRemoteSwitch",bVisableLocalRemoteSwitch);
    keyMimicini->setValue("showMimicOpConfirm",bVisableMimicOpConfirmCheckBox);
    keyMimicini->endGroup();
   // KeyviaDebug() << "save ing mimic";
    delete keyMimicini;

    QDir dir2("/usr/mmcblk1p6/");
    if(dir2.exists())
    {
        filePath =  "/usr/mmcblk1p6/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
        QSettings   *keyMimicini2 = new QSettings(filePath,QSettings::IniFormat);
        keyMimicini2->beginGroup("KeyMimic");
        keyMimicini2->setValue("Key",(int)(mimic_quick_key));
        keyMimicini2->setValue("showActiveGroup",bVisableActiveGroup);
        keyMimicini2->setValue("showTemperature",bVisableTemputerl);
        keyMimicini2->setValue("showLocalRemoteLed",bVisableLocalRemoteLed);
        keyMimicini2->setValue("showLocalRemoteSwitch",bVisableLocalRemoteSwitch);
        keyMimicini2->setValue("showMimicOpConfirm",bVisableMimicOpConfirmCheckBox);
        keyMimicini2->endGroup();
        KeyviaDebug() << "save ing mimic";
        delete keyMimicini2;
    }
    else
    {
        filePath =  "/usr/mmcblk1p7/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
        QSettings   *keyMimicini2 = new QSettings(filePath,QSettings::IniFormat);
        keyMimicini2->beginGroup("KeyMimic");
        keyMimicini2->setValue("Key",(int)(mimic_quick_key));
        keyMimicini2->setValue("showActiveGroup",bVisableActiveGroup);
        keyMimicini2->setValue("showTemperature",bVisableTemputerl);
        keyMimicini2->setValue("showLocalRemoteLed",bVisableLocalRemoteLed);
        keyMimicini2->setValue("showLocalRemoteSwitch",bVisableLocalRemoteSwitch);
        keyMimicini2->setValue("showMimicOpConfirm",bVisableMimicOpConfirmCheckBox);
        keyMimicini2->endGroup();
        //KeyviaDebug() << "save ing mimic";
        delete keyMimicini2;
    }


    SynchronizingMessage->hide();



}

void MainWindow::recivedsetHMIconfigFromMPU(TRXMessage getmessage)
{


// get message from MPU to set hmi

//qDebug() << "recivedHMIconfigFromMPU 1";

    char RecivedLanguage[16];
    memset(RecivedLanguage,0,16);
    memcpy(RecivedLanguage,getmessage.data.data()+13,16);


    iBackLightLeave=(int)getmessage.data[45];

    bool ColorStyleChanged=false;

    if(iColorStyle!=((int)getmessage.data[46]+1))
        ColorStyleChanged=true;

    iColorStyle=(int)getmessage.data[46]+1;
    LED_test_key= (int)getmessage.data[47];

    switch ((int)getmessage.data[48]) {

    case 0:
        iTimeBackLightOff=-1;
        break;
    case 1:
        iTimeBackLightOff=60000;
        break;
    case 2:
        iTimeBackLightOff=300000;
        break;
    case 3:
        iTimeBackLightOff=600000;
        break;
    case 4:
        iTimeBackLightOff=1200000;
        break;
    case 5:
        iTimeBackLightOff=1800000;
        break;
    case 6:
        iTimeBackLightOff=3600000;
        break;
    case 7:
        iTimeBackLightOff=7200000;
        break;
    case 8:
        iTimeBackLightOff=36000000;
        break;
    default:
        break;
    }

    switch (getmessage.data[49]) {
    case 0:
        iTimeShowMimic=-1;
        break;
    case 1:
        iTimeShowMimic=60000;
        break;
    case 2:
        iTimeShowMimic=300000;
        break;
    case 3:
        iTimeShowMimic=600000;
        break;
    case 4:
        iTimeShowMimic=1200000;
        break;
    default:
        break;
    }


    itransmit_file_to_usb_key  = (int)getmessage.data[50];
    mimic_quick_key=(MiminQuickKey)((int)(getmessage.data[51]));
    bVisableActiveGroup=(bool)((int)getmessage.data[52]);
    bVisableTemputerl =(bool)((int)getmessage.data[53]);
    bVisableLocalRemoteLed=(bool)((int)getmessage.data[54]);
    bVisableLocalRemoteSwitch=(bool)((int)getmessage.data[55]);
    iShowUpdatePageOnMain=(int)getmessage.data[56];

    bVisableMimicOpConfirmCheckBox=(bool)((int)getmessage.data[58]);


//save lcd setting
    QString filePath =  QDir::currentPath() + "/" +CONFIG_RELATIVE_PATH + "lcd.ini";
    QSettings   *lcdini = new QSettings(filePath,QSettings::IniFormat);
    lcdini->beginGroup("Lcd");
    lcdini->setValue("BackLightLeave",iBackLightLeave);
    lcdini->setValue("TimeBackLightOff",iTimeBackLightOff);
    lcdini->setValue("TimeShowMimic",iTimeShowMimic);
    lcdini->setValue("ColoStyle",iColorStyle);
    //lcdini->setValue("TransMitFileToUSBkey",itransmit_file_to_usb_key);
    lcdini->setValue("LEDTest",LED_test_key);
    lcdini->setValue("ShowUpdatePageOnMain",iShowUpdatePageOnMain);

    lcdini->setValue("LinkType",iLinkType);
    lcdini->setValue("RemoteIPA",iRemoteIPA);
    lcdini->setValue("RemoteIPB",iRemoteIPB);
    lcdini->setValue("RemoteIPC",iRemoteIPC);
    lcdini->setValue("RemoteIPD",iRemoteIPD);
    lcdini->setValue("RemotePort",iRemotePort);
    lcdini->setValue("LocalIPA",iLocalIPA);
    lcdini->setValue("LocalIPB",iLocalIPB);
    lcdini->setValue("LocalIPC",iLocalIPC);
    lcdini->setValue("LocalIPD",iLocalIPD);

    lcdini->endGroup();
    delete lcdini;

    ShowEnableButton();


#ifdef Q_OS_LINUX
    system("sync");
#endif
//save  language
    filePath =  QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
    QFile fileCfg(filePath);
    if(true == fileCfg.open(QIODevice::ReadWrite))
    {
        fileCfg.seek(0);
        fileCfg.write(qByteArrayCurrentLanguage.data(), 5);
        fileCfg.close();
    }
//save mimic
    filePath =  QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
    QSettings   *keyMimicini = new QSettings(filePath,QSettings::IniFormat);
    keyMimicini->beginGroup("KeyMimic");
    keyMimicini->setValue("Key",(int)(mimic_quick_key));
    keyMimicini->setValue("showActiveGroup",bVisableActiveGroup);
    keyMimicini->setValue("showTemperature",bVisableTemputerl);
    keyMimicini->setValue("showLocalRemoteLed",bVisableLocalRemoteLed);
    keyMimicini->setValue("showLocalRemoteSwitch",bVisableLocalRemoteSwitch);
    keyMimicini->setValue("showMimicOpConfirm",bVisableMimicOpConfirmCheckBox);


    keyMimicini->endGroup();
    KeyviaDebug() << "save ing mimic";
    delete keyMimicini;

//set back light level
#ifdef Q_OS_LINUX
    QString strSH = QString("echo ") + QString::number(iBackLightLeave+3) + QString(" > /sys/devices/platform/backlight/backlight/backlight/brightness ");
    system(strSH.toLocal8Bit());
#endif


   // recivedreadHMIconfigFromMPU();


    syncConfigHMItoPC();



    if(ColorStyleChanged)
    {

        message->removeButton(message->button(QMessageBox::Close));
        message->removeButton(message->button(QMessageBox::Ok));
        message->setText("");
        message->show();
       for(int i=0;i<5;i++)
       {
        QTime delayTime = QTime::currentTime().addMSecs(1000);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 999);
        }

        QString messagestr=tr("Color Style Has Been Changed,HMI Will Be Restart in ")+QString::number(5-i)+"s";
        message->setText(messagestr);
       }

        QProcess::execute("killall -9 \"dcp3\"");
    }






}

void MainWindow::syncConfigHMItoPC()
{

    TRXMessage messagesend;
    messagesend.type = 0;
    messagesend.id = ID_HMICONFIGTOMPU;
    messagesend.data.resize(84);
    memset(messagesend.data.data(),0,84);

    if(qByteArrayCurrentLanguage!="nouse")
     memcpy(messagesend.data.data(),qByteArrayCurrentLanguage.data(), qByteArrayCurrentLanguage.size());
    else
     memcpy(messagesend.data.data(),"en-gb", 16);
    messagesend.data[32]=(BYTE)(iBackLightLeave);
    messagesend.data[33]=(BYTE)(iColorStyle-1);
    messagesend.data[34]=(BYTE)(LED_test_key);

    switch (iTimeBackLightOff) {
    case -1:
        messagesend.data[35]=0;
        break;
    case 60000:
        messagesend.data[35]=1;
        break;
    case 300000:
        messagesend.data[35]=2;
        break;
    case 600000:
        messagesend.data[35]=3;
        break;
    case 1200000:
        messagesend.data[35]=4;
        break;
    case 1800000:
        messagesend.data[35]=5;
        break;
    case 3600000:
        messagesend.data[35]=6;
        break;
    case 7200000:
        messagesend.data[35]=7;
        break;
    case 36000000:
        messagesend.data[35]=8;
        break;
    default:
        break;
    }

    switch (iTimeShowMimic) {
    case -1:
        messagesend.data[36]=0;
        break;
    case 60000:
        messagesend.data[36]=1;
        break;
    case 300000:
        messagesend.data[36]=2;
        break;
    case 600000:
        messagesend.data[36]=3;
        break;
    case 1200000:
        messagesend.data[36]=4;
        break;
    default:
        break;
    }

    messagesend.data[37]=(BYTE)(itransmit_file_to_usb_key);
    messagesend.data[38]=((BYTE)(mimic_quick_key));
    messagesend.data[39]=(BYTE)(bVisableActiveGroup);
    messagesend.data[40]=(BYTE)(bVisableTemputerl);
    messagesend.data[41]=(BYTE)(bVisableLocalRemoteLed);
    messagesend.data[42]=(BYTE)(bVisableLocalRemoteSwitch);
    messagesend.data[43]=(BYTE)(iShowUpdatePageOnMain);
    messagesend.data[44]=(BYTE)(HMI_VERSION_NUMBER);
    messagesend.data[44]=(BYTE)(bVisableMimicOpConfirmCheckBox);


    emit sendHMIconfigMessage(messagesend);


}

void MainWindow::recivedResetTouchpadSlot()
{
    if(!bDebugMode)
        return;
}

void MainWindow::recivedreadHMIconfigFromMPU()
{
    (void)message;

//send hmi config to mpu

   // qDebug()<<"recivedreadHMIconfigFromMPU";

    TRXMessage messagesend;
    messagesend.type = 0;
    messagesend.id = ID_HMICONFIGFROMMPU;
    messagesend.data.resize(84);
    memset(messagesend.data.data(),0,84);

    if(qByteArrayCurrentLanguage!="nouse")
     memcpy(messagesend.data.data(),qByteArrayCurrentLanguage.data(), qByteArrayCurrentLanguage.size());
    else
     memcpy(messagesend.data.data(),"en-gb", 16);

    QByteArray aCurrentMimicName=strCurrentMimicName.toLatin1();

    memcpy(messagesend.data.data()+16,aCurrentMimicName.data(), 16);

    messagesend.data[32]=(BYTE)(iBackLightLeave);
    messagesend.data[33]=(BYTE)(iColorStyle-1);
    messagesend.data[34]=(BYTE)(LED_test_key);

    switch (iTimeBackLightOff) {
    case -1:
        messagesend.data[35]=0;
        break;
    case 60000:
        messagesend.data[35]=1;
        break;
    case 300000:
        messagesend.data[35]=2;
        break;
    case 600000:
        messagesend.data[35]=3;
        break;
    case 1200000:
        messagesend.data[35]=4;
        break;
    case 1800000:
        messagesend.data[35]=5;
        break;
    case 3600000:
        messagesend.data[35]=6;
        break;
    case 7200000:
        messagesend.data[35]=7;
        break;
    case 36000000:
        messagesend.data[35]=8;
        break;
    default:
        break;
    }

    switch (iTimeShowMimic) {
    case -1:
        messagesend.data[36]=0;
        break;
    case 60000:
        messagesend.data[36]=1;
        break;
    case 300000:
        messagesend.data[36]=2;
        break;
    case 600000:
        messagesend.data[36]=3;
        break;
    case 1200000:
        messagesend.data[36]=4;
        break;
    default:
        break;
    }

    messagesend.data[37]=(BYTE)(itransmit_file_to_usb_key);
    messagesend.data[38]=((BYTE)(mimic_quick_key));
    messagesend.data[39]=(BYTE)(bVisableActiveGroup);
    messagesend.data[40]=(BYTE)(bVisableTemputerl);
    messagesend.data[41]=(BYTE)(bVisableLocalRemoteLed);
    messagesend.data[42]=(BYTE)(bVisableLocalRemoteSwitch);
    messagesend.data[43]=(BYTE)(iShowUpdatePageOnMain);
    messagesend.data[44]=(BYTE)(HMI_VERSION_NUMBER);
    messagesend.data[44]=(BYTE)(bVisableMimicOpConfirmCheckBox);

    emit sendHMIconfigMessage(messagesend);

}

void MainWindow::showMainDelay()
{

    bMainShow = true;
    showmimicByKey=false;
    if(bHaveShowedMimic)
        emit   restartMimicTime();
    if(!bShowMimic)
    {
       emit refreshLcdLightOffTime();
    }

    disconnect(this,SLOT(receiveKeyEvent(input_event)));
#ifdef Q_OS_LINUX
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),(MainWindow*)pKeyviaMainWindow,SLOT(receiveKeyEvent(input_event)));
    disconnect(keys,SIGNAL(sentKeyEvent(input_event)),pNumWidget,SLOT(receiveKeyEvent(input_event)));
    connect(keys,SIGNAL(sentKeyEvent(input_event)),(MainWindow*)pKeyviaMainWindow,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif
    selectItemEvent(currentSelectBtn);

}

void MainWindow::showUrgentMessage(QString messagestr)
{
    urgentMessageFromReport->setText(messagestr);
    urgentMessageFromReport->show();
    if(urgentMessageList.isEmpty())
    {
        emit urgentMessageListisEmptySignal();
    }

}
void MainWindow::refreshUrgentMessageByQueuen()
{
  if(urgentMessageList.isEmpty())
  {
     return;
  }

  QString temp=urgentMessageList.at(0);
  urgentMessageList.removeAt(0);
  showUrgentMessage(temp);
}
void MainWindow::closeUrgentMessage()
{
    urgentMessageFromReport->hide();

}
void MainWindow::recivedUpdateHMIfromPC(TRXMessage message)
{
    char CurrentLanguage[32];
    memcpy(CurrentLanguage,message.data.data()+13,32);

    showUpdateFromPcDialog();



    QString str=QString(CurrentLanguage);

    QTime delayTime = QTime::currentTime().addMSecs(1000);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 999);
    }

    emit updatefromPCsignal(str);


    TRXMessage messagesend;
    messagesend.type = 0;
    messagesend.id = ID_UPDATEHMIFROMPC;
    messagesend.data.resize(32);

    memcpy(messagesend.data.data(),message.data.data()+13,32);
    emit sendHMIconfigMessage(messagesend);

}

void MainWindow::hideUpdateFlag()
{
    bshowUpdate=false;
}

void MainWindow::recivedFunKeyMessageSlot(TRXMessage message)
{
//    BYTE ByteA=message.data[13];
//    BYTE ByteB=message.data[14];
//    BYTE ByteC=message.data[15];
    BYTE ByteD=message.data[16];

//   qDebug()<<"recivedFunKeyMessageSlot"<<QString::number(ByteD,16);

    bool bRetrunMimic=(bool)((ByteD&0x1)&&0x1);
    bool bLedTest=(bool)((((ByteD)&0x2)>>1)&&0x1);
    bool bLCDOFF=(bool)((((ByteD)&0x4)>>2)&&0x1);


//    bRetrunMimic=false;
//    bLedTest=false;
//    bLCDOFF=true;

    if((!bShowMimic)&&bRetrunMimic)
    {
        showmimicByKey=true;
        emit signalshowMimicDialog();
    }

    if(bLedTest)
    {
        emit startLedsTestSignal();
    }

    if(bLCDOFF)
    {
        if(false == bBackLightOff)
        {
            bBackLightOff = true;
    #ifdef Q_OS_LINUX
            QString strSH = QString("echo 1 > /sys/class/graphics/fb0/blank");
            system(strSH.toLocal8Bit());
    #endif
        }

        bSKipRefreshLCDBackLightOffOnce=true;
        iSKipRefreshLCDBackLightOffTimer=2;
    }


}
void MainWindow::clearMarkSKipRefreshLCDBackLightOff()
{

    if(iSKipRefreshLCDBackLightOffTimer==0)
        return;

    if(iSKipRefreshLCDBackLightOffTimer==1)
    {
      bSKipRefreshLCDBackLightOffOnce=false;
      iSKipRefreshLCDBackLightOffTimer=0;
    }
    else
      iSKipRefreshLCDBackLightOffTimer--;
}

void MainWindow::sendLocalHMIconfigToWindows()
{
    TRXMessage messagesend;
    messagesend.type = 0;
    messagesend.id = ID_WINDOWSWRITECONFIGTOHMI;
    messagesend.data.resize(84);
    memset(messagesend.data.data(),0,84);

    if(qByteArrayCurrentLanguage!="nouse")
     memcpy(messagesend.data.data(),qByteArrayCurrentLanguage.data(), qByteArrayCurrentLanguage.size());
    else
     memcpy(messagesend.data.data(),"en-gb", 16);
    messagesend.data[32]=(BYTE)(iBackLightLeave);
    messagesend.data[33]=(BYTE)(iColorStyle-1);
    messagesend.data[34]=(BYTE)(LED_test_key);

    switch (iTimeBackLightOff) {
    case -1:
        messagesend.data[35]=0;
        break;
    case 60000:
        messagesend.data[35]=1;
        break;
    case 300000:
        messagesend.data[35]=2;
        break;
    case 600000:
        messagesend.data[35]=3;
        break;
    case 1200000:
        messagesend.data[35]=4;
        break;
    case 1800000:
        messagesend.data[35]=5;
        break;
    case 3600000:
        messagesend.data[35]=6;
        break;
    case 7200000:
        messagesend.data[35]=7;
        break;
    case 36000000:
        messagesend.data[35]=8;
        break;
    default:
        break;
    }

    switch (iTimeShowMimic) {
    case -1:
        messagesend.data[36]=0;
        break;
    case 60000:
        messagesend.data[36]=1;
        break;
    case 300000:
        messagesend.data[36]=2;
        break;
    case 600000:
        messagesend.data[36]=3;
        break;
    case 1200000:
        messagesend.data[36]=4;
        break;
    default:
        break;
    }

    messagesend.data[37]=(BYTE)(itransmit_file_to_usb_key);
    messagesend.data[38]=((BYTE)(mimic_quick_key));
    messagesend.data[39]=(BYTE)(bVisableActiveGroup);
    messagesend.data[40]=(BYTE)(bVisableTemputerl);
    messagesend.data[41]=(BYTE)(bVisableLocalRemoteLed);
    messagesend.data[42]=(BYTE)(bVisableLocalRemoteSwitch);
    messagesend.data[43]=(BYTE)(iShowUpdatePageOnMain);
    messagesend.data[44]=(BYTE)(HMI_VERSION_NUMBER);
    messagesend.data[45]=(BYTE)(bVisableMimicOpConfirmCheckBox);


    emit sendHMIconfigMessage(messagesend);

}

void MainWindow::receiveHeatBeat()
{


  //  qDebug()<<"receiveHeatBeat"<<isConnectedToService;

//    if(!isConnectedToService)
//        return;


    countOfReceiveHeatBeat=0;



}
void MainWindow::ReconnectToMPU()
{

    qDebug()<<"ReconnectToMPU 2";

    if(!bFinishLoadMain)
        return;

    qDebug()<<"ReconnectToMPU";

        disestablishCommunication();

        QTime dieTime = QTime::currentTime().addMSecs(1000);
        while( QTime::currentTime() < dieTime )
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents,999);
        }

        establishCommunication();
        countOfReceiveHeatBeat=0;

}
void MainWindow::timeOutReconnectToMPU()
{

    if(countOfReceiveHeatBeat>=10)
    {
        disestablishCommunication();

        qDebug()<<"timeOutReconnectToMPU";

        QTime dieTime = QTime::currentTime().addMSecs(1000);
        while( QTime::currentTime() < dieTime )
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents,999);
        }

        establishCommunication();
        countOfReceiveHeatBeat=0;
    }
    else
    {
        if(isConnectedToService)
           countOfReceiveHeatBeat++;
    }
}
void MainWindow::checkEMMCHealth()
{

    QProcess ps;
    ps.start("cd /usr/local");
    ps.waitForFinished();

    QProcess ps2;
    ps2.start("./mmc /dev/mmcblk1");

    if(ps2.waitForFinished())
    {
        QByteArray result = ps2.readAll();

        qDebug()<<result.length()<<result.mid(266*2,2)<<result.mid(268*2,4);
    }
}

void MainWindow::addTXMessageToList(TRXMessage message)
{
    if(!bFinishLoadMain)
        return;

    if(bBoostMessageWhenTestUart)
        return;

    if(isConnectedToService)
    {
      message.data.append(Message_Check_CRC_16(message));
      pSendObject->sendMessageToService(message);
    }

}


QByteArray MainWindow::Message_Check_CRC_16(TRXMessage message)
{
   BYTE   bIndex;
   BYTE   bCrcLo;
   BYTE   bCrcHi;

   bCrcLo = 0xFF;
   bCrcHi = 0xFF;

   bIndex = bCrcLo ^ message.type;
   bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
   bCrcHi = abCrc16Lo[ bIndex ];

   bIndex = bCrcLo ^ message.id;
   bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
   bCrcHi = abCrc16Lo[ bIndex ];

   bIndex = bCrcLo ^ message.reserve1;
   bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
   bCrcHi = abCrc16Lo[ bIndex ];

   bIndex = bCrcLo ^ message.reserve2;
   bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
   bCrcHi = abCrc16Lo[ bIndex ];

   /*
   ** Init crc to 0xFFFF
   */



   /*
   ** Do the crc calculation
   */


   WORD iLength=message.data.length();
   BYTE *pbBufferStart=(BYTE *)message.data.data();

   while( iLength > 0 )
   {
      bIndex = bCrcLo ^ *pbBufferStart++;
      bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
      bCrcHi = abCrc16Lo[ bIndex ];
      iLength--;
   }


   QByteArray tmp;
   tmp.resize(2);
   tmp[0]=bCrcHi;
   tmp[1]=bCrcLo;

   //qDebug()<<"MainWindow"<<message.data.length()<<tmp.toHex();

   return tmp;

}


WORD MainWindow::DAE_CheckCRC16(BYTE * pbBufferStart, DWORD iLength ,bool bReverse )
{
   BYTE   bIndex;
   BYTE   bCrcLo;
   BYTE   bCrcHi;


   /*
   ** Init crc to 0xFFFF
   */

   bCrcLo = 0xFF;
   bCrcHi = 0xFF;

   /*
   ** Do the crc calculation
   */

   while( iLength > 0 )
   {
      bIndex = bCrcLo ^ *pbBufferStart++;
      bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
      bCrcHi = abCrc16Lo[ bIndex ];
      iLength--;
   }

   if(bReverse)
     return( bCrcLo << 8 | bCrcHi );
   else
     return( bCrcHi << 8 | bCrcLo );

}

void  MainWindow::ShowMakeBackUpFilemessage(bool show)
{
    if(show)
       MakeBackUpFilemessage->setVisible(show);
    else
       timeOutCountHideMakeBackUpFilemessage=1;

}
void MainWindow::setMakeBackUpFilemessageText(QString text)
{
    MakeBackUpFilemessage->setText(text);
    timeOutCountHideMakeBackUpFilemessage=10;
}
void  MainWindow::timeOutHideBackUpFilemessage()
{
    if(timeOutCountHideMakeBackUpFilemessage==0)
        return;

    if(timeOutCountHideMakeBackUpFilemessage>1)
       timeOutCountHideMakeBackUpFilemessage--;

    if(timeOutCountHideMakeBackUpFilemessage==1)
    {
       MakeBackUpFilemessage->setVisible(false);
       emit rePaintMimicSignal();
       this->repaint();
       timeOutCountHideMakeBackUpFilemessage=0;
    }
}

void  MainWindow::receivedMessageLinkToPC()
{
#ifdef Q_OS_LINUX
    timeOutCountLinkStatusToPC=10;
#endif
}

void  MainWindow::timeOutShowLinkStatusToPC()
{
    if(timeOutCountLinkStatusToPC==0)
        return;


    if(timeOutCountLinkStatusToPC>1)
    {
        if((timeOutTmpCountLinkStatusToPC%2)==0)
        {
            ui->TitleNameLabel->setHidden(false);
        }
        else
        {
            ui->TitleNameLabel->setHidden(true);
        }

        timeOutTmpCountLinkStatusToPC++;

        if(timeOutTmpCountLinkStatusToPC>10000)
            timeOutTmpCountLinkStatusToPC=1;

       timeOutCountLinkStatusToPC--;
    }

    if(timeOutCountLinkStatusToPC==1)
    {

       timeOutCountLinkStatusToPC=0;
       ui->TitleNameLabel->setVisible(false);
    }
}


void  MainWindow::appendMessageBoxSlot(QObject *infoNote)
{
    return;

    noteboxList.append(infoNote);

    connect(infoNote,SIGNAL(destroyed(QObject*)),this,SLOT(closeMessageBoxSlot(QObject*)));

   // qDebug()<<"append"<<infoNote;

}

void  MainWindow::closeMessageBoxSlot(QObject *infoNote)
{
    for(int i=0;i<noteboxList.length();i++)
    {
        if(noteboxList.at(i)==infoNote)
        {
            //qDebug()<<"delete"<<infoNote;
            noteboxList.removeAt(i);
            return;
        }
    }

}

void  MainWindow::sendRelaySignalFromMainWindow()
{

    int number;
    int value;
    bool color;
    QByteArray strTmp;
    QString str;


    while(relaySingalList.length()!=0)
    {
        switch (relaySingalList[0].type) {
        case SIGNAL_FILE:
            TFileTransmitMessage fileParam;
            memcpy(&fileParam,relaySingalList[0].value,sizeof(TFileTransmitMessage));
            emit setTransmitThreadStatus(true);
            emit startTransmitFileToUSB(fileParam);
            break;
        case SIGNAL_CLONEPROGRESSBARVALUEU:
             number=relaySingalList[0].value.at(0);
             value=relaySingalList[0].value.at(1);
             color=relaySingalList[0].value.at(3);
            emit relayCloneProgressBarValue(number,value,color);
            break;
        case SIGNAL_CLONEPRONOTESTR:
            strTmp=relaySingalList[0].value;
            str=QString::fromUtf8(strTmp);
            emit relayCloneNoteString(str);
            break;
        default:
            break;
        }

        relaySingalList.removeFirst();
    }
}

void  MainWindow::relaySignalBetweenDifferentThreads(RelaySignals signal)
{

//    qDebug()<<"relaySignalBetweenDifferentThreads"<<signal.type;

    relaySingalList.append(signal);

    emit relayQPushButton->click();
}

