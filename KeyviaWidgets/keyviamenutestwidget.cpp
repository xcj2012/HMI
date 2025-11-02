/*************************************************************************
*
*   KeyviaMenuTestWidget
*
*
*   软件模块：弃用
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
#include "keyviamenutestwidget.h"
KeyviaMenuTestWidget::KeyviaMenuTestWidget(QWidget *parent) :
    QWidget(parent)
{
    setupMenuTestWidget();
}
void  KeyviaMenuTestWidget::setupMenuTestWidget()
{
    QVBoxLayout *menuTestVLayout = new QVBoxLayout(this);
    setLayout(menuTestVLayout);

    setContentsMargins(0,0,0,0);
    menuTestVLayout->setContentsMargins(0,0,0,0);

    testTabWidget = new QTabWidget(this);
    menuTestVLayout->addWidget(testTabWidget);


    BOWidget = new QWidget(this);
    testTabWidget->addTab(BOWidget,tr("Digital Output"));

    ReportTriggerWidget = new QWidget(this);
    testTabWidget->addTab(ReportTriggerWidget,tr("Reports Simulate"));


    DisturbanceWidget = new QWidget(this);
    testTabWidget->addTab(DisturbanceWidget,tr("Disturbance Data"));


    ChannelSourceWidget = new QWidget(this);
    testTabWidget->addTab(ChannelSourceWidget,tr("AI Source"));

    RestartWidget = new QWidget(this);
    testTabWidget->addTab(RestartWidget,tr("Restart"));

    setupBOWidget();
    setupLedsWidget();
    setupReportTriggerWidget();
    setupDisturbanceWidget();
    setupChannelSourceWidget();
    setupRestartWidget();
}
void  KeyviaMenuTestWidget::setupMenuTestDataWidget()
{
    setupBODataWidget();
    setupLedsDataWidget();
    setupReportTriggerDataWidget();
    setupDisturbanceDataWidget();
    setupChannelSourceDataWidget();
    setupRestartDataWidget();
}

void  KeyviaMenuTestWidget::setupBOWidget()
{
    QVBoxLayout *BOVLayout = new QVBoxLayout(this);
    BOWidget->setLayout(BOVLayout);
    BOTable =  new KeyviaTableWidget(this);
    BOVLayout->addWidget(BOTable);

    wBORowCount = moduleobject->m_T130_RelayDispTable.wTCCount;
    wBOColCount = 4;

    BOTable->setColumnCount(wBOColCount);
    BOTable->setRowCount(wBORowCount);

    BOTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.") << tr("Name")<<tr("Pulse(ms)")<< tr("Test");
    BOTable->setHorizontalHeaderLabels(headers);

    BOTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    BOTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行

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
    //设置列宽
    BOTable->setColumnWidth(0,35);
    BOTable->setColumnWidth(1,160);
    BOTable->setColumnWidth(2,110);
    BOTable->setColumnWidth(3,80);

}
void  KeyviaMenuTestWidget::setupBODataWidget()
{
    //初始化数据
    T130_TC_Disp tcDisp;
    QList<T130_TC_Disp> *list = &(moduleobject->KF130_TCList);
    QListIterator<T130_TC_Disp> i(*list);

    int n = 0;
    QPushButton *pBtn;
    while(i.hasNext())
    {
        tcDisp = i.next();

        QString str;
        str = QString::number(n+1);
        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        BOTable->setCellWidget(n, 0, name);
        connect(name,SIGNAL(clicked()),BOTable,SLOT(myselectRow()));

        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str = QString::fromUtf8(g_dbTranslator.GetTCTr(n));
        }
        else
        {
            str = GetCorrectUnicode(QByteArray(tcDisp.strCHName));
        }
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        BOTable->setCellWidget(n, 1, name);
        connect(name,SIGNAL(clicked()),BOTable,SLOT(myselectRow()));


        KeyviaLineEdit *pline = new KeyviaLineEdit(this);
        pline->setText("1000");
        BOTable->setCellWidget(n , 2,pline);
        pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        pline->installEventFilter(this->parentWidget()->parentWidget());
        connect(pline,SIGNAL(clicked()),BOTable,SLOT(myselectRow()));

        pBtn = new QPushButton(this);
        pBtn->setText(tr("Start"));

#ifdef Q_OS_LINUX
        pBtn->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
        pBtn->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
        BOTable->setCellWidget(n,3,pBtn);
        connect(pBtn,SIGNAL(clicked()),this,SLOT(pBtnBOsTestClicked()));
        connect(pBtn,SIGNAL(clicked()),BOTable,SLOT(myselectRow()));


        n++;
    }

}
void  KeyviaMenuTestWidget::setupLedsWidget()
{}
void  KeyviaMenuTestWidget::setupLedsDataWidget()
{}

void  KeyviaMenuTestWidget::setupReportTriggerWidget()
{
    QVBoxLayout *ReportTriggerVLayout = new QVBoxLayout(this);
    ReportTriggerWidget->setLayout(ReportTriggerVLayout);
    ReportTriggerTable =  new KeyviaTableWidget(this);
    ReportTriggerVLayout->addWidget(ReportTriggerTable);

    wReportTriggerRowCount = moduleobject->m_T130_RelayDispTable.wRECount;
    wReportTriggerColCount = 4;

    ReportTriggerTable->setColumnCount(wReportTriggerColCount);
    ReportTriggerTable->setRowCount(wReportTriggerRowCount);

    ReportTriggerTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.") << tr("Name")<<tr("Type")<< tr("Test");
    ReportTriggerTable->setHorizontalHeaderLabels(headers);

    ReportTriggerTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    ReportTriggerTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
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
    //设置列宽
    ReportTriggerTable->setColumnWidth(0,35);
    ReportTriggerTable->setColumnWidth(1,220);
    ReportTriggerTable->setColumnWidth(2,80);
    ReportTriggerTable->setColumnWidth(3,80);

}
void  KeyviaMenuTestWidget::setupReportTriggerDataWidget()
{
    //初始化数据
    T130_RE_Disp reDisp;
    QList<T130_RE_Disp> *list = &(moduleobject->KF130_REList);
    QListIterator<T130_RE_Disp> i(*list);

    int n = 0;
    //QTableWidgetItem *item;
    QPushButton *pBtn;
    while(i.hasNext())
    {
        reDisp = i.next();

        QString str;
        str = QString::number(n+1);
        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        ReportTriggerTable->setCellWidget(n, 0, name);
        connect(name,SIGNAL(clicked()),ReportTriggerTable,SLOT(myselectRow()));

        str = "";
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str = QString::fromUtf8(g_dbTranslator.GetReTrByOrder(n));
        }
        else
        {
            str = GetCorrectUnicode(QByteArray(reDisp.strCHName));
        }

        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        ReportTriggerTable->setCellWidget(n, 1, name);
        connect(name,SIGNAL(clicked()),ReportTriggerTable,SLOT(myselectRow()));

        KeyviaComboBox2 *typeBox = new KeyviaComboBox2(this->parentWidget());
        typeBox->addItem(tr("Action"));
        typeBox->addItem(tr("Alarm"));

        ReportTriggerTable->setCellWidget(n,2,typeBox);
        connect(typeBox,SIGNAL(clicked()),ReportTriggerTable,SLOT(myselectRow()));

        pBtn = new QPushButton(this);
        pBtn->setText(tr("Start"));
#ifdef Q_OS_LINUX
        pBtn->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
        pBtn->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

        ReportTriggerTable->setCellWidget(n,3,pBtn);
        connect(pBtn,SIGNAL(clicked()),this,SLOT(pBtnReportTriggerClicked()));
        connect(pBtn,SIGNAL(clicked()),ReportTriggerTable,SLOT(myselectRow()));
        n++;
    }

}

void  KeyviaMenuTestWidget::setupDisturbanceWidget()
{
    QVBoxLayout *DisturbanceVLayout = new QVBoxLayout(this);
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

    DisturbanceLabel->setText(tr("Press \"START\" key to trigger a disturbance data."));
    DisturbanceLabel->setWordWrap(true);
#ifdef Q_OS_LINUX
     pBtnDisturbance->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
     pBtnDisturbance->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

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
    infoDisturbance->setText(QString(""));

    InfoDisturbanceLabel->setText(QString(""));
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
void  KeyviaMenuTestWidget::setupDisturbanceDataWidget()
{

}

void  KeyviaMenuTestWidget::setupChannelSourceWidget()
{
    QVBoxLayout *ChannelSourceVLayout = new QVBoxLayout();
    ChannelSourceWidget->setLayout(ChannelSourceVLayout);
    ChannelSourceTable =  new KeyviaTableWidget(this->parentWidget());
    ChannelSourceVLayout->addWidget(ChannelSourceTable);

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
    connect(pBtnChannelSourceRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnChannelSourceRefresh_clicked()));
    connect(pBtnChannelSourceStop ,SIGNAL(clicked()),this,SLOT(on_pBtnChannelSourceStop_clicked()));

    wChannelSourceStartId = 0;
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
            wChannelSourceStartId = allCount;
            bFind = true;
        }
        if (0x06 == ((rmDisp.dwCtrlWord) & 0x06))
        {
            count++;
        }
        allCount++;
    }

    wChannelSourceRowCount = count;
    wChannelSourceCurrentRow = 5;

    ChannelSourceTable->setColumnCount(wChannelSourceCurrentRow);
    ChannelSourceTable->setRowCount(wChannelSourceRowCount);

    ChannelSourceTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.")<<tr("Name")<<tr("Index")<<tr("Value")<<tr("Unit");
    ChannelSourceTable->setHorizontalHeaderLabels(headers);

    ChannelSourceTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ChannelSourceTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    ChannelSourceTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位

    ChannelSourceTable->horizontalHeader()->setStretchLastSection(true);
    ChannelSourceTable->verticalScrollBar()->setStyleSheet(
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
    ChannelSourceTable->setColumnWidth(0,35);
    ChannelSourceTable->setColumnWidth(1,100);
    ChannelSourceTable->setColumnWidth(1,100);
    ChannelSourceTable->setColumnWidth(2,120);
    ChannelSourceTable->setColumnWidth(3,100);
}
void  KeyviaMenuTestWidget::setupChannelSourceDataWidget()
{
    //初始化时钟
    pChannelSourceTimer = new QTimer(this);
    connect(pChannelSourceTimer, SIGNAL(timeout()), this, SLOT(timeOutChannelSource()));
    stopTimer(pChannelSourceTimer);
    pBtnChannelSourceRefresh->setEnabled(true);
    pBtnChannelSourceStop->setEnabled(false);
    //初始化数据
    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int n = 0;
    QTableWidgetItem *item;
    for(int i = wChannelSourceStartId; i < wChannelSourceRowCount + wChannelSourceStartId; i++)
    {
        rmDisp = list->at(i);

        QString str = QString::number(n+1);
        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);

        ChannelSourceTable->setCellWidget(n, 0, name);
        connect(name,SIGNAL(clicked()),ChannelSourceTable,SLOT(myselectRow()));

        str = "";
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str = QString::fromUtf8(g_dbTranslator.GetRMTr(n+wChannelSourceStartId));
        }
        else
        {
            str = GetCorrectUnicode(QByteArray(rmDisp.strCHName));
        }
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);

        ChannelSourceTable->setCellWidget(n, 1, name);
        connect(name,SIGNAL(clicked()),ChannelSourceTable,SLOT(myselectRow()));

        str = QString(rmDisp.strSymbol);
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);

        ChannelSourceTable->setCellWidget(n, 2, name);
        connect(name,SIGNAL(clicked()),ChannelSourceTable,SLOT(myselectRow()));

        item = new QTableWidgetItem(GetCorrectUnicode(QByteArray(rmDisp.strUnit)));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        ChannelSourceTable->setItem(n, 4, item);


        item = new QTableWidgetItem("");
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        ChannelSourceTable->setItem(n, 3, item);

        //获取小数点个数
        wChannelSourceDec[n] = rmDisp.wDec;

        n++;
    }
}

void  KeyviaMenuTestWidget::setupRestartWidget()
{
    QVBoxLayout *RestartVLayout = new QVBoxLayout(this);
    RestartWidget->setLayout(RestartVLayout);

    QHBoxLayout *HotRestartHLay = new QHBoxLayout();
    QLabel *HotRestartLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        HotRestartLabel->setPalette(paWhite);
    }
    pBtnRestartHot = new QPushButton(this);
    pBtnRestartHot->setText(tr("Hot Restart"));

    pBtnRestartHot->setFixedWidth(140);

    HotRestartLabel->setText(tr("Restart,without reset the data stored in NVRAM"));
    HotRestartLabel->setWordWrap(true);

    HotRestartHLay->addSpacing(50);
    HotRestartHLay->addWidget(pBtnRestartHot);
    HotRestartHLay->addSpacing(30);
    HotRestartHLay->addWidget(HotRestartLabel);
    HotRestartHLay->addSpacing(50);

    QHBoxLayout *ColdRestartHLay = new QHBoxLayout();
    QLabel *ColdRestartLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        ColdRestartLabel->setPalette(paWhite);
    }
    pBtnRestartCold = new QPushButton(this);
    pBtnRestartCold->setText(tr("Cold Restart"));

    pBtnRestartCold->setFixedWidth(140);

    ColdRestartLabel->setText(tr("Restart,reset the data stored in NVRAM"));
    ColdRestartLabel->setWordWrap(true);

    ColdRestartHLay->addSpacing(50);
    ColdRestartHLay->addWidget(pBtnRestartCold);
    ColdRestartHLay->addSpacing(30);
    ColdRestartHLay->addWidget(ColdRestartLabel);
    ColdRestartHLay->addSpacing(50);


    QHBoxLayout *RecoveryFactoryHLay = new QHBoxLayout();
    QLabel *RecoveryFactoryLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        RecoveryFactoryLabel->setPalette(paWhite);
    }
    pBtnRecoveryFactory = new QPushButton(this);
    pBtnRecoveryFactory->setText(tr("Factory data restore"));

    pBtnRecoveryFactory->setFixedWidth(140);

    RecoveryFactoryLabel->setText(tr("Restart and restore to factory data"));
    RecoveryFactoryLabel->setWordWrap(true);

    RecoveryFactoryHLay->addSpacing(50);
    RecoveryFactoryHLay->addWidget(pBtnRecoveryFactory);
    RecoveryFactoryHLay->addSpacing(30);
    RecoveryFactoryHLay->addWidget(RecoveryFactoryLabel);
    RecoveryFactoryHLay->addSpacing(50);

    QHBoxLayout *HMIRestartHLay = new QHBoxLayout();
    QLabel *HMIRestartLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        HMIRestartLabel->setPalette(paWhite);
    }
    pBtnRestartHMI = new QPushButton(this);
    pBtnRestartHMI->setText(tr("HMI Restart"));

    pBtnRestartHMI->setFixedWidth(140);

    HMIRestartLabel->setText(tr("Restart of HMI Operating System"));
    HMIRestartLabel->setWordWrap(true);

    HMIRestartHLay->addSpacing(50);
    HMIRestartHLay->addWidget(pBtnRestartHMI);
    HMIRestartHLay->addSpacing(30);
    HMIRestartHLay->addWidget(HMIRestartLabel);
    HMIRestartHLay->addSpacing(50);




    QHBoxLayout *HMIProgramRestartHLay = new QHBoxLayout();
    QLabel *HMIProgramRestartLabel = new QLabel();
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        HMIProgramRestartLabel->setPalette(paWhite);
    }
    pBtnProgramRestartHMI = new QPushButton(this);
    pBtnProgramRestartHMI->setText(tr("HMI Program Restart"));

    pBtnProgramRestartHMI->setFixedWidth(140);

    HMIProgramRestartLabel->setText(tr("Restart of HMI Program Only"));
    HMIProgramRestartLabel->setWordWrap(true);

    HMIProgramRestartHLay->addSpacing(50);
    HMIProgramRestartHLay->addWidget(pBtnProgramRestartHMI);
    HMIProgramRestartHLay->addSpacing(30);
    HMIProgramRestartHLay->addWidget(HMIProgramRestartLabel);
    HMIProgramRestartHLay->addSpacing(50);

#ifdef Q_OS_LINUX
    pBtnRestartHot->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRestartCold->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRecoveryFactory->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRestartHMI->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnProgramRestartHMI->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnRestartHot->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnRestartCold->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnRecoveryFactory->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnRestartHMI->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnProgramRestartHMI->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif


    RestartVLayout->addStretch();
    RestartVLayout->addLayout(HotRestartHLay);
    RestartVLayout->addStretch();
    RestartVLayout->addLayout(ColdRestartHLay);
    RestartVLayout->addStretch();
    RestartVLayout->addLayout(RecoveryFactoryHLay);
    RestartVLayout->addStretch();
    RestartVLayout->addLayout(HMIRestartHLay);
    RestartVLayout->addStretch();
    RestartVLayout->addLayout(HMIProgramRestartHLay);
    RestartVLayout->addStretch();
}
void  KeyviaMenuTestWidget::setupRestartDataWidget()
{
    connect(pBtnRestartHot,SIGNAL(clicked()),this,SLOT(on_pBtnRestartHot_clicked()));
    connect(pBtnRestartCold,SIGNAL(clicked()),this,SLOT(on_pBtnRestartCold_clicked()));
    connect(pBtnRecoveryFactory,SIGNAL(clicked()),this,SLOT(on_pBtnRecoveryFactory_clicked()));
    connect(pBtnRestartHMI,SIGNAL(clicked()),this,SLOT(on_pBtnRestartHMI_clicked()));
}
void  KeyviaMenuTestWidget::pBtnBOsTestClicked()
{
    for(int i = 0 ; i < wBORowCount; i++)
    {
        if(( QPushButton * )sender() == ( QPushButton * )(BOTable->cellWidget(i,3)))
        {
            TRXMessage message;
            message.type = 0;
            message.id = ID_TESTTC;

            message.data[0] = 1;
            message.data[1] = LOBYTE((WORD)i);
            message.data[2] = HIBYTE((WORD)i);

            WORD wTime = (WORD)( ((QLineEdit * )(BOTable->cellWidget(i, 2)))->text().toUShort() );
            message.data[3] = LOBYTE(wTime);
            message.data[4] = HIBYTE(wTime);

            emit sendMenusTestMessage(message);
        }
    }

}
void  KeyviaMenuTestWidget::startTimer(QTimer *timer,int state)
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
void  KeyviaMenuTestWidget::stopTimer(QTimer *timer)
{
    if(timer->isActive())
    {
        timer->stop();
    }
}

void  KeyviaMenuTestWidget::on_pBtnChannelSourceRefresh_clicked()
{
    for(int i = 0; i < wChannelSourceRowCount; i++)
    {
        ChannelSourceTable->item(i,3)->setText("");
    }
    pBtnChannelSourceRefresh->setEnabled(false);
    pBtnChannelSourceStop->setEnabled(true);
    startTimer(pChannelSourceTimer,1);
}
void  KeyviaMenuTestWidget::on_pBtnChannelSourceStop_clicked()
{
    pBtnChannelSourceRefresh->setEnabled(true);
    pBtnChannelSourceStop->setEnabled(false);
    stopTimer(pChannelSourceTimer);
}
void  KeyviaMenuTestWidget::pBtnReportTriggerClicked()
{
    for(int i = 0 ; i < wReportTriggerRowCount; i++)
    {
        if(( QPushButton * )sender() == ( QPushButton * )(ReportTriggerTable->cellWidget(i,3)))
        {
            TRXMessage message;
            message.type = 0;
            message.id = ID_TESTREPORT;

            message.data[0] = 1;

            int value = ((QComboBox *)(ReportTriggerTable->cellWidget(i, 2)))->currentIndex();

            if (value == 0)
            {
                message.data[1] = 0;//Trip Report
            }
            else
            {
                message.data[1] = 1;//Alarm Report
            }

            message.data[2] = LOBYTE((WORD)i);
            message.data[3] = HIBYTE((WORD)i);
            emit sendMenusTestMessage(message);
        }
    }

}
void  KeyviaMenuTestWidget::timeOutChannelSource()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETAI;

    message.data[0] = LOBYTE(wChannelSourceStartId);
    message.data[1] = HIBYTE(wChannelSourceStartId);
    message.data[2] = LOBYTE(wChannelSourceRowCount);
    message.data[3] = HIBYTE(wChannelSourceRowCount);
    emit sendMenusTestMessage(message);
}
void  KeyviaMenuTestWidget::timeOutDisturbance()
{
    pBtnDisturbance->setEnabled(true);
    DisturbanceLabel->setText(tr("Press \"START\" key to trigger a disturbance data."));
}
void  KeyviaMenuTestWidget::on_pBtnDisturbance_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_TESTRECORD;

    message.data[0] = 2;
    emit sendMenusTestMessage(message);
    pBtnDisturbance->setDisabled(true);
    QTimer::singleShot(30000, this, SLOT(timeOutDisturbance()));
    DisturbanceLabel->setText(tr("It takes about 30S to save the recorder,please wait."));
}
void  KeyviaMenuTestWidget::on_pBtnRestartHot_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;

    message.data[0] = 0;
    emit sendMenusTestMessage(message);
}
void  KeyviaMenuTestWidget::on_pBtnRestartCold_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;

    message.data[0] = 1;
    emit sendMenusTestMessage(message);
}
void  KeyviaMenuTestWidget::on_pBtnRecoveryFactory_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;

    message.data[0] = 2;
    emit sendMenusTestMessage(message);
}
void  KeyviaMenuTestWidget::on_pBtnRecoverySystermPara_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;

    message.data[0] = 3;
    emit sendMenusTestMessage(message);

}
void  KeyviaMenuTestWidget::on_pBtnRecoveryDeviceCoe_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;

    message.data[0] = 4;
    emit sendMenusTestMessage(message);
}
void  KeyviaMenuTestWidget::on_pBtnRestartHMI_clicked()
{}
void  KeyviaMenuTestWidget::receiveMenusTestMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(message.id == ID_TESTTC)
    {
        QByteArray data = message.data;

        BYTE ByStart =data[13];
        if (ByStart != 1)
        {
            return;
        }
        if ((0x20 == (data[10]&0x20)))
        {
            return;
        }
        else
        {

        }
    }
    else if(message.id == ID_TESTREPORT)
    {
        QByteArray data = message.data;

        BYTE ByStart =data[13];
        if (ByStart != 1)
        {
            return;
        }
        if ((0x20 == (data[10]&0x20)))
        {
            return;
        }
        else
        {
        }

    }
    else if(message.id == ID_GETAI)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != wChannelSourceStartId)|| (wCount != wChannelSourceRowCount) || (0x20 == (data[10]&0x20)))
        {
            return;
        }

        long lRMValue;
        double dRMValue;
        QString strRMValue;
        for(int i= 0; i < wCount; i++)
        {
            memcpy(&lRMValue, data.data()+ 5 *i + 17, 4);

            dRMValue = (float)lRMValue;
            for (int j = 0; j < wChannelSourceDec[i]; j++)
            {
                 dRMValue = dRMValue/10;
            }
            switch(wChannelSourceDec[0])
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
            ChannelSourceTable->item(i, 3)->setText(strRMValue);
        }
    }
    else if(message.id == ID_TESTRECORD)
    {
    }

}

