#include "keyviatestwidget.h"

KeyviaTestWidget::KeyviaTestWidget(QWidget *parent) :
    QWidget(parent)
{
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    bFinishLoadWidget = false;
    b_tabFoucsChange=false;
    setupWidget();
}
KeyviaTestWidget::~KeyviaTestWidget()
{
    bBoostMessageWhenTestUart=false;

    if(NULL!=drawplot)
       drawplot->close();

}
void  KeyviaTestWidget::setupWidget()
{
    setupWidgetSTEP1();
}
void  KeyviaTestWidget::setupWidgetSTEP1()
{
    QVBoxLayout *menuTestVLayout = new QVBoxLayout(this);
    setLayout(menuTestVLayout);

    setContentsMargins(0,0,0,0);
    menuTestVLayout->setContentsMargins(0,0,0,0);

    testTabWidget = new QTabWidget(this);
    menuTestVLayout->addWidget(testTabWidget);

    info = new QLabel(this);
    info->setText("");

    info->setFixedWidth(300);

    QHBoxLayout *infoHlayout=new QHBoxLayout;
    infoHlayout->addWidget(info);
    infoHlayout->addStretch();
    menuTestVLayout->addLayout(infoHlayout);

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
    info->setPalette(paWhite);
    info->setHidden(true);
    info->setAlignment(Qt::AlignLeft);

#ifdef Q_OS_LINUX
    testTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                 QTabBar::tab{height:45}\
                                  QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                  QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                  QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                  ");
#else
    testTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                 QTabBar::tab{height:45}\
                                  QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                  QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                  QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                                  ");
#endif


    BOWidget = new QWidget(this);
    testTabWidget->addTab(BOWidget,tr("Digital Output"));
#ifdef Q_OS_LINUX
    FrontPanelWidget = new QWidget(this);
    testTabWidget->addTab(FrontPanelWidget,tr("Front Panel"));
#endif

    ReportTriggerWidget = new QWidget(this);
    testTabWidget->addTab(ReportTriggerWidget,tr("Reports Simulate"));


    DisturbanceWidget = new QWidget(this);
    testTabWidget->addTab(DisturbanceWidget,tr("Disturbance Data"));
#ifdef Q_OS_LINUX
    UartWidget = new QWidget(this);
    testTabWidget->addTab(UartWidget,tr("Inner Serial"));   //2020 0228 move by du
#endif
    RestartWidget = new QWidget(this);
    testTabWidget->addTab(RestartWidget,tr("Restart"));

//    LiveScreenWidget = new QWidget(this);
//    testTabWidget->addTab(LiveScreenWidget,tr("Screen Live"));
//    testTabWidget->setTabEnabled(testTabWidget->count()-1,false);
//    LiveScreenWidget->hide();


    drawplot = new KeyviaPlotTestWidget;


    drawplot->setGeometry(0,0,480,640);
    drawplot->hide();

    connect(drawplot,SIGNAL(hidePlotDotPageSingnal()),this,SLOT(hidePlotDotPage()));
    connect(this,SIGNAL(drawplotsignal(int,int,int)),drawplot,SLOT(draw_point(int,int,int)));
    connect(((MainWindow*)(pKeyviaMainWindow))->keys, SIGNAL(sentKeyEvent(input_event)),drawplot,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);

    connect(((MainWindow*)(pKeyviaMainWindow))->keys, SIGNAL(sentKeyEvent(input_event)),this,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);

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

        DisturbanceWidget->setStyleSheet(setStyleSheetstr);
#ifdef Q_OS_LINUX
        FrontPanelWidget->setStyleSheet(setStyleSheetstr);
        UartWidget->setStyleSheet(setStyleSheetstr);
#endif
        RestartWidget->setStyleSheet(setStyleSheetstr);
    }
    else
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B)+","
                +QString::number(SCREEN_BACK_COLOR_G)+","
                +QString::number(SCREEN_BACK_COLOR_R)+");"
                +"color: rgb("+QString::number(TITLE_NAME_COLOR_B)+","
                +QString::number(TITLE_NAME_COLOR_G)+","
                +QString::number(TITLE_NAME_COLOR_R)+");";

        DisturbanceWidget->setStyleSheet(setStyleSheetstr);
#ifdef Q_OS_LINUX
        FrontPanelWidget->setStyleSheet(setStyleSheetstr);
        UartWidget->setStyleSheet(setStyleSheetstr);
#endif
        RestartWidget->setStyleSheet(setStyleSheetstr);
    }
#endif

    setupBOWidget();
    QTimer::singleShot(100,this,SLOT(setupBODataWidget()));
}



void  KeyviaTestWidget::setupWidgetSTEP2()
{

#ifdef Q_OS_LINUX
    setupFrontPanelWidget();
    setupUartWidget();
#endif
    setupReportTriggerWidget();
    setupDisturbanceWidget();
    setupRestartWidget();
//    setupLiveScreenWidget();

    QTimer::singleShot(100,this,SLOT(setupDataWidget()));
}
void  KeyviaTestWidget::setupDataWidget()
{

#ifdef Q_OS_LINUX
    setupFrontPanelDataWidget();
    setupUartDataWidget();
#endif
    setupReportTriggerDataWidget();
    setupDisturbanceDataWidget();
    setupRestartDataWidget();
    connect(testTabWidget,SIGNAL(currentChanged(int)),this,SLOT(currentTabChanger(int)));

    bFinishLoadWidget = true;
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
}

void  KeyviaTestWidget::setupBOWidget()
{
    QVBoxLayout *BOVLayout = new QVBoxLayout();
    BOWidget->setLayout(BOVLayout);

    BOTable =  new KeyviaTableView(this);

    connect(BOTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));

    m_Model_BO = new KeyviaCenterModel(this);
    BOTable->setModel(m_Model_BO);
    BOVLayout->addWidget(BOTable);
    edit_text_pulseTime = new KeyviaItemIntSpanBoxValue(this);

    wBORowCount = moduleobject->m_T130_RelayDispTable.wTCCount;
    wBOColCount = 4;

    m_Model_BO->setColumnCount(wBOColCount);
    m_Model_BO->setRowCount(wBORowCount);

    BOTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.") << tr("Name")<<tr("Pulse(ms)")<< tr("Test");
    m_Model_BO->setHorizontalHeaderLabels(headers);

    BOTable->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    BOTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行

    BOTable->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);
    BOTable->horizontalHeader()->setStretchLastSection(true);
    BOTable->verticalScrollBar()->setStyleSheet(
                                                "QScrollBar:vertical {"
                                                "margin: 0px 0px 0px 0px;"
                                                "width: 30px;"
                                                "}"
                                                ".QScrollBar::add-line:vertical"
                                                "{"
                                                "height:0px;"
                                                "}"
                                              ".QScrollBar::sub-line:vertical"
                                              "{"
                                              "height:0px;"
                                              "}"
                                              );

    BOTable->setItemDelegateForColumn(2,edit_text_pulseTime);
    //设置列宽
    BOTable->setColumnWidth(0,35);
    BOTable->setColumnWidth(1,220);
    BOTable->setColumnWidth(2,95);
    BOTable->setColumnWidth(3,45);
    m_Model_BO->addAlignLeftColumn(1);

}
void  KeyviaTestWidget::setupBODataWidget()
{
    //初始化数据
    T130_TC_Disp tcDisp;
    QList<T130_TC_Disp> *list = &(moduleobject->KF130_TCList);
    QListIterator<T130_TC_Disp> i(*list);

    int n = 0;
    QModelIndex s;
    QString str;
    while(i.hasNext())
    {
        tcDisp = i.next();


        s = m_Model_BO->index(n,0,QModelIndex());
        m_Model_BO->setData(s,n+1);

        bool ok;
        if(moduleobject->m_TNameConfTable.wTCCount!=0)
        {
            str = moduleobject->GetTCName(n,&ok);

            if(ok == false)
            {
                if (g_dbTranslator.m_bIsDBTransOk == true)
                {
                    str = QString::fromUtf8(g_dbTranslator.GetTCTr(n));
                }
                else
                {
                    str = GetCorrectUnicode(QByteArray(tcDisp.strCHName));

                }
            }

        }

        s = m_Model_BO->index(n,1,QModelIndex());
        m_Model_BO->setData(s,str);

        str = QString::number(1000);
        s = m_Model_BO->index(n,2,QModelIndex());
        m_Model_BO->setData(s,str);

        str = tr("Start");
        s = m_Model_BO->index(n,3,QModelIndex());
        m_Model_BO->setData(s,str);


        m_Model_BO->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_BO->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_BO->item(n,3)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        BOTable->setRowHeight(n,40);
        n++;
    }
    connect(BOTable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellBOwidgetCurrentChanged(QModelIndex,QModelIndex)));
    connect(BOTable,SIGNAL(clicked(QModelIndex)),this,SLOT(cellBOwidgetClicked(QModelIndex)));


    BOTable->installEventFilter(this);
    QTimer::singleShot(100,this,SLOT(setupWidgetSTEP2()));

}
void  KeyviaTestWidget::setupFrontPanelWidget()
{
    QVBoxLayout *FrontPanelVLayout = new QVBoxLayout();
    FrontPanelWidget->setLayout(FrontPanelVLayout);

    QGroupBox *pKeyTestGBox = new QGroupBox(this);
    pKeyTestGBox->setTitle(tr("Keys"));
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        pKeyTestGBox->setPalette(paWhite);
    }
    pKeyTestGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                 QLabel{border:2px groove gray;border-radius:5px;padding:0px 0px} \
                                ");//OK
    QHBoxLayout *keyTestHLayout = new QHBoxLayout();
    pKeyTestGBox->setLayout(keyTestHLayout);
    pKeyTest = new KeyviaKeyTest();
    keyTestHLayout->addStretch();
    keyTestHLayout->addWidget(pKeyTest);
    keyTestHLayout->addStretch();


    LedsWidget = new QWidget(this);

    QGroupBox *pLedsTestGBox = new QGroupBox(this);
    pLedsTestGBox->setTitle(tr("LEDs"));
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        pLedsTestGBox->setPalette(paWhite);
    }
    pLedsTestGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                                                ");//OK

    QHBoxLayout *ledsTestHLayout = new QHBoxLayout();
    pLedsTestGBox->setLayout(ledsTestHLayout);
    ledsTestHLayout->addStretch();
    ledsTestHLayout->addWidget(LedsWidget);
    ledsTestHLayout->addStretch();

    TouchPadWidget = new QWidget(this);
    QGroupBox *pTouchPadGBox = new QGroupBox(this);
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        pTouchPadGBox->setPalette(paWhite);
    }
    pTouchPadGBox->setTitle(tr("Touchpad"));
    pTouchPadGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                                                ");//OK

    QHBoxLayout *TouchPadHLayout = new QHBoxLayout();
    pTouchPadGBox->setLayout(TouchPadHLayout);
    TouchPadHLayout->addStretch();
    TouchPadHLayout->addWidget(TouchPadWidget);
    TouchPadHLayout->addStretch();

    FrontPanelVLayout->addWidget(pKeyTestGBox);
    FrontPanelVLayout->addWidget(pLedsTestGBox);
    FrontPanelVLayout->addWidget(pTouchPadGBox);


    setupLedsWidget();
    setupTouchPadWidget();
    setupKeysWidget();
}

