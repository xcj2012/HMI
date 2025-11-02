#include "keyviastaterswidget.h"

KeyviaGooseStatus::KeyviaGooseStatus(QWidget *parent) : QWidget(parent)
{
    QHBoxLayout *mainLayout = new QHBoxLayout();
    setContentsMargins(0,0,0,0);
    mainLayout->setContentsMargins(0,0,0,0);
    setLayout(mainLayout);
    this->setAutoFillBackground(true);

    numberLabel=new QLabel(this);
    numberLabel->setAlignment(Qt::AlignLeft);
    nameLabel=new QLabel(this);
    onOffLabel=new QLabel(this);
    portLabel=new QLabel(this);
    netLabel=new QLabel(this);

    numberLabel->setFixedWidth(20);
    nameLabel->setFixedWidth(270);
    onOffLabel->setFixedWidth(30);
    portLabel->setFixedWidth(20);
    netLabel->setFixedWidth(20);

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    numberLabel->setPalette(paWhite);
    nameLabel->setPalette(paWhite);
    onOffLabel->setPalette(paWhite);
    portLabel->setPalette(paWhite);
    netLabel->setPalette(paWhite);

    numberLabel->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    nameLabel->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    onOffLabel->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    portLabel->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    netLabel->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);


    mainLayout->addWidget(numberLabel);
    mainLayout->addSpacing(3);
    mainLayout->addWidget(nameLabel);
    mainLayout->addSpacing(3);
    mainLayout->addWidget(netLabel);
    mainLayout->addSpacing(5);
    mainLayout->addWidget(onOffLabel);
    mainLayout->addSpacing(3);
    mainLayout->addWidget(portLabel);
    mainLayout->addStretch();





}

void KeyviaGooseStatus::loadStatus(GooseStatus *status)
{

    numberLabel->setText("");
    nameLabel->setText("");
    onOffLabel->setText("");
    portLabel->setText("");
    netLabel->setText("");


    numberLabel->setText(QString::number(status->number));
    nameLabel->setText(QString(status->strName));

    if(((status->status)&0x1)==1)
        onOffLabel->setText("OFF");
    else
        onOffLabel->setText("ON");

    if((((status->status)>>1)&0x3)==0x01)
        portLabel->setText("E1");
    else if((((status->status)>>1)&0x3)==0x10)
        portLabel->setText("E2");
    else if((((status->status)>>1)&0x3)==0x11)
        portLabel->setText("E3");

    if((((status->status)>>3)&0x1)==1)
        netLabel->setText("B");
    else
        netLabel->setText("A");
}


KeyviaStatersWidget::KeyviaStatersWidget(QWidget *parent) : QWidget(parent)
{
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    iPushVersionTimes=0;
    iClearDisableWDOGTimes=0;
    iPushDisableWDOGTimes=0;
    setupWidget();

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
}
void  KeyviaStatersWidget::setupWidget()
{
    QVBoxLayout *mainLayout = new QVBoxLayout();

    setContentsMargins(0,0,0,0);
    mainLayout->setContentsMargins(0,0,0,0);
    setLayout(mainLayout);
    this->setAutoFillBackground(true);


    statersTabWidget = new QTabWidget(this);
    mainLayout->addWidget(statersTabWidget);
#ifdef Q_OS_LINUX

    statersTabWidget->setStyleSheet("QTabWidge{color:rgb(255,255,255)}\
                                     QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                     QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                     QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                     QTabBar::tab{height:45}\
                                     TabBar::scroller {width:45;border:0;padding: 0px;}");


#else
    statersTabWidget->setStyleSheet("QTabWidge{color:rgb(255,255,255)}\
                                     QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                     QTabBar::tab{height:45}\
                                     QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                                     QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                     TabBar::scroller {width:45;border:0;padding: 0px;}");
#endif





    QScrollArea *area = new QScrollArea(this);
    area->setWidgetResizable(true);
    communicationCfgWidget = new QWidget(this);
    area->setWidget(communicationCfgWidget);

    //底部滑动条关闭
    area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    //右侧增宽滑动条的宽度
    area->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {width: 35px;}");

    QPalette pal_back(this->palette());
    pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_B_2));
    area->setPalette(pal_back);


    statersTabWidget->addTab(area,tr("Communication Status"));

    hardwareStateWidget = new QWidget(this);
    statersTabWidget->addTab(hardwareStateWidget,tr("Hardware Status"));

    aboutWidget = new QWidget(this);
    statersTabWidget->addTab(aboutWidget,tr("System"));
#ifdef Q_OS_LINUX
    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_B_2)+");";

      communicationCfgWidget->setStyleSheet(setStyleSheetstr);
      hardwareStateWidget->setStyleSheet(setStyleSheetstr);
      aboutWidget->setStyleSheet(setStyleSheetstr);
    }
    else
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G)+","
                                                 +QString::number(SCREEN_BACK_COLOR_B)+");";

      communicationCfgWidget->setStyleSheet(setStyleSheetstr);
      hardwareStateWidget->setStyleSheet(setStyleSheetstr);
      aboutWidget->setStyleSheet(setStyleSheetstr);
    }
#else
    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_R_2)+");";

      communicationCfgWidget->setStyleSheet(setStyleSheetstr);
      hardwareStateWidget->setStyleSheet(setStyleSheetstr);
      aboutWidget->setStyleSheet(setStyleSheetstr);
    }
    else
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G)+","
                                                 +QString::number(SCREEN_BACK_COLOR_R)+");";

      communicationCfgWidget->setStyleSheet(setStyleSheetstr);
      hardwareStateWidget->setStyleSheet(setStyleSheetstr);
      aboutWidget->setStyleSheet(setStyleSheetstr);
    }
