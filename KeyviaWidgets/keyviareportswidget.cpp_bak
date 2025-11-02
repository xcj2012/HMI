#include "keyviareportswidget.h"
static BYTE indFileData[0xFFF];
MyTabReortWidget::MyTabReortWidget(QWidget *parent)
{
    reportsRows = 0;
    setContentsMargins(0,0,0,0);
    QVBoxLayout *tabRepotrVLayout = new QVBoxLayout();
    tabRepotrVLayout->setContentsMargins(0,0,0,0);
    setLayout(tabRepotrVLayout);

    tabRepotrVLayout->setSpacing(0);
    reportsGBox = new QGroupBox(this);
    reportsGBox->setContentsMargins(0,0,0,0);
    tabRepotrVLayout->addWidget(reportsGBox);
    reportsGBox->setTitle(tr(""));


    reports = new KeyviaTableWidget(this);
    QVBoxLayout *reportVBox = new QVBoxLayout(this);
    reportsGBox->setContentsMargins(0,0,0,0);
    reportsGBox->setLayout(reportVBox);
    reportVBox->setContentsMargins(0,0,0,0);
    reportVBox->addWidget(reports);

    reports->verticalHeader()->setHidden(true);

    reports->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    reports->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    reports->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    reports->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
    //reports->verticalHeader()->setHidden(true);
    reports->horizontalHeader()->setStretchLastSection(true);
    reports->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    reports->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    //增宽滑动条的宽度
    reports->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");


    reports->setColumnCount(3);
    reports->setRowCount(0);

    QStringList headers;
    headers<<tr("No.") << tr("Report")<<tr("Timetag");
    reports->setHorizontalHeaderLabels(headers);


    reports->setColumnWidth(0,40);
    reports->setColumnWidth(1,200);
    reports->setColumnWidth(2,175);

    /*reports->setTextElideMode(Qt::AlignCenter);
            //commonTableWidget->item(0,0)->setTextAlignment(Qt::AlignCenter);
*/
    detailLabel = new KeyviaLabel(this);
    detailLabel->setText("▲");
    tabRepotrVLayout->addWidget(detailLabel);


    informationGBox = new QGroupBox(this);
    tabRepotrVLayout->addWidget(informationGBox);
    informationGBox->setTitle("");
    //informationGBox->setSizePolicy(QSizePolicy::Expanding);
    //informationGBox->setSizePolicy(QSizePolicy::ExpandFlag);
    informationGBox->setMaximumHeight(150);

    information = new QPlainTextEdit(this);
    information->verticalScrollBar()->setStyleSheet(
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
    QVBoxLayout *informationVBox = new QVBoxLayout(this);
    informationGBox->setLayout(informationVBox);
    informationVBox->addWidget(information);

    QHBoxLayout *pReturnHLayout = new QHBoxLayout(this);
    pBtnReturnNormal = new QPushButton(this);
    pBtnReturnNormal->setText(tr("OK"));
    pBtnReturnNormal->setFixedWidth(70);
    pReturnHLayout->addWidget(pBtnReturnNormal);
    informationVBox->addLayout(pReturnHLayout);
    connect(pBtnReturnNormal,SIGNAL(clicked()),this,SLOT(on_pBtnReturnNoram_clicked()));

    on_detail_clicked();
    connect(detailLabel,SIGNAL(clicked()),this,SLOT(on_detail_clicked()));


    QHBoxLayout *pPbtnHBox = new QHBoxLayout();

    pBtnRefresh  = new QPushButton(this);
    pBtnRefresh->setText(tr("Refresh"));
    pBtnRefresh->setFixedWidth(70);
    pBtnFreshStop = new QPushButton(this);
    pBtnFreshStop->setText(tr("Fresh"));
    pBtnFreshStop->setFixedWidth(70);
    pBtnStop  = new QPushButton(this);
    pBtnStop->setText(tr("Stop"));
    pBtnStop->setFixedWidth(70);
    pBtnRun  = new QPushButton(this);
    pBtnRun->setText(tr("Stop"));
    pBtnRun->setFixedWidth(70);
    pBtnClean  = new QPushButton(this);
    pBtnClean->setText(tr("Clean"));
    pBtnClean->setFixedWidth(70);

    pLabelGo = new QLabel(this);
    pLabelGo->setText(tr("Go to"));
    pLineEditGo = new KeyviaLineEdit(this);
    pLineEditGo->installEventFilter(pKeyviaMainWindow);
    pLineEditGo->setFixedWidth(40);
    pLabelItemCount = new QLabel(this);
    pLabelItemCount->setText("");
    pLabelItemCount->setFixedWidth(45);

    pBtnGo = new QPushButton(this);
    pBtnGo->setText(tr("OK"));
    pBtnGo->setFixedWidth(40);

    QHBoxLayout *pHBoxGo = new QHBoxLayout(this);
    pHBoxGo->addWidget(pLabelGo);
    pHBoxGo->addWidget(pLineEditGo);
    pHBoxGo->addWidget(pLabelItemCount);
    pHBoxGo->addWidget(pBtnGo);

    connect(pBtnGo,SIGNAL(clicked()),this,SLOT(on_pBtnGo_clicked()));
    connect(reports,SIGNAL(currentRowCount(int)),this,SLOT(show_currentRowCount(int)));
    //QPushButton *pBtnReturn  = new QPushButton(this);
    //pBtnReturn->setText(tr("BACK"));
    //connect(pBtnReturn,SIGNAL(clicked()),this,SLOT(close()));
    //pBtnReturn->setFixedWidth(70);
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnRefresh);
    pPbtnHBox->addWidget(pBtnFreshStop);
    pPbtnHBox->addWidget(pBtnRun);
    pPbtnHBox->addWidget(pBtnStop);
    pPbtnHBox->addWidget(pBtnClean);
    pPbtnHBox->addSpacing(20);

    pPbtnHBox->addLayout(pHBoxGo);
    //pPbtnHBox->addWidget(pBtnReturn);
    pPbtnHBox->addStretch();
    tabRepotrVLayout->addLayout(pPbtnHBox);

    pBtnStop->setVisible(false);

    connect(pBtnClean ,SIGNAL(clicked()),this,SLOT(on_pBtnClean_clicked()));
    connect(pBtnRun ,SIGNAL(clicked()),this,SLOT(on_pBtnRun_clicked()));
    connect(pBtnStop ,SIGNAL(clicked()),this,SLOT(on_pBtnStop_clicked()));
    connect(pBtnRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnRefresh_clicked()));
    connect(pBtnFreshStop ,SIGNAL(clicked()),this,SLOT(on_pBtnFreshStop_clicked()));


    pBtnReturnNormal->setVisible(false);
    pBtnRefresh->setVisible(false);
    pBtnClean->setVisible(false);
    pBtnStop->setVisible(false);
    pBtnRun->setVisible(false);


    //informationGBox->setCheckable(true);
    //connect(informationGBox,SIGNAL(this,SLOT(on_pBtnRun_clicked()));
}
void MyTabReortWidget::mouseDoubleClickEvent(QMouseEvent *e)
{
    QWidget::mouseDoubleClickEvent(e);
    emit MyDobleClicked();
}
void MyTabReortWidget::on_pBtnClean_clicked()
{
    //pBtnStop->setEnabled(false);
    //pBtnClean->setEnabled(false);
    //pBtnRefresh->setEnabled(true);
}
void MyTabReortWidget::on_pBtnFreshStop_clicked()
{
    if(tr("Fresh") == pBtnFreshStop->text())
    {
        pBtnFreshStop->setText(tr("Stop"));
        emit FreshDate();
    }
    else if(tr("Stop") == pBtnFreshStop->text())
    {
        pBtnFreshStop->setText(tr("Fresh"));
        emit StopDate();
    }
}
void MyTabReortWidget::on_pBtnRun_clicked()
{
    pBtnRun->setVisible(false);
    pBtnStop->setVisible(true);
}
void MyTabReortWidget::on_pBtnStop_clicked()
{
    pBtnRun->setVisible(true);
    pBtnStop->setVisible(false);
    //pBtnStop->setEnabled(false);
    //pBtnClean->setEnabled(true);
    //pBtnRefresh->setEnabled(true);
}
void MyTabReortWidget::on_pBtnRefresh_clicked()
{
    pBtnRun->setVisible(false);
    pBtnStop->setVisible(true);
    //pBtnRefresh->setEnabled(false);
}
void MyTabReortWidget::on_detail_clicked()
{

    if(detailLabel->text() == QString("▲"))
    {
        detailLabel->setText(QString("▼"));
        informationGBox->setVisible(false);
    }
    else if(detailLabel->text() == QString("▼"))
    {
        detailLabel->setText(QString("▲"));
        informationGBox->setVisible(true);
    }

}
void MyTabReortWidget::show_detail_full_page()
{
    informationGBox->setVisible(true);
    reportsGBox->setVisible(false);
    detailLabel->setVisible(false);
    informationGBox->setMaximumHeight(550);
    pBtnReturnNormal->setVisible(true);

    pBtnFreshStop->setVisible(false);
    pLabelGo->setVisible(false);
    pLineEditGo->setVisible(false);
    pLabelItemCount->setVisible(false);
    pBtnGo->setVisible(false);
}
void MyTabReortWidget::on_pBtnReturnNoram_clicked()
{
    detailLabel->setText(QString("▼"));
    informationGBox->setVisible(false);
    reportsGBox->setVisible(true);
    detailLabel->setVisible(true);
    informationGBox->setMaximumHeight(150);
    pBtnReturnNormal->setVisible(false);
    //if()

    pBtnFreshStop->setVisible(true);
    pLabelGo->setVisible(true);
    pLineEditGo->setVisible(true);
    pLabelItemCount->setVisible(true);
    pBtnGo->setVisible(true);
}
void MyTabReortWidget::show_currentRowCount(int rows)
{
    //rows = rows-((KeyviaReportsWidget*)(this->parent()))->unusedRowsLeft;
    if(rows == reportsRows) return;
    reportsRows = rows;
    pLabelItemCount->setText(QString("/")+QString::number(reportsRows));
}
void MyTabReortWidget::on_pBtnGo_clicked()
{

    int row = (pLineEditGo->text()).toInt();
    if(reportsRows < row || 0 >= row) return;
    //reports->scrollToItem(reports->item(row-1,0));
    reports->verticalScrollBar()->setSliderPosition(row-1);
    reports->selectRow(row-1);
    ((KeyviaLabel *)reports->cellWidget(row-1,0))->clicked();
    //reports->myselectRow();
}
TripCountWidget::TripCountWidget(QWidget *parent)
{
    setContentsMargins(0,0,0,0);

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    QVBoxLayout *mainVLayout = new QVBoxLayout(this);
    //setGeometry(0,0,480,570);
    setLayout(mainVLayout);


    QHBoxLayout *pRelayTripHBox = new QHBoxLayout(this);
    QHBoxLayout *pHighCurrentTripHBox = new QHBoxLayout(this);
    QHBoxLayout *pCBTripHBox = new QHBoxLayout(this);



    QLabel *pRelayTripNameLabel = new QLabel(this);
    pRelayTripDataLabel = new QLabel(this);
    pBtnRelayTrip = new QPushButton(this);
    int relayTripCount = 0;

    pRelayTripNameLabel->setText(tr("Relay trip count:"));
    pRelayTripDataLabel->setText(QString::number(relayTripCount));
    pBtnRelayTrip->setText(tr("clear"));

    //pRelayTripHBox->addStretch();
    pRelayTripHBox->setSpacing(10);
    pRelayTripHBox->addSpacing(80);
    pRelayTripHBox->addWidget(pRelayTripNameLabel);
    pRelayTripHBox->addStretch();
    pRelayTripHBox->addWidget(pRelayTripDataLabel);
    pRelayTripHBox->addSpacing(30);
    pRelayTripHBox->addWidget(pBtnRelayTrip);
    pRelayTripHBox->addSpacing(80);
    //pRelayTripHBox->setSpacing(50);


    QLabel *pCBTripNameLabel = new QLabel(this);
    pCBTripDataLabel = new QLabel(this);
    pBtnCBTrip = new QPushButton(this);
    int CBTripCount = 0;


    pCBTripNameLabel->setText(tr("CB count:"));
    pCBTripDataLabel->setText(QString::number(CBTripCount));
    pBtnCBTrip->setText(tr("clear"));

    //pCBTripHBox->addStretch();
    pCBTripHBox->setSpacing(10);
    pCBTripHBox->addSpacing(80);
    pCBTripHBox->addWidget(pCBTripNameLabel);
    pCBTripHBox->addStretch();
    pCBTripHBox->addWidget(pCBTripDataLabel);
    pCBTripHBox->addSpacing(30);
    pCBTripHBox->addWidget(pBtnCBTrip);
    pCBTripHBox->addSpacing(80);
    //pCBTripHBox->setSpacing(50);

    QLabel *pHighCurrentTripNameLabel = new QLabel(this);
    pHighCurrentTripDataLabel = new QLabel(this);
    pBtnHighCurrentTrip = new QPushButton(this);
    int HighCurrentTripCount = 0;


    pHighCurrentTripNameLabel->setText(tr("Static trip count:"));
    pHighCurrentTripDataLabel->setText(QString::number(HighCurrentTripCount));
    pBtnHighCurrentTrip->setText(tr("clear"));

    //pHighCurrentTripHBox->addStretch();
    pHighCurrentTripHBox->setSpacing(10);
    pHighCurrentTripHBox->addSpacing(80);
    pHighCurrentTripHBox->addWidget(pHighCurrentTripNameLabel);
    pHighCurrentTripHBox->addStretch();
    pHighCurrentTripHBox->addWidget(pHighCurrentTripDataLabel);
    pHighCurrentTripHBox->addSpacing(30);
    pHighCurrentTripHBox->addWidget(pBtnHighCurrentTrip);
    pHighCurrentTripHBox->addSpacing(80);
    //pHighCurrentTripHBox->setSpacing(50);


    mainVLayout->addSpacing(20);
    mainVLayout->addLayout(pRelayTripHBox);
    mainVLayout->addSpacing(10);
    mainVLayout->addLayout(pHighCurrentTripHBox);
    mainVLayout->addSpacing(10);
    mainVLayout->addLayout(pCBTripHBox);
    mainVLayout->addSpacing(10);

    /*mainVLayout->addLayout(pOldHBox);
    mainVLayout->addLayout(pNewHBox);
    mainVLayout->addLayout(pConfirmHBox);
    mainVLayout->addLayout(pDynamicHBox);
    mainVLayout->addLayout(pPbtnHBox);*/
    mainVLayout->addSpacing(20);
    mainVLayout->addStretch();
    //EaddrWidget->setLayout(mainVLayout);

}
QString TripCountWidget::calcValue(int nValue,int nTotal)
{
    QString strStyle = "";
    int value1 = nTotal * (0.3 + 0.5);
    int value2 = nTotal * 0.2;
    if (nValue > value1)
    {
        QString str1;
        QString str2;
        float scale1 = (float)value1 / (float)nValue;
        float scale2 = scale1 + 0.000004;
        str1 = str1.setNum(scale1,'f',6);
        str2 = str2.setNum(scale2,'f',6);

        if (nValue > (value1 + value2))
        {
            QString str3;
            QString str4;

            float scale3 = 2.0 * scale1;
            float scale4 = scale3 + 0.000004;
            str3 = str3.setNum(scale3,'f',6);
            str4 = str4.setNum(scale4,'f',6);
            qDebug() << str3 << str4;
            strStyle = QString("qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, \
                               stop:0 rgba(255, 0, 0, 255), stop:%1 rgba(255, 0, 0, 255), \
                               stop:%2 rgba(255, 255, 0, 255), stop:%3 rgba(255, 255, 0, 255) \
                               stop:%4 rgba(0, 0, 255, 255), stop:1 rgba(0, 0, 255, 255))")
                .arg(str1)
                .arg(str2)
                .arg(str3)
                .arg(str4);
        }
        else
        {
            strStyle = QString("qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 rgba(255, 0, 0, 255), stop:%1 rgba(255, 0, 0, 255), stop:%2 rgba(255, 255, 0, 255), stop:1 rgba(255, 255, 0, 255))")
                .arg(str1)
                .arg(str2);
        }
    }
    else
    {
        strStyle = "rgba(255, 0, 0, 255)";
    }
    return strStyle;
}
KeyviaReportsWidget::KeyviaReportsWidget(QWidget *parent) :
    QWidget(parent)
{
    unusedRowsLeft = 0;
    wCurrentTab = -1;
    setupTableWidget();


}
void KeyviaReportsWidget::setupDateWidget()
{

    initTripData();
    initAlarmData();
    initProtectionData();
    initHMIData();
    initWaveData();
    initSOEData();
    initOperationData();
    initTripCountData();
    //隐藏HMI界面
    hideHMItab();

    //operation->information->setFocusPolicy(Qt::ClickFocus);
    connect(operation,SIGNAL(MyDobleClicked()),this,SLOT(showHMItab()));
    connect(operation->pBtnClean,SIGNAL(clicked()),this,SLOT(showHMItab()));

    //    setContentsMargins(0,0,0,0);


    //    ReportLayout = new QVBoxLayout(this);
    //    mainLayout = new QWidget(this);
    //    mainLayout->setGeometry(0,0,480,570);
    //    mainLayout->setLayout(ReportLayout);



    //    reportsTabWidget = new QTabWidget(this);
    //    //reportsTabWidget->setStyleSheet("QTabBar::tab{width:60;hight:40}");
    //    reportsTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;hight:60;margin-left:0; margin-right:120;}\
    //                                            QTabBar::scroller {\
    //                                            width:25;\
    //                                            border:0;\
    //                                            padding: 0px;}\
    //                                    ");
    //                                    //QTabBar::tab{width:80;hight:60;font:12px;} \


    //    ReportLayout->addWidget(reportsTabWidget);
    //    tripReport = new MyTabReortWidget(this);
    //    reportsTabWidget->addTab(tripReport,tr("Trip"));

    //    QStringList headers;
    //    headers<<"No." << "Report"<<"Time";
    //    tripReport->reports->setHorizontalHeaderLabels(headers);
    ////    tripReport->reports->setItem(0,0,new QTableWidgetItem(QString(tr("1"))));
    ////    tripReport->reports->setItem(0,1,new QTableWidgetItem(QString(tr("I >> Pickup"))));
    ////    tripReport->reports->setItem(0,2,new QTableWidgetItem(QString(tr("2017-07-03 16:42:25:518"))));

    ////    tripReport->reports->item(0,2)->setTextAlignment(Qt::AlignCenter);
    ////    tripReport->reports->item(0,1)->setTextAlignment(Qt::AlignCenter);
    ////    tripReport->reports->item(0,0)->setTextAlignment(Qt::AlignCenter);

    ////    tripReport->information->setPlainText(
    ////                tr("I>>Pickup\r\nTime:2017-07-03 16:42:25:518\r\n\r\nI>>Trip\r\nTime:2017-07-03 16:42:25:518\r\nUF=0.00V IF = 7255.75A"));


    //    alarmReport = new MyTabReortWidget(this);
    //    reportsTabWidget->addTab(alarmReport,tr("ALARM"));

    //    ProtectionEvent = new MyTabReortWidget(this);
    //    reportsTabWidget->addTab(ProtectionEvent,tr("Protection"));

    //    operation = new MyTabReortWidget(this);
    //    reportsTabWidget->addTab(operation,tr("Operation"));

    //    QStringList operationheaders;
    //    operationheaders<<tr("No.") << tr("Report")<<tr("Time");
    //    operation->reports->setHorizontalHeaderLabels(operationheaders);
    ////    operation->reports->setItem(0,0,new QTableWidgetItem(QString(tr("1"))));
    ////    operation->reports->setItem(0,1,new QTableWidgetItem(QString(tr("Setting Modified"))));
    ////    operation->reports->setItem(0,2,new QTableWidgetItem(QString(tr("2017-04-04 14:42:25:528"))));

    ////    operation->reports->item(0,2)->setTextAlignment(Qt::AlignCenter);
    ////    operation->reports->item(0,1)->setTextAlignment(Qt::AlignCenter);
    ////    operation->reports->item(0,0)->setTextAlignment(Qt::AlignCenter);

    ////    operation->information->setPlainText(
    ////                tr("Setting Modified\r\n Tome:2017-07-03 16:42:25:518\r\n\r\nSerial 1 Task\r\nB0 Index:0 Setting Index 65535\r\nProperty:0x6a"));


    //    MyTabReortWidget *soe = new MyTabReortWidget(this);
    //    reportsTabWidget->addTab(soe,tr("SOE"));

    //    tripcount = new TripCountWidget(this);
    //    reportsTabWidget->addTab(tripcount,tr("trip count"));

    //    hmievent = new MyTabReortWidget(this);
    //    reportsTabWidget->addTab(hmievent,tr("HMI "));

    //    disturbance = new MyTabReortWidget(this);
    //    reportsTabWidget->addTab(disturbance,tr("Disturbance"));

    //    soe->reports->setColumnCount(4);
    //    soe->reports->setRowCount(8);
    //    QStringList soeheaders;
    //    soeheaders<<"No." << "DI Name"<<"Varitationv"<<"Time";
    //    soe->reports->setHorizontalHeaderLabels(soeheaders);
    ////    soe->reports->setItem(0,0,new QTableWidgetItem(QString(tr("1"))));
    ////    soe->reports->setItem(0,1,new QTableWidgetItem(QString(tr("BI 37"))));
    ////    soe->reports->setItem(0,2,new QTableWidgetItem(QString(tr("1-->0"))));
    ////    soe->reports->setItem(0,3,new QTableWidgetItem(QString(tr("2017-04-04 14:42:25:528"))));

    ////    soe->reports->item(0,3)->setTextAlignment(Qt::AlignCenter);
    ////    soe->reports->item(0,2)->setTextAlignment(Qt::AlignCenter);
    ////    soe->reports->item(0,1)->setTextAlignment(Qt::AlignCenter);
    ////    soe->reports->item(0,0)->setTextAlignment(Qt::AlignCenter);

    ////    soe->reports->setColumnWidth(0,40);
    ////    soe->reports->setColumnWidth(1,100);
    ////    soe->reports->setColumnWidth(2,100);
    ////    soe->reports->setColumnWidth(3,175);
    //    soe->informationGBox->setVisible(false);

    //    QStringList HMIheaders;
    //    HMIheaders<<"No." << "Operation"<<"Time";
    //    hmievent->reports->setHorizontalHeaderLabels(HMIheaders);
    ////    hmievent->reports->setHorizontalHeaderLabels(operationheaders);
    ////    hmievent->reports->setItem(0,0,new QTableWidgetItem(QString(tr("1"))));
    ////    hmievent->reports->setItem(0,1,new QTableWidgetItem(QString(tr("POWER OFF"))));
    ////    hmievent->reports->setItem(0,2,new QTableWidgetItem(QString(tr("2017-04-16 15:00:00:000"))));


    //    disturbance->reports->setColumnCount(4);
    //    disturbance->reports->setRowCount(8);
    //    QStringList disturbanceheaders;
    //    disturbanceheaders<<"No." << "Type"<<"Time" << "wave";
    //    disturbance->reports->setHorizontalHeaderLabels(disturbanceheaders);

    ////    disturbance->reports->setItem(0,0,new QTableWidgetItem(QString(tr("1"))));
    ////    disturbance->reports->setItem(0,1,new QTableWidgetItem(QString(tr("Transient events"))));
    ////    disturbance->reports->setItem(0,2,new QTableWidgetItem(QString(tr("2017-04-04 14:42:25:528"))));
    ////    QPushButton *wave = new QPushButton();
    ////    wave->setText(tr("check data"));
    ////    disturbance->reports->setCellWidget(0,3,wave);

    ////    //disturbance->reports->item(0,3)->setTextAlignment(Qt::AlignCenter);
    ////    disturbance->reports->item(0,2)->setTextAlignment(Qt::AlignCenter);
    ////    disturbance->reports->item(0,1)->setTextAlignment(Qt::AlignCenter);
    ////    disturbance->reports->item(0,0)->setTextAlignment(Qt::AlignCenter);

    ////    disturbance->reports->setColumnWidth(0,40);
    ////    disturbance->reports->setColumnWidth(1,120);
    ////    disturbance->reports->setColumnWidth(2,175);
    ////    disturbance->reports->setColumnWidth(3,80);
    //    disturbance->informationGBox->setVisible(false);

}
void KeyviaReportsWidget::setupTableWidget()
{
    setContentsMargins(0,0,0,0);


    ReportLayout = new QVBoxLayout(this);
    /*mainLayout = new QWidget(this);
    mainLayout->setGeometry(0,0,480,570);
    mainLayout->*/
    setLayout(ReportLayout);
    ReportLayout->setContentsMargins(0,0,0,0);

    reportsTabWidget = new QTabWidget(this);
    reportsTabWidget->setContentsMargins(0,0,0,0);
    //reportsTabWidget->setStyleSheet("QTabBar::tab{width:60;hight:40}");
    reportsTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;hight:60;margin-left:0; margin-right:120;}\
                                    QTabBar::scroller {\
                                        width:25;\
                                        border:0;\
                                        padding: 0px;}\
                                    ");
                                    //QTabBar::tab{width:80;hight:60;font:12px;}


                                    ReportLayout->addWidget(reportsTabWidget);
    tripReport = new MyTabReortWidget(this);
    reportsTabWidget->addTab(tripReport,tr("Action"));

    QStringList headers;
    headers<<tr("No.") << tr("Report")<<tr("Timetag");
    tripReport->reports->setHorizontalHeaderLabels(headers);

    alarmReport = new MyTabReortWidget(this);
    reportsTabWidget->addTab(alarmReport,tr("Alarm"));

    ProtectionEvent = new MyTabReortWidget(this);
    reportsTabWidget->addTab(ProtectionEvent,tr("Protection"));


    soe = new MyTabReortWidget(this);
    reportsTabWidget->addTab(soe,tr("SOE"));

    tripcount = new MyTabReortWidget(this);
    reportsTabWidget->addTab(tripcount,tr("Maintain"));



    disturbance = new MyTabReortWidget(this);
    reportsTabWidget->addTab(disturbance,tr("Disturbance"));

    operation = new MyTabReortWidget(this);
    reportsTabWidget->addTab(operation,tr("Operation"));

    QStringList operationheaders;
    operationheaders<<tr("No.") << tr("Report")<<tr("Timetag");
    operation->reports->setHorizontalHeaderLabels(operationheaders);

    hmievent = new MyTabReortWidget(this);
    reportsTabWidget->addTab(hmievent,tr("HMI Events"));




    soe->reports->setColumnCount(4);
    soe->reports->setRowCount(0);

    soe->reports->setColumnWidth(0,40);
    soe->reports->setColumnWidth(1,100);
    soe->reports->setColumnWidth(2,100);
    soe->reports->setColumnWidth(3,175);
    QStringList soeheaders;
    soeheaders<<tr("No.") << tr("DI Name")<<tr("Transition")<<tr("Timetag");
    soe->reports->setHorizontalHeaderLabels(soeheaders);
    soe->informationGBox->setVisible(false);
    soe->detailLabel->setVisible(false);

    QStringList HMIheaders;
    HMIheaders<<tr("No.") << tr("Operation")<<tr("Timetag");
    hmievent->reports->setHorizontalHeaderLabels(HMIheaders);

    disturbance->reports->setColumnCount(3);
    disturbance->reports->setRowCount(0);
    QStringList disturbanceheaders;
    disturbanceheaders<<tr("No.") << tr("Disturbance") << "";
    disturbance->reports->setHorizontalHeaderLabels(disturbanceheaders);

    disturbance->reports->setColumnWidth(0,40);
    disturbance->reports->setColumnWidth(1,300);
    disturbance->reports->setColumnWidth(2,50);

    disturbance->pBtnStop->setVisible(false);
    disturbance->informationGBox->setVisible(false);
    disturbance->detailLabel->setVisible(false);

    tripcount->reports->setColumnCount(4);
    tripcount->reports->setRowCount(TRIP_COUNT_ROW_COUNT);
    QStringList tripcountheaders;
    tripcountheaders<<tr("No.") << tr("Trip Name") << tr("Counter") << "";
    tripcount->reports->setHorizontalHeaderLabels(tripcountheaders);

    tripcount->reports->setColumnWidth(0,35);
    tripcount->reports->setColumnWidth(1,280);
    tripcount->reports->setColumnWidth(2,70);
    tripcount->reports->setColumnWidth(3,50);
