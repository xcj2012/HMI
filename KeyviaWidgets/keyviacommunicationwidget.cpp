/*************************************************************************
*
*   文件名称：KeyviaCommunicationWidget
*
*
*   软件模块：通讯页面
*
*
*	描述
*
*
*
*   函数
*
*
*	修改历史
*
*		修改人		修改日期		修改内容
*
*
*************************************************************************/
#include "keyviacommunicationwidget.h"
KeyviaCommunicationWidget::KeyviaCommunicationWidget(QWidget *parent) :
    QWidget(parent)
{

    bFinishLoadWidget=false;
    bGetRedundancenetNetInCurrentPage=false;
    bGetFaultLocationInCurrentPage=false;
    bPreFaultLocationReset=false;
    bGetOAMinCurrentPage=false;
    iFaultLocationDeviceComSelection=0;

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;

    QVBoxLayout *communicationVLayout = new QVBoxLayout();
    setLayout(communicationVLayout);

    setContentsMargins(0,0,0,0);
    communicationVLayout->setContentsMargins(0,0,0,0);

    comTabWidget = new QTabWidget(this);

#ifdef Q_OS_LINUX
    comTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                    QTabBar::tab{height:45}\
                                    QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                    QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                    QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                    ");
#else
    comTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                    QTabBar::tab{height:45}\
                                    QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                    QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                    QTabBar QToolButton:focus{background-color:rgb(288,170,85)}\
                                    ");
#endif
    communicationVLayout->addWidget(comTabWidget);
    EaddrWidget = new QTableWidget(this);
    comTabWidget->addTab(EaddrWidget,tr("ETH Addr."));

    EcfgWidget = new QWidget(this);
    comTabWidget->addTab(EcfgWidget,tr("ETH CFG"));

    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        enable=true;
    else
    {
        if(iMPUVersion>=10118)
            enable=true;
    }

    if(!enable)
    {
        DeviceaddrWidget = new QWidget(this);
        comTabWidget->addTab(DeviceaddrWidget,tr("Address"));
    }

    SerialcfgWidget = new QWidget(this);
    comTabWidget->addTab(SerialcfgWidget,tr("Serial"));

    SNTPWidget = new QWidget(this);
    comTabWidget->addTab(SNTPWidget,tr("SNTP"));


    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
    {

        if(iMPUVersion>=0xffffff)
        {
            OAMWidget = new QWidget(this);
            comTabWidget->addTab(OAMWidget,tr("OPS"));
        }
    }

    ModbusMapSetComTimes=0;

    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
    {
        FaultLocationWidget=new QWidget(this);
        comTabWidget->addTab(FaultLocationWidget,tr("FLoc"));
    }

    if(enable)
    {
      DeviceaddrWidget = new QWidget(this);
      comTabWidget->addTab(DeviceaddrWidget,tr("Others"));
    }

#if defined(Q_OS_WIN)
    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                +QString::number(SCREEN_BACK_COLOR_G_2)+","
                +QString::number(SCREEN_BACK_COLOR_R_2)+");"
                +"color: rgb("+QString::number(TITLE_NAME_COLOR_B_2)+","
                +QString::number(TITLE_NAME_COLOR_G_2)+","
                +QString::number(TITLE_NAME_COLOR_R_2)+");";
        EcfgWidget->setStyleSheet(setStyleSheetstr);
        if(enable)
        DeviceaddrWidget->setStyleSheet(setStyleSheetstr);
        SerialcfgWidget->setStyleSheet(setStyleSheetstr);
        SNTPWidget->setStyleSheet(setStyleSheetstr);
        if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        FaultLocationWidget->setStyleSheet(setStyleSheetstr);
    }
    else
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B)+","
                +QString::number(SCREEN_BACK_COLOR_G)+","
                +QString::number(SCREEN_BACK_COLOR_R)+");"
                +"color: rgb("+QString::number(0)+","
                +QString::number(0)+","
                +QString::number(0)+");";
        EcfgWidget->setStyleSheet(setStyleSheetstr);
        if(enable)
        DeviceaddrWidget->setStyleSheet(setStyleSheetstr);
        SerialcfgWidget->setStyleSheet(setStyleSheetstr);
        SNTPWidget->setStyleSheet(setStyleSheetstr);
        if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        FaultLocationWidget->setStyleSheet(setStyleSheetstr);
    }
#endif
    setupEaddrWidget();

    QTimer::singleShot(100,this,SLOT(setupCommunicationWidget()));

}