void  KeyviaTestWidget::setupFrontPanelWidget0()
{
    QVBoxLayout *FrontPanelVLayout = new QVBoxLayout();
    FrontPanelWidget->setLayout(FrontPanelVLayout);

    QHBoxLayout *keyTestHLayout = new QHBoxLayout();
    pKeyTest = new KeyviaKeyTest(this);
    keyTestHLayout->addStretch();
    keyTestHLayout->addWidget(pKeyTest);
    keyTestHLayout->addStretch();

    LedsWidget = new QWidget(this);
    TouchPadWidget = new QWidget(this);

    FrontPanelVLayout->addLayout(keyTestHLayout);
    FrontPanelVLayout->addWidget(LedsWidget);
    FrontPanelVLayout->addWidget(TouchPadWidget);


    setupLedsWidget();
    setupTouchPadWidget();
    setupKeysWidget();
}
void  KeyviaTestWidget::setupFrontPanelDataWidget()
{
    setupLedsDataWidget();
    setupTouchPadDataWidget();
    setupKeysDataWidget();
}
void  KeyviaTestWidget::setupLedsWidget()
{
    QVBoxLayout *LedsVLayout = new QVBoxLayout();
    LedsWidget->setLayout(LedsVLayout);


    QHBoxLayout *LedsHLay = new QHBoxLayout();
    LedsLabel = new QLabel();

    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        LedsLabel->setPalette(paWhite);
    }

    pBtnLeds = new QPushButton(this);

#ifdef Q_OS_LINUX
    pBtnLeds->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnLeds->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                            "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
#endif
    pBtnLeds->setText(tr("Start"));
    pBtnLeds->setFixedWidth(100);

    pBtnLeds2 = new QPushButton(this);

#ifdef Q_OS_LINUX
    pBtnLeds2->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    if(((MainWindow*)(pKeyviaMainWindow))->leds->bLedsTestNotStop)
    {
       pBtnLeds->setEnabled(false);
       pBtnLeds2->setText(tr("Stop"));
    }
    else
    {
       pBtnLeds->setEnabled(true);
       pBtnLeds2->setText(tr("Start"));
    }
#else
    pBtnLeds2->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                            "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
#endif


    pBtnLeds2->setFixedWidth(100);

    LedsLabel->setText(tr("First \"Start\":Leds Test One Time\nSecond \"Start\":Leds Test Will Not Stop Until \"Stop\" Pressed"));

    LedsLabel->setWordWrap(true);


    pBtnReport=new QPushButton(this);

    if(!bDebugMode)
        pBtnReport->hide();


    if(bStartTestReport)
    {
        pBtnReport->setText("Break");
    }
    else
    {
        pBtnReport->setText("Report");
    }

    pBtnReport->setFixedWidth(100);


    QVBoxLayout *LedsVLay = new QVBoxLayout();
    LedsVLay->addWidget(pBtnLeds);
    LedsVLay->addWidget(pBtnLeds2);
    LedsVLay->addWidget(pBtnReport);

    LedsHLay->addSpacing(50);
    LedsHLay->addLayout(LedsVLay);
    LedsHLay->addSpacing(30);
    LedsHLay->addWidget(LedsLabel);
    LedsHLay->addSpacing(50);



    LedsVLayout->addStretch();
    LedsVLayout->addLayout(LedsHLay);
    LedsVLayout->addStretch();

    LedsVLayout->addStretch();
    connect(pBtnLeds ,SIGNAL(clicked()),this,SLOT(on_pBtnLeds_clicked()));
    connect(pBtnLeds2 ,SIGNAL(clicked()),this,SLOT(on_pBtnLeds_clicked2()));
    connect(pBtnReport ,SIGNAL(clicked()),this,SLOT(on_pBtnreports_clicked()));
}
void  KeyviaTestWidget::setupLedsDataWidget()
{
#ifdef Q_OS_LINUX
    connect(this,SIGNAL(startLedsTest()) ,((MainWindow*)(pKeyviaMainWindow))->leds ,SLOT(keyviaLedTest2()),Qt::DirectConnection);
    connect(this,SIGNAL(startLedsTest2()) ,((MainWindow*)(pKeyviaMainWindow))->leds ,SLOT(keyviaLedTest3()),Qt::DirectConnection);
    connect(this,SIGNAL(StopLedsTest()) ,((MainWindow*)(pKeyviaMainWindow))->leds ,SLOT(keyviaLedTestStop()),Qt::DirectConnection);
#endif
}

void  KeyviaTestWidget::setupUartWidget()
{
    QVBoxLayout *UartVLayout = new QVBoxLayout();
    UartWidget->setLayout(UartVLayout);


    QHBoxLayout *UartStartHLay = new QHBoxLayout();
    UartStartLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        UartStartLabel->setPalette(paWhite);
    }
    pBtnUartStart = new QPushButton(this);


    pBtnUartStart->setText(tr("Start"));
    pBtnUartStart->setFixedWidth(100);

    UartStartLabel->setText(tr("Set LED to Display Communication Status"));
    UartStartLabel->setWordWrap(true);
    UartStartLabel->setFixedWidth(260);

    UartStartHLay->addSpacing(50);
    UartStartHLay->addWidget(pBtnUartStart);
    UartStartHLay->addSpacing(10);
    UartStartHLay->addWidget(UartStartLabel);
    UartStartHLay->addSpacing(50);

    QHBoxLayout *UartStopHLay = new QHBoxLayout();
    UartStopLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        UartStopLabel->setPalette(paWhite);
    }


    UartStopLabel->setText(tr("The 14th LED is for \"Sending\" and The 15th LED is for \"Receiving\""));
    UartStopLabel->setWordWrap(true);
    UartStopLabel->setFixedWidth(260);


    pBtnUartStop = new QPushButton(this);
    pBtnUartStop->setText(tr("Stop"));
    pBtnUartStop->setFixedWidth(100);



    UartStopHLay->addSpacing(50);
    UartStopHLay->addWidget(pBtnUartStop);
    UartStopHLay->addSpacing(10);
    UartStopHLay->addWidget(UartStopLabel);
    UartStopHLay->addSpacing(50);


    QHBoxLayout *InfoUartHLay = new QHBoxLayout();
    QLabel *InfoUartLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        InfoUartLabel->setPalette(paWhite);
    }
    infoUart = new QLabel(this);
    infoUart->setText(QString(" "));

    InfoUartLabel->setText("");
    InfoUartLabel->setWordWrap(true);

    InfoUartHLay->addSpacing(50);
    InfoUartHLay->addWidget(InfoUartLabel);
    InfoUartHLay->addSpacing(30);
    InfoUartHLay->addWidget(infoUart);
    InfoUartHLay->addSpacing(50);


    QVBoxLayout *UartStatusVLay = new QVBoxLayout();
    QHBoxLayout *UartStatusH1Lay = new QHBoxLayout();
    QHBoxLayout *UartStatusH2Lay = new QHBoxLayout();
    QHBoxLayout *UartStatusH3Lay = new QHBoxLayout();
    QHBoxLayout *UartStatusH4Lay = new QHBoxLayout();

    UartStatusVLay->addLayout(UartStatusH1Lay);
    UartStatusVLay->addSpacing(20);
    UartStatusVLay->addLayout(UartStatusH2Lay);
    UartStatusVLay->addSpacing(20);
    UartStatusVLay->addLayout(UartStatusH3Lay);
    UartStatusVLay->addSpacing(20);
    UartStatusVLay->addLayout(UartStatusH4Lay);

    QLabel *pSendMessageCountPre=new QLabel(this);
    QLabel *pReceivedMessageCountPre=new QLabel(this);


    pSendMessageCountPre->setFixedWidth(100);
    pReceivedMessageCountPre->setFixedWidth(100);

    pSendMessageCountPre->setText(tr("SEND/ERROR")+":");
    pReceivedMessageCountPre->setText(" "+tr("GET/ERROR")+":");

    pSendMessageCount=new QLabel(this);
    pReceivedMessageCount=new QLabel(this);

    QLabel *pNote=new QLabel(this);
    pNote->setText(tr("Testing Link Quality Will Pause Protocol Communication Between HMI and MPU"));
    pNote->setWordWrap(true);
    pNote->setFixedWidth(400);

    pBtnBoostMessage = new QPushButton(this);
    pBtnBoostMessage->setText(tr("Start"));
    pBtnBoostMessage->setProperty("start",true);
    pBtnBoostMessage->setFixedWidth(100);


    QLabel *pNoteShowBoost=new QLabel(this);
    pNoteShowBoost->setText(tr("Test The Link Quality Between HMI and MPU"));
    pNoteShowBoost->setWordWrap(true);
    pNoteShowBoost->setFixedWidth(260);

    connect(pBtnBoostMessage,SIGNAL(clicked(bool)),this,SLOT(pbtnBoostMessageSlot()));


    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        pSendMessageCount->setPalette(paWhite);
        pReceivedMessageCount->setPalette(paWhite);


        pSendMessageCountPre->setPalette(paWhite);
        pReceivedMessageCountPre->setPalette(paWhite);

        pNote->setPalette(paWhite);
        pNoteShowBoost->setPalette(paWhite);

    }