//    for(int i = 0 ; i < TRIP_COUNT_ROW_COUNT ; i++)
//    {
//        tripcount->reports->setRowHeight(i ,TRIP_COUNT_HEIGHT);
//    }

    tripcount->pBtnStop->setVisible(false);
    tripcount->informationGBox->setVisible(false);
    tripcount->detailLabel->setVisible(false);
    tripcount->pBtnClean->setVisible(false);
    tripcount->pBtnFreshStop->setVisible(false);
    tripcount->pBtnGo->setVisible(false);
    tripcount->pLabelGo->setVisible(false);
    tripcount->pLineEditGo->setVisible(false);
    tripcount->pLabelItemCount->setVisible(false);


    for(int i = 0 ; i < TAB_WIDGET_NUMBER ; i ++ )
    {
        bShowed[i] = false;
    }


    connect(reportsTabWidget,SIGNAL(currentChanged(int)),this,SLOT(currentTabChanger(int)));
}
void KeyviaReportsWidget::currentTabChanger(int tab)
{
    if(false == bShowed[tab])
    {
        bShowed[tab] = true;
        if(0 == tab)
        {
            startTimer(pTripTimer,0);
            tripReport->on_pBtnFreshStop_clicked();
        }
        else if(1 == tab)
        {
            startTimer(pAlarmTimer,0);
            alarmReport->on_pBtnFreshStop_clicked();
        }
        else if(2 == tab)
        {
            startTimer(pProtectionTimer,0);
            ProtectionEvent->on_pBtnFreshStop_clicked();
        }
        else if(3 == tab)
        {
            startTimer(pSOETimer,0);
            soe->on_pBtnFreshStop_clicked();
        }
        else if(5 == tab)
        {
            //startTimer(pSOETimer,0);
           refreshWavedata();
        }
        else if(6 == tab)
        {

            startTimer(pOperationTimer,0);
            operation->on_pBtnFreshStop_clicked();
        }
     }

    if(0 == wCurrentTab)
    {
        stopTimer(pTripTimer);
        if(tr("Stop") == tripReport->pBtnFreshStop->text())
            tripReport->on_pBtnFreshStop_clicked();
    }
    else if(1 == wCurrentTab)
    {
        stopTimer(pAlarmTimer);
        if(tr("Stop") == alarmReport->pBtnFreshStop->text())
            alarmReport->on_pBtnFreshStop_clicked();
    }
    else if(2 == wCurrentTab)
    {
        stopTimer(pProtectionTimer);
        if(tr("Stop") == ProtectionEvent->pBtnFreshStop->text())
            ProtectionEvent->on_pBtnFreshStop_clicked();
    }
    else if(3 == wCurrentTab)
    {
        stopTimer(pSOETimer);
        if(tr("Stop") == soe->pBtnFreshStop->text())
            soe->on_pBtnFreshStop_clicked();
    }
    else if(5 == wCurrentTab)
    {
        //startTimer(pSOETimer,0);
        //refreshWavedata();
    }
    else if(6 == wCurrentTab)
    {

        stopTimer(pOperationTimer);
        if(tr("Stop") == operation->pBtnFreshStop->text())
            operation->on_pBtnFreshStop_clicked();
    }
    wCurrentTab = tab;

}
void KeyviaReportsWidget::startTimer(QTimer *timer,int state)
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
void KeyviaReportsWidget::stopTimer(QTimer *timer)
{
    if(timer->isActive())
    {
        timer->stop();
    }
}
void KeyviaReportsWidget::initTripData()
{
    wTripReportMaxCount = 1;       //一次读取的个数
    wTripReportCurrentNo = 0;       //当前的报告数
    RelayEventList.clear();        //数据缓存列表
    isTripStartFlush = false;      //读取数据标识
    //初始化时钟
    pTripTimer = new QTimer(this);
    //pTripTimer->start(100000);
    //pTripTimer->stop();
    connect(pTripTimer, SIGNAL(timeout()), this, SLOT(timeOutTrip()));
    connect(tripReport->pBtnClean,SIGNAL(clicked()),this,SLOT(cleantripdata()));
    connect(tripReport->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshtripdata()));
    connect(tripReport,SIGNAL(FreshDate()),this,SLOT(runtripdata()));
    connect(tripReport,SIGNAL(StopDate()),this,SLOT(stoptripdata()));
    connect(tripReport->pBtnRun,SIGNAL(clicked()),this,SLOT(runtripdata()));
    connect(tripReport->pBtnStop,SIGNAL(clicked()),this,SLOT(stoptripdata()));
    //connect(tripReport->reports,SIGNAL(cellClicked(int,int)),this,SLOT(showTripFDreport()));
    currentTabChanger(0);

}
void KeyviaReportsWidget::timeOutTrip()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_TRIPREPORT;

    message.data[0] = LOBYTE(wTripReportCurrentNo);
    message.data[1] = HIBYTE(wTripReportCurrentNo);
    message.data[2] = LOBYTE(wTripReportMaxCount);
    message.data[3] = HIBYTE(wTripReportMaxCount);
    emit sendReportMessage(message);

}
void KeyviaReportsWidget::refreshtripdata()
{
    if (isConnectedToService ==true)
    {
        isTripStartFlush = true;
        wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        tripReport->informationGBox->setTitle("");
        tripReport->information->clear();
        tripReport->reports->setRowCount(0);
        RelayEventList.clear();
        startTimer(pTripTimer,0);
    }else if (isConnectedToService ==false)
    {
    }
}
void KeyviaReportsWidget::stoptripdata()
{
    if(pTripTimer->isActive())
    {
        pTripTimer->stop();
    }
    isTripStartFlush = false;
}
void KeyviaReportsWidget::runtripdata()
{
    if(0 == wTripReportCurrentNo)
    {
        refreshtripdata();
        return;
    }
    if(!pTripTimer->isActive())
    {
        startTimer(pTripTimer,0);
    }
    isTripStartFlush = true;
}
void KeyviaReportsWidget::cleantripdata()
{

    //stoptripdata();
    bool bRun = pTripTimer->isActive();
    if (bRun)
    {
        stopTimer(pTripTimer);
        isTripStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        tripReport->informationGBox->setTitle("");
        tripReport->information->clear();
        tripReport->reports->setRowCount(0);
        RelayEventList.clear();
        startTimer(pTripTimer,0);
    }
    else
    {
        isTripStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        tripReport->informationGBox->setTitle("");
        tripReport->information->clear();
        tripReport->reports->setRowCount(0);
        RelayEventList.clear();
    }

}
void KeyviaReportsWidget::showTripFDreport()
{
    int relaynumber = tripReport->reports->currentRow();
            //row;
    if(RelayEventList.length() < relaynumber)
        return;
    /*if(NULL != tripReport->reports->item(relaynumber,1))
        tripReport->informationGBox->setTitle(tripReport->reports->item(relaynumber,1)->text());
    else */if(NULL != tripReport->reports->cellWidget(relaynumber,1))
        tripReport->informationGBox->setTitle(
                ((KeyviaLabel *)(tripReport->reports->cellWidget(relaynumber,1)) )->text());
    else tripReport->informationGBox->setTitle("");
    QString str;
    QString strTmp = "";
    //zjm 18.4.4 修改为倒叙显示
    //TRelayEventStruct relay = RelayEventList.at(tripReport->reports->item(relaynumber,0)->text().toInt());
    TRelayEventStruct relay = RelayEventList.at(relaynumber);
    for(int i = 0 ; i < relay.nSection ; i++)
    {
        //str += "\r\n";

        TRelayEventHead event = relay.RelayEventVect.at(i);
        if (currentLanguage == CN)
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }
        else
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                strTmp =loadQStringDateFromGBK( g_dbTranslator.GetReTr(event.nINF));
            }
        }
        if(true == strTmp.isEmpty())
        {
            strTmp = QString("Inf:")+QString::number(event.nINF);
        }
        if(false == strTmp.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";

        strTmp = GetTimeFormData(event.stTime);
        str += tr("Time :")+strTmp + "\r\n";
        strTmp = "";


        WORD  wFDIndex;         //故障电量索引
        float fFDdata;          //故障电量数值
        for(int j = 0; j < event.FD_Num; j ++)
        {
            //处理故障电量
            DWORD dwTemp;
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;


            char* str = (char*)&fFDdata;
            dwTemp =MAKELONG(MAKEWORD(str[0],str[1]),MAKEWORD(str[2],str[3]));
            if(isKF13Device(strCurrentDeviceName))
            {
                T130_RM_Disp rmDisp;
                rmDisp = GetFDFormIndex(wFDIndex);
                if(0x55 == rmDisp.wRsv[0])
                {
                    strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
                }
                else
                {
                    strTmp += loadQStringDateFromGBK(rmDisp.strSymbol) + "=";
                    strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                    strTmp += loadQStringDateFromGBK(rmDisp.strUnit) + " ";
                }
            }

        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";

        //str += "\r\n";  //分报告用空行隔开
    }

    tripReport->information->setPlainText(str);
    ////                tr("I>>Pickup\r\nTime:2017-07-03 16:42:25:518\r\n\r\nI>>Trip\r\nTime:2017-07-03 16:42:25:518\r\nUF=0.00V IF = 7255.75A"));


}