/*********************************************************************************************
*函数名 : setupCommunicationWidget
*函数功能描述 : 创建通讯页面各子页面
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
void  KeyviaCommunicationWidget::setupCommunicationWidget()
{

    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        enable=true;
    else
    {
        if(iMPUVersion>=10118)
            enable=true;
    }

    setupEcfgWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    if(enable)
    setupDeviceaddWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupSerialcfgWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupSNTPWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupOAMWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);

    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        setupFaultLocationWidget();

    QTimer::singleShot(10,this,SLOT(setupCommunicationDataWidget()));
    comTabWidget->tabBar()->setFocus();

}
/*********************************************************************************************
*函数名 : setupCommunicationDataWidget
*函数功能描述 : 初始化通讯页面各子页面数据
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
void  KeyviaCommunicationWidget::setupCommunicationDataWidget()
{
    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        enable=true;
    else
    {
        if(iMPUVersion>=10118)
            enable=true;
    }

    setupEaddrDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupEcfgDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    if(enable)
    setupDeviceaddDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupSerialcfgDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupSNTPDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
    {
       setupFaultLocationDataWidget();
       QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    }

    comTabWidget->tabBar()->setFocus();
    getCommunicationDatat();

    pTimerGetDataFromMpu=new QTimer(this);
    connect(pTimerGetDataFromMpu,SIGNAL(timeout()),this,SLOT(getCommunicationTimerSlot()));
    pTimerGetDataFromMpu->start(5000);

    pTimerGetModbusDataFromMpu=new QTimer(this);
    connect(pTimerGetModbusDataFromMpu,SIGNAL(timeout()),this,SLOT(on_pBtnModbusMapRefresh_clicked()));
    pTimerGetModbusDataFromMpu->start(1000);

    bFinishLoadWidget=true;
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;

}
/*********************************************************************************************
*函数名 : getCommunicationDatat
*函数功能描述 : 获取通讯页面各子页面数据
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
void  KeyviaCommunicationWidget::getCommunicationDatat()
{
    QTimer::singleShot(100,this,SLOT(on_pBtnEaddrRefresh_clicked()));
    QTimer::singleShot(200,this,SLOT(on_pBtnEcfgRefresh_clicked()));
    QTimer::singleShot(300,this,SLOT(on_pBtnDeveiceAddRefresh_clicked()));
    QTimer::singleShot(400,this,SLOT(on_pBtnSerialRefresh_clicked()));
    QTimer::singleShot(500,this,SLOT(on_pBtnSNTPRefresh_clicked()));
    QTimer::singleShot(600,this,SLOT(on_pBtnRedundancenetNetRefresh_clicked()));
    QTimer::singleShot(700,this,SLOT(on_pBtnFaultLocationRefresh_clicked()));
    QTimer::singleShot(800,this,SLOT(on_pBtnOAMRefresh_clicked()));
}
/*********************************************************************************************
*函数名 : getCommunicationTimerSlot
*函数功能描述 : 如果子页面数据没有获取成功，则一直获取通讯页面各子页面数据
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
void  KeyviaCommunicationWidget::getCommunicationTimerSlot()
{
    if(""==pIPAddr1->ip_part1_->text())
        on_pBtnEaddrRefresh_clicked();

    if(""==EcfgPortNumber->text())
        on_pBtnEcfgRefresh_clicked();

    if(""==pLineEditAddress->text())
        on_pBtnDeveiceAddRefresh_clicked();

    if(!bGetFaultLocationInCurrentPage)
        on_pBtnFaultLocationRefresh_clicked();

    if(!bGetRedundancenetNetInCurrentPage)
        on_pBtnRedundancenetNetRefresh_clicked();


    if(!bGetOAMinCurrentPage)
       on_pBtnOAMRefresh_clicked();

//    else
//      pTimerGetDataFromMpu->stop();

//    QTimer::singleShot(100,this,SLOT(on_pBtnEaddrRefresh_clicked()));
//    QTimer::singleShot(200,this,SLOT(on_pBtnEcfgRefresh_clicked()));
//    QTimer::singleShot(300,this,SLOT(on_pBtnDeveiceAddRefresh_clicked()));
//    QTimer::singleShot(400,this,SLOT(on_pBtnSerialRefresh_clicked()));
//    QTimer::singleShot(500,this,SLOT(on_pBtnSNTPRefresh_clicked()));
//    QTimer::singleShot(600,this,SLOT(on_pBtnRedundancenetNetRefresh_clicked()));
//    QTimer::singleShot(700,this,SLOT(on_pBtnFaultLocationRefresh_clicked()));
}
/*********************************************************************************************
*函数名 : setupEaddrWidget
*函数功能描述 : 创建ETH Addr页面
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
void  KeyviaCommunicationWidget::setupEaddrWidget()
{
    QVBoxLayout *EaddrVLayout = new QVBoxLayout();
    EaddrWidget->setLayout(EaddrVLayout);
    QHBoxLayout *pEthAllHBox = new QHBoxLayout();

    QVBoxLayout *pEthName = new QVBoxLayout();
    QVBoxLayout *pEthIP = new QVBoxLayout();
    QVBoxLayout *pEthMask = new QVBoxLayout();
    QVBoxLayout *pEthGateWay = new QVBoxLayout();

    QLabel *pNameTitle = new QLabel("");
    pName1 = new QLabel(tr("ETH1"));
    pName2 = new QLabel(tr("ETH2"));
    pName3 = new QLabel(tr("ETH3"));
    pName4 = new QLabel(tr("ETH4"));
    pName5 = new QLabel(tr("Mode"));

    pName1->setFixedHeight(35);
    pName2->setFixedHeight(35);
    pName3->setFixedHeight(35);
    pName4->setFixedHeight(35);
    pName5->setFixedHeight(35);



    pEthName->setSpacing(20);
    pEthName->addSpacing(19);
    pEthName->addWidget(pNameTitle);
    pEthName->addWidget(pName1);
    pEthName->addWidget(pName2);
    pEthName->addWidget(pName3);
    pEthName->addWidget(pName4);


//    pEthName->addStretch();

    QLabel *pIPAddrTitle = new QLabel(tr("IP Address"));
    pIPAddrTitle->setAlignment(Qt::AlignHCenter);
    pLineEditIPAddr1 = new QLineEdit(this);
    pLineEditIPAddr2 = new QLineEdit(this);
    pLineEditIPAddr3 = new QLineEdit(this);
    pLineEditIPAddr4 = new QLineEdit(this);
    pLineEditIPAddr1->setFixedWidth(130);
    pLineEditIPAddr2->setFixedWidth(130);
    pLineEditIPAddr3->setFixedWidth(130);
    pLineEditIPAddr4->setFixedWidth(130);
    pLineEditIPAddr1->setFixedHeight(35);
    pLineEditIPAddr2->setFixedHeight(35);
    pLineEditIPAddr3->setFixedHeight(35);
    pLineEditIPAddr4->setFixedHeight(35);
    pLineEditIPAddr1->adjustSize();
    pLineEditIPAddr2->adjustSize();
    pLineEditIPAddr3->adjustSize();
    pLineEditIPAddr4->adjustSize();
    pIPAddr1 = new MyIpAddrEdit(pLineEditIPAddr1);
    pIPAddr2 = new MyIpAddrEdit(pLineEditIPAddr2);
    pIPAddr3 = new MyIpAddrEdit(pLineEditIPAddr3);
    pIPAddr4 = new MyIpAddrEdit(pLineEditIPAddr4);

    pIPAddr1->ip_part1_->installEventFilter(this->parent()->parent());
    pIPAddr1->ip_part2_->installEventFilter(this->parent()->parent());
    pIPAddr1->ip_part3_->installEventFilter(this->parent()->parent());
    pIPAddr1->ip_part4_->installEventFilter(this->parent()->parent());

    if(!bReadyProfnet)
    {
        pIPAddr2->ip_part1_->installEventFilter(this->parent()->parent());
        pIPAddr2->ip_part2_->installEventFilter(this->parent()->parent());
        pIPAddr2->ip_part3_->installEventFilter(this->parent()->parent());
        pIPAddr2->ip_part4_->installEventFilter(this->parent()->parent());

        pIPAddr3->ip_part1_->installEventFilter(this->parent()->parent());
        pIPAddr3->ip_part2_->installEventFilter(this->parent()->parent());
        pIPAddr3->ip_part3_->installEventFilter(this->parent()->parent());
        pIPAddr3->ip_part4_->installEventFilter(this->parent()->parent());

        pIPAddr4->ip_part1_->installEventFilter(this->parent()->parent());
        pIPAddr4->ip_part2_->installEventFilter(this->parent()->parent());
        pIPAddr4->ip_part3_->installEventFilter(this->parent()->parent());
        pIPAddr4->ip_part4_->installEventFilter(this->parent()->parent());
    }


    pRedundanceCom = new QComboBox(this);
    pRedundanceCom->setFixedHeight(35);
    pRedundanceCom->setFixedWidth(180);


    QPixmap imap(1,35);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    pRedundanceCom->setIconSize(QSize(1,35));
    pRedundanceCom->addItem(icon,tr("Normal"));
    pRedundanceCom->addItem(icon,tr("PRP"));
    pRedundanceCom->addItem(icon,tr("HSR"));


    pEthIP->setSpacing(20);
    pEthIP->addSpacing(20);
    pEthIP->addWidget(pIPAddrTitle);
    pEthIP->addWidget(pLineEditIPAddr1);
    pEthIP->addWidget(pLineEditIPAddr2);
    pEthIP->addWidget(pLineEditIPAddr3);
    pEthIP->addWidget(pLineEditIPAddr4);

//    pEthIP->addStretch();

    QLabel *pMASKAddrTitle = new QLabel(tr("Subnet MASK"));
    pMASKAddrTitle->setAlignment(Qt::AlignHCenter);
    pLineEditMASKAddr1 = new QLineEdit(this);
    pLineEditMASKAddr2 = new QLineEdit(this);
    pLineEditMASKAddr3 = new QLineEdit(this);
    pLineEditMASKAddr4 = new QLineEdit(this);
    pLineEditMASKAddr1->setFixedWidth(130);
    pLineEditMASKAddr2->setFixedWidth(130);
    pLineEditMASKAddr3->setFixedWidth(130);
    pLineEditMASKAddr4->setFixedWidth(130);
    pLineEditMASKAddr1->setFixedHeight(35);
    pLineEditMASKAddr2->setFixedHeight(35);
    pLineEditMASKAddr3->setFixedHeight(35);
    pLineEditMASKAddr4->setFixedHeight(35);
    pLineEditMASKAddr1->adjustSize();
    pLineEditMASKAddr2->adjustSize();
    pLineEditMASKAddr3->adjustSize();
    pLineEditMASKAddr4->adjustSize();

    pMASKAddr1 = new MyIpAddrEdit(pLineEditMASKAddr1);
    pMASKAddr2 = new MyIpAddrEdit(pLineEditMASKAddr2);
    pMASKAddr3 = new MyIpAddrEdit(pLineEditMASKAddr3);
    pMASKAddr4 = new MyIpAddrEdit(pLineEditMASKAddr4);


    pMASKAddr1->ip_part1_->installEventFilter(this->parent()->parent());
    pMASKAddr1->ip_part2_->installEventFilter(this->parent()->parent());
    pMASKAddr1->ip_part3_->installEventFilter(this->parent()->parent());
    pMASKAddr1->ip_part4_->installEventFilter(this->parent()->parent());
    if(!bReadyProfnet)
    {
        pMASKAddr2->ip_part1_->installEventFilter(this->parent()->parent());
        pMASKAddr2->ip_part2_->installEventFilter(this->parent()->parent());
        pMASKAddr2->ip_part3_->installEventFilter(this->parent()->parent());
        pMASKAddr2->ip_part4_->installEventFilter(this->parent()->parent());

        pMASKAddr3->ip_part1_->installEventFilter(this->parent()->parent());
        pMASKAddr3->ip_part2_->installEventFilter(this->parent()->parent());
        pMASKAddr3->ip_part3_->installEventFilter(this->parent()->parent());
        pMASKAddr3->ip_part4_->installEventFilter(this->parent()->parent());

        pMASKAddr4->ip_part1_->installEventFilter(this->parent()->parent());
        pMASKAddr4->ip_part2_->installEventFilter(this->parent()->parent());
        pMASKAddr4->ip_part3_->installEventFilter(this->parent()->parent());
        pMASKAddr4->ip_part4_->installEventFilter(this->parent()->parent());
    }

    pEthMask->setSpacing(20);
    pEthMask->addSpacing(20);
    pEthMask->addWidget(pMASKAddrTitle);
    pEthMask->addWidget(pLineEditMASKAddr1);
    pEthMask->addWidget(pLineEditMASKAddr2);
    pEthMask->addWidget(pLineEditMASKAddr3);
    pEthMask->addWidget(pLineEditMASKAddr4);
//    pEthMask->addStretch();

    QLabel *pGateWayAddrTitle = new QLabel(tr("Gateway"));
    pGateWayAddrTitle->setAlignment(Qt::AlignHCenter);
    pLineEditGateWayAddr1 = new QLineEdit(this);
    pLineEditGateWayAddr2 = new QLineEdit(this);
    pLineEditGateWayAddr3 = new QLineEdit(this);
    pLineEditGateWayAddr4 = new QLineEdit(this);
    pLineEditGateWayAddr1->setFixedWidth(130);
    pLineEditGateWayAddr2->setFixedWidth(130);
    pLineEditGateWayAddr3->setFixedWidth(130);
    pLineEditGateWayAddr4->setFixedWidth(130);
    pLineEditGateWayAddr1->setFixedHeight(35);
    pLineEditGateWayAddr2->setFixedHeight(35);
    pLineEditGateWayAddr3->setFixedHeight(35);
    pLineEditGateWayAddr4->setFixedHeight(35);
    pLineEditGateWayAddr1->adjustSize();
    pLineEditGateWayAddr2->adjustSize();
    pLineEditGateWayAddr3->adjustSize();
    pLineEditGateWayAddr4->adjustSize();
    pGateWayAddr1 = new MyIpAddrEdit(pLineEditGateWayAddr1);
    pGateWayAddr2 = new MyIpAddrEdit(pLineEditGateWayAddr2);
    pGateWayAddr3 = new MyIpAddrEdit(pLineEditGateWayAddr3);
    pGateWayAddr4 = new MyIpAddrEdit(pLineEditGateWayAddr4);


    pGateWayAddr1->ip_part1_->installEventFilter(this->parent()->parent());
    pGateWayAddr1->ip_part2_->installEventFilter(this->parent()->parent());
    pGateWayAddr1->ip_part3_->installEventFilter(this->parent()->parent());
    pGateWayAddr1->ip_part4_->installEventFilter(this->parent()->parent());
    if(!bReadyProfnet)
    {
        pGateWayAddr2->ip_part1_->installEventFilter(this->parent()->parent());
        pGateWayAddr2->ip_part2_->installEventFilter(this->parent()->parent());
        pGateWayAddr2->ip_part3_->installEventFilter(this->parent()->parent());
        pGateWayAddr2->ip_part4_->installEventFilter(this->parent()->parent());

        pGateWayAddr3->ip_part1_->installEventFilter(this->parent()->parent());
        pGateWayAddr3->ip_part2_->installEventFilter(this->parent()->parent());
        pGateWayAddr3->ip_part3_->installEventFilter(this->parent()->parent());
        pGateWayAddr3->ip_part4_->installEventFilter(this->parent()->parent());

        pGateWayAddr4->ip_part1_->installEventFilter(this->parent()->parent());
        pGateWayAddr4->ip_part2_->installEventFilter(this->parent()->parent());
        pGateWayAddr4->ip_part3_->installEventFilter(this->parent()->parent());
        pGateWayAddr4->ip_part4_->installEventFilter(this->parent()->parent());
    }

    pEthGateWay->setSpacing(20);
    pEthGateWay->addSpacing(20);
    pEthGateWay->addWidget(pGateWayAddrTitle);
    pEthGateWay->addWidget(pLineEditGateWayAddr1);
    pEthGateWay->addWidget(pLineEditGateWayAddr2);
    pEthGateWay->addWidget(pLineEditGateWayAddr3);
    pEthGateWay->addWidget(pLineEditGateWayAddr4);
//    pEthGateWay->addStretch();


    pEthAllHBox->addSpacing(1);
    pEthAllHBox->addLayout(pEthName);
    pEthAllHBox->addLayout(pEthIP);
    pEthAllHBox->addLayout(pEthMask);
    pEthAllHBox->addLayout(pEthGateWay);
//    pEthAllHBox->addStretch();


    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnEaddrRefresh  = new QPushButton(this);
    pBtnEaddrRefresh->setText(tr("Refresh"));
    pBtnEaddrSave  = new QPushButton(this);
    pBtnEaddrSave->setFixedHeight(35);
    pBtnEaddrSave->setText(tr("Save"));




#ifdef Q_OS_LINUX
    pBtnEaddrRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnEaddrSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    if(iColorStyle==2)
    {
        pBtnEaddrSave->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                      QPushButton:focus{background-color:rgb(85,170,255);}");

    }
#else
    pBtnEaddrRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnEaddrSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    if(iColorStyle==2)
    {
        pBtnEaddrSave->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                      QPushButton:focus{background-color:rgb(255,170,85);}");

    }
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnEaddrRefresh);
    pPbtnHBox->addWidget(pBtnEaddrSave);
    pPbtnHBox->addStretch();


    QHBoxLayout *pPbtnSwitchHBox = new QHBoxLayout();
    pPbtnSwitchHBox->addWidget(pName5);
    pPbtnSwitchHBox->addSpacing(14);
    pPbtnSwitchHBox->addWidget(pRedundanceCom);

    pPbtnSwitchHBox->addSpacing(400);


    EaddrVLayout->addLayout(pEthAllHBox);
    EaddrVLayout->addSpacing(10);
    EaddrVLayout->addLayout(pPbtnSwitchHBox);

    EaddrVLayout->addStretch();
    EaddrVLayout->addLayout(pPbtnHBox);

    pBtnEaddrRefresh->setHidden(true);

    connect(pBtnEaddrSave ,SIGNAL(clicked()),this,SLOT(on_pBtnEaddrSave_clicked()));

    if(iColorStyle==2)
    {
    QPalette patext;
    patext.setColor(QPalette::WindowText,Qt::white);

    QPalette paBack;
#ifdef Q_OS_LINUX
    paBack.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B));
#else
    paBack.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_R));
#endif


    QString setStyleSheetstr;
    QString setStyleSheetstr2;
#ifdef Q_OS_LINUX
    setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_B_2)+");";
#else
    setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_R_2)+");";
#endif


    setStyleSheetstr2="background-color:rgb(255,255,255)";

    pName1->setPalette(patext);
    pName2->setPalette(patext);
    pName3->setPalette(patext);
    pName4->setPalette(patext);
    pName5->setPalette(patext);

    pIPAddrTitle->setPalette(patext);
    pMASKAddrTitle->setPalette(patext);
    pGateWayAddrTitle->setPalette(patext);

    pRedundanceCom->setStyleSheet("background-color: rgb("+QString::number(240)+","
                                  +QString::number(240)+","
                                  +QString::number(240)+");");


    pLineEditMASKAddr1->setStyleSheet(setStyleSheetstr2);
    pLineEditMASKAddr2->setStyleSheet(setStyleSheetstr2);
    pLineEditMASKAddr3->setStyleSheet(setStyleSheetstr2);
    pLineEditMASKAddr4->setStyleSheet(setStyleSheetstr2);
    pLineEditGateWayAddr1->setStyleSheet(setStyleSheetstr2);
    pLineEditGateWayAddr2->setStyleSheet(setStyleSheetstr2);
    pLineEditGateWayAddr3->setStyleSheet(setStyleSheetstr2);
    pLineEditGateWayAddr4->setStyleSheet(setStyleSheetstr2);
    pLineEditIPAddr1->setStyleSheet(setStyleSheetstr2);
    pLineEditIPAddr2->setStyleSheet(setStyleSheetstr2);
    pLineEditIPAddr3->setStyleSheet(setStyleSheetstr2);
    pLineEditIPAddr4->setStyleSheet(setStyleSheetstr2);

    EaddrWidget->setStyleSheet(setStyleSheetstr);
    }


//qDebug()<<bReadyProfnet;

    if(bReadyProfnet)
    {

       pRedundanceCom->setEnabled(false);

       pName3->hide();
       pName4->hide();
       pIPAddr2->setEnabled(false);
       pLineEditIPAddr3->hide();
       pIPAddr3->hide();
       pLineEditIPAddr4->hide();
       pIPAddr4->hide();
       pMASKAddr2->setEnabled(false);
       pLineEditMASKAddr3->hide();
       pMASKAddr3->hide();

       pLineEditMASKAddr4->hide();
       pMASKAddr4->hide();
       pGateWayAddr2->setEnabled(false);

       pLineEditGateWayAddr3->hide();
       pGateWayAddr3->hide();

       pLineEditGateWayAddr4->hide();
       pGateWayAddr4->hide();
    }
    else
    {
        if((iReadyRedundancenetNet==1)||(iReadyRedundancenetNet==2))
        {
            pName2->setHidden(true);
            pName3->setHidden(true);
            pName4->setHidden(false);

            pLineEditIPAddr2->setHidden(true);
            pIPAddr2->setHidden(true);
            pLineEditIPAddr3->setHidden(true);
            pIPAddr3->setHidden(true);
            pLineEditIPAddr4->setHidden(false);
            pIPAddr4->setHidden(false);

            pLineEditMASKAddr2->setHidden(true);
            pMASKAddr3->setHidden(true);
            pLineEditMASKAddr3->setHidden(true);
            pMASKAddr3->setHidden(true);
            pLineEditMASKAddr4->setHidden(false);
            pMASKAddr4->setHidden(false);

            pGateWayAddr2->setHidden(true);
            pLineEditGateWayAddr2->setHidden(true);
            pGateWayAddr3->setHidden(true);
            pLineEditGateWayAddr3->setHidden(true);
            pGateWayAddr4->setHidden(false);
            pLineEditGateWayAddr4->setHidden(false);

        }
        else
        {
            pName4->hide();
            pLineEditIPAddr4->hide();
            pIPAddr4->hide();
            pLineEditMASKAddr4->hide();
            pMASKAddr4->hide();
            pLineEditGateWayAddr4->hide();
            pGateWayAddr4->hide();
        }
    }

    if((moduleobject->GetVersion())<=MIN_ETH4_RUND_CFG_VERSION)
    {
        pRedundanceCom->hide();
        pName5->hide();
        iReadyRedundancenetNet=0;
    }

    if(iReadyRedundancenetNet!=65535)
      pRedundanceCom->setCurrentIndex(iReadyRedundancenetNet);
    else
      pRedundanceCom->setCurrentIndex(0);

    connect(pRedundanceCom,SIGNAL(currentIndexChanged(QString)),this,SLOT(redundanceComChanged()));



}
void  KeyviaCommunicationWidget::redundanceComChanged()
{
    if(pRedundanceCom->currentIndex()!=0)
    {
        pName2->setHidden(true);
        pName3->setHidden(true);
        pName4->setHidden(false);

        pLineEditIPAddr2->setHidden(true);
        pIPAddr2->setHidden(true);
        pLineEditIPAddr3->setHidden(true);
        pIPAddr3->setHidden(true);
        pLineEditIPAddr4->setHidden(false);
        pIPAddr4->setHidden(false);

        pLineEditMASKAddr2->setHidden(true);
        pMASKAddr3->setHidden(true);
        pLineEditMASKAddr3->setHidden(true);
        pMASKAddr3->setHidden(true);
        pLineEditMASKAddr4->setHidden(false);
        pMASKAddr4->setHidden(false);

        pGateWayAddr2->setHidden(true);
        pLineEditGateWayAddr2->setHidden(true);
        pGateWayAddr3->setHidden(true);
        pLineEditGateWayAddr3->setHidden(true);
        pGateWayAddr4->setHidden(false);
        pLineEditGateWayAddr4->setHidden(false);
    }
    else
    {
        pName2->setHidden(false);
        pName3->setHidden(false);
        pName4->setHidden(true);

        pLineEditIPAddr2->setHidden(false);
        pIPAddr2->setHidden(false);
        pLineEditIPAddr3->setHidden(false);
        pIPAddr3->setHidden(false);
        pLineEditIPAddr4->setHidden(true);
        pIPAddr4->setHidden(true);

        pLineEditMASKAddr2->setHidden(false);
        pMASKAddr3->setHidden(false);
        pLineEditMASKAddr3->setHidden(false);
        pMASKAddr3->setHidden(false);
        pLineEditMASKAddr4->setHidden(true);
        pMASKAddr4->setHidden(true);

        pGateWayAddr2->setHidden(false);
        pLineEditGateWayAddr2->setHidden(false);
        pGateWayAddr3->setHidden(false);
        pLineEditGateWayAddr3->setHidden(false);
        pGateWayAddr4->setHidden(true);
        pLineEditGateWayAddr4->setHidden(true);
    }

}

/*********************************************************************************************
*函数名 : setupEaddrDataWidget
*函数功能描述 : 初始化ETH Addr页面数据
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
void  KeyviaCommunicationWidget::setupEaddrDataWidget()
{
    setTabOrder(pLineEditIPAddr1,pIPAddr1->ip_part1_);
    setTabOrder(pIPAddr1->ip_part1_,pIPAddr1->ip_part2_);
    setTabOrder(pIPAddr1->ip_part2_,pIPAddr1->ip_part3_);
    setTabOrder(pIPAddr1->ip_part3_,pIPAddr1->ip_part4_);
    setTabOrder(pIPAddr1->ip_part4_,pLineEditMASKAddr1);

    setTabOrder(pLineEditMASKAddr1,pMASKAddr1->ip_part1_);
    setTabOrder(pMASKAddr1->ip_part1_,pMASKAddr1->ip_part2_);
    setTabOrder(pMASKAddr1->ip_part2_,pMASKAddr1->ip_part3_);
    setTabOrder(pMASKAddr1->ip_part3_,pMASKAddr1->ip_part4_);
    setTabOrder(pMASKAddr1->ip_part4_,pLineEditGateWayAddr1);

    setTabOrder(pLineEditGateWayAddr1,pGateWayAddr1->ip_part1_);
    setTabOrder(pGateWayAddr1->ip_part1_,pGateWayAddr1->ip_part2_);
    setTabOrder(pGateWayAddr1->ip_part2_,pGateWayAddr1->ip_part3_);
    setTabOrder(pGateWayAddr1->ip_part3_,pGateWayAddr1->ip_part4_);
    setTabOrder(pGateWayAddr1->ip_part4_,pLineEditIPAddr2);


    setTabOrder(pLineEditIPAddr2,pIPAddr2->ip_part1_);
    setTabOrder(pIPAddr2->ip_part1_,pIPAddr2->ip_part2_);
    setTabOrder(pIPAddr2->ip_part2_,pIPAddr2->ip_part3_);
    setTabOrder(pIPAddr2->ip_part3_,pIPAddr2->ip_part4_);
    setTabOrder(pIPAddr2->ip_part4_,pLineEditMASKAddr2);

    setTabOrder(pLineEditMASKAddr2,pMASKAddr2->ip_part1_);
    setTabOrder(pMASKAddr2->ip_part1_,pMASKAddr2->ip_part2_);
    setTabOrder(pMASKAddr2->ip_part2_,pMASKAddr2->ip_part3_);
    setTabOrder(pMASKAddr2->ip_part3_,pMASKAddr2->ip_part4_);
    setTabOrder(pMASKAddr2->ip_part4_,pLineEditGateWayAddr2);

    setTabOrder(pLineEditGateWayAddr2,pGateWayAddr2->ip_part1_);
    setTabOrder(pGateWayAddr2->ip_part1_,pGateWayAddr2->ip_part2_);
    setTabOrder(pGateWayAddr2->ip_part2_,pGateWayAddr2->ip_part3_);
    setTabOrder(pGateWayAddr2->ip_part3_,pGateWayAddr2->ip_part4_);
    setTabOrder(pGateWayAddr2->ip_part4_,pLineEditIPAddr3);

    setTabOrder(pLineEditIPAddr3,pIPAddr3->ip_part1_);
    setTabOrder(pIPAddr3->ip_part1_,pIPAddr3->ip_part2_);
    setTabOrder(pIPAddr3->ip_part2_,pIPAddr3->ip_part3_);
    setTabOrder(pIPAddr3->ip_part3_,pIPAddr3->ip_part4_);
    setTabOrder(pIPAddr3->ip_part4_,pLineEditMASKAddr3);

    setTabOrder(pLineEditMASKAddr3,pMASKAddr3->ip_part1_);
    setTabOrder(pMASKAddr3->ip_part1_,pMASKAddr3->ip_part2_);
    setTabOrder(pMASKAddr3->ip_part2_,pMASKAddr3->ip_part3_);
    setTabOrder(pMASKAddr3->ip_part3_,pMASKAddr3->ip_part4_);
    setTabOrder(pMASKAddr3->ip_part4_,pLineEditGateWayAddr3);

    setTabOrder(pLineEditGateWayAddr3,pGateWayAddr4->ip_part1_);
    setTabOrder(pGateWayAddr3->ip_part1_,pGateWayAddr3->ip_part2_);
    setTabOrder(pGateWayAddr3->ip_part2_,pGateWayAddr3->ip_part3_);
    setTabOrder(pGateWayAddr3->ip_part3_,pGateWayAddr3->ip_part4_);
    setTabOrder(pGateWayAddr3->ip_part4_,pLineEditIPAddr4);


    setTabOrder(pLineEditIPAddr4,pIPAddr4->ip_part1_);
    setTabOrder(pIPAddr4->ip_part1_,pIPAddr4->ip_part2_);
    setTabOrder(pIPAddr4->ip_part2_,pIPAddr4->ip_part3_);
    setTabOrder(pIPAddr4->ip_part3_,pIPAddr4->ip_part4_);
    setTabOrder(pIPAddr4->ip_part4_,pLineEditMASKAddr4);

    setTabOrder(pLineEditMASKAddr4,pMASKAddr4->ip_part1_);
    setTabOrder(pMASKAddr4->ip_part1_,pMASKAddr4->ip_part2_);
    setTabOrder(pMASKAddr4->ip_part2_,pMASKAddr4->ip_part3_);
    setTabOrder(pMASKAddr4->ip_part3_,pMASKAddr4->ip_part4_);
    setTabOrder(pMASKAddr4->ip_part4_,pLineEditGateWayAddr4);

    setTabOrder(pLineEditGateWayAddr4,pGateWayAddr4->ip_part1_);
    setTabOrder(pGateWayAddr4->ip_part1_,pGateWayAddr4->ip_part2_);
    setTabOrder(pGateWayAddr4->ip_part2_,pGateWayAddr4->ip_part3_);
    setTabOrder(pGateWayAddr4->ip_part3_,pGateWayAddr4->ip_part4_);
    setTabOrder(pGateWayAddr4->ip_part4_,pRedundanceCom);
    setTabOrder(pRedundanceCom,pBtnAddRefresh);

    setTabOrder(pBtnAddRefresh,comTabWidget->tabBar());
    wEaddrRowCount = 4;
}


/*********************************************************************************************
*函数名 : setupEcfgWidget
*函数功能描述 : 创建ETH CFG页面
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
void  KeyviaCommunicationWidget::setupEcfgWidget()
{
    //Ecfg
    QVBoxLayout *EcfgVLayout = new QVBoxLayout();
    EcfgWidget->setLayout(EcfgVLayout);

    QHBoxLayout *LinkNumberHLay = new QHBoxLayout();
    QLabel *LinkNumberLabel = new QLabel();
    LinkNumberLabel->setFixedWidth(110);
    EcfgLinkNumberCom = new QComboBox(this->parentWidget());
    EcfgLinkNumberCom->setFixedWidth(160);

    LinkNumberLabel->setText(tr("Port No."));

    LinkNumberHLay->addSpacing(90);
    LinkNumberHLay->addWidget(LinkNumberLabel);
    LinkNumberHLay->addWidget(EcfgLinkNumberCom);
    LinkNumberHLay->addSpacing(90);


    QHBoxLayout *ProtocolHLay = new QHBoxLayout();
    QLabel *ProtocolLabel = new QLabel();
    ProtocolLabel->setFixedWidth(110);
    EcfgProtocolCom = new QComboBox(this->parentWidget());
    EcfgProtocolCom->setFixedWidth(160);

    ProtocolLabel->setText(tr("Protocol"));
    ProtocolHLay->addSpacing(90);
    ProtocolHLay->addWidget(ProtocolLabel);
    ProtocolHLay->addWidget(EcfgProtocolCom);
    ProtocolHLay->addSpacing(90);

    QHBoxLayout *LinkModeHLay = new QHBoxLayout();
    QLabel *LinkModeLabel = new QLabel();
    LinkModeLabel->setFixedWidth(110);
    EcfgLinkModeCom = new QComboBox(this->parentWidget());
    EcfgLinkModeCom->setFixedWidth(160);

    LinkModeLabel->setText(tr("Link Mode"));
    LinkModeHLay->addSpacing(90);
    LinkModeHLay->addWidget(LinkModeLabel);
    LinkModeHLay->addWidget(EcfgLinkModeCom);
    LinkModeHLay->addSpacing(90);



    QHBoxLayout *ServiceModeHLay = new QHBoxLayout();
    QLabel *ServiceModeLabel = new QLabel();
    ServiceModeLabel->setFixedWidth(110);
    EcfgServiceModeCom = new QComboBox(this->parentWidget());
    EcfgServiceModeCom->setFixedWidth(160);

    ServiceModeLabel->setText(tr("Service Mode"));
    ServiceModeHLay->addSpacing(90);
    ServiceModeHLay->addWidget(ServiceModeLabel);
    ServiceModeHLay->addWidget(EcfgServiceModeCom);
    ServiceModeHLay->addSpacing(90);


    QHBoxLayout *PortHLay = new QHBoxLayout();

    QLabel *PortLabel = new QLabel();
    PortLabel->setFixedWidth(110);
    PortLabel->setText(tr("Port Number"));
    EcfgPortNumber = new KeyviaLineEdit();
    PortHLay->addSpacing(90);
    PortHLay->addWidget(PortLabel);
    PortHLay->addWidget(EcfgPortNumber);
    PortHLay->addSpacing(90);

    QHBoxLayout *PeerIPHLay = new QHBoxLayout();
    QLabel *PeerIPLabel = new QLabel();
    PeerIPLabel->setFixedWidth(110);
    PeerIPLabel->setText(tr("Peer IP"));
    pLineEditEcfgPeerIPAddr1 = new QLineEdit();
    pLineEditEcfgPeerIPAddr1->setFixedWidth(160);
    pLineEditEcfgPeerIPAddr1->setFixedHeight(35);
    pLineEditEcfgPeerIPAddr1->adjustSize();
    pEcfgPeerIPAddr1 = new MyIpAddrEdit(pLineEditEcfgPeerIPAddr1);
    PeerIPHLay->addSpacing(90);
    PeerIPHLay->addWidget(PeerIPLabel);
    PeerIPHLay->addWidget(pLineEditEcfgPeerIPAddr1);
    PeerIPHLay->addSpacing(90);

    pEcfgPeerIPAddr1->ip_part1_->installEventFilter(this->parent()->parent());
    pEcfgPeerIPAddr1->ip_part2_->installEventFilter(this->parent()->parent());
    pEcfgPeerIPAddr1->ip_part3_->installEventFilter(this->parent()->parent());
    pEcfgPeerIPAddr1->ip_part4_->installEventFilter(this->parent()->parent());

//    if(iColorStyle==2)
    {
        QPalette patext;
        patext.setColor(QPalette::WindowText,Qt::white);
        LinkNumberLabel->setPalette(patext);
        ProtocolLabel->setPalette(patext);
        LinkModeLabel->setPalette(patext);
        ServiceModeLabel->setPalette(patext);
        PortLabel->setPalette(patext);
        PeerIPLabel->setPalette(patext);
    }



    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnEcfgRefresh  = new QPushButton(this);

    pBtnEcfgRefresh->setText(tr("Refresh"));
    pBtnEcfgSave  = new QPushButton(this);

    pBtnEcfgSave->setText(tr("Save"));
    pBtnEcfgSave->setFixedHeight(40);

#ifdef Q_OS_LINUX
    pBtnEcfgRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnEcfgSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else


    if(iColorStyle==2)
    {
        pBtnEcfgRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                       "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnEcfgSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                    "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        EcfgLinkNumberCom->setStyleSheet("QComboBox{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        EcfgProtocolCom->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
        EcfgLinkModeCom->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
        EcfgServiceModeCom->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditEcfgPeerIPAddr1->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
        EcfgPortNumber->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
    }
    else
    {
        pBtnEcfgRefresh->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnEcfgSave->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        EcfgLinkNumberCom->setStyleSheet("QComboBox{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        EcfgProtocolCom->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
        EcfgLinkModeCom->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
        EcfgServiceModeCom->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditEcfgPeerIPAddr1->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
        EcfgPortNumber->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
    }
#endif

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnEcfgRefresh);
    pPbtnHBox->addWidget(pBtnEcfgSave);
    pPbtnHBox->addStretch();

    EcfgVLayout->addSpacing(60);
    EcfgVLayout->addStretch();
    EcfgVLayout->addLayout(LinkNumberHLay);
    EcfgVLayout->addSpacing(40);
    EcfgVLayout->addLayout(ProtocolHLay);
    EcfgVLayout->addSpacing(40);
    EcfgVLayout->addLayout(LinkModeHLay);
    EcfgVLayout->addSpacing(40);
    EcfgVLayout->addLayout(ServiceModeHLay);
    EcfgVLayout->addSpacing(40);
    EcfgVLayout->addLayout(PortHLay);
    EcfgVLayout->addSpacing(40);
    EcfgVLayout->addLayout(PeerIPHLay);
    EcfgVLayout->addSpacing(40);
    EcfgVLayout->addLayout(pPbtnHBox);
    EcfgVLayout->addStretch();

    connect(pBtnEcfgRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnEcfgRefresh_clicked()));
    connect(pBtnEcfgSave ,SIGNAL(clicked()),this,SLOT(on_pBtnEcfgSave_clicked()));
    connect(EcfgLinkNumberCom,SIGNAL(currentIndexChanged(QString)),this,SLOT(on_EcfgLinkNumberCom_changed(QString)));

    pBtnEcfgRefresh->setHidden(true);
}
/*********************************************************************************************
*函数名 : setupEcfgDataWidget
*函数功能描述 : 初始化ETH CFG页面数据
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
void  KeyviaCommunicationWidget::setupEcfgDataWidget()
{

    setTabOrder(EcfgLinkNumberCom,EcfgProtocolCom);
    setTabOrder(EcfgProtocolCom,EcfgLinkModeCom);
    setTabOrder(EcfgLinkModeCom,EcfgServiceModeCom);
    setTabOrder(EcfgServiceModeCom,EcfgPortNumber);
    setTabOrder(EcfgPortNumber,pLineEditEcfgPeerIPAddr1);
    setTabOrder(pLineEditEcfgPeerIPAddr1,pEcfgPeerIPAddr1->ip_part1_);

    setTabOrder(pEcfgPeerIPAddr1->ip_part2_,pEcfgPeerIPAddr1->ip_part2_);
    setTabOrder(pEcfgPeerIPAddr1->ip_part3_,pEcfgPeerIPAddr1->ip_part3_);
    setTabOrder(pEcfgPeerIPAddr1->ip_part4_,pBtnEcfgRefresh);
    setTabOrder(pBtnEcfgRefresh,pBtnEcfgSave);
    setTabOrder(pBtnEcfgSave,comTabWidget->tabBar());

    EcfgCodemap.clear();

    EcfgCodemap.insert(0x0101,QString("ETH1-1"));
    EcfgCodemap.insert(0x0102,QString("ETH1-2"));
    EcfgCodemap.insert(0x0103,QString("ETH1-3"));
    EcfgCodemap.insert(0x0104,QString("ETH1-4"));
    EcfgCodemap.insert(0x0105,QString("ETH1-5"));


    EcfgCodemap.insert(0x0201,QString("ETH2-1"));
    EcfgCodemap.insert(0x0202,QString("ETH2-2"));
    EcfgCodemap.insert(0x0203,QString("ETH2-3"));
    EcfgCodemap.insert(0x0204,QString("ETH2-4"));
    EcfgCodemap.insert(0x0205,QString("ETH2-5"));

    EcfgCodemap.insert(0x0301,QString("ETH3-1"));
    EcfgCodemap.insert(0x0302,QString("ETH3-2"));
    EcfgCodemap.insert(0x0303,QString("ETH3-3"));
    EcfgCodemap.insert(0x0304,QString("ETH3-4"));
    EcfgCodemap.insert(0x0305,QString("ETH3-5"));


    EcfgCodemap.insert(0x0401,QString("ETH4-1"));
    EcfgCodemap.insert(0x0402,QString("ETH4-2"));
    EcfgCodemap.insert(0x0403,QString("ETH4-3"));
    EcfgCodemap.insert(0x0404,QString("ETH4-4"));
    EcfgCodemap.insert(0x0405,QString("ETH4-5"));



    QStringList linkNumbers;
    QMap<WORD,QString>::iterator i;
    EcfgDatalist.clear();
    for ( i = EcfgCodemap.begin(); i != EcfgCodemap.end(); ++i )
    {
        linkNumbers  << i.value();
        struct TEthCFGDat data;
        memset(&data,0,sizeof(TEthCFGDat));
        data.wPortID = i.key();
        data.byprotocol = 0;
        data.byMode = 0;

        EcfgDatalist.append(data);
    }
    linkNumbers << QString("NULL");
    EcfgLinkNumberCom->clear();

    QPixmap imap(1,35);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    EcfgLinkNumberCom->setIconSize(QSize(1,35));


    if(bReadyProfnet)
    {
        for(int i=0;i<5;i++)
            EcfgLinkNumberCom->addItem(icon,linkNumbers[i]);

        EcfgLinkNumberCom->addItem(icon,linkNumbers.last());
    }
    else
    {
        for(int i=0;i<linkNumbers.length();i++)
            EcfgLinkNumberCom->addItem(icon,linkNumbers[i]);
    }
    EcfgLinkNumberCom->setCurrentIndex(EcfgLinkNumberCom->count()-1);

    EcfgLinkNumberCom->setDisabled(true);
    EcfgProtocolCom->clear();
    EcfgProtocolCom->addItem(icon,strList_communication_protocal.at(0)); //"NULL"
    EcfgProtocolCom->addItem(icon,strList_communication_protocal.at(1)); //"KF_Net"
    EcfgProtocolCom->addItem(icon,strList_communication_protocal.at(2)); //"KF_Maint"
    EcfgProtocolCom->addItem(icon,strList_communication_protocal.at(3)); //"SHELL"
    EcfgProtocolCom->addItem(icon,strList_communication_protocal.at(6)); //"IEC106"
    EcfgProtocolCom->addItem(icon,strList_communication_protocal.at(8)); //"Modbus-TCP"
    EcfgProtocolCom->setIconSize(QSize(1,35));
    EcfgProtocolCom->setDisabled(true);

    EcfgLinkModeCom->clear();
    EcfgLinkModeCom->addItem(icon,"TCP");
    EcfgLinkModeCom->addItem(icon,"UDP");
    EcfgLinkModeCom->setDisabled(true);
    EcfgLinkModeCom->setIconSize(QSize(1,35));
    EcfgServiceModeCom->clear();
    EcfgServiceModeCom->addItem(icon,tr("Server"));
    EcfgServiceModeCom->addItem(icon,tr("Client"));
    EcfgServiceModeCom->setDisabled(true);
    EcfgServiceModeCom->setIconSize(QSize(1,35));

    EcfgPortNumber->setText("");
    EcfgPortNumber->installEventFilter(this->parent()->parent());
    EcfgPortNumber->setDisabled(true);
    EcfgPortNumber->setFixedHeight(35);

    pEcfgPeerIPAddr1->settext("");
    pEcfgPeerIPAddr1->setDisabled(true);
    pEcfgPeerIPAddr1->setFixedHeight(35);

    EcfgLinkNumberCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");
    EcfgProtocolCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");
    EcfgLinkModeCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");
    EcfgServiceModeCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");


    pBtnEcfgSave->setDisabled(true);
}
/*********************************************************************************************
*函数名 : setupDeviceaddWidget
*函数功能描述 : 创建Device Addr（V2版本为Others）页面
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
void  KeyviaCommunicationWidget::setupDeviceaddWidget()
{
    //Ecfg
    QVBoxLayout *DeviceAddVLayout = new QVBoxLayout();
    DeviceaddrWidget->setLayout(DeviceAddVLayout);


    QVBoxLayout *ModbusMapVLay = new QVBoxLayout();

    QHBoxLayout *ModbusMapHLay = new QHBoxLayout();



    QLabel *ModbusMapLabel = new QLabel();
    ModbusMapLabel->setFixedWidth(200);
    ModbusMapLabel->setText(tr("Modbus Map")+":");


    QPixmap imap(1,35);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    ModbusMapSetCom=new QComboBox(this);
    ModbusMapSetCom->addItem(icon,tr("Mode 1"));
    ModbusMapSetCom->addItem(icon,tr("Mode 2"));
    ModbusMapSetCom->addItem(icon,tr("Mode 3"));
    ModbusMapSetCom->addItem(icon,"NULL");
    ModbusMapSetCom->setIconSize(QSize(1,35));
    ModbusMapSetCom->setFixedWidth(90);
    ModbusMapSetCom->setFixedHeight(35);
    ModbusMapSetCom->setEnabled(false);
    ModbusMapSetCom->setCurrentIndex(3);


    ModbusMapSaveButton=new QPushButton();
    ModbusMapSaveButton->setFixedHeight(35);
    ModbusMapSaveButton->setText(tr("Save"));
    ModbusMapSaveButton->setEnabled(false);

    ModbusMapHLay->addSpacing(40);
    ModbusMapHLay->addWidget(ModbusMapLabel);
    ModbusMapHLay->addSpacing(20);
    ModbusMapHLay->addWidget(ModbusMapSetCom);
    ModbusMapHLay->addSpacing(20);
    ModbusMapHLay->addWidget(ModbusMapSaveButton);
    ModbusMapHLay->addStretch();



    QHBoxLayout *ModbusMapNote1HLay = new QHBoxLayout();
    QHBoxLayout *ModbusMapNote2HLay = new QHBoxLayout();
    QHBoxLayout *ModbusMapNote3HLay = new QHBoxLayout();

    QLabel *ModbusMapNote1Label = new QLabel();
    ModbusMapNote1Label->setText(tr("Mode 1: No Mapping (Default)"));
    ModbusMapNote1HLay->addSpacing(40);
    ModbusMapNote1HLay->addWidget(ModbusMapNote1Label);

    QLabel *ModbusMapNote2Label = new QLabel();
    ModbusMapNote2Label->setText(tr("Mode 2: Custom Mapping"));
    ModbusMapNote2HLay->addSpacing(40);
    ModbusMapNote2HLay->addWidget(ModbusMapNote2Label);

    QLabel *ModbusMapNote3Label = new QLabel();
    ModbusMapNote3Label->setText(tr("Mode 3: Fixed Mapping"));
    ModbusMapNote3HLay->addSpacing(40);
    ModbusMapNote3HLay->addWidget(ModbusMapNote3Label);

    ModbusMapVLay->addLayout(ModbusMapHLay);
    ModbusMapVLay->addSpacing(10);
    ModbusMapVLay->addLayout(ModbusMapNote1HLay);
    ModbusMapVLay->addSpacing(10);
    ModbusMapVLay->addLayout(ModbusMapNote2HLay);
    ModbusMapVLay->addSpacing(10);
    ModbusMapVLay->addLayout(ModbusMapNote3HLay);


    QHBoxLayout *DeviceAddHLay = new QHBoxLayout();
    QLabel *DeviceAddLabel = new QLabel();
    DeviceAddLabel->setText(tr("Device Address")+":");
    DeviceAddLabel->setFixedWidth(200);


    QPalette patext;
    patext.setColor(QPalette::WindowText,Qt::white);
    DeviceAddLabel->setPalette(patext);
    ModbusMapLabel->setPalette(patext);
    ModbusMapNote1Label->setPalette(patext);
    ModbusMapNote2Label->setPalette(patext);
    ModbusMapNote3Label->setPalette(patext);

    pLineEditAddress = new KeyviaSpinBox();
    pLineEditAddress->setValue(0);
    pLineEditAddress->setFixedWidth(40);
    pLineEditAddress->installEventFilter((MainWindow *)pKeyviaMainWindow);
    pLineEditAddress->setRange(0,255);
    pLineEditAddress->setAlignment(Qt::AlignCenter);
    pLineEditAddress->setFixedWidth(90);




    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnAddRefresh  = new QPushButton(this);
    pBtnAddRefresh->setText(tr("Refresh"));
    pBtnAddSave  = new QPushButton(this);
    pBtnAddSave->setText(tr("Save"));
    pBtnAddSave->setFixedHeight(35);

#ifdef Q_OS_LINUX
    pBtnAddRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnAddSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    ModbusMapSaveButton->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else

    if(iColorStyle==1)
    {
        pBtnAddRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
        pBtnAddSave->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");

        pLineEditAddress->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        ModbusMapSaveButton->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");

    }
    else
    {
        pBtnAddRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                      "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnAddSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                   "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pLineEditAddress->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);"
                                         "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        ModbusMapSaveButton->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);"
                                            "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");

    }

#endif

    DeviceAddHLay->addSpacing(40);
    DeviceAddHLay->addWidget(DeviceAddLabel);
    DeviceAddHLay->addSpacing(20);
    DeviceAddHLay->addWidget(pLineEditAddress);
    DeviceAddHLay->addSpacing(20);
    DeviceAddHLay->addWidget(pBtnAddSave);
    DeviceAddHLay->addStretch();

    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        enable=true;
    else
    {
        if(iMPUVersion>=10118)
            enable=true;
    }

    if(!enable)
    {
        pPbtnHBox->addStretch();
        pPbtnHBox->addWidget(pBtnAddRefresh);
        pPbtnHBox->addWidget(pBtnAddSave);
        pPbtnHBox->addStretch();

        ModbusMapLabel->setHidden(true);
        ModbusMapNote1Label->setHidden(true);
        ModbusMapNote2Label->setHidden(true);
        ModbusMapNote3Label->setHidden(true);
        ModbusMapSetCom->setHidden(true);
        ModbusMapSaveButton->setHidden(true);
    }

        QHBoxLayout *LinkTypeHLay = new QHBoxLayout();

        pLinkTypeLabel = new QLabel();
        pLinkTypeLabel->setFixedWidth(120);
        pLinkTypeLabel->setText("HMI "+tr("Link Type")+":");
        pLinkTypeLabel->setPalette(patext);

        pLinkTypeSetCom=new QComboBox(this);
        pLinkTypeSetCom->addItem(icon,tr(" Serial "));
        pLinkTypeSetCom->addItem(icon,tr(" Net "));
        pLinkTypeSetCom->setIconSize(QSize(1,35));
        pLinkTypeSetCom->setFixedWidth(110);
        pLinkTypeSetCom->setFixedHeight(35);


        pBtnLinkTypeSave  = new QPushButton(this);
        pBtnLinkTypeSave->setText(tr("Save"));
        pBtnLinkTypeSave->setFixedHeight(35);


        LinkTypeHLay->addSpacing(40);
        LinkTypeHLay->addWidget(pLinkTypeLabel);
        LinkTypeHLay->addWidget(pLinkTypeSetCom);
        LinkTypeHLay->addStretch();
        LinkTypeHLay->addWidget(pBtnLinkTypeSave);
        LinkTypeHLay->addSpacing(22);


        pLinkTypeLabel->hide();
        pLinkTypeSetCom->hide();
        pBtnLinkTypeSave->hide();




        QHBoxLayout *localSystemIPHLay = new QHBoxLayout();
        localSystemIPLabel = new QLabel();
        localSystemIPLabel->setFixedWidth(110);
        localSystemIPLabel->setText(tr("Local IP")+":");
        localSystemIPLabel->setPalette(patext);

        pLineEditLocalIPAddr = new QLineEdit();
        pLineEditLocalIPAddr->setFixedWidth(160);
        pLineEditLocalIPAddr->setFixedHeight(35);
        pLineEditLocalIPAddr->adjustSize();
        pLocalAddr = new MyIpAddrEdit(pLineEditLocalIPAddr);
        pLocalAddr->ip_part1_->installEventFilter(this->parent()->parent());
        pLocalAddr->ip_part2_->installEventFilter(this->parent()->parent());
        pLocalAddr->ip_part3_->installEventFilter(this->parent()->parent());
        pLocalAddr->ip_part4_->installEventFilter(this->parent()->parent());

        pBtnLocalIPSave  = new QPushButton(this);
        pBtnLocalIPSave->setText(tr("Save"));
        pBtnLocalIPSave->setFixedHeight(35);


        localSystemIPHLay->addSpacing(40);
        localSystemIPHLay->addWidget(localSystemIPLabel);
        localSystemIPHLay->addWidget(pLineEditLocalIPAddr);
        localSystemIPHLay->addStretch();
        localSystemIPHLay->addWidget(pBtnLocalIPSave);
        localSystemIPHLay->addSpacing(22);



        localSystemIPLabel->hide();
        pLineEditLocalIPAddr->hide();
        pBtnLocalIPSave->hide();



        QHBoxLayout *remoteSystemIPHLay = new QHBoxLayout();
        remoteSystemIPLabel = new QLabel();
        remoteSystemIPLabel->setFixedWidth(110);
        remoteSystemIPLabel->setText(tr("Remote IP")+":");
        remoteSystemIPLabel->setPalette(patext);

        pLineEdiRemoteIPAddr = new QLineEdit();
        pLineEdiRemoteIPAddr->setFixedWidth(160);
        pLineEdiRemoteIPAddr->setFixedHeight(35);
        pLineEdiRemoteIPAddr->adjustSize();
        pRemoteAddr = new MyIpAddrEdit(pLineEdiRemoteIPAddr);
        pRemoteAddr->ip_part1_->installEventFilter(this->parent()->parent());
        pRemoteAddr->ip_part2_->installEventFilter(this->parent()->parent());
        pRemoteAddr->ip_part3_->installEventFilter(this->parent()->parent());
        pRemoteAddr->ip_part4_->installEventFilter(this->parent()->parent());

        pBtnRemoteIPSave  = new QPushButton(this);
        pBtnRemoteIPSave->setText(tr("Save"));
        pBtnRemoteIPSave->setFixedHeight(35);

        remoteSystemIPHLay->addSpacing(40);
        remoteSystemIPHLay->addWidget(remoteSystemIPLabel);
        remoteSystemIPHLay->addWidget(pLineEdiRemoteIPAddr);
        remoteSystemIPHLay->addStretch();
        remoteSystemIPHLay->addWidget(pBtnRemoteIPSave);
        remoteSystemIPHLay->addSpacing(22);


        remoteSystemIPLabel->hide();
        pLineEdiRemoteIPAddr->hide();
        pBtnRemoteIPSave->hide();


        QHBoxLayout *remotePortHLay = new QHBoxLayout();
        pRemotePortLabel = new QLabel();
        pRemotePortLabel->setFixedWidth(110);
        pRemotePortLabel->setText(tr("Port")+":");
        pRemotePortLabel->setPalette(patext);

        pLineEdiRemotePort = new KeyviaSpinBox();
        pLineEdiRemotePort->setFixedWidth(40);
        pLineEdiRemotePort->installEventFilter((MainWindow *)pKeyviaMainWindow);
        pLineEdiRemotePort->setRange(0,65535);
        pLineEdiRemotePort->setAlignment(Qt::AlignCenter);
        pLineEdiRemotePort->setFixedWidth(90);

        pBtnRemotePortSave  = new QPushButton(this);
        pBtnRemotePortSave->setText(tr("Save"));
        pBtnRemotePortSave->setFixedHeight(35);


        remotePortHLay->addSpacing(40);
        remotePortHLay->addWidget(pRemotePortLabel);
        remotePortHLay->addWidget(pLineEdiRemotePort);
        remotePortHLay->addStretch();
        remotePortHLay->addWidget(pBtnRemotePortSave);
        remotePortHLay->addSpacing(22);


        pRemotePortLabel->hide();
        pLineEdiRemotePort->hide();
        pBtnRemotePortSave->hide();




#ifdef Q_OS_LINUX
    pBtnLinkTypeSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnLocalIPSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRemoteIPSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRemotePortSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else

    if(iColorStyle==1)
    {
        pBtnLinkTypeSave->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnLocalIPSave->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pBtnRemoteIPSave->setStyleSheet("QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnRemotePortSave->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
    }
    else
    {

        pBtnLinkTypeSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                   "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnLocalIPSave->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);"
                                            "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnRemoteIPSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                   "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnRemotePortSave->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);"
                                            "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    }

#endif






        pLocalAddr->ip_part1_->setText(QString::number(iLocalIPA));
        pLocalAddr->ip_part2_->setText(QString::number(iLocalIPB));
        pLocalAddr->ip_part3_->setText(QString::number(iLocalIPC));
        pLocalAddr->ip_part4_->setText(QString::number(iLocalIPD));

        pRemoteAddr->ip_part1_->setText(QString::number(iRemoteIPA));
        pRemoteAddr->ip_part2_->setText(QString::number(iRemoteIPB));
        pRemoteAddr->ip_part3_->setText(QString::number(iRemoteIPC));
        pRemoteAddr->ip_part4_->setText(QString::number(iRemoteIPD));

        pLineEdiRemotePort->setValue(iRemotePort);





    DeviceAddVLayout->addSpacing(40);
    DeviceAddVLayout->addLayout(ModbusMapVLay);
    DeviceAddVLayout->addSpacing(20);
    DeviceAddVLayout->addLayout(DeviceAddHLay);

    DeviceAddVLayout->addSpacing(20);
    DeviceAddVLayout->addLayout(LinkTypeHLay);
    DeviceAddVLayout->addSpacing(20);
    DeviceAddVLayout->addLayout(localSystemIPHLay);
    DeviceAddVLayout->addSpacing(20);
    DeviceAddVLayout->addLayout(remoteSystemIPHLay);
    DeviceAddVLayout->addSpacing(20);
    DeviceAddVLayout->addLayout(remotePortHLay);


    DeviceAddVLayout->addSpacing(20);
    DeviceAddVLayout->addLayout(pPbtnHBox);
    DeviceAddVLayout->addStretch();

    if((1)){
        pLinkTypeLabel->show();
        pLinkTypeSetCom->show();
        localSystemIPLabel->show();
        pLineEditLocalIPAddr->show();
        remoteSystemIPLabel->show();
        pLineEdiRemoteIPAddr->show();
        pRemotePortLabel->show();
        pLineEdiRemotePort->show();
        pBtnLinkTypeSave->show();
    }

    connect(pLinkTypeSetCom,SIGNAL(currentIndexChanged(int)),this,SLOT(LinkTypeSetComChanged(int)));
    pBtnAddSave->setDisabled(true);
    pLineEditAddress->setDisabled(true);
    connect(pBtnAddRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnDeveiceAddRefresh_clicked()));
    connect(pBtnAddSave ,SIGNAL(clicked()),this,SLOT(on_pBtnDeveiceAddSave_clicked()));
    connect(ModbusMapSaveButton ,SIGNAL(clicked()),this,SLOT(on_pBtnModbusMapSave_clicked()));
    connect(pBtnLinkTypeSave ,SIGNAL(clicked()),this,SLOT(pBtnLinkTypeSaveClicked()));
    pBtnAddRefresh->setHidden(true);

    pLinkTypeSetCom->setCurrentIndex(iLinkType);
    LinkTypeSetComChanged(iLinkType);
}


void  KeyviaCommunicationWidget::LinkTypeSetComChanged(int index)
{
    if(index==0)
    {
        localSystemIPLabel->hide();
        pLineEditLocalIPAddr->hide();
        remoteSystemIPLabel->hide();
        pLineEdiRemoteIPAddr->hide();
        pRemotePortLabel->hide();
        pLineEdiRemotePort->hide();
    }
    else if(index==1)
    {
        localSystemIPLabel->show();
        pLineEditLocalIPAddr->show();
        remoteSystemIPLabel->show();
        pLineEdiRemoteIPAddr->show();
        pRemotePortLabel->show();
        pLineEdiRemotePort->show();
    }


}

void  KeyviaCommunicationWidget::pBtnLinkTypeSaveClicked()
{
    iLinkType=pLinkTypeSetCom->currentIndex();

    iLocalIPA=pLocalAddr->ip_part1_->text().toShort();
    iLocalIPB=pLocalAddr->ip_part2_->text().toShort();
    iLocalIPC=pLocalAddr->ip_part3_->text().toShort();
    iLocalIPD=pLocalAddr->ip_part4_->text().toShort();

    iRemoteIPA=pRemoteAddr->ip_part1_->text().toShort();
    iRemoteIPB=pRemoteAddr->ip_part2_->text().toShort();
    iRemoteIPC=pRemoteAddr->ip_part3_->text().toShort();
    iRemoteIPD=pRemoteAddr->ip_part4_->text().toShort();

    iRemotePort=pLineEdiRemotePort->value();


    saveLCDini();

    QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Success! HMI Needs To Be Restarted,It Will Takes 30 Seconds at Most"), QMessageBox::Yes | QMessageBox::No, NULL);
    ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
    messagea->button(QMessageBox::Yes)->setText(tr("Now"));
    messagea->button(QMessageBox::No)->setText(tr("Later"));
    if(messagea->exec() != QMessageBox::Yes)
    {
        return;
    }

    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+84,0,"",0));

    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+84,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


    QCoreApplication::processEvents(QEventLoop::AllEvents, 2000);


    QProcess::execute("/usr/local/tslibtest/bin/ts_calibrate -s \"Restarting, please waiting for 30 seconds at most\" 1");

    QProcess::execute("killall -9 \"dcp3\"");
}


void  KeyviaCommunicationWidget::saveLCDini()
{
    QString filePath2 =  QDir::currentPath() + "/" +CONFIG_RELATIVE_PATH + "lcd.ini";
    QSettings   *lcdini2 = new QSettings(filePath2,QSettings::IniFormat);
    lcdini2->beginGroup("Lcd");
    lcdini2->setValue("BackLightLeave",iBackLightLeave);
    lcdini2->setValue("TimeBackLightOff",iTimeBackLightOff);
    lcdini2->setValue("TimeShowMimic",iTimeShowMimic);
    lcdini2->setValue("ColoStyle",iColorStyle);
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
    delete lcdini2;

    ((MainWindow*)(pKeyviaMainWindow))->syncfiles("config/lcd.ini");



}


/*********************************************************************************************
*函数名 : setupDeviceaddDataWidget
*函数功能描述 : 初始化Device Addr（V2版本为Others）页面数据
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
void  KeyviaCommunicationWidget::setupDeviceaddDataWidget()
{
    setTabOrder(comTabWidget->tabBar(),pBtnAddSave);

    setTabOrder(pBtnAddSave,pBtnAddRefresh);
    setTabOrder(pBtnAddRefresh,pLineEditAddress);
    setTabOrder(pLineEditAddress,comTabWidget->tabBar());
}
/*********************************************************************************************
*函数名 : setupSerialcfgWidget
*函数功能描述 : 创建Serial页面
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
void  KeyviaCommunicationWidget::setupSerialcfgWidget()
{
    //Serialcfg
    QVBoxLayout *SerialcfgVLayout = new QVBoxLayout();
    SerialcfgWidget->setLayout(SerialcfgVLayout);


    QHBoxLayout *LinkNumberHLay = new QHBoxLayout();
    QLabel *LinkNumberLabel = new QLabel();
    LinkNumberLabel->setFixedWidth(110);
    SerialLinkNumberCom = new QComboBox(this->parentWidget());

    LinkNumberLabel->setText(tr("Serial Port"));
    LinkNumberHLay->addSpacing(90);
    LinkNumberHLay->addWidget(LinkNumberLabel);
    LinkNumberHLay->addWidget(SerialLinkNumberCom);
    LinkNumberHLay->addSpacing(90);


    QHBoxLayout *ProtocolHLay = new QHBoxLayout();
    QLabel *ProtocolLabel = new QLabel();
    ProtocolLabel->setFixedWidth(110);
    SerialProtocolCom = new QComboBox(this->parentWidget());
    ProtocolLabel->setText(tr("Protocol"));
    ProtocolHLay->addSpacing(90);
    ProtocolHLay->addWidget(ProtocolLabel);
    ProtocolHLay->addWidget(SerialProtocolCom);
    ProtocolHLay->addSpacing(90);

    QHBoxLayout *DataBitsHLay = new QHBoxLayout();
    QLabel *DataBitsLabel = new QLabel();
    DataBitsLabel->setFixedWidth(110);
    SerialDataBitsCom = new QComboBox(this->parentWidget());
    DataBitsLabel->setText(tr("Data Bits"));
    DataBitsHLay->addSpacing(90);
    DataBitsHLay->addWidget(DataBitsLabel);
    DataBitsHLay->addWidget(SerialDataBitsCom);
    DataBitsHLay->addSpacing(90);

    QHBoxLayout *ParityHLay = new QHBoxLayout();
    QLabel *ParityLabel = new QLabel();
    ParityLabel->setFixedWidth(110);
    SerialParityCom = new QComboBox(this->parentWidget());
    ParityLabel->setText(tr("Parity"));
    ParityHLay->addSpacing(90);
    ParityHLay->addWidget(ParityLabel);
    ParityHLay->addWidget(SerialParityCom);
    ParityHLay->addSpacing(90);

    QHBoxLayout *StopBitsHLay = new QHBoxLayout();
    QLabel *StopBitsLabel = new QLabel();
    StopBitsLabel->setFixedWidth(110);
    SerialStopBitsCom = new QComboBox(this->parentWidget());
    StopBitsLabel->setText(tr("Stop Bits"));
    StopBitsHLay->addSpacing(90);
    StopBitsHLay->addWidget(StopBitsLabel);
    StopBitsHLay->addWidget(SerialStopBitsCom);
    StopBitsHLay->addSpacing(90);

    QHBoxLayout *BaudRateHLay = new QHBoxLayout();
    QLabel *BaudRateLabel = new QLabel();
    BaudRateLabel->setFixedWidth(110);
    SerialBaudRateCom = new QComboBox(this->parentWidget());
    BaudRateLabel->setText(tr("Baud Rate"));
    BaudRateHLay->addSpacing(90);
    BaudRateHLay->addWidget(BaudRateLabel);
    BaudRateHLay->addWidget(SerialBaudRateCom);
    BaudRateHLay->addSpacing(90);

//    if(iColorStyle==2)
    {
        QPalette patext;
        patext.setColor(QPalette::WindowText,Qt::white);
        LinkNumberLabel->setPalette(patext);
        ProtocolLabel->setPalette(patext);
        DataBitsLabel->setPalette(patext);
        ParityLabel->setPalette(patext);
        StopBitsLabel->setPalette(patext);
        BaudRateLabel->setPalette(patext);
    }



    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnSerialRefresh  = new QPushButton(this);
    pBtnSerialRefresh->setText(tr("Refresh"));
    pBtnSerialSave  = new QPushButton(this);
    pBtnSerialSave->setText(tr("Save"));
    pBtnSerialSave->setFixedHeight(40);

#ifdef Q_OS_LINUX
    pBtnSerialRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnSerialSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");  
#else
    if(iColorStyle==1)
    {
        pBtnSerialRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                         "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnSerialSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                      "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");

        SerialLinkNumberCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialProtocolCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialDataBitsCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialParityCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialStopBitsCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialBaudRateCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
    }
    else
    {
        pBtnSerialRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                      "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnSerialSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                   "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        SerialLinkNumberCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialProtocolCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialDataBitsCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialParityCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialStopBitsCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        SerialBaudRateCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
    }
#endif


    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnSerialRefresh);
    pPbtnHBox->addWidget(pBtnSerialSave);
    pPbtnHBox->addStretch();

    SerialcfgVLayout->addSpacing(60);
    SerialcfgVLayout->addStretch();
    SerialcfgVLayout->addLayout(LinkNumberHLay);
    SerialcfgVLayout->addSpacing(40);
    SerialcfgVLayout->addLayout(ProtocolHLay);
    SerialcfgVLayout->addSpacing(40);
    SerialcfgVLayout->addLayout(BaudRateHLay);
    SerialcfgVLayout->addSpacing(40);
    SerialcfgVLayout->addLayout(ParityHLay);
    SerialcfgVLayout->addSpacing(40);
    SerialcfgVLayout->addLayout(DataBitsHLay);
    SerialcfgVLayout->addSpacing(40);
    SerialcfgVLayout->addLayout(StopBitsHLay);
    SerialcfgVLayout->addSpacing(40);

    SerialcfgVLayout->addLayout(pPbtnHBox);
    SerialcfgVLayout->addStretch();

    connect(pBtnSerialRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnSerialRefresh_clicked()));
    connect(pBtnSerialSave ,SIGNAL(clicked()),this,SLOT(on_pBtnSerialSave_clicked()));
    connect(SerialLinkNumberCom,SIGNAL(currentIndexChanged(QString)),this,SLOT(on_SerialLinkNumberCom_changed(QString)));
    pBtnSerialRefresh->setHidden(true);

}
/*********************************************************************************************
*函数名 : setupSerialcfgDataWidget
*函数功能描述 : 初始化Serial页面数据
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
void  KeyviaCommunicationWidget::setupSerialcfgDataWidget()
{

    QPixmap imap(1,35);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    setTabOrder(SerialLinkNumberCom,SerialProtocolCom);
    setTabOrder(SerialProtocolCom,SerialBaudRateCom);
    setTabOrder(SerialBaudRateCom,SerialParityCom);
    setTabOrder(SerialParityCom,SerialDataBitsCom);
    setTabOrder(SerialDataBitsCom,SerialStopBitsCom);
    setTabOrder(SerialStopBitsCom,pBtnSerialRefresh);
    setTabOrder(pBtnSerialRefresh,pBtnSerialSave);
    setTabOrder(pBtnSerialSave,comTabWidget->tabBar());

    SerialCodemap.clear();

    SerialCodemap.insert(0x01,QString(tr("COM1")));
    SerialCodemap.insert(0x02,QString(tr("LCD COM")));

    QStringList linkNumbers;
    QMap<WORD,QString>::iterator i;
    SerialDatalist.clear();
    for ( i = SerialCodemap.begin(); i != SerialCodemap.end(); ++i )
    {
        linkNumbers  << i.value();
        struct TSerialPara data;
        data.wPortID = i.key();
        data.byDriver = 0;
        data.wFlag = 0;
        data.byBaud = 0;
        SerialDatalist.append(data);
    }
    linkNumbers << QString("NULL");
    SerialLinkNumberCom->clear();
    SerialLinkNumberCom->addItem(icon,linkNumbers[0]);
    SerialLinkNumberCom->addItem(icon,linkNumbers[1]);
    SerialLinkNumberCom->addItem(icon,linkNumbers[2]);
    SerialLinkNumberCom->setCurrentIndex(SerialLinkNumberCom->count()-1);
    SerialLinkNumberCom->setDisabled(true);
    SerialLinkNumberCom->setIconSize(QSize(1,35));

    SerialProtocolCom->clear();

    SerialProtocolCom->addItem(icon,strList_communication_protocal.at(0)); //"NULL"
    SerialProtocolCom->addItem(icon,strList_communication_protocal.at(1)); //"KF_Net"
    SerialProtocolCom->addItem(icon,strList_communication_protocal.at(2)); //"KF_Maint"
    SerialProtocolCom->addItem(icon,strList_communication_protocal.at(3)); //"SHELL"
    SerialProtocolCom->addItem(icon,strList_communication_protocal.at(4)); //"IEC103"
    SerialProtocolCom->addItem(icon,strList_communication_protocal.at(7)); //"Modbus-RTU"
    SerialProtocolCom->setDisabled(true);
    SerialProtocolCom->setIconSize(QSize(1,35));

    SerialDataBitsCom->clear();
    SerialDataBitsCom->addItem(icon,"8");
    SerialDataBitsCom->addItem(icon,"7");
    SerialDataBitsCom->addItem(icon,"6");
    SerialDataBitsCom->addItem(icon,"5");
    SerialDataBitsCom->setDisabled(true);
    SerialDataBitsCom->setIconSize(QSize(1,35));

    SerialParityCom->clear();
    SerialParityCom->addItem(icon,tr("None"));
    SerialParityCom->addItem(icon,tr("Even"));
    SerialParityCom->addItem(icon,tr("Odd"));
    SerialParityCom->setDisabled(true);
    SerialParityCom->setIconSize(QSize(1,35));

    SerialBaudRateCom->clear();
    SerialBaudRateCom->addItem(icon,tr("None"));
    SerialBaudRateCom->addItem(icon,"150");
    SerialBaudRateCom->addItem(icon,"300");
    SerialBaudRateCom->addItem(icon,"600");
    SerialBaudRateCom->addItem(icon,"1200");
    SerialBaudRateCom->addItem(icon,"2400");
    SerialBaudRateCom->addItem(icon,"4800");
    SerialBaudRateCom->addItem(icon,"9600");
    SerialBaudRateCom->addItem(icon,"19200");
    SerialBaudRateCom->addItem(icon,"38400");
    SerialBaudRateCom->addItem(icon,"57600");
    SerialBaudRateCom->addItem(icon,"115200");
    SerialBaudRateCom->setDisabled(true);
    SerialBaudRateCom->setIconSize(QSize(1,35));

    SerialStopBitsCom->clear();
    SerialStopBitsCom->addItem(icon,tr("1"));
    SerialStopBitsCom->addItem(icon,tr("2"));
    SerialStopBitsCom->setDisabled(true);
    SerialStopBitsCom->setIconSize(QSize(1,35));

    SerialLinkNumberCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                                     "QScrollBar:vertical {"
                                     "margin: 0px 0px 0px 0px;"
                                     "width: 40px;"
                                     "}");
    SerialProtocolCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                                   "QScrollBar:vertical {"
                                   "margin: 0px 0px 0px 0px;"
                                   "width: 40px;"
                                   "}");
    SerialBaudRateCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                                   "QScrollBar:vertical {"
                                   "margin: 0px 0px 0px 0px;"
                                   "width: 40px;"
                                   "}");
    SerialParityCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                                      "QScrollBar:vertical {"
                                      "margin: 0px 0px 0px 0px;"
                                      "width: 40px;"
                                      "}");
    SerialDataBitsCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                                                                                "QScrollBar:vertical {"
                                                                                "margin: 0px 0px 0px 0px;"
                                                                                "width: 40px;"
                                                                                "}");

    pBtnSerialSave->setDisabled(true);
}
/*********************************************************************************************
*函数名 : setupSNTPWidget
*函数功能描述 : 创建SNTP页面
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

void  KeyviaCommunicationWidget::setupFaultLocationWidget()
{

    memset(&FaultLocationData,0,sizeof(TFaultLocationPara));

    QVBoxLayout *FaultLocationVLayout = new QVBoxLayout();
    FaultLocationWidget->setLayout(FaultLocationVLayout);


    QHBoxLayout *FaultLocationModeHLay = new QHBoxLayout();
    QLabel *FaultLocationModeLabel = new QLabel();
    FaultLocationModeLabel->setFixedWidth(110);
    FaultLocationModeCom = new QComboBox(this->parentWidget());
    FaultLocationModeCom->setFixedWidth(160);
    FaultLocationModeLabel->setText(tr("Mode"));
    FaultLocationModeHLay->addSpacing(90);
    FaultLocationModeHLay->addWidget(FaultLocationModeLabel);
    FaultLocationModeHLay->addWidget(FaultLocationModeCom);
    FaultLocationModeHLay->addSpacing(90);

    QHBoxLayout *FaultLocationDeviceHLay = new QHBoxLayout();
    QLabel *FaultLocationDeviceLabel = new QLabel();
    FaultLocationDeviceLabel->setFixedWidth(110);
    FaultLocationDeviceCom = new QComboBox(this->parentWidget());
    FaultLocationDeviceCom->setFixedWidth(160);
    FaultLocationDeviceLabel->setText(tr("Device"));
    FaultLocationDeviceHLay->addSpacing(90);
    FaultLocationDeviceHLay->addWidget(FaultLocationDeviceLabel);
    FaultLocationDeviceHLay->addWidget(FaultLocationDeviceCom);
    FaultLocationDeviceHLay->addSpacing(90);


    QHBoxLayout *FaultLocationLocalPortHLay = new QHBoxLayout();
    QLabel *FaultLocationLocalPortLabel = new QLabel();
    FaultLocationLocalPortLabel->setFixedWidth(110);
    FaultLocationLocalPortLabel->setText(tr("Local Port"));
    pLineEditFaultLocationLocalPort = new KeyviaLineEdit();
    pLineEditFaultLocationLocalPort->setFixedWidth(160);
    pLineEditFaultLocationLocalPort->setFixedHeight(35);
    pLineEditFaultLocationLocalPort->adjustSize();
    pLineEditFaultLocationLocalPort->installEventFilter(this->parent()->parent());
    FaultLocationLocalPortHLay->addSpacing(90);
    FaultLocationLocalPortHLay->addWidget(FaultLocationLocalPortLabel);
    FaultLocationLocalPortHLay->addWidget(pLineEditFaultLocationLocalPort);
    FaultLocationLocalPortHLay->addSpacing(90);

    QHBoxLayout *FaultLocationRemotePortHLay = new QHBoxLayout();
    QLabel *FaultLocationRemotePortLabel = new QLabel();
    FaultLocationRemotePortLabel->setFixedWidth(110);
    FaultLocationRemotePortLabel->setText(tr("Remote Port"));
    pLineEditFaultLocationRemotePort = new KeyviaLineEdit();
    pLineEditFaultLocationRemotePort->setFixedWidth(160);
    pLineEditFaultLocationRemotePort->setFixedHeight(35);
    pLineEditFaultLocationRemotePort->adjustSize();
    pLineEditFaultLocationRemotePort->installEventFilter(this->parent()->parent());
    FaultLocationRemotePortHLay->addSpacing(90);
    FaultLocationRemotePortHLay->addWidget(FaultLocationRemotePortLabel);
    FaultLocationRemotePortHLay->addWidget(pLineEditFaultLocationRemotePort);
    FaultLocationRemotePortHLay->addSpacing(90);


    QHBoxLayout *FaultLocationMasterIPHLay = new QHBoxLayout();
    QLabel *MasterIPLabel = new QLabel();
    MasterIPLabel->setFixedWidth(110);
    MasterIPLabel->setText(tr("Primary IP"));
    pLineEditMasterIPAddr = new QLineEdit();
    pLineEditMasterIPAddr->setFixedWidth(160);
    pLineEditMasterIPAddr->setFixedHeight(35);
    pLineEditMasterIPAddr->adjustSize();
    pMasterIPAddr = new MyIpAddrEdit(pLineEditMasterIPAddr);
    pMasterIPAddr->ip_part1_->installEventFilter(this->parent()->parent());
    pMasterIPAddr->ip_part2_->installEventFilter(this->parent()->parent());
    pMasterIPAddr->ip_part3_->installEventFilter(this->parent()->parent());
    pMasterIPAddr->ip_part4_->installEventFilter(this->parent()->parent());
    FaultLocationMasterIPHLay->addSpacing(90);
    FaultLocationMasterIPHLay->addWidget(MasterIPLabel);
    FaultLocationMasterIPHLay->addWidget(pLineEditMasterIPAddr);
    FaultLocationMasterIPHLay->addSpacing(90);


    QHBoxLayout *FaultLocationMasterMaskHLay = new QHBoxLayout();
    QLabel *MasterMaskLabel = new QLabel();
    MasterMaskLabel->setFixedWidth(110);
    MasterMaskLabel->setText(tr("Primary Mask"));
    pLineEditMasterMaskAddr = new QLineEdit();
    pLineEditMasterMaskAddr->setFixedWidth(160);
    pLineEditMasterMaskAddr->setFixedHeight(35);
    pLineEditMasterMaskAddr->adjustSize();
    pMasterMaskAddr = new MyIpAddrEdit(pLineEditMasterMaskAddr);
    pMasterMaskAddr->ip_part1_->installEventFilter(this->parent()->parent());
    pMasterMaskAddr->ip_part2_->installEventFilter(this->parent()->parent());
    pMasterMaskAddr->ip_part3_->installEventFilter(this->parent()->parent());
    pMasterMaskAddr->ip_part4_->installEventFilter(this->parent()->parent());
    FaultLocationMasterMaskHLay->addSpacing(90);
    FaultLocationMasterMaskHLay->addWidget(MasterMaskLabel);
    FaultLocationMasterMaskHLay->addWidget(pLineEditMasterMaskAddr);
    FaultLocationMasterMaskHLay->addSpacing(90);


    QHBoxLayout *FaultLocationRouteHLay = new QHBoxLayout();
    QLabel *FaultLocationRouteLabel = new QLabel();
    FaultLocationRouteLabel->setFixedWidth(110);
    FaultLocationRouteCom = new QComboBox(this->parentWidget());
    FaultLocationRouteCom->setFixedWidth(160);
    FaultLocationRouteLabel->setText(tr("Route"));
    FaultLocationRouteHLay->addSpacing(90);
    FaultLocationRouteHLay->addWidget(FaultLocationRouteLabel);
    FaultLocationRouteHLay->addWidget(FaultLocationRouteCom);
    FaultLocationRouteHLay->addSpacing(90);


    QHBoxLayout *FaultLocationNetHLay = new QHBoxLayout();
    QLabel *FaultLocationNetLabel = new QLabel();
    FaultLocationNetLabel->setFixedWidth(110);
    FaultLocationNetCom = new QComboBox(this->parentWidget());
    FaultLocationNetCom->setFixedWidth(160);
    FaultLocationNetLabel->setText(tr("Nework"));
    FaultLocationNetHLay->addSpacing(90);
    FaultLocationNetHLay->addWidget(FaultLocationNetLabel);
    FaultLocationNetHLay->addWidget(FaultLocationNetCom);
    FaultLocationNetHLay->addSpacing(90);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnFaultLocationSave  = new QPushButton(this);
    pBtnFaultLocationSave->setText(tr("Save"));
    pBtnFaultLocationSave->setFixedHeight(40);


    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnFaultLocationSave);
    pPbtnHBox->addStretch();


//    if(iColorStyle==2)
    {
        QPalette patext;
        patext.setColor(QPalette::WindowText,Qt::white);

        FaultLocationDeviceLabel->setPalette(patext);
        FaultLocationModeLabel->setPalette(patext);
        FaultLocationLocalPortLabel->setPalette(patext);
        FaultLocationRemotePortLabel->setPalette(patext);
        MasterIPLabel->setPalette(patext);
        MasterMaskLabel->setPalette(patext);
        FaultLocationRouteLabel->setPalette(patext);
        FaultLocationNetLabel->setPalette(patext);
    }


#ifdef Q_OS_LINUX
     pBtnFaultLocationSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else

        pBtnFaultLocationSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                    "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        FaultLocationModeCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        FaultLocationDeviceCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        FaultLocationRouteCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        FaultLocationNetCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditMasterIPAddr->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditMasterMaskAddr->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");

        pLineEditFaultLocationLocalPort->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditFaultLocationRemotePort->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");

#endif


    FaultLocationVLayout->addSpacing(60);
    FaultLocationVLayout->addStretch();
    FaultLocationVLayout->addLayout(FaultLocationModeHLay);
    FaultLocationVLayout->addSpacing(40);
    FaultLocationVLayout->addLayout(FaultLocationDeviceHLay);
    FaultLocationVLayout->addSpacing(40);
    FaultLocationVLayout->addLayout(FaultLocationLocalPortHLay);
    FaultLocationVLayout->addSpacing(40);
    FaultLocationVLayout->addLayout(FaultLocationRemotePortHLay);
    FaultLocationVLayout->addSpacing(40);
    FaultLocationVLayout->addLayout(FaultLocationMasterIPHLay);
    FaultLocationVLayout->addSpacing(40);
    FaultLocationVLayout->addLayout(FaultLocationMasterMaskHLay);
    FaultLocationVLayout->addSpacing(40);
    FaultLocationVLayout->addLayout(FaultLocationRouteHLay);
    FaultLocationVLayout->addSpacing(40);
    FaultLocationVLayout->addLayout(FaultLocationNetHLay);
    FaultLocationVLayout->addSpacing(40);
    FaultLocationVLayout->addLayout(pPbtnHBox);
    FaultLocationVLayout->addSpacing(40);


    FaultLocationModeCom->setEnabled(false);
    FaultLocationDeviceCom->setEnabled(false);
    pLineEditFaultLocationLocalPort->setEnabled(false);
    pLineEditFaultLocationRemotePort->setEnabled(false);
    pMasterIPAddr->setEnabled(false);
    pMasterMaskAddr->setEnabled(false);
    FaultLocationRouteCom->setEnabled(false);
    FaultLocationNetCom->setEnabled(false);
    pBtnFaultLocationSave->setEnabled(false);



    pLineEditFaultLocationLocalPort->setObjectName("SkipInput");
    pLineEditFaultLocationRemotePort->setObjectName("SkipInput");
    pMasterIPAddr->ip_part1_->setObjectName("SkipInput");
    pMasterIPAddr->ip_part2_->setObjectName("SkipInput");
    pMasterIPAddr->ip_part3_->setObjectName("SkipInput");
    pMasterIPAddr->ip_part4_->setObjectName("SkipInput");

    pMasterMaskAddr->ip_part1_->setObjectName("SkipInput");
    pMasterMaskAddr->ip_part2_->setObjectName("SkipInput");
    pMasterMaskAddr->ip_part3_->setObjectName("SkipInput");
    pMasterMaskAddr->ip_part4_->setObjectName("SkipInput");




    bGetFaultLocationInCurrentPage=false;


}

void  KeyviaCommunicationWidget::FaultLocationCommRefresh()
{

    int currentIndex=FaultLocationDeviceCom->currentIndex();

    if(currentIndex==0)
    {
 //先保存子所C的参数
        if(bPreFaultLocationReset)
        {
        FaultLocationData.bMode=FaultLocationModeCom->currentIndex();
        FaultLocationData.wLocalPortC=pLineEditFaultLocationLocalPort->text().toInt();
        FaultLocationData.wRemotePortC=pLineEditFaultLocationRemotePort->text().toInt();

        MyIpAddrEdit *ipEdittemp;

        ipEdittemp = pMasterIPAddr;
        FaultLocationData.bIP4C=ipEdittemp->ip_part4_->text().toShort();
        FaultLocationData.bIP3C=ipEdittemp->ip_part3_->text().toShort();
        FaultLocationData.bIP2C=ipEdittemp->ip_part2_->text().toShort();
        FaultLocationData.bIP1C=ipEdittemp->ip_part1_->text().toShort();

        ipEdittemp = pMasterMaskAddr;
        FaultLocationData.bMask4C=ipEdittemp->ip_part4_->text().toShort();
        FaultLocationData.bMask3C=ipEdittemp->ip_part3_->text().toShort();
        FaultLocationData.bMask2C=ipEdittemp->ip_part2_->text().toShort();
        FaultLocationData.bMask1C=ipEdittemp->ip_part1_->text().toShort();

        FaultLocationData.bRoteC=FaultLocationRouteCom->currentIndex();
        FaultLocationData.bNetC=FaultLocationNetCom->currentIndex();
        }
 //然后显示出子所B的参数

        WORD FaultLocationMode=FaultLocationData.bMode;
        FaultLocationModeCom->setCurrentIndex(FaultLocationMode);

        WORD wLocalPort = FaultLocationData.wLocalPortB;
        pLineEditFaultLocationLocalPort->setText(QString::number(wLocalPort));
        WORD wRemotelPort = FaultLocationData.wRemotePortB;
        pLineEditFaultLocationRemotePort->setText(QString::number(wRemotelPort));


        MyIpAddrEdit *ipEdittemp;

        ipEdittemp = pMasterIPAddr;
        ipEdittemp->ip_part4_->setText(QString::number(FaultLocationData.bIP4B));
        ipEdittemp->ip_part3_->setText(QString::number(FaultLocationData.bIP3B));
        ipEdittemp->ip_part2_->setText(QString::number(FaultLocationData.bIP2B));
        ipEdittemp->ip_part1_->setText(QString::number(FaultLocationData.bIP1B));

        ipEdittemp = pMasterMaskAddr;
        ipEdittemp->ip_part4_->setText(QString::number(FaultLocationData.bMask4B));
        ipEdittemp->ip_part3_->setText(QString::number(FaultLocationData.bMask3B));
        ipEdittemp->ip_part2_->setText(QString::number(FaultLocationData.bMask2B));
        ipEdittemp->ip_part1_->setText(QString::number(FaultLocationData.bMask1B));

        WORD FaultLocationRoute=FaultLocationData.bRoteB;
        FaultLocationRouteCom->setCurrentIndex(FaultLocationRoute);
        WORD FaultLocationNet=FaultLocationData.bNetB;
        FaultLocationNetCom->setCurrentIndex(FaultLocationNet);

    }
    else
    {

        //先保存子所B的参数
        if(bPreFaultLocationReset)
        {
            FaultLocationData.bMode=FaultLocationModeCom->currentIndex();
            FaultLocationData.wLocalPortB=pLineEditFaultLocationLocalPort->text().toInt();
            FaultLocationData.wRemotePortB=pLineEditFaultLocationRemotePort->text().toInt();

            MyIpAddrEdit *ipEdittemp;

            ipEdittemp = pMasterIPAddr;
            FaultLocationData.bIP4B=ipEdittemp->ip_part4_->text().toShort();
            FaultLocationData.bIP3B=ipEdittemp->ip_part3_->text().toShort();
            FaultLocationData.bIP2B=ipEdittemp->ip_part2_->text().toShort();
            FaultLocationData.bIP1B=ipEdittemp->ip_part1_->text().toShort();

            ipEdittemp = pMasterMaskAddr;
            FaultLocationData.bMask4B=ipEdittemp->ip_part4_->text().toShort();
            FaultLocationData.bMask3B=ipEdittemp->ip_part3_->text().toShort();
            FaultLocationData.bMask2B=ipEdittemp->ip_part2_->text().toShort();
            FaultLocationData.bMask1B=ipEdittemp->ip_part1_->text().toShort();

            FaultLocationData.bRoteB=FaultLocationRouteCom->currentIndex();
            FaultLocationData.bNetB=FaultLocationNetCom->currentIndex();
        }
        //然后显示出子所C的参数

        WORD FaultLocationMode=FaultLocationData.bMode;
        FaultLocationModeCom->setCurrentIndex(FaultLocationMode);

        WORD wLocalPort = FaultLocationData.wLocalPortC;
        pLineEditFaultLocationLocalPort->setText(QString::number(wLocalPort));
        WORD wRemotelPort = FaultLocationData.wRemotePortC;
        pLineEditFaultLocationRemotePort->setText(QString::number(wRemotelPort));


        MyIpAddrEdit *ipEdittemp;

        ipEdittemp = pMasterIPAddr;
        ipEdittemp->ip_part4_->setText(QString::number(FaultLocationData.bIP4C));
        ipEdittemp->ip_part3_->setText(QString::number(FaultLocationData.bIP3C));
        ipEdittemp->ip_part2_->setText(QString::number(FaultLocationData.bIP2C));
        ipEdittemp->ip_part1_->setText(QString::number(FaultLocationData.bIP1C));

        ipEdittemp = pMasterMaskAddr;
        ipEdittemp->ip_part4_->setText(QString::number(FaultLocationData.bMask4C));
        ipEdittemp->ip_part3_->setText(QString::number(FaultLocationData.bMask3C));
        ipEdittemp->ip_part2_->setText(QString::number(FaultLocationData.bMask2C));
        ipEdittemp->ip_part1_->setText(QString::number(FaultLocationData.bMask1C));

        WORD FaultLocationRoute=FaultLocationData.bRoteC;
        FaultLocationRouteCom->setCurrentIndex(FaultLocationRoute);
        WORD FaultLocationNet=FaultLocationData.bNetC;
        FaultLocationNetCom->setCurrentIndex(FaultLocationNet);

    }

    bPreFaultLocationReset=true;

    if(FaultLocationModeCom->count()==4)
       FaultLocationModeCom->removeItem((FaultLocationModeCom->count()-1));

    if(FaultLocationDeviceCom->count()==3)
       FaultLocationDeviceCom->removeItem((FaultLocationDeviceCom->count()-1));

    if(FaultLocationRouteCom->count()==3)
       FaultLocationRouteCom->removeItem((FaultLocationRouteCom->count()-1));

    if(FaultLocationNetCom->count()==4)
       FaultLocationNetCom->removeItem((FaultLocationNetCom->count()-1));



}

void  KeyviaCommunicationWidget::setupFaultLocationDataWidget()
{

    QPixmap imap(1,35);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    FaultLocationModeCom->setIconSize(QSize(1,35));
    FaultLocationModeCom->addItem(icon,tr("Invalid"));
    FaultLocationModeCom->addItem(icon,tr("DCP FL"));
    FaultLocationModeCom->addItem(icon,tr("GOOSE"));
    FaultLocationModeCom->addItem(icon,tr("NULL"));
    FaultLocationModeCom->setCurrentIndex(3);

    FaultLocationDeviceCom->setIconSize(QSize(1,35));
    FaultLocationDeviceCom->addItem(icon,tr("Sub")+"1");
    FaultLocationDeviceCom->addItem(icon,tr("Sub")+"2");
    FaultLocationDeviceCom->addItem(icon,tr("NULL"));
    FaultLocationDeviceCom->setCurrentIndex(2);


    FaultLocationRouteCom->setIconSize(QSize(1,35));
    FaultLocationRouteCom->addItem(icon,tr("Invalid"));
    FaultLocationRouteCom->addItem(icon,tr("Valid"));
    FaultLocationRouteCom->addItem(icon,tr("NULL"));
    FaultLocationRouteCom->setCurrentIndex(2);

    FaultLocationNetCom->setIconSize(QSize(1,35));
    FaultLocationNetCom->addItem(icon,tr("Net")+"1");
    FaultLocationNetCom->addItem(icon,tr("Net")+"2");
    FaultLocationNetCom->addItem(icon,tr("Net")+"3");
    FaultLocationNetCom->addItem(icon,tr("NULL"));
    FaultLocationNetCom->setCurrentIndex(3);


    FaultLocationModeCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");
    FaultLocationDeviceCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");
    FaultLocationRouteCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");
    FaultLocationNetCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");


    connect(FaultLocationDeviceCom,SIGNAL(currentIndexChanged(int)),this,SLOT(FaultLocationCommRefresh()));
    connect(pBtnFaultLocationSave,SIGNAL(clicked(bool)),this,SLOT(on_pBtnFaultLocationSave_clicked()));


    setTabOrder(FaultLocationModeCom,FaultLocationDeviceCom);
    setTabOrder(FaultLocationDeviceCom,pLineEditFaultLocationLocalPort);
    setTabOrder(pLineEditFaultLocationLocalPort,pLineEditFaultLocationRemotePort);
    setTabOrder(pLineEditFaultLocationRemotePort,pLineEditMasterIPAddr);

    setTabOrder(pLineEditMasterIPAddr,pMasterIPAddr->ip_part1_);
    setTabOrder(pMasterIPAddr->ip_part1_,pMasterIPAddr->ip_part2_);
    setTabOrder(pMasterIPAddr->ip_part2_,pMasterIPAddr->ip_part3_);
    setTabOrder(pMasterIPAddr->ip_part3_,pMasterIPAddr->ip_part4_);
    setTabOrder(pMasterIPAddr->ip_part4_,pLineEditMasterMaskAddr);

    setTabOrder(pLineEditMasterMaskAddr,pMasterMaskAddr->ip_part1_);
    setTabOrder(pMasterMaskAddr->ip_part1_,pMasterMaskAddr->ip_part2_);
    setTabOrder(pMasterMaskAddr->ip_part2_,pMasterMaskAddr->ip_part3_);
    setTabOrder(pMasterMaskAddr->ip_part3_,pMasterMaskAddr->ip_part4_);
    setTabOrder(pMasterMaskAddr->ip_part4_,FaultLocationRouteCom);
    setTabOrder(FaultLocationRouteCom,FaultLocationNetCom);
    setTabOrder(FaultLocationNetCom,pBtnFaultLocationSave);

    setTabOrder(pBtnFaultLocationSave,comTabWidget->tabBar());

}
void  KeyviaCommunicationWidget::setupOAMWidget()
{
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]=="V1")
        return;

    if(iMPUVersion<0xffffff)
        return;

    QVBoxLayout *OAMVLayout = new QVBoxLayout();
    OAMWidget->setLayout(OAMVLayout);

    QHBoxLayout *OAMenableHLay = new QHBoxLayout();
    QLabel *OAMEnablePreLabel = new QLabel();
    OAMEnablePreLabel->setFixedWidth(110);
    OAMEnablePreLabel->setText(tr("OAM Enable")+":");

    OAMenableCheckBox = new QCheckBox(this->parentWidget());
    OAMenableCheckBox->setFixedSize(40,40);


    QString checked;
    QString unchecked;
    if(iColorStyle==1)
    {
        checked = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/QtFrame/clickBox4_checked.png");
        unchecked = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/QtFrame/clickBox4_unchecked.png");
    }
    else
    {
        checked = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("/QtFrame/clickBox4_checked.png");
        unchecked = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("/QtFrame/clickBox4_unchecked.png");
    }

    QString clickStyle;
    if(iColorStyle==1)
    {
    clickStyle = QString("QCheckBox::indicator {width: 40px; height: 40px; } ")
            + "QCheckBox:focus{background-color:rgb(85,170,255);}"
//            + "QCheckBox{ background:transparent} "
            + "QCheckBox::indicator:checked{border-image:url("+checked+")} "
            + "QCheckBox::indicator:unchecked{border-image:url("+unchecked+")} ";
    }
    else
    {
      clickStyle = QString("QCheckBox::indicator {width: 40px; height: 40px; } ")
                + "QCheckBox:focus{background-color:rgb(85,170,255);}"
//                + "QCheckBox{ background:transparent} "
                + "QCheckBox::indicator:checked{border-image:url("+checked+")} "
                + "QCheckBox::indicator:unchecked{border-image:url("+unchecked+")} "
                + "QCheckBox{background-color: rgb(255, 255, 255);}";

    }

    OAMenableCheckBox->setStyleSheet(clickStyle);


    OAMenableHLay->addSpacing(90);
    OAMenableHLay->addWidget(OAMEnablePreLabel);
    OAMenableHLay->addWidget(OAMenableCheckBox);
    OAMenableHLay->addSpacing(90);
    OAMenableHLay->addStretch();


    QHBoxLayout *AOMPIP1HLay = new QHBoxLayout();
    QLabel *OAMPIP1Label = new QLabel();
    OAMPIP1Label->setFixedWidth(135);
    OAMPIP1Label->setText(tr("Primary Server")+":");
    pLineEditOAPPIPIPAddr = new QLineEdit();
    pLineEditOAPPIPIPAddr->setFixedWidth(170);
    pLineEditOAPPIPIPAddr->setFixedHeight(35);
    pLineEditOAPPIPIPAddr->adjustSize();
    pOAMPIPAddr = new MyIpAddrEdit(pLineEditOAPPIPIPAddr);
    pOAMPIPAddr->ip_part1_->installEventFilter(this->parent()->parent());
    pOAMPIPAddr->ip_part2_->installEventFilter(this->parent()->parent());
    pOAMPIPAddr->ip_part3_->installEventFilter(this->parent()->parent());
    pOAMPIPAddr->ip_part4_->installEventFilter(this->parent()->parent());
    AOMPIP1HLay->addSpacing(90);
    AOMPIP1HLay->addWidget(OAMPIP1Label);
    AOMPIP1HLay->addWidget(pLineEditOAPPIPIPAddr);
    AOMPIP1HLay->addSpacing(90);

    QHBoxLayout *AOMSIP1HLay = new QHBoxLayout();
    QLabel *OAMSIP2Label = new QLabel();
    OAMSIP2Label->setFixedWidth(135);
    OAMSIP2Label->setText(tr("Backup Server‌")+":");
    pLineEditOAPSIPIPAddr = new QLineEdit();
    pLineEditOAPSIPIPAddr->setFixedWidth(170);
    pLineEditOAPSIPIPAddr->setFixedHeight(35);
    pLineEditOAPSIPIPAddr->adjustSize();
    pOAMSIPAddr = new MyIpAddrEdit(pLineEditOAPSIPIPAddr);
    pOAMSIPAddr->ip_part1_->installEventFilter(this->parent()->parent());
    pOAMSIPAddr->ip_part2_->installEventFilter(this->parent()->parent());
    pOAMSIPAddr->ip_part3_->installEventFilter(this->parent()->parent());
    pOAMSIPAddr->ip_part4_->installEventFilter(this->parent()->parent());
    AOMSIP1HLay->addSpacing(90);
    AOMSIP1HLay->addWidget(OAMSIP2Label);
    AOMSIP1HLay->addWidget(pLineEditOAPSIPIPAddr);
    AOMSIP1HLay->addSpacing(90);


    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnOAMRefresh  = new QPushButton(this);
    pBtnOAMRefresh->setText(tr("Refresh"));
    pBtnOAMSave  = new QPushButton(this);
    pBtnOAMSave->setText(tr("Save"));
    pBtnOAMSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
     pBtnOAMRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
     pBtnOAMSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else

    if(iColorStyle==1)
    {
        pBtnOAMRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                       "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnOAMSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                    "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");

        pLineEditOAPPIPIPAddr->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditOAPSIPIPAddr->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");

    }
    else
    {
        pBtnOAMRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                      "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnOAMSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                   "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pLineEditOAPPIPIPAddr->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditOAPSIPIPAddr->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
    }
#endif


    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnOAMRefresh);
    pPbtnHBox->addWidget(pBtnOAMSave);
    pPbtnHBox->addStretch();

    OAMVLayout->addSpacing(60);
    OAMVLayout->addStretch();
    OAMVLayout->addLayout(OAMenableHLay);
    OAMVLayout->addSpacing(40);
    OAMVLayout->addLayout(AOMPIP1HLay);
    OAMVLayout->addSpacing(40);
    OAMVLayout->addLayout(AOMSIP1HLay);
    OAMVLayout->addStretch();
    OAMVLayout->addLayout(pPbtnHBox);
    OAMVLayout->addSpacing(40);


    {
        QPalette patext;
        patext.setColor(QPalette::WindowText,Qt::white);
        OAMEnablePreLabel->setPalette(patext);
        OAMPIP1Label->setPalette(patext);
        OAMSIP2Label->setPalette(patext);
    }

    connect(pBtnOAMRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnOAMRefresh_clicked()));
    connect(pBtnOAMSave ,SIGNAL(clicked()),this,SLOT(on_pBtnOAMSave_clicked()));
    pBtnOAMRefresh->setHidden(true);


    setTabOrder(OAMenableCheckBox,pLineEditOAPPIPIPAddr);

    setTabOrder(pLineEditOAPPIPIPAddr,pOAMPIPAddr->ip_part1_);
    setTabOrder(pOAMPIPAddr->ip_part1_,pOAMPIPAddr->ip_part2_);
    setTabOrder(pOAMPIPAddr->ip_part2_,pOAMPIPAddr->ip_part3_);
    setTabOrder(pOAMPIPAddr->ip_part3_,pOAMPIPAddr->ip_part4_);
    setTabOrder(pOAMPIPAddr->ip_part4_,pLineEditOAPSIPIPAddr);

    setTabOrder(pLineEditOAPSIPIPAddr,pOAMSIPAddr->ip_part1_);
    setTabOrder(pOAMSIPAddr->ip_part1_,pOAMSIPAddr->ip_part2_);
    setTabOrder(pOAMSIPAddr->ip_part2_,pOAMSIPAddr->ip_part3_);
    setTabOrder(pOAMSIPAddr->ip_part3_,pOAMSIPAddr->ip_part4_);
    setTabOrder(pOAMSIPAddr->ip_part4_,pBtnOAMSave);
    setTabOrder(pBtnOAMSave,OAMenableCheckBox);

}

void  KeyviaCommunicationWidget::setupSNTPWidget()
{

    //Ecfg
    QVBoxLayout *SNTPVLayout = new QVBoxLayout();
    SNTPWidget->setLayout(SNTPVLayout);

    QHBoxLayout *SNTPModeHLay = new QHBoxLayout();
    QLabel *SNTPModeLabel = new QLabel();
    SNTPModeLabel->setFixedWidth(110);
    SNTPModeCom = new QComboBox(this->parentWidget());
    SNTPModeCom->setFixedWidth(160);

    SNTPModeLabel->setText(tr("TimeSyn Mode"));
    SNTPModeHLay->addSpacing(90);
    SNTPModeHLay->addWidget(SNTPModeLabel);
    SNTPModeHLay->addWidget(SNTPModeCom);
    SNTPModeHLay->addSpacing(90);


    QHBoxLayout *SNTPIP1HLay = new QHBoxLayout();
    QLabel *SNTPIP1Label = new QLabel();
    SNTPIP1Label->setFixedWidth(110);
    SNTPIP1Label->setText(tr("Server 1 IP"));
    pLineEditSNTPIPIPAddr1 = new QLineEdit();
    pLineEditSNTPIPIPAddr1->setFixedWidth(160);
    pLineEditSNTPIPIPAddr1->setFixedHeight(35);
    pLineEditSNTPIPIPAddr1->adjustSize();
    pSNTPIPAddr1 = new MyIpAddrEdit(pLineEditSNTPIPIPAddr1);
    pSNTPIPAddr1->ip_part1_->installEventFilter(this->parent()->parent());
    pSNTPIPAddr1->ip_part2_->installEventFilter(this->parent()->parent());
    pSNTPIPAddr1->ip_part3_->installEventFilter(this->parent()->parent());
    pSNTPIPAddr1->ip_part4_->installEventFilter(this->parent()->parent());
    SNTPIP1HLay->addSpacing(90);
    SNTPIP1HLay->addWidget(SNTPIP1Label);
    SNTPIP1HLay->addWidget(pLineEditSNTPIPIPAddr1);
    SNTPIP1HLay->addSpacing(90);

    QHBoxLayout *SNTPIP2HLay = new QHBoxLayout();
    QLabel *SNTPIP2Label = new QLabel();
    SNTPIP2Label->setFixedWidth(110);
    SNTPIP2Label->setText(tr("Server 2 IP"));
    pLineEditSNTPIPIPAddr2 = new QLineEdit();
    pLineEditSNTPIPIPAddr2->setFixedWidth(160);
    pLineEditSNTPIPIPAddr2->setFixedHeight(35);
    pLineEditSNTPIPIPAddr2->adjustSize();
    pSNTPIPAddr2 = new MyIpAddrEdit(pLineEditSNTPIPIPAddr2);
    pSNTPIPAddr2->ip_part1_->installEventFilter(this->parent()->parent());
    pSNTPIPAddr2->ip_part2_->installEventFilter(this->parent()->parent());
    pSNTPIPAddr2->ip_part3_->installEventFilter(this->parent()->parent());
    pSNTPIPAddr2->ip_part4_->installEventFilter(this->parent()->parent());
    SNTPIP2HLay->addSpacing(90);
    SNTPIP2HLay->addWidget(SNTPIP2Label);
    SNTPIP2HLay->addWidget(pLineEditSNTPIPIPAddr2);
    SNTPIP2HLay->addSpacing(90);

    QHBoxLayout *SNTPIP3HLay = new QHBoxLayout();
    QLabel *SNTPIP3Label = new QLabel();
    SNTPIP3Label->setFixedWidth(110);
    SNTPIP3Label->setText(tr("Server 3 IP"));
    pLineEditSNTPIPIPAddr3 = new QLineEdit();
    pLineEditSNTPIPIPAddr3->setFixedWidth(160);
    pLineEditSNTPIPIPAddr3->setFixedHeight(35);
    pLineEditSNTPIPIPAddr3->adjustSize();
    pSNTPIPAddr3 = new MyIpAddrEdit(pLineEditSNTPIPIPAddr3);
    pSNTPIPAddr3->ip_part1_->installEventFilter(this->parent()->parent());
    pSNTPIPAddr3->ip_part2_->installEventFilter(this->parent()->parent());
    pSNTPIPAddr3->ip_part3_->installEventFilter(this->parent()->parent());
    pSNTPIPAddr3->ip_part4_->installEventFilter(this->parent()->parent());
    SNTPIP3HLay->addSpacing(90);
    SNTPIP3HLay->addWidget(SNTPIP3Label);
    SNTPIP3HLay->addWidget(pLineEditSNTPIPIPAddr3);
    SNTPIP3HLay->addSpacing(90);

    QHBoxLayout *SNTPPORTHLay = new QHBoxLayout();
    QLabel *SNTPPORTLabel = new QLabel();
    SNTPPORTLabel->setFixedWidth(110);
    SNTPPORTLabel->setText(tr("Channel Num"));
    pLineEditSNTPIPPort = new KeyviaLineEdit();
    pLineEditSNTPIPPort->setFixedWidth(160);
    pLineEditSNTPIPPort->setFixedHeight(35);
    pLineEditSNTPIPPort->adjustSize();
    pLineEditSNTPIPPort->installEventFilter(this->parent()->parent());
    SNTPPORTHLay->addSpacing(90);
    SNTPPORTHLay->addWidget(SNTPPORTLabel);
    SNTPPORTHLay->addWidget(pLineEditSNTPIPPort);
    SNTPPORTHLay->addSpacing(90);

    QHBoxLayout *SNTPTIMEINTERVALHLay = new QHBoxLayout();
    QLabel *SNTPTIMEINTERVALLabel = new QLabel();
    SNTPTIMEINTERVALLabel->setFixedWidth(110);
    SNTPTIMEINTERVALLabel->setText(tr("Interval"));
    pLineEditSNTPTimeinterval = new KeyviaLineEdit();
    pLineEditSNTPTimeinterval->setFixedWidth(160);
    pLineEditSNTPTimeinterval->setFixedHeight(35);
    pLineEditSNTPTimeinterval->adjustSize();
    pLineEditSNTPTimeinterval->installEventFilter(this->parent()->parent());
    SNTPTIMEINTERVALHLay->addSpacing(90);
    SNTPTIMEINTERVALHLay->addWidget(SNTPTIMEINTERVALLabel);
    SNTPTIMEINTERVALHLay->addWidget(pLineEditSNTPTimeinterval);
    SNTPTIMEINTERVALHLay->addSpacing(90);

//    if(iColorStyle==2)
    {
        QPalette patext;
        patext.setColor(QPalette::WindowText,Qt::white);
        SNTPModeLabel->setPalette(patext);
        SNTPIP1Label->setPalette(patext);
        SNTPIP2Label->setPalette(patext);
        SNTPIP3Label->setPalette(patext);
        SNTPPORTLabel->setPalette(patext);
        SNTPTIMEINTERVALLabel->setPalette(patext);
    }


    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnSNTPRefresh  = new QPushButton(this);
    pBtnSNTPRefresh->setText(tr("Refresh"));
    pBtnSNTPSave  = new QPushButton(this);
    pBtnSNTPSave->setText(tr("Save"));
    pBtnSNTPSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
     pBtnSNTPRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
     pBtnSNTPSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else

    if(iColorStyle==1)
    {
        pBtnSNTPRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                       "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnSNTPSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                    "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        SNTPModeCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPIPIPAddr1->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPIPIPAddr2->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPIPIPAddr3->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPIPPort->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPTimeinterval->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
    }
    else
    {
        pBtnSNTPRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                      "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        pBtnSNTPSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                   "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
        SNTPModeCom->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPIPIPAddr1->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPIPIPAddr2->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPIPIPAddr3->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPIPPort->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
        pLineEditSNTPTimeinterval->setStyleSheet( "background-color:rgb(255,255,255);color:rgb(0,0,0);");
    }
#endif


    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnSNTPRefresh);
    pPbtnHBox->addWidget(pBtnSNTPSave);
    pPbtnHBox->addStretch();

    SNTPVLayout->addSpacing(60);
    SNTPVLayout->addStretch();
    SNTPVLayout->addLayout(SNTPModeHLay);
    SNTPVLayout->addSpacing(40);
    SNTPVLayout->addLayout(SNTPIP1HLay);
    SNTPVLayout->addSpacing(40);
    SNTPVLayout->addLayout(SNTPIP2HLay);
    SNTPVLayout->addSpacing(40);
    SNTPVLayout->addLayout(SNTPIP3HLay);
    SNTPVLayout->addSpacing(40);
    SNTPVLayout->addLayout(SNTPPORTHLay);
    SNTPVLayout->addSpacing(40);
    SNTPVLayout->addLayout(SNTPTIMEINTERVALHLay);
    SNTPVLayout->addSpacing(40);
    SNTPVLayout->addLayout(pPbtnHBox);
    SNTPVLayout->addStretch();

    connect(pBtnSNTPRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnSNTPRefresh_clicked()));
    connect(pBtnSNTPSave ,SIGNAL(clicked()),this,SLOT(on_pBtnSNTPSave_clicked()));
    pBtnSNTPRefresh->setHidden(true);
}
/*********************************************************************************************
*函数名 : setupSNTPDataWidget
*函数功能描述 : 初始化SNTP页面数据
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
void  KeyviaCommunicationWidget::setupSNTPDataWidget()
{
    setTabOrder(SNTPModeCom,pLineEditSNTPIPIPAddr1);
    setTabOrder(pLineEditSNTPIPIPAddr1,pSNTPIPAddr1->ip_part1_);
    setTabOrder(pSNTPIPAddr1->ip_part1_,pSNTPIPAddr1->ip_part2_);
    setTabOrder(pSNTPIPAddr1->ip_part2_,pSNTPIPAddr1->ip_part3_);
    setTabOrder(pSNTPIPAddr1->ip_part3_,pSNTPIPAddr1->ip_part4_);
    setTabOrder(pSNTPIPAddr1->ip_part4_,pLineEditSNTPIPIPAddr2);

    setTabOrder(pLineEditSNTPIPIPAddr2,pSNTPIPAddr2->ip_part1_);
    setTabOrder(pSNTPIPAddr2->ip_part1_,pSNTPIPAddr2->ip_part2_);
    setTabOrder(pSNTPIPAddr2->ip_part2_,pSNTPIPAddr2->ip_part3_);
    setTabOrder(pSNTPIPAddr2->ip_part3_,pSNTPIPAddr2->ip_part4_);
    setTabOrder(pSNTPIPAddr2->ip_part4_,pLineEditSNTPIPIPAddr3);

    setTabOrder(pLineEditSNTPIPIPAddr3,pSNTPIPAddr3->ip_part1_);
    setTabOrder(pSNTPIPAddr3->ip_part1_,pSNTPIPAddr3->ip_part2_);
    setTabOrder(pSNTPIPAddr3->ip_part2_,pSNTPIPAddr3->ip_part3_);
    setTabOrder(pSNTPIPAddr3->ip_part3_,pSNTPIPAddr3->ip_part4_);
    setTabOrder(pSNTPIPAddr3->ip_part4_,pBtnSNTPRefresh);

    setTabOrder(pBtnSNTPRefresh,pBtnSNTPSave);
    setTabOrder(pBtnSNTPSave,comTabWidget->tabBar());

    pBtnSNTPSave->setEnabled(false);

    QPixmap imap(1,35);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    SNTPModeCom->setIconSize(QSize(1,35));

    SNTPModeCom->addItem(icon,tr("Unicast"));
    SNTPModeCom->addItem(icon,tr("Multicast"));
    SNTPModeCom->addItem(icon,tr("Broadcast"));
//    SNTPModeCom->addItem(icon,tr("Any Mode"));//2022 05 20 删除

    SNTPModeCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");
}
/*********************************************************************************************
*函数名 : setupStatusWidget
*函数功能描述 : 停用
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
void  KeyviaCommunicationWidget::setupStatusWidget()
{

    QVBoxLayout *ComStatusVLayout = new QVBoxLayout();
    ComStatusWidget->setLayout(ComStatusVLayout);

    StateTable =  new KeyviaTableWidget(this);
    ComStatusVLayout->addWidget(StateTable);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnStateRefresh  = new QPushButton(this);
    pBtnStateRefresh->setText(tr("Refresh"));
#ifdef Q_OS_LINUX
    pBtnStateRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnStateRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnStateRefresh);
    pPbtnHBox->addStretch();
    ComStatusVLayout->addLayout(pPbtnHBox);

    connect(pBtnStateRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnStateRefresh_clicked()));

    wStateColCount = 4;

    StateTable->setColumnCount(wStateColCount);
    //设置表头
    QStringList headers;
    headers<<tr("Name")<<tr("Information")<<tr("Protocol")<<tr("Status");
    StateTable->setHorizontalHeaderLabels(headers);
    StateTable->verticalHeader()->setHidden(true);

    StateTable->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    //增宽滑动条的宽度
    StateTable->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                   "width: 30px;"
                                                   "}");
    StateTable->horizontalHeader()->setStretchLastSection(true);

    //设置列宽
    StateTable->setColumnWidth(0,100);
    StateTable->setColumnWidth(1,200);
    StateTable->setColumnWidth(2,100);
    StateTable->setColumnWidth(3,100);

}
/*********************************************************************************************
*函数名 : setupStatusDataWidget
*函数功能描述 : 停用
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
void  KeyviaCommunicationWidget::setupStatusDataWidget()
{
    QTableWidgetItem * item;
    ethcomlength = EcfgDatalist.length();
    serialcomlength = SerialDatalist.length();
    for(int i = 0 ; i < ethcomlength; i++ )
    {
        StateTable->insertRow(i);
        TEthCFGDat *pEthCfg = &(EcfgDatalist[i]);
        item = new QTableWidgetItem(EcfgCodemap.value(pEthCfg->wPortID));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        StateTable->setItem(i, 0, item);

        item = new QTableWidgetItem("");
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        StateTable->setItem(i, 3, item);
    }
    for(int i = 0 ; i < SerialDatalist.length(); i++ )
    {
        StateTable->insertRow(i+ethcomlength);
        TSerialPara *pSerialCfg = &(SerialDatalist[i]);
        item = new QTableWidgetItem(SerialCodemap.value(pSerialCfg->wPortID));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        StateTable->setItem(i+ethcomlength, 0, item);

        item = new QTableWidgetItem("");
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        StateTable->setItem(i+ethcomlength, 3, item);
    }

}
/*********************************************************************************************
*函数名 : on_pBtnEaddrRefresh_clicked
*函数功能描述 : 获取ETH Addr数据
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
void  KeyviaCommunicationWidget::on_pBtnEaddrRefresh_clicked()
{

    if(isConnectedToService == true)
    {
        //only support max eth count is 3
        BYTE bParmet[4] = {0x01,0x02,0x0B,0x0C};
//        QLabel *pNames[4]={pName1,pName2,pName3,pName4};


        for(int i = 0 ; i < wEaddrRowCount ; i++ )
        {
//            if(!(*pNames[i]).isVisible())
//                continue;

            BYTE parameter = (BYTE)(bParmet[i]);
            TRXMessage message;
            message.type = 0;
            message.id = ID_GETCOMMADDRESS;
            message.data[0] = parameter;
            emit sendCommunicationMessage(message);
        }
    }
}
/*********************************************************************************************
*函数名 : on_pBtnEaddrSave_clicked
*函数功能描述 : 保存ETH Addr数据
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
void  KeyviaCommunicationWidget::on_pBtnEaddrSave_clicked()
{
#ifdef Q_OS_WIN
    NoteBox(QString(""),tr("Invalid in Windows"),this,QMessageBox::Information);
    return;
#endif
//    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
//    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
//    if(dlg->exec() != QDialog::Accepted)
//    {
//        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

//        return;
//    }
//    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();


    MyIpAddrEdit *ipEdittemp;


    QByteArray log;
    QString logTmp;

    if(pName1->isVisible())
    {
        if(!pMASKAddr1->isMask())
            return;

        BYTE parameter = (BYTE)(1);
        TRXMessage message;
        message.type = 0;
        message.id = ID_SETCOMMADDRESS;
        message.data[0] = parameter;

        ipEdittemp = pIPAddr1;

        message.data[1] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[2] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[3] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[4] = (BYTE) ipEdittemp->ip_part1_->text().toShort();


        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString("ETH1 ").toUtf8(),0));
        logTmp.append(ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));

        ipEdittemp = pMASKAddr1;
        message.data[5] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[6] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[7] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[8] = (BYTE) ipEdittemp->ip_part1_->text().toShort();

        logTmp.resize(0);
        logTmp.append(" "+ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));

        ipEdittemp = pGateWayAddr1;
        message.data[9] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[10] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[11] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[12] = (BYTE) ipEdittemp->ip_part1_->text().toShort();
        emit sendCommunicationMessage(message);

        logTmp.resize(0);
        logTmp.append(" "+ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));

    }
    if((pName2->isVisible())&&(!bReadyProfnet))
    {
        if(!pMASKAddr2->isMask())
            return;

        BYTE parameter = (BYTE)(2);
        TRXMessage message;
        message.type = 0;
        message.id = ID_SETCOMMADDRESS;
        message.data[0] = parameter;

        ipEdittemp = pIPAddr2;

        message.data[1] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[2] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[3] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[4] = (BYTE) ipEdittemp->ip_part1_->text().toShort();

        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString("ETH2 ").toUtf8(),0));
        logTmp.resize(0);
        logTmp.append(ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));

        ipEdittemp = pMASKAddr2;
        message.data[5] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[6] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[7] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[8] = (BYTE) ipEdittemp->ip_part1_->text().toShort();

        logTmp.resize(0);
        logTmp.append(" "+ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));

        ipEdittemp = pGateWayAddr2;
        message.data[9] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[10] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[11] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[12] = (BYTE) ipEdittemp->ip_part1_->text().toShort();
        logTmp.resize(0);
        logTmp.append(" "+ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));
        emit sendCommunicationMessage(message);
    }
    if(pName3->isVisible())
    {

        if(!pMASKAddr3->isMask())
            return;

        BYTE parameter = (BYTE)(0xB);

        TRXMessage message;
        message.type = 0;
        message.id = ID_SETCOMMADDRESS;
        message.data[0] = parameter;

        ipEdittemp = pIPAddr3;

        message.data[1] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[2] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[3] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[4] = (BYTE) ipEdittemp->ip_part1_->text().toShort();

        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString("ETH3 ").toUtf8(),0));
        logTmp.resize(0);
        logTmp.append(ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));

        ipEdittemp = pMASKAddr3;
        message.data[5] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[6] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[7] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[8] = (BYTE) ipEdittemp->ip_part1_->text().toShort();
        logTmp.resize(0);
        logTmp.append(" "+ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));

        ipEdittemp = pGateWayAddr3;
        message.data[9] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[10] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[11] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[12] = (BYTE) ipEdittemp->ip_part1_->text().toShort();
        logTmp.resize(0);
        logTmp.append(" "+ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));
        emit sendCommunicationMessage(message);



        QByteArray title;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+42,0,"",0));

        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    }

    if(pName4->isVisible())
    {

        if(!pMASKAddr4->isMask())
            return;

        BYTE parameter = (BYTE)(0xC);

        TRXMessage message;
        message.type = 0;
        message.id = ID_SETCOMMADDRESS;
        message.data[0] = parameter;

        ipEdittemp = pIPAddr4;

        message.data[1] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[2] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[3] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[4] = (BYTE) ipEdittemp->ip_part1_->text().toShort();

        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString("ETH3 ").toUtf8(),0));
        logTmp.resize(0);
        logTmp.append(ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));

        ipEdittemp = pMASKAddr4;
        message.data[5] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[6] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[7] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[8] = (BYTE) ipEdittemp->ip_part1_->text().toShort();
        logTmp.resize(0);
        logTmp.append(" "+ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));

        ipEdittemp = pGateWayAddr4;
        message.data[9] = (BYTE) ipEdittemp->ip_part4_->text().toShort();
        message.data[10] = (BYTE) ipEdittemp->ip_part3_->text().toShort();
        message.data[11] = (BYTE) ipEdittemp->ip_part2_->text().toShort();
        message.data[12] = (BYTE) ipEdittemp->ip_part1_->text().toShort();
        logTmp.resize(0);
        logTmp.append(" "+ipEdittemp->ip_part1_->text()+"."+ipEdittemp->ip_part2_->text()+"."+ipEdittemp->ip_part3_->text()+"."+ipEdittemp->ip_part4_->text());
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(logTmp).toUtf8(),0));
        emit sendCommunicationMessage(message);



        QByteArray title;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+42,0,"",0));

        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    }


        BYTE parameter = (BYTE)(0x12);
        WORD INDEX=pRedundanceCom->currentIndex();
        TRXMessage message;
        message.type = 0;
        message.id = ID_SETCOMMADDRESS;
        message.data.resize(3);
        message.data[0] = parameter;
        message.data[1] = LOWORD(INDEX) ;
        message.data[2] = HIWORD(INDEX) ;
        emit sendCommunicationMessage(message);


    bGetRedundancenetNetInCurrentPage=false;
}
/*********************************************************************************************
*函数名 : on_pBtnEcfgRefresh_clicked
*函数功能描述 : 更新ETH CFG数据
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
void  KeyviaCommunicationWidget::on_pBtnEcfgRefresh_clicked()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 7;
        EcfgServiceModeCom->setCurrentText(" ");
        EcfgLinkModeCom->setCurrentText(" ");
        EcfgPortNumber->setText("");
        pEcfgPeerIPAddr1->settext(QString(" "));
        pBtnEcfgSave->setEnabled(false);
        emit sendCommunicationMessage(message);

    }
}
/*********************************************************************************************
*函数名 : on_pBtnEcfgSave_clicked
*函数功能描述 : 保存ETH CFG数据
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
void  KeyviaCommunicationWidget::on_pBtnEcfgSave_clicked()
{
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    QString strIp;
    QString strDot = ".";
    QString strIPStep;
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCOMMADDRESS;
    message.data[0] = 7;

    if(((moduleobject->GetVersion())<=MIN_ETH4_RUND_CFG_VERSION))
      message.data[1] = LOBYTE(15);
    else
      message.data[1] = LOBYTE(EcfgDatalist.length());

    QByteArray log;

    TEthCFGDat *pEthCfgData;
    for(int i = 0 ; i < EcfgDatalist.length() ; i ++ )
    {

        if(((moduleobject->GetVersion())<=MIN_ETH4_RUND_CFG_VERSION)&&(i>14))
            continue;


        pEthCfgData = &EcfgDatalist[i];
        if(pEthCfgData->wPortID  == EcfgCodemap.key(EcfgLinkNumberCom->currentText()))
        {
            int protocolIndex = strList_communication_protocal.indexOf(EcfgProtocolCom->currentText());
            pEthCfgData->byprotocol =(BYTE)protocolIndex;
            pEthCfgData->byMode = ( (BYTE)EcfgServiceModeCom->currentIndex()&0x01 ) |
                    ( ((BYTE)EcfgLinkModeCom->currentIndex()&0x01) << 1 ) ;
            pEthCfgData->byIPPart[0]  = pEcfgPeerIPAddr1->ip_part4_->text().toUShort();
            pEthCfgData->byIPPart[1] = pEcfgPeerIPAddr1->ip_part3_->text().toUShort();
            pEthCfgData->byIPPart[2] = pEcfgPeerIPAddr1->ip_part2_->text().toUShort();
            pEthCfgData->byIPPart[3] = pEcfgPeerIPAddr1->ip_part1_->text().toUShort();
            pEthCfgData->wPortNum = EcfgPortNumber->text().toInt();


            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,EcfgLinkNumberCom->currentText().toUtf8(),0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,EcfgProtocolCom->currentText().toUtf8(),0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,EcfgLinkModeCom->currentText().toUtf8(),0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+44+EcfgServiceModeCom->currentIndex(),0,"",0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,EcfgPortNumber->text().toUtf8(),0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(pEcfgPeerIPAddr1->ip_part1_->text()+"."+pEcfgPeerIPAddr1->ip_part2_->text()+"."+pEcfgPeerIPAddr1->ip_part3_->text()+"."+pEcfgPeerIPAddr1->ip_part4_->text()).toUtf8(),0));
        }

        message.data[2 +10*i ] = i+1;
        message.data[3 +10*i] = 0;
        message.data[4 + 10*i] = EcfgDatalist[i].byprotocol;
        message.data[5 + 10*i] = EcfgDatalist[i].byMode;
        message.data[6 + 10*i] = EcfgDatalist[i].byIPPart[0];
        message.data[7 + 10*i] = EcfgDatalist[i].byIPPart[1];
        message.data[8 + 10*i] = EcfgDatalist[i].byIPPart[2];
        message.data[9 + 10*i] = EcfgDatalist[i].byIPPart[3];
        message.data[10 + 10*i] = LOBYTE(EcfgDatalist[i].wPortNum);
        message.data[11 + 10*i] = HIBYTE(EcfgDatalist[i].wPortNum);
    }


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+43,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendCommunicationMessage(message);
}
/*********************************************************************************************
*函数名 : on_pBtnDeveiceAddRefresh_clicked
*函数功能描述 : 获取设备地址数据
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
void  KeyviaCommunicationWidget::on_pBtnDeveiceAddRefresh_clicked()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 3;

        pLineEditAddress->setValue(0);
        pBtnAddSave->setEnabled(false);
        emit sendCommunicationMessage(message);

    }
}
/*********************************************************************************************
*函数名 : on_pBtnModbusMapRefresh_clicked
*函数功能描述 : 获取Others 页面 ModebusMap数据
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

void  KeyviaCommunicationWidget::on_pBtnModbusMapRefresh_clicked()
{
    if(ModbusMapSetCom->isEnabled()||ModbusMapSetCom->isHidden()||ModbusMapSetComTimes>=2)
        pTimerGetModbusDataFromMpu->stop();

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCOMMADDRESS;
    message.data[0] = 13;
    emit sendCommunicationMessage(message);

    ModbusMapSetComTimes++;

}
/*********************************************************************************************
*函数名 : on_pBtnModbusMapSave_clicked
*函数功能描述 : 保存Others 页面 ModebusMap数据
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
void  KeyviaCommunicationWidget::on_pBtnModbusMapSave_clicked()
{

    if(!ModbusMapSetCom->isEnabled())
        return;

    WORD temp;
    temp=ModbusMapSetCom->currentIndex();

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCOMMADDRESS;
    message.data[0] = 13;

    if(temp<=2)
    {
        message.data[1] = LOBYTE(temp);
        message.data[2] = HIBYTE(temp);
        emit sendCommunicationMessage(message);
    }
    else
    {
        message.data[1] = LOBYTE(65535);
        message.data[2] = HIBYTE(65535);
        emit sendCommunicationMessage(message);
    }


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+46,0,"",0));


    QByteArray log;
    if(ModbusMapSetCom->currentIndex()<3)
      log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+47+ModbusMapSetCom->currentIndex(),0,"",0));
    else
      log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,0,0,"NULL",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

}
/*********************************************************************************************
*函数名 : on_pBtnDeveiceAddSave_clicked
*函数功能描述 : 保存Others 页面 Device Address数据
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
void  KeyviaCommunicationWidget::on_pBtnDeveiceAddSave_clicked()
{
    if(NULL == pLineEditAddress->text())
    {
        QMessageBox message(QMessageBox::Warning, "Warning", "Device Address limits from 0 ~ 255", QMessageBox::Close, NULL);
        ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
        if(message.exec() == QMessageBox::Close)
        {
                return;
        }

    }
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCOMMADDRESS;
    message.data[0] = 3;

    WORD temp = pLineEditAddress->value();
    message.data[1] = LOBYTE(temp);
    message.data[2] = HIBYTE(temp);


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+50,0,"",0));


    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,pLineEditAddress->text().toUtf8(),0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendCommunicationMessage(message);
}
/*********************************************************************************************
*函数名 : on_pBtnSerialRefresh_clicked
*函数功能描述 : 刷新Serial页面数据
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
void  KeyviaCommunicationWidget::on_pBtnSerialRefresh_clicked()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 5;

        SerialLinkNumberCom->setCurrentText("Null");
        pBtnSerialSave->setEnabled(false);
        emit sendCommunicationMessage(message);

    }
}
/*********************************************************************************************
*函数名 : on_pBtnSerialRefresh_clicked
*函数功能描述 : 保存Serial页面数据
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
void  KeyviaCommunicationWidget::on_pBtnSerialSave_clicked()
{
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCOMMADDRESS;
    message.data[0] = 5;

    message.data[1] = LOBYTE(SerialDatalist.length());

    QByteArray log;

    TSerialPara *pSerialcfgdata;
    for(int i = 0 ; i < SerialDatalist.length() ; i ++ )
    {
        pSerialcfgdata = &SerialDatalist[i];
        if(pSerialcfgdata->wPortID  == SerialCodemap.key(SerialLinkNumberCom->currentText()))
        {
            int protocolIndex = strList_communication_protocal.indexOf(SerialProtocolCom->currentText());
            pSerialcfgdata->byDriver =(BYTE)protocolIndex;
            pSerialcfgdata->wFlag = ( (BYTE)SerialDataBitsCom->currentIndex()&0x03 ) |
                    ( ((BYTE)SerialParityCom->currentIndex()&0x03) << 2) |
                    ( ((BYTE)SerialStopBitsCom->currentIndex()&0x03) << 4 ) ;
            pSerialcfgdata->byBaud = (BYTE)(SerialBaudRateCom->currentIndex());

            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,SerialLinkNumberCom->currentText().toUtf8(),0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,SerialProtocolCom->currentText().toUtf8(),0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,SerialBaudRateCom->currentText().toUtf8(),0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+52+SerialParityCom->currentIndex(),0,"",0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,SerialDataBitsCom->currentText().toUtf8(),0));
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,SerialStopBitsCom->currentText().toUtf8(),0));


        }
        message.data[2 +4*i ] = i+1;
        message.data[3 +4*i] =SerialDatalist[i].wFlag;
        message.data[4 + 4*i] = SerialDatalist[i].byDriver;
        message.data[5 + 4*i] = SerialDatalist[i].byBaud;
    }
    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+51,0,"",0));

    if(log.length()==0)
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,1000,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendCommunicationMessage(message);
}
/*********************************************************************************************
*函数名 : on_pBtnSNTPRefresh_clicked
*函数功能描述 : 刷新SNTP页面数据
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
void  KeyviaCommunicationWidget::on_pBtnSNTPRefresh_clicked()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 0x10;
        emit sendCommunicationMessage(message);

    }
}

void  KeyviaCommunicationWidget::on_pBtnOAMRefresh_clicked()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 0x18;
        emit sendCommunicationMessage(message);

    }
}

void  KeyviaCommunicationWidget::on_pBtnRedundancenetNetRefresh_clicked()
{

    if(bGetRedundancenetNetInCurrentPage)
        return;

    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 0x12;
        emit sendCommunicationMessage(message);
    }
}
void  KeyviaCommunicationWidget::on_pBtnFaultLocationRefresh_clicked()
{

    if(bGetFaultLocationInCurrentPage)
        return;

    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 0x13;
        emit sendCommunicationMessage(message);
    }
}
void  KeyviaCommunicationWidget::on_pBtnFaultLocationSave_clicked()
{

    int currentIndex=FaultLocationDeviceCom->currentIndex();


    if(currentIndex==1)
    {
        FaultLocationData.bMode=FaultLocationModeCom->currentIndex();
        FaultLocationData.wLocalPortC=pLineEditFaultLocationLocalPort->text().toInt();
        FaultLocationData.wRemotePortC=pLineEditFaultLocationRemotePort->text().toInt();

        MyIpAddrEdit *ipEdittemp;

        ipEdittemp = pMasterIPAddr;
        FaultLocationData.bIP4C=ipEdittemp->ip_part4_->text().toShort();
        FaultLocationData.bIP3C=ipEdittemp->ip_part3_->text().toShort();
        FaultLocationData.bIP2C=ipEdittemp->ip_part2_->text().toShort();
        FaultLocationData.bIP1C=ipEdittemp->ip_part1_->text().toShort();

        ipEdittemp = pMasterMaskAddr;
        FaultLocationData.bMask4C=ipEdittemp->ip_part4_->text().toShort();
        FaultLocationData.bMask3C=ipEdittemp->ip_part3_->text().toShort();
        FaultLocationData.bMask2C=ipEdittemp->ip_part2_->text().toShort();
        FaultLocationData.bMask1C=ipEdittemp->ip_part1_->text().toShort();

        FaultLocationData.bRoteC=FaultLocationRouteCom->currentIndex();
        FaultLocationData.bNetC=FaultLocationNetCom->currentIndex();
    }
    else
    {
        FaultLocationData.bMode=FaultLocationModeCom->currentIndex();
        FaultLocationData.wLocalPortB=pLineEditFaultLocationLocalPort->text().toInt();
        FaultLocationData.wRemotePortB=pLineEditFaultLocationRemotePort->text().toInt();

        MyIpAddrEdit *ipEdittemp;

        ipEdittemp = pMasterIPAddr;
        FaultLocationData.bIP4B=ipEdittemp->ip_part4_->text().toShort();
        FaultLocationData.bIP3B=ipEdittemp->ip_part3_->text().toShort();
        FaultLocationData.bIP2B=ipEdittemp->ip_part2_->text().toShort();
        FaultLocationData.bIP1B=ipEdittemp->ip_part1_->text().toShort();

        ipEdittemp = pMasterMaskAddr;
        FaultLocationData.bMask4B=ipEdittemp->ip_part4_->text().toShort();
        FaultLocationData.bMask3B=ipEdittemp->ip_part3_->text().toShort();
        FaultLocationData.bMask2B=ipEdittemp->ip_part2_->text().toShort();
        FaultLocationData.bMask1B=ipEdittemp->ip_part1_->text().toShort();

        FaultLocationData.bRoteB=FaultLocationRouteCom->currentIndex();
        FaultLocationData.bNetB=FaultLocationNetCom->currentIndex();
    }

    if(FaultLocationDeviceCom->currentIndex()>=FaultLocationDeviceCom->count())
    {
        NoteBox(QString(""),tr("Invalid Mode"),this,QMessageBox::Information);
        return;
    }


    if(!pMasterMaskAddr->isMask())
    {
        NoteBox(QString(""),FaultLocationDeviceCom->currentText()+":"+tr("Invalid Mask Address"),this,QMessageBox::Information);
        return;
    }

    if(FaultLocationRouteCom->currentIndex()>=FaultLocationRouteCom->count())
    {
        NoteBox(QString(""),FaultLocationDeviceCom->currentText()+":"+tr("Invalid Route"),this,QMessageBox::Information);
        return;
    }

    if(FaultLocationNetCom->currentIndex()>=FaultLocationNetCom->count())
    {
        NoteBox(QString(""),FaultLocationDeviceCom->currentText()+":"+tr("Invalid Net"),this,QMessageBox::Information);
        return;
    }

    FaultLocationDeviceCom->setCurrentIndex((currentIndex+1)%2);

    if(!pMasterMaskAddr->isMask())
    {
        NoteBox(QString(""),FaultLocationDeviceCom->currentText()+":"+tr("Invalid Mask Address"),this,QMessageBox::Information);
        return;
    }

    if(FaultLocationRouteCom->currentIndex()>=FaultLocationRouteCom->count())
    {
        NoteBox(QString(""),FaultLocationDeviceCom->currentText()+":"+tr("Invalid Route"),this,QMessageBox::Information);
        return;
    }

    if(FaultLocationNetCom->currentIndex()>=FaultLocationNetCom->count())
    {
        NoteBox(QString(""),FaultLocationDeviceCom->currentText()+":"+tr("Invalid Net"),this,QMessageBox::Information);
        return;
    }

    FaultLocationDeviceCom->setCurrentIndex(currentIndex);
    iFaultLocationDeviceComSelection=currentIndex;


    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }

    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();



    TRXMessage message;
    message.type = 1;
    message.id = ID_SETCOMMADDRESS;
    message.data[0] = 0x13;

    WORD tempMode = FaultLocationData.bMode;
    WORD tempLocalPortB = FaultLocationData.wLocalPortB;
    WORD tempRemotePortB = FaultLocationData.wRemotePortB;
    WORD tempRouteB= FaultLocationData.bRoteB;
    WORD tempNetB  = FaultLocationData.bNetB;

    WORD tempLocalPortC = FaultLocationData.wLocalPortC;
    WORD tempRemotePortC = FaultLocationData.wRemotePortC;
    WORD tempRouteC= FaultLocationData.bRoteC;
    WORD tempNetC  = FaultLocationData.bNetC;

    message.data[1] = LOBYTE(tempMode);
    message.data[2] = HIBYTE(tempMode);

    message.data[3] = LOBYTE(tempLocalPortB);
    message.data[4] = HIBYTE(tempLocalPortB);

    message.data[5] = LOBYTE(tempLocalPortC);
    message.data[6] = HIBYTE(tempLocalPortC);

    message.data[7] = LOBYTE(tempRemotePortB);
    message.data[8] = HIBYTE(tempRemotePortB);
    message.data[9] = FaultLocationData.bIP4B;
    message.data[10] = FaultLocationData.bIP3B;
    message.data[11] = FaultLocationData.bIP2B;
    message.data[12] = FaultLocationData.bIP1B;
    message.data[13] = FaultLocationData.bMask4B;
    message.data[14] = FaultLocationData.bMask3B;
    message.data[15] = FaultLocationData.bMask2B;
    message.data[16] = FaultLocationData.bMask1B;

    message.data[17] = LOBYTE(tempRouteB);
    message.data[18] = HIBYTE(tempRouteB);

    message.data[19] = LOBYTE(tempNetB);
    message.data[20] = HIBYTE(tempNetB);


    message.data[21] = LOBYTE(tempRemotePortC);
    message.data[22] = HIBYTE(tempRemotePortC);
    message.data[23] = FaultLocationData.bIP4C;
    message.data[24] = FaultLocationData.bIP3C;
    message.data[25] = FaultLocationData.bIP2C;
    message.data[26] = FaultLocationData.bIP1C;
    message.data[27] = FaultLocationData.bMask4C;
    message.data[28] = FaultLocationData.bMask3C;
    message.data[29] = FaultLocationData.bMask2C;
    message.data[30] = FaultLocationData.bMask1C;

    message.data[31] = LOBYTE(tempRouteC);
    message.data[32] = HIBYTE(tempRouteC);

    message.data[33] = LOBYTE(tempNetC);
    message.data[34] = HIBYTE(tempNetC);

    QByteArray log;

    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+126+tempMode,0,"",0));

    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString::number(tempLocalPortB).toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString::number(tempRemotePortB).toUtf8(),0));

    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,(QString::number(FaultLocationData.bIP1B)+" "+QString::number(FaultLocationData.bIP2B)+" "+QString::number(FaultLocationData.bIP3B)+" "+QString::number(FaultLocationData.bIP4B)).toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,(QString::number(FaultLocationData.bMask1B)+" "+QString::number(FaultLocationData.bMask2B)+" "+QString::number(FaultLocationData.bMask3B)+" "+QString::number(FaultLocationData.bMask4B)).toUtf8(),0));

    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+133+tempRouteB,0,"",0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+135+tempNetB,0,"",0));


    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString::number(tempLocalPortC).toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString::number(tempRemotePortC).toUtf8(),0));

    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,(QString::number(FaultLocationData.bIP1C)+" "+QString::number(FaultLocationData.bIP2C)+" "+QString::number(FaultLocationData.bIP3C)+" "+QString::number(FaultLocationData.bIP4C)).toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,(QString::number(FaultLocationData.bMask1C)+" "+QString::number(FaultLocationData.bMask2C)+" "+QString::number(FaultLocationData.bMask3C)+" "+QString::number(FaultLocationData.bMask4C)).toUtf8(),0));

    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+133+tempRouteC,0,"",0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+135+tempNetC,0,"",0));



    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+138,0,"",0));
    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendCommunicationMessage(message);


    iFaultLocationDeviceComSelection=currentIndex;

    bGetFaultLocationInCurrentPage=false;

}

void  KeyviaCommunicationWidget::on_pBtnOAMSave_clicked()
{

//    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
//    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
//    if(dlg->exec() != QDialog::Accepted)
//    {
//        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

//        return;
//    }

//    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();


    TRXMessage message;
    message.type = 1;
    message.id = ID_SETCOMMADDRESS;

    message.data.resize(22);
    memset(message.data.data(),0,22);

    message.data[0] = 0x18;

    WORD Enable;
    if(OAMenableCheckBox->isChecked())
        Enable=1;
    else
        Enable=0;


    message.data[1] = LOBYTE(Enable);
    message.data[2] = HIBYTE(Enable);

    message.data[3] = (BYTE) pOAMPIPAddr->ip_part4_->text().toShort();
    message.data[4] = (BYTE) pOAMPIPAddr->ip_part3_->text().toShort();
    message.data[5] = (BYTE) pOAMPIPAddr->ip_part2_->text().toShort();
    message.data[6] = (BYTE) pOAMPIPAddr->ip_part1_->text().toShort();
    message.data[7] = (BYTE) pOAMSIPAddr->ip_part4_->text().toShort();
    message.data[8] = (BYTE) pOAMSIPAddr->ip_part3_->text().toShort();
    message.data[9] = (BYTE) pOAMSIPAddr->ip_part2_->text().toShort();
    message.data[10] = (BYTE) pOAMSIPAddr->ip_part1_->text().toShort();



    QByteArray log;

    if(Enable)
     log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+139,0,"",0));
    else
      log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+140,0,"",0));


    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(pOAMPIPAddr->ip_part1_->text()+" "+pOAMPIPAddr->ip_part2_->text()+" "+pOAMPIPAddr->ip_part3_->text()+" "+pOAMPIPAddr->ip_part4_->text()).toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(pOAMSIPAddr->ip_part1_->text()+" "+pOAMSIPAddr->ip_part2_->text()+" "+pOAMSIPAddr->ip_part3_->text()+" "+pOAMSIPAddr->ip_part4_->text()).toUtf8(),0));


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+138,0,"",0));
    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


    bGetOAMinCurrentPage=false;

    emit sendCommunicationMessage(message);
}

/*********************************************************************************************
*函数名 : on_pBtnSNTPSave_clicked
*函数功能描述 : 保存SNTP页面数据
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
void  KeyviaCommunicationWidget::on_pBtnSNTPSave_clicked()
{
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }

    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    TRXMessage message;
    message.type = 1;
    message.id = ID_SETCOMMADDRESS;
    message.data[0] = 16;

    DWORD temp = dzone;

    DWORD tempSNTPIPPort = pLineEditSNTPIPPort->text().toDouble();
    DWORD tempSNTPTimeinterval = pLineEditSNTPTimeinterval->text().toDouble();

    message.data[1] = LOBYTE(LOWORD(temp));
    message.data[2] = HIBYTE(LOWORD(temp));
    message.data[3] = LOBYTE(HIWORD(temp));
    message.data[4] = HIBYTE(HIWORD(temp));
    DWORD mode = SNTPModeCom->currentIndex()+1;
    message.data[5] = LOBYTE(LOWORD(mode));
    message.data[6] = HIBYTE(LOWORD(mode));
    message.data[7] = LOBYTE(HIWORD(mode));
    message.data[8] = HIBYTE(HIWORD(mode));
    message.data[9] = (BYTE) pSNTPIPAddr1->ip_part4_->text().toShort();
    message.data[10] = (BYTE) pSNTPIPAddr1->ip_part3_->text().toShort();
    message.data[11] = (BYTE) pSNTPIPAddr1->ip_part2_->text().toShort();
    message.data[12] = (BYTE) pSNTPIPAddr1->ip_part1_->text().toShort();
    message.data[13] = (BYTE) pSNTPIPAddr2->ip_part4_->text().toShort();
    message.data[14] = (BYTE) pSNTPIPAddr2->ip_part3_->text().toShort();
    message.data[15] = (BYTE) pSNTPIPAddr2->ip_part2_->text().toShort();
    message.data[16] = (BYTE) pSNTPIPAddr2->ip_part1_->text().toShort();
    message.data[17] = (BYTE) pSNTPIPAddr3->ip_part4_->text().toShort();
    message.data[18] = (BYTE) pSNTPIPAddr3->ip_part3_->text().toShort();
    message.data[19] = (BYTE) pSNTPIPAddr3->ip_part2_->text().toShort();
    message.data[20] = (BYTE) pSNTPIPAddr3->ip_part1_->text().toShort();
    message.data[21] = LOBYTE(LOWORD(tempSNTPIPPort));
    message.data[22] = HIBYTE(LOWORD(tempSNTPIPPort));
    message.data[23] = LOBYTE(HIWORD(tempSNTPIPPort));
    message.data[24] = HIBYTE(HIWORD(tempSNTPIPPort));
    message.data[25] = LOBYTE(LOWORD(tempSNTPTimeinterval));
    message.data[26] = HIBYTE(LOWORD(tempSNTPTimeinterval));
    message.data[27] = LOBYTE(HIWORD(tempSNTPTimeinterval));
    message.data[28] = HIBYTE(HIWORD(tempSNTPTimeinterval));

    QByteArray log;

    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+55+SNTPModeCom->currentIndex(),0,"",0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(pSNTPIPAddr1->ip_part1_->text()+" "+pSNTPIPAddr1->ip_part2_->text()+" "+pSNTPIPAddr1->ip_part3_->text()+" "+pSNTPIPAddr1->ip_part4_->text()).toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(pSNTPIPAddr2->ip_part1_->text()+" "+pSNTPIPAddr2->ip_part2_->text()+" "+pSNTPIPAddr2->ip_part3_->text()+" "+pSNTPIPAddr2->ip_part4_->text()).toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(pSNTPIPAddr3->ip_part1_->text()+" "+pSNTPIPAddr3->ip_part2_->text()+" "+pSNTPIPAddr3->ip_part3_->text()+" "+pSNTPIPAddr3->ip_part4_->text()).toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(pLineEditSNTPIPPort->text()).toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,(QString::number(tempSNTPTimeinterval)).toUtf8(),0));

    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+59,0,"",0));
    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendCommunicationMessage(message);

}
/*********************************************************************************************
*函数名 : on_pBtnStateRefresh_clicked
*函数功能描述 : 停用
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
void  KeyviaCommunicationWidget::on_pBtnStateRefresh_clicked()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_MODULESTATUS;
        emit sendCommunicationMessage(message);

    }
}
/*********************************************************************************************
*函数名 : on_EcfgLinkNumberCom_changed
*函数功能描述 : 当ETH CFG页面Port No.等于NULL、ETH-2、ETH-3时禁止修改、保存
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
void  KeyviaCommunicationWidget::on_EcfgLinkNumberCom_changed(const QString name)
{
    if(name == tr("NULL"))
    {
        EcfgProtocolCom->setEnabled(false);
        EcfgLinkModeCom->setEnabled(false);
        EcfgServiceModeCom->setEnabled(false);
        EcfgPortNumber->setEnabled(false);
        pEcfgPeerIPAddr1->setEnabled(false);
        pBtnEcfgSave->setEnabled(false);

        EcfgPortNumber->setObjectName("SkipInput");
        pEcfgPeerIPAddr1->ip_part1_->setObjectName("SkipInput");
        pEcfgPeerIPAddr1->ip_part2_->setObjectName("SkipInput");
        pEcfgPeerIPAddr1->ip_part3_->setObjectName("SkipInput");
        pEcfgPeerIPAddr1->ip_part4_->setObjectName("SkipInput");

        return;
    }

    if(((name == EcfgCodemap.value(0x0102)
            ||name == EcfgCodemap.value(0x0103)
            ||name == EcfgCodemap.value(0x0401)
            ||name == EcfgCodemap.value(0x0402)
            ||name == EcfgCodemap.value(0x0403)
            ||name == EcfgCodemap.value(0x0404)
            ||name == EcfgCodemap.value(0x0405))
            &&((moduleobject->GetVersion())<=MIN_ETH4_RUND_CFG_VERSION)\
        )

            ||(((name == EcfgCodemap.value(0x0102)
            ||name == EcfgCodemap.value(0x0103)
            ))&&((moduleobject->GetVersion())>MIN_ETH4_RUND_CFG_VERSION)))
    {
        EcfgProtocolCom->setEnabled(false);
        EcfgLinkModeCom->setEnabled(false);
        EcfgServiceModeCom->setEnabled(false);
        EcfgPortNumber->setEnabled(false);
        pEcfgPeerIPAddr1->setEnabled(false);
        pBtnEcfgSave->setEnabled(false);

        EcfgPortNumber->setObjectName("SkipInput");
        pEcfgPeerIPAddr1->ip_part1_->setObjectName("SkipInput");
        pEcfgPeerIPAddr1->ip_part2_->setObjectName("SkipInput");
        pEcfgPeerIPAddr1->ip_part3_->setObjectName("SkipInput");
        pEcfgPeerIPAddr1->ip_part4_->setObjectName("SkipInput");
    }
    else
    {


        EcfgProtocolCom->setEnabled(true);
        EcfgLinkModeCom->setEnabled(true);
        EcfgServiceModeCom->setEnabled(true);
        EcfgPortNumber->setEnabled(true);
        pEcfgPeerIPAddr1->setEnabled(true);
        pBtnEcfgSave->setEnabled(true);

        EcfgPortNumber->setObjectName("");
        pEcfgPeerIPAddr1->ip_part1_->setObjectName("");
        pEcfgPeerIPAddr1->ip_part2_->setObjectName("");
        pEcfgPeerIPAddr1->ip_part3_->setObjectName("");
        pEcfgPeerIPAddr1->ip_part4_->setObjectName("");


    }
    TEthCFGDat *cfgdata;
    for(int cfgnum = 0 ;  cfgnum < EcfgDatalist.length();cfgnum++)
    {
        cfgdata = &(EcfgDatalist[cfgnum]);
        if(cfgdata->wPortID == EcfgCodemap.key(name))
        {
            EcfgProtocolCom->setCurrentText(strList_communication_protocal.at(cfgdata->byprotocol));
            EcfgServiceModeCom->setCurrentIndex(cfgdata->byMode&0x01);
            EcfgLinkModeCom->setCurrentIndex(cfgdata->byMode>>1&0x01);
            EcfgPortNumber->setText(QString::number(cfgdata->wPortNum));
            pEcfgPeerIPAddr1->settext(QString("%1.%2.%3.%4")\
                                      .arg(cfgdata->byIPPart[3])\
                    .arg(cfgdata->byIPPart[2])\
                    .arg(cfgdata->byIPPart[1])\
                    .arg(cfgdata->byIPPart[0]) );
            pBtnEcfgSave->setEnabled(true);
        }
    }

}
/*********************************************************************************************
*函数名 : on_SerialLinkNumberCom_changed
*函数功能描述 : 当Serial页面Serial Port等于NULL、LCD COM时禁止修改、保存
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
void  KeyviaCommunicationWidget::on_SerialLinkNumberCom_changed(const QString name)
{
    if(name == tr("NULL"))
    {

        SerialProtocolCom->setEnabled(false);
        SerialDataBitsCom->setEnabled(false);
        SerialParityCom->setEnabled(false);
        SerialStopBitsCom->setEnabled(false);
        SerialBaudRateCom->setEnabled(false);
        pBtnSerialSave->setEnabled(false);
        return;
    }
    if(name == SerialCodemap.value(0x02))
    {
        SerialProtocolCom->setEnabled(false);
        SerialDataBitsCom->setEnabled(false);
        SerialParityCom->setEnabled(false);
        SerialStopBitsCom->setEnabled(false);
        SerialBaudRateCom->setEnabled(false);
        pBtnSerialSave->setEnabled(false);
    }
    else
    {
        SerialProtocolCom->setEnabled(true);
        SerialDataBitsCom->setEnabled(true);
        SerialParityCom->setEnabled(true);
        SerialStopBitsCom->setEnabled(true);
        SerialBaudRateCom->setEnabled(true);
        pBtnSerialSave->setEnabled(true);
    }
    TSerialPara *cfgdata;
    for(int cfgnum = 0 ;  cfgnum < SerialDatalist.length();cfgnum++)
    {
        cfgdata = &(SerialDatalist[cfgnum]);
        if(cfgdata->wPortID == SerialCodemap.key(name))
          {
            if((cfgdata->byDriver) < strList_communication_protocal.length())
                SerialProtocolCom->setCurrentText(strList_communication_protocal.at(cfgdata->byDriver));
            SerialDataBitsCom->setCurrentIndex((BYTE)(cfgdata->wFlag) & 0x03);
            SerialParityCom->setCurrentIndex((BYTE)(cfgdata->wFlag)>> 2& 0x03);
            SerialStopBitsCom->setCurrentIndex((BYTE)(cfgdata->wFlag)>> 4& 0x03);
            SerialBaudRateCom->setCurrentIndex(cfgdata->byBaud);

            pBtnSerialSave->setEnabled(true);
        }
    }

}
/*********************************************************************************************
*函数名 : receiveCommunicationMessage
*函数功能描述 : 帧处理函数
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
void  KeyviaCommunicationWidget::receiveCommunicationMessage(TRXMessage message)
{
    if(!bFinishLoadWidget)
        return;

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;



    if(message.id == ID_GETCOMMADDRESS)
    {
        QByteArray data = message.data;
        BYTE parameter = data[13];
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        MyIpAddrEdit *ipEdittemp;

        if((0x01 == parameter))
        {
            //网卡一
            ipEdittemp = pIPAddr1;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[14]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[15]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[16]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[17]));

            ipEdittemp = pMASKAddr1;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[18]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[19]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[20]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[21]));

            ipEdittemp = pGateWayAddr1;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[22]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[23]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[24]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[25]));

            if(currentUserType >= AdvancedUser)
            {
                pBtnEaddrSave->setEnabled(true);
            }
        }
        else if((0x02 == parameter))
        {
            //网卡2
            ipEdittemp = pIPAddr2;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[14]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[15]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[16]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[17]));

            ipEdittemp = pMASKAddr2;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[18]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[19]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[20]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[21]));

            ipEdittemp = pGateWayAddr2;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[22]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[23]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[24]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[25]));

            if(currentUserType >= AdvancedUser)
            {
                pBtnEaddrSave->setEnabled(true);
            }
        }
        else if((0x0B == parameter))
        {
            //网卡3
            ipEdittemp = pIPAddr3;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[14]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[15]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[16]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[17]));

            ipEdittemp = pMASKAddr3;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[18]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[19]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[20]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[21]));

            ipEdittemp = pGateWayAddr3;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[22]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[23]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[24]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[25]));

            if(currentUserType >= AdvancedUser)
            {
                pBtnEaddrSave->setEnabled(true);
            }
        }
        else if((0x0C == parameter))
        {
            //网卡4
            ipEdittemp = pIPAddr4;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[14]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[15]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[16]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[17]));

            ipEdittemp = pMASKAddr4;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[18]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[19]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[20]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[21]));

            ipEdittemp = pGateWayAddr4;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[22]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[23]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[24]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[25]));

            if(currentUserType >= AdvancedUser)
            {
                pBtnEaddrSave->setEnabled(true);
            }
        }
        else if((0x03 == parameter))
        {


            pLineEditAddress->setValue(MAKEWORD(data[14], data[15]));
            pLineEditAddress->setEnabled(true);
            pBtnAddSave->setEnabled(true);
        }
        else if((0x13 == parameter))
        {

         if((moduleobject->GetVersion())<=MIN_SETTING_CFG_VERSION)
             return;

            FaultLocationData.bMode=MAKEWORD(data[14], data[15]);
            FaultLocationData.wLocalPortB=MAKEWORD(data[16], data[17]);
            FaultLocationData.wLocalPortC=MAKEWORD(data[18], data[19]);

            FaultLocationData.wRemotePortB=MAKEWORD(data[20], data[21]);
            FaultLocationData.bIP4B=data[22];
            FaultLocationData.bIP3B=data[23];
            FaultLocationData.bIP2B=data[24];
            FaultLocationData.bIP1B=data[25];
            FaultLocationData.bMask4B=data[26];
            FaultLocationData.bMask3B=data[27];
            FaultLocationData.bMask2B=data[28];
            FaultLocationData.bMask1B=data[29];
            FaultLocationData.bRoteB=MAKEWORD(data[30], data[31]);
            FaultLocationData.bNetB=MAKEWORD(data[32], data[33]);


            FaultLocationData.wRemotePortC=MAKEWORD(data[34], data[35]);
            FaultLocationData.bIP4C=data[36];
            FaultLocationData.bIP3C=data[37];
            FaultLocationData.bIP2C=data[38];
            FaultLocationData.bIP1C=data[39];
            FaultLocationData.bMask4C=data[40];
            FaultLocationData.bMask3C=data[41];
            FaultLocationData.bMask2C=data[42];
            FaultLocationData.bMask1C=data[43];
            FaultLocationData.bRoteC=MAKEWORD(data[44], data[45]);
            FaultLocationData.bNetC=MAKEWORD(data[46], data[47]);

            bGetFaultLocationInCurrentPage=true;

            if(FaultLocationModeCom==NULL)
                return;

            FaultLocationModeCom->setEnabled(true);
            FaultLocationDeviceCom->setEnabled(true);
            pLineEditFaultLocationLocalPort->setEnabled(true);
            pLineEditFaultLocationRemotePort->setEnabled(true);
            pMasterIPAddr->setEnabled(true);
            pMasterMaskAddr->setEnabled(true);
            FaultLocationRouteCom->setEnabled(true);
            FaultLocationNetCom->setEnabled(true);
            pBtnFaultLocationSave->setEnabled(true);


            pLineEditFaultLocationLocalPort->setObjectName("");
            pLineEditFaultLocationRemotePort->setObjectName("");
            pMasterIPAddr->ip_part1_->setObjectName("");
            pMasterIPAddr->ip_part2_->setObjectName("");
            pMasterIPAddr->ip_part3_->setObjectName("");
            pMasterIPAddr->ip_part4_->setObjectName("");
            pMasterMaskAddr->ip_part1_->setObjectName("");
            pMasterMaskAddr->ip_part2_->setObjectName("");
            pMasterMaskAddr->ip_part3_->setObjectName("");
            pMasterMaskAddr->ip_part4_->setObjectName("");


            if(FaultLocationModeCom->count()==4)
               FaultLocationModeCom->removeItem((FaultLocationModeCom->count()-1));

            if(FaultLocationDeviceCom->count()==3)
               FaultLocationDeviceCom->removeItem((FaultLocationDeviceCom->count()-1));

            if(FaultLocationRouteCom->count()==3)
               FaultLocationRouteCom->removeItem((FaultLocationRouteCom->count()-1));

            if(FaultLocationNetCom->count()==4)
               FaultLocationNetCom->removeItem((FaultLocationNetCom->count()-1));


            if(iFaultLocationDeviceComSelection<FaultLocationDeviceCom->count())
               FaultLocationDeviceCom->setCurrentIndex(iFaultLocationDeviceComSelection);
            else
               FaultLocationDeviceCom->setCurrentIndex(0);

            //qDebug()<<iFaultLocationDeviceComSelection;


        }
        else if((0x12 == parameter))
        {
            if((moduleobject->GetVersion())<=MIN_ETH4_RUND_CFG_VERSION)
            iReadyRedundancenetNet=0;
            else
            iReadyRedundancenetNet=data[14];

            bGetRedundancenetNetInCurrentPage=true;

            if(bReadyProfnet)
                return;

            if((iReadyRedundancenetNet==1)||(iReadyRedundancenetNet==2))
            {
                pRedundanceCom->setCurrentIndex(iReadyRedundancenetNet);
            }
            else if(iReadyRedundancenetNet==0)
            {
                pRedundanceCom->setCurrentIndex(0);
            }

        }
        else if((0x05 == parameter))
        {
            //串口端口配置
            if (0x20 == (data[10]&0x20))
            {
                return;
            }

            BYTE count = data[14];
            BYTE num;
            for (BYTE i = 0; i < count; i++)
            {
                num = data[15+i*4];
                TSerialPara *cfgdata;
                bool        isInNums = false;   //该消息是否显示
                for(int cfgnum = 0 ;  cfgnum < SerialDatalist.length();cfgnum++)
                {
                    cfgdata = &(SerialDatalist[cfgnum]);
                    if(cfgdata->wPortID == num)
                    {
                        isInNums = true;
                        break;
                    }
                }
                if(!isInNums) continue;
                cfgdata->byDriver = data[17+i*4];
                cfgdata->wFlag = data[16+i*4];
                cfgdata->byBaud = data[18+i*4];

            }
            on_SerialLinkNumberCom_changed(SerialLinkNumberCom->currentText());
            SerialLinkNumberCom->setEnabled(true);
//            pBtnSerialSave->setEnabled(true);
        }

        else if((0x07 == parameter))
        {
            //网卡端口配置
            if (0x20 == (data[10]&0x20))
            {
                return;
            }

            WORD num;
            BYTE count = data[14];
            for (BYTE i = 0; i < count; i++)
            {
                num = MAKEWORD(data[16+i*10], data[15+i*10]);
                TEthCFGDat *cfgdata;
                bool        isInNums = false;   //该消息是否显示
                for(int cfgnum = 0 ;  cfgnum < EcfgDatalist.length();cfgnum++)
                {
                    cfgdata = &(EcfgDatalist[cfgnum]);
                    if(cfgdata->wPortID == num)
                    {
                        isInNums = true;
                        break;
                    }
                }
                if(!isInNums) continue;
                cfgdata->byprotocol = data[17+i*10];
                cfgdata->byMode = data[18+i*10];
                cfgdata->byIPPart[0] = data[19+i*10];
                cfgdata->byIPPart[1] = data[20+i*10];
                cfgdata->byIPPart[2] = data[21+i*10];
                cfgdata->byIPPart[3] = data[22+i*10];

                cfgdata->wPortNum = MAKEWORD(data[23+i*10], data[24+i*10]);

            }

            EcfgLinkNumberCom->setCurrentIndex(0);

            on_EcfgLinkNumberCom_changed(EcfgLinkNumberCom->currentText());
            EcfgLinkNumberCom->setEnabled(true);
        }

        else if((0x18 == parameter))
        {
            if (0x20 == (data[10]&0x20))
            {
                return;
            }


            WORD enable = MAKEWORD(data[14], data[15]);

            if(enable!=0)
               OAMenableCheckBox->setChecked(true);
            else
               OAMenableCheckBox->setChecked(false);


            ipEdittemp = pOAMPIPAddr;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[16]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[17]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[18]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[19]));


            ipEdittemp = pOAMSIPAddr;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[20]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[21]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[22]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[23]));

            bGetOAMinCurrentPage=true;

        }
        else if((0x10 == parameter))
        {
            if (0x20 == (data[10]&0x20))
            {
                return;
            }




            WORD zoneL = MAKEWORD(data[16], data[17]);
            WORD zoneH = MAKEWORD(data[14], data[15]);
            dzone =MAKEDWORD(zoneH,zoneL);

            WORD portNumberL = MAKEWORD(data[36], data[37]);
            WORD portNumberH = MAKEWORD(data[34], data[35]);
            portNumber =MAKEDWORD(portNumberH,portNumberL);

            WORD TimeIntervalL = MAKEWORD(data[40], data[41]);
            WORD TimeIntervalH = MAKEWORD(data[38], data[39]);
            TimeInterval =MAKEDWORD(TimeIntervalH,TimeIntervalL);


            WORD modeL = MAKEWORD(data[20], data[21]);
            WORD modeH = MAKEWORD(data[18], data[19]);
            DWORD mode =MAKEDWORD( modeH,modeL);

            SNTPModeCom->setCurrentIndex(mode-1);

            ipEdittemp = pSNTPIPAddr1;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[22]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[23]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[24]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[25]));

            ipEdittemp = pSNTPIPAddr2;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[26]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[27]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[28]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[29]));

            ipEdittemp = pSNTPIPAddr3;
            ipEdittemp->ip_part4_->setText(QString::number((BYTE)data[30]));
            ipEdittemp->ip_part3_->setText(QString::number((BYTE)data[31]));
            ipEdittemp->ip_part2_->setText(QString::number((BYTE)data[32]));
            ipEdittemp->ip_part1_->setText(QString::number((BYTE)data[33]));

            pLineEditSNTPIPPort->setText(QString::number(portNumber));
            pLineEditSNTPTimeinterval->setText(QString::number(TimeInterval));

            pBtnSNTPSave->setEnabled(true);


        }
        else if((13 == parameter))
        {
            if (0x20 == (data[10]&0x20))
            {
                return;
            }

            WORD ModbusMode = MAKEWORD(data[14], data[15]);

            ModbusMapSetCom->setEnabled(true);
            ModbusMapSaveButton->setEnabled(true);

            if(ModbusMode<3)
            {
                ModbusMapSetCom->setCurrentIndex(ModbusMode);
            }
            else
            {
                ModbusMapSetCom->setCurrentIndex(3);
            }


        }

    }
    else if(message.id == ID_SETCOMMADDRESS)
    {
        QByteArray data = message.data;
        BYTE parameter = data[13];

        if((0x01 == parameter))
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save ETH1 failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
                NoteBoxDeleteLater(QString(""),tr("Save ETH1 successfully."),this,QMessageBox::Information);
            }
        }
        if((0x02 == parameter))
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save ETH2 failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
                NoteBoxDeleteLater(QString(""),tr("Save ETH2 successfully."),this,QMessageBox::Information);
            }
        }
        if((0x0B == parameter))
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save ETH3 failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
                NoteBoxDeleteLater(QString(""),tr("Save ETH3 successfully."),this,QMessageBox::Information);
            }
        }
        if((0x0C == parameter))
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save ETH4 failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
                NoteBoxDeleteLater(QString(""),tr("Save ETH4 successfully."),this,QMessageBox::Information);
            }
        }
        if(0x03 == parameter)
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save Device Address failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
                NoteBoxDeleteLater(QString(""),tr("Save Device Address successfully."),this,QMessageBox::Information);
            }
        }
        if(0x07 == parameter)
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save ETH CFG failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("The ETH CFG Saved Successfully.You can restart the device now or manually later.Reboot now?"), QMessageBox::Yes | QMessageBox::No, NULL);


                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);

                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));

                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                    QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                     QPushButton:focus{background-color:rgb(85,170,255);}");

                if(messagea->exec() != QMessageBox::Yes)
                {
                    return;
                }

                  TRXMessage message;
                  message.type = 0;
                  message.id = ID_MODULERESET;
                  message.data[0] = 0;
                  emit sendCommunicationMessage(message);
            }
        }
        if(0x05 == parameter)
        {
            //serial cfg
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save Serial failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
//                NoteBox(QString(""),tr("Save Serial successfully.Protocol will be enabled by reboot"),this,QMessageBox::Information);

                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Save Serial successfully.Protocol will be enabled by reboot")+"\n"+tr("You can restart the device now or manually later.Reboot now?"), QMessageBox::Yes | QMessageBox::No, NULL);

                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);

                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));

                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                    QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                     QPushButton:focus{background-color:rgb(85,170,255);}");

                if(messagea->exec() != QMessageBox::Yes)
                {
                    return;
                }

                  TRXMessage message;
                  message.type = 0;
                  message.id = ID_MODULERESET;
                  message.data[0] = 0;
                  emit sendCommunicationMessage(message);
            }
        }
        if(0x18 == parameter)
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save AOM failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
                NoteBox(QString(""),tr("Save AOM successful"),this,QMessageBox::Information);

                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Save AOM successful.      Effects Will Be Take After Restart Manually!")+"\n"+tr("You can restart the device now or manually later.Reboot now?"), QMessageBox::Yes | QMessageBox::No, NULL);

                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);


                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));

                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                    QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                     QPushButton:focus{background-color:rgb(85,170,255);}");

                if(messagea->exec() != QMessageBox::Yes)
                {
                    return;
                }

                  TRXMessage message;
                  message.type = 0;
                  message.id = ID_MODULERESET;
                  message.data[0] = 0;
                  emit sendCommunicationMessage(message);
            }




        }
        if(0x10 == parameter)
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save SNTP failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
//                NoteBox(QString(""),tr("SNTP Be Saved successfully.      Effects Will Be Take After Restart Manually!"),this,QMessageBox::Information);

                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("SNTP Be Saved successfully.      Effects Will Be Take After Restart Manually!")+"\n"+tr("You can restart the device now or manually later.Reboot now?"), QMessageBox::Yes | QMessageBox::No, NULL);

                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);


                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));

                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                    QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                     QPushButton:focus{background-color:rgb(85,170,255);}");

                if(messagea->exec() != QMessageBox::Yes)
                {
                    return;
                }

                  TRXMessage message;
                  message.type = 0;
                  message.id = ID_MODULERESET;
                  message.data[0] = 0;
                  emit sendCommunicationMessage(message);
            }
        }
        if(0x12 == parameter)
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save Redundant Network Mode failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
//                NoteBox(QString(""),tr("Redundant Network Mode Be Saved successfully.      Effects Will Be Take After Restart Manually!"),this,QMessageBox::Information);

                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Redundant Network Mode Be Saved successfully.      Effects Will Be Take After Restart Manually!")+"\n"+tr("You can restart the device now or manually later.Reboot now?"), QMessageBox::Yes | QMessageBox::No, NULL);

                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);

                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));

                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                    QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                     QPushButton:focus{background-color:rgb(85,170,255);}");

                if(messagea->exec() != QMessageBox::Yes)
                {
                    return;
                }

                  TRXMessage message;
                  message.type = 0;
                  message.id = ID_MODULERESET;
                  message.data[0] = 0;
                  emit sendCommunicationMessage(message);
            }
        }
        if(0x13 == parameter)
        {
            on_pBtnFaultLocationRefresh_clicked();

            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save Fault Location failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
//                NoteBox(QString(""),tr("Fault Location Be Saved successfully.      Effects Will Be Take After Restart Manually!"),this,QMessageBox::Information);

                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Fault Location Be Saved successfully.      Effects Will Be Take After Restart Manually!")+"\n"+tr("You can restart the device now or manually later.Reboot now?"), QMessageBox::Yes | QMessageBox::No, NULL);

                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);

                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));

                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                    QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                     QPushButton:focus{background-color:rgb(85,170,255);}");

                if(messagea->exec() != QMessageBox::Yes)
                {
                    return;
                }

                  TRXMessage message;
                  message.type = 0;
                  message.id = ID_MODULERESET;
                  message.data[0] = 0;
                  emit sendCommunicationMessage(message);
            }

        }
        if(13 == parameter)
        {
            if(0x20 == (data[10]&0x20))
            {
                NoteBox(QString(""),tr("Save ModBus Mapping failed.Please check."),this,QMessageBox::Information);
            }
            else
            {
                //NoteBox(QString(""),tr("ModBus Mapping Be Saved successfully.      Effects Will Be Take After Restart Manually!"),this,QMessageBox::Information);

                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("ModBus Mapping Be Saved successfully.      Effects Will Be Take After Restart Manually!")+"\n"+tr("You can restart the device now or manually later.Reboot now?"), QMessageBox::Yes | QMessageBox::No, NULL);

                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);

                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));

                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                    QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                                     QPushButton:focus{background-color:rgb(85,170,255);}");

                if(messagea->exec() != QMessageBox::Yes)
                {
                    return;
                }

                  TRXMessage message;
                  message.type = 0;
                  message.id = ID_MODULERESET;
                  message.data[0] = 0;
                  emit sendCommunicationMessage(message);
            }

            ModbusMapSetComTimes=0;

            on_pBtnModbusMapRefresh_clicked();
        }
    }
    else if(message.id == ID_MODULESTATUS)
    {
        QByteArray data = message.data;
        if (0x20 == (data[10]&0x20))
        {
            return ;
        }
        else
        {
            QString strStatus;
            DWORD status;
            memcpy(&status, data.data()+ 39, 4);
            for (int i = 0; i < ethcomlength; i++)
            {
                BYTE bTmp;
                bTmp = (((BYTE)(status >> (i))) & 0x01);


                if (bTmp == 0)
                {
                    strStatus = tr("Ready");
                }
                else
                {
                    strStatus = tr("Fault");
                }

                StateTable->item(i, 3)->setText(strStatus);
            }
            for (int i = 0; i < serialcomlength; i++)
            {
                BYTE bTmp;
                bTmp = (((BYTE)(status >> (10 + i))) & 0x01);


                if (bTmp == 0)
                {
                    strStatus = tr("Ready");
                }
                else
                {
                    strStatus = tr("Fault");
                }

                StateTable->item(i + ethcomlength, 3)->setText(strStatus);
            }
        }
    }


}


void  KeyviaCommunicationWidget::on_pOAMenableCheckBox_clicked()
{

    if(OAMenableCheckBox->isChecked())
        OAMenableCheckBox->setCheckState(Qt::Unchecked);
    else
        OAMenableCheckBox->setCheckState(Qt::Checked);
}

bool KeyviaCommunicationWidget::event(QEvent *e)
{
    if(  e->type() == QEvent::KeyPress)
    {
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
        switch(ke->key())
        {
        case Qt::Key_ChannelUp:
            break;
        case Qt::Key_ChannelDown:
            break;
        case Qt::Key_Tab://数字键盘的Tab键
            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
            if((QCheckBox * )focusWidget() == OAMenableCheckBox)
                on_pOAMenableCheckBox_clicked();
            return true;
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
        case Qt::Key_Backspace:


            break;

        default:
            break;
        }
    }
    else if(e->type() == QEvent::KeyRelease)
    {
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
        switch(ke->key())
        {
        case Qt::Key_ChannelUp:
            break;
        case Qt::Key_ChannelDown:
            break;
        case Qt::Key_Tab://数字键盘的Tab键

            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
            return true;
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
            //Never do here
            break;

        default:
            break;
        }
    }

    return QWidget::event(e);
}