#ifdef Q_OS_LINUX
    pBtnUartStart->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnUartStop->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnBoostMessage->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnUartStart->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                 "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnUartStop->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnBoostMessage->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                    "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
#endif







    UartStatusH1Lay->addSpacing(50);
    UartStatusH1Lay->addWidget(pBtnBoostMessage);
    UartStatusH1Lay->addSpacing(10);
    UartStatusH1Lay->addWidget(pNoteShowBoost);
    UartStatusH1Lay->addStretch();

    UartStatusH2Lay->addSpacing(50);
    UartStatusH2Lay->addWidget(pNote);
    UartStatusH2Lay->addStretch();


    UartStatusH3Lay->addSpacing(50);
    UartStatusH3Lay->addWidget(pReceivedMessageCountPre);
    UartStatusH3Lay->addSpacing(10);
    UartStatusH3Lay->addWidget(pReceivedMessageCount);
    UartStatusH3Lay->addStretch();

    UartStatusH4Lay->addSpacing(50);
    UartStatusH4Lay->addWidget(pSendMessageCountPre);
    UartStatusH4Lay->addSpacing(10);
    UartStatusH4Lay->addWidget(pSendMessageCount);
    UartStatusH4Lay->addStretch();


    UartVLayout->addStretch();
    UartVLayout->addLayout(UartStartHLay);
    UartVLayout->addStretch();
    UartVLayout->addLayout(UartStopHLay);
    UartVLayout->addStretch();
    UartVLayout->addLayout(UartStatusVLay);
    UartVLayout->addStretch();
    UartVLayout->addLayout(InfoUartHLay);
    UartVLayout->addStretch();

    UartVLayout->addStretch();

    QTimer *pRefreshUartStatus=new QTimer(this);

    connect(pRefreshUartStatus,SIGNAL(timeout()),this,SLOT(timeoutRefreshUartStatusSlot()));

    pRefreshUartStatus->start(100);

    QTimer *pBoostUartStatus=new QTimer(this);
    connect(pBoostUartStatus,SIGNAL(timeout()),this,SLOT(timeoutBoostMessageSlot()));
    pBoostUartStatus->start(20);


}

void  KeyviaTestWidget::timeoutBoostMessageSlot()
{
    if(!this->isVisible())
        return;

    if(!bBoostMessageWhenTestUart)
        return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCLOCK;

    //发送获取时钟参数的消息,发送队列只有100条,实际每秒交互小于50次，如果某一天换了其他通讯模式，请调节定时器pBoostUartStatus的周期

    ((MainWindow*)(pKeyviaMainWindow))->pSendObject->sendMessageToService(message);

}

void  KeyviaTestWidget::timeoutRefreshUartStatusSlot()
{
    if(!this->isVisible())
        return;

    pSendMessageCount->setText(QString::number(u64_SendMessageFrames)+tr("Frame")+"/"+QString::number(u64_SendMessageErrorFrames/512)+tr("Frame")+"\n"\
                               +QString::number(u64_SendMessageCount)+tr("B")+"/"+QString::number(u64_SendMessageErrorFrames)+tr("B"));

    pReceivedMessageCount->setText(QString::number(u64_ReceivedMessageFrames)+tr("Frame")+"/"+QString::number(u64_ReceivedMessageErrorFrames)+tr("Frame")+"\n"\
                                   +QString::number(u64_ReceivedMessageCount)+tr("B")+"/"+QString::number(u64_ReceivedMessageErrorCount)+tr("B"));

}

void  KeyviaTestWidget::pbtnBoostMessageSlot()
{
    if(!this->isVisible())
    {
        bBoostMessageWhenTestUart=false;
        return;
    }

    if(!pBtnBoostMessage->property("start").isValid())
    {
        bBoostMessageWhenTestUart=false;
        return;
    }


    if(pBtnBoostMessage->property("start").toBool())
    {
        u64_SendMessageCount=0;
        u64_SendMessageErrorCount=0;
        u64_ReceivedMessageCount=0;
        u64_ReceivedMessageErrorCount=0;

        u64_SendMessageFrames=0;
        u64_SendMessageErrorFrames=0;
        u64_ReceivedMessageFrames=0;
        u64_ReceivedMessageErrorFrames=0;

        bBoostMessageWhenTestUart=true;
        pBtnBoostMessage->setText(tr("Stop"));
        pBtnBoostMessage->setProperty("start",false);
    }
    else
    {

        bBoostMessageWhenTestUart=false;
        pBtnBoostMessage->setText(tr("Start"));
        pBtnBoostMessage->setProperty("start",true);
    }

}

void  KeyviaTestWidget::setupUartDataWidget()
{
#ifdef Q_OS_LINUX
    connect(pBtnUartStart,SIGNAL(clicked(bool)) ,((MainWindow*)(pKeyviaMainWindow))->leds ,SLOT(enableUartTest()));
    connect(pBtnUartStop,SIGNAL(clicked(bool)) ,((MainWindow*)(pKeyviaMainWindow))->leds ,SLOT(disableUartTest()));
#endif
    connect(pBtnUartStart,SIGNAL(clicked(bool)),this,SLOT(on_pBtnUartStart_clicked()));
    connect(pBtnUartStop,SIGNAL(clicked(bool)),this,SLOT(on_pBtnUartStop_clicked()));
    if(bUartTest)
    {
        pBtnUartStart->setEnabled(false);
        pBtnUartStop->setEnabled(true);
    }
    else
    {
        pBtnUartStart->setEnabled(true);
        pBtnUartStop->setEnabled(false);
    }
}

void  KeyviaTestWidget::setupTouchPadWidget()
{
    QVBoxLayout *TouchPadVLayout = new QVBoxLayout();
    TouchPadWidget->setLayout(TouchPadVLayout);

    QHBoxLayout *TouchPadHLay = new QHBoxLayout();
    TouchPadLabel = new QLabel();

    pBtnTouchPad = new QPushButton(this);

    pBtnTouchPad->setText(tr("Start"));
    pBtnTouchPad->setFixedWidth(100);

    TouchPadLabel->setText(tr("Press \"START\" key to  start touch pad test."));
    TouchPadLabel->setWordWrap(true);

    TouchPadHLay->addSpacing(50);
    TouchPadHLay->addWidget(pBtnTouchPad);
    TouchPadHLay->addSpacing(30);
    TouchPadHLay->addWidget(TouchPadLabel);
    TouchPadHLay->addSpacing(50);


    pBtnTouchPad->hide();
    TouchPadLabel->hide();

    QHBoxLayout *TouchPadHLay2 = new QHBoxLayout();
    TouchPadLabel2 = new QLabel();

    pBtnTouchPad2 = new QPushButton(this);

    pBtnTouchPad2->setText(tr("Start"));
    pBtnTouchPad2->setFixedWidth(100);

    TouchPadLabel2->setText(tr("Press \"START\" key to  start touch pad test."));
    TouchPadLabel2->setWordWrap(true);

    TouchPadHLay2->addSpacing(50);
    TouchPadHLay2->addWidget(pBtnTouchPad2);
    TouchPadHLay2->addSpacing(30);
    TouchPadHLay2->addWidget(TouchPadLabel2);
    TouchPadHLay2->addSpacing(50);
#ifdef Q_OS_LINUX
    pBtnTouchPad ->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnTouchPad2->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnTouchPad ->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                 "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnTouchPad2->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                 "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
#endif

    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        TouchPadLabel->setPalette(paWhite);
        TouchPadLabel2->setPalette(paWhite);
    }



    QString gt9xxPath="/proc/gt9xx";
    QFileInfo fileInfo(gt9xxPath);

    if(!fileInfo.exists())
    {
        pBtnTouchPad2->hide();
        TouchPadLabel2->hide();
    }
    else
    {
//        pBtnTouchPad->hide();
//        TouchPadLabel->hide();
    }

    TouchPadVLayout->addStretch();
    TouchPadVLayout->addLayout(TouchPadHLay);
    TouchPadVLayout->addLayout(TouchPadHLay2);
    TouchPadVLayout->addStretch();
    TouchPadVLayout->addStretch();

}
void  KeyviaTestWidget::setupTouchPadDataWidget()
{
    connect(pBtnTouchPad ,SIGNAL(clicked()),this,SLOT(on_pBtnTouchPad_clicked()));
    connect(pBtnTouchPad2 ,SIGNAL(clicked()),this,SLOT(on_pBtnTouchPad2_clicked()));
}