void KeyviaReportsWidget::initAlarmData()
{
    wAlarmReportMaxCount = 10;       //一次读取的个数
    wAlarmReportCurrentNo = 0;       //当前的报告数
    AlarmEventList.clear();        //数据缓存列表
    isAlarmStartFlush = false;      //读取数据标识
    //初始化时钟
    pAlarmTimer = new QTimer(this);

    connect(pAlarmTimer, SIGNAL(timeout()), this, SLOT(timeOutAlarm()));
    connect(alarmReport->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanalarmdata()));
    connect(alarmReport->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshalarmdata()));
    connect(alarmReport->pBtnRun,SIGNAL(clicked()),this,SLOT(runalarmdata()));
    connect(alarmReport->pBtnStop,SIGNAL(clicked()),this,SLOT(stopalarmdata()));
    connect(alarmReport,SIGNAL(FreshDate()),this,SLOT(runalarmdata()));
    connect(alarmReport,SIGNAL(StopDate()),this,SLOT(stopalarmdata()));
    //connect(alarmReport->reports,SIGNAL(cellClicked(int,int)),this,SLOT(showAlarmFDreport()));


}
void KeyviaReportsWidget::timeOutAlarm()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_ALARMREPORT;

    message.data[0] = LOBYTE(wAlarmReportCurrentNo);
    message.data[1] = HIBYTE(wAlarmReportCurrentNo);
    message.data[2] = LOBYTE(wAlarmReportMaxCount);
    message.data[3] = HIBYTE(wAlarmReportMaxCount);
    emit sendReportMessage(message);
}
void KeyviaReportsWidget::refreshalarmdata()
{

    if (isConnectedToService ==true)
    {
        isAlarmStartFlush = true;
        wAlarmReportCurrentNo = 0;
        //tripReport->reports->clear();
        alarmReport->informationGBox->setTitle("");
        alarmReport->information->clear();
        alarmReport->reports->setRowCount(0);
        AlarmEventList.clear();
        startTimer(pAlarmTimer,0);
    }else if (isConnectedToService ==false)
    {
    }
}
void KeyviaReportsWidget::runalarmdata()
{
    if(0 == wAlarmReportCurrentNo)
    {
        refreshalarmdata();
        return;
    }
    if(!pAlarmTimer->isActive())
    {
        startTimer(pAlarmTimer,0);
    }
    isAlarmStartFlush = true;
}
void KeyviaReportsWidget::stopalarmdata()
{
    if(pAlarmTimer->isActive())
    {
        pAlarmTimer->stop();
    }
    isAlarmStartFlush = false;
}
void KeyviaReportsWidget::cleanalarmdata()
{

    //stoptripdata();
    bool bRun = pAlarmTimer->isActive();
    if (bRun)
    {
        stopTimer(pAlarmTimer);
        isTripStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        alarmReport->informationGBox->setTitle("");
        alarmReport->information->clear();
        alarmReport->reports->setRowCount(0);
        AlarmEventList.clear();
        startTimer(pAlarmTimer,0);
    }
    else
    {
        isTripStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        alarmReport->informationGBox->setTitle("");
        alarmReport->information->clear();
        alarmReport->reports->setRowCount(0);
        AlarmEventList.clear();
    }

}
void KeyviaReportsWidget::showAlarmFDreport()
{
    int relaynumber = alarmReport->reports->currentRow();
    // row;
    if(AlarmEventList.length() < relaynumber)
        return;
    /*if(NULL != alarmReport->reports->item(relaynumber,1))
        alarmReport->informationGBox->setTitle(alarmReport->reports->item(relaynumber,1)->text());
    else */if(NULL != alarmReport->reports->cellWidget(relaynumber,1))
        alarmReport->informationGBox->setTitle(
                ((KeyviaLabel *)(alarmReport->reports->cellWidget(relaynumber,1)) )->text());
    else tripReport->informationGBox->setTitle("");
    //alarmReport->informationGBox->setTitle(alarmReport->reports->item(row,1)->text());
    QString str;
    QString strTmp = "";

    //zjm 18.4.8设置为倒叙显示
    //TAlarmEventStruct alarm = AlarmEventList.at(alarmReport->reports->item(relaynumber,0)->text().toInt());
    TAlarmEventStruct alarm = AlarmEventList.at(relaynumber);
    for(int i = 0 ; i < alarm.nSection ; i++)
    {
        //str += "\r\n";

        TRelayEventHead event = alarm.TAlarmEvent;
        if (currentLanguage == CN)
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }
        else
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                strTmp =loadQStringDateFromGBK( g_dbTranslator.GetReTr(event.nINF));
            }
        }
        if(true == strTmp.isEmpty())
        {
            strTmp = QString("Inf:")+QString::number(event.nINF);
        }
        if(false == strTmp.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";

        strTmp = GetTimeFormData(event.stTime);
        str += tr("Time :")+strTmp + "\r\n";
        strTmp = "";


        WORD  wFDIndex;         //故障电量索引
        float fFDdata;          //故障电量数值
        for(int j = 0; j < event.FD_Num; j ++)
        {
            //处理故障电量
            DWORD dwTemp;
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;


            char* str = (char*)&fFDdata;
            dwTemp =MAKELONG(MAKEWORD(str[0],str[1]),MAKEWORD(str[2],str[3]));
            if(isKF13Device(strCurrentDeviceName))
            {
                T130_RM_Disp rmDisp;
                rmDisp = GetFDFormIndex(wFDIndex);
                if(0x55 == rmDisp.wRsv[0])
                {
                    strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
                }
                else
                {
                    strTmp += loadQStringDateFromGBK(rmDisp.strSymbol) + "=";
                    strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                    strTmp += loadQStringDateFromGBK(rmDisp.strUnit) + " ";
                }
            }

        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";

        //str += "\r\n";  //分报告用空行隔开
    }

    alarmReport->information->setPlainText(str);
    ////                tr("I>>Pickup\r\nTime:2017-07-03 16:42:25:518\r\n\r\nI>>Trip\r\nTime:2017-07-03 16:42:25:518\r\nUF=0.00V IF = 7255.75A"));


}

void KeyviaReportsWidget::initProtectionData()
{
    wProtectionReportMaxCount = 3;       //一次读取的个数
    wProtectionReportCurrentNo = 0;       //当前的报告数
    ProtectionEventList.clear();        //数据缓存列表
    isProtectionStartFlush = false;      //读取数据标识
    //初始化时钟
    pProtectionTimer = new QTimer(this);

    connect(pProtectionTimer, SIGNAL(timeout()), this, SLOT(timeOutProtection()));
    connect(ProtectionEvent->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanprotectiondata()));
    connect(ProtectionEvent->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshprotectiondata()));
    connect(ProtectionEvent->pBtnRun,SIGNAL(clicked()),this,SLOT(runprotectiondata()));
    connect(ProtectionEvent->pBtnStop,SIGNAL(clicked()),this,SLOT(stopprotectiondata()));
    connect(ProtectionEvent,SIGNAL(FreshDate()),this,SLOT(runprotectiondata()));
    connect(ProtectionEvent,SIGNAL(StopDate()),this,SLOT(runprotectiondata()));
    connect(ProtectionEvent->reports,SIGNAL(cellClicked(int,int)),this,SLOT(showProtectionFDreport()));

}
void KeyviaReportsWidget::timeOutProtection()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_PROTECTEVENT;

    message.data[0] = LOBYTE(wProtectionReportCurrentNo);
    message.data[1] = HIBYTE(wProtectionReportCurrentNo);
    message.data[2] = LOBYTE(wProtectionReportMaxCount);
    message.data[3] = HIBYTE(wProtectionReportMaxCount);
    emit sendReportMessage(message);
}
void KeyviaReportsWidget::refreshprotectiondata()
{

    if (isConnectedToService ==true)
    {
        isProtectionStartFlush = true;
        wProtectionReportCurrentNo = 0;
        //tripReport->reports->clear();
        ProtectionEvent->informationGBox->setTitle("");
        ProtectionEvent->information->clear();
        ProtectionEvent->reports->setRowCount(0);
        ProtectionEventList.clear();
        startTimer(pProtectionTimer,0);
    }else if (isConnectedToService ==false)
    {
    }
}
void KeyviaReportsWidget::runprotectiondata()
{
    if(0 == wProtectionReportCurrentNo)
    {
        refreshprotectiondata();
        return;
    }
    if(!pProtectionTimer->isActive())
    {
        startTimer(pProtectionTimer,0);
    }
    isProtectionStartFlush = true;
}
void KeyviaReportsWidget::stopprotectiondata()
{
    if(pProtectionTimer->isActive())
    {
        pProtectionTimer->stop();
    }
    isProtectionStartFlush = false;
}
void KeyviaReportsWidget::cleanprotectiondata()
{
    //stopprotectiondata();
    bool bRun = pProtectionTimer->isActive();
    if (bRun)
    {
        stopTimer(pProtectionTimer);
        isProtectionStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        ProtectionEvent->informationGBox->setTitle("");
        ProtectionEvent->information->clear();
        ProtectionEvent->reports->setRowCount(0);
        ProtectionEventList.clear();
        startTimer(pProtectionTimer,0);
    }
    else
    {
        isProtectionStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        ProtectionEvent->informationGBox->setTitle("");
        ProtectionEvent->information->clear();
        ProtectionEvent->reports->setRowCount(0);
        ProtectionEventList.clear();
    }

}
void KeyviaReportsWidget::showProtectionFDreport()
{
    int relaynumber = ProtectionEvent->reports->currentRow();
    //int relaynumber = row;
    if(ProtectionEventList.length() < relaynumber)
        return;
    /*if(NULL != ProtectionEvent->reports->item(relaynumber,1))
        ProtectionEvent->informationGBox->setTitle(ProtectionEvent->reports->item(relaynumber,1)->text());
    else */if(NULL != ProtectionEvent->reports->cellWidget(relaynumber,1))
        ProtectionEvent->informationGBox->setTitle(
                ((KeyviaLabel *)(ProtectionEvent->reports->cellWidget(relaynumber,1)) )->text());
    else ProtectionEvent->informationGBox->setTitle("");
    //ProtectionEvent->informationGBox->setTitle(ProtectionEvent->reports->item(row,1)->text());
    QString str;
    QString strTmp = "";
    //TAlarmEventStruct protection = ProtectionEventList.at(ProtectionEvent->reports->item(row,0)->text().toInt());
    TAlarmEventStruct protection = ProtectionEventList.at(relaynumber);

    for(int i = 0 ; i < protection.nSection ; i++)
    {
        //str += "\r\n";

        TRelayEventHead event = protection.TAlarmEvent;
        if (currentLanguage == CN)
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }
        else
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                strTmp =loadQStringDateFromGBK( g_dbTranslator.GetReTr(event.nINF));
            }
        }
        if(true == strTmp.isEmpty())
        {
            strTmp = QString("Inf:")+QString::number(event.nINF);
        }
        if(false == strTmp.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";

        strTmp = GetTimeFormData(event.stTime);
        str += tr("Time :")+strTmp + "\r\n";
        strTmp = "";


        WORD  wFDIndex;         //故障电量索引
        float fFDdata;          //故障电量数值
        for(int j = 0; j < event.FD_Num; j ++)
        {
            //处理故障电量
            DWORD dwTemp;
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;


            char* str = (char*)&fFDdata;
            dwTemp =MAKELONG(MAKEWORD(str[0],str[1]),MAKEWORD(str[2],str[3]));
            if(isKF13Device(strCurrentDeviceName))
            {
                T130_RM_Disp rmDisp;
                rmDisp = GetFDFormIndex(wFDIndex);
                if(0x55 == rmDisp.wRsv[0])
                {
                    strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
                }
                else
                {
                    strTmp += loadQStringDateFromGBK(rmDisp.strSymbol) + "=";
                    strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                    strTmp += loadQStringDateFromGBK(rmDisp.strUnit) + " ";
                }
            }

        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";

        //str += "\r\n";  //分报告用空行隔开
    }

    ProtectionEvent->information->setPlainText(str);
    ////                tr("I>>Pickup\r\nTime:2017-07-03 16:42:25:518\r\n\r\nI>>Trip\r\nTime:2017-07-03 16:42:25:518\r\nUF=0.00V IF = 7255.75A"));


}


