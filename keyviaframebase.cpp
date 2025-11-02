#include "keyviaframebase.h"
#include "ui_keyviaframebase.h"

KeyviaFrameBase::KeyviaFrameBase(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::KeyviaFrameBase)
{
    bMainShow = false;
    bFinishLoadWidget=false;
    disableReleaseReturenKey=false;
    ui->setupUi(this);
    this->setAttribute(Qt::WA_DeleteOnClose, true);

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

    //设定标头
    this->ui->TitleWidget->setAutoFillBackground(true);
    this->ui->TitleNameLabel->setText("");
    //设定背景色
    QPalette pal_title(this->palette());
#ifdef Q_OS_LINUX
    if (iColorStyle==1)
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_R,TITLE_BACK_COLOR_G,TITLE_BACK_COLOR_B));
    else
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_R_2,TITLE_BACK_COLOR_G_2,TITLE_BACK_COLOR_B_2));
#else
    if (iColorStyle==1)
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_B,TITLE_BACK_COLOR_G,TITLE_BACK_COLOR_R));
    else
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_B_2,TITLE_BACK_COLOR_G_2,TITLE_BACK_COLOR_R_2));

#endif

    this->ui->TitleWidget->setPalette(pal_title);

    //设置字号
    QFont ft;
    ft.setPointSize(TITLE_NAME_FT_SIZE);
    //设置字体颜色
    QPalette pa;

#ifdef Q_OS_LINUX
    if (iColorStyle==1)
     pa.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R,TITLE_NAME_COLOR_G,TITLE_NAME_COLOR_B)/*Qt::white*/);
    else
     pa.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2)/*Qt::white*/);
#else
    if (iColorStyle==1)
     pa.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_B,TITLE_NAME_COLOR_G,TITLE_NAME_COLOR_R)/*Qt::white*/);
    else
     pa.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_B_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_R_2)/*Qt::white*/);

#endif

    this->ui->TitleNameLabel->setFont(ft);
    this->ui->TitleNameLabel->setPalette(pa);

    //设置字号
    //QFont ft;
    ft.setPointSize(TITLE_TIME_FT_SIZE);
    //设置字体颜色
    pa.setColor(QPalette::WindowText,QColor(TITLE_TIME_COLOR_R,TITLE_TIME_COLOR_G,TITLE_TIME_COLOR_B)/*Qt::white*/);

//    this->ui->TitleTimeLabel->setFixedWidth(170);
    this->ui->TitleTimeLabel->setFont(ft);
    this->ui->TitleTimeLabel->setPalette(pa);
    this->ui->TitleTimeLabel->setText("");

    this->ui->ClosePbtn->setCheckable(false);
    this->ui->HomePbtn->setVisible(false);

    if(true == ((MainWindow *)(pKeyviaMainWindow))->bImageHome)
    {
        this->ui->HomePbtn->setIcon(((MainWindow *)(pKeyviaMainWindow))->PixmapHome);
        
    }


    this->ui->HomePbtn->setIconSize(QSize(30,30));
    this->ui->HomePbtn->setAutoFillBackground(false);
    this->ui->HomePbtn->setFlat(true);//就是这句能够实现按钮透明，用png图片时很有用
    this->ui->HomePbtn->setStyleSheet("background-color: rgb(128, 128, 255);border:none");
#ifdef KF_BGR_COLOR
    this->ui->HomePbtn->setStyleSheet("background-color: rgb(255, 128, 128);");
#else
    this->ui->HomePbtn->setStyleSheet("background-color: rgb(128, 128, 255);");
#endif

    if(true == ((MainWindow *)(pKeyviaMainWindow))->bImageClose)
    {
        this->ui->ClosePbtn->setIcon(((MainWindow *)(pKeyviaMainWindow))->PixmapClose);
    }
    this->ui->ClosePbtn->setIconSize(QSize(30,30));
    this->ui->ClosePbtn->setAutoFillBackground(false);
    this->ui->ClosePbtn->setFlat(true);//就是这句能够实现按钮透明，用png图片时很有用
    this->ui->ClosePbtn->setStyleSheet("background-color: rgb(128, 128, 255);border:none");