#endif



    setStyleSheetstr="QGroupBox:title{color:rgb("+QString::number(TITLE_NAME_COLOR_R_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_G_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_B_2)+");}";

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
    statersTabWidget->setPalette(paWhite);
    setupCommunicationcfgWidget();
    QTimer::singleShot(100,this,SLOT(setupDataWidget()));

}
void  KeyviaStatersWidget::setupCommunicationcfgWidget()
{

    QVBoxLayout *comVLayout = new QVBoxLayout();
    comVLayout->setContentsMargins(0,0,0,0);
    communicationCfgWidget->setLayout(comVLayout);
    communicationCfgWidget->setAutoFillBackground(true);
    QPalette paWhite;

    if (iColorStyle==1)
     paWhite.setColor(QPalette::WindowText,Qt::white);
    else
     paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2)/*Qt::white*/);

    pEthHBox = new QHBoxLayout();
    pEth2HBox = new QHBoxLayout();
    pEth3HBox = new QHBoxLayout();
    pEth4HBox = new QHBoxLayout();
    pSerialHBox = new QHBoxLayout();
    pGooseStatusHBox = new QHBoxLayout();

    pEthHBox->setContentsMargins(0,0,0,0);
    pEth2HBox->setContentsMargins(0,0,0,0);
    pEth3HBox->setContentsMargins(0,0,0,0);
    pEth4HBox->setContentsMargins(0,0,0,0);
    pSerialHBox->setContentsMargins(0,0,0,0);
    pGooseStatusHBox->setContentsMargins(0,0,0,0);

    pEth1GBox = new QGroupBox(this);
    pEth2GBox = new QGroupBox(this);
    pEth3GBox = new QGroupBox(this);
    pEth4GBox = new QGroupBox(this);
    pSerialGBox = new QGroupBox(this);

    pEth1GBox->setContentsMargins(0,0,0,0);
    pEth2GBox->setContentsMargins(0,0,0,0);
    pEth3GBox->setContentsMargins(0,0,0,0);
    pEth4GBox->setContentsMargins(0,0,0,0);
    pSerialGBox->setContentsMargins(0,0,0,0);


    VFunctionBox = new QVBoxLayout();
    VGeneralBox = new QVBoxLayout();
    VEth1Box = new QVBoxLayout();
    VEth2Box = new QVBoxLayout();
    VEth3Box = new QVBoxLayout();
    VEth4Box = new QVBoxLayout();
    VSerialBox = new QVBoxLayout();

    VFunctionBox->setContentsMargins(0,0,0,0);
    VGeneralBox->setContentsMargins(0,0,0,0);
    VEth1Box->setContentsMargins(0,0,0,0);
    VEth2Box->setContentsMargins(0,0,0,0);
    VEth3Box->setContentsMargins(0,0,0,0);
    VEth4Box->setContentsMargins(0,0,0,0);
    VSerialBox->setContentsMargins(0,0,0,0);

    pEth1GBox->setLayout(VEth1Box);
    pEth2GBox->setLayout(VEth2Box);
    pEth3GBox->setLayout(VEth3Box);
    pEth4GBox->setLayout(VEth4Box);
    pSerialGBox->setLayout(VSerialBox);


    pEth1GBox->setTitle(tr("ETH1 Status"));
    pEth1GBox->setFixedWidth(430);
    pEth1GBox->setFlat(true);
    pEth1GBox->setAlignment(Qt::AlignCenter);


    if(iColorStyle==1)
    {
        pEth1GBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pEth1GBox->setStyleSheet(setStyleSheetstr);
    }

    pEth2GBox->setTitle(tr("ETH2 Status"));
    pEth2GBox->setFixedWidth(430);
    pEth2GBox->setFlat(true);
    pEth2GBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        if(bReadyProfnet)
            pEth2GBox->hide();
        else
            pEth2GBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        if(bReadyProfnet)
            pEth2GBox->hide();
        else
            pEth2GBox->setStyleSheet(setStyleSheetstr);
    }

    pEth3GBox->setTitle(tr("ETH3 Status"));
    pEth3GBox->setFixedWidth(430);
    pEth3GBox->setFlat(true);
    pEth3GBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        if(bReadyProfnet)
            pEth3GBox->hide();
        else
            pEth3GBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        if(bReadyProfnet)
            pEth3GBox->hide();
        else
            pEth3GBox->setStyleSheet(setStyleSheetstr);
    }

    pEth4GBox->setTitle(tr("ETH4 Status"));
    pEth4GBox->setFixedWidth(430);
    pEth4GBox->setFlat(true);
    pEth4GBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        if(bReadyProfnet)
            pEth4GBox->hide();
        else
            pEth4GBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        if(bReadyProfnet)
            pEth4GBox->hide();
        else
            pEth4GBox->setStyleSheet(setStyleSheetstr);
    }

    pEthHBox->addSpacing(10);
    pEthHBox->addWidget(pEth1GBox);
    pEthHBox->addStretch();
    pEth2HBox->addSpacing(10);
    pEth2HBox->addWidget(pEth2GBox);
    pEth2HBox->addStretch();

    pEth3HBox->addSpacing(10);
    pEth3HBox->addWidget(pEth3GBox);
    pEth3HBox->addStretch();

    pEth4HBox->addSpacing(10);
    pEth4HBox->addWidget(pEth4GBox);
    pEth4HBox->addStretch();

    pSerialGBox->setTitle(tr("Serial Status"));
    pSerialGBox->setFixedWidth(430);
    pSerialGBox->setFlat(true);
    pSerialGBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        pSerialGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pSerialGBox->setStyleSheet(setStyleSheetstr);
    }


    pSerialHBox->addSpacing(10);
    pSerialHBox->addWidget(pSerialGBox);
    pSerialHBox->addStretch();


    QHBoxLayout *pETH1_1HBox = new QHBoxLayout();
    pETH1_1Data = new QLabel(this);
    pETH1_1Data->setPalette(paWhite);
    pETH1_1 = new QLabel(this);
    pETH1_1->setPalette(paWhite);
    pETH1_1Info = new QLabel(this);
    pETH1_1Info->setPalette(paWhite);
    pETH1_1Pro = new QLabel(this);
    pETH1_1Pro->setPalette(paWhite);

    pETH1_1->setFixedWidth(7);
    pETH1_1Info->setFixedWidth(245);
    pETH1_1Pro->setFixedWidth(90);
    pETH1_1Data->setFixedWidth(62);

    pETH1_1->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_1Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_1Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_1Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_1HBox->addWidget(pETH1_1);
    pETH1_1HBox->addStretch();
    pETH1_1HBox->addWidget(pETH1_1Info);
    pETH1_1HBox->addStretch();
    pETH1_1HBox->addWidget(pETH1_1Pro);
    pETH1_1HBox->addStretch();
    pETH1_1HBox->addWidget(pETH1_1Data);

    QHBoxLayout *pETH1_2HBox = new QHBoxLayout();
    pETH1_2Data = new QLabel(this);
    pETH1_2Data->setPalette(paWhite);
    pETH1_2 = new QLabel(this);
    pETH1_2->setPalette(paWhite);
    pETH1_2Info = new QLabel(this);
    pETH1_2Info->setPalette(paWhite);
    pETH1_2Pro = new QLabel(this);
    pETH1_2Pro->setPalette(paWhite);

    pETH1_2->setFixedWidth(7);
    pETH1_2Info->setFixedWidth(245);
    pETH1_2Pro->setFixedWidth(90);
    pETH1_2Data->setFixedWidth(62);

    pETH1_2->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_2Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_2Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_2Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_2HBox->addWidget(pETH1_2);
    pETH1_2HBox->addStretch();
    pETH1_2HBox->addWidget(pETH1_2Info);
    pETH1_2HBox->addStretch();
    pETH1_2HBox->addWidget(pETH1_2Pro);
    pETH1_2HBox->addStretch();
    pETH1_2HBox->addWidget(pETH1_2Data);

    QHBoxLayout *pETH1_3HBox = new QHBoxLayout();
    pETH1_3Data = new QLabel(this);
    pETH1_3Data->setPalette(paWhite);
    pETH1_3 = new QLabel(this);
    pETH1_3->setPalette(paWhite);
    pETH1_3Info = new QLabel(this);
    pETH1_3Info->setPalette(paWhite);
    pETH1_3Pro = new QLabel(this);
    pETH1_3Pro->setPalette(paWhite);

    pETH1_3->setFixedWidth(7);
    pETH1_3Info->setFixedWidth(245);
    pETH1_3Pro->setFixedWidth(90);
    pETH1_3Data->setFixedWidth(62);

    pETH1_3->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_3Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_3Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_3Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_3HBox->addWidget(pETH1_3);
    pETH1_3HBox->addStretch();
    pETH1_3HBox->addWidget(pETH1_3Info);
    pETH1_3HBox->addStretch();
    pETH1_3HBox->addWidget(pETH1_3Pro);
    pETH1_3HBox->addStretch();
    pETH1_3HBox->addWidget(pETH1_3Data);

    QHBoxLayout *pETH1_4HBox = new QHBoxLayout();
    pETH1_4Data = new QLabel(this);
    pETH1_4Data->setPalette(paWhite);
    pETH1_4 = new QLabel(this);
    pETH1_4->setPalette(paWhite);
    pETH1_4Info = new QLabel(this);
    pETH1_4Info->setPalette(paWhite);
    pETH1_4Pro = new QLabel(this);
    pETH1_4Pro->setPalette(paWhite);

    pETH1_4->setFixedWidth(7);
    pETH1_4Info->setFixedWidth(245);
    pETH1_4Pro->setFixedWidth(90);
    pETH1_4Data->setFixedWidth(62);

    pETH1_4->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_4Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_4Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_4Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_4HBox->addWidget(pETH1_4);
    pETH1_4HBox->addStretch();
    pETH1_4HBox->addWidget(pETH1_4Info);
    pETH1_4HBox->addStretch();
    pETH1_4HBox->addWidget(pETH1_4Pro);
    pETH1_4HBox->addStretch();
    pETH1_4HBox->addWidget(pETH1_4Data);

    QHBoxLayout *pETH1_5HBox = new QHBoxLayout();
    pETH1_5Data = new QLabel(this);
    pETH1_5Data->setPalette(paWhite);
    pETH1_5 = new QLabel(this);
    pETH1_5->setPalette(paWhite);
    pETH1_5Info = new QLabel(this);
    pETH1_5Info->setPalette(paWhite);
    pETH1_5Pro = new QLabel(this);
    pETH1_5Pro->setPalette(paWhite);

    pETH1_5->setFixedWidth(7);
    pETH1_5Info->setFixedWidth(245);
    pETH1_5Pro->setFixedWidth(90);
    pETH1_5Data->setFixedWidth(62);

    pETH1_5->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_5Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_5Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_5Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_5HBox->addWidget(pETH1_5);
    pETH1_5HBox->addStretch();
    pETH1_5HBox->addWidget(pETH1_5Info);
    pETH1_5HBox->addStretch();
    pETH1_5HBox->addWidget(pETH1_5Pro);
    pETH1_5HBox->addStretch();
    pETH1_5HBox->addWidget(pETH1_5Data);

    VEth1Box->addLayout(pETH1_1HBox);
    VEth1Box->addLayout(pETH1_2HBox);
    VEth1Box->addLayout(pETH1_3HBox);
    VEth1Box->addLayout(pETH1_4HBox);
    VEth1Box->addLayout(pETH1_5HBox);


    QHBoxLayout *pETH2_1HBox = new QHBoxLayout();
    pETH2_1Data = new QLabel(this);
    pETH2_1Data->setPalette(paWhite);
    pETH2_1 = new QLabel(this);
    pETH2_1->setPalette(paWhite);
    pETH2_1Info = new QLabel(this);
    pETH2_1Info->setPalette(paWhite);
    pETH2_1Pro = new QLabel(this);
    pETH2_1Pro->setPalette(paWhite);

    pETH2_1->setFixedWidth(7);
    pETH2_1Info->setFixedWidth(245);
    pETH2_1Pro->setFixedWidth(90);
    pETH2_1Data->setFixedWidth(62);

    pETH2_1->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_1Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_1Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_1Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_1HBox->addWidget(pETH2_1);
    pETH2_1HBox->addStretch();
    pETH2_1HBox->addWidget(pETH2_1Info);
    pETH2_1HBox->addStretch();
    pETH2_1HBox->addWidget(pETH2_1Pro);
    pETH2_1HBox->addStretch();
    pETH2_1HBox->addWidget(pETH2_1Data);

    QHBoxLayout *pETH2_2HBox = new QHBoxLayout();
    pETH2_2Data = new QLabel(this);
    pETH2_2Data->setPalette(paWhite);
    pETH2_2 = new QLabel(this);
    pETH2_2->setPalette(paWhite);
    pETH2_2Info = new QLabel(this);
    pETH2_2Info->setPalette(paWhite);
    pETH2_2Pro = new QLabel(this);
    pETH2_2Pro->setPalette(paWhite);

    pETH2_2->setFixedWidth(7);
    pETH2_2Info->setFixedWidth(245);
    pETH2_2Pro->setFixedWidth(90);
    pETH2_2Data->setFixedWidth(62);

    pETH2_2->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_2Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_2Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_2Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_2HBox->addWidget(pETH2_2);
    pETH2_2HBox->addStretch();
    pETH2_2HBox->addWidget(pETH2_2Info);
    pETH2_2HBox->addStretch();
    pETH2_2HBox->addWidget(pETH2_2Pro);
    pETH2_2HBox->addStretch();
    pETH2_2HBox->addWidget(pETH2_2Data);

    QHBoxLayout *pETH2_3HBox = new QHBoxLayout();
    pETH2_3Data = new QLabel(this);
    pETH2_3Data->setPalette(paWhite);
    pETH2_3 = new QLabel(this);
    pETH2_3->setPalette(paWhite);
    pETH2_3Info = new QLabel(this);
    pETH2_3Info->setPalette(paWhite);
    pETH2_3Pro = new QLabel(this);
    pETH2_3Pro->setPalette(paWhite);

    pETH2_3->setFixedWidth(7);
    pETH2_3Info->setFixedWidth(245);
    pETH2_3Pro->setFixedWidth(90);
    pETH2_3Data->setFixedWidth(62);

    pETH2_3->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_3Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_3Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_3Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_3HBox->addWidget(pETH2_3);
    pETH2_3HBox->addStretch();
    pETH2_3HBox->addWidget(pETH2_3Info);
    pETH2_3HBox->addStretch();
    pETH2_3HBox->addWidget(pETH2_3Pro);
    pETH2_3HBox->addStretch();
    pETH2_3HBox->addWidget(pETH2_3Data);

    QHBoxLayout *pETH2_4HBox = new QHBoxLayout();
    pETH2_4Data = new QLabel(this);
    pETH2_4Data->setPalette(paWhite);
    pETH2_4 = new QLabel(this);
    pETH2_4->setPalette(paWhite);
    pETH2_4Info = new QLabel(this);
    pETH2_4Info->setPalette(paWhite);
    pETH2_4Pro = new QLabel(this);
    pETH2_4Pro->setPalette(paWhite);

    pETH2_4->setFixedWidth(7);
    pETH2_4Info->setFixedWidth(245);
    pETH2_4Pro->setFixedWidth(90);
    pETH2_4Data->setFixedWidth(62);

    pETH2_4->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_4Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_4Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_4Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_4HBox->addWidget(pETH2_4);
    pETH2_4HBox->addStretch();
    pETH2_4HBox->addWidget(pETH2_4Info);
    pETH2_4HBox->addStretch();
    pETH2_4HBox->addWidget(pETH2_4Pro);
    pETH2_4HBox->addStretch();
    pETH2_4HBox->addWidget(pETH2_4Data);

    QHBoxLayout *pETH2_5HBox = new QHBoxLayout();
    pETH2_5Data = new QLabel(this);
    pETH2_5Data->setPalette(paWhite);
    pETH2_5 = new QLabel(this);
    pETH2_5->setPalette(paWhite);
    pETH2_5Info = new QLabel(this);
    pETH2_5Info->setPalette(paWhite);
    pETH2_5Pro = new QLabel(this);
    pETH2_5Pro->setPalette(paWhite);

    pETH2_5->setFixedWidth(7);
    pETH2_5Info->setFixedWidth(245);
    pETH2_5Pro->setFixedWidth(90);
    pETH2_5Data->setFixedWidth(62);

    pETH2_5->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_5Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_5Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_5Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_5HBox->addWidget(pETH2_5);
    pETH2_5HBox->addStretch();
    pETH2_5HBox->addWidget(pETH2_5Info);
    pETH2_5HBox->addStretch();
    pETH2_5HBox->addWidget(pETH2_5Pro);
    pETH2_5HBox->addStretch();
    pETH2_5HBox->addWidget(pETH2_5Data);

    VEth2Box->addLayout(pETH2_1HBox);
    VEth2Box->addLayout(pETH2_2HBox);
    VEth2Box->addLayout(pETH2_3HBox);
    VEth2Box->addLayout(pETH2_4HBox);
    VEth2Box->addLayout(pETH2_5HBox);

    QHBoxLayout *pEth3_1HBox = new QHBoxLayout();
    pETH3_1Data = new QLabel(this);
    pETH3_1Data->setPalette(paWhite);
    pETH3_1 = new QLabel(this);
    pETH3_1->setPalette(paWhite);
    pETH3_1Info = new QLabel(this);
    pETH3_1Info->setPalette(paWhite);
    pETH3_1Pro = new QLabel(this);
    pETH3_1Pro->setPalette(paWhite);

    pETH3_1->setFixedWidth(7);
    pETH3_1Info->setFixedWidth(245);
    pETH3_1Pro->setFixedWidth(90);
    pETH3_1Data->setFixedWidth(62);

    pETH3_1->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_1Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_1Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_1Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_1HBox->addWidget(pETH3_1);
    pEth3_1HBox->addStretch();
    pEth3_1HBox->addWidget(pETH3_1Info);
    pEth3_1HBox->addStretch();
    pEth3_1HBox->addWidget(pETH3_1Pro);
    pEth3_1HBox->addStretch();
    pEth3_1HBox->addWidget(pETH3_1Data);

    QHBoxLayout *pEth3_2HBox = new QHBoxLayout();
    pETH3_2Data = new QLabel(this);
    pETH3_2Data->setPalette(paWhite);
    pETH3_2 = new QLabel(this);
    pETH3_2->setPalette(paWhite);
    pETH3_2Info = new QLabel(this);
    pETH3_2Info->setPalette(paWhite);
    pETH3_2Pro = new QLabel(this);
    pETH3_2Pro->setPalette(paWhite);

    pETH3_2->setFixedWidth(7);
    pETH3_2Info->setFixedWidth(245);
    pETH3_2Pro->setFixedWidth(90);
    pETH3_2Data->setFixedWidth(62);

    pETH3_2->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_2Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_2Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_2Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_2HBox->addWidget(pETH3_2);
    pEth3_2HBox->addStretch();
    pEth3_2HBox->addWidget(pETH3_2Info);
    pEth3_2HBox->addStretch();
    pEth3_2HBox->addWidget(pETH3_2Pro);
    pEth3_2HBox->addStretch();
    pEth3_2HBox->addWidget(pETH3_2Data);

    QHBoxLayout *pEth3_3HBox = new QHBoxLayout();
    pETH3_3Data = new QLabel(this);
    pETH3_3Data->setPalette(paWhite);
    pETH3_3 = new QLabel(this);
    pETH3_3->setPalette(paWhite);
    pETH3_3Info = new QLabel(this);
    pETH3_3Info->setPalette(paWhite);
    pETH3_3Pro = new QLabel(this);
    pETH3_3Pro->setPalette(paWhite);

    pETH3_3->setFixedWidth(7);
    pETH3_3Info->setFixedWidth(245);
    pETH3_3Pro->setFixedWidth(90);
    pETH3_3Data->setFixedWidth(62);

    pETH3_3->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_3Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_3Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_3Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_3HBox->addWidget(pETH3_3);
    pEth3_3HBox->addStretch();
    pEth3_3HBox->addWidget(pETH3_3Info);
    pEth3_3HBox->addStretch();
    pEth3_3HBox->addWidget(pETH3_3Pro);
    pEth3_3HBox->addStretch();
    pEth3_3HBox->addWidget(pETH3_3Data);

    QHBoxLayout *pEth3_4HBox = new QHBoxLayout();
    pETH3_4Data = new QLabel(this);
    pETH3_4Data->setPalette(paWhite);
    pETH3_4 = new QLabel(this);
    pETH3_4->setPalette(paWhite);
    pETH3_4Info = new QLabel(this);
    pETH3_4Info->setPalette(paWhite);
    pETH3_4Pro = new QLabel(this);
    pETH3_4Pro->setPalette(paWhite);

    pETH3_4->setFixedWidth(7);
    pETH3_4Info->setFixedWidth(245);
    pETH3_4Pro->setFixedWidth(90);
    pETH3_4Data->setFixedWidth(62);

    pETH3_4->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_4Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_4Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_4Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_4HBox->addWidget(pETH3_4);
    pEth3_4HBox->addStretch();
    pEth3_4HBox->addWidget(pETH3_4Info);
    pEth3_4HBox->addStretch();
    pEth3_4HBox->addWidget(pETH3_4Pro);
    pEth3_4HBox->addStretch();
    pEth3_4HBox->addWidget(pETH3_4Data);

    QHBoxLayout *pEth3_5HBox = new QHBoxLayout();
    pETH3_5Data = new QLabel(this);
    pETH3_5Data->setPalette(paWhite);
    pETH3_5 = new QLabel(this);
    pETH3_5->setPalette(paWhite);
    pETH3_5Info = new QLabel(this);
    pETH3_5Info->setPalette(paWhite);
    pETH3_5Pro = new QLabel(this);
    pETH3_5Pro->setPalette(paWhite);

    pETH3_5->setFixedWidth(7);
    pETH3_5Info->setFixedWidth(245);
    pETH3_5Pro->setFixedWidth(90);
    pETH3_5Data->setFixedWidth(62);

    pETH3_5->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_5Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_5Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_5Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_5HBox->addWidget(pETH3_5);
    pEth3_5HBox->addStretch();
    pEth3_5HBox->addWidget(pETH3_5Info);
    pEth3_5HBox->addStretch();
    pEth3_5HBox->addWidget(pETH3_5Pro);
    pEth3_5HBox->addStretch();
    pEth3_5HBox->addWidget(pETH3_5Data);

    VEth3Box->addLayout(pEth3_1HBox);
    VEth3Box->addLayout(pEth3_2HBox);
    VEth3Box->addLayout(pEth3_3HBox);
    VEth3Box->addLayout(pEth3_4HBox);
    VEth3Box->addLayout(pEth3_5HBox);


    QHBoxLayout *pEth4_1HBox = new QHBoxLayout();
    pETH4_1Data = new QLabel(this);
    pETH4_1Data->setPalette(paWhite);
    pETH4_1 = new QLabel(this);
    pETH4_1->setPalette(paWhite);
    pETH4_1Info = new QLabel(this);
    pETH4_1Info->setPalette(paWhite);
    pETH4_1Pro = new QLabel(this);
    pETH4_1Pro->setPalette(paWhite);

    pETH4_1->setFixedWidth(7);
    pETH4_1Info->setFixedWidth(245);
    pETH4_1Pro->setFixedWidth(90);
    pETH4_1Data->setFixedWidth(62);

    pETH4_1->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_1Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_1Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_1Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth4_1HBox->addWidget(pETH4_1);
    pEth4_1HBox->addStretch();
    pEth4_1HBox->addWidget(pETH4_1Info);
    pEth4_1HBox->addStretch();
    pEth4_1HBox->addWidget(pETH4_1Pro);
    pEth4_1HBox->addStretch();
    pEth4_1HBox->addWidget(pETH4_1Data);

    QHBoxLayout *pEth4_2HBox = new QHBoxLayout();
    pETH4_2Data = new QLabel(this);
    pETH4_2Data->setPalette(paWhite);
    pETH4_2 = new QLabel(this);
    pETH4_2->setPalette(paWhite);
    pETH4_2Info = new QLabel(this);
    pETH4_2Info->setPalette(paWhite);
    pETH4_2Pro = new QLabel(this);
    pETH4_2Pro->setPalette(paWhite);

    pETH4_2->setFixedWidth(7);
    pETH4_2Info->setFixedWidth(245);
    pETH4_2Pro->setFixedWidth(90);
    pETH4_2Data->setFixedWidth(62);

    pETH4_2->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_2Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_2Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_2Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth4_2HBox->addWidget(pETH4_2);
    pEth4_2HBox->addStretch();
    pEth4_2HBox->addWidget(pETH4_2Info);
    pEth4_2HBox->addStretch();
    pEth4_2HBox->addWidget(pETH4_2Pro);
    pEth4_2HBox->addStretch();
    pEth4_2HBox->addWidget(pETH4_2Data);

    QHBoxLayout *pEth4_3HBox = new QHBoxLayout();
    pETH4_3Data = new QLabel(this);
    pETH4_3Data->setPalette(paWhite);
    pETH4_3 = new QLabel(this);
    pETH4_3->setPalette(paWhite);
    pETH4_3Info = new QLabel(this);
    pETH4_3Info->setPalette(paWhite);
    pETH4_3Pro = new QLabel(this);
    pETH4_3Pro->setPalette(paWhite);

    pETH4_3->setFixedWidth(7);
    pETH4_3Info->setFixedWidth(245);
    pETH4_3Pro->setFixedWidth(90);
    pETH4_3Data->setFixedWidth(62);

    pETH4_3->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_3Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_3Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_3Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth4_3HBox->addWidget(pETH4_3);
    pEth4_3HBox->addStretch();
    pEth4_3HBox->addWidget(pETH4_3Info);
    pEth4_3HBox->addStretch();
    pEth4_3HBox->addWidget(pETH4_3Pro);
    pEth4_3HBox->addStretch();
    pEth4_3HBox->addWidget(pETH4_3Data);

    QHBoxLayout *pEth4_4HBox = new QHBoxLayout();
    pETH4_4Data = new QLabel(this);
    pETH4_4Data->setPalette(paWhite);
    pETH4_4 = new QLabel(this);
    pETH4_4->setPalette(paWhite);
    pETH4_4Info = new QLabel(this);
    pETH4_4Info->setPalette(paWhite);
    pETH4_4Pro = new QLabel(this);
    pETH4_4Pro->setPalette(paWhite);

    pETH4_4->setFixedWidth(7);
    pETH4_4Info->setFixedWidth(245);
    pETH4_4Pro->setFixedWidth(90);
    pETH4_4Data->setFixedWidth(62);

    pETH4_4->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_4Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_4Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_4Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth4_4HBox->addWidget(pETH4_4);
    pEth4_4HBox->addStretch();
    pEth4_4HBox->addWidget(pETH4_4Info);
    pEth4_4HBox->addStretch();
    pEth4_4HBox->addWidget(pETH4_4Pro);
    pEth4_4HBox->addStretch();
    pEth4_4HBox->addWidget(pETH4_4Data);

    QHBoxLayout *pEth4_5HBox = new QHBoxLayout();
    pETH4_5Data = new QLabel(this);
    pETH4_5Data->setPalette(paWhite);
    pETH4_5 = new QLabel(this);
    pETH4_5->setPalette(paWhite);
    pETH4_5Info = new QLabel(this);
    pETH4_5Info->setPalette(paWhite);
    pETH4_5Pro = new QLabel(this);
    pETH4_5Pro->setPalette(paWhite);

    pETH4_5->setFixedWidth(7);
    pETH4_5Info->setFixedWidth(245);
    pETH4_5Pro->setFixedWidth(90);
    pETH4_5Data->setFixedWidth(62);

    pETH4_5->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_5Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_5Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH4_5Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth4_5HBox->addWidget(pETH4_5);
    pEth4_5HBox->addStretch();
    pEth4_5HBox->addWidget(pETH4_5Info);
    pEth4_5HBox->addStretch();
    pEth4_5HBox->addWidget(pETH4_5Pro);
    pEth4_5HBox->addStretch();
    pEth4_5HBox->addWidget(pETH4_5Data);

    VEth4Box->addLayout(pEth4_1HBox);
    VEth4Box->addLayout(pEth4_2HBox);
    VEth4Box->addLayout(pEth4_3HBox);
    VEth4Box->addLayout(pEth4_4HBox);
    VEth4Box->addLayout(pEth4_5HBox);

    QHBoxLayout *pSerial1HBox = new QHBoxLayout();
    pSerial1Data = new QLabel(this);
    pSerial1Data->setPalette(paWhite);
    pSerial1 = new QLabel(this);
    pSerial1->setPalette(paWhite);
    pSerial1Info = new QLabel(this);
    pSerial1Info->setPalette(paWhite);
    pSerial1Pro = new QLabel(this);
    pSerial1Pro->setPalette(paWhite);

    pSerial1->setFixedWidth(7);
    pSerial1Info->setFixedWidth(245);
    pSerial1Pro->setFixedWidth(90);
    pSerial1Data->setFixedWidth(62);

    pSerial1->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial1Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial1Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial1Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pSerial1HBox->addWidget(pSerial1);
    pSerial1HBox->addStretch();
    pSerial1HBox->addWidget(pSerial1Info);
    pSerial1HBox->addStretch();
    pSerial1HBox->addWidget(pSerial1Pro);
    pSerial1HBox->addStretch();
    pSerial1HBox->addWidget(pSerial1Data);

    QHBoxLayout *pSerial2HBox = new QHBoxLayout();
    pSerial2Data = new QLabel(this);
    pSerial2Data->setPalette(paWhite);
    pSerial2 = new QLabel(this);
    pSerial2->setPalette(paWhite);
    pSerial2Info = new QLabel(this);
    pSerial2Info->setPalette(paWhite);
    pSerial2Pro = new QLabel(this);
    pSerial2Pro->setPalette(paWhite);

    pSerial2->setFixedWidth(7);
    pSerial2Info->setFixedWidth(245);
    pSerial2Pro->setFixedWidth(90);
    pSerial2Data->setFixedWidth(62);

    pSerial2->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial2Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial2Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial2Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pSerial2HBox->addWidget(pSerial2);
    pSerial2HBox->addStretch();
    pSerial2HBox->addWidget(pSerial2Info);
    pSerial2HBox->addStretch();
    pSerial2HBox->addWidget(pSerial2Pro);
    pSerial2HBox->addStretch();
    pSerial2HBox->addWidget(pSerial2Data);

    VSerialBox->addLayout(pSerial1HBox);
    VSerialBox->addLayout(pSerial2HBox);

    GooseStatusVLayout = new QVBoxLayout(this);
    GooseStatusGBox=new QGroupBox(this);
    GooseStatusGBox->setFixedWidth(430);
    GooseStatusGBox->setFlat(true);
    GooseStatusGBox->setAlignment(Qt::AlignCenter);

    GooseStatusGBox->setVisible(false);

    if(iColorStyle==1)
    {
        GooseStatusGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        GooseStatusGBox->setStyleSheet(setStyleSheetstr);
    }
    GooseStatusGBox->setTitle(tr("Goose Status"));

    GooseStatusGBox->setLayout(GooseStatusVLayout);
    GooseStatusGBox->setContentsMargins(0,0,0,0);


    pGooseStatusHBox->addSpacing(12);
    pGooseStatusHBox->addWidget(GooseStatusGBox);
    pGooseStatusHBox->addStretch();

    comVLayout->setSpacing(9);
    comVLayout->addLayout(pEthHBox);
    comVLayout->addLayout(pEth2HBox);
    comVLayout->addLayout(pEth3HBox);
    comVLayout->addLayout(pEth4HBox);
    comVLayout->addLayout(pSerialHBox);
    comVLayout->addLayout(pGooseStatusHBox);
    comVLayout->addStretch();


    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
    {
        GooseStatusGBox->setVisible(true);

        getGooseStatusTimer = new QTimer(this);
        connect(getGooseStatusTimer, SIGNAL(timeout()), this, SLOT(getGooseStatusSlot()));
        getGooseStatusTimer->start(1000);
    }

    pEth2GBox->hide();
    pEth3GBox->hide();
    pEth4GBox->hide();

}