void KeyviaReportsWidget::initOperationData()
{
    wOperationMaxCount = 10;       //一次读取的个数
    wOperationCurrentNo = 0;       //当前的报告数
    OperateRecList.clear();        //数据缓存列表
    isOperationStartFlush = false;      //读取数据标识
    //初始化时钟
    pOperationTimer = new QTimer(this);

    connect(pOperationTimer, SIGNAL(timeout()), this, SLOT(timeOutOperate()));
    connect(operation->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanoperatedata()));
    connect(operation->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshoperatedata()));
    connect(operation->pBtnRun,SIGNAL(clicked()),this,SLOT(runoperatedata()));
    connect(operation->pBtnStop,SIGNAL(clicked()),this,SLOT(stopoperatedata()));
    connect(operation,SIGNAL(FreshDate()),this,SLOT(runoperatedata()));
    connect(operation,SIGNAL(StopDate()),this,SLOT(stopoperatedata()));
    connect(operation->reports,SIGNAL(cellClicked(int,int)),this,SLOT(showOperateFDreport()));

}
void KeyviaReportsWidget::timeOutOperate()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_OPERATOREVENT;

    message.data[0] = LOBYTE(wOperationCurrentNo);
    message.data[1] = HIBYTE(wOperationCurrentNo);
    message.data[2] = LOBYTE(wOperationMaxCount);
    message.data[3] = HIBYTE(wOperationMaxCount);
    emit sendReportMessage(message);
}
void KeyviaReportsWidget::refreshoperatedata()
{
    if (isConnectedToService ==true)
    {
        isOperationStartFlush = true;
        wOperationCurrentNo = 0;
        //tripReport->reports->clear();
        operation->informationGBox->setTitle("");
        operation->information->clear();
        operation->reports->setRowCount(0);
        OperateRecList.clear();
        startTimer(pOperationTimer,0);
    }else if (isConnectedToService ==false)
    {
    }
}
void KeyviaReportsWidget::runoperatedata()
{
    if(0 == wOperationCurrentNo)
    {
        refreshoperatedata();
        return;
    }
    if(!pProtectionTimer->isActive())
    {
        startTimer(pOperationTimer,0);
    }
    isOperationStartFlush = true;
}
void KeyviaReportsWidget::stopoperatedata()
{
    if(pOperationTimer->isActive())
    {
        pOperationTimer->stop();
    }
    isOperationStartFlush = false;
}
void KeyviaReportsWidget::cleanoperatedata()
{

    //stopoperatedata();
    bool bRun = pOperationTimer->isActive();
    if (bRun)
    {
        stopTimer(pOperationTimer);
        isOperationStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        operation->informationGBox->setTitle("");
        operation->information->clear();
        operation->reports->setRowCount(0);
        OperateRecList.clear();
        startTimer(pOperationTimer,0);
    }
    else
    {
        isOperationStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        operation->informationGBox->setTitle("");
        operation->information->clear();
        operation->reports->setRowCount(0);
        OperateRecList.clear();
    }

}
void KeyviaReportsWidget::showOperateFDreport()
{
    int relaynumber = operation->reports->currentRow();
    //int relaynumber = row;
    if(OperateRecList.length() < relaynumber)
        return;
    /*if(NULL != operation->reports->item(relaynumber,1))
        operation->informationGBox->setTitle(operation->reports->item(relaynumber,1)->text());
    else */if(NULL != operation->reports->cellWidget(relaynumber,1))
        operation->informationGBox->setTitle(
                ((KeyviaLabel *)(operation->reports->cellWidget(relaynumber,1)) )->text());
    else operation->informationGBox->setTitle("");
    //operation->informationGBox->setTitle(operation->reports->item(row,1)->text());
    QString str;
    QString strTmp = "";
    OperateRecord event = OperateRecList.at(relaynumber);


    strTmp =OperationEventName(event.nClass);

    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";
    strTmp = "";

    strTmp = GetTimeFormData(event.absTime);
    str += tr("Time :")+strTmp + "\r\n";
    strTmp = "";


    strTmp = OperateOperator(event.dwOperator,event.nClass);
    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";

    strTmp = OperateValue(event.dwValue,event.nClass);
    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";

    strTmp = OperateAttr(event.dwAttr,event.nClass);
    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";

    operation->information->setPlainText(str);
    ////                tr("I>>Pickup\r\nTime:2017-07-03 16:42:25:518\r\n\r\nI>>Trip\r\nTime:2017-07-03 16:42:25:518\r\nUF=0.00V IF = 7255.75A"));


}


void KeyviaReportsWidget::initSOEData()
{

    SOE_filter1 = 0;
    SOE_filter2 = 50;
    wSOEMaxCount = 10;       //一次读取的个数
    wSOECurrentNo = 0;       //当前的报告数
    SOEList.clear();        //数据缓存列表
    isSOEStartFlush = false;      //读取数据标识
    //初始化时钟
    pSOETimer = new QTimer(this);

    connect(pSOETimer, SIGNAL(timeout()), this, SLOT(timeOutSOE()));
    connect(soe->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanSOEdata()));
    connect(soe->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshSOEdata()));
    connect(soe->pBtnRun,SIGNAL(clicked()),this,SLOT(runSOEdata()));
    connect(soe->pBtnStop,SIGNAL(clicked()),this,SLOT(stopSOEdata()));
    connect(soe,SIGNAL(FreshDate()),this,SLOT(runSOEdata()));
    connect(soe,SIGNAL(StopDate()),this,SLOT(stopSOEdata()));
    //connect(soe->reports,SIGNAL(cellClicked(int,int)),this,SLOT(showSOEFDreport(int)));

    //connect(this,SIGNAL(test(int)),soe,SLOT(show_currentRowCount(int)));
    //disconnect(soe->reports,SIGNAL(currentRowCount(int)),soe,SLOT(show_currentRowCount(int)));

}
void KeyviaReportsWidget::timeOutSOE()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SOE;

    message.data[0] = LOBYTE(wSOECurrentNo);
    message.data[1] = HIBYTE(wSOECurrentNo);
    message.data[2] = LOBYTE(wSOEMaxCount);
    message.data[3] = HIBYTE(wSOEMaxCount);
    emit sendReportMessage(message);
}
void KeyviaReportsWidget::refreshSOEdata()
{
    if (isConnectedToService ==true)
    {
        isSOEStartFlush = true;
        wSOECurrentNo = 0;
        //tripReport->reports->clear();
        soe->informationGBox->setTitle("");
        soe->information->clear();
        soe->reports->setRowCount(0);
        SOEList.clear();
        startTimer(pSOETimer,0);
    }else if (isConnectedToService ==false)
    {
    }
}
void KeyviaReportsWidget::runSOEdata()
{
    if(0 == wSOECurrentNo)
    {
        refreshSOEdata();
        return;
    }
    if(!pSOETimer->isActive())
    {
        startTimer(pSOETimer,0);
    }
    isSOEStartFlush = true;
}
void KeyviaReportsWidget::stopSOEdata()
{
    if(pSOETimer->isActive())
    {
        pSOETimer->stop();
    }
    isSOEStartFlush = false;
}
void KeyviaReportsWidget::cleanSOEdata()
{

    //stopSOEdata();
    bool bRun = pSOETimer->isActive();
    if (bRun)
    {
        stopTimer(pSOETimer);
        isSOEStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        soe->informationGBox->setTitle("");
        soe->information->clear();
        soe->reports->setRowCount(0);
        startTimer(pSOETimer,0);
    }
    else
    {
        isSOEStartFlush = true;
        //wTripReportCurrentNo = 0;
        //tripReport->reports->clear();
        soe->informationGBox->setTitle("");
        soe->information->clear();
        soe->reports->setRowCount(0);
    }


}
void KeyviaReportsWidget::ShowSOELine(int iNo)
{

}
void KeyviaReportsWidget::ShowSOENewLine()
{

}

void KeyviaReportsWidget::initHMIData()
{
    wHMIRowCount = 0;       //当前的报告数

    //hmievent->pBtnRefresh->setVisible(true);
    //hmievent->pBtnClean->setVisible(false);
    //hmievent->pBtnStop->setHidden(true);
    //hmievent->pBtnRefresh->setText(tr("Refresh"));

 /*   connect(hmievent->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanSOEdata()));
    connect(hmievent->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshSOEdata()));
    connect(hmievent->pBtnStop,SIGNAL(clicked()),this,SLOT(stopSOEdata()));*/
    connect(hmievent->reports,SIGNAL(cellClicked(int,int)),this,SLOT(showHMIFDreport()));

}
void KeyviaReportsWidget::timeOutHMI()
{

}
void KeyviaReportsWidget::refreshHMIdata()
{

}
void KeyviaReportsWidget::runHMIdata()
{
}
void KeyviaReportsWidget::stopHMIdata()
{

}
void KeyviaReportsWidget::cleanHMIdata()
{

}
void KeyviaReportsWidget::showHMIFDreport()
{
    int relaynumber = hmievent->reports->currentRow();
    //int relaynumber = row;
    if(HMIlist.length() < relaynumber)
        return;
    /*if(NULL != hmievent->reports->item(relaynumber,1))
        hmievent->informationGBox->setTitle(hmievent->reports->item(relaynumber,1)->text());
    else */if(NULL != hmievent->reports->cellWidget(relaynumber,1))
        hmievent->informationGBox->setTitle(
                ((KeyviaLabel *)(hmievent->reports->cellWidget(relaynumber,1)) )->text());
    else hmievent->informationGBox->setTitle("");
    //hmievent->informationGBox->setTitle(hmievent->reports->item(row,1)->text());
    QString str;
    QString strTmp = "";
    str = HMIlist.at(relaynumber);



    hmievent->information->setPlainText(str);
    ////                tr("I>>Pickup\r\nTime:2017-07-03 16:42:25:518\r\n\r\nI>>Trip\r\nTime:2017-07-03 16:42:25:518\r\nUF=0.00V IF = 7255.75A"));


}

void KeyviaReportsWidget::initWaveData()
{
    disturbance->pBtnRun->setVisible(false);
    disturbance->pBtnStop->setVisible(false);
    disturbance->pBtnFreshStop->setVisible(false);
    disturbance->pBtnRefresh->setVisible(true);
    disturbance->pBtnRefresh->setText(tr("Fresh"));
    disconnect(disturbance->pBtnRefresh,SIGNAL(clicked()),disturbance,SLOT(on_pBtnRefresh_clicked()));
    connect(disturbance->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanWavedata()));
    connect(disturbance->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshWavedata()));


}
void KeyviaReportsWidget::refreshWavedata()
{
    emit setTransmitThreadStatus(true);
    TFileTransmitMessage fileParam;
    fileName = "DistList.ind";

    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());

    fileParam.isDownload = false;

    startUploadFile(fileParam);
    //disturbance->pBtnRefresh->setDisabled(true);
}
void KeyviaReportsWidget::cleanWavedata()
{
    //SOE->informationGBox->setTitle("Detail");
    //SOE->information->clear();
    disturbance->reports->setRowCount(0);
    //SOEList.clear();

}
void KeyviaReportsWidget::pBtnsWaveCheckClicked()
{
    for(int i = 0 ; i <  disturbance->reports->rowCount(); i++)
    {
        if(( QPushButton * )sender() == ( QPushButton * )(disturbance->reports->cellWidget(i,2)))
        {
//            TRXMessage message;
//            message.type = 0;
//            message.id = ID_TESTTC;

//            message.data[0] = 1;
//            message.data[1] = LOBYTE((WORD)i);
//            message.data[2] = HIBYTE((WORD)i);

//            WORD wTime = BOTable->item(i,2)->text().toUShort();
//            message.data[3] = LOBYTE(wTime);
//            message.data[4] = HIBYTE(wTime);

//            emit sendMenusTestMessage(message);
            //((QPushButton * )(disturbance->reports->cellWidget(i,2)))->setText(tr("Checked"));
        }
    }

}