void  KeyviaTestWidget::setupKeysWidget()
{

}
void  KeyviaTestWidget::setupKeysDataWidget()
{


    connect(((MainWindow*)(pKeyviaMainWindow))->keys, SIGNAL(sentKeyTestEvent(input_event)),
            pKeyTest,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
    connect(pKeyTest,SIGNAL(startTest()),this,SLOT(on_keytest_start_clicked()),Qt::DirectConnection);
    connect(pKeyTest,SIGNAL(stopTest()),this,SLOT(on_keytest_stop_clicked()),Qt::DirectConnection);

}

void  KeyviaTestWidget::setupReportTriggerWidget()
{
    QVBoxLayout *ReportTriggerVLayout = new QVBoxLayout();
    ReportTriggerWidget->setLayout(ReportTriggerVLayout);
    ReportTriggerTable =  new KeyviaTableView(this);

    connect(ReportTriggerTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));


    m_Model_ReportTrigger = new KeyviaCenterModel(this);
    ReportTriggerTable->setModel(m_Model_ReportTrigger);
    ReportTriggerVLayout->addWidget(ReportTriggerTable);

    status_combobox_action_alarm = new KeyviaItemComboboxAction_Alarm(this);

    wReportTriggerRowCount = moduleobject->m_T130_RelayDispTable.wRECount;
    wReportTriggerColCount = 4;

    m_Model_ReportTrigger->setColumnCount(wReportTriggerColCount);
    m_Model_ReportTrigger->setRowCount(wReportTriggerRowCount);

    ReportTriggerTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.") << tr("Name")<<tr("Type")<< tr("Test");
    m_Model_ReportTrigger->setHorizontalHeaderLabels(headers);
    ReportTriggerTable->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    ReportTriggerTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    ReportTriggerTable->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);
    ReportTriggerTable->horizontalHeader()->setStretchLastSection(true);
    ReportTriggerTable->verticalScrollBar()->setStyleSheet(
                                                "QScrollBar:vertical {"
                                                "margin: 0px 0px 0px 0px;"
                                                "width: 30px;"
                                                "}"
                                                ".QScrollBar::add-line:vertical"
                                                "{"
                                                "height:0px;"
                                                "}"
                                              ".QScrollBar::sub-line:vertical"
                                              "{"
                                              "height:0px;"
                                              "}"
                                              );

    ReportTriggerTable->setItemDelegateForColumn(2,status_combobox_action_alarm);
    //设置列宽
    ReportTriggerTable->setColumnWidth(0,35);
    ReportTriggerTable->setColumnWidth(1,220);
    ReportTriggerTable->setColumnWidth(2,80);
    ReportTriggerTable->setColumnWidth(3,80);
    m_Model_ReportTrigger->addAlignLeftColumn(1);

}
void  KeyviaTestWidget::setupReportTriggerDataWidget()
{
    //初始化数据
    T130_RE_Disp reDisp;
    QList<T130_RE_Disp> *list = &(moduleobject->KF130_REList);
    QListIterator<T130_RE_Disp> i(*list);

    int n = 0;
    QModelIndex s;
    QString str;
    while(i.hasNext())
    {
        reDisp = i.next();

        s = m_Model_ReportTrigger->index(n,0,QModelIndex());
        m_Model_ReportTrigger->setData(s,n+1);

        str = "";
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str = QString::fromUtf8(g_dbTranslator.GetReTrByOrder(n));
        }
        else
        {
            str = GetCorrectUnicode(QByteArray(reDisp.strCHName));
        }

        s = m_Model_ReportTrigger->index(n,1,QModelIndex());
        m_Model_ReportTrigger->setData(s,str);

        s = m_Model_ReportTrigger->index(n,2,QModelIndex());
        m_Model_ReportTrigger->setData(s,tr("Action"));

        s = m_Model_ReportTrigger->index(n,3,QModelIndex());
        m_Model_ReportTrigger->setData(s,tr("Start"));


        m_Model_ReportTrigger->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_ReportTrigger->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_ReportTrigger->item(n,3)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

        ReportTriggerTable->setRowHeight(n,40);


        n++;
    }

    connect(ReportTriggerTable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellReportTriggerwidgetCurrentChanged(QModelIndex,QModelIndex)));
    connect(ReportTriggerTable,SIGNAL(clicked(QModelIndex)),this,SLOT(cellReportTriggerwidgetClicked(QModelIndex)));
    ReportTriggerTable->installEventFilter(this);


}

void  KeyviaTestWidget::setupDisturbanceWidget()
{
    QVBoxLayout *DisturbanceVLayout = new QVBoxLayout();
    DisturbanceWidget->setLayout(DisturbanceVLayout);


    QHBoxLayout *DisturbanceHLay = new QHBoxLayout();
    DisturbanceLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        DisturbanceLabel->setPalette(paWhite);
    }
    pBtnDisturbance = new QPushButton(this);

    pBtnDisturbance->setText(tr("Start"));
    pBtnDisturbance->setFixedWidth(100);
#ifdef Q_OS_LINUX
    pBtnDisturbance->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnDisturbance->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                   "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
#endif
    DisturbanceLabel->setText(tr("Press \"START\" key to trigger a disturbance data."));
    DisturbanceLabel->setWordWrap(true);

    DisturbanceHLay->addSpacing(50);
    DisturbanceHLay->addWidget(pBtnDisturbance);
    DisturbanceHLay->addSpacing(30);
    DisturbanceHLay->addWidget(DisturbanceLabel);
    DisturbanceHLay->addSpacing(50);


    QHBoxLayout *InfoDisturbanceHLay = new QHBoxLayout();
    QLabel *InfoDisturbanceLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        InfoDisturbanceLabel->setPalette(paWhite);
    }
    infoDisturbance = new QLabel(this);
    infoDisturbance->setText(QString(" "));

    InfoDisturbanceLabel->setText("");
    InfoDisturbanceLabel->setWordWrap(true);

    InfoDisturbanceHLay->addSpacing(50);
    InfoDisturbanceHLay->addWidget(InfoDisturbanceLabel);
    InfoDisturbanceHLay->addSpacing(30);
    InfoDisturbanceHLay->addWidget(infoDisturbance);
    InfoDisturbanceHLay->addSpacing(50);

    DisturbanceVLayout->addStretch();
    DisturbanceVLayout->addLayout(DisturbanceHLay);
    DisturbanceVLayout->addStretch();
    DisturbanceVLayout->addLayout(InfoDisturbanceHLay);
    DisturbanceVLayout->addStretch();
    DisturbanceVLayout->addStretch();
    connect(pBtnDisturbance ,SIGNAL(clicked()),this,SLOT(on_pBtnDisturbance_clicked()));

}
void  KeyviaTestWidget::setupDisturbanceDataWidget()
{

}

void  KeyviaTestWidget::setupAISourceWidget()
{



    QVBoxLayout *ChannelSourceVLayout = new QVBoxLayout();
    AISourceWidget->setLayout(ChannelSourceVLayout);

    AISourceTable =  new KeyviaTableView(this);

    connect(AISourceTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));

    m_Model_AISource = new KeyviaCenterModel(this);
    AISourceTable->setModel(m_Model_AISource);
    ChannelSourceVLayout->addWidget(AISourceTable);
    edit_text_AIsourceValue = new KeyviaItemText2(this);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnChannelSourceRefresh  = new QPushButton(this);

    pBtnChannelSourceRefresh->setText(tr("Refresh"));
    pBtnChannelSourceStop  = new QPushButton(this);

    pBtnChannelSourceStop->setText(tr("Stop"));