void  KeyviaStatersWidget::setupHardwareStateWidget()
{
    QVBoxLayout *hardwareVLayout = new QVBoxLayout();
    hardwareVLayout->setContentsMargins(20,0,20,0);
    hardwareStateWidget->setLayout(hardwareVLayout);
    hardwareStateWidget->setAutoFillBackground(true);

    GooseMaxCount=0;

    QPalette paWhite;
    if (iColorStyle==1)
     paWhite.setColor(QPalette::WindowText,Qt::white);
    else
     paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2)/*Qt::white*/);

    hardwareVLayout->setSpacing(0);



    QGroupBox *pEnvironmentGBox = new QGroupBox(this);
    pEnvironmentGBox->setContentsMargins(0,0,0,0);
    QVBoxLayout *pEnvironmentVBox = new QVBoxLayout();
    pEnvironmentGBox->setLayout(pEnvironmentVBox);
    pEnvironmentVBox->setSpacing(1);

    pEnvironmentGBox->setTitle(tr("Environment Values"));
    pEnvironmentGBox->setFixedWidth(440);
    pEnvironmentGBox->setFlat(true);
    pEnvironmentGBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        pEnvironmentGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pEnvironmentGBox->setStyleSheet(setStyleSheetstr);
    }

    pHBoxCPUT = new QHBoxLayout();
    pLabelCPUT = new QLabel(this);
    pLabelCPUTName = new QLabel(this);
    pLabelCPUT->setPalette(paWhite);
    pLabelCPUTName->setPalette(paWhite);
    pLabelCPUTName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxCPUT->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxCPUT->addWidget(pLabelCPUTName);
    pHBoxCPUT->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxCPUT->addWidget(pLabelCPUT);
    pHBoxCPUT->addStretch();
    pEnvironmentVBox->addLayout(pHBoxCPUT);

    pHBoxAnalogT = new QHBoxLayout();
    pLabelAnalogT = new QLabel(this);
    pLabelAnalogTName = new QLabel(this);
    pLabelAnalogT->setPalette(paWhite);
    pLabelAnalogTName->setPalette(paWhite);
    pLabelAnalogTName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxAnalogT->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxAnalogT->addWidget(pLabelAnalogTName);
    pHBoxAnalogT->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxAnalogT->addWidget(pLabelAnalogT);
    pHBoxAnalogT->addStretch();
    pEnvironmentVBox->addLayout(pHBoxAnalogT);

    pHBoxAnalogH = new QHBoxLayout();
    pLabelAnalogH = new QLabel(this);
    pLabelAnalogHName = new QLabel(this);
    pLabelAnalogH->setPalette(paWhite);
    pLabelAnalogHName->setPalette(paWhite);
    pLabelAnalogHName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxAnalogH->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxAnalogH->addWidget(pLabelAnalogHName);
    pHBoxAnalogH->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxAnalogH->addWidget(pLabelAnalogH);
    pHBoxAnalogH->addStretch();
    pEnvironmentVBox->addLayout(pHBoxAnalogH);

    pHBoxPowerT = new QHBoxLayout();
    pLabelPowerT = new QLabel(this);
    pLabelPowerTName = new QLabel(this);
    pLabelPowerT->setPalette(paWhite);
    pLabelPowerTName->setPalette(paWhite);
    pLabelPowerTName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxPowerT->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxPowerT->addWidget(pLabelPowerTName);
    pHBoxPowerT->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxPowerT->addWidget(pLabelPowerT);
    pHBoxPowerT->addStretch();
    pEnvironmentVBox->addLayout(pHBoxPowerT);

    pHBoxPowerH = new QHBoxLayout();
    pLabelPowerH = new QLabel(this);
    pLabelPowerHName = new QLabel(this);
    pLabelPowerH->setPalette(paWhite);
    pLabelPowerHName->setPalette(paWhite);
    pLabelPowerHName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxPowerH->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxPowerH->addWidget(pLabelPowerHName);
    pHBoxPowerH->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxPowerH->addWidget(pLabelPowerH);
    pHBoxPowerH->addStretch();
    pEnvironmentVBox->addLayout(pHBoxPowerH);

    QGroupBox *pSupperCapacitorGBox = new QGroupBox(this);
    pSupperCapacitorGBox->setContentsMargins(0,0,0,0);
    QVBoxLayout *pSupperCapacitorVBox = new QVBoxLayout();
    pSupperCapacitorGBox->setLayout(pSupperCapacitorVBox);

    pSupperCapacitorVBox->setSpacing(2);
    pSupperCapacitorGBox->setTitle(tr("Super Capacitor"));
    pSupperCapacitorGBox->setFixedWidth(440);
    pSupperCapacitorGBox->setFlat(true);
    pSupperCapacitorGBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        pSupperCapacitorGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pSupperCapacitorGBox->setStyleSheet(setStyleSheetstr);
    }

    //waite for ready
#ifdef NO_SUPPER
    pSupperCapacitorGBox->hide();