void KeyviaReportsWidget::finishUploadFile(bool ok)
{
    if (true == ok)
    {
        BYTE *pData = uploadFileData;
        char name[32];
        memcpy(name, uploadFileData, 32);
        QString strName =  QString(QLatin1String(name));

        DWORD dwLength = MAKEDWORD(MAKEWORD(pData[32],pData[33]), MAKEWORD(pData[34], pData[35]));

        QFile file(QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH + "/" +strName);
        if(true == file.open(QIODevice::ReadWrite))
        {
            file.resize(0);
            file.write((char *)pData+36, dwLength);
            file.close();

            if (fileName == "DistList.ind")
            {

                loadWaveList();
                //ui->labelNote->setText(tr("Upload successfully."));
            }
        }
        else
        {
            //ui->pushButtonAdd->setEnabled(true);
            //ui->progressBar->reset();
            //ui->labelNote->setText(fileName + tr("Upload failed"));
        }
    }
    else
    {
        emit setTransmitThreadStatus(false);
        //ui->pushButtonAdd->setEnabled(true);
        //ui->progressBar->setRange(0, 10);
        //ui->progressBar->reset();
        //ui->labelNote->setText(fileName + tr("Upload failed."));
    }
}
void KeyviaReportsWidget::loadWaveList()
{
    QString name =  QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH + "/DistList.ind";
    disturbance->reports->setRowCount(0);

    BYTE *pData =indFileData;
    QFile file(name);
    if(true == file.open(QIODevice::ReadWrite))
    {
        DWORD dwLen = file.size();
        file.seek(0);
        file.read((char *)indFileData, dwLen);
        file.close();

        WORD wFileCount = MAKEWORD(pData[3],pData[2]);
        WORD wStartIndex = MAKEWORD(pData[5],pData[4]);
        WORD wNextIndex = MAKEWORD(pData[7],pData[6]);
        WORD wOffset = 16;
        char cFileName[32];
        char cIndex[7];
        memset(cIndex,0,7);
        QString strFileName;
        QString strIndex;

        QTableWidgetItem * item;
        QPushButton *pBtnWave;
        if(wStartIndex<=wNextIndex)
        {

            for(int i = wStartIndex; i < (wNextIndex-wStartIndex); i++)
            {
                memcpy(cFileName, pData+wOffset+(i+wStartIndex)*32+6, 26);
                //strFileName = QString("%1) %2").arg(i+1).arg(cFileName);
                strFileName = QString("%1").arg(cFileName);

                disturbance->reports->insertRow(0);
                KeyviaLabel *index = new KeyviaLabel(this);
                index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
                disturbance->reports->setCellWidget(0, 0, index);
                //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
                connect(index,SIGNAL(clicked()),disturbance->reports,SLOT(myselectRow()));

                //文字过长
                KeyviaLabel *name = new KeyviaLabel(this);
                name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
                name->setText(strFileName);
                disturbance->reports->setCellWidget(0, 1, name);
                connect(name,SIGNAL(clicked()),disturbance->reports,SLOT(myselectRow()));
                connect(index,SIGNAL(clicked()),name,SLOT(startscroll()));


                pBtnWave = new QPushButton(this);
                pBtnWave->setText(tr("View"));
                disturbance->reports->setCellWidget(0,2,pBtnWave);
                connect(pBtnWave,SIGNAL(clicked()),this,SLOT(pBtnsWaveCheckClicked()));
                connect(name,SIGNAL(clicked()),disturbance->reports,SLOT(myselectRow()));
                //ui->listWidgetRemote->addItem(strFileName);
            }
        }else
        {
            for(int i = wStartIndex; i <wFileCount; i++)
            {
                memcpy(cFileName, pData+wOffset+i*32+6, 26);
                //strFileName = QString("%1) %2").arg(i+1).arg(cFileName);
                strFileName = QString("%1").arg(cFileName);

                disturbance->reports->insertRow(0);
                KeyviaLabel *index = new KeyviaLabel(this);
                index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
                disturbance->reports->setCellWidget(0, 0, index);
                //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
                connect(index,SIGNAL(clicked()),disturbance->reports,SLOT(myselectRow()));

                //文字过长
                KeyviaLabel *name = new KeyviaLabel(this);
                name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
                name->setText(strFileName);
                disturbance->reports->setCellWidget(0, 1, name);
                connect(name,SIGNAL(clicked()),disturbance->reports,SLOT(myselectRow()));
                connect(index,SIGNAL(clicked()),name,SLOT(startscroll()));


                pBtnWave = new QPushButton(this);
                pBtnWave->setText(tr("View"));
                disturbance->reports->setCellWidget(0,2,pBtnWave);
                connect(pBtnWave,SIGNAL(clicked()),this,SLOT(pBtnsWaveCheckClicked()));
                connect(name,SIGNAL(clicked()),disturbance->reports,SLOT(myselectRow()));
            }
            for(int i = 0; i <wNextIndex; i++)
            {
                memcpy(cFileName, pData+wOffset+i*32+6, 26);
                //strFileName = QString("%1) %2").arg(i+1).arg(cFileName);
                strFileName = QString("%1").arg(cFileName);

                disturbance->reports->insertRow(0);
                KeyviaLabel *index = new KeyviaLabel(this);
                index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
                disturbance->reports->setCellWidget(0, 0, index);
                //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
                connect(index,SIGNAL(clicked()),disturbance->reports,SLOT(myselectRow()));

                //文字过长
                KeyviaLabel *name = new KeyviaLabel(this);
                name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
                name->setText(strFileName);
                disturbance->reports->setCellWidget(0, 1, name);
                connect(name,SIGNAL(clicked()),disturbance->reports,SLOT(myselectRow()));
                connect(index,SIGNAL(clicked()),name,SLOT(startscroll()));


                pBtnWave = new QPushButton(this);
                pBtnWave->setText(tr("View"));
                disturbance->reports->setCellWidget(0,2,pBtnWave);
                connect(pBtnWave,SIGNAL(clicked()),this,SLOT(pBtnsWaveCheckClicked()));
                connect(name,SIGNAL(clicked()),disturbance->reports,SLOT(myselectRow()));
            }
        }
        //显示为倒叙，最新收到的显示为1
        int length = disturbance->reports->rowCount();
        for(int i = 0 ; i < length ; i++)
            ((KeyviaLabel *)(disturbance->reports->cellWidget(i,0)))->setText(QString::number(i+1));
    }
}