#ifdef KF_BGR_COLOR
    this->ui->ClosePbtn->setStyleSheet("background-color: rgb(255, 128, 128);");
#else
    this->ui->ClosePbtn->setStyleSheet("background-color: rgb(128, 128, 255);");
#endif


    connect( ((MainWindow *)(pKeyviaMainWindow))->pKeyviaHmiTime,SIGNAL(currentTimeString(QString)),
             this,SLOT(setTitleTime(QString)));
#ifdef Q_OS_LINUX
    connect(((MainWindow *)(pKeyviaMainWindow))->keys,SIGNAL(sentKeyEvent(input_event)),this,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif
    connect(this,SIGNAL(refreshLcdLightOffTime()),((MainWindow *)(pKeyviaMainWindow))->pKeyviaHmiTime,SLOT(refreshLcdLightOffTime()),Qt::DirectConnection);

    connect(this->ui->ClosePbtn,SIGNAL(pressed()),this,SLOT(closeMyNoSoftKeysWindow()));
    connect(this->ui->HomePbtn,SIGNAL(pressed()),this,SLOT(closeMyNoSoftKeysWindow()));

    //emit refreshLcdLightOffTime();
    bFrameBackEnableForNoChild = true;
    bFrameBackEnable = true;
    bSkipKeyboardPress=false;

    connect((MainWindow *)pKeyviaMainWindow,SIGNAL(hidenMainsignal()),this,SLOT(closewidget()));

    QTimer::singleShot(15000,this,SLOT(setFinshLoadWidgetFroce()));//防止出现页面无法跳出的问题

}
void  KeyviaFrameBase::setFinshLoadWidgetFroce()
{
    if(!disableReleaseReturenKey)
        bFinishLoadWidget=true;
}

void  KeyviaFrameBase::hideKeyviaFrameBase()
{
    this->ui->ClosePbtn->hide();
    this->ui->TitleNameLabel->hide();
}
void  KeyviaFrameBase::showKeyviaFrameBase()
{
    this->ui->ClosePbtn->show();
    this->ui->TitleNameLabel->show();
}