#endif

    pHBoxSupperCapatitorLabel = new QHBoxLayout();
    pLabelSupperCapatitorTime = new QLabel(this);
    pLabelSupperCapatitorTime->setPalette(paWhite);
    pHBoxSupperCapatitorLabel->addStretch();
    pHBoxSupperCapatitorLabel->addWidget(pLabelSupperCapatitorTime);
    pHBoxSupperCapatitorLabel->addStretch();

    pSupperCapacitorVBox->addLayout(pHBoxSupperCapatitorLabel);

    pSupperCapacitorVBox->addSpacing(5);

    pHBoxSupperCapatitorT = new QHBoxLayout();
    pLabelSupperCapatitorT = new QLabel(this);
    pLabelSupperCapatitorTName = new QLabel(this);
    pLabelSupperCapatitorT->setPalette(paWhite);
    pLabelSupperCapatitorTName->setPalette(paWhite);
    pLabelSupperCapatitorTName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxSupperCapatitorT->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxSupperCapatitorT->addWidget(pLabelSupperCapatitorTName);
    pHBoxSupperCapatitorT->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxSupperCapatitorT->addWidget(pLabelSupperCapatitorT);
    pHBoxSupperCapatitorT->addStretch();
    pSupperCapacitorVBox->addLayout(pHBoxSupperCapatitorT);

    pHBoxSupperCapatitorESR = new QHBoxLayout();
    pLabelSupperCapatitorESR = new QLabel(this);
    pLabelSupperCapatitorESRName = new QLabel(this);
    pLabelSupperCapatitorESR->setPalette(paWhite);
    pLabelSupperCapatitorESRName->setPalette(paWhite);
    pLabelSupperCapatitorESRName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxSupperCapatitorESR->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxSupperCapatitorESR->addWidget(pLabelSupperCapatitorESRName);
    pHBoxSupperCapatitorESR->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxSupperCapatitorESR->addWidget(pLabelSupperCapatitorESR);
    pHBoxSupperCapatitorESR->addStretch();
    pSupperCapacitorVBox->addLayout(pHBoxSupperCapatitorESR);

    pHBoxSupperCapatitorCap = new QHBoxLayout();
    pLabelSupperCapatitorCap = new QLabel(this);
    pLabelSupperCapatitorCapName = new QLabel(this);
    pLabelSupperCapatitorCap->setPalette(paWhite);
    pLabelSupperCapatitorCapName->setPalette(paWhite);
    pLabelSupperCapatitorCapName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxSupperCapatitorCap->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxSupperCapatitorCap->addWidget(pLabelSupperCapatitorCapName);
    pHBoxSupperCapatitorCap->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxSupperCapatitorCap->addWidget(pLabelSupperCapatitorCap);
    pHBoxSupperCapatitorCap->addStretch();
    pSupperCapacitorVBox->addLayout(pHBoxSupperCapatitorCap);


    pHBoxSupperCapatitorLife  = new QHBoxLayout();
    pLabelSupperCapatitorLife = new QLabel(this);
    pLabelSupperCapatitorLifeName = new QLabel(this);
    pLabelSupperCapatitorLife->setPalette(paWhite);
    pLabelSupperCapatitorLifeName->setPalette(paWhite);
    pLabelSupperCapatitorLifeName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxSupperCapatitorLife->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxSupperCapatitorLife->addWidget(pLabelSupperCapatitorLifeName);
    pHBoxSupperCapatitorLife->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxSupperCapatitorLife->addWidget(pLabelSupperCapatitorLife);
    pHBoxSupperCapatitorLife->addStretch();

    pSupperCapacitorVBox->addLayout(pHBoxSupperCapatitorLife);
    pHBoxSupperCapatitorLifeESR = new QHBoxLayout();
    pLabelSupperCapatitorLifeESR = new QLabel(this);
    pLabelSupperCapatitorLifeESRName = new QLabel(this);
    pLabelSupperCapatitorLifeESR->setPalette(paWhite);
    pLabelSupperCapatitorLifeESRName->setPalette(paWhite);
    pLabelSupperCapatitorLifeESRName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxSupperCapatitorLifeESR->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxSupperCapatitorLifeESR->addWidget(pLabelSupperCapatitorLifeESRName);
    pHBoxSupperCapatitorLifeESR->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxSupperCapatitorLifeESR->addWidget(pLabelSupperCapatitorLifeESR);
    pHBoxSupperCapatitorLifeESR->addStretch();
    pSupperCapacitorVBox->addLayout(pHBoxSupperCapatitorLifeESR);

    pHBoxSupperCapatitorLifeCap = new QHBoxLayout();
    pLabelSupperCapatitorLifeCap = new QLabel(this);
    pLabelSupperCapatitorLifeCapName = new QLabel(this);
    pLabelSupperCapatitorLifeCap->setPalette(paWhite);
    pLabelSupperCapatitorLifeCapName->setPalette(paWhite);
    pLabelSupperCapatitorLifeCapName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxSupperCapatitorLifeCap->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxSupperCapatitorLifeCap->addWidget(pLabelSupperCapatitorLifeCapName);
    pHBoxSupperCapatitorLifeCap->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxSupperCapatitorLifeCap->addWidget(pLabelSupperCapatitorLifeCap);
    pHBoxSupperCapatitorLifeCap->addStretch();
    pSupperCapacitorVBox->addLayout(pHBoxSupperCapatitorLifeCap);

    if(!bDebugMode)
    {
        pLabelSupperCapatitorTName->hide();
        pLabelSupperCapatitorT->hide();
        pLabelSupperCapatitorESRName->hide();
        pLabelSupperCapatitorESR->hide();
        pLabelSupperCapatitorCapName->hide();
        pLabelSupperCapatitorCap->hide();
        pLabelSupperCapatitorLifeESRName->hide();
        pLabelSupperCapatitorLifeESR->hide();
        pLabelSupperCapatitorLifeCapName->hide();
        pLabelSupperCapatitorLifeCap->hide();
    }


    QGroupBox *pAOstatarGBox = new QGroupBox(this);
    pAOstatarGBox->setContentsMargins(0,0,0,0);

    pAOstatarGBox->setTitle(tr("IRIG-B"));
    pAOstatarGBox->setFixedWidth(440);
    pAOstatarGBox->setFlat(true);
    pAOstatarGBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        pAOstatarGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pAOstatarGBox->setStyleSheet(setStyleSheetstr);
    }


    QLabel      *pLabelLisenseName_2;
    //QLabel      *pLabelLisenseInfo_2;
    QHBoxLayout *pHBoxLisense_2 = new QHBoxLayout();
    pLabelLisenseName_2 = new QLabel(this);
    pLabelLisenseName_2->setPalette(paWhite);
    pLabelLisenseName_2->setFixedWidth(HARDWARE_WIDTH_NAME);

    pHBoxLisense_2->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxLisense_2->addWidget(pLabelLisenseName_2);
    pHBoxLisense_2->addSpacing(HARDWARE_WIDTH_SPACE);

    pLabelLisenseInfo_2 = new QLabel(this);
    pLabelLisenseInfo_2->setPalette(paWhite);
    pHBoxLisense_2->addWidget(pLabelLisenseInfo_2);
    pLabelLisenseName_2->setText(tr("IRIG-B:"));

    QString strStatusInvalid1 = tr("Void");
    QString strStatusValid1 = tr("Valid");


    if(bIRIGBValid_Invalid)
        pLabelLisenseInfo_2->setText(strStatusValid1);
    else
        pLabelLisenseInfo_2->setText(strStatusInvalid1);

    pAOstatarGBox->setLayout(pHBoxLisense_2);


    QGroupBox *pScreentypeGBox = new QGroupBox(this);
    pScreentypeGBox->setContentsMargins(0,0,0,0);

    pScreentypeGBox->setTitle(tr("Touch Screen Type"));
    pScreentypeGBox->setFixedWidth(440);
    pScreentypeGBox->setFlat(true);
    pScreentypeGBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        pScreentypeGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pScreentypeGBox->setStyleSheet(setStyleSheetstr);
    }


    QLabel      *pLabelScreentypeName;
    QLabel      *pLabelScreentypeInfo;
    QHBoxLayout *pHBoxScreentype = new QHBoxLayout();
    pLabelScreentypeName = new QLabel(this);
    pLabelScreentypeName->setPalette(paWhite);
    pLabelScreentypeName->setFixedWidth(HARDWARE_WIDTH_NAME);

    pHBoxScreentype->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxScreentype->addWidget(pLabelScreentypeName);
    pHBoxScreentype->addSpacing(HARDWARE_WIDTH_SPACE);

    pLabelScreentypeInfo = new QLabel(this);
    pLabelScreentypeInfo->setPalette(paWhite);
    pHBoxScreentype->addWidget(pLabelScreentypeInfo);
    pLabelScreentypeName->setText(tr("Touch Screen Type:"));

    QString strStatusScreentype1 = tr("Resistive");
    QString strStatusScreentype2 = tr("Capacitance");
    QString gt9xxPath="/proc/gt9xx";
    QFileInfo fileInfo(gt9xxPath);

    if(fileInfo.exists())
        pLabelScreentypeInfo->setText(strStatusScreentype2);
    else
        pLabelScreentypeInfo->setText(strStatusScreentype1);

    pScreentypeGBox->setLayout(pHBoxScreentype);




    QGroupBox *pProfinetGBox = new QGroupBox(this);
    pProfinetGBox->setContentsMargins(0,0,0,0);

    pProfinetGBox->setTitle(tr("Profinet"));
    pProfinetGBox->setFixedWidth(440);
    pProfinetGBox->setFlat(true);
    pProfinetGBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        pProfinetGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pProfinetGBox->setStyleSheet(setStyleSheetstr);
    }


    QLabel      *pLabelProfinetName;
    QHBoxLayout *pHBoxProfinet = new QHBoxLayout();
    pLabelProfinetName = new QLabel(this);
    pLabelProfinetName->setPalette(paWhite);
    pLabelProfinetName->setFixedWidth(HARDWARE_WIDTH_NAME);

    pHBoxProfinet->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxProfinet->addWidget(pLabelProfinetName);
    pHBoxProfinet->addSpacing(HARDWARE_WIDTH_SPACE);
    pLabelProfinetName->setText(tr("Profinet Status:"));

    pLabelProfinetInfo = new QLabel(this);
    pLabelProfinetInfo->setPalette(paWhite);
    pHBoxProfinet->addWidget(pLabelProfinetInfo);

    if(bReadyProfnet)
       pLabelProfinetInfo->setText(tr("Ready"));
    else
       pLabelProfinetInfo->setText(tr("Void"));


    pProfinetGBox->setLayout(pHBoxProfinet);


    QGroupBox *pSSDGBox = new QGroupBox(this);
    pSSDGBox->setContentsMargins(0,0,0,0);

    pSSDGBox->setTitle(tr("SSD"));
    pSSDGBox->setFixedWidth(440);
    pSSDGBox->setFlat(true);
    pSSDGBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        pSSDGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pSSDGBox->setStyleSheet(setStyleSheetstr);
    }

    QLabel      *pLabelSSDName;
    QHBoxLayout *pHBoxSSD = new QHBoxLayout();
    pLabelSSDName = new QLabel(this);
    pLabelSSDName->setPalette(paWhite);
    pLabelSSDName->setFixedWidth(HARDWARE_WIDTH_NAME);

    pHBoxSSD->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxSSD->addWidget(pLabelSSDName);
    pHBoxSSD->addSpacing(HARDWARE_WIDTH_SPACE);
    pLabelSSDName->setText(tr("SSD Status:"));

    pLabelSSDInfo = new QLabel(this);
    pLabelSSDInfo->setPalette(paWhite);
    pHBoxSSD->addWidget(pLabelSSDInfo);

    if(bReadySSD)
       pLabelSSDInfo->setText(tr("Ready"));
    else
       pLabelSSDInfo->setText(tr("Void"));

    pSSDGBox->setLayout(pHBoxSSD);


    pEMMCGBox = new QGroupBox(this);
    pEMMCGBox->setContentsMargins(0,0,0,0);

    pEMMCGBox->setTitle(tr("EMMC"));
    pEMMCGBox->setFixedWidth(440);
    pEMMCGBox->setFlat(true);
    pEMMCGBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        pEMMCGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pEMMCGBox->setStyleSheet(setStyleSheetstr);
    }

    QLabel      *pLabelEMMCName;
    QHBoxLayout *pHBoxEMMC = new QHBoxLayout();
    pLabelEMMCName = new QLabel(this);
    pLabelEMMCName->setPalette(paWhite);
    pLabelEMMCName->setFixedWidth(HARDWARE_WIDTH_NAME);

    pHBoxEMMC->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxEMMC->addWidget(pLabelEMMCName);
    pHBoxEMMC->addSpacing(HARDWARE_WIDTH_SPACE);
    pLabelEMMCName->setText(tr("Pre-End of EMMC Life:"));

    QLabel *pLabelEMMCInfo = new QLabel(this);
    pLabelEMMCInfo->setPalette(paWhite);
    pHBoxEMMC->addWidget(pLabelEMMCInfo);
    pEMMCGBox->setLayout(pHBoxEMMC);

    if(!bDebugMode)
    {
        pEMMCGBox->hide();
    }

    QProcess ps;
    ps.start("cd /usr/local");
    ps.waitForFinished();

    QProcess ps2;
    ps2.start("./mmc /dev/mmcblk1");

    if(ps2.waitForFinished())
    {
        QByteArray result = ps2.readAll();

        QString  sEmmcdata=result.mid(267*2,2);
        int iemmcdata=sEmmcdata.toInt();

        if((iemmcdata>=0)&&(iemmcdata<10))
            pLabelEMMCInfo->setText(QString::number(100-iemmcdata*10)+"%");
        else
            pLabelEMMCInfo->setText(QString::number(0)+"%");

    }


    QGroupBox *pPowerGBox = new QGroupBox(this);
    pPowerGBox->setContentsMargins(0,0,0,0);
    QVBoxLayout *pPowerVBox = new QVBoxLayout();
    pPowerGBox->setLayout(pPowerVBox);
    pPowerVBox->setSpacing(1);

    pPowerGBox->setTitle(tr("Powers"));
    pPowerGBox->setFixedWidth(440);
    pPowerGBox->setFlat(true);
    pPowerGBox->setAlignment(Qt::AlignCenter);
    if(iColorStyle==1)
    {
        pPowerGBox->setStyleSheet("QGroupBox:title{color:white;}");
    }
    else
    {
        pPowerGBox->setStyleSheet(setStyleSheetstr);
    }


    pHBoxCpuCoreV = new QHBoxLayout();
    pLabelCpuCoreV = new QLabel(this);
    pLabelCpuCoreVName = new QLabel(this);
    pLabelCpuCoreV->setPalette(paWhite);
    pLabelCpuCoreVName->setPalette(paWhite);
    pLabelCpuCoreVName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxCpuCoreV->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxCpuCoreV->addWidget(pLabelCpuCoreVName);
    pHBoxCpuCoreV->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxCpuCoreV->addWidget(pLabelCpuCoreV);
    pHBoxCpuCoreV->addStretch();
    pPowerVBox->addLayout(pHBoxCpuCoreV);


    pHBoxCpuCoreI = new QHBoxLayout();
    pLabelCpuCoreI = new QLabel(this);
    pLabelCpuCoreIName = new QLabel(this);
    pLabelCpuCoreI->setPalette(paWhite);
    pLabelCpuCoreIName->setPalette(paWhite);
    pLabelCpuCoreIName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxCpuCoreI->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxCpuCoreI->addWidget(pLabelCpuCoreIName);
    pHBoxCpuCoreI->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxCpuCoreI->addWidget(pLabelCpuCoreI);
    pHBoxCpuCoreI->addStretch();
    pPowerVBox->addLayout(pHBoxCpuCoreI);

    pHBoxCpuCoreP = new QHBoxLayout();
    pLabelCpuCoreP = new QLabel(this);
    pLabelCpuCorePName = new QLabel(this);
    pLabelCpuCoreP->setPalette(paWhite);
    pLabelCpuCorePName->setPalette(paWhite);
    pLabelCpuCorePName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxCpuCoreP->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxCpuCoreP->addWidget(pLabelCpuCorePName);
    pHBoxCpuCoreP->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxCpuCoreP->addWidget(pLabelCpuCoreP);
    pHBoxCpuCoreP->addStretch();
    pPowerVBox->addLayout(pHBoxCpuCoreP);



    pHBoxBackPlantV = new QHBoxLayout();
    pLabelBackPlantV = new QLabel(this);
    pLabelBackPlantVName = new QLabel(this);
    pLabelBackPlantV->setPalette(paWhite);
    pLabelBackPlantVName->setPalette(paWhite);
    pLabelBackPlantVName->setFixedWidth(HARDWARE_WIDTH_NAME);
    pHBoxBackPlantV->addSpacing(HARDWARE_WIDTH_PRESPACE_ITEM);
    pHBoxBackPlantV->addWidget(pLabelBackPlantVName);
    pHBoxBackPlantV->addSpacing(HARDWARE_WIDTH_SPACE);
    pHBoxBackPlantV->addWidget(pLabelBackPlantV);
    pHBoxBackPlantV->addStretch();
    pPowerVBox->addLayout(pHBoxBackPlantV);

    hardwareVLayout->addSpacing(20);
    hardwareVLayout->addWidget(pEnvironmentGBox);
    hardwareVLayout->addWidget(pSupperCapacitorGBox);
    hardwareVLayout->addWidget(pAOstatarGBox);
    hardwareVLayout->addWidget(pScreentypeGBox);
    hardwareVLayout->addWidget(pProfinetGBox);
    hardwareVLayout->addWidget(pSSDGBox);
    hardwareVLayout->addWidget(pEMMCGBox);
    hardwareVLayout->addWidget(pPowerGBox);
    hardwareVLayout->addStretch();

#ifdef NO_SUPPER
    pLabelSupperCapatitorLifeCapName->hide();
    pLabelSupperCapatitorLifeCap->hide();
    pLabelSupperCapatitorLifeESRName->hide();
    pLabelSupperCapatitorLifeESR->hide();

#endif

#ifdef NO_POWER
    pPowerGBox->hide();