void KeyviaReportsWidget::initTripCountData()
{
/********************************************
/* 1   （Relay Trip Counter）保护动作跳闸次数（2字节）
/* 2   （Static Trip Counter）大电流保护动作跳闸次数（2字节）
/* 3   （CB Trip Counter）断路器跳闸次数（2字节）
/* 4   （Forward IOP Trip Counter）正向瞬时过流动作次数（2字节）
/* 5   （Reverse IOP Trip Counter）负向瞬时过流动作次数（2字节）
/* 6   （Forward OCP Trip Counter）正向延时过流动作次数（2字节）
/* 7   （Reverse OCP Trip Counter）负向延时过流动作次数（2字节）
/* 8   （ Forward ROR(INS) Trip Counter）正向增量INS保护动作次数（2字节）
/* 9   （ Forward ROR(DEL) Trip Counter）正向增量DEL保护动作次数（2字节）
/* 10   （ Reverse ROR(INS) Trip Counter）负向增量INS保护动作次数（2字节）
/* 11   （ Reverse ROR(DEL) Trip Counter）负向增量DEL保护动作次数（2字节）
/* 12   （ Thermal Overload Trip Counter）热过负荷动作次数（2字节）
/* 13   （ Undervoltage Trip Counter）低压保护动作次数（2字节）
/* 14   （ Overvoltage Trip Counter）过压保护动作次数（2字节）
/* 15   （ Cable 1 Trip Counter）绝缘电缆1动作次数（2字节）
/* 16   （ Cable 2 Trip Counter）绝缘电缆2动作次数（2字节）
/* 17   （ Forward Rectifier 1 Trip Counter）正向整流1动作次数（2字节）
/* 18   （ Reverse Rectifier 1 Trip Counter）负向整流1动作次数（2字节）
/* 19   （ Forward Rectifier 2 Trip Counter）正向整流2动作次数（2字节）
/* 20   （ Reverse Rectifier 2 Trip Counter）负向整流2动作次数（2字节）
/* 21   （ Touch Voltage 1 Trip Counter）框架过压1动作次数（2字节）
/* 22   （ Touch Voltage 2 Trip Counter）框架过压2动作次数（2字节）
/* 23   （ Frame Leakage Current 1 Trip Counter）框架泄露电流1动作次数（2字节）
/* 24   （ Frame Leakage Current2 Trip Counter）框架泄露电流2动作次数（2字节）
/*     备用（8字节）
*********************************************************************/
    for(int i = 0 ; i < TRIP_COUNT_ROW_COUNT ; i++)
    {
        wTripCounts[i] = -1;
    }
    QStringList tripcountName;
    tripcountName<<tr("Relay") << tr("Static") << tr("CB") << tr("Forward IOP") << tr("Reverse IOP")
                      <<tr("Forward OCP") << tr("Reverse OCP") << tr("Forward ROR(INS)") << tr("Forward ROR(DEL)") << tr("Reverse ROR(INS)")
                        <<tr("Reverse ROR(DEL)") << tr("Thermal Overload") << tr("Undervoltage") << tr("Overvoltage") << tr("Cable 1")
                          <<tr("Cable 2") << tr("Forward Rectifier 1") << tr("Reverse Rectifier 1") << tr("Forward Rectifier 2") << tr("Reverse Rectifier 2")
                            <<tr("Touch Voltage 1") << tr("Touch Voltage 2") << tr("Frame Leakage Current 1") << tr("Frame Leakage Current 2");

    for(int i = 0 ; i < TRIP_COUNT_ROW_COUNT ; i++)
    {
        QTableWidgetItem *index = new QTableWidgetItem();
        //index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        index->setText(QString::number(i+1));
        tripcount->reports->setItem(i, 0, index);


        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(tripcountName[i]);
        tripcount->reports->setCellWidget(i, 1, name);
        connect(name,SIGNAL(clicked()),tripcount->reports,SLOT(myselectRow()));

        QPushButton *pbtnClearTripCount = new QPushButton(this);
        pbtnClearTripCount->setText(tr("Clear"));
        tripcount->reports->setCellWidget(i, 3, pbtnClearTripCount);
        connect(pbtnClearTripCount,SIGNAL(clicked()),operation->reports,SLOT(myselectRow()));
        connect(pbtnClearTripCount,SIGNAL(clicked()),operation->reports,SLOT(pbtnClearTripCountClickd()));

        QTimer::singleShot(100, this, SLOT(timeOutTC()));
    }
//    wTCRelayTripData = 0;
//    wTCCBTripData = 0;
//    wTCHighCurrentTripData = 0;
//    wTCCurrentClearID = 0;
//    connect(tripcount->pBtnCBTrip,SIGNAL(clicked()),this,SLOT(TCCBTripClear()));
//    connect(tripcount->pBtnHighCurrentTrip,SIGNAL(clicked()),this,SLOT(TCHCTripClear()));
//    connect(tripcount->pBtnRelayTrip,SIGNAL(clicked()),this,SLOT(TCRelayTripClear()));
//    QTimer::singleShot(100, this, SLOT(timeOutTC()));
}
void KeyviaReportsWidget::pbtnClearTripCountClickd()
{
    if (strCurrentDeviceName == ("KF1300"))
    {

        int currentclearRow = -1;
        for(int i = 0 ; i < operation->reports->rowCount(); i++)
        {

                if(( QPushButton * )sender() == ( QPushButton * )(operation->reports->cellWidget(i,3)))
                {
                    operation->reports->selectRow(i);
                    currentclearRow = i;
                }
        }


            TRXMessage message;
            message.type = 0;
            message.id = ID_TRIPCOUNTCLEAR;
            for(int i = 0 ; i < TRIP_COUNT_ROW_COUNT ; i++)
            {

                message.data[i*2 ] = LOBYTE(wTripCounts[i]);
                message.data[i*2 +1] = HIBYTE(wTripCounts[i]);
            }

            message.data[currentclearRow*2 ] = LOBYTE(0);
            message.data[currentclearRow*2 +1] = HIBYTE(0);

            emit sendReportMessage(message);
            QTimer::singleShot(1000, this, SLOT(timeOutTC()));

    }
}
void KeyviaReportsWidget::TCRelayTripClear()
{
    if (strCurrentDeviceName == ("KF1300"))
    {

            wTCCurrentClearID = 1;

            TRXMessage message;
            message.type = 0;
            message.id = ID_TRIPCOUNTCLEAR;
            message.data[0] = LOBYTE(0);
            message.data[1] = HIBYTE(0);
            message.data[2] = LOBYTE(wTCHighCurrentTripData);
            message.data[3] = HIBYTE(wTCHighCurrentTripData);
            message.data[4] = LOBYTE(wTCCBTripData);
            message.data[5] = HIBYTE(wTCCBTripData);
            emit sendReportMessage(message);
            QTimer::singleShot(1000, this, SLOT(timeOutTC()));

    }
}
void KeyviaReportsWidget::TCCBTripClear()
{
    if (strCurrentDeviceName == ("KF1300"))
    {

            wTCCurrentClearID = 1;

            TRXMessage message;
            message.type = 0;
            message.id = ID_TRIPCOUNTCLEAR;
            message.data[0] = LOBYTE(wTCRelayTripData);
            message.data[1] = HIBYTE(wTCRelayTripData);
            message.data[2] = LOBYTE(wTCHighCurrentTripData);
            message.data[3] = HIBYTE(wTCHighCurrentTripData);
            message.data[4] = LOBYTE(0);
            message.data[5] = HIBYTE(0);
            emit sendReportMessage(message);
            QTimer::singleShot(1000, this, SLOT(timeOutTC()));

    }

}
void KeyviaReportsWidget::TCHCTripClear()
{
    if (strCurrentDeviceName == ("KF1300"))
    {

            wTCCurrentClearID = 1;

            TRXMessage message;
            message.type = 0;
            message.id = ID_TRIPCOUNTCLEAR;
            message.data[0] = LOBYTE(wTCRelayTripData);
            message.data[1] = HIBYTE(wTCRelayTripData);
            message.data[2] = LOBYTE(0);
            message.data[3] = HIBYTE(0);
            message.data[4] = LOBYTE(wTCCBTripData);
            message.data[5] = HIBYTE(wTCCBTripData);
            emit sendReportMessage(message);
            QTimer::singleShot(1000, this, SLOT(timeOutTC()));

    }

}
void KeyviaReportsWidget::timeOutTC()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_TRIPCOUNT;

    emit sendReportMessage(message);
}
void KeyviaReportsWidget::receiveReportMessage(TRXMessage message)
{
    if(message.id == ID_TRIPREPORT)
    {
        if(isTripStartFlush == false)
            return;
        TRelayEventStruct tripEvent;
        QTableWidgetItem *item;
        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);
        WORD wSubReportCount = MAKEWORD(data[17],data[18]);

        //状态有效
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        //报告位置不正确
        if((wStart != wTripReportCurrentNo))
        {
            startTimer(pTripTimer,1);
            return;
        }
        stopTimer(pTripTimer);
        if(wCount == 0)
        {
            startTimer(pTripTimer,1);
            return;
        }

        WORD  wInf;             //inf号
        WORD  wStatus;          //状态。1：动作产生；0：动作复归
        WORD  wFDCount;         //故障电量个数
        TAbsTime tAbsTime;

        WORD  wFDIndex;         //故障电量索引
        float fFDdata;          //故障电量数值

        //依次读取分报告
        for(int i = 0; i < wSubReportCount; i++)//wReportCount代表分报告个数
        {
            wInf       = MAKEWORD(data[wDataOffset+19],data[wDataOffset+20]);
            wStatus    = MAKEWORD(data[wDataOffset+21],data[wDataOffset+22]);
            wFDCount   = MAKEWORD(data[wDataOffset+23],data[wDataOffset+24]);

            WORD wLoLo   = MAKEWORD(data[wDataOffset+25],data[wDataOffset+26]);
            WORD wLoHi   = MAKEWORD(data[wDataOffset+27],data[wDataOffset+28]);
            tAbsTime.Hi   = MAKEWORD(data[wDataOffset+29],data[wDataOffset+30]);
            tAbsTime.Lo  =  MAKEDWORD(wLoLo,wLoHi);

            TRelayEventHead relayeventhead;  //故障结构
            relayeventhead.nINF = wInf;
            relayeventhead.bStatus = wStatus;
            relayeventhead.FD_Num = wFDCount; //故障电量格式
            relayeventhead.stTime = tAbsTime; //时间


            //strTmp = GetTimeStringFormData(data.data() + wDataOffset+25, 6);

            //strTmp.clear();
            //分报告中的故障电量列表
            for(int j = 0; j < wFDCount; j++)
            {
                //处理故障电量
                DWORD dwTemp;
                wFDIndex=MAKEWORD(data[wDataOffset+j*6+31],data[wDataOffset+j*6+32]);
                dwTemp=MAKEDWORD(MAKEWORD(data[wDataOffset+j*6+33],data[wDataOffset+j*6+34]), MAKEWORD(data[wDataOffset+j*6+35],data[wDataOffset+j*6+36]));
                fFDdata =*(float*)&dwTemp;
                relayeventhead.FD_vector[j].nFDIndex = wFDIndex; //故障电量索引
                relayeventhead.FD_vector[j].fFDdata = fFDdata;   //故障电量数值
            }
            tripEvent.RelayEventVect.append(relayeventhead);    //添加故障结构
            wDataOffset += (12+wFDCount*6);
        }
        tripEvent.nSection = wSubReportCount; //分报告数
        //zjm 18.4.4倒叙存储，最新的存放在0位置
        //RelayEventList.append(tripEvent);
        RelayEventList.insert(0,tripEvent);



        //显示数据
        //行号
        tripReport->reports->insertRow(0);
        KeyviaLabel *index = new KeyviaLabel(this);
        index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        tripReport->reports->setCellWidget(0, 0, index);
        //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
        connect(index,SIGNAL(clicked()),tripReport->reports,SLOT(myselectRow()));


        //显示为倒叙，最新收到的显示为1
        int length = tripReport->reports->rowCount();
        for(int i = 0 ; i < length ; i++)
            ((KeyviaLabel *)(tripReport->reports->cellWidget(i,0)))->setText(QString::number(i+1));


        if (currentLanguage == CN)
        {
            strTmp =QString( GetRENameFormInf(wInf));
        }
        else
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                strTmp =loadQStringDateFromGBK( g_dbTranslator.GetReTr(wInf));
            }
        }

        if(true == strTmp.isEmpty())
        {
            strTmp = QString("Inf:")+QString::number(wInf);
        }
        //文字过长
        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(strTmp);
        tripReport->reports->setCellWidget(0, 1, name);
        connect(name,SIGNAL(clicked()),tripReport->reports,SLOT(myselectRow()));
        connect(name,SIGNAL(clicked()),this,SLOT(showTripFDreport()));
        connect(name,SIGNAL(clicked()),tripReport,SLOT(show_detail_full_page()));
        connect(index,SIGNAL(clicked()),name,SLOT(startscroll()));
        connect(index,SIGNAL(clicked()),this,SLOT(showTripFDreport()));


        //item = new QTableWidgetItem(strTmp);
        //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //tripReport->reports->setItem(0, 1, item);

        //载入时间列
        strTmp = GetTimeFormData(tAbsTime);
        //文字过长
        KeyviaLabel *time = new KeyviaLabel(this);
        time->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        time->setText(strTmp);
        tripReport->reports->setCellWidget(0, 2, time);
        connect(time,SIGNAL(clicked()),tripReport->reports,SLOT(myselectRow()));
        connect(time,SIGNAL(clicked()),this,SLOT(showTripFDreport()));

        //item = new QTableWidgetItem(strTmp);
        //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //tripReport->reports->setItem(0, 2, item);
        //存储完成
        wTripReportCurrentNo++;


        //开启定时器，读取下一项报告
        if(wCount == 0)
        {
            startTimer(pTripTimer,1);
            return;
        }
        startTimer(pTripTimer,0);
    }
    else if(message.id == ID_ALARMREPORT)
    {
        stopTimer(pAlarmTimer);
        if(isAlarmStartFlush == false)
            return;
        TAlarmEventStruct alarmEvent;
        QTableWidgetItem *item;
        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);
        //WORD wSubReportCount = MAKEWORD(data[17],data[18]);

        //状态有效
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        //报告位置不正确
        if((wStart != wAlarmReportCurrentNo))
        {
            startTimer(pAlarmTimer,1);
            return;
        }
        if(wCount == 0)
        {
            startTimer(pAlarmTimer,1);
            return;
        }

        WORD  wInf;             //inf号
        WORD  wStatus;          //状态。1：动作产生；0：动作复归
        WORD  wFDCount;         //故障电量个数
        TAbsTime tAbsTime;

        WORD  wFDIndex;         //故障电量索引
        float fFDdata;          //故障电量数值

        //依次读取分报告
        for(int i = 0; i < wCount; i++)//wReportCount代表分报告个数
        {
            wInf       = MAKEWORD(data[wDataOffset+17],data[wDataOffset+18]);
            wStatus    = MAKEWORD(data[wDataOffset+19],data[wDataOffset+20]);
            wFDCount   = MAKEWORD(data[wDataOffset+21],data[wDataOffset+22]);

            WORD wLoLo   = MAKEWORD(data[wDataOffset+23],data[wDataOffset+24]);
            WORD wLoHi   = MAKEWORD(data[wDataOffset+25],data[wDataOffset+26]);
            tAbsTime.Hi   = MAKEWORD(data[wDataOffset+27],data[wDataOffset+28]);
            tAbsTime.Lo  =  MAKEDWORD(wLoLo,wLoHi);

            TRelayEventHead relayeventhead;  //故障结构
            relayeventhead.nINF = wInf;
            relayeventhead.bStatus = wStatus;
            relayeventhead.FD_Num = wFDCount; //故障电量格式
            relayeventhead.stTime = tAbsTime; //时间


            //strTmp = GetTimeStringFormData(data.data() + wDataOffset+25, 6);

            //strTmp.clear();
            //故障电量列表
            for(int j = 0; j < wFDCount; j++)
            {
                //处理故障电量
                DWORD dwTemp;
                wFDIndex=MAKEWORD(data[wDataOffset+j*6+29],data[wDataOffset+j*6+30]);
                dwTemp=MAKEDWORD(MAKEWORD(data[wDataOffset+j*6+31],data[wDataOffset+j*6+32]), MAKEWORD(data[wDataOffset+j*6+33],data[wDataOffset+j*6+34]));
                fFDdata =*(float*)&dwTemp;
                relayeventhead.FD_vector[j].nFDIndex = wFDIndex; //故障电量索引
                relayeventhead.FD_vector[j].fFDdata = fFDdata;   //故障电量数值
            }
            alarmEvent.TAlarmEvent = relayeventhead;    //添加故障结构
            wDataOffset += (12+wFDCount*6);

            alarmEvent.nSection = 1; //分报告数

            //zjm 18.4.8 倒叙显示
            AlarmEventList.insert(0,alarmEvent);



            //显示数据
            //行号
            alarmReport->reports->insertRow(0);
            KeyviaLabel *index = new KeyviaLabel(this);
            index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            alarmReport->reports->setCellWidget(0, 0, index);
            //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
            connect(index,SIGNAL(clicked()),alarmReport->reports,SLOT(myselectRow()));

            //显示为倒叙，最新收到的显示为1
            int length = alarmReport->reports->rowCount();
            for(int i = 0 ; i < length ; i++)
                ((KeyviaLabel *)(alarmReport->reports->cellWidget(i,0)))->setText(QString::number(i+1));


            if (currentLanguage == CN)
            {
                strTmp =QString( GetRENameFormInf(wInf));
            }
            else
            {
                if (g_dbTranslator.m_bIsDBTransOk == true)
                {
                    strTmp =loadQStringDateFromGBK( g_dbTranslator.GetReTr(wInf));
                }
            }

            if(true == strTmp.isEmpty())
            {
                strTmp = QString("Inf:")+QString::number(wInf);
            }
            KeyviaLabel *name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(strTmp);
            alarmReport->reports->setCellWidget(0, 1, name);
            connect(name,SIGNAL(clicked()),alarmReport->reports,SLOT(myselectRow()));
            connect(name,SIGNAL(clicked()),this,SLOT(showAlarmFDreport()));
            connect(name,SIGNAL(clicked()),alarmReport,SLOT(show_detail_full_page()));
            connect(index,SIGNAL(clicked()),name,SLOT(startscroll()));
            connect(index,SIGNAL(clicked()),this,SLOT(showAlarmFDreport()));

            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);
            //文字过长
            KeyviaLabel *time = new KeyviaLabel(this);
            time->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            time->setText(strTmp);
            alarmReport->reports->setCellWidget(0, 2, time);
            connect(time,SIGNAL(clicked()),alarmReport->reports,SLOT(myselectRow()));
            connect(time,SIGNAL(clicked()),this,SLOT(showAlarmFDreport()));

            //存储完成
            wAlarmReportCurrentNo++;
        }

        //开启定时器，读取下一项报告
        if(wCount == 0)
        {
            startTimer(pAlarmTimer,1);
            return;
        }
        startTimer(pAlarmTimer,0);
    }
    else if(message.id == ID_PROTECTEVENT)
    {
        stopTimer(pProtectionTimer);
        if(isProtectionStartFlush == false)
            return;
        TAlarmEventStruct protectionEvent;
        QTableWidgetItem *item;
        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);
        //WORD wSubReportCount = MAKEWORD(data[17],data[18]);

        //状态有效
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        //报告位置不正确
        if((wStart != wProtectionReportCurrentNo))
        {
            startTimer(pProtectionTimer,1);
            return;
        }
        if(wCount == 0)
        {
            startTimer(pProtectionTimer,1);
            return;
        }

        WORD  wInf;             //inf号
        WORD  wStatus;          //状态。1：动作产生；0：动作复归
        WORD  wFDCount;         //故障电量个数
        TAbsTime tAbsTime;

        WORD  wFDIndex;         //故障电量索引
        float fFDdata;          //故障电量数值

        //依次读取分报告
        for(int i = 0; i < wCount; i++)//wReportCount代表分报告个数
        {
            wInf       = MAKEWORD(data[wDataOffset+17],data[wDataOffset+18]);
            wStatus    = MAKEWORD(data[wDataOffset+19],data[wDataOffset+20]);
            wFDCount   = MAKEWORD(data[wDataOffset+21],data[wDataOffset+22]);

            WORD wLoLo   = MAKEWORD(data[wDataOffset+23],data[wDataOffset+24]);
            WORD wLoHi   = MAKEWORD(data[wDataOffset+25],data[wDataOffset+26]);
            tAbsTime.Hi   = MAKEWORD(data[wDataOffset+27],data[wDataOffset+28]);
            tAbsTime.Lo  =  MAKEDWORD(wLoLo,wLoHi);

            TRelayEventHead relayeventhead;  //故障结构
            relayeventhead.nINF = wInf;
            relayeventhead.bStatus = wStatus;
            relayeventhead.FD_Num = wFDCount; //故障电量格式
            relayeventhead.stTime = tAbsTime; //时间


            //strTmp = GetTimeStringFormData(data.data() + wDataOffset+25, 6);

            //strTmp.clear();
            //故障电量列表
            for(int j = 0; j < wFDCount; j++)
            {
                //处理故障电量
                DWORD dwTemp;
                wFDIndex=MAKEWORD(data[wDataOffset+j*6+29],data[wDataOffset+j*6+30]);
                dwTemp=MAKEDWORD(MAKEWORD(data[wDataOffset+j*6+31],data[wDataOffset+j*6+32]), MAKEWORD(data[wDataOffset+j*6+33],data[wDataOffset+j*6+34]));
                fFDdata =*(float*)&dwTemp;
                relayeventhead.FD_vector[j].nFDIndex = wFDIndex; //故障电量索引
                relayeventhead.FD_vector[j].fFDdata = fFDdata;   //故障电量数值
            }
            protectionEvent.TAlarmEvent = relayeventhead;    //添加故障结构
            wDataOffset += (12+wFDCount*6);

            protectionEvent.nSection = 1; //分报告数
            //ProtectionEventList.append(protectionEvent);
            ProtectionEventList.insert(0,protectionEvent);



            //显示数据
            //行号
            ProtectionEvent->reports->insertRow(0);
            KeyviaLabel *index = new KeyviaLabel(this);
            index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            ProtectionEvent->reports->setCellWidget(0, 0, index);
            //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
            connect(index,SIGNAL(clicked()),ProtectionEvent->reports,SLOT(myselectRow()));

            //显示为倒叙，最新收到的显示为1
            int length = ProtectionEvent->reports->rowCount();
            for(int i = 0 ; i < length ; i++)
                ((KeyviaLabel *)(ProtectionEvent->reports->cellWidget(i,0)))->setText(QString::number(i+1));

            if (currentLanguage == CN)
            {
                strTmp =QString( GetRENameFormInf(wInf));
            }
            else
            {
                if (g_dbTranslator.m_bIsDBTransOk == true)
                {
                    strTmp =loadQStringDateFromGBK( g_dbTranslator.GetReTr(wInf));
                }
            }

            if(true == strTmp.isEmpty())
            {
                strTmp = QString("Inf:")+QString::number(wInf);
            }
            KeyviaLabel *name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(strTmp);
            ProtectionEvent->reports->setCellWidget(0, 1, name);
            connect(name,SIGNAL(clicked()),ProtectionEvent->reports,SLOT(myselectRow()));
            connect(name,SIGNAL(clicked()),this,SLOT(showProtectionFDreport()));
            connect(name,SIGNAL(clicked()),ProtectionEvent,SLOT(show_detail_full_page()));
            connect(index,SIGNAL(clicked()),name,SLOT(startscroll()));
            connect(index,SIGNAL(clicked()),this,SLOT(showProtectionFDreport()));

            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);
            KeyviaLabel *time = new KeyviaLabel(this);
            time->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            time->setText(strTmp);
            ProtectionEvent->reports->setCellWidget(0, 2, time);
            connect(time,SIGNAL(clicked()),ProtectionEvent->reports,SLOT(myselectRow()));
            connect(time,SIGNAL(clicked()),this,SLOT(showProtectionFDreport()));
            //存储完成
            wProtectionReportCurrentNo++;
        }

        //开启定时器，读取下一项报告
        if(wCount == 0)
        {
            startTimer(pProtectionTimer,1);
            return;
        }
        startTimer(pProtectionTimer,0);
    }
    else if(message.id == ID_OPERATOREVENT)
    {
        stopTimer(pOperationTimer);
        if(isOperationStartFlush == false)
            return;
        OperateRecord operateEvent;
        QTableWidgetItem *item;
        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);
        //WORD wSubReportCount = MAKEWORD(data[17],data[18]);

        //状态有效
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        //报告位置不正确
        if((wStart != wOperationCurrentNo))
        {
            startTimer(pOperationTimer,1);
            return;
        }
        if(wCount == 0)
        {
            startTimer(pOperationTimer,1);
            return;
        }


        WORD   wClass;            //操作类型
        DWORD  dwOperator;	  //操作源
        DWORD  dwValue;        //操作值dwFirstCode;       //码1
        DWORD  dwAttr;         //操作属性dwSecCode;         //码2
        TAbsTime tAbsTime;


        //依次读取分报告

        for(int i = 0; i < wCount; i++)//wReportCount代表分报告个数
        {
            wClass = MAKEWORD(data[wDataOffset+17],data[wDataOffset+18]);
            WORD wLoLo   = MAKEWORD(data[wDataOffset+19],data[wDataOffset+20]);
            WORD wLoHi   = MAKEWORD(data[wDataOffset+21],data[wDataOffset+22]);
            tAbsTime.Hi   = MAKEWORD(data[wDataOffset+23],data[wDataOffset+24]);
            tAbsTime.Lo  =  MAKEDWORD(wLoLo,wLoHi);

            dwOperator  = MAKEDWORD(MAKEWORD(data[wDataOffset+25],data[wDataOffset+26]), MAKEWORD(data[wDataOffset+27],data[wDataOffset+28]));
            dwValue = MAKEDWORD(MAKEWORD(data[wDataOffset+29],data[wDataOffset+30]), MAKEWORD(data[wDataOffset+31],data[wDataOffset+32]));
            dwAttr = MAKEDWORD(MAKEWORD(data[wDataOffset+33],data[wDataOffset+34]), MAKEWORD(data[wDataOffset+35],data[wDataOffset+36]));

            operateEvent.nClass = wClass;
            operateEvent.absTime = tAbsTime;
            operateEvent.dwOperator = dwOperator;
            operateEvent.dwValue = dwValue;
            operateEvent.dwAttr = dwAttr;

            OperateRecList.insert(0,operateEvent);

            //显示数据
            //行号
            operation->reports->insertRow(0);
            KeyviaLabel *index = new KeyviaLabel(this);
            index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            operation->reports->setCellWidget(0, 0, index);
            //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
            connect(index,SIGNAL(clicked()),operation->reports,SLOT(myselectRow()));

            //显示为倒叙，最新收到的显示为1
            int length = operation->reports->rowCount();
            for(int i = 0 ; i < length ; i++)
                ((KeyviaLabel *)(operation->reports->cellWidget(i,0)))->setText(QString::number(i+1));

            strTmp =OperationEventName(wClass);
            KeyviaLabel *name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(strTmp);
            operation->reports->setCellWidget(0, 1, name);
            connect(name,SIGNAL(clicked()),operation->reports,SLOT(myselectRow()));
            connect(name,SIGNAL(clicked()),this,SLOT(showOperateFDreport()));
            connect(name,SIGNAL(clicked()),operation,SLOT(show_detail_full_page()));
            connect(index,SIGNAL(clicked()),name,SLOT(startscroll()));
            connect(index,SIGNAL(clicked()),this,SLOT(showOperateFDreport()));

            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);
            KeyviaLabel *time = new KeyviaLabel(this);
            time->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            time->setText(strTmp);
            operation->reports->setCellWidget(0, 2, time);
            connect(time,SIGNAL(clicked()),operation->reports,SLOT(myselectRow()));
            connect(time,SIGNAL(clicked()),this,SLOT(showOperateFDreport()));
            //存储完成
            wDataOffset += 20;

            wOperationCurrentNo++;
        }

        //开启定时器，读取下一项报告
        if(wCount == 0)
        {
            startTimer(pOperationTimer,1);
            return;
        }
        startTimer(pOperationTimer,0);
    }
    else if(message.id == ID_SOE)
    {
        stopTimer(pSOETimer);
        if(isSOEStartFlush == false)
            return;
        SOE_Struct soeEvent;
        QTableWidgetItem *item;
        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);
        //WORD wSubReportCount = MAKEWORD(data[17],data[18]);

        //状态有效
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        //报告位置不正确
        if((wStart != wSOECurrentNo))
        {
            startTimer(pSOETimer,1);
            return;
        }
        if(wCount == 0)
        {
            startTimer(pSOETimer,1);
            return;
        }


        WORD  wIndex;          //索引号
        BYTE  bValue;          //变化状态
        TAbsTime tAbsTime;


        //依次读取分报告

        for(int i = 0; i < wCount; i++)//wReportCount代表分报告个数
        {
            wIndex = MAKEWORD(data[wDataOffset+17],data[wDataOffset+18]);
            bValue = data[wDataOffset+19];

            WORD wLoLo   = MAKEWORD(data[wDataOffset+20],data[wDataOffset+21]);
            WORD wLoHi   = MAKEWORD(data[wDataOffset+22],data[wDataOffset+23]);
            tAbsTime.Hi   = MAKEWORD(data[wDataOffset+24],data[wDataOffset+25]);
            tAbsTime.Lo  =  MAKEDWORD(wLoLo,wLoHi);

            soeEvent.stTime = tAbsTime;
            soeEvent.bStatus = bValue;
            soeEvent.wNo = wIndex;
            SOEList.insert(0,soeEvent);
#if 0
            //显示数据
            //行号
            if(wSOECurrentNo < 50)
                soe->reports->insertRow(0);//少于窗口长度
            else if(SOE_filter2 == wSOECurrentNo)
            {//大于窗口长度，处于最新的
                soe->reports->insertRow(0);
                soe->reports->removeRow(soe->reports->rowCount()-1);
                SOE_filter2++;
                SOE_filter1++;
            }

            //    soe->reports->removeRow(soe->reports->rowCount()-1);
            KeyviaLabel *index = new KeyviaLabel(this);
            index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            soe->reports->setCellWidget(0, 0, index);
            //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
            connect(index,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));

            //显示为倒叙，最新收到的显示为1
            int length = soe->reports->rowCount();
            for(int i = 0 ; i < length ; i++)
                ((KeyviaLabel *)(soe->reports->cellWidget(i,0)))->setText(QString::number(i+1));


            strTmp ="BI " + QString::number(wIndex + 1);
            //item = new QTableWidgetItem(strTmp);
            //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            //soe->reports->setItem(0, 1, item);
            KeyviaLabel *name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(strTmp);
            soe->reports->setCellWidget(0, 1, name);
            connect(name,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));


            if(1 == bValue)
            {
                 strTmp = ("0->1");
            }
            else
            {
                 strTmp = ("1->0");
            }
            //item = new QTableWidgetItem(strTmp);
            //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            //soe->reports->setItem(0, 2, item);
            //文字过长
            KeyviaLabel *state = new KeyviaLabel(this);
            state->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            state->setText(strTmp);
            soe->reports->setCellWidget(0, 2, state);
            connect(state,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));
            connect(index,SIGNAL(clicked()),state,SLOT(startscroll()));


            //item = new QTableWidgetItem(strTmp);
            //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            //tripReport->reports->setItem(0, 1, item);


            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);
            KeyviaLabel *time = new KeyviaLabel(this);
            time->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            time->setText(strTmp);
            soe->reports->setCellWidget(0, 3, time);
            connect(time,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));
            //存储完成
            wDataOffset += 9;
            wSOECurrentNo++;
            emit test(wSOECurrentNo);