#ifdef Q_OS_LINUX
    pBtnChannelSourceRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnChannelSourceStop->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnChannelSourceRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnChannelSourceStop->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnChannelSourceRefresh);
    pPbtnHBox->addWidget(pBtnChannelSourceStop);
    pPbtnHBox->addStretch();
    ChannelSourceVLayout->addLayout(pPbtnHBox);

    wAISourceStartId = 0;
    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int count = 0;
    int allCount = 0;
    bool bFind = false;

    while(i.hasNext())
    {
        rmDisp = i.next();

        if ((bFind == false) && (0x06 == ((rmDisp.dwCtrlWord) & 0x06)))
        {
            wAISourceStartId = allCount;
            bFind = true;
        }
        if (0x06 == ((rmDisp.dwCtrlWord) & 0x06))
        {
            count++;
        }
        allCount++;
    }

    wAISourceRowCount = count;
    wAISourceCurrentRow = 5;

    //KeyviaDebug() << "wAISourceRowCount" << QString::number(wAISourceRowCount);
    m_Model_AISource->setColumnCount(wAISourceCurrentRow);
    m_Model_AISource->setRowCount(wAISourceRowCount);

    AISourceTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.")<<tr("Name")<<tr("Index")<<tr("Value")<<tr("Unit");
    m_Model_AISource->setHorizontalHeaderLabels(headers);

    AISourceTable->setEditTriggers(QAbstractItemView::AllEditTriggers);
    AISourceTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    AISourceTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位

    AISourceTable->horizontalHeader()->setStretchLastSection(true);
    AISourceTable->verticalScrollBar()->setStyleSheet(
                                                "QScrollBar:vertical {"
                                                "margin: 0px 0px 0px 0px;"
                                                "width: 30px;"
                                                "}"
                                                ".QScrollBar::add-line:vertical"
                                                "{"
                                                "height:0px;"
                                                "}"
                                              ".QScrollBar::sub-line:vertical"
                                              "{"
                                              "height:0px;"
                                              "}"
                                              );
    //设置列宽
    AISourceTable->setColumnWidth(0,35);
    AISourceTable->setColumnWidth(1,100);
    AISourceTable->setColumnWidth(1,100);
    AISourceTable->setColumnWidth(2,120);
    AISourceTable->setColumnWidth(3,100);
    m_Model_AISource->addAlignLeftColumn(1);

}
void  KeyviaTestWidget::setupAISourceDataWidget()
{
    //初始化时钟
    pAISourceTimer = new QTimer(this);
    connect(pAISourceTimer, SIGNAL(timeout()), this, SLOT(timeOutChannelSource()));
    stopTimer(pAISourceTimer);
    pBtnChannelSourceRefresh->setEnabled(true);
    pBtnChannelSourceStop->setEnabled(false);
    //初始化数据
    strlist_Test_AISource_Unit << "mA" << "mA" << "V" << "V" << "V" << "mA";
    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    QModelIndex s;
    QString str;
    int n = 0;
    //QTableWidgetItem *item;
    for(int i = wAISourceStartId; i < wAISourceRowCount + wAISourceStartId; i++)
    {
        rmDisp = list->at(i);

        s = m_Model_AISource->index(n,0,QModelIndex());
        m_Model_AISource->setData(s,n+1);

        str = "";
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str = QString::fromUtf8(g_dbTranslator.GetRMTr(n+wAISourceStartId));
        }
        else
        {
            str = GetCorrectUnicode(QByteArray(rmDisp.strCHName));
        }
        s = m_Model_AISource->index(n,1,QModelIndex());
        m_Model_AISource->setData(s,str);

        str = QString(rmDisp.strSymbol);
        s = m_Model_AISource->index(n,2,QModelIndex());
        m_Model_AISource->setData(s,str);

        str = "";
        s = m_Model_AISource->index(n,4,QModelIndex());
        m_Model_AISource->setData(s,str);


        s = m_Model_AISource->index(n,3,QModelIndex());
        m_Model_AISource->setData(s,"");

        //获取小数点个数
        wAISourceDec[n] = rmDisp.wDec;
        m_Model_AISource->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_AISource->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_AISource->item(n,2)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_AISource->item(n,3)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_AISource->item(n,4)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        AISourceTable->setRowHeight(n,40);
        n++;
    }
    connect(pBtnChannelSourceRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnAISourceRefresh_clicked()));
    connect(pBtnChannelSourceStop ,SIGNAL(clicked()),this,SLOT(on_pBtnAISourceStop_clicked()));
    connect(AISourceTable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellAISourcewidgetCurrentChanged(QModelIndex,QModelIndex)));

    pBtnChannelSourceRefresh->setHidden(true);
    pBtnChannelSourceStop->setHidden(true);
    on_pBtnAISourceRefresh_clicked();
    AISourceTable->installEventFilter(this);



}
void  KeyviaTestWidget::setupLiveScreenWidget()
{
    bConnectToHMI=false;

    QVBoxLayout *LiveScreen = new QVBoxLayout();
    LiveScreenWidget->setLayout(LiveScreen);

    LiveScreenBackImage=new QPushButton(this);
    LiveScreenSwitch=new QPushButton(this);

    LiveScreenBackImage->setFlat(true);
    LiveScreenBackImage->setFixedSize(480,560);

    LiveScreenSwitch->setFixedSize(60,35);
    connect(LiveScreenSwitch,SIGNAL(clicked(bool)),this,SLOT(pButtonSwitchToLinkPush()));

    if(bInScreenShow)
        LiveScreenSwitch->setText("Break");
    else
        LiveScreenSwitch->setText("Link To HMI");

    LiveScreen->addWidget(LiveScreenBackImage);
    LiveScreen->addWidget(LiveScreenSwitch);


    connect(this, SIGNAL(sendHMIconfigMessage(TRXMessage)),((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_getconfigFromHMIinWindowsMessage(TRXMessage)),this, SLOT(reciveLiveDateFromHMI(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_setconfigToHMIinWindowsMessage(TRXMessage)),
           this,SLOT(reciveLiveDateFromHMI(TRXMessage)));

    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_transptTransimiteMessage(TRXMessage)), this, SLOT(ReceveTransptTransimiteMessage(TRXMessage)));

    memset(ScreenShotDataSliceUpdataList,0,sizeof(ScreenShotDataSliceUpdataList));

    refreshDataFromHMI=new QTimer(this);
    connect(refreshDataFromHMI,SIGNAL(timeout()),this,SLOT(getLiveDateFromHMI()));
    refreshDataFromHMI->start(2000);

}
void  KeyviaTestWidget::pButtonSwitchToLinkPush()
{
    if(!bInScreenShow)
    {
        bInScreenShow=true;
        LiveScreenSwitch->setText("Break");
    }
    else
    {
        bInScreenShow=false;
        LiveScreenSwitch->setText("Link To HMI");
    }
}

void  KeyviaTestWidget::getLiveDateFromHMI()
{

//    TRXMessage message;
//    message.type = 0;
//    message.id = ID_UPDATAFILE;
//    message.data.resize(45);

//    message.data[0] = FUN_WRITEFILE;
//    message.data[1] = OBJ_FILEDISP;
//    message.data[2] = 0x09;
//    message.data[3] = 3;
//    message.data[4] = 0;

//    message.data[37] = (BYTE)(1600);
//    message.data[38] = (BYTE)(1600 >> 8);
//    message.data[39] = (BYTE)(1600 >> 16);
//    message.data[40] = (BYTE)(1600 >> 24);
//    message.data[41] = LOBYTE(PRE_FILEFRAME_MAXLENGTH);
//    message.data[42] = HIBYTE(PRE_FILEFRAME_MAXLENGTH);


//    emit sendHMIconfigMessage(message);


}
void  KeyviaTestWidget::getLiveImageDateFromHMI(BYTE i,BYTE j)
{
  (void) i;
  (void) j;

}

void  KeyviaTestWidget::getLiveImageDateFromHMIByList()
{
//    BYTE refreshi;
//    BYTE refreshj;

//    refreshi=0;
//    refreshj=0;

    bool refresh=false;

    for(int i=0;i<6;i++)
    {
        for(int j=0;j<6;j++)
        {
            if(ScreenShotDataSliceUpdataList[i][j])
            {
//                refreshi=i;
//                refreshj=j;
                refresh=true;
                break;
            }
        }
    }

    if(refresh)
    {
        getLiveImageDateFromHMI(1,1);
    }

}
void  KeyviaTestWidget::ReceveTransptTransimiteMessage(TRXMessage message)
{
 (void)message;
}
void  KeyviaTestWidget::reciveLiveDateFromHMI(TRXMessage message)
{
    (void)message;
}

void  KeyviaTestWidget::setupRestartWidget()
{
    QVBoxLayout *RestartVLayout = new QVBoxLayout();
    RestartWidget->setLayout(RestartVLayout);

    QHBoxLayout *HotRestartHLay = new QHBoxLayout();
    QLabel *HotRestartLabel = new QLabel();
    pBtnRestartHot = new QPushButton(this);

    pBtnRestartHot->setText(tr("Hot Restart"));
    pBtnRestartHot->setFixedWidth(140);

    HotRestartLabel->setText(tr("Restart,without reset the data stored in NVRAM of Main Board"));
    HotRestartLabel->setWordWrap(true);

    HotRestartHLay->addSpacing(50);
    HotRestartHLay->addWidget(pBtnRestartHot);
    HotRestartHLay->addSpacing(30);
    HotRestartHLay->addWidget(HotRestartLabel);
    HotRestartHLay->addSpacing(50);

    QHBoxLayout *ColdRestartHLay = new QHBoxLayout();
    QLabel *ColdRestartLabel = new QLabel();
    pBtnRestartCold = new QPushButton(this);

    pBtnRestartCold->setText(tr("Cold Restart"));
    pBtnRestartCold->setFixedWidth(140);

    ColdRestartLabel->setText(tr("Restart,reset the data stored in NVRAM of Main Board"));
    ColdRestartLabel->setWordWrap(true);

    ColdRestartHLay->addSpacing(50);
    ColdRestartHLay->addWidget(pBtnRestartCold);
    ColdRestartHLay->addSpacing(30);
    ColdRestartHLay->addWidget(ColdRestartLabel);
    ColdRestartHLay->addSpacing(50);


    QHBoxLayout *HMIRestartHLay = new QHBoxLayout();
    QLabel *HMIRestartLabel = new QLabel();
    pBtnRestartHMI = new QPushButton(this);

    pBtnRestartHMI->setText(tr("Recovery"));
    pBtnRestartHMI->setFixedWidth(140);

    HMIRestartLabel->setText(tr("Switch To HMI Recovery"));
    HMIRestartLabel->setWordWrap(true);

    HMIRestartHLay->addSpacing(50);
    HMIRestartHLay->addWidget(pBtnRestartHMI);
    HMIRestartHLay->addSpacing(30);
    HMIRestartHLay->addWidget(HMIRestartLabel);
    HMIRestartHLay->addSpacing(50);


    QHBoxLayout *HMIProgramRestartHLay = new QHBoxLayout();
    QLabel *HMIProgramRestartLabel = new QLabel();
    pBtnProgramRestartHMI = new QPushButton(this);

    pBtnProgramRestartHMI->setText(tr("Program Restart"));
    pBtnProgramRestartHMI->setFixedWidth(140);

    HMIProgramRestartLabel->setText(tr("Restart of HMI Program Only"));
    HMIProgramRestartLabel->setWordWrap(true);

    HMIProgramRestartHLay->addSpacing(50);
    HMIProgramRestartHLay->addWidget(pBtnProgramRestartHMI);
    HMIProgramRestartHLay->addSpacing(30);
    HMIProgramRestartHLay->addWidget(HMIProgramRestartLabel);
    HMIProgramRestartHLay->addSpacing(50);



    QHBoxLayout *RecoveryFactoryHLay = new QHBoxLayout();
    QLabel *RecoveryFactoryLabel = new QLabel();
    pBtnRecoveryFactory = new QPushButton(this);

    pBtnRecoveryFactory->setText(tr("Restore"));
    pBtnRecoveryFactory->setFixedWidth(140);

    RecoveryFactoryLabel->setText(tr("Restart and restore to factory data"));
    RecoveryFactoryLabel->setWordWrap(true);

    RecoveryFactoryHLay->addSpacing(50);
    RecoveryFactoryHLay->addWidget(pBtnRecoveryFactory);
    RecoveryFactoryHLay->addSpacing(30);
    RecoveryFactoryHLay->addWidget(RecoveryFactoryLabel);
    RecoveryFactoryHLay->addSpacing(50);
#ifdef Q_OS_LINUX
    pBtnRestartHot->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRestartCold->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRestartHMI->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnProgramRestartHMI->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRecoveryFactory->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnRestartHot->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                  "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnRestartCold->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                   "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnRestartHMI->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                  "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnProgramRestartHMI->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                         "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnRecoveryFactory->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                       "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
#endif
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        HotRestartLabel->setPalette(paWhite);
        ColdRestartLabel->setPalette(paWhite);
        HMIRestartLabel->setPalette(paWhite);
        HMIProgramRestartLabel->setPalette(paWhite);
        RecoveryFactoryLabel->setPalette(paWhite);
    }
    RestartVLayout->addStretch();
    RestartVLayout->addLayout(HotRestartHLay);
    RestartVLayout->addStretch();
    RestartVLayout->addLayout(ColdRestartHLay);
    RestartVLayout->addStretch();
    RestartVLayout->addLayout(HMIRestartHLay);
    RestartVLayout->addStretch();
    RestartVLayout->addLayout(HMIProgramRestartHLay);
    RestartVLayout->addStretch();
    RestartVLayout->addLayout(RecoveryFactoryHLay);
    RestartVLayout->addStretch();
}
void  KeyviaTestWidget::setupRestartDataWidget()
{
    connect(pBtnRestartHot,SIGNAL(clicked()),this,SLOT(on_pBtnRestartHot_clicked()));
    connect(pBtnRestartCold,SIGNAL(clicked()),this,SLOT(on_pBtnRestartCold_clicked()));
    connect(pBtnRecoveryFactory,SIGNAL(clicked()),this,SLOT(on_pBtnRecoveryFactory_clicked()));
    connect(pBtnRestartHMI,SIGNAL(clicked()),this,SLOT(on_pBtnRestartHMI_clicked()));
    connect(pBtnProgramRestartHMI,SIGNAL(clicked()),this,SLOT(on_pBtnProgramRestartHMI_clicked()));


}
void  KeyviaTestWidget::pBtnBOsTestClicked()
{
}