void  KeyviaFrameBase::enableReturnKey()
{

    bFrameBackEnableForNoChild = true;
    connect(this->ui->ClosePbtn,SIGNAL(pressed()),this,SLOT(closeMyNoSoftKeysWindow()));
    this->ui->ClosePbtn->setCheckable(true);
    connect(this->ui->HomePbtn,SIGNAL(pressed()),this,SLOT(closeMyNoSoftKeysWindow()));
    if(this->ui->HomePbtn->isVisible())
        this->ui->HomePbtn->setCheckable(true);
    emit enableReturnKeyDone();
}
void  KeyviaFrameBase::disableReturnKey()
{
    bFrameBackEnableForNoChild = false;
    disconnect(this->ui->ClosePbtn,SIGNAL(pressed()),this,SLOT(closeMyNoSoftKeysWindow()));
    this->ui->ClosePbtn->setCheckable(false);
    disconnect(this->ui->HomePbtn,SIGNAL(pressed()),this,SLOT(closeMyNoSoftKeysWindow()));
    if(this->ui->HomePbtn->isVisible())
        this->ui->HomePbtn->setCheckable(false);
    emit disableReturnKeyDone();
}
KeyviaFrameBase::~KeyviaFrameBase()
{
    if("report"==this->objectName())
    {
        return;
    }

    bMainShow = true;
    emit closeKeyviaFrameBaseSignal();
    delete ui;

}
void  KeyviaFrameBase::setTitleTime(QString time)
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
void  KeyviaFrameBase::initMeasurement()
{

    this->ui->TitleNameLabel->setText(tr("Measurement"));
    KeyviaMeasurement2Widget *target = new KeyviaMeasurement2Widget(this);
    target->setGeometry(1,40,476,598);
    target->setupWidget();
    QTimer::singleShot(100,target,SLOT(setupDataWidget()));

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

   // qDebug()<<"Measurement";

}
void  KeyviaFrameBase::initDI()
{
    this->ui->TitleNameLabel->setText(tr("DI&DO"));
    KeyviaDI2Widget *target = new KeyviaDI2Widget(this);
    target->setGeometry(1,40,476,598);
    target->setupWidget();
    QTimer::singleShot(100,target,SLOT(setupDataWidget()));

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

   // qDebug()<<"initDI";
}
void  KeyviaFrameBase::initSettings()
{
    this->ui->TitleNameLabel->setText(tr("Settings"));
    KeyviaSettings3Widget *target = new KeyviaSettings3Widget(this);

    target->setGeometry(1,40,476,598);
    //公共定值
    connect(target,SIGNAL(sendComSETMessage(TRXMessage)),
            ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_publicSETMessage(TRXMessage)),
            target,SLOT(receiveComSETMessage(TRXMessage)));

    //保护定值
    connect(target,SIGNAL(sendSETMessage(TRXMessage)),
            ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
    //定值信息
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_SETMessage(TRXMessage)),
            target,SLOT(receiveSETMessage(TRXMessage)));
    //定值区消息
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_SETAreaMessage(TRXMessage)),
            target, SLOT(receiveSETMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_SETCopyMessage(TRXMessage)),
            target, SLOT(receiveSETMessage(TRXMessage)));


    target->setupWidget();
    QTimer::singleShot(100,target,SLOT(setupDateWidget()));

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

     //qDebug()<<"initSettings";


}
void  KeyviaFrameBase::initReport()
{
    this->ui->TitleNameLabel->setText(tr("Report&Events"));
    this->setObjectName("report");
    KeyviaReports2Widget *target = new KeyviaReports2Widget(this);
    target->setGeometry(1,40,476,598);
    connect(target,SIGNAL(sendReportMessage(TRXMessage)),
           ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_tripReportMessage(TRXMessage)),
           target,SLOT(receiveReportMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_alarmReportMessage(TRXMessage)),
           target,SLOT(receiveReportMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_operatorEventMessage(TRXMessage)),
           target,SLOT(receiveReportMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_protectEventMessage(TRXMessage)),
           target,SLOT(receiveReportMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_SOEMessage(TRXMessage)),
           target,SLOT(receiveReportMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_DSOEMessage(TRXMessage)),
           target,SLOT(receiveReportMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_tripCountMessage(TRXMessage)),
           target,SLOT(receiveReportMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_historyDataMessage(TRXMessage)),
           target,SLOT(receiveReportMessage(TRXMessage)));
    connect(target, SIGNAL(setTransmitThreadStatus(bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setTransmitStatus(bool)));
    connect(target, SIGNAL(setTransmitThreadStatus(bool,bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setTransmitStatus(bool,bool)));
    connect(target, SIGNAL(startUploadFile(TFileTransmitMessage)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(startTransimitFile(TFileTransmitMessage)));
    connect(((MainWindow*)(this->parent()))->pTransimitObject, SIGNAL(FinishUploadTransimitFile(bool)),
            target, SLOT(finishUploadFile(bool)));
    connect(((MainWindow*)(this->parent())), SIGNAL(showreport()),this, SLOT(showreportnow()));
    this->ui->ClosePbtn->installEventFilter(this);
}

bool  KeyviaFrameBase::eventFilter(QObject *obj, QEvent *event)
{

  (void)obj;
    if(event->type() == QEvent::MouseButtonPress)
    {
        emit closereport();
        this->hide();
        this->ui->ClosePbtn->hide();
        return true;
    }

    return false;

}

void  KeyviaFrameBase::showreportnow()
{
    this->ui->ClosePbtn->show();
}


void  KeyviaFrameBase::initAI()
{
    this->ui->TitleNameLabel->setText(tr("Analog Input"));
    KeyviaAnalogInput2Widget *target = new KeyviaAnalogInput2Widget(this);
    target->setGeometry(1,40,476,598);
    connect(target,SIGNAL(sendInMessage(TRXMessage)),
           ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_inChannelManualMessage(TRXMessage)),
           target,SLOT(receiveInMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_inChannelRangeMessage(TRXMessage)),
           target,SLOT(receiveInMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_inChannelSourceMessage(TRXMessage)),
           target,SLOT(receiveInMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_ChannelChoseMessage(TRXMessage)),
           target,SLOT(receiveInMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_configWordMessage(TRXMessage)),
           target,SLOT(receiveInMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_channelAutoMessage(TRXMessage)),
           target,SLOT(receiveInMessage(TRXMessage)));
    //定值信息
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_SETMessage(TRXMessage)),
            target,SLOT(receiveInMessage(TRXMessage)));
    //定值区消息
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_SETAreaMessage(TRXMessage)),
            target, SLOT(receiveInMessage(TRXMessage)));

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

   // qDebug()<<"initAI";


}
void  KeyviaFrameBase::initAO()
{
    this->ui->TitleNameLabel->setText(tr("Analog Output"));
    KeyviaAnalogOutput2Widget *target = new KeyviaAnalogOutput2Widget(this);
    target->setGeometry(1,40,476,598);
    connect(target,SIGNAL(sendOutMessage(TRXMessage)),
           ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_outchannelParamMessage(TRXMessage)),
           target,SLOT(receiveOutMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_channelAutoMessage(TRXMessage)),
           target,SLOT(receiveOutMessage(TRXMessage)));
    target->setupAOWidget();
    target->setupAODataWidget();

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

  //  qDebug()<<"initAO";
}
void  KeyviaFrameBase::initConfiguration()
{
    ((MainWindow*)(pKeyviaMainWindow))->pKeyviaHmiTime->GetLocalRemoteControlMode();

    this->ui->TitleNameLabel->setText(tr("Configuration"));
    KeyviaConfigurationWidget *target = new KeyviaConfigurationWidget(this);
    target->setGeometry(1,40,476,598);

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

  //  qDebug()<<"initConfiguration";

}
void  KeyviaFrameBase::initCommunication()
{
    this->ui->TitleNameLabel->setText(tr("Communication"));
    KeyviaCommunicationWidget *target = new KeyviaCommunicationWidget(this);
    target->setGeometry(1,40,476,598);

    connect(target,SIGNAL(sendCommunicationMessage(TRXMessage)),
           ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_SystemCfgMessage(TRXMessage)),
           target,SLOT(receiveCommunicationMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_moduleStatusMessage(TRXMessage)),
           target,SLOT(receiveCommunicationMessage(TRXMessage)));

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

  //  qDebug()<<"initCommunication";
}
void  KeyviaFrameBase::initTests()
{
    this->ui->TitleNameLabel->setText(tr("Test"));
    KeyviaTestWidget *target = new KeyviaTestWidget(this);
    target->setGeometry(1,40,476,598);
    connect(target,SIGNAL(sendMenusTestMessage(TRXMessage)),
           ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_testTCMessage(TRXMessage)),
           target,SLOT(receiveMenusTestMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_testReportMessage(TRXMessage)),
           target,SLOT(receiveMenusTestMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_AIMessage(TRXMessage)),
           target,SLOT(receiveMenusTestMessage(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_inChannelRangeMessage(TRXMessage)),
           target,SLOT(receiveMenusTestMessage(TRXMessage)));

    connect(this,SIGNAL(sendSignalToTestPlotDotSignal()),target,SLOT(PlotDotSlot()));

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

   // qDebug()<<"initTests";

}
void  KeyviaFrameBase::initPassword()
{
    this->ui->TitleNameLabel->setText(tr("Password"));
    KeyviaPasswordWidget *target = new KeyviaPasswordWidget(this);
    target->setGeometry(1,40,476,598);
    target->setObjectName(QString("password1"));
    target->setupWidget();

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

   // qDebug()<<"initPassword";
}
void  KeyviaFrameBase::refreshLanguageText()
{
    this->ui->TitleNameLabel->setText(tr("Language"));
}