#endif

}
void  KeyviaStatersWidget::setupAboutWidget()
{

    QVBoxLayout *aboutVLayout = new QVBoxLayout();
    aboutWidget->setLayout(aboutVLayout);
    aboutWidget->setAutoFillBackground(true);
    QPalette paWhite;
    if (iColorStyle==1)
     paWhite.setColor(QPalette::WindowText,Qt::white);
    else
     paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2)/*Qt::white*/);

    QVBoxLayout *pVBoxVerson  = new QVBoxLayout();
    QVBoxLayout *pVBoxLicense = new QVBoxLayout();
    QVBoxLayout *pVBoxSettingChangedTime = new QVBoxLayout();
    pVBoxVerson->setContentsMargins(0,0,0,0);
    pVBoxLicense->setContentsMargins(0,0,0,0);
    pVBoxSettingChangedTime->setContentsMargins(0,0,0,0);
    pVBoxVerson->setSpacing(0);
    pVBoxLicense->setSpacing(0);
    pVBoxSettingChangedTime->setSpacing(0);


    QHBoxLayout *pHBoxTitle1 = new QHBoxLayout();
    QLabel      *pLabelTitle1 = new QLabel(this);
    pLabelTitle1->setText("");
    pLabelTitle1->setAlignment((Qt::AlignVCenter|Qt::AlignLeft));
    pLabelTitle1->setPalette(paWhite);
    pHBoxTitle1->addSpacing(ABOUT_WIDTH_PRESPACE_TITLE1);
    pHBoxTitle1->addWidget(pLabelTitle1);

    QHBoxLayout *pHBoxTitle2_1 = new QHBoxLayout();
    QLabel      *pLabelTitle2_1 = new QLabel(this);
    pLabelTitle2_1->setText(tr("Version"));
    pLabelTitle2_1->setAlignment((Qt::AlignVCenter|Qt::AlignLeft));
    pLabelTitle2_1->setPalette(paWhite);
    pHBoxTitle2_1->addSpacing(ABOUT_WIDTH_PRESPACE_TITLE2);
    pHBoxTitle2_1->addWidget(pLabelTitle2_1);

    QHBoxLayout *pHBoxTitle2_2 = new QHBoxLayout();
    QLabel      *pLabelTitle2_2 = new QLabel(this);
    pLabelTitle2_2->setText(tr("License"));
    pLabelTitle2_2->setAlignment((Qt::AlignVCenter|Qt::AlignLeft));
    pLabelTitle2_2->setPalette(paWhite);
    pHBoxTitle2_2->addSpacing(ABOUT_WIDTH_PRESPACE_TITLE2);
    pHBoxTitle2_2->addWidget(pLabelTitle2_2);

    QHBoxLayout *pHBoxTitle2_3 = new QHBoxLayout();
    QLabel      *pLabelTitle2_3 = new QLabel(this);

    pLabelTitle2_3->setText(tr("Time Stamp Of The Latest Setting Change"));

    pLabelTitle2_3->setAlignment((Qt::AlignVCenter|Qt::AlignLeft));
    pLabelTitle2_3->setPalette(paWhite);
    pHBoxTitle2_3->addSpacing(ABOUT_WIDTH_PRESPACE_TITLE2);
    pHBoxTitle2_3->addWidget(pLabelTitle2_3);


    QHBoxLayout *pHBoxVers[17];
    QLabel      *pLabelVersName[17];
    QLabel      *pLabelVersInfo[17];
    for(int i= 0 ; i < 17 ; i++)
    {
        pHBoxVers[i] = new QHBoxLayout();

        pLabelVersName[i] = new QLabel(this);
        pLabelVersName[i]->setPalette(paWhite);
        pLabelVersName[i]->setFixedWidth(ABOUT_WIDTH_NAME);
        pHBoxVers[i]->addSpacing(ABOUT_WIDTH_PRESPACE_ITEM);
        pHBoxVers[i]->addWidget(pLabelVersName[i]);
        pHBoxVers[i]->addSpacing(ABOUT_WIDTH_SPACE);
        pLabelVersInfo[i] = new QLabel(this);
        pLabelVersInfo[i]->setPalette(paWhite);
        pHBoxVers[i]->addWidget(pLabelVersInfo[i]);

    }

    QPushButton *pBtndebugMode=new QPushButton(this);
    pHBoxVers[0]->addWidget(pBtndebugMode);
    pBtndebugMode->setStyleSheet("QPushButton{color:rgb(255,255,255);border-style:none;}");
    connect(pBtndebugMode, SIGNAL(clicked(bool)), this, SLOT(enterDebugMode()));

    pLabelVersName[0]->setText(tr("HMI:"));
    pLabelHMIVer = pLabelVersInfo[0];
    pLabelHMIVer->setHidden(true);

    pLabelVersName[1]->setText(tr("HMI Hardware:"));
    pLabelHMIHardWareVer = pLabelVersInfo[1];

    pLabelVersName[2]->setText(tr("HMI Boot:"));
    pLabelHMIBOOTVer = pLabelVersInfo[2];

    pLabelVersName[3]->setText(tr("HMI FPGA:"));
    pLabelHMIFPGAVer = pLabelVersInfo[3];

    pLabelVersName[4]->setText(tr("Logic:"));
    pLabelLogicVer = pLabelVersInfo[4];

    pLabelVersName[5]->setText(tr("DataBase:"));
    pLabelDataBaseVer = pLabelVersInfo[5];

    pLabelVersName[6]->setText(tr("MPU:"));
    pLabelMPUVer = pLabelVersInfo[6];

    pLabelVersName[7]->setText(tr("MPU Hardware:"));
    pLabelMPUHardWareVer = pLabelVersInfo[7];

    pLabelVersName[8]->setText(tr("MPU Boot:"));
    pLabelMPUBOOTVer = pLabelVersInfo[8];

    pLabelVersName[9]->setText(tr("MPU FPGA:"));
    pLabelMPUFPGAVer = pLabelVersInfo[9];

    pLabelVersName[10]->setText(tr("ID:"));
    pLabelID = pLabelVersInfo[10];

    pLabelVersName[11]->setText(tr("MAC1 :"));
    pLabelMAC1 = pLabelVersInfo[11];

    pLabelVersName[12]->setText(tr("MAC2 :"));
    pLabelMAC2 = pLabelVersInfo[12];

    pLabelVersName[13]->setText(tr("MAC3 :"));
    pLabelMAC3 = pLabelVersInfo[13];

    pLabelVersName[14]->setText(tr("MAC4 :"));
    pLabelMAC4 = pLabelVersInfo[14];


    if(bReadyProfnet)
    {
        pLabelVersName[13]->hide();
        pLabelMAC3->hide();
    }


    //waite for new hardware 20191206
    pLabelVersName[14]->hide();
    pLabelMAC4->hide();

    pLabelVersName[15]->setText(tr("DBBHS:"));
    pLabelDbbhsTypeAndVersion = pLabelVersInfo[15];
    pLabelDbbhsTypeAndVersionName=pLabelVersName[15];

    QString str;
    if (g_dbTranslator.m_bIsDBTransOk == true)
    {
        str = "Type/Version "+QString(g_dbTranslator.GetsDeviceType())+"/"+QString::number(g_dbTranslator.GetwVersion(),16);
    }
    else
    {
        str="/";
    }
    pLabelDbbhsTypeAndVersion->setText(str);

    pLabelVersName[16]->setText(tr("NameDefine:"));
    pLabelNamedefineTypeAndVersion = pLabelVersInfo[16];
    pLabelNamedefineTypeAndVersionName=pLabelVersName[16];

    str="Type/Version "+QString(moduleobject->DeviceNameList.NameDefineName)+"/"+QString::number(moduleobject->m_NameConfFileHead.wVersion,16);

    pLabelNamedefineTypeAndVersion->setText(str);

    CurrentPartionName=new QLabel(this);
    CurrentPartion=new QPushButton(this);

    CurrentPartion->setStyleSheet("QPushButton{color:rgb(255,255,255);border-style:none;}");
    connect(CurrentPartion, SIGNAL(clicked(bool)), this, SLOT(disableWdog()));

    CurrentPartionName->setText(tr("Partion:"));

    QDir dir("/usr/mmcblk1p6/");
    if(dir.exists())
    {
      CurrentPartion->setText("       A          ");
    }
    else
    {
        QDir dir2("/usr/mmcblk1p7/");

        if(dir2.exists())
          CurrentPartion->setText("       B          ");
        else
          CurrentPartion->setText("NULL");
    }

    QHBoxLayout *pHCurrentPartion=new QHBoxLayout;

    CurrentPartionName->setPalette(paWhite);
    CurrentPartion->setPalette(paWhite);
    CurrentPartionName->setFixedWidth(ABOUT_WIDTH_NAME);
    pHCurrentPartion->addSpacing(ABOUT_WIDTH_PRESPACE_ITEM);
    pHCurrentPartion->addWidget(CurrentPartionName);
    pHCurrentPartion->addSpacing(ABOUT_WIDTH_SPACE);
    pHCurrentPartion->addWidget(CurrentPartion);
    pHCurrentPartion->addStretch();


    if(!bDebugMode)
    {
        CurrentPartionName->hide();
        CurrentPartion->hide();
        pLabelDbbhsTypeAndVersionName->hide();
        pLabelNamedefineTypeAndVersionName->hide();
        pLabelDbbhsTypeAndVersion->hide();
        pLabelNamedefineTypeAndVersion->hide();
    }

    CurrentKernelVersionName=new QLabel(this);
    CurrentKernelVersion=new QLabel(this);

    CurrentKernelVersionName->setText(tr("HMI Kernel:"));

    QProcess ps;
    ps.start("cat /proc/version");

    if(ps.waitForFinished())
    {
        QByteArray result = ps.readAll();

        QStringList currentVersion1;
        currentVersion1=QString(result).split("(keyvia@ubuntu)");

        QStringList currentVersion2;

        if(currentVersion1.length()>0)
        currentVersion2=currentVersion1[0].split("Linux version ");

        if(currentVersion2.length()>1)
        CurrentKernelVersion->setText(currentVersion2[1]);

    }

    QHBoxLayout *pHCurrentVersion=new QHBoxLayout;

    CurrentKernelVersionName->setPalette(paWhite);
    CurrentKernelVersion->setPalette(paWhite);
    CurrentKernelVersionName->setFixedWidth(ABOUT_WIDTH_NAME);
    pHCurrentVersion->addSpacing(ABOUT_WIDTH_PRESPACE_ITEM);
    pHCurrentVersion->addWidget(CurrentKernelVersionName);
    pHCurrentVersion->addSpacing(ABOUT_WIDTH_SPACE);
    pHCurrentVersion->addWidget(CurrentKernelVersion);
    pHCurrentVersion->addStretch();

    if(!bDebugMode)
    {
        CurrentKernelVersionName->hide();
        CurrentKernelVersion->hide();
    }


    pBtndebugMode->setText(HMI_VERSION);

    pLabelHMIVer->setText(HMI_VERSION);


    for(int i= 0 ; i < 17 ; i++)
    {
        pHBoxVers[i]->addStretch();
        pVBoxVerson->addLayout(pHBoxVers[i]);
    }

    pVBoxVerson->addLayout(pHCurrentPartion);
    pVBoxVerson->addLayout(pHCurrentVersion);




    QHBoxLayout *pHBoxLisense[7];
    QLabel      *pLabelLisenseName[7];
    QLabel      *pLabelLisenseInfo[7];
    for(int i= 0 ; i < 7 ; i++)
    {
        pHBoxLisense[i] = new QHBoxLayout();

        pLabelLisenseName[i] = new QLabel(this);
        pLabelLisenseName[i]->setPalette(paWhite);
        pLabelLisenseName[i]->setFixedWidth(ABOUT_WIDTH_NAME);
        pHBoxLisense[i]->addSpacing(ABOUT_WIDTH_PRESPACE_ITEM);
        pHBoxLisense[i]->addWidget(pLabelLisenseName[i]);
        pHBoxLisense[i]->addSpacing(ABOUT_WIDTH_SPACE);

        pLabelLisenseInfo[i] = new QLabel(this);
        pLabelLisenseInfo[i]->setPalette(paWhite);
        pHBoxLisense[i]->addWidget(pLabelLisenseInfo[i]);

    }


    pLabelLisenseName[0]->setText(tr("IEC104:"));
    pLabelIEC104 = pLabelLisenseInfo[0];
    pLabelLisenseName[1]->setText(tr("IEC61850:"));
    pLabelIEC61850 = pLabelLisenseInfo[1];

    pLabelLisenseName[2]->setText(tr("Profnet:"));
    pLabelProfnet = pLabelLisenseInfo[2];

    pLabelLisenseName[3]->setText(tr("USB:"));
    pLabelUSB = pLabelLisenseInfo[3];

    pLabelLisenseName[4]->setText(tr("Web:"));
    pLabelWeb = pLabelLisenseInfo[4];

    pLabelLisenseName[5]->setText(tr("IRIG-B:"));
    pLabelIRIG_B = pLabelLisenseInfo[5];

    pLabelLisenseName[6]->setText(tr("AO:"));
    pLabelAO = pLabelLisenseInfo[6];

    QString strStatusInvalid1 = tr("Void");
    QString strStatusValid1 = tr("Valid");
    QString strStatusReady1 = tr("Yes");
    QString strStatusFault1 = tr("No");
    for(int i= 0 ; i < 7 ; i++)
    {
        if( 0 == i || 2 == i || 3 == i||5==i)
        {
            pLabelLisenseName[i]->setHidden(true);
            pLabelLisenseInfo[i]->setHidden(true);
            continue;
        }

        pHBoxLisense[i]->addStretch();
        pVBoxLicense->addLayout(pHBoxLisense[i]);
    }

    if(bHaveGetLicense)
    {
        if(bReady61850)
            pLabelIEC61850->setText(strStatusReady1);
        else
            pLabelIEC61850->setText(strStatusFault1);
        if(bReady104)
            pLabelIEC104->setText(strStatusReady1);
        else
            pLabelIEC104->setText(strStatusFault1);
        if(bReadyProfnet)
            pLabelProfnet->setText(strStatusReady1);
        else
            pLabelProfnet->setText(strStatusFault1);
        if(bReadyUsb)
            pLabelUSB->setText(strStatusReady1);
        else
            pLabelUSB->setText(strStatusFault1);
        if(bReadyWeb)
            pLabelWeb->setText(strStatusReady1);
        else
            pLabelWeb->setText(strStatusFault1);
        if(bReadyAO)
            pLabelAO->setText(strStatusReady1);
        else
            pLabelAO->setText(strStatusFault1);

//        if(bIRIGBValid_Invalid)
//            pLabelIRIG_B->setText(strStatusValid1);
//        else
//            pLabelIRIG_B->setText(strStatusInvalid1);
        QString strTemp;
        strTemp = QString(("%1%2%3%4%5%6%7%8"))
                .arg(bLicense[7],2,16,QLatin1Char('0')).toUpper()
                .arg(bLicense[6],2,16,QLatin1Char('0')).toUpper()
                .arg(bLicense[5],2,16,QLatin1Char('0')).toUpper()
                .arg(bLicense[4],2,16,QLatin1Char('0')).toUpper()
                .arg(bLicense[3],2,16,QLatin1Char('0')).toUpper()
                .arg(bLicense[2],2,16,QLatin1Char('0')).toUpper()
                .arg(bLicense[1],2,16,QLatin1Char('0')).toUpper()
                .arg(bLicense[0],2,16,QLatin1Char('0')).toUpper();

        pLabelID->setText(strTemp);

    }

    QHBoxLayout *pHBoxSettingChangedTime=new QHBoxLayout();

    pLabelSettingChangedTimeName = new QLabel(this);
    pLabelSettingChangedTimeName->setPalette(paWhite);
    pHBoxSettingChangedTime->addSpacing(ABOUT_WIDTH_PRESPACE_ITEM);
    pHBoxSettingChangedTime->addWidget(pLabelSettingChangedTimeName);
    if(((MainWindow *)pKeyviaMainWindow)->qslastTimeSettingBeingChanged=="")
        pLabelSettingChangedTimeName->setText(tr("No records are found"));
    else
        pLabelSettingChangedTimeName->setText(((MainWindow *)pKeyviaMainWindow)->qslastTimeSettingBeingChanged);
    pVBoxSettingChangedTime->addLayout(pHBoxSettingChangedTime);

    aboutVLayout->addLayout(pHBoxTitle1);
    aboutVLayout->addLayout(pHBoxTitle2_1);
    aboutVLayout->addLayout(pVBoxVerson);


    aboutVLayout->addLayout(pHBoxTitle2_2);
    aboutVLayout->addLayout(pVBoxLicense);
    aboutVLayout->addLayout(pHBoxTitle2_3);
    aboutVLayout->addLayout(pVBoxSettingChangedTime);
    aboutVLayout->addStretch();

    connect(((MainWindow *)pKeyviaReport),SIGNAL(SettingBeingChanged()),this,SLOT(refreshLabelSettingChangedTime()));

}
void  KeyviaStatersWidget::refreshLabelSettingChangedTime()
{
    if(((MainWindow *)pKeyviaMainWindow)->qslastTimeSettingBeingChanged=="")
        pLabelSettingChangedTimeName->setText(tr("No records are found"));
    else
        pLabelSettingChangedTimeName->setText(((MainWindow *)pKeyviaMainWindow)->qslastTimeSettingBeingChanged);
}
void  KeyviaStatersWidget::setupDataWidget()
{
    setupHardwareStateWidget();
    setupAboutWidget();


    setupCommunicationcfgDataWidget();
    setupHardwareStateDataWidget();
    setupAboutDataWidget();

    bWrongItem = false;
    pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeDone()));
    QTimer::singleShot(100, this, SLOT(timeDone()));
    pTimer->start(1000);



    pTimerGetHardWareStater = new QTimer(this);
    connect(pTimerGetHardWareStater, SIGNAL(timeout()), this, SLOT(timeDoneGetHardWareStaters()));
    QTimer::singleShot(100, this, SLOT(timeDoneGetHardWareStaters()));
    pTimerGetHardWareStater->start(60000);



    clearPushVersionTimer = new QTimer(this);
    connect(clearPushVersionTimer, SIGNAL(timeout()), this, SLOT(clearPushVersionByTimer()));



}
void  KeyviaStatersWidget::setupCommunicationcfgDataWidget()
{
    pETH1_1Data->setText("");
    pETH1_1->setText("1");
    pETH1_1Info->setText("");
    pETH1_1Pro->setText("");
    pETH1_2Data->setText("");
    pETH1_2->setText("2");
    pETH1_2Info->setText("");
    pETH1_2Pro->setText("");
    pETH1_3Data->setText("");
    pETH1_3->setText("3");
    pETH1_3Info->setText("");
    pETH1_3Pro->setText("");
    pETH1_4Data->setText("");
    pETH1_4->setText("4");
    pETH1_4Info->setText("");
    pETH1_4Pro->setText("");
    pETH1_5Data->setText("");
    pETH1_5->setText("5");
    pETH1_5Info->setText("");
    pETH1_5Pro->setText("");

    pETH2_1Data->setText("");
    pETH2_1->setText("1");
    pETH2_1Info->setText("");
    pETH2_1Pro->setText("");
    pETH2_2Data->setText("");
    pETH2_2->setText("2");
    pETH2_2Info->setText("");
    pETH2_2Pro->setText("");
    pETH2_3Data->setText("");
    pETH2_3->setText("3");
    pETH2_3Info->setText("");
    pETH2_3Pro->setText("");
    pETH2_4Data->setText("");
    pETH2_4->setText("4");
    pETH2_4Info->setText("");
    pETH2_4Pro->setText("");
    pETH2_5Data->setText("");
    pETH2_5->setText("5");
    pETH2_5Info->setText("");
    pETH2_5Pro->setText("");

    pETH3_1Data->setText("");
    pETH3_1->setText("1");
    pETH3_1Info->setText("");
    pETH3_1Pro->setText("");
    pETH3_2Data->setText("");
    pETH3_2->setText("2");
    pETH3_2Info->setText("");
    pETH3_2Pro->setText("");
    pETH3_3Data->setText("");
    pETH3_3->setText("3");
    pETH3_3Info->setText("");
    pETH3_3Pro->setText("");
    pETH3_4Data->setText("");
    pETH3_4->setText("4");
    pETH3_4Info->setText("");
    pETH3_4Pro->setText("");
    pETH3_5Data->setText("");
    pETH3_5->setText("5");
    pETH3_5Info->setText("");
    pETH3_5Pro->setText("");

    pETH4_1Data->setText("");
    pETH4_1->setText("1");
    pETH4_1Info->setText("");
    pETH4_1Pro->setText("");
    pETH4_2Data->setText("");
    pETH4_2->setText("2");
    pETH4_2Info->setText("");
    pETH4_2Pro->setText("");
    pETH4_3Data->setText("");
    pETH4_3->setText("3");
    pETH4_3Info->setText("");
    pETH4_3Pro->setText("");
    pETH4_4Data->setText("");
    pETH4_4->setText("4");
    pETH4_4Info->setText("");
    pETH4_4Pro->setText("");
    pETH4_5Data->setText("");
    pETH4_5->setText("5");
    pETH4_5Info->setText("");
    pETH4_5Pro->setText("");

    pSerial1Data->setText("");
    pSerial1->setText("1");
    pSerial1Info->setText("");
    pSerial1Pro->setText("");

    pSerial2Data->setText("");
    pSerial2->setText("2");
    pSerial2Info->setText("");
    pSerial2Pro->setText("");


    databitList << QString("8")<<QString("7")<<QString("6")<<QString("5") ;

    oddList << QString("None")<<QString("Even")<<QString("Odd") ;

    stopList << QString("1")<<QString("2") ;

    baudList << QString("None")<<QString("150")<<QString("300")<<QString("600")
             << QString("1200")<<QString("2400")<<QString("4800")<<QString("9600")
             << QString("19200")<<QString("38400")<<QString("57600")<<QString("115200");


    for(int i = 0 ; i < 5 ; i++)
    {
        bGetEth1[i] = false;
        bGetEth2[i] = false;
        bGetEth3[i] = false;

        bEth1Pro[i] = false;
        bEth2Pro[i] = false;
        bEth3Pro[i] = false;
    }
    bGetSerial1 = false;
    bGetSerial2 = false;

    bSerial1Pro = false;
    bSerial2Pro = false;

    bGetStatues = false;
}