#endif
#if 1
            //显示数据
            //行号
            soe->reports->insertRow(0);
            KeyviaLabel *index = new KeyviaLabel(this);
            index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            soe->reports->setCellWidget(0, 0, index);
            //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
            connect(index,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));

            //显示为倒叙，最新收到的显示为1
            int length = soe->reports->rowCount();
            for(int i = 0 ; i < length ; i++)
                ((KeyviaLabel *)(soe->reports->cellWidget(i,0)))->setText(QString::number(i+1));


            strTmp ="BI " + QString::number(wIndex + 1);
            //item = new QTableWidgetItem(strTmp);
            //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            //soe->reports->setItem(0, 1, item);
            KeyviaLabel *name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(strTmp);
            soe->reports->setCellWidget(0, 1, name);
            connect(name,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));


            if(1 == bValue)
            {
                 strTmp = ("0->1");
            }
            else
            {
                 strTmp = ("1->0");
            }
            //item = new QTableWidgetItem(strTmp);
            //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            //soe->reports->setItem(0, 2, item);
            //文字过长
            KeyviaLabel *state = new KeyviaLabel(this);
            state->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            state->setText(strTmp);
            soe->reports->setCellWidget(0, 2, state);
            connect(state,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));
            connect(index,SIGNAL(clicked()),state,SLOT(startscroll()));


            //item = new QTableWidgetItem(strTmp);
            //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            //tripReport->reports->setItem(0, 1, item);


            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);
            KeyviaLabel *time = new KeyviaLabel(this);
            time->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            time->setText(strTmp);
            soe->reports->setCellWidget(0, 3, time);
            connect(time,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));
            //存储完成
            wDataOffset += 9;
            wSOECurrentNo++;
#endif
#if 0
            //显示数据
            //行号
            int line = showRow(soe->reports);
            //soe->show_currentRowCount(line);

            KeyviaLabel *index = new KeyviaLabel(this);
            index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            index->setText(QString::number(line+1));
            soe->reports->setCellWidget(line, 0, index);
            //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
            //connect(index,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));

            item = new QTableWidgetItem();
            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            soe->reports->setItem(line, 1, item);

            item = new QTableWidgetItem();
            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            soe->reports->setItem(line, 2, item);

            KeyviaLabel *time = new KeyviaLabel(this);
            time->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            //time->setText(strTmp);
            soe->reports->setCellWidget(line, 3, time);
            //connect(time,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));
            //显示为倒叙，最新收到的显示为1

            for(int i = line ; i > 0 ; i--)
                //((KeyviaLabel *)(soe->reports->cellWidget(i,0)))->setText(QString::number(i+1));
            {
                //l3 = ((( KeyviaLabel *)(soe->reports->cellWidget(i,3)) )->text());
                //l2 = rowText(soe->reports,i-1,2);
                //l1 = rowText(soe->reports,i,1);
                ( ( KeyviaLabel *)(soe->reports->cellWidget(i,3)))->setText(
                            (( KeyviaLabel *)(soe->reports->cellWidget(i-1,3)))->text());
                 (( QTableWidgetItem *)(soe->reports->item(i,2)))->setText(
                            soe->reports->item(i-1,2)->text());
                (( QTableWidgetItem *)(soe->reports->item(i,1)))->setText(
                           soe->reports->item(i-1,1)->text());

                 //((QTableWidgetItem *)(soe->reports->item(i+1,1)))->setText(l1);


            }



           /* //显示为倒叙，最新收到的显示为1
            int length = soe->reports->rowCount();
            for(int i = 0 ; i <= line ; i++)
                ((KeyviaLabel *)(soe->reports->cellWidget(i,0)))->setText(QString::number(i+1));
*/

            strTmp ="BI " + QString::number(wIndex + 1);
            soe->reports->item(0,1)->setText(strTmp);


            if(1 == bValue)
            {
                 strTmp = ("0->1");
            }
            else
            {
                 strTmp = ("1->0");
            }
            soe->reports->item(0,2)->setText(strTmp);

            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);

            ((KeyviaLabel *)soe->reports->cellWidget(0, 3))->setText(strTmp);




            //存储完成
            wDataOffset += 9;
            wSOECurrentNo++;
#endif
#if 0
            //显示数据
            //行号
            int line = showRow(soe->reports);//显示行号从0开始
            //soe->show_currentRowCount(line);


            //显示为倒叙，最新收到的显示为1

            for(int i = line-8 ; i > 0 ; i--)
                //((KeyviaLabel *)(soe->reports->cellWidget(i,0)))->setText(QString::number(i+1));
            {
                //l3 = ((( KeyviaLabel *)(soe->reports->cellWidget(i,3)) )->text());
                //l2 = rowText(soe->reports,i-1,2);
                //l1 = rowText(soe->reports,i,1);

                //soe->reports->setCellWidget(i,3,(( KeyviaLabel *)(soe->reports->cellWidget(i-1,3))));
                //soe->reports->setCellWidget(i-1,3,NULL);
                soe->reports->setItem(i,2,soe->reports->takeItem(i-1,2));
                soe->reports->setItem(i,1,soe->reports->takeItem(i-1,1));
                //soe->reports->setItem(i,3,soe->reports->takeItem(i-1,3));
                //KeyviaLabel *m = new KeyviaLabel(this);
                //m->setText(((KeyviaLabel *)(soe->reports->cellWidget(i-1, 3)))->text());
                //KeyviaLabel *m = (KeyviaLabel *)(soe->reports->cellWidget(i-1, 3));
                //soe->reports->setCellWidget(i-1,3,NULL);
                soe->reports->setCellWidget(i,3,
                                            new QLabel(((KeyviaLabel *)(soe->reports->cellWidget(i-1, 3)))->text()));
                //soe->reports-
                //soe->reports

                 //((QTableWidgetItem *)(soe->reports->item(i+1,1)))->setText(l1);


            }



           /* //显示为倒叙，最新收到的显示为1
            int length = soe->reports->rowCount();
            for(int i = 0 ; i <= line ; i++)
                ((KeyviaLabel *)(soe->reports->cellWidget(i,0)))->setText(QString::number(i+1));
*/

            KeyviaLabel *index = new KeyviaLabel(this);
            index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            index->setText(QString::number(line+1));
            soe->reports->setCellWidget(0, 0, index);
            //connect(index,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
            //connect(index,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));

            item = new QTableWidgetItem();
            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            soe->reports->setItem(0, 1, item);

            item = new QTableWidgetItem();
            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
            item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            soe->reports->setItem(0, 2, item);

            KeyviaLabel *time = new KeyviaLabel(this);
            time->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            //time->setText(strTmp);
            soe->reports->setCellWidget(0, 3, time);
            //connect(time,SIGNAL(clicked()),soe->reports,SLOT(myselectRow()));
            strTmp ="BI " + QString::number(wIndex + 1);
            soe->reports->item(0,1)->setText(strTmp);


            if(1 == bValue)
            {
                 strTmp = ("0->1");
            }
            else
            {
                 strTmp = ("1->0");
            }
            soe->reports->item(0,2)->setText(strTmp);
            //soe->reports->setItem(0,2,soe->reports->takeItem(0,1));

            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);

            ((KeyviaLabel *)soe->reports->cellWidget(0, 3))->setText(strTmp);

            //KeyviaLabel *te = (KeyviaLabel *)(soe->reports->cellWidget(0, 0));
            //soe->reports->setCellWidget(0,0,NULL);
            //soe->reports->setCellWidget(0,3,NULL);
            //soe->reports->setCellWidget(0,3,te);
            //if(line > 1)
            //soe->reports->setCellWidget(line,3,(KeyviaLabel *)(soe->reports->cellWidget(0, 3)));




            //存储完成
            wDataOffset += 9;
            wSOECurrentNo++;
#endif
        }

        //开启定时器，读取下一项报告
        if(wCount == 0)
        {
            startTimer(pSOETimer,1);
            return;
        }
        startTimer(pSOETimer,0);
    }
    else if(message.id == ID_TRIPCOUNT)
    {

         QByteArray data = message.data;
         if (0x20 == (data[10]&0x20))
         {
             return ;
         }

         for(int i = 0 ; i < TRIP_COUNT_ROW_COUNT; i ++)
         {
             wTripCounts[i] = MAKEWORD(data[13 + 2*i], data[14 + 2 *i]);
         }

         for(int i = 0 ; i < TRIP_COUNT_ROW_COUNT; i ++)
         {
             QTableWidgetItem *countItem = new QTableWidgetItem();
             //index->setStyleSheet("background:transparent;border-width:0;border-style:outset");
             countItem->setText(QString::number(wTripCounts[i]));
             tripcount->reports->setItem(i, 2, countItem);
         }


     }
}
QString KeyviaReportsWidget::GetBINameFormIndex(WORD index)
{
    QString name;

    if(moduleobject->KF130_BIList.count() > index)
    {
        T130_BIPara biPara = moduleobject->KF130_BIList.at(index);
        name = loadQStringDateFromGBK(biPara.strCHName);
    }

    return name;
}
//根据inf号寻找动作名词名称
QString KeyviaReportsWidget::GetRENameFormInf(WORD Inf)
{
    QString name;
    if(isKF13Device(strCurrentDeviceName))
    {
        T130_RE_Disp reDisp;
        QList<T130_RE_Disp> *list = &(moduleobject->KF130_REList);
        QListIterator<T130_RE_Disp> i(*list);

        while(i.hasNext())
        {
            reDisp = i.next();
            if(Inf == reDisp.wInf)
            {
                name = loadQStringDateFromGBK(reDisp.strCHName);
                return name;
            }
        }
    }
    else
    {
        T650_RE_Disp reDisp;
        QList<T650_RE_Disp> *list = &(moduleobject->KF650_REList);
        QListIterator<T650_RE_Disp> i(*list);

        while(i.hasNext())
        {
            reDisp = i.next();
            if(Inf == reDisp.wInf)
            {
                name = loadQStringDateFromGBK(reDisp.strCHName);
                return name;
            }
        }
    }
    return name;
}
T130_RM_Disp KeyviaReportsWidget::GetFDFormIndex(WORD index)
{
    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    while(i.hasNext())
    {
        rmDisp = i.next();
        if(index == rmDisp.wIndex)
        {
            return rmDisp;
        }
    }
    //利用保留位来判断是否寻找到了该数据
    rmDisp.wRsv[0] = 0x55;
    return rmDisp;
}