void  KeyviaFrameBase::initLanguage()
{
    this->ui->TitleNameLabel->setText(tr("Language"));
    KeyviaLanguage2Widget *target = new KeyviaLanguage2Widget(this);

    target->setGeometry(1,40,476,598);
    target->setupWidget();
    connect(target,SIGNAL(signal_saveLanguage()),
            ((MainWindow*)(this->parent())),SLOT(refreshLanguageFile()));
    connect(target,SIGNAL(signal_saveLanguage()),
            ((MainWindow*)(this->parent())),SLOT(refreshMPULanguageFile()));
    QTimer::singleShot(100,target,SLOT(setupDataWidget()));

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

    // qDebug()<<"initLanguage";
}
void  KeyviaFrameBase::initTime()
{
    this->ui->TitleNameLabel->setText(tr("Date&Time"));
    KeyviaTime3Widget *target = new KeyviaTime3Widget(this);
    target->setGeometry(1,40,476,598);
    connect(target,SIGNAL(sendGetTimeMessage(TRXMessage)),
            ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect(target,SIGNAL(sendSetTimeMessage(TRXMessage)),
            ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_clockMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)) );
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_setClockMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)) );

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

    // qDebug()<<"initTime";
}
void  KeyviaFrameBase::initRunning()
{
    this->ui->TitleNameLabel->setText(tr("Stater"));
    KeyviaDeviceStatusWidget *target = new KeyviaDeviceStatusWidget(this);
    target->setGeometry(1,40,476,598);

    target->setupWidget();
    target->setupDataWidget();


    connect(target,SIGNAL(sendDevicesStatusMessage(TRXMessage)),
            ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_SystemCfgMessage(TRXMessage)),
            target,SLOT(receiveDevicesStatusMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_moduleStatusMessage(TRXMessage)),
            target,SLOT(receiveDevicesStatusMessage(TRXMessage)));
}