void  KeyviaTestWidget::cellBOwidgetClicked(QModelIndex item)
{
    int column = item.column();

    int row = item.row();

    //KeyviaDebug() << "row" << QString::number(row);
    //KeyviaDebug() << "column" << QString::number(column);
    if(row < 0)
        return;

    if(3 == column)
    {
        BOTable->setCurrentIndex(m_Model_BO->index(row,1));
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
        message.id = ID_TESTTC;

        message.data[0] = 1;
        message.data[1] = LOBYTE((WORD)row);
        message.data[2] = HIBYTE((WORD)row);

        WORD wTime = (WORD)( (m_Model_BO->item(row, 2))->text().toUShort() );
        message.data[3] = LOBYTE(wTime);
        message.data[4] = HIBYTE(wTime);
        emit sendMenusTestMessage(message);

        QByteArray title;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+75,0,":",0));

        QByteArray log;
        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETTC,row,0,QString(m_Model_BO->item(row, 2)->text()+"ms").toUtf8(),0));


        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    }
}
void  KeyviaTestWidget::cellBOwidgetCurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int row = item.row();
    if(row < 0)
        return;

    info->setText(m_Model_BO->item(row,1)->text());
    info->setHidden(false);
}
void  KeyviaTestWidget::cellAISourcewidgetCurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;

    int row = item.row();
    if(row < 0)
        return;

    info->setText(m_Model_AISource->item(row,1)->text());
    info->setHidden(false);
}

void  KeyviaTestWidget::cellReportTriggerwidgetClicked(QModelIndex item)
{
    int column = item.column();

    int row = item.row();

    if(row < 0)
        return;

    if(3 == column)
    {
        ReportTriggerTable->setCurrentIndex(m_Model_ReportTrigger->index(row,1));
        ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
        KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdvancedUser);
        if(dlg->exec() != QDialog::Accepted)
        {
            ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

            return;
        }
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();


        TRXMessage message;
        message.type = 0;
        message.id = ID_TESTREPORT;

        message.data[0] = 1;

        QString str = m_Model_ReportTrigger->item(row,2)->text();



        QByteArray log;

        if (tr("Action") == str)
        {
            message.data[1] = 0;//Trip Report

            log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETRETRBYORDER,row,LOG_INDEX_BASE+77,"",0));
        }
        else if (tr("Alarm") == str)
        {
            message.data[1] = 1;//Alarm Report
            log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETRETRBYORDER,row,LOG_INDEX_BASE+78,"",0));
        }
        else
            return;

        message.data[2] = LOBYTE((WORD)row);
        message.data[3] = HIBYTE((WORD)row);


        QByteArray title;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+76,0,":",0));


        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        emit sendMenusTestMessage(message);

    }

}
void  KeyviaTestWidget::cellReportTriggerwidgetCurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;

    int row = item.row();


    if(row < 0)
        return;


    info->setText(m_Model_ReportTrigger->item(row,1)->text());
    info->setHidden(false);
}

void  KeyviaTestWidget::startTimer(QTimer *timer,int state)
{
    if (state==1)
    {
        if(!timer->isActive())
        {
            timer->start(1000);
        }
    } else if (state==0)
    {
        if(!timer->isActive())
        {
            timer->start(100);
        }
    }
}
void  KeyviaTestWidget::stopTimer(QTimer *timer)
{
    if(timer->isActive())
    {
        timer->stop();
    }
}

void  KeyviaTestWidget::on_pBtnAISourceRefresh_clicked()
{
    QModelIndex s;
    for(int i = 0; i < wAISourceRowCount; i++)
    {
        //AISourceTable->item(i,3)->setText("");
        s = m_Model_AISource->index(i,3,QModelIndex());
        m_Model_AISource->setData(s,"");
    }
    pBtnChannelSourceRefresh->setEnabled(false);
    pBtnChannelSourceStop->setEnabled(true);
    startTimer(pAISourceTimer,1);
}
void  KeyviaTestWidget::on_pBtnAISourceStop_clicked()
{
    pBtnChannelSourceRefresh->setEnabled(true);
    pBtnChannelSourceStop->setEnabled(false);
    stopTimer(pAISourceTimer);
}
void  KeyviaTestWidget::pBtnReportTriggerClicked()
{


}
void  KeyviaTestWidget::timeOutChannelSource()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETAI;

    message.data[0] = LOBYTE(wAISourceStartId);
    message.data[1] = HIBYTE(wAISourceStartId);
    message.data[2] = LOBYTE(wAISourceRowCount);
    message.data[3] = HIBYTE(wAISourceRowCount);
    emit sendMenusTestMessage(message);


    TRXMessage message2;
    message2.type = 0;
    message2.id = ID_GETINCHNNELRANGE;

    emit sendMenusTestMessage(message2);

}
void  KeyviaTestWidget::timeOutDisturbance()
{
    pBtnDisturbance->setEnabled(true);
    DisturbanceLabel->setText(tr("Press \"START\" key to trigger a disturbance data."));
}
void  KeyviaTestWidget::on_pBtnDisturbance_clicked()
{

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdvancedUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    TRXMessage message;
    message.type = 0;
    message.id = ID_TESTRECORD;

    message.data[0] = 2;
    emit sendMenusTestMessage(message);

    pBtnDisturbance->setDisabled(true);
    //初始化一次时钟
    QTimer::singleShot(30000, this, SLOT(timeOutDisturbance()));
    DisturbanceLabel->setText(tr("It takes about 30S to save the recorder,please wait."));

    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+79,0,"",0));

    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+79,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

}
void  KeyviaTestWidget::timeOutLeds()
{
    pBtnLeds->setEnabled(true);
    pBtnLeds2->setEnabled(true);
    LedsLabel->setText(tr("First \"Start\":Leds Test One Time\nSecond \"Start\":Leds Test Will Not Stop Until \"Stop\" Pressed"));

        TRXMessage message;
        message.type = 0;
        message.id = ID_NETCONFIG;
        emit sendMenusTestMessage(message);

}
void  KeyviaTestWidget::on_pBtnUartStart_clicked()
{
    pBtnUartStart->setEnabled(false);
    pBtnUartStop->setEnabled(true);
}
void  KeyviaTestWidget::on_pBtnUartStop_clicked()
{
    pBtnUartStart->setEnabled(true);
    pBtnUartStop->setEnabled(false);
}
void  KeyviaTestWidget::on_pBtnLeds_clicked()
{

    pBtnLeds->setDisabled(true);
    pBtnLeds2->setDisabled(true);
    //初始化一次时钟
    QTimer::singleShot(9000, this, SLOT(timeOutLeds()));
    LedsLabel->setText(tr("It takes about 9S to finish leds test ,please wait."));
    emit startLedsTest();
}