QString KeyviaReportsWidget::OperationEventName(WORD wClass)
{
    QString name;
    switch(wClass)
    {
    case 1:
        name = tr("Restart");
        break;
    case 2:
        name = tr("DownLoad files");
        break;
    case 3:
        name = tr("Communication event");
        break;
    case 4:
        name = tr("Remote control");
        break;
    case 7:
        name = tr("Settings modified");
        break;
    case 8:
        name = tr("Setting group modified");
        break;
    case 9:
        name = tr("Soft link modified");
        break;
    case 10:
        name = tr("Protective function modified");
        break;
    case 11:
        name = tr("Coefficient modified");
        break;
    case 12:
        name = tr("Parameter modified");
        break;
    case 13:
        name = tr("Power On/Off");
        break;
    case 15:
        name = tr("Measurement modified");
        break;
    case 16:
        name = tr("BI modified");
        break;
    case 17:
        name = tr("Orignal Energy modified");
        break;
    case 18:
        name = tr("Channel source modified");
        break;
    case 19:
        name = tr("Zero drift modified");
        break;
    case 20:
        name = tr("Max. Range modified");
        break;
    case 21:
        name = tr("Analog input calibrated");
        break;
    default:
        name = QString("Unknown: 0x%1").arg(wClass, 0, 16);
        break;
    }

    return name;
}

QString KeyviaReportsWidget::OperateOperator(DWORD dwOperator, WORD wClass)
{
    QString sourceName;
    switch(dwOperator)
    {
    case 0x102:
        sourceName = tr("Serial 1 task");
        break;
    case 0x103:
        sourceName = tr("Serial 2 task");
        break;
    case 0x104:
        sourceName = tr("Serial 3 task");
        break;
    case 0x105:
        sourceName = tr("Serial 4 task");
        break;
    case 0x201:
        sourceName = tr("CAN 1 task");
        break;
    case 0x202:
        sourceName = tr("CAN 2 task");
        break;
    case 0x301:
        sourceName = tr("E1 link-1 task");
        break;
    case 0x302:
        sourceName = tr("E1 link-2 task");
        break;
    case 0x303:
        sourceName = tr("E1 link-3 task");
        break;
    case 0x304:
        sourceName = tr("E1 link-4 task");
        break;
    case 0x305:
        sourceName = tr("E1 link-5 task");
        break;
    case 0x401:
        sourceName = tr("E2 link-1 task");
        break;
    case 0x402:
        sourceName = tr("E2 link-2 task");
        break;
    case 0x403:
        sourceName = tr("E2 link-3 task");
        break;
    case 0x404:
        sourceName = tr("E2 link-4 task");
        break;
    case 0x405:
        sourceName = tr("E2 link-5 task");
        break;
    case 0x701:
        sourceName = tr("Measurement task");
        break;
    case 0x702:
        sourceName = tr("BI task");
        break;
    case 0x703:
        sourceName = tr("BO task");
        break;
    case 0x704:
        sourceName = tr("Database task");
        break;
    case 0x705:
        sourceName = tr("Serial task");
        break;
    case 0x706:
        sourceName = tr("CAN task");
        break;
    case 0x707:
        sourceName = tr("Ethernet task");
        break;
    case 0x708:
        sourceName = tr("Watch dog task");
        break;
    case 0x709:
        sourceName = tr("Relay task");
        break;
    case 0x70A:
        sourceName = tr("Data backup task");
        break;
    case 0x70B:
        sourceName = tr("Communication Linker task");
        break;
    case 0x70C:
        sourceName = tr("LCD task");
        break;
    case 0x70D:
        sourceName = tr("Fault location task");
        break;
    default:
    {
        if ((wClass == 1) || (wClass == 13))
        {
            sourceName = " ";
        }
        else
        {
            sourceName = QString("Unknown: 0x%1").arg(dwOperator, 0, 16);
        }
    }

        break;

    }

    return sourceName;
}

QString KeyviaReportsWidget::OperateValue(int dwValue, WORD wClass)
{
    QString  temp;
    QString  result;

    switch(wClass)
    {
    case 1:	//启动方式
        switch(dwValue)
        {
        case 0:
            temp = tr("Hot restart");
            break;
        case 1:
            temp = tr("Cool restart");
            break;
        }
        result = temp;
        break;
    case 2:	//文件下载
    {
        switch(dwValue)
        {
        case 1:
            temp = tr("Parameter file");
            break;
        case 2:
            temp = tr("RelayData file");
            break;
        case 3:
            temp = tr("RelaDisp file");
            break;
        case 4:
            temp = tr("Program file");
            break;
        default:
            temp = tr("Other files");
            break;
        }
        result = temp;
    }
        break;
    case 3:
    {
        switch(dwValue)
        {
        case 0:
            temp = tr("Communication recovery");
            break;
        case 1:
            temp = tr("Communication failed");
            break;
        }
        result = temp;
    }
        break;
    case 4:
    {
        QString strID;
        temp = tr("BO index");
        strID = QString(": %1").arg(dwValue);
        result = temp + strID;
    }
        break;
    case 7:
    {
        QString strAreaIDName;
        QString strIDName;
        QString strAreaID;
        QString strID;

        strAreaIDName = tr("Setting group");
        strAreaID = QString(": %1; ").arg((WORD)(dwValue >> 16));
        strIDName = tr("Settings index");
        strID = QString(": %1").arg((WORD)dwValue);
        result = strAreaIDName + strAreaID + ("  ")+ strIDName + strID;
    }
        break;
    case 8:
    {
        QString strName;
        strName = tr("Object Group");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;
    }
        break;
    case 9:
    {
        QString strName;
        strName = tr("Soft link index");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;
    }
        break;
    case 10:
    {
        QString strName;
        strName = tr("Function index");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;
    }
        break;
    case 11:
    {
        QString strName;
        strName = tr("Coefficient index");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;
    }
        break;
    case 12:
    {
        switch(dwValue)
        {
        case 0x1:
            temp = tr("Analog directly sampled point");
            break;
        case 0x2:
            temp = tr("Digital directly sampled point");
            break;
        case 0x3:
            temp = tr("Measurement parameter");
            break;
        case 0x4:
            temp = tr("BI parameter");
            break;
        case 0x5:
            temp = tr("Energy parameter");
            break;
        case 0x6:
            temp = tr("BO parameter");
            break;
        case 0x7:
            temp = tr("AO parameter");
            break;
        case 0x8:
            temp = tr("Serial parameter");
            break;
        case 0x9:
            temp = tr("CAN parameter");
            break;
        case 0x10:
            temp = tr("Ethernet parameter");
            break;
        case 0x11:
            temp = tr("System perameter");
            break;
        case 0x21:
            temp = tr("Dist.recorder parameter");
            break;
        case 0x22:
            temp = tr("Function");
            break;
        case 0x23:
            temp = tr("Protection settings");
            break;
        case 0x24:
            temp = tr("Common settings");
            break;
        case 0x25:
            temp = tr("Coefficient");
            break;
        case 0x26:
            temp = tr("Measurement");
            break;
        case 0x27:
            temp = tr("Channel source parameter");
            break;
        case 0x28:
            temp = tr("Channel perameter");
            break;
        case 0x2B:
            temp = tr("Communication Linker parameter");
            break;
        case 0x2C:
            temp = tr("Fault Locate parameter");
            break;
        }
        result = temp;
    }
        break;
    case 13:
    {
        switch(dwValue)
        {
        case 0:
            temp = tr("Power on");
            break;
        case 1:
            temp = tr("Power off");
            break;
        }
        result = temp;
    }
        break;
    case 15:
    {
        QString strName;
        strName = tr("Measurement index");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;
    }
        break;
    case 16:
    {
        QString strName;
        strName = tr("BI index");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;
    }
        break;
    case 17:
    {
        QString strName;
        strName = tr("Energy index");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;
    }
        break;
    case 18:
    {
        switch(dwValue)
        {
        case 0:
            temp = tr("Analog channel");
            break;
        case 1:
            temp = tr("Fiber 1 channel");
            break;
        case 2:
            temp = tr("Fiber 2 channel");
            break;
        }
        result =  temp;
    }
        break;
    case 19:
    case 20:
    {
        QString strName;
        strName = tr("Channel index");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;
    }
        break;
    case 21:
    {
        QString strName;
        strName = tr("Channel index");
        temp = QString(": %1").arg((WORD)(dwValue >> 16));
        result = strName + temp + "; ";

        strName = tr("Calibration type") + ": ";
        switch((WORD)(dwValue))
        {
        case 100:
            temp = tr("Output zero drift value(0～5V)");
            break;
        case 101:
            temp = tr("Output zero drift value(0～10V)");
            break;
        case 102:
            temp = tr("Output zero drift value(-5～5V)");
            break;
        case 103:
            temp = tr("Output zero drift value(-10～10V)");
            break;
        case 104:
            temp = tr("Output zero drift value(4～20mA)");
            break;
        case 105:
            temp = tr("Output zero drift value(0～20mA)");
            break;
        case 106:
            temp = tr("Output zero drift value(0～24mA)");
            break;
        case 120:
            temp = tr("Output Max. Range(0～5V)");
            break;
        case 121:
            temp = tr("Output Max. Range(0～10V)");
            break;
        case 122:
            temp = tr("Output Max. Range(-5～5V)");
            break;
        case 123:
            temp = tr("Output Max. Range(-10～10V)");
            break;
        case 124:
            temp = tr("Output Max. Range(4～20mA)");
            break;
        case 125:
            temp = tr("Output Max. Range(0～20mA)");
            break;
        case 126:
            temp = tr("Output Max. Range(0～24mA)");
            break;
        case 140:
            temp = tr("Output source value(0～5V)");
            break;
        case 141:
            temp = tr("Output source value(0～10V)");
            break;
        case 142:
            temp = tr("Output source value(-5～5V)");
            break;
        case 143:
            temp = tr("Output source value(-10～10V)");
            break;
        case 144:
            temp = tr("Output source value(4～20mA)");
            break;
        case 145:
            temp = tr("Output source value(0～20mA)");
            break;
        case 146:
            temp = tr("Output source value(0～24mA)");
            break;
        }
        result += strName + temp;
    }
        break;
    }

    if (result.isEmpty())
    {
        result = tr("Unknown") + ": " +  QString("0x%1").arg(dwValue, 0, 16);
    }

    return result;

}

QString KeyviaReportsWidget::OperateAttr(int dwAttr, WORD wClass)
{
    QString	temp;
    QString result;

    float fValue;
    switch(wClass)
    {
    case 1:
    case 7:
    case 8:
    case 11:
    case 13:
    case 19:
    case 20:
        result = (" ");
        return result;
        break;
    case 2:
    {
        switch(dwAttr)
        {
        case 0:
            temp = tr("Successfully");
            break;
        case 1:
            temp = tr("File length invalid");
            break;
        case 2:
            temp = tr("Memory allocation invalid");
            break;
        case 3:
            temp = tr("Read file invalid");
            break;
        case 4:
            temp = tr("Write file invalid");
            break;
        case 5:
            temp = tr("File transfer timeout");
            break;
        case 6:
            temp = tr("File CRC error");
            break;
        case 7:
            temp = tr("Forced interruped");
            break;
        }
        result = temp ;
    }
        break;
    case 3:
    {
        temp = OperateOperator(dwAttr);
        result = temp;
    }
        break;
    case 4:
    {
        switch(dwAttr)
        {
        case 1:
            temp = tr("Open");
            break;
        case 2:
            temp = tr("Close");
            break;
        default:
            temp = tr("None");
            break;
        }
        result = temp;
    }
        break;
    case 5:
    {
        QString strName;
        strName = tr("Output") + ": ";
        temp = QString("%1").arg(dwAttr);
        result = strName + temp;
    }
    case 9:
    case 10:
    {
        switch(dwAttr)
        {
        case 1:
            temp = tr("On");
            break;
        case 2:
            temp = tr("Off");
            break;
        }
        result = temp;
    }
        break;
    case 12:
    {
        QString strName;
        strName = tr("Parameter index") + ": ";
        temp = QString("%1").arg(dwAttr);
        result = strName + temp;
    }
        break;
    case 15:
    {
        QString strName;
        strName = tr("Measurement Value") + ": ";
        fValue = ((float)dwAttr)/100;
        temp =  QString::number(fValue, 'f', 2);
        result = strName + temp;
    }
        break;
    case 16:
    {
        switch(dwAttr)
        {
        case 0:
            temp = tr("Open");
            break;
        case 1:
            temp = tr("Close");
            break;
        }
        result = temp;
    }
        break;
    case 17:
    {
        QString strName;
        strName = tr("Origianl energy") + ": ";
        fValue = (((float)dwAttr) / 100);
        temp = QString::number(fValue, 'f', 2);
        result = strName + temp;
    }
        break;
    case 18:
    {
        if (dwAttr == 0x55AA33CC)
        {
            temp = tr("On");
        }
        else
        {
            temp = tr("Off");
        }

        result = temp;
    }
        break;
    case 21:
    {
        QString strName;
        strName = tr("Value") + ": ";
        temp = QString::number(dwAttr);
        result = strName + temp;
    }
        break;
    }

    if (result.isEmpty())
    {
        result = tr("Unknown") + ": " +  QString("0x%1").arg(dwAttr, 0, 16);
    }

    return result;
}

QString KeyviaReportsWidget::GetTimeFormData(TAbsTime stTime)
{
    quint64  allTime = 0;
    QDateTime  dataTime;
    QString timeString;
    int msec;

    WORD highTime = stTime.Hi;
    DWORD lowTime = stTime.Lo;

    allTime = highTime;
    allTime <<= 32;
    allTime += lowTime;

    if(allTime == 0)
    {
        timeString.arg("2000:1:1 00:00:00");
        return timeString;
    }

    allTime -=  8*3600*1000;     //与格林时间相差8小时

    dataTime.setMSecsSinceEpoch(allTime);
    timeString =  dataTime.toString("yyyy/MM/dd hh:mm:ss:");
    msec = dataTime.time().msec();
    timeString += QString::number(msec, 10);

    return timeString;
}
void KeyviaReportsWidget::test()
{
    qDebug()<< "";
}
void KeyviaReportsWidget::hideHMItab()
{
    for(int i = 0 ; i < reportsTabWidget->count(); i++ )
    {
        QString strTemp = reportsTabWidget->tabText(i);
        if(strTemp.contains(tr("HMI Events")))
        {
            reportsTabWidget->setTabEnabled(i,false);

        }
    }
    reportsTabWidget->setStyleSheet("QTabBar::tab:disabled {width: 0; color: transparent;}");
}
void KeyviaReportsWidget::showHMItab()
{
    for(int i = 0 ; i < reportsTabWidget->count(); i++ )
    {
        QString strTemp = reportsTabWidget->tabText(i);
        if(strTemp.contains(tr("HMI Events")))
        {
            reportsTabWidget->setTabEnabled(i,true);

        }
    }
    reportsTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;hight:60;margin-left:0; margin-right:120;}\
                                    QTabBar::tab:disabled {width: 0; color: transparent;}\
                                    QTabBar::scroller {\
                                        width:25;\
                                        border:0;\
                                        padding: 0px;}\
                                    "\
                                    );

}
bool KeyviaReportsWidget::mallocRows(KeyviaTableWidget *table)
{
    table->setRowCount(100 + table->rowCount());
    for(int i = 0 ; i< 100;i ++)
    {
        //table->insertRow(0);
        table->setRowHidden(table->rowCount()-i-1,true);
    }
    unusedRowsLeft = 100;
}
int  KeyviaReportsWidget::showRow(KeyviaTableWidget *table)
{
    if(unusedRowsLeft <= 0)
        mallocRows(table);
    table->setRowHidden(table->rowCount()-unusedRowsLeft,false);
    unusedRowsLeft--;

    emit test(table->rowCount()-unusedRowsLeft);
    return table->rowCount()-unusedRowsLeft-1;

}
QString KeyviaReportsWidget::rowText(KeyviaTableWidget *table,int row ,int col)
{
    QString l = table->item(row ,col)->text();
    return l;
}