void  KeyviaStatersWidget::setupHardwareStateDataWidget()
{
    pLabelCPUTName->setText(tr("CPU Temperature") +"(°C):");

    pLabelAnalogTName->setText(tr("CPU Board Temperature") +"(°C):");

    pLabelAnalogHName->setText(tr("CPU Board Humidity")+"(%):");

    pLabelPowerTName->setText(tr("Power Board Temperature") +"(°C):");

    pLabelPowerHName->setText(tr("Power Board Humidity")+"(%):");

    pLabelSupperCapatitorTName->setText(tr("Super Capatitor Temperature") +"(°C):");

    //waite for ready
#ifdef NO_SUPPER
    pLabelSupperCapatitorTName->hide();
#endif

    pLabelSupperCapatitorLifeName->setText(tr("Super Capacitor Life")+"(%):");
    pLabelSupperCapatitorESRName->setText(tr("Super Capacitor ESR")+"(mΩ):");
    pLabelSupperCapatitorCapName->setText(tr("Super Capacitor capacity(F):"));
    pLabelSupperCapatitorLifeESRName->setText(tr("Super Capacitor ESR Life")+"(%):");
    pLabelSupperCapatitorLifeCapName->setText(tr("Super Capacitor capacity Life")+"(%):");



    pLabelCpuCoreVName->setText(tr("Cpu Core Voltage(V):"));
    pLabelCpuCoreIName->setText(tr("Cpu Core Current(I):"));
    pLabelCpuCorePName->setText(tr("Cpu Core Power(W):"));
    pLabelBackPlantVName->setText(tr("Back Plane Voltage(V):"));




    pLabelCPUT->setText("");

    pLabelAnalogT->setText("");

    pLabelAnalogH->setText("");

    pLabelPowerT->setText("");

    pLabelPowerH->setText("");

    pLabelSupperCapatitorT->setText("");
    pLabelSupperCapatitorTime->setText(QString::number(SupperCapatitorNextTime));


    //waite for ready
#ifdef NO_SUPPER
    pLabelSupperCapatitorT->hide();
#endif


    pLabelSupperCapatitorESR->setText("");
    pLabelSupperCapatitorCap->setText("");
    pLabelSupperCapatitorLifeESR->setText("");
    pLabelSupperCapatitorLifeCap->setText("");


    pLabelCpuCoreV->setText("10");

    pLabelCpuCoreI->setText("0.3");
    pLabelCpuCoreP->setText("3");
    pLabelBackPlantV->setText("12");




    bGetHardWareStaters = false;

}
void  KeyviaStatersWidget::setupAboutDataWidget()
{
    WORD wVer;
    int hi_ver,low_ver;
    QString str;

    wVer = bHMI_PCB_VER;
    low_ver =wVer&0xF;
    hi_ver =(wVer>>4)&0xF;
    str = QString("%1.%2").arg(QString::number(hi_ver))
            .arg(QString::number(low_ver));
    pLabelHMIHardWareVer->setText(str);

    wVer = bHMI_UBOOT_VER;
    low_ver =wVer&0xF;
    hi_ver =(wVer>>4)&0xF;
    str = QString("%1.%2").arg(QString::number(hi_ver))
            .arg(QString::number(low_ver));
    pLabelHMIBOOTVer->setText(str);

    wVer = bHMI_FPGA_VER;
    low_ver =wVer&0xF;
    hi_ver =(wVer>>4)&0xF;
    str = QString("%1.%2").arg(QString::number(hi_ver))
            .arg(QString::number(low_ver));
    pLabelHMIFPGAVer->setText(str);


    bGetVersions = false;
    bGetLicense  = false;
}
void  KeyviaStatersWidget::receiveMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(bWrongItem == true)
        return;
    QByteArray data = message.data;
    BYTE parameter = data[13];
    if(message.id == ID_GETCOMMADDRESS)
    {
       if((0x05 == parameter))
        {
            //串口端口配置
            if (0x20 == (data[10]&0x20))
            {
                return;
            }

            BYTE temp;
            int databit;
            int odd;
            int stop;
            int baud;
            int protocol;
            BYTE count = data[14];
            BYTE num;
            for (BYTE i = 0; i < count; i++)
            {
                num = data[15+i*4];
                //KeyviaDebug() << "num :" << QString::number(num,16);
                if(0x1 == num)
                {
                    temp = data[16 + i*4];

                    databit = (temp & 0x03);
                    odd     = ((temp>>2)&0x03);
                    stop    = ((temp>>4)&0x03);
                    protocol = data[17 + i * 4];
                    baud    = data[18 + i * 4];

                    //                    KeyviaDebug()<<"databit"<<QString::number(databit);
                    //                    KeyviaDebug()<<"odd"<<QString::number(odd);
                    //                    KeyviaDebug()<<"stop"<<QString::number(stop);
                    //                    KeyviaDebug()<<"baud"<<QString::number(baud);

                    strSerialInfo[0] = QString("") + databitList[databit] + "/"+ oddList[odd] +"/"+ stopList[stop]+"/" + baudList[baud];
                    pSerial1Info->setText(strSerialInfo[0]);
                    if(protocol >= strList_communication_protocal.length())
                    {

                        bWrongItem = true;
                        return;
                    }
                    pSerial1Pro->setText(strList_communication_protocal[protocol]);

                    bGetSerial1 = true;

                }
                else if(0x2 == num)
                {
                    //com2
                    temp = data[16 + i*4];

                    databit = (temp & 0x03);
                    odd     = ((temp>>2)&0x03);
                    stop    = ((temp>>4)&0x03);
                    protocol = data[17 + i * 4];
                    baud    = data[18 + i * 4];

                    //                    KeyviaDebug()<<"databit2"<<QString::number(databit);
                    //                    KeyviaDebug()<<"odd2"<<QString::number(odd);
                    //                    KeyviaDebug()<<"stop2"<<QString::number(stop);
                    //                    KeyviaDebug()<<"baud2"<<QString::number(baud);


                    strSerialInfo[1] = QString("") + databitList[databit] + "/"+ oddList[odd] +"/"+ stopList[stop]+"/" + baudList[baud];
                    pSerial2Info->setText(strSerialInfo[1]);
                    if(protocol >= strList_communication_protocal.length())
                    {

                        bWrongItem = true;
                        return;
                    }
                    pSerial2Pro->setText(strList_communication_protocal[protocol]);
                    bGetSerial2 = true;

                }


            }
        }
        if((0x07 == parameter))
        {
             //KeyviaDebug() << "(0x07 == parameter)";
            if (0x20 == (data[10]&0x20))
            {
                return;
            }

            WORD num;

            BYTE count = data[14];
            for (BYTE i = 0; i < count; i++)
            {
                TEthCFGDat cfgdata ;
                cfgdata.byprotocol = data[17+i*10];
                cfgdata.byMode = data[18+i*10];
                cfgdata.byIPPart[0] = data[19+i*10];
                cfgdata.byIPPart[1] = data[20+i*10];
                cfgdata.byIPPart[2] = data[21+i*10];
                cfgdata.byIPPart[3] = data[22+i*10];
                cfgdata.wPortNum = MAKEWORD(data[23+i*10], data[24+i*10]);

                QString info = "";
                QString protocol = "";
                if((cfgdata.byMode&0x01) == 0x01)
                    info += QString("C/");
                else
                    info += QString("S/");

                if((cfgdata.byMode>>0x1&0x01) == 0x01)
                    info += QString("UDP/");
                else
                    info += QString("TCP/");

                info += QString::number(cfgdata.byIPPart[3] ) +".";
                info += QString::number(cfgdata.byIPPart[2] ) +".";
                info += QString::number(cfgdata.byIPPart[1] ) +".";
                info += QString::number(cfgdata.byIPPart[0] ) +":";

                info += QString::number(cfgdata.wPortNum);
                //KeyviaDebug()<< "protocol" << QString::number(cfgdata.byprotocol);
                if(cfgdata.byprotocol >= strList_communication_protocal.length())
                {

                    bWrongItem = true;
                    return;
                }
                protocol = strList_communication_protocal[cfgdata.byprotocol];
                num = MAKEWORD(data[16+i*10], data[15+i*10]);
                //num = 100;

//                qDebug()<<QString::number(num,16);

                switch(num)
                {
                case 0x101:
                    pETH1_1Info->setText(info);
                    pETH1_1Pro->setText(protocol);
                    bGetEth1[0] = true;
                    break;
                case 0x102:
                    pETH1_2Info->setText(info);
                    pETH1_2Pro->setText(protocol);
                    bGetEth1[1] = true;
                    break;
                case 0x103:
                    pETH1_3Info->setText(info);
                    pETH1_3Pro->setText(protocol);
                    bGetEth1[2] = true;
                    break;
                case 0x104:
                    pETH1_4Info->setText(info);
                    pETH1_4Pro->setText(protocol);
                    bGetEth1[3] = true;
                    break;
                case 0x105:
                    pETH1_5Info->setText(info);
                    pETH1_5Pro->setText(protocol);
                    bGetEth1[4] = true;
                    break;

                case 0x201:
                    pETH2_1Info->setText(info);
                    pETH2_1Pro->setText(protocol);
                    bGetEth2[0] = true;
                    break;
                case 0x202:
                    pETH2_2Info->setText(info);
                    pETH2_2Pro->setText(protocol);
                    bGetEth2[1] = true;
                    break;
                case 0x203:
                    pETH2_3Info->setText(info);
                    pETH2_3Pro->setText(protocol);
                    bGetEth2[2] = true;
                    break;
                case 0x204:
                    pETH2_4Info->setText(info);
                    pETH2_4Pro->setText(protocol);
                    bGetEth2[3] = true;
                    break;
                case 0x205:
                    pETH2_5Info->setText(info);
                    pETH2_5Pro->setText(protocol);
                    bGetEth2[4] = true;
                    break;
                case 0x301:
                    pETH3_1Info->setText(info);
                    pETH3_1Pro->setText(protocol);
                    bGetEth3[0] = true;
                    break;
                case 0x302:
                    pETH3_2Info->setText(info);
                    pETH3_2Pro->setText(protocol);
                    bGetEth3[1] = true;
                    break;
                case 0x303:
                    pETH3_3Info->setText(info);
                    pETH3_3Pro->setText(protocol);
                    bGetEth3[2] = true;
                    break;
                case 0x304:
                    pETH3_4Info->setText(info);
                    pETH3_4Pro->setText(protocol);
                    bGetEth3[3] = true;
                    break;
                case 0x305:
                    pETH3_5Info->setText(info);
                    pETH3_5Pro->setText(protocol);
                    bGetEth3[4] = true;
                    break;
                case 0x401:
                    pETH4_1Info->setText(info);
                    pETH4_1Pro->setText(protocol);
                    bGetEth4[0] = true;
                    break;
                case 0x402:
                    pETH4_2Info->setText(info);
                    pETH4_2Pro->setText(protocol);
                    bGetEth4[1] = true;
                    break;
                case 0x403:
                    pETH4_3Info->setText(info);
                    pETH4_3Pro->setText(protocol);
                    bGetEth4[2] = true;
                    break;
                case 0x404:
                    pETH4_4Info->setText(info);
                    pETH4_4Pro->setText(protocol);
                    bGetEth4[3] = true;
                    break;
                case 0x405:
                    pETH4_5Info->setText(info);
                    pETH4_5Pro->setText(protocol);
                    bGetEth4[4] = true;
                    break;

                default:
                    break;
                }
            }
        }
    }
    else if(message.id == ID_MODULESTATUS)
    {
        if (0x20 == (data[10]&0x20))
        {
            return ;
        }
        else
        {
            QString strStatusInvalid = tr("Void");
            QString strStatusReady = tr("Ready");
            QString strStatusFault = tr("Fault");

            DWORD status;
            DWORD statusNetPortB;
            memcpy(&status, data.data()+ 39, 4);
            memcpy(&statusNetPortB, data.data()+ 45, 4);

            BYTE  status_B;
            status_B = data[43];


//            QByteArray datashow =  data.toHex();
//            for (int i = data.size()*2; i > 0; i--)
//            {
//                datashow.insert(i, " ");
//                i--;
//            }




            QString strStatusInvalid1 = "Void";
            QString strStatusValid1   = "Valid";

            if (0x01 == (((BYTE)(status_B >> (7))) & 0x01) )
          //  if((status_B &0x80) == 0x80)
            {
                bIRIGBValid_Invalid = false;
            }
            else
            {
                bIRIGBValid_Invalid = true;
            }

            if(bIRIGBValid_Invalid)
                pLabelLisenseInfo_2->setText(strStatusValid1);
            else
                pLabelLisenseInfo_2->setText(strStatusInvalid1);

            
            if (pETH1_1Pro->text() == NULL || strList_communication_protocal[0] == pETH1_1Pro->text())
            {
                pETH1_1Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (0))) & 0x01) )
                    pETH1_1Data->setText(strStatusFault);
                else
                    pETH1_1Data->setText(strStatusReady);
            }
            if (pETH1_2Pro->text() == NULL || strList_communication_protocal[0] == pETH1_2Pro->text())
            {
                pETH1_2Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (1))) & 0x01) )
                    pETH1_2Data->setText(strStatusFault);
                else
                    pETH1_2Data->setText(strStatusReady);
            }
            if (pETH1_3Pro->text() == NULL || strList_communication_protocal[0] == pETH1_3Pro->text())
            {
                pETH1_3Data->setText(strStatusInvalid);
            }
            else
            {   
                if (0x01 == (((BYTE)(status >> (2))) & 0x01) )
                    pETH1_3Data->setText(strStatusFault);
                else
                    pETH1_3Data->setText(strStatusReady);
            }
            if (pETH1_4Pro->text() == NULL || strList_communication_protocal[0] == pETH1_4Pro->text())
            {
                pETH1_4Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (3))) & 0x01) )
                    pETH1_4Data->setText(strStatusFault);
                else
                    pETH1_4Data->setText(strStatusReady);
            }
            if (pETH1_5Pro->text() == NULL || strList_communication_protocal[0] == pETH1_5Pro->text())
            {
                pETH1_5Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (4))) & 0x01) )
                    pETH1_5Data->setText(strStatusFault);
                else
                    pETH1_5Data->setText(strStatusReady);
            }

            if (pETH2_1Pro->text() == NULL || strList_communication_protocal[0] == pETH2_1Pro->text())
            {
                pETH2_1Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (5))) & 0x01) )
                    pETH2_1Data->setText(strStatusFault);
                else
                    pETH2_1Data->setText(strStatusReady);
            }
            if (pETH2_2Pro->text() == NULL || strList_communication_protocal[0] == pETH2_2Pro->text())
            {
                pETH2_2Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (6))) & 0x01) )
                    pETH2_2Data->setText(strStatusFault);
                else
                    pETH2_2Data->setText(strStatusReady);
            }
            if (pETH2_3Pro->text() == NULL || strList_communication_protocal[0] == pETH2_3Pro->text())
            {
                pETH2_3Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (7))) & 0x01) )
                    pETH2_3Data->setText(strStatusFault);
                else
                    pETH2_3Data->setText(strStatusReady);
            }
            if (pETH2_4Pro->text() == NULL || strList_communication_protocal[0] == pETH2_4Pro->text())
            {
                pETH2_4Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (8))) & 0x01) )
                    pETH2_4Data->setText(strStatusFault);
                else
                    pETH2_4Data->setText(strStatusReady);
            }
            if (pETH2_5Pro->text() == NULL || strList_communication_protocal[0] == pETH2_5Pro->text())
            {
                pETH2_5Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (9))) & 0x01) )
                    pETH2_5Data->setText(strStatusFault);
                else
                    pETH2_5Data->setText(strStatusReady);
            }

            if (pSerial1Pro->text() == NULL || strList_communication_protocal[0] == pSerial1Pro->text())
            {
                pSerial1Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (10))) & 0x01) )
                    pSerial1Data->setText(strStatusFault);
                else
                    pSerial1Data->setText(strStatusReady);
            }
            if (pSerial2Pro->text() == NULL || strList_communication_protocal[0] == pSerial2Pro->text())
            {
                pSerial2Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (11))) & 0x01) )
                    pSerial2Data->setText(strStatusFault);
                else
                    pSerial2Data->setText(strStatusReady);
            }



            if (pETH3_1Pro->text() == NULL || strList_communication_protocal[0] == pETH3_1Pro->text())
            {
                pETH3_1Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (0))) & 0x01) )
                    pETH3_1Data->setText(strStatusFault);
                else
                    pETH3_1Data->setText(strStatusReady);
            }
            if (pETH3_2Pro->text() == NULL || strList_communication_protocal[0] == pETH3_2Pro->text())
            {
                pETH3_2Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (1))) & 0x01) )
                    pETH3_2Data->setText(strStatusFault);
                else
                    pETH3_2Data->setText(strStatusReady);
            }
            if (pETH3_3Pro->text() == NULL || strList_communication_protocal[0] == pETH3_3Pro->text())
            {
                pETH3_3Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (2))) & 0x01) )
                    pETH3_3Data->setText(strStatusFault);
                else
                    pETH3_3Data->setText(strStatusReady);
            }
            if (pETH3_4Pro->text() == NULL || strList_communication_protocal[0] == pETH3_4Pro->text())
            {
                pETH3_4Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (3))) & 0x01) )
                    pETH3_4Data->setText(strStatusFault);
                else
                    pETH3_4Data->setText(strStatusReady);
            }
            if (pETH3_5Pro->text() == NULL || strList_communication_protocal[0] == pETH3_5Pro->text())
            {
                pETH3_5Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (4))) & 0x01) )
                    pETH3_5Data->setText(strStatusFault);
                else
                    pETH3_5Data->setText(strStatusReady);
            }




            if (pETH4_1Pro->text() == NULL || strList_communication_protocal[0] == pETH4_1Pro->text())
            {
                pETH4_1Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (5))) & 0x01) )
                    pETH4_1Data->setText(strStatusFault);
                else
                    pETH4_1Data->setText(strStatusReady);
            }
            if (pETH4_2Pro->text() == NULL || strList_communication_protocal[0] == pETH4_2Pro->text())
            {
                pETH4_2Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (6))) & 0x01) )
                    pETH4_2Data->setText(strStatusFault);
                else
                    pETH4_2Data->setText(strStatusReady);
            }
            if (pETH4_3Pro->text() == NULL || strList_communication_protocal[0] == pETH4_3Pro->text())
            {
                pETH4_3Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (7))) & 0x01) )
                    pETH4_3Data->setText(strStatusFault);
                else
                    pETH4_3Data->setText(strStatusReady);
            }
            if (pETH4_4Pro->text() == NULL || strList_communication_protocal[0] == pETH4_4Pro->text())
            {
                pETH4_4Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (8))) & 0x01) )
                    pETH4_4Data->setText(strStatusFault);
                else
                    pETH4_4Data->setText(strStatusReady);
            }
            if (pETH4_5Pro->text() == NULL || strList_communication_protocal[0] == pETH4_5Pro->text())
            {
                pETH4_5Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(statusNetPortB >> (9))) & 0x01) )
                    pETH4_5Data->setText(strStatusFault);
                else
                    pETH4_5Data->setText(strStatusReady);
            }


            if((iReadyRedundancenetNet==1)||(iReadyRedundancenetNet==2))
            {

                pEth2GBox->setHidden(true);
                pEth3GBox->setHidden(true);
                pEth4GBox->setHidden(false);
            }
            else
            {
                if(bReadyProfnet)
                    pEth2GBox->setHidden(true);
                else
                    pEth2GBox->setHidden(false);

                if(bReadyProfnet)
                    pEth3GBox->setHidden(true);
                else
                    pEth3GBox->setHidden(false);

                pEth4GBox->setHidden(true);
            }

            bGetStatues = true;

        }
    }
    else if(message.id == ID_GETLICENSE)
    {


        return;

        //串口端口配置
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        QByteArray data = message.data;

        WORD rightLicense = 0;
        WORD ready61850 = 0;
        WORD ready104 = 0;
        WORD readyProfnet = 0;
        WORD readyWeb = 0;
        WORD readyUsb = 0;
        if ( (0x20 == (data[10]&0x20)))
        {
            return;
        }
        rightLicense = MAKEWORD(data[13],data[14]);
        if(rightLicense == 0)
            bLicenseRight = true;
        else
            bLicenseRight = false;

        for(int i = 0 ; i< 8 ;i ++)
        {
            bLicense[i] = data[15+i];
        }
        ready61850 = MAKEWORD(data[23],data[24]);
        ready104 = MAKEWORD(data[25],data[26]);
        readyProfnet = MAKEWORD(data[27],data[28]);
        readyWeb = MAKEWORD(data[29],data[30]);
        readyUsb = MAKEWORD(data[31],data[32]);

        wLicenseProFunCount = MAKEWORD(data[45],data[46]);
        for(int i = 0 ; i < 6 ; i++)
        {
            bProFunStatues[i] = data[47+i];
        }
//qDebug()<<"***********"<<QString::number(data[23],2)<<QString::number(data[24],2)<<QString::number(data[25],2)<<QString::number(data[26],2);
        if(0 == ready61850)
            bReady61850 = false;
        else
            bReady61850 = true;
        if(0 == ready104)
            bReady104 = false;
        else
            bReady104 = true;
//        if(0 == readyProfnet)
//            bReadyProfnet = false;
//        else
//            bReadyProfnet = true;
        if(0 == readyWeb)
            bReadyWeb = false;
        else
            bReadyWeb = true;
        if(0 == readyUsb)
            bReadyUsb = false;
        else
            bReadyUsb = true;


        bHaveGetLicense = true;

    }
    else if(message.id == ID_MODULEVERSION)
    {
        //串口端口配置
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        QByteArray data = message.data;

        QString strOnline_ModuleType = tr("DCP3");

        QString strTemp;
        strTemp = QString(("%1%2%3%4%5%6%7%8%9%10%11%12%13%14%15%16"))
                .arg(data[13]).toUpper().arg(data[14]).toUpper().arg(data[15]).toUpper().arg(data[16]).toUpper()
                .arg(data[17]).toUpper().arg(data[18]).toUpper().arg(data[19]).toUpper().arg(data[20]).toUpper()
                .arg(data[21]).toUpper().arg(data[22]).toUpper().arg(data[23]).toUpper().arg(data[24]).toUpper()
                .arg(data[25]).toUpper().arg(data[26]).toUpper().arg(data[27]).toUpper().arg(data[28]).toUpper();
        strTemp= strTemp.simplified();
        pLabelMPUVer->setText(strTemp);

        QString ver1,ver2,ver3,ver4;
        ver1=QString(("%1")).arg(MAKEWORD(data[33], data[34]), 4, 16,QLatin1Char('0')).toUpper();
        ver2 =QString(("%1")).arg(MAKEWORD(data[31], data[32]), 4, 16,QLatin1Char('0')).toUpper();
        ver3 =QString(("%1")).arg(MAKEWORD(data[35], data[36]), 4, 16,QLatin1Char('0')).toUpper();

        QByteArray  array;
        array.append(data[77]).append(data[78]).append(data[79]).append(data[80]).append(data[81]).append(data[82]).append(data[83]).append(data[84]);
        ver4 =QString::fromLocal8Bit(array);
        if(((int)data[77]==48)
                &&((int)data[78]==48)
                &&((int)data[79]==48)
                &&((int)data[80]==48)
                &&((int)data[81]==48)
                &&((int)data[82]==48)
                &&((int)data[83]==48)
                &&((int)data[84]==48))
        {
            strTemp = QString(("%1%2-%3"))
                    .arg(ver1)
                    .arg(ver2)
                    .arg(ver3);
        }
        else
        {
            strTemp = QString(("%1%2-%3-%4"))
                    .arg(ver1)
                    .arg(ver2)
                    .arg(ver3)
                    .arg(ver4);
        }
        if(strTemp.startsWith("FF"))
        {
            strTemp.replace(0,2,"");
        }
        pLabelLogicVer->setText(strTemp);

        ver1=QString(("%1")).arg(MAKEWORD(data[39], data[40]), 4, 16,QLatin1Char('0')).toUpper();
        ver2 =QString(("%1")).arg(MAKEWORD(data[37], data[38]), 4, 16,QLatin1Char('0')).toUpper();


        strTemp = QString(("%1%2"))
                .arg(ver1)
                .arg(ver2);
        if(strTemp.startsWith("FF"))
        {
            strTemp.replace(0,2,"");
        }
        pLabelDataBaseVer->setText(strTemp);

        strTemp = QString(("%1-%2-%3-%4-%5-%6"))
                .arg((BYTE)data[45], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[46], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[47], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[48], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[49], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[50], 2, 16, QLatin1Char('0')).toUpper();
        pLabelMAC1->setText(strTemp);

        strTemp = QString(("%1-%2-%3-%4-%5-%6"))
                .arg((BYTE)data[51], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[52], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[53], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[54], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[55], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[56], 2, 16, QLatin1Char('0')).toUpper();
        pLabelMAC2->setText(strTemp);

        strTemp = QString(("%1-%2-%3-%4-%5-%6"))
                .arg((BYTE)data[65], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[66], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[67], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[68], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[69], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[70], 2, 16, QLatin1Char('0')).toUpper();
        pLabelMAC3->setText(strTemp);

        strTemp = QString(("%1-%2-%3-%4-%5-%6"))
                .arg((BYTE)data[71], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[72], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[73], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[74], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[75], 2, 16, QLatin1Char('0')).toUpper()
                .arg((BYTE)data[76], 2, 16, QLatin1Char('0')).toUpper();
        pLabelMAC4->setText(strTemp);


        if((BYTE)data[58]==0xFF)
        {
            int hi_ver,low_ver;
            low_ver =data[57]&0xF;
            hi_ver =(data[57]>>4)&0xF;
            QString str = QString("%1.%2").arg(QString::number(hi_ver))
                    .arg(QString::number(low_ver));
            pLabelMPUHardWareVer->setText(str);
        }else
        {
            WORD wVer =MAKEWORD(data[57], data[58]);
            pLabelMPUHardWareVer->setText(QString::number(wVer));
        }
        float *fFDdata;
        long dwTemp;
        dwTemp=MAKEDWORD(MAKEWORD(data[59],data[60]), MAKEWORD(data[61],data[62]));
        fFDdata=(float *)&dwTemp;

        QString str = QString::number(*fFDdata, 'f', 2);
        pLabelMPUBOOTVer->setText(str);

        if((BYTE)data[64]==0xFF)
        {
            int hi_ver,low_ver;
            low_ver =data[63]&0xF;
            hi_ver =(data[63]>>4)&0xF;
            if(low_ver<10)
            {
                QString str = QString("%1.%2%3").arg(QString::number(hi_ver))
                        .arg(QString::number(0)).arg(QString::number(low_ver));
                pLabelMPUFPGAVer->setText(str);
            }
            else
            {
                QString str = QString("%1.%2").arg(QString::number(hi_ver))
                        .arg(QString::number(low_ver));
                pLabelMPUFPGAVer->setText(str);

            }


        }else
        {
            WORD wVer =MAKEWORD(data[63], data[64]);
            pLabelMPUFPGAVer->setText(QString::number(wVer));
        }

        bGetVersions = true;
    }
    else if(message.id == ID_GETHARDWAREINFO)
    {
        //KeyviaDebug() << "ID_GETHARDWAREINFO";
        //串口端口配置
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        WORD tmpWord = 0;
        float tmpFloatWord = 0;

        if(SupperCapacitorList.length()!=6)
        {
           return;
        }

        pLabelSupperCapatitorTime->setText(tr("Refresh In ")+QString::number(SupperCapatitorNextTime)+tr(" Minutes"));

        tmpWord = MAKEWORD(data[13],data[14]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;
            tmpFloatWord = tmpshortWord* 0.01;
        }

        pLabelCPUT->setText(QString::number(tmpFloatWord,'f',2));

        tmpWord = MAKEWORD(data[15],data[16]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;
            tmpFloatWord = tmpshortWord* 0.01;
        }
        pLabelAnalogT->setText(QString::number(tmpFloatWord,'f',2));

        tmpWord = MAKEWORD(data[17],data[18]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;
            tmpFloatWord = tmpshortWord* 0.01;
        }
        pLabelAnalogH->setText(QString::number(tmpFloatWord,'f',2));

        tmpWord = MAKEWORD(data[19],data[20]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;
            tmpFloatWord = tmpshortWord* 0.01;
        }
        if(tmpFloatWord == -1)
            pLabelPowerT->setText("--");
        else
            pLabelPowerT->setText(QString::number(tmpFloatWord));

        tmpWord = MAKEWORD(data[21],data[22]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;
            tmpFloatWord = tmpshortWord* 0.01;
        }
        if(tmpFloatWord==-1)
            pLabelPowerH->setText("--");
        else
            pLabelPowerH->setText(QString::number(tmpFloatWord));




        for(int i=0;i<SupperCapacitorList.length();i++)
        {
            if("NULL"!=SupperCapacitorList[i])
            {
                for(int ii=0;ii<SupperCapacitorList.length();ii++)
                {
                    if("NULL"==SupperCapacitorList[ii])
                    {
                        SupperCapacitorList[ii]="0";
                    }
                }
                break;
            }
        }


        pLabelSupperCapatitorESR->setText(SupperCapacitorList[0]);
        pLabelSupperCapatitorCap->setText(SupperCapacitorList[1]);
        pLabelSupperCapatitorT->setText(SupperCapacitorList[2]);
        pLabelSupperCapatitorLifeESR->setText(SupperCapacitorList[3]);
        pLabelSupperCapatitorLifeCap->setText(SupperCapacitorList[4]);
        pLabelSupperCapatitorLife->setText(SupperCapacitorList[5]);

        tmpWord = MAKEWORD(data[35],data[36]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;
            tmpFloatWord = tmpshortWord* 0.01;
        }
        pLabelCpuCoreV->setText(QString::number(tmpFloatWord));

        tmpWord = MAKEWORD(data[37],data[38]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;
            tmpFloatWord = tmpshortWord* 0.01;
        }
        pLabelCpuCoreI->setText(QString::number(tmpFloatWord));

        tmpWord = MAKEWORD(data[39],data[40]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;
            tmpFloatWord = tmpshortWord* 0.01;
        }
        pLabelCpuCoreP->setText(QString::number(tmpFloatWord));


        tmpWord = MAKEWORD(data[41],data[42]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;
            tmpFloatWord = tmpshortWord* 0.01;
        }
        pLabelBackPlantV->setText(QString::number(tmpFloatWord));

    }
    else if(message.id == ID_GOOSESTATUS)
    {
        if (0x20 == (data[10]&0x20))
        {
            return;
        }

        BYTE num=data[13];
        BYTE visibleNum=0;


        if(num>GooseMaxCount)
        {


           if(GooseMaxCount==0)
           {
               GooseMaxCount=num;

               for(int i=0;i<GooseMaxCount;i++)
               {
                 GooseTemp[i]=new KeyviaGooseStatus(this);
                 GooseStatusVLayout->addWidget(GooseTemp[i]);
                 if(iColorStyle==2)
                 {
                     QString setStyleSheetstr;
#ifdef Q_OS_LINUX
                     setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R_2)+","
                                                              +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                              +QString::number(SCREEN_BACK_COLOR_B_2)+");";
#else
                     setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                                                              +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                              +QString::number(SCREEN_BACK_COLOR_R_2)+");";
#endif
                   GooseTemp[i]->setStyleSheet(setStyleSheetstr);
                 }
                 else
                 {
                     QString setStyleSheetstr;

#ifdef Q_OS_LINUX
                     setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R)+","
                                                              +QString::number(SCREEN_BACK_COLOR_G)+","
                                                              +QString::number(SCREEN_BACK_COLOR_B)+");";
#else
                     setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B)+","
                                                              +QString::number(SCREEN_BACK_COLOR_G)+","
                                                              +QString::number(SCREEN_BACK_COLOR_R)+");";
#endif
                   GooseTemp[i]->setStyleSheet(setStyleSheetstr);
                 }

               }
           }
           else
           {
               for(int i=GooseMaxCount;i<num;i++)
               {
                 GooseTemp[i]=new KeyviaGooseStatus(this);
                 GooseStatusVLayout->addWidget(GooseTemp[i]);
                 if(iColorStyle==2)
                 {
                     QString setStyleSheetstr;
                     setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R_2)+","
                                                              +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                              +QString::number(SCREEN_BACK_COLOR_B_2)+");";

                   GooseTemp[i]->setStyleSheet(setStyleSheetstr);
                 }
                 else
                 {
                     QString setStyleSheetstr;
                     setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R)+","
                                                              +QString::number(SCREEN_BACK_COLOR_G)+","
                                                              +QString::number(SCREEN_BACK_COLOR_B)+");";
                   GooseTemp[i]->setStyleSheet(setStyleSheetstr);
                 }

               }

               GooseMaxCount=num;
           }
        }


        for(int i=0;i<GooseMaxCount;i++)
        {
            if(GooseTemp[i]->isVisible())
                visibleNum=i;
        }

        for(int i=0;i<num||i<=visibleNum;i++)
        {
            if(i<num)
            {
                GooseStatus temp;

                memcpy(&temp,data.data()+i*sizeof(GooseStatus)+14,sizeof(GooseStatus));

                GooseTemp[i]->loadStatus(&temp);
                GooseTemp[i]->setVisible(true);
            }
            else if(i<visibleNum)
                GooseTemp[i]->setVisible(false);
        }
    }

}