void  KeyviaTestWidget::on_pBtnreports_clicked()
{

    if(!bStartTestReport)
    {
        pBtnReport->setText("Break");
        bStartTestReport=true;
    }
    else
    {
        pBtnReport->setText("Report");
        bStartTestReport=false;
    }


}
void  KeyviaTestWidget::on_pBtnLeds_clicked2()
{
    if(pBtnLeds2->text()==tr("Start"))
    {
       pBtnLeds->setDisabled(true);
       pBtnLeds2->setText(tr("Stop"));
       emit startLedsTest2();
    }
    else
    {
        pBtnLeds2->setText(tr("Start"));
        pBtnLeds->setEnabled(true);
        emit StopLedsTest();

        TRXMessage message;
        message.type = 0;
        message.id = ID_NETCONFIG;
        emit sendMenusTestMessage(message);
    }
}
void  KeyviaTestWidget::on_keytest_start_clicked()
{
    int length = testTabWidget->count();
    for(int i = 0 ; i< length ; i++)
    {
        if(testTabWidget->tabText(i) == tr("Front Panel"))
        {
            testTabWidget->setTabEnabled(i,true);
            LedsWidget->setEnabled(false);
            TouchPadWidget->setEnabled(false);
        }
        else
        {
            testTabWidget->setTabEnabled(i,false);
        }

    }
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();



    //2020 0228 add by du "tab key"
#ifdef Q_OS_LINUX
    testTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                 QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                 QTabBar::tab{height:45}\
                                 QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                 QTabBar::scroller:disabled {width:0;border:0;padding: 0px;}\
                                 "\
                                 );
#else
    testTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                 QTabBar::tab{height:45}\
                                 QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                 QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                                 QTabBar::scroller:disabled {width:0;border:0;padding: 0px;}\
                                 "\
                                 );
#endif

    testTabWidget->setFocusPolicy(Qt::NoFocus);
    //2020 0228 add by du

}
void  KeyviaTestWidget::on_keytest_stop_clicked()
{
    int length = testTabWidget->count();
    for(int i = 0 ; i< length ; i++)
    {
        testTabWidget->setTabEnabled(i,true);
        LedsWidget->setEnabled(true);
        TouchPadWidget->setEnabled(true);

    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    //2020 0228 add by du "tab key"
    testTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                  QTabBar::tab{height:45}\
                                  QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                  QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                  QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                  ");
    testTabWidget->setFocusPolicy(Qt::StrongFocus);
    //2020 0228 add by du
}
void  KeyviaTestWidget::showPlotDotPage()
{
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    ((KeyviaFrameBase*)this->parentWidget())->hideKeyviaFrameBase();
    ((MainWindow*)(pKeyviaMainWindow))->hidenMain();
}

void  KeyviaTestWidget::hidePlotDotPage()
{
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    ((KeyviaFrameBase*)this->parentWidget())->showKeyviaFrameBase();

}

void  KeyviaTestWidget::PlotDotSlot()
{
    QPoint pos = QCursor::pos();
    emit drawplotsignal(pos.x(),pos.y(),4);
}


void  KeyviaTestWidget::on_pBtnTouchPad_clicked()
{
    pBtnTouchPad->setDisabled(true);
    TouchPadLabel->setText(tr("TouchPad is correcting,please wait."));
    ((MainWindow*)(pKeyviaMainWindow))->hide();
    ((MainWindow*)(pKeyviaMainWindow))->hidenMain();
    ((KeyviaFrameBase*)(this->parentWidget()))->bSkipKeyboardPress=true;
    this->parentWidget()->hide();

    QFile getTouchProcesssh("/usr/local/getTouchProcesssh.sh");
    getTouchProcesssh.open(QIODevice::WriteOnly);
    getTouchProcesssh.write("#!/bin/bash\n");
    getTouchProcesssh.write("testID=$(ps -ef |grep \"ts_test -s 0304\" | awk '{print $2}' )\n");
    getTouchProcesssh.write("echo $testID\n");
    getTouchProcesssh.write("exit\n");
    getTouchProcesssh.close();

    QProcess ps2;
    ps2.startDetached("sh /usr/local/tslibtest/tslib_environment.sh");

    bool running=true;

    QTime dieTime = QTime::currentTime().addMSecs(2000);
    while( QTime::currentTime() < dieTime )
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents,999);
    }

    while(running)
    {
        QProcess ps;
        ps.start("sh /usr/local/getTouchProcesssh.sh");
        if(ps.waitForFinished())
        {
            QByteArray result = ps.readAll();

            char temp[2];
            memset(temp,'\0',2);
            int space=0;
            for(int i=0;i<result.length()-2;i++)
            {
                memcpy(temp,result.data()+i,1);
                if(QString(temp)==" ")
                    space++;
            }
            if(space==0)
            {
                running=false;
                killTouchTest();
                restoryAfterTouchTest();
            }
        }

        QTime dieTime = QTime::currentTime().addMSecs(1000);
        while( QTime::currentTime() < dieTime )
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents,999);
        }
    }

}
void  KeyviaTestWidget::killTouchTest()
{

    QFile killTouchProcesssh("/usr/local/killTouchProcesssh.sh");
    killTouchProcesssh.open(QIODevice::WriteOnly);
    killTouchProcesssh.write("#!/bin/bash\n");
    killTouchProcesssh.write("testID=$(ps -ef |grep \"ts_test -s 0304\" | awk '{print $2}' )\n");
    killTouchProcesssh.write("kill -9 $testID\n");
    killTouchProcesssh.write("exit\n");
    killTouchProcesssh.close();

    QProcess ps2;
    ps2.startDetached("sh /usr/local/killTouchProcesssh.sh");

}

void KeyviaTestWidget::receiveKeyEvent(input_event ev)
{
    if(!bFinishLoadWidget)
        return;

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

        killTouchTest();
        if(this->isHidden())
        {
          restoryAfterTouchTest();
        }
        break;
    case KEY_TAB:

        break;
    default:
        return;
    }
}

void  KeyviaTestWidget::restoryAfterTouchTest()
{
//qDebug()<<"exit";
    ((MainWindow*)(pKeyviaMainWindow))->show();
    ((MainWindow*)(pKeyviaMainWindow))->showMain();
    if(this->parentWidget())
    {
      ((KeyviaFrameBase*)(this->parentWidget()))->bSkipKeyboardPress=false;
      this->parentWidget()->show();
    }
    repaint();
    TouchPadLabel->setText(tr("TouchPad test has finished."));
    pBtnTouchPad->setDisabled(false);
}

void  KeyviaTestWidget::on_pBtnTouchPad2_clicked()
{
    qDebug()<<"on_pBtnTouchPad2_clicked";
#ifdef Q_OS_WIN
    return;
#endif

    drawplot->clean_pix();
    drawplot->loading=true;

    showPlotDotPage();

    drawplot->show();
    showPlotTest=true;
    repaint();

}
void  KeyviaTestWidget::on_pBtnRestartHot_clicked()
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
    message.id = ID_MODULERESET;

    message.data[0] = 0;

    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+80,0,"",0));

    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+80,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


    QCoreApplication::processEvents(QEventLoop::AllEvents, 2000);

    emit sendMenusTestMessage(message);
}
void  KeyviaTestWidget::on_pBtnRestartCold_clicked()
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
    message.id = ID_MODULERESET;

    message.data[0] = 1;


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+81,0,"",0));

    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+81,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);



    QCoreApplication::processEvents(QEventLoop::AllEvents, 2000);


    emit sendMenusTestMessage(message);
}
void  KeyviaTestWidget::on_pBtnRecoveryFactory_clicked()
{
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaRestoreDialog *dlg = new KeyviaRestoreDialog(this);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }

    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;
    message.data[0] = 2;

    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+82,0,"",0));

    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+82,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    QCoreApplication::processEvents(QEventLoop::AllEvents, 2000);
    emit sendMenusTestMessage(message);
}
void  KeyviaTestWidget::on_pBtnRecoverySystermPara_clicked()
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
    message.id = ID_MODULERESET;
    message.data[0] = 3;
    emit sendMenusTestMessage(message);

}
void  KeyviaTestWidget::on_pBtnRecoveryDeviceCoe_clicked()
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
    message.id = ID_MODULERESET;

    message.data[0] = 4;
    emit sendMenusTestMessage(message);
}
void  KeyviaTestWidget::on_pBtnRestartHMI_clicked()
{

//    QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Switch To HMI Recovery now?"), QMessageBox::Yes | QMessageBox::No, NULL);
//    ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
//    messagea->button(QMessageBox::Yes)->setText(tr(" Yes "));
//    messagea->button(QMessageBox::No)->setText(tr(" No "));
//    if(messagea->exec() != QMessageBox::Yes)
//    {
//        return;
//    }


    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+83,0,"",0));

    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+83,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


    bSwitchToRecovery=true;

//    QCoreApplication::processEvents(QEventLoop::AllEvents, 2000);

//    QString flagfile = QString("reboot");
//    QProcess::startDetached(flagfile);

}