void  KeyviaFrameBase::initStaters()
{
    this->ui->TitleNameLabel->setText(tr("About"));
    KeyviaStatersWidget *target = new KeyviaStatersWidget(this);
    target->setGeometry(1,40,476,598);
    connect(target,SIGNAL(sendMessage(TRXMessage)),
            ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_SystemCfgMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_moduleStatusMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_LicenseMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_VersionMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_HardwareMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_getGooseStatusMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

  //  qDebug()<<"initStaters";


}
void  KeyviaFrameBase::initMainWiring()
{
    this->ui->TitleNameLabel->setText(tr("Mimic"));

    KeyviaMainWiringWidget *target = new KeyviaMainWiringWidget(this);

    target->setGeometry(1,40,476,598);

    connect(((MainWindow*)(pKeyviaMainWindow))->keys, SIGNAL(sentKeyEvent(input_event)),
            target,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);

   // emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

   // qDebug()<<"initMainWiring";


}
void  KeyviaFrameBase::initUpdate()
{
    this->ui->TitleNameLabel->setText(tr("Update&Backup"));
    KeyviaUpdataAndBackupWidget *target = new KeyviaUpdataAndBackupWidget(this);
    target->setGeometry(1,40,476,598);
#ifdef Q_OS_LINUX
    connect(((MainWindow *)pKeyviaMainWindow)->keys,SIGNAL(sentKeyEvent(input_event)),target,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif
    connect(target, SIGNAL(startUploadFile(TFileTransmitMessage)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(startTransimitFile(TFileTransmitMessage)));
    connect(target, SIGNAL(reStartUploadFile(TFileTransmitMessage)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(reStartTransimitFile(TFileTransmitMessage)));

    connect(target, SIGNAL(stopTransimitFileSignal()), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(stopTransimitFileSlot()));

    connect(target, SIGNAL(setTransmitThreadStatus(bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setTransmitStatus(bool)));
    connect(target, SIGNAL(setTransmitThreadStatus(bool,bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setTransmitStatus(bool,bool)));
    connect(target, SIGNAL(GettingHmibinFileInfoSignal(int,QString,QString)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(GettingHmibinFileInfoSlot(int,QString,QString)));
    connect(target, SIGNAL(getHmiBinfileBodySignal(int,int)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(getHmiBinfileBodySlot(int,int)));

    connect(((MainWindow*)(this->parent()))->pTransimitObject, SIGNAL(haveGetHmibinFileInfoSignal(int,int)), target,
            SLOT(haveGetHmibinFileInfoSlot(int,int)));
    connect(((MainWindow*)(this->parent()))->pTransimitObject, SIGNAL(getHmiBinfileBodyDone(bool,QString)), target,
            SLOT(haveGetHmibinFileBody(bool,QString)));

    connect(((MainWindow*)(this->parent())), SIGNAL(updatefromPCsignal(QString)), target,
            SLOT(updatefromPCSlot(QString)));
    connect(target, SIGNAL(setUpdataDownloadFilefromUSBStatus(bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setUpdataDownloadFilefromUSBStatus(bool)));

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

     //qDebug()<<"initUpdate";

}

void  KeyviaFrameBase::initUpdateFromPC()
{
    this->ui->TitleNameLabel->setText(tr("Update&Backup"));
    KeyviaUpdataAndBackupWidget *target = new KeyviaUpdataAndBackupWidget(this);

    target->bStartFromMainwindows=true;
    target->setGeometry(1,40,476,598);
#ifdef Q_OS_LINUX
    connect(((MainWindow *)pKeyviaMainWindow)->keys,SIGNAL(sentKeyEvent(input_event)),target,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif
    connect(target, SIGNAL(startUploadFile(TFileTransmitMessage)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(startTransimitFile(TFileTransmitMessage)));

    connect(target, SIGNAL(stopTransimitFileSignal()), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(stopTransimitFileSlot()));

    connect(target, SIGNAL(setTransmitThreadStatus(bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setTransmitStatus(bool)));
    connect(target, SIGNAL(setTransmitThreadStatus(bool,bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setTransmitStatus(bool,bool)));
    connect(target, SIGNAL(GettingHmibinFileInfoSignal(bool,bool,QString,QString)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(GettingHmibinFileInfoSlot(bool,bool,QString,QString)));
    connect(target, SIGNAL(getHmiBinfileBodySignal(int,int)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(getHmiBinfileBodySlot(int,int)));

    connect(((MainWindow*)(this->parent()))->pTransimitObject, SIGNAL(haveGetHmibinFileInfoSignal(int,int)), target,
            SLOT(haveGetHmibinFileInfoSlot(int,int)));
    connect(((MainWindow*)(this->parent()))->pTransimitObject, SIGNAL(getHmiBinfileBodyDone(bool,QString)), target,
            SLOT(haveGetHmibinFileBody(bool,QString)));

    connect(((MainWindow*)(this->parent())), SIGNAL(updatefromPCsignal(QString)), target,
            SLOT(updatefromPCSlot(QString)));
    connect(target, SIGNAL(setUpdataDownloadFilefromUSBStatus(bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setUpdataDownloadFilefromUSBStatus(bool)));

}
void  KeyviaFrameBase::initAbout()
{
    this->ui->TitleNameLabel->setText(tr("About"));
    KeyviaAboutWidget *target = new KeyviaAboutWidget(this);
    target->setGeometry(1,40,476,598);

    emit ((MainWindow*)(pKeyviaMainWindow))->skipDownLoadFile(true);

    // qDebug()<<"initAbout";

}
void  KeyviaFrameBase::initHelp()
{
    this->ui->TitleNameLabel->setText(tr("Disturbance"));

    KeyviaDisturbanceWidget *target = new KeyviaDisturbanceWidget(this);
    target->setGeometry(1,40,476,598);

    connect(target, SIGNAL(setTransmitThreadStatus(bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setTransmitStatus(bool)));
    connect(target, SIGNAL(setTransmitThreadStatus(bool,bool)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(setTransmitStatus(bool,bool)));
    connect(target, SIGNAL(startUploadFile(TFileTransmitMessage)), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(startTransimitFile(TFileTransmitMessage)));
    connect(target, SIGNAL(stopTransimitFileSignal()), ((MainWindow*)(this->parent()))->pTransimitObject,
            SLOT(stopTransimitFileSlot()));
    connect(((MainWindow*)(this->parent()))->pTransimitObject, SIGNAL(FinishUploadTransimitFile(bool)),
            target, SLOT(finishUploadFile(bool)));
#ifdef Q_OS_LINUX
    connect(((MainWindow *)pKeyviaMainWindow)->keys,SIGNAL(sentKeyEvent(input_event)),target,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif
}


void  KeyviaFrameBase::initMimic()
{

    if(true == bShowMimic)
        return;
    this->ui->ClosePbtn->setHidden(true);
    this->ui->HomePbtn->setVisible(true);
    bFrameBackEnable = false ; //设计为按下frameback不响应.
    ((MainWindow*)(pKeyviaMainWindow))->pKeyviaHmiTime->GetLocalRemoteControlMode();

    mainwirieframwidget *target = new mainwirieframwidget(this);
    target->setGeometry(0,40,480,600);

    connect(target,SIGNAL(closeMimic()),
            this, SLOT(closeMyWindow()));


    connect(target,SIGNAL(sendMeasurementMessage(TRXMessage)),
            ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));

    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_AIMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));

    connect(target,SIGNAL(sendDIMessage(TRXMessage)),
            ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));

    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_BIMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));


    connect(target,SIGNAL(sendGetaActiveAreaMessage(TRXMessage)),
            ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_SETAreaMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));


    connect(target,SIGNAL(sendGetHardWareInfoMessage(TRXMessage)),
            ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(this->parent()))->pTcpReceiveThread, SIGNAL(Rxd_HardwareMessage(TRXMessage)),
            target,SLOT(receiveMessage(TRXMessage)));





    connect(target,SIGNAL(sendMainWireBOMessage(TRXMessage)),
            ((MainWindow*)(this->parent())), SLOT(addTXMessageToList(TRXMessage)));
#ifdef Q_OS_LINUX
    connect(((MainWindow *)(pKeyviaMainWindow))->keys,SIGNAL(sentKeyEvent( input_event)),target,SLOT(receiveKeyEvent( input_event)),Qt::DirectConnection);
#endif
    connect(((MainWindow*)(this->parent()))->pKeyviaHmiTime, SIGNAL(getNewLocalRemote()),
            target,SLOT(refreshLocalRemote()));

    connect(((MainWindow*)(this->parent()))->pKeyviaHmiTime, SIGNAL(getLocalRemoteControlMode()),
            target,SLOT(refreshLocalRemoteControlMode()));

    connect(target,SIGNAL(sendSetRemoteLocalMessage(TRXMessage)),
            ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));

    connect(target,SIGNAL(urgentMessageListisEmptySignal()),((MainWindow*)(pKeyviaMainWindow)),SLOT(closeUrgentMessage()));
    connect(((MainWindow*)(pKeyviaMainWindow)),SIGNAL(urgentMessageListisEmptySignal()),target,SLOT(closeUrgentMessage()));

        if(NULL == strCurrentMimicName)
            target->showMimicFile("DCP3_Feeder_1");
        else
            target->showMimicFile(strCurrentMimicName);



}
void  KeyviaFrameBase::closeMyWindow()
{

    if(!bFinishLoadWidget)
        return;

   this->close();
}
void  KeyviaFrameBase::closeMyNoSoftKeysWindow()
{
    if(pNumWidget->isVisible())
        return;

    if(!bFinishLoadWidget)
        return;

    this->close();
}

void  KeyviaFrameBase::receiveKeyEvent(input_event ev)
{
    if(bSkipKeyboardPress)
        return;
    //捕获释放态
    if(ev.value != 0) return ;
    if(ev.type != 1) return;
    emit refreshLcdLightOffTime();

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
        if(("report"==this->objectName())&&(bShowMimic))
        {
               this->ui->ClosePbtn->hide();
               return;
        }
        break;
    case KEY_FRAMEBACK:
        if (bFrameBackEnable == false)
        {

            return;
        }
        if (bFrameBackEnableForNoChild == false)
        {
            return;
        }
        if(bShowMimic)
        {
            return;
        }

        if(!bFinishLoadWidget)
            return;

        if("report"==this->objectName())
        {

               emit closereport();
               this->hide();
               this->ui->ClosePbtn->hide();
               return;
        }

        if(!bBackLightOff)
        {
            if("report"!=this->objectName())
            {
                   emit this->ui->ClosePbtn->pressed();
            }
        }
        break;
    case KEY_TAB:

        break;
    default:
        return;
    }
}

void  KeyviaFrameBase::closewidget()
{
    if(pNumWidget->isVisible())
    {
      pNumWidget->setVisible(false);
    }

    if(!bFinishLoadWidget)
        return;


    if("report"==this->objectName())
    {
        emit closereport();
        this->hide();
        this->ui->ClosePbtn->hide();
    }
    else
    {
       this->ui->ClosePbtn->pressed();
    }
}