void  KeyviaStatersWidget::timeDoneGetHardWareStaters()
{

    if (isConnectedToService ==true)
    {

        if(!bGetHardWareStaters)
        {
            TRXMessage message;
            message.type = 0;
            message.id = ID_GETHARDWAREINFO;
            emit sendMessage(message);
        }
    }
}

void  KeyviaStatersWidget::timeDone()
{
    if(bWrongItem == true)
    {
        pTimer->stop();
        NoteBox(tr(""),tr("Vision is too old.Please update to the latest software"),this,QMessageBox::Information);
    }

    if(iClearDisableWDOGTimes==1)
    {
        iClearDisableWDOGTimes=0;
        iPushDisableWDOGTimes=0;
    }
    else
    {
        if(iClearDisableWDOGTimes>1)
           iClearDisableWDOGTimes--;
    }

    if (isConnectedToService ==true)
    {
        if(!(bGetEth1[0]&&bGetEth1[1]&&bGetEth1[2]&&bGetEth1[3]&&bGetEth1[4]&&
             bGetEth2[0]&&bGetEth2[1]&&bGetEth2[2]&&bGetEth2[3]&&bGetEth2[4]
             //            &&bGetEth3[0]&&bGetEth3[1]&&bGetEth3[2]&&bGetEth3[3]&&bGetEth3[4]
             ))
        {

            TRXMessage message;
            message.type = 0;
            message.id = ID_GETCOMMADDRESS;
            message.data[0] = 7;
            emit sendMessage(message);
        }

        if(!(bGetSerial1&&bGetSerial2))
        {
            TRXMessage message;
            message.type = 0;
            message.id = ID_GETCOMMADDRESS;
            message.data[0] = 5;
            emit sendMessage(message);
        }

        if((!bGetStatues) && (bGetEth1[0]&&bGetEth1[1]&&bGetEth1[2]&&bGetEth1[3]&&bGetEth1[4]&&
                              bGetEth2[0]&&bGetEth2[1]&&bGetEth2[2]&&bGetEth2[3]&&bGetEth2[4]
                              //            &&bGetEth3[0]&&bGetEth3[1]&&bGetEth3[2]&&bGetEth3[3]&&bGetEth3[4]
                              &&bGetSerial1&&bGetSerial2
                              ))
        {

            //KeyviaDebug() << "wanted states";
            TRXMessage message;
            message.type = 0;
            message.id = ID_MODULESTATUS;
            emit sendMessage(message);
        }

        if((!bGetVersions))
        {

            //KeyviaDebug() << "wanted states";
            TRXMessage message;
            message.type = 0;
            message.id = ID_MODULEVERSION;
            emit sendMessage(message);

            //KeyviaDebug()<<"***********ID_MODULEVERSION  send";
        }
        if((!bHaveGetLicense))
        {

          //  KeyviaDebug() << "wanted states";
            TRXMessage message;
            message.type = 0;
            message.id = ID_GETLICENSE;
            emit sendMessage(message);
        }

    }
}
void  KeyviaStatersWidget::getGooseStatusSlot()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GOOSESTATUS;
        emit sendMessage(message);
    }
}