void  KeyviaTestWidget::on_pBtnProgramRestartHMI_clicked()
{
    QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("HMI APP whill be restart now,it takes 30 seconds at most"), QMessageBox::Yes | QMessageBox::No, NULL);
    ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
    messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
    messagea->button(QMessageBox::No)->setText(tr("No"));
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
void  KeyviaTestWidget::currentTabChanger(int tab)
{
    (void)tab;

    info->setText("");
    info->setHidden(true);
}
void  KeyviaTestWidget::receiveMenusTestMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    //KeyviaDebug() << "receiveMenusTestMessage" << QString::number(message.id);
    if(message.id == ID_TESTTC)
    {
        QByteArray data = message.data;

        BYTE ByStart =data[13];
        if (ByStart != 1)
        {
            return;
        }
        WORD wBONumber = MAKEWORD(data[14], data[15]);
        if ((0x20 == (data[10]&0x20)))
        {

            //BOTable->item(wBONumber,4)->setText("Failed");
            //((KeyviaLabel *)(BOTable->cellWidget(wBONumber,4)))->setText(tr("Failed"));
            QString str = m_Model_BO->item(wBONumber,1)->text();
            NoteBox("",str + " "+ tr("failed."),this,QMessageBox::Information);
            return;
        }
        else
        {
            QString str = m_Model_BO->item(wBONumber,1)->text();
            NoteBox("",str + " "+ tr("successfully."),this,QMessageBox::Information);
        }

    }
    else if(message.id == ID_TESTREPORT)
    {
        QByteArray data = message.data;

        BYTE ByStart =data[13];
        if (ByStart != 1)
        {
            NoteBox("","\r\n  "+ tr("failed."),this,QMessageBox::Information);
            return;
        }
        WORD wReportTriggerNumber = MAKEWORD(data[15], data[16]);
        if ((0x20 == (data[10]&0x20)))
        {
            QString str = m_Model_ReportTrigger->item(wReportTriggerNumber,1)->text();
            NoteBox("",str + "\r\n  "+ tr("failed."),this,QMessageBox::Information);
            return;
        }
        else
        {
            QString str = m_Model_ReportTrigger->item(wReportTriggerNumber,1)->text();
            NoteBox("",str + "\r\n  "+ tr("successfully."),this,QMessageBox::Information);
        }

    }
    else if(message.id == ID_GETAI)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != wAISourceStartId)|| (wCount != wAISourceRowCount) || (0x20 == (data[10]&0x20)))
        {
            //ui->label->setText(tr("Read failed."));
            return;
        }

        long lRMValue;
        double dRMValue;
        QString strRMValue;
        QModelIndex s;
        for(int i= 0; i < wCount; i++)
        {
            memcpy(&lRMValue, data.data()+ 5 *i + 17, 4);

            dRMValue = (float)lRMValue;
            for (int j = 0; j < wAISourceDec[i]; j++)
            {
                 dRMValue = dRMValue/10;
            }
            switch(wAISourceDec[0])
            {
            case 0:
               strRMValue =  QString::number(dRMValue, 'f', 0);
                    break;
            case 1:
                    strRMValue =  QString::number(dRMValue, 'f', 1);
                    break;
            case 2:
                    strRMValue =  QString::number(dRMValue, 'f', 2);
                    break;
            case 3:
                   strRMValue =  QString::number(dRMValue, 'f', 3);
                    break;
            case 4:
                   strRMValue =  QString::number(dRMValue, 'f', 4);
                    break;
            default:
                    strRMValue =  QString::number(dRMValue, 'f', 5);
                    break;
            }
            s = m_Model_AISource->index(i,3,QModelIndex());
            m_Model_AISource->setData(s,strRMValue);
        }
    }
    else if(message.id == ID_GETINCHNNELRANGE)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        //MM？
        if ((wStart != 0)|| (0x20 == (data[10]&0x20)))
        {

            return;
        }

        if(!bAnalysisDispFile)
        {
            NoteBox(tr("Warning"), tr("Disp File is Not ready"));
            return;
        }

        WORD wControl;

        for(int i = 0; i < wCount; i++)
        {
            wControl = MAKEWORD(data[19 + i*6], data[20 + i*6]);

            if (i < moduleobject->m_T130_RelayDispTable.wInChannelCount)
                m_Model_AISource->item(i+wStart,4)->setText(strlist_Test_AISource_Unit.at(wControl));
        }


    }

    else if(message.id == ID_TESTRECORD)
    {
    }
}


void  KeyviaTestWidget::on_EnterKeyPressed()
{
    if(bFinishLoadWidget)
    {

      if(BOTable->hasFocus())
       {
          if(BOTable->selectionModel()->currentIndex().column()==2)
            emit BOTable->edit(BOTable->selectionModel()->currentIndex());
          else
              emit BOTable->clicked(BOTable->selectionModel()->currentIndex());
        }
       else if(ReportTriggerTable->hasFocus())
       {
         if(ReportTriggerTable->selectionModel()->currentIndex().column()==2)
            emit ReportTriggerTable->edit(ReportTriggerTable->selectionModel()->currentIndex());
         else
             emit ReportTriggerTable->clicked(ReportTriggerTable->selectionModel()->currentIndex());
      }
    }

}

bool KeyviaTestWidget::eventFilter(QObject *obj, QEvent *event)
{

    if(!bFinishLoadWidget)
        return true;


    if(
             obj == BOTable
            ||obj == ReportTriggerTable)
    {

        if(event->type() == QEvent::FocusIn)
        {
            bFocusInTable=true;
        }

        if(event->type() == QEvent::KeyRelease)
        {
            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);
            if(key_event->key() == Qt::Key_Tab)
            {

                if(BOTable->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_Model_BO->index(0,1,QModelIndex());
                        BOTable->setCurrentIndex(s);
                        BOTable->selectRow(BOTable->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInTable=false;
                        BOTable->clearSelection();
                        testTabWidget->setFocus();
                        return true;
                    }
                    return true;
                }
                else if(ReportTriggerTable->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_Model_ReportTrigger->index(0,1,QModelIndex());
                        ReportTriggerTable->setCurrentIndex(s);
                        ReportTriggerTable->selectRow(ReportTriggerTable->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInTable=false;
                        ReportTriggerTable->clearSelection();
                        testTabWidget->setFocus();
                        return true;
                    }
                    return true;
                }
            }
        }

    }
        return QWidget::eventFilter(obj,event);

}
void  KeyviaTestWidget::keyReleaseEvent(QKeyEvent *event)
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
         //Never do here
         break;

         default:
         break;
     }
     QWidget::keyReleaseEvent(event);
}




KeyviaPlotTestWidget::KeyviaPlotTestWidget(QWidget *parent) :
    QWidget(parent)
{



    bfirstenter=true;
    bfirstsetenter=false;
    Pix = new QPixmap(480, 640);
    loading=false;
    Pix->fill(Qt::black);

    QPainter Painter(Pix);
    Painter.setPen(QPen(QColor(0,0,200),2,Qt::SolidLine));


    for(int i=0;i<480;i+=80)
    {
      Painter.drawEllipse(i+20,20,20,20);
      Painter.drawEllipse(i+20,600,20,20);
    }

    for(int j=80;j<550;j+=83)
    {
        Painter.drawEllipse(20,j+20,20,20);
        Painter.drawEllipse(420,j+20,20,20);
    }

    Painter.drawEllipse(220,320,20,20);


    QFont ft;
    ft.setPointSize(10);

    exitButton=new QPushButton(this);

#ifdef Q_OS_LINUX
    exitButton->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    exitButton->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    exitButton->setText(tr("Click \"Back\" Key to Exit"));
    exitButton->move(140,60);
    exitButton->setEnabled(false);
    exitButton->setFont(ft);
    exitButton->setStyleSheet("QPushButton:!enabled{border:2px solid rgb(128,128,128);color:rgb(128,128,128);}");

    connect(this,SIGNAL(show_point_signal(int,int)),this,SLOT(show_point_slot(int,int)));

    connect(this,SIGNAL(setfirstenterSignal()),this,SLOT(firstEnterTimer()));


    QTimer::singleShot(500,this,SLOT(setfirstenterSlot()));
}

void KeyviaPlotTestWidget::hidePlotDotPage()
{
    this->hide();
    emit hidePlotDotPageSingnal();
}

void  KeyviaPlotTestWidget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.drawPixmap(0,0,480,640,*Pix);
}
void KeyviaPlotTestWidget::draw_point(int const x, int const y, int const w)
{
    if(this->isHidden())
        return;
    QPainter Painter(Pix);

    Painter.setPen(QPen(QColor(0,200,0), w));
    Painter.drawPoint(x, y);

    Painter.setPen(QPen(QColor(0,200,0),2,Qt::SolidLine));

    for(int i=0;i<480;i+=80)
    {
        if(abs(x-i-30)+abs(y-30)<20)
        {
            Painter.drawEllipse(i+20,20,20,20);
        }
        if(abs(x-i-30)+abs(y-610)<20)
        {
            Painter.drawEllipse(i+20,600,20,20);
        }
    }

    for(int j=80;j<550;j+=83)
    {

        if(abs(x-30)+abs(y-j-30)<20)
        {
            Painter.drawEllipse(20,j+20,20,20);
        }
        if(abs(x-430)+abs(y-j-30)<20)
        {
            Painter.drawEllipse(420,j+20,20,20);
        }
    }

    if(abs(x-230)+abs(y-330)<20)
    {
        Painter.drawEllipse(220,320,20,20);

    }

     QWidget::update();
    emit show_point_signal(x,y);
}

void KeyviaPlotTestWidget::show_point_slot(int x, int y)
{
    qDebug()<<"x:"+QString::number(x)+" y:"+QString::number(y);
}

void KeyviaPlotTestWidget::setfirstenterSlot()
{
    bfirstenter=false;

}

void KeyviaPlotTestWidget::firstEnterTimer()
{
    if((bfirstenter)&&(!bfirstsetenter))
    {
       QTimer::singleShot(500,this,SLOT(setfirstenterSlot()));
       bfirstsetenter=true;
    }
}

void KeyviaPlotTestWidget::receiveKeyEvent(input_event ev)
{

    if(!this->isVisible())
        return;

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
        bfirstenter=true;
        emit setfirstenterSignal();
        break;
    case KEY_FRAMEBACK:
        if(loading)
        {
          this->hide();
          emit hidePlotDotPageSingnal();
        }
        break;
    case KEY_TAB:

        break;
    default:
        return;
    }

}

void KeyviaPlotTestWidget::clean_pix()
{
    bfirstenter=true;
    bfirstsetenter=false;
    QPainter Painter(Pix);
    Pix->fill(Qt::black);
    Painter.setPen(QPen(QColor(0,0,200),2,Qt::SolidLine));

    for(int i=0;i<480;i+=80)
    {
      Painter.drawEllipse(i+20,20,20,20);
      Painter.drawEllipse(i+20,600,20,20);
    }

    for(int j=80;j<550;j+=83)
    {
        Painter.drawEllipse(20,j+20,20,20);
        Painter.drawEllipse(420,j+20,20,20);
    }

    Painter.drawEllipse(220,320,20,20);
}