void  KeyviaStatersWidget::clearPushVersionByTimer()
{
    iPushVersionTimes=0;
    clearPushVersionTimer->stop();
}
void  KeyviaStatersWidget::disableWdog()
{

    if(disableWatchDog)
        return;

    iClearDisableWDOGTimes=5;


    if(iPushDisableWDOGTimes>4)
    {
        QString flagfile = QString("touch /usr/local/disablewdog");
        QProcess::startDetached(flagfile);

        QString rbootfile = QString("reboot");
        QProcess::startDetached(rbootfile);


        timeWhenDisableWDog=59;
        iPushDisableWDOGTimes=0;

    }
    else
        iPushDisableWDOGTimes++;

}

KeyviaStatersWidget::~KeyviaStatersWidget()
{
    disableWatchDog=false;
    iPushDisableWDOGTimes=0;
}

void  KeyviaStatersWidget::enterDebugMode()
{

    if(iPushVersionTimes>4)
    {
        if(!bDebugMode)
        {
          bDebugMode=true;
          iPushVersionTimes=0;

          CurrentPartionName->show();
          CurrentPartion->show();
          CurrentKernelVersionName->show();
          CurrentKernelVersion->show();

          pLabelDbbhsTypeAndVersionName->show();
          pLabelNamedefineTypeAndVersionName->show();
          pLabelDbbhsTypeAndVersion->show();
          pLabelNamedefineTypeAndVersion->show();

          pEMMCGBox->show();

          NoteBox(QString(""),tr("Enable Debug !!"),this,QMessageBox::Information);
        }
        else
        {
            bDebugMode=false;
            bStartTestReport=false;
            iPushVersionTimes=0;

            CurrentPartionName->hide();
            CurrentPartion->hide();
            CurrentKernelVersionName->hide();
            CurrentKernelVersion->hide();

            pLabelDbbhsTypeAndVersionName->hide();
            pLabelNamedefineTypeAndVersionName->hide();
            pLabelDbbhsTypeAndVersion->hide();
            pLabelNamedefineTypeAndVersion->hide();
            pEMMCGBox->hide();
        }

    }
    else
    {
        iPushVersionTimes++;
        if(clearPushVersionTimer->isActive())
            clearPushVersionTimer->stop();

        clearPushVersionTimer->start(10000);
    }
}


