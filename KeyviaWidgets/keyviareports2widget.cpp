#include "keyviareports2widget.h"



MyTabReort2Widget::MyTabReort2Widget(QWidget *parent)
{
    (void)parent;

    bFinishLoadTabWidget=false;
    bFocusInTable=false;
    returnToTableFirstTime=false;
    currentRowOfReport=0;
}

bool MyTabReort2Widget::eventFilter(QObject *obj, QEvent *event)
{
    if(!bFinishLoadTabWidget)
        return QWidget::eventFilter(obj,event);

    if(obj==pBtnReturnNormal)
    {
        if(event->type() == QEvent::KeyPress)
        {
            returnToTableFirstTime=true;
        }
    }
    if(
            obj == reports
            ||obj == detailLabel)
    {
        if(event->type() == QEvent::FocusIn)
        {
            bFocusInTable=true;
        }

        if(event->type() == QEvent::FocusOut)
        {
            reports->clearSelection();
        }
        if(event->type() == QEvent::KeyRelease)
        {
            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);
            if(key_event->key() == Qt::Key_Tab)
            {
                if(reports->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_Model->index(0,1,QModelIndex());
                        reports->setCurrentIndex(s);
                        reports->selectRow(reports->currentIndex().row());
                        return true;
                    }else
                    {
                        bFocusInTable=false;
                        reports->clearSelection();

                        if(detailLabel->isVisible())
                            detailLabel->setFocus();
                        else if( pBtnFreshStop->isVisible())
                            pBtnFreshStop->setFocus();
                        return true;
                    }
                    return true;
                }

            }
        }

    }

        return QWidget::eventFilter(obj,event);

}
void  MyTabReort2Widget::setupWidget()
{



    reportsRows = 0;

    setContentsMargins(0,0,0,0);

    tabRepotrVLayout = new QVBoxLayout();
    tabRepotrVLayout->setContentsMargins(0,0,0,0);

    setLayout(tabRepotrVLayout);

    tabRepotrVLayout->setSpacing(0);
    reportsGBox = new QGroupBox(this);
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        reportsGBox->setPalette(paWhite);
    }

    reportsGBox->setContentsMargins(0,0,0,0);
    tabRepotrVLayout->addWidget(reportsGBox);
    reportsGBox->setTitle(tr(""));

    reports =  new KeyviaTableView(this);
#ifdef Q_OS_WIN
    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_R_2)+");"
                                   +"color: rgb("+QString::number(TITLE_NAME_COLOR_B_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_G_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_R_2)+");";
        reportsGBox->setStyleSheet(setStyleSheetstr);



        reports->setStyleSheet("background-color: rgb(255,255,255);color:rgb(0,0,0)");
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
        reportsGBox->setStyleSheet(setStyleSheetstr);
        reports->setStyleSheet("background-color: rgb(255,255,255);color:rgb(0,0,0)");
    }
#endif


    m_Model =  new KeyviaCenterModel(this);
    reports->setModel(m_Model);
    KeyviaItemText *No_text     = new KeyviaItemText;
    KeyviaItemText *Report_text   = new KeyviaItemText;
    KeyviaItemText *Timetag_text  = new KeyviaItemText;

    QVBoxLayout *reportVBox = new QVBoxLayout();
    reportsGBox->setLayout(reportVBox);
    reportVBox->addWidget(reports);

    reports->verticalHeader()->setHidden(true);

    reports->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    reports->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    reports->setEditTriggers(QAbstractItemView::NoEditTriggers);
    reports->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    reports->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
    reports->horizontalHeader()->setStretchLastSection(true);
    reports->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    reports->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    //增宽滑动条的宽度

    reports->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");


    m_Model->setColumnCount(3);
    m_Model->setRowCount(0);

    QStringList headers;
    headers<<tr("No.") << tr("Report")<<tr("Timetag");
    m_Model->setHorizontalHeaderLabels(headers);


    reports->setColumnWidth(0,40);
    reports->setColumnWidth(1,200);
    reports->setColumnWidth(2,175);
    m_Model->addAlignLeftColumn(1);
    m_Model->addAlignLeftColumn(2);

    reports->setItemDelegateForColumn(0,No_text);
    reports->setItemDelegateForColumn(1,Report_text);
    reports->setItemDelegateForColumn(2,Timetag_text);

    detailHBoxLayout = new QHBoxLayout();
    detailLabel = new QPushButton(this);

    detailLabel->setFlat(true);
    detailLabel->setText("▲");
    detailLabel->setMaximumWidth(50);
    detailLabel->setVisible(false);  //2020 0226 add by du
    detailHBoxLayout->addStretch();
    detailHBoxLayout->addWidget(detailLabel);
    detailHBoxLayout->addStretch();
    tabRepotrVLayout->addLayout(detailHBoxLayout);


    informationGBox = new QGroupBox(this);
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        informationGBox->setPalette(paWhite);
    }



    tabRepotrVLayout->addWidget(informationGBox);
    informationGBox->setTitle("");
    informationGBox->setMaximumHeight(150);

    information = new QPlainTextEdit(this);
    information->setReadOnly(true);

#ifdef Q_OS_WIN
    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_R_2)+");"
                                   +"color: rgb("+QString::number(TITLE_NAME_COLOR_B_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_G_2)+","
                                                 +QString::number(TITLE_NAME_COLOR_R_2)+");";


        informationGBox->setStyleSheet(setStyleSheetstr);
        information->setStyleSheet("background-color: rgb(255,255,255);color:rgb(0,0,0)");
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
        informationGBox->setStyleSheet(setStyleSheetstr);
        information->setStyleSheet("background-color: rgb(255,255,255);color:rgb(0,0,0)");
    }
#endif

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

    QVBoxLayout *informationVBox = new QVBoxLayout();
    informationGBox->setLayout(informationVBox);
    informationVBox->addWidget(information);

    QHBoxLayout *pReturnHLayout = new QHBoxLayout();
    pBtnReturnNormal = new QPushButton(this);

    pBtnReturnNormal->setText(tr("OK"));
    pBtnReturnNormal->setFixedHeight(40);
    pBtnReturnNormal->setFixedWidth(100);
    pBtnReturnNormal->installEventFilter(this);

    pBtnSaveFileToUSB = new QPushButton(this);
    pBtnSaveFileToUSB->setText(tr("Save To USB"));
    pBtnSaveFileToUSB->setFixedHeight(40);
    pBtnSaveFileToUSB->setFixedWidth(120);
    pBtnSaveFileToUSB->setVisible(false);

    pReturnHLayout->addWidget(pBtnSaveFileToUSB);
    pReturnHLayout->addWidget(pBtnReturnNormal);
    informationVBox->addLayout(pReturnHLayout);
    informationVBox->addSpacing(20);

    informationGBox->setVisible(false);

    pPbtnHBox = new QHBoxLayout();

    pBtnRefresh  = new QPushButton(this);

    pBtnRefresh->setText(tr("Refresh"));
    pBtnRefresh->setFixedHeight(40);
    pBtnFreshStop = new QPushButton(this);


    pBtnFreshStop->setText(tr("Read"));
    pBtnFreshStop->setFixedHeight(40);
    pBtnFreshStop->setFixedWidth(70);
    pBtnStop  = new QPushButton(this);

    pBtnStop->setText(tr("Stop"));
    pBtnStop->setFixedHeight(40);
    pBtnRun  = new QPushButton(this);

    pBtnRun->setText(tr("Stop"));
    pBtnRun->setFixedHeight(40);
    pBtnClean  = new QPushButton(this);

    pBtnClean->setText(tr("Clean"));
    pBtnClean->setFixedHeight(40);

    pLabelGo = new QLabel(this);
    pLabelGo->setText(tr("Go to"));  
    pLineEditGo = new KeyviaSpinBox(this);
    pLineEditGo->setObjectName("spinbox");

    pBtnShowCrashLog = new QPushButton(this);
    pBtnShowCrashLog->setText(tr("Crash Log"));
    pBtnShowCrashLog->setFixedHeight(40);
    pBtnShowCrashLog->setFixedWidth(100);
    pBtnShowCrashLog->hide();

    if(Screentype)
      pLineEditGo->setButtonSymbols(QAbstractSpinBox::NoButtons);

    pLineEditGo->installEventFilter(pKeyviaMainWindow);
    pLineEditGo->setFixedWidth(60);
    pLineEditGo->setMinimum(1);
    pLineEditGo->setMaximum(100000);
    pLabelItemCount = new QLabel(this);
    pLabelItemCount->setText("");
    pLabelItemCount->setFixedWidth(45);



    pBtnGo = new QPushButton(this);

    pBtnGo->setText(tr("OK"));
    pBtnGo->setFixedHeight(40);

    pHBoxGo = new QHBoxLayout();
    pHBoxGo->addWidget(pLabelGo);
    pHBoxGo->addWidget(pLineEditGo);
    pHBoxGo->addWidget(pLabelItemCount);
    pHBoxGo->addWidget(pBtnGo);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnRefresh);
    pPbtnHBox->addWidget(pBtnFreshStop);
    pPbtnHBox->addWidget(pBtnRun);
    pPbtnHBox->addWidget(pBtnStop);
    pPbtnHBox->addWidget(pBtnClean);
    pPbtnHBox->addWidget(pBtnShowCrashLog);
    pPbtnHBox->addSpacing(20);

    pPbtnHBox->addLayout(pHBoxGo);
    pPbtnHBox->addStretch();
    tabRepotrVLayout->addLayout(pPbtnHBox);
//    tabRepotrVLayout->addSpacing(30);


    pBtnReturnNormal->setVisible(false);
    pBtnRefresh->setVisible(false);
    pBtnClean->setVisible(false);
    pBtnStop->setVisible(false);
    pBtnRun->setVisible(false);
#ifdef Q_OS_LINUX
    detailLabel->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnReturnNormal->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnFreshStop->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnStop->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRun->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnClean->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnGo->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnShowCrashLog->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");

#else
    detailLabel->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                               "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnReturnNormal->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                    "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                               "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnFreshStop->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                 "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnStop->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                            "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnRun->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                           "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnClean->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                             "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnGo->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                          "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnShowCrashLog->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                    "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");

    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb(255,255,255);color: rgb(0,0,0);";


        pLabelGo->setStyleSheet(setStyleSheetstr);
        pLineEditGo->setStyleSheet(setStyleSheetstr);
        pLabelItemCount->setStyleSheet(setStyleSheetstr);

    }
    else
    {
        QString setStyleSheetstr;
        setStyleSheetstr="background-color: rgb(255,255,255);color: rgb(0,0,0);";
        pLabelGo->setStyleSheet(setStyleSheetstr);
        pLineEditGo->setStyleSheet(setStyleSheetstr);
        pLabelItemCount->setStyleSheet(setStyleSheetstr);
    }
#endif

    infoLabel = new QLabel(this);
    tabRepotrVLayout->addWidget(infoLabel);
    infoLabel->setAlignment(Qt::AlignLeft);
    infoLabel->setVisible(false);

    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        pLabelItemCount->setPalette(paWhite);
        pLabelGo->setPalette(paWhite);
        infoLabel->setPalette(paWhite);
    }


    reports->installEventFilter(this);

}
void  MyTabReort2Widget::setupDataWidget()
{
    setTabOrder(reports,detailLabel);
    setTabOrder(detailLabel,information);
    setTabOrder(information,pBtnFreshStop);
    setTabOrder(pBtnFreshStop,pBtnRefresh);
    setTabOrder(pBtnRefresh,pBtnShowCrashLog);
    setTabOrder(pBtnShowCrashLog,pLineEditGo);
    setTabOrder(pLineEditGo,pBtnGo);
    connect(pBtnReturnNormal,SIGNAL(clicked()),this,SLOT(on_pBtnReturnNoram_clicked()));
    connect(detailLabel,SIGNAL(clicked()),this,SLOT(on_detail_clicked()));

    connect(pBtnGo,SIGNAL(clicked()),this,SLOT(on_pBtnGo_clicked()));
    connect(m_Model,SIGNAL(dataChanged(QModelIndex,QModelIndex,QVector<int>)),this,SLOT(show_currentRowCount()));
    connect(m_Model,SIGNAL(dataChanged(QModelIndex,QModelIndex,QVector<int>)),this,SLOT(refresh_currentRowCount()));


    connect(pBtnClean ,SIGNAL(clicked()),this,SLOT(on_pBtnClean_clicked()));
    connect(pBtnRun ,SIGNAL(clicked()),this,SLOT(on_pBtnRun_clicked()));
    connect(pBtnStop ,SIGNAL(clicked()),this,SLOT(on_pBtnStop_clicked()));
    connect(pBtnRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnRefresh_clicked()));
    connect(pBtnFreshStop ,SIGNAL(clicked()),this,SLOT(on_pBtnFreshStop_clicked()));


    bFinishLoadTabWidget=true;

}
void  MyTabReort2Widget::disconnectFreshStop()
{
   // disconnect(pBtnRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnRefresh_clicked()));
}

void  MyTabReort2Widget::mouseDoubleClickEvent(QMouseEvent *e)
{
    QWidget::mouseDoubleClickEvent(e);
    emit MyDobleClicked();
}


void  MyTabReort2Widget::on_pBtnClean_clicked()
{
}
void  MyTabReort2Widget::on_pBtnFreshStop_clicked()
{

    if(!bFinishLoadTabWidget)
        return;

    if(tr("Read") == pBtnFreshStop->text())
    {
        pBtnFreshStop->setText(tr("Stop"));
        emit FreshDate();
    }
    else if(tr("Stop") == pBtnFreshStop->text())
    {
        pBtnFreshStop->setText(tr("Read"));
        emit StopDate();
    }
}
void  MyTabReort2Widget::on_pBtnRun_clicked()
{
    pBtnRun->setVisible(false);
    pBtnStop->setVisible(true);
}
void  MyTabReort2Widget::on_pBtnStop_clicked()
{
    pBtnRun->setVisible(true);
    pBtnStop->setVisible(false);
}
void  MyTabReort2Widget::on_pBtnRefresh_clicked()
{
   // pBtnRun->setVisible(false);
   // pBtnStop->setVisible(true);
}
void  MyTabReort2Widget::on_detail_clicked()
{

    if(detailLabel->text() == QString("▼"))
    {
        detailLabel->setText(QString("▲"));
        informationGBox->setVisible(false);
    }
    else if(detailLabel->text() == QString("▲"))
    {
        detailLabel->setText(QString("▼"));
        informationGBox->setVisible(true);
    }

}
void  MyTabReort2Widget::show_detail_full_page()
{

    if(returnToTableFirstTime)
    {
        returnToTableFirstTime=false;
        return;
    }

    informationGBox->setVisible(true);
    reportsGBox->setVisible(false);
    detailLabel->setVisible(false);
    informationGBox->setMaximumHeight(550);
    pBtnReturnNormal->setVisible(true);
    pBtnReturnNormal->setFocus();

    pBtnFreshStop->setVisible(false);
    pLabelGo->setVisible(false);
    pLineEditGo->setVisible(false);
    pLabelItemCount->setVisible(false);
    pBtnGo->setVisible(false);

    currentRowOfReport=m_Model->rowCount()-reports->currentIndex().row();
}
void  MyTabReort2Widget::on_pBtnReturnNoram_clicked()
{

    detailLabel->setText(QString("▲"));
    informationGBox->setVisible(false);
    reportsGBox->setVisible(true);

    detailLabel->setVisible(false);          //2020 0226 mod by du
    informationGBox->setMaximumHeight(150);
    pBtnReturnNormal->setVisible(false);

    pBtnFreshStop->setVisible(true);
    pLabelGo->setVisible(true);
    pLineEditGo->setVisible(true);
    pLabelItemCount->setVisible(true);
    pBtnGo->setVisible(true);

    reports->setFocus();
    bFocusInTable=false;
    QModelIndex s;


    if(m_Model->rowCount()==0)
        return;

    s = m_Model->index(m_Model->rowCount()-currentRowOfReport,1,QModelIndex());
    reports->setCurrentIndex(s);
    reports->selectRow(m_Model->rowCount()-currentRowOfReport);

}


void  MyTabReort2Widget::show_currentRowCount(int rows)
{
    if(rows == reportsRows) return;
    reportsRows = rows;

    if(reports->property("length").toInt()!=0)
        reportsRows=reports->property("length").toInt();


    pLabelItemCount->setText(QString("/")+QString::number(reportsRows));
}
void  MyTabReort2Widget::show_currentRowCount()
{
    int row = m_Model->rowCount();
    if(reportsRows == row)
        return;
    else
        reportsRows = row;

    if(reports->property("length").toInt()!=0)
        reportsRows=reports->property("length").toInt();

    pLabelItemCount->setText(QString("/")+QString::number(reportsRows));
}
void  MyTabReort2Widget::refresh_currentRowCount()
{
    int row = m_Model->rowCount();
    reportsRows=row;

    if(reports->property("length").toInt()!=0)
        reportsRows=reports->property("length").toInt();


    pLabelItemCount->setText(QString("/")+QString::number(reportsRows));
}

void  MyTabReort2Widget::on_pBtnGo_clicked()
{

    int row = pLineEditGo->value();
    if(reportsRows < row || 0 >= row) return;
    reports->verticalScrollBar()->setSliderPosition(row-1);
    reports->selectRow(row-1);
    reports->setCurrentIndex(m_Model->index(row-1,0));
    reports->setFocus();
    emit MySelectRow(row);
}
void  MyTabReort2Widget::showInfoLabel()
{
    if(!infoLabel->isVisible())
        infoLabel->setVisible(true);
}
void  MyTabReort2Widget::hideInfoLabel()
{
    if(infoLabel->isVisible())
        infoLabel->setVisible(false);
}
void  MyTabReort2Widget::showInfoLabelStr(QString str)
{
    if(infoLabel->isVisible())
        infoLabel->setText(str);
}
KeyviaReports2Widget::KeyviaReports2Widget(QWidget *parent) :
    QWidget(parent)
{
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    bOnTimerTask=false;
    unusedRowsLeft = 0;
    wCurrentTab = -1;
    bFinishLoadWidget = false;
    b_FinishedTransmit=true;
    Bus_is_busy=0;
    wHistoryRowCount=0;
    wavefileName="";
    pKeyviaReport=this;
    iHMIlogLength=0;


    connect(this,SIGNAL(getWaveCfgFileFromMpuSignal()),this,SLOT(getWaveCfgFileFromMpu()));
    connect(this,SIGNAL(getWaveDatFileFromMpuSignal()),this,SLOT(getWaveDatFileFromMpu()));


    setupTableWidget();
}
void  KeyviaReports2Widget::setupTableWidget()
{
    setupTableWidgetSTEP1();
}
void  KeyviaReports2Widget::setupTableWidgetSTEP1()
{


    setContentsMargins(0,0,0,0);
    ReportLayout = new QVBoxLayout();
    setLayout(ReportLayout);
    ReportLayout->setContentsMargins(0,0,0,0);


    setHideThisPage();

    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);

    reportsTabWidget = new QTabWidget(this);
    reportsTabWidget->setContentsMargins(0,0,0,0);



#ifdef Q_OS_LINUX
    reportsTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                    QTabBar::tab{height:45}\
                                     QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                     QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                     QTabBar::scroller{width:60;border:0;padding: 0px;}\
                                     ");
#else
    reportsTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                    QTabBar::tab{height:45}\
                                     QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                     QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                                     QTabBar::scroller{width:60;border:0;padding: 0px;}\
                                     ");
#endif


    ReportLayout->addWidget(reportsTabWidget);
    tripReport = new MyTabReort2Widget();
    reportsTabWidget->addTab(tripReport,tr("Action"));

    alarmReport = new MyTabReort2Widget();
    reportsTabWidget->addTab(alarmReport,tr("Alarm"));

    ProtectionEvent = new MyTabReort2Widget();
    reportsTabWidget->addTab(ProtectionEvent,tr("Protection"));


    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);

    soe = new MyTabReort2Widget();
    reportsTabWidget->addTab(soe,tr("SOE"));

    dsoe = new MyTabReort2Widget();
    reportsTabWidget->addTab(dsoe,tr("DSOE"));

    tripcount = new MyTabReort2Widget();
    reportsTabWidget->addTab(tripcount,tr("Event Counter"));

//    disturbance = new MyTabReort2Widget();
//    reportsTabWidget->addTab(disturbance,tr("Disturbance"));

    operation = new MyTabReort2Widget();
    reportsTabWidget->addTab(operation,tr("Operation"));

    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);

    hmievent = new MyTabReort2Widget();
    reportsTabWidget->addTab(hmievent,tr("HMI Events"));


    history = new MyTabReort2Widget();
    reportsTabWidget->addTab(history,tr("History"));

    getDeviceNameCount=0;
    waiteGettingDeviceName();
}

void  KeyviaReports2Widget::waiteGettingDeviceName()
{
    if(!isConnectToMpu)
    {
        QTimer::singleShot(1000,this,SLOT(waiteGettingDeviceName()));
        return;
    }

    if(getDeviceNameCount>200)
    {
        getDeviceNameCount=0;
        NoteBox(QString(""),tr("Get Device Name Time Out!"),this,QMessageBox::Information);
    }
    else
    {
        if(!bHaveGetLicense)
        {
            QTimer::singleShot(100,this,SLOT(waiteGettingDeviceName()));
            getDeviceNameCount++;
            return;
        }
        if(!moduleobject->DeviceNameList.bGetDeviceNameFromMPU)
        {
            QTimer::singleShot(100,this,SLOT(waiteGettingDeviceName()));
            getDeviceNameCount++;
            return;
        }
    }

    if(!isdcp3vld)
    {

        for(int i = 0 ; i < reportsTabWidget->count(); i++ )
        {
            QString strTemp = reportsTabWidget->tabText(i);
            if(strTemp.contains(tr("History")))
            {
                reportsTabWidget->setTabEnabled(i,false);
#ifdef Q_OS_LINUX
                reportsTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                                QTabBar::tab{height:45}\
                                                QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                                QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                                QTabBar::tab:disabled {width: 0; color: transparent;}\
                                                QTabBar::scroller {\
                                                    width:60;\
                                                    border:0;\
                                                    padding: 0px;}\
                                                "\
                                                  );
#else
                reportsTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                                QTabBar::tab{height:45}\
                                                QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                                QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                                                QTabBar::tab:disabled {width: 0; color: transparent;}\
                                                QTabBar::scroller {\
                                                    width:60;\
                                                    border:0;\
                                                    padding: 0px;}\
                                                "\
                                                  );
#endif



            }
        }
    }
    setupTableWidgetSTEP2();
}




void  KeyviaReports2Widget::setupTableWidgetSTEP2()
{
    tripReport->setupWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    alarmReport->setupWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    ProtectionEvent->setupWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    soe->setupWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    dsoe->setupWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    tripcount->setupWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
//    disturbance->setupWidget();
//    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    operation->setupWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    history->setupWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    hmievent->setupWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);

    QStringList headers;
    headers<<tr("No.") << tr("Report")<<tr("Timetag");
    tripReport->m_Model->setHorizontalHeaderLabels(headers);


    QStringList operationheaders;
    operationheaders<<tr("No.") << tr("Report")<<tr("Timetag");
    operation->m_Model->setHorizontalHeaderLabels(operationheaders);

    soe->m_Model->setColumnCount(4);
    soe->m_Model->setRowCount(0);

    soe->reports->setColumnWidth(0,50);
    soe->reports->setColumnWidth(1,100);
    soe->reports->setColumnWidth(2,60);
    soe->reports->setColumnWidth(3,175);
    QStringList soeheaders;
    soeheaders<<tr("No.") << tr("DI Name")<<tr("Transition")<<tr("Timetag");
    KeyviaItemText * Add4_text = new KeyviaItemText(this);
    soe->reports->setItemDelegateForColumn(3,Add4_text);
    soe->m_Model->setHorizontalHeaderLabels(soeheaders);
    soe->informationGBox->setVisible(false);
    soe->detailLabel->setVisible(false);
    soe->showInfoLabel();


    dsoe->m_Model->setColumnCount(4);
    dsoe->m_Model->setRowCount(0);

    dsoe->reports->setColumnWidth(0,50);
    dsoe->reports->setColumnWidth(1,100);
    dsoe->reports->setColumnWidth(2,60);
    dsoe->reports->setColumnWidth(3,165);
    QStringList dsoeheaders;
    dsoeheaders<<tr("No.") << tr("DI Name")<<tr("Transition")<<tr("Timetag");
    KeyviaItemText * DAdd4_text = new KeyviaItemText(this);
    dsoe->reports->setItemDelegateForColumn(3,DAdd4_text);
    dsoe->m_Model->setHorizontalHeaderLabels(dsoeheaders);
    dsoe->informationGBox->setVisible(false);
    dsoe->detailLabel->setVisible(false);
    dsoe->showInfoLabel();

    QStringList Historyheaders;
    Historyheaders<<tr("No.")<<tr("Description")<<tr("Addr.")<<tr("Value")<<tr("Unit")<<tr("Time");
    history->m_Model->setHorizontalHeaderLabels(Historyheaders);
    history->m_Model->setColumnCount(6);
    history->reports->setColumnWidth(0,40);
    history->reports->setColumnWidth(1,80);
    history->reports->setColumnWidth(2,80);
    history->reports->setColumnWidth(3,60);
    history->reports->setColumnWidth(4,50);
    history->detailLabel->setVisible(false);
    history->reports->setSelectionBehavior(QAbstractItemView::SelectRows);
    history->reports->setSelectionMode ( QAbstractItemView::SingleSelection);
    history->reports->hideColumn(1);


    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        enable=true;
    else
    {
        if(iMPUVersion>=10116)
            enable=true;
    }

    tripcount->m_Model->setColumnCount(4);

    if(enable)
        tripcount->m_Model->setRowCount(TRIP_COUNT_ROW_COUNT-8);
    else
        tripcount->m_Model->setRowCount(TRIP_COUNT_ROW_COUNT-10);


    QStringList tripcountheaders;
    tripcountheaders<<tr("No.") << tr("Trip Name") << tr("Counter") << tr("Clear");
    tripcount->m_Model->setHorizontalHeaderLabels(tripcountheaders);

    tripcount->reports->setItemDelegateForColumn(3,Add4_text);
    tripcount->reports->setColumnWidth(0,35);
    tripcount->reports->setColumnWidth(1,250);
    tripcount->reports->setColumnWidth(2,70);
    tripcount->reports->setColumnWidth(3,52);


    tripcount->showInfoLabel();
    tripcount->pBtnStop->setVisible(false);
    tripcount->informationGBox->setVisible(false);
    tripcount->detailLabel->setVisible(false);
    tripcount->pBtnClean->setVisible(false);
    tripcount->pBtnFreshStop->setVisible(true);
    tripcount->pBtnGo->setVisible(false);
    tripcount->pLabelGo->setVisible(false);
    tripcount->pLineEditGo->setVisible(false);
    tripcount->pLabelItemCount->setVisible(false);


    for(int i = 0 ; i < TAB_WIDGET_NUMBER ; i ++ )
    {
        bShowed[i] = false;
    }

    QTimer::singleShot(100,this,SLOT(setupDateWidget()));

}
void  KeyviaReports2Widget::setupDateWidget()
{

    tripReport->setupDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    alarmReport->setupDataWidget();
    ProtectionEvent->setupDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    soe->setupDataWidget();
    dsoe->setupDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    tripcount->setupDataWidget();
//    disturbance->setupDataWidget();
//    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    operation->setupDataWidget();
    history->setupDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    hmievent->setupDataWidget();

    initTripData();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    initAlarmData();
    initProtectionData();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    initWaveData();
    initSOEData();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    initDSOEData();
    initOperationData();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    initHistoryData();
    initTripCountData();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    initHMIData();

    hideHMItab();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);

    connect(operation,SIGNAL(MyDobleClicked()),this,SLOT(showHMItab()));
    connect(operation->pBtnClean,SIGNAL(clicked()),this,SLOT(showHMItab()));


    connect(hmievent->pBtnShowCrashLog,SIGNAL(clicked()),this,SLOT(showHMICrashInfo()));

    connect(hmievent->pBtnSaveFileToUSB,SIGNAL(clicked()),this,SLOT(pBtnSaveFileToUSBClicked()));

    connect(this->parent(),SIGNAL(closereport()),this,SLOT(setHideThisPage()));
    connect(this->parent()->parent(),SIGNAL(showreport()),this,SLOT(setshowThisPage()));

    connect(this,SIGNAL(reflashWhenHidden()),this,SLOT(reflashWhenHiddenTimerSet()));
    b_startflag=true;
    QTimer::singleShot(180000,this,SLOT(setStartingFlag()));


    emit reflashWhenHidden();

    b_refreshTRIPtable=false;
    b_sendTRIPREMessage=false;
    b_reciveTRIPREMessage=false;
    i_CountofDelayTRIPREMessage=0;
    i_CountofDelayTRIPREMessageWhenHidden=0;

    b_refreshAlarmtable=false;
    b_sendAlarmMessage=false;
    b_reciveAlarmMessage=false;
    i_CountofDelayAlarmMessage=0;
    i_CountofDelayAlarmMessageWhenHidden=0;

    b_sendProtectionMessage=false;
    b_reciveProtectionMessage=false;
    i_CountofDelayProtectionMessage=0;
    i_CountofDelayProtectionMessageWhenHidden=0;

    b_refreshSOEtable=false;
    b_sendSOEMessage=false;
    b_reciveSOEMessage=false;
    i_CountofDelaySOEMessage=0;
    i_CountofDelaySOEMessageWhenHidden=0;

    b_refreshDSOEtable=false;
    b_sendDSOEMessage=false;
    b_reciveDSOEMessage=false;
    i_CountofDelayDSOEMessage=0;
    i_CountofDelayDSOEMessageWhenHidden=0;

    b_refreshOperatetable=false;
    b_sendOperateMessage=false;
    b_reciveOperateMessage=false;
    i_CountofDelayOperateMessage=0;
    i_CountofDelayOperateMessageWhenHidden=0;

    b_sendTtripcountMessage=false;
    b_reciveTtripcountMessage=false;
    i_CountofDelaytripcountMessage=0;
    i_CountofDelaytripcountMessageWhenHidden=0;


    b_sendHistoryMessage=false;
    b_reciveHistoryMessage=false;
    i_CountofDelayHistoryMessage=0;
    i_CountofDelayHistoryMessageWhenHidden=0;


    b_canCheckTRIPREMList=false;

    b_refreshHMItable=false;


    pReflashDataTimer=new QTimer(this);
    connect(pReflashDataTimer,SIGNAL(timeout()),this,SLOT(refreshData()));

    if(communicationType == SerialConnect)
      pReflashDataTimer->start(1000);
    else
      pReflashDataTimer->start(500);


    bFinishLoadWidget = true;

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
}

void  KeyviaReports2Widget::refreshData()
{

    if(bOnTimerTask)
        return;

    bOnTimerTask=true;


    timeOutTrip();
    timeOutAlarm();
    timeOutProtection();
    timeOutSOE();
    timeOutDSOE();
    timeOutOperate();
    refreshtripcount();
    refreshHMIdata();
    timeOutHistory();

    //QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
    refreshPage();

    bOnTimerTask=false;
}

void  KeyviaReports2Widget::refreshPage()
{
    refreshSOEtableSlot();

    refreshDSOEtableSlot();

    refreshTripReporttableSlot();

    refreshAlarmReportTableSlot();

    refreshOperateReportTableSlot();
}


void  KeyviaReports2Widget::setStartingFlag()
{
    b_startflag=false;
}

void  KeyviaReports2Widget::reflashWhenHiddenTimerSet()
{
    reportsTabWidget->setCurrentWidget(tripReport);

    if(tr("Read") == tripReport->pBtnFreshStop->text())
    {
        tripReport->pBtnFreshStop->setText(tr("Stop")); 
    }

    if(tr("Read") == alarmReport->pBtnFreshStop->text())
    {
        alarmReport->pBtnFreshStop->setText(tr("Stop"));
    }
    if(tr("Read") == operation->pBtnFreshStop->text())
    {
        operation->pBtnFreshStop->setText(tr("Stop"));
    }
    if(tr("Read") == ProtectionEvent->pBtnFreshStop->text())
    {
        ProtectionEvent->pBtnFreshStop->setText(tr("Stop"));
    }
    if(tr("Read") == soe->pBtnFreshStop->text())
    {
        soe->pBtnFreshStop->setText(tr("Stop"));
    }
    if(tr("Read") == dsoe->pBtnFreshStop->text())
    {
        dsoe->pBtnFreshStop->setText(tr("Stop"));
    }
    if(tr("Read") == history->pBtnFreshStop->text())
    {
        history->pBtnFreshStop->setText(tr("Stop"));
    }
}

void  KeyviaReports2Widget::stopTimer(QTimer *timer)
{

}
void  KeyviaReports2Widget::initTripData()
{
    wTripReportMaxCount = 1;       //一次读取的个数
    wTripReportCurrentNo = 0;       //当前的报告数
    RelayEventList.clear();        //数据缓存列表
    isTripStartFlush = false;      //读取数据标识
    //初始化时钟

    connect(tripReport->pBtnClean,SIGNAL(clicked()),this,SLOT(cleantripdata()));
    connect(tripReport->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshtripdata()));
    connect(tripReport,SIGNAL(FreshDate()),this,SLOT(runtripdata()));
    connect(tripReport,SIGNAL(StopDate()),this,SLOT(stoptripdata()));
    connect(tripReport->pBtnRun,SIGNAL(clicked()),this,SLOT(runtripdata()));
    connect(tripReport->pBtnStop,SIGNAL(clicked()),this,SLOT(stoptripdata()));
    connect(tripReport->reports->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(showTripFDreportCurrentChanged(QModelIndex,QModelIndex)));
    connect(tripReport->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(showTripFDreport(QModelIndex)));
    connect(tripReport,SIGNAL(MySelectRow(int)),this,SLOT(showTripFDreport()));
    

    b_fristgettrip=true;

//    currentTabChanger(0);

}
void  KeyviaReports2Widget::timeOutTrip()
{
    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(tr("Read") == tripReport->pBtnFreshStop->text())
    {
      i_CountofDelayTRIPREMessage=6;
      return;
    }

    if(b_reciveTRIPREMessage)
        return;

    if(!b_startflag&&this->isHidden())    //reduce freq when hidden after startup
    {
        if(i_CountofDelayTRIPREMessageWhenHidden<15)
        {
            i_CountofDelayTRIPREMessageWhenHidden++;
            return;
        }
        else
        {
            i_CountofDelayTRIPREMessageWhenHidden=0;
        }

    }
    else                                 //nomal mode.retry when send message to mpu but not get message from mpu (5s)
    {
        if(b_sendTRIPREMessage)
        {
            if(i_CountofDelayTRIPREMessage>5)
            {
                i_CountofDelayTRIPREMessage=0;
            }
            else
            {
                i_CountofDelayTRIPREMessage++;
                return;
            }
        }
    }


    b_sendTRIPREMessage=true;

    TRXMessage message;
    message.type = 0;
    message.id = ID_TRIPREPORT;
    message.data[0] = LOBYTE(wTripReportCurrentNo);
    message.data[1] = HIBYTE(wTripReportCurrentNo);
    message.data[2] = LOBYTE(wTripReportMaxCount);
    message.data[3] = HIBYTE(wTripReportMaxCount);
    emit sendReportMessage(message);


}

void  KeyviaReports2Widget::refreshtripdata()
{
    if (bHaveGetVersion ==true)
    {

        wTripReportCurrentNo=0;

        if(tripReport->pBtnReturnNormal->isVisible())
            tripReport->on_pBtnReturnNoram_clicked();

        isTripStartFlush = true;
        wTripReportCurrentNo = 0;
        tripReport->informationGBox->setTitle("");
        tripReport->information->clear();
        tripReport->m_Model->setRowCount(0);
        RelayEventListMutex.lock();
        RelayEventList.clear();
        RelayEventListMutex.unlock();
    }else if (bHaveGetVersion ==false)
    {

    }
}
void  KeyviaReports2Widget::stoptripdata()
{

    isTripStartFlush = false;
}
void  KeyviaReports2Widget::runtripdata()
{
    if(0 == wTripReportCurrentNo)
    {
        refreshtripdata();
        return;
    }

    isTripStartFlush = true;
}
void  KeyviaReports2Widget::cleantripdata()
{

        isTripStartFlush = true;
        tripReport->informationGBox->setTitle("");
        tripReport->information->clear();
        tripReport->m_Model->setRowCount(0);
        RelayEventList.clear();

}
void  KeyviaReports2Widget::showTripFDreport()
{

    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;


    int relaynumber = tripReport->reports->currentIndex().row();

    if(RelayEventList.length() < relaynumber)
        return;

    tripReport->informationGBox->setTitle(tripReport->m_Model->index(relaynumber,1).data().toString());
    QString str;
    QString strTmp = "";
    //zjm 18.4.4 修改为倒叙显示

    TRelayEventStruct relay = RelayEventList.at(relaynumber);
    for(int i = 0 ; i < relay.nSection ; i++)
    {
        TRelayEventHead event = relay.RelayEventVect.at(i);

        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp.clear();
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(event.nINF));
        }
        else
        {
            strTmp.clear();
            strTmp =QString( GetRENameFormInf(event.nINF));
        }

        if(true == strTmp.isEmpty())
        {
            strTmp.clear();
            strTmp = QString( GetRENameFormInf(event.nINF));

            if(true == strTmp.isEmpty())
            {
               strTmp.clear();
               strTmp = QString("Inf:")+QString::number(event.nINF);
            }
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
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;

            T130_RM_Disp rmDisp;
            rmDisp = GetFDFormIndex(wFDIndex);
            if(0x55 == rmDisp.wRsv[0])
            {
                strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
            }
            else
            {
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strSymbol)) + "=";
                strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strUnit)) + " ";
            }


        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";


    }

    tripReport->information->setPlainText(str);

}
void  KeyviaReports2Widget::showTripFDreport(QModelIndex item)
{
    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    int relaynumber = item.row();
    if(relaynumber<0)
        return;

    if(RelayEventList.length() < relaynumber)
        return;

    if(item.column() == 1)
        tripReport->show_detail_full_page();
    tripReport->informationGBox->setTitle(tripReport->m_Model->index(relaynumber,1).data().toString());
    QString str;
    QString strTmp = "";
    TRelayEventStruct relay = RelayEventList.at(relaynumber);
    for(int i = 0 ; i < relay.nSection ; i++)
    {
        TRelayEventHead event = relay.RelayEventVect.at(i);
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(event.nINF));
        }
        else
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }

        if(true == strTmp.isEmpty())
        {
            strTmp = QString( GetRENameFormInf(event.nINF));

            if(true == strTmp.isEmpty())
            {
               strTmp = QString("Inf:")+QString::number(event.nINF);
            }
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
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;

            T130_RM_Disp rmDisp;
            rmDisp = GetFDFormIndex(wFDIndex);
            if(0x55 == rmDisp.wRsv[0])
            {
                strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
            }
            else
            {
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strSymbol)) + "=";
                strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strUnit)) + " ";
            }


        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";

    }

    tripReport->information->setPlainText(str);
}

void  KeyviaReports2Widget::showTripFDreportCurrentChanged(QModelIndex current, QModelIndex previous)
{


    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int relaynumber = item.row();

    if(RelayEventList.length() < relaynumber)
        return;

    if(relaynumber<0)
        return;

    tripReport->informationGBox->setTitle(tripReport->m_Model->index(relaynumber,1).data().toString());
    QString str;
    QString strTmp = "";
    TRelayEventStruct relay = RelayEventList.at(relaynumber);
    for(int i = 0 ; i < relay.nSection ; i++)
    {
        TRelayEventHead event = relay.RelayEventVect.at(i);
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(event.nINF));
        }
        else
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }

        if(true == strTmp.isEmpty())
        {
            strTmp = QString( GetRENameFormInf(event.nINF));

            if(true == strTmp.isEmpty())
            {
               strTmp = QString("Inf:")+QString::number(event.nINF);
            }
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
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;

            T130_RM_Disp rmDisp;
            rmDisp = GetFDFormIndex(wFDIndex);
            if(0x55 == rmDisp.wRsv[0])
            {
                strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
            }
            else
            {
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strSymbol)) + "=";
                strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strUnit)) + " ";
            }
        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";
    }

    tripReport->information->setPlainText(str);
}

void  KeyviaReports2Widget::initAlarmData()
{
    wAlarmReportMaxCount = 10;       //一次读取的个数
    wAlarmReportCurrentNo = 0;       //当前的报告数
    AlarmEventList.clear();        //数据缓存列表
    isAlarmStartFlush = false;      //读取数据标识
    //初始化时钟

    connect(alarmReport->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanalarmdata()));
    connect(alarmReport->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshalarmdata()));
    connect(alarmReport->pBtnRun,SIGNAL(clicked()),this,SLOT(runalarmdata()));
    connect(alarmReport->pBtnStop,SIGNAL(clicked()),this,SLOT(stopalarmdata()));
    connect(alarmReport,SIGNAL(FreshDate()),this,SLOT(runalarmdata()));
    connect(alarmReport,SIGNAL(StopDate()),this,SLOT(stopalarmdata()));
    connect(alarmReport->reports->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(showAlarmFDreportCurrentChanged(QModelIndex,QModelIndex)));
    connect(alarmReport->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(showAlarmFDreport(QModelIndex)));
    connect(alarmReport,SIGNAL(MySelectRow(int)),this,SLOT(showAlarmFDreport()));


}
void  KeyviaReports2Widget::timeOutAlarm()
{

    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(tr("Read") == alarmReport->pBtnFreshStop->text())
    {
      i_CountofDelayAlarmMessage=6;
      return;
    }
    if(b_reciveAlarmMessage)
        return;

    if(!b_startflag&&this->isHidden())    //reduce freq when hidden after startup
    {
        if(i_CountofDelayAlarmMessageWhenHidden<15)
        {
            i_CountofDelayAlarmMessageWhenHidden++;
            return;
        }
        else
        {
            i_CountofDelayAlarmMessageWhenHidden=0;
        }

    }
    else                                 //nomal mode.retry when send message to mpu but not get message from mpu (5s)
    {
        if(b_sendAlarmMessage)
        {
            if(i_CountofDelayAlarmMessage>5)
            {
                i_CountofDelayAlarmMessage=0;
            }
            else
            {
                i_CountofDelayAlarmMessage++;
                return;
            }
        }
    }

    b_sendAlarmMessage=true;

    TRXMessage message;
    message.type = 0;
    message.id = ID_ALARMREPORT;
    message.data[0] = LOBYTE(wAlarmReportCurrentNo);
    message.data[1] = HIBYTE(wAlarmReportCurrentNo);
    message.data[2] = LOBYTE(wAlarmReportMaxCount);
    message.data[3] = HIBYTE(wAlarmReportMaxCount);

    emit sendReportMessage(message);



}

void  KeyviaReports2Widget::timeOutHistory()
{

    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(!bHaveGetLicense)
        return;

    if(!moduleobject->DeviceNameList.bGetDeviceNameFromMPU)
        return;




    if(b_reciveHistoryMessage)
        return;


    TRXMessage message;
    message.type = 0;
    message.id = ID_HISTORYDATA;
    message.reserve1 = 0;
    message.reserve2 = 0;
    emit sendReportMessage(message);
}
void  KeyviaReports2Widget::refreshalarmdata()
{
    if (bHaveGetVersion ==true)
    {
        wAlarmReportCurrentNo=0;
        if(alarmReport->pBtnReturnNormal->isVisible())
            alarmReport->on_pBtnReturnNoram_clicked();

        isAlarmStartFlush = true;
        wAlarmReportCurrentNo = 0;
        alarmReport->informationGBox->setTitle("");
        alarmReport->information->clear();
        alarmReport->m_Model->setRowCount(0);
        AlarmEventList.clear();
    }else if (bHaveGetVersion ==false)
    {
    }
}

void  KeyviaReports2Widget::runHistorydata()
{
   // timeOutHistory();

}

void  KeyviaReports2Widget::runalarmdata()
{
    if(0 == wAlarmReportCurrentNo)
    {
        refreshalarmdata();
        return;
    }

    isAlarmStartFlush = true;
}


void  KeyviaReports2Widget::stopalarmdata()
{

    isAlarmStartFlush = false;
}
void  KeyviaReports2Widget::cleanalarmdata()
{


        isTripStartFlush = true;
        alarmReport->informationGBox->setTitle("");
        alarmReport->information->clear();
        alarmReport->m_Model->setRowCount(0);
        AlarmEventList.clear();


}
void  KeyviaReports2Widget::showAlarmFDreport()
{
    int relaynumber = alarmReport->reports->currentIndex().row();

    if(AlarmEventList.length() < relaynumber)
        return;
    alarmReport->informationGBox->setTitle(alarmReport->m_Model->index(relaynumber,1).data().toString());

    QString str;
    QString strTmp = "";

    //zjm 18.4.8设置为倒叙显示
    TAlarmEventStruct alarm = AlarmEventList.at(relaynumber);
    for(int i = 0 ; i < alarm.nSection ; i++)
    {
        //str += "\r\n";

        TRelayEventHead event = alarm.TAlarmEvent;


        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(event.nINF));
        }
        else
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }

        if(true == strTmp.isEmpty())
        {

            strTmp =QString( GetRENameFormInf(event.nINF));
              if(true == strTmp.isEmpty())
              {
                 strTmp = QString("Inf:")+QString::number(event.nINF);
              }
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
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;

            T130_RM_Disp rmDisp;
            rmDisp = GetFDFormIndex(wFDIndex);
            if(0x55 == rmDisp.wRsv[0])
            {
                strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
            }
            else
            {
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strSymbol)) + "=";
                strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strUnit)) + " ";
            }

        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";

    }

    alarmReport->information->setPlainText(str);

}
void  KeyviaReports2Widget::showAlarmFDreport(QModelIndex item)
{


    int relaynumber = item.row();
    if(AlarmEventList.length() < relaynumber)
        return;
    if(item.column() == 1)
        alarmReport->show_detail_full_page();
    alarmReport->informationGBox->setTitle(alarmReport->m_Model->index(relaynumber,1).data().toString());

    QString str;
    QString strTmp = "";

    //zjm 18.4.8设置为倒叙显示
    TAlarmEventStruct alarm = AlarmEventList.at(relaynumber);
    for(int i = 0 ; i < alarm.nSection ; i++)
    {
        TRelayEventHead event = alarm.TAlarmEvent;

        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(event.nINF));
        }
        else
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }
        if(true == strTmp.isEmpty())
        {

            strTmp =QString( GetRENameFormInf(event.nINF));

            if(true == strTmp.isEmpty())
            {
               strTmp = QString("Inf:")+QString::number(event.nINF);
            }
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
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;

            T130_RM_Disp rmDisp;
            rmDisp = GetFDFormIndex(wFDIndex);
            if(0x55 == rmDisp.wRsv[0])
            {
                strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
            }
            else
            {
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strSymbol)) + "=";
                strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strUnit)) + " ";
            }

        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";
    }

    alarmReport->information->setPlainText(str);

}

void  KeyviaReports2Widget::showAlarmFDreportCurrentChanged(QModelIndex current, QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int relaynumber = item.row();
    if(AlarmEventList.length() < relaynumber)
        return;
    if(relaynumber<0)
        return;
    alarmReport->informationGBox->setTitle(alarmReport->m_Model->index(relaynumber,1).data().toString());

    QString str;
    QString strTmp = "";

    //zjm 18.4.8设置为倒叙显示
    TAlarmEventStruct alarm = AlarmEventList.at(relaynumber);
    for(int i = 0 ; i < alarm.nSection ; i++)
    {

        TRelayEventHead event = alarm.TAlarmEvent;
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(event.nINF));
        }
        else
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }
        if(true == strTmp.isEmpty())
        {

            strTmp =QString( GetRENameFormInf(event.nINF));

            if(true == strTmp.isEmpty())
            {
               strTmp = QString("Inf:")+QString::number(event.nINF);
            }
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
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;



            T130_RM_Disp rmDisp;
            rmDisp = GetFDFormIndex(wFDIndex);
            if(0x55 == rmDisp.wRsv[0])
            {
                strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
            }
            else
            {
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strSymbol)) + "=";
                strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strUnit)) + " ";
            }


        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";
    }

    alarmReport->information->setPlainText(str);
}
void  KeyviaReports2Widget::initProtectionData()
{
    wProtectionReportMaxCount = 3;       //一次读取的个数
    wProtectionReportCurrentNo = 0;       //当前的报告数
    ProtectionEventList.clear();        //数据缓存列表
    isProtectionStartFlush = false;      //读取数据标识
    //初始化时钟

    connect(ProtectionEvent->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanprotectiondata()));
    connect(ProtectionEvent->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshprotectiondata()));
    connect(ProtectionEvent->pBtnRun,SIGNAL(clicked()),this,SLOT(runprotectiondata()));
    connect(ProtectionEvent->pBtnStop,SIGNAL(clicked()),this,SLOT(stopprotectiondata()));
    connect(ProtectionEvent,SIGNAL(FreshDate()),this,SLOT(runprotectiondata()));
    connect(ProtectionEvent,SIGNAL(StopDate()),this,SLOT(stopprotectiondata()));
    connect(ProtectionEvent->reports->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),
            this,SLOT(showProtectionFDreportCurrentChanged(QModelIndex,QModelIndex)));
    connect(ProtectionEvent->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(showProtectionFDreport(QModelIndex)));
    connect(ProtectionEvent,SIGNAL(MySelectRow(int)),this,SLOT(showProtectionFDreport()));

}
void  KeyviaReports2Widget::timeOutProtection()
{

    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(tr("Read") == ProtectionEvent->pBtnFreshStop->text())
    {
      i_CountofDelayProtectionMessage=6;
      return;
    }
    if(b_reciveProtectionMessage)
        return;

    if(!b_startflag&&this->isHidden())    //reduce freq when hidden after startup
    {
        if(i_CountofDelayProtectionMessageWhenHidden<15)
        {
            i_CountofDelayProtectionMessageWhenHidden++;
            return;
        }
        else
        {
            i_CountofDelayProtectionMessageWhenHidden=0;
        }

    }
    else                                 //nomal mode.retry when send message to mpu but not get message from mpu (5s)
    {
        if(b_sendProtectionMessage)
        {
            if(i_CountofDelayProtectionMessage>5)
            {
                i_CountofDelayProtectionMessage=0;
            }
            else
            {
                i_CountofDelayProtectionMessage++;
                return;
            }
        }
    }

    b_sendProtectionMessage=false;

    TRXMessage message;
    message.type = 0;
    message.id = ID_PROTECTEVENT;

    message.data[0] = LOBYTE(wProtectionReportCurrentNo);
    message.data[1] = HIBYTE(wProtectionReportCurrentNo);
    message.data[2] = LOBYTE(wProtectionReportMaxCount);
    message.data[3] = HIBYTE(wProtectionReportMaxCount);
    emit sendReportMessage(message);



}
void  KeyviaReports2Widget::refreshprotectiondata()
{
    if (bHaveGetVersion ==true)
    {
        wProtectionReportCurrentNo=0;
        if(ProtectionEvent->pBtnReturnNormal->isVisible())
            ProtectionEvent->on_pBtnReturnNoram_clicked();

        isProtectionStartFlush = true;
        wProtectionReportCurrentNo = 0;
        ProtectionEvent->informationGBox->setTitle("");
        ProtectionEvent->information->clear();
        ProtectionEvent->m_Model->setRowCount(0);
        ProtectionEventListMutex.lock();
        ProtectionEventList.clear();
        ProtectionEventListMutex.unlock();
    }else if (bHaveGetVersion ==false)
    {

    }
}
void  KeyviaReports2Widget::runprotectiondata()
{
    if(0 == wProtectionReportCurrentNo)
    {
        refreshprotectiondata();
        return;
    }

    isProtectionStartFlush = true;
}
void  KeyviaReports2Widget::stopprotectiondata()
{

    isProtectionStartFlush = false;
}
void  KeyviaReports2Widget::cleanprotectiondata()
{

        isProtectionStartFlush = true;
        ProtectionEvent->informationGBox->setTitle("");
        ProtectionEvent->information->clear();
        ProtectionEvent->m_Model->setRowCount(0);
        ProtectionEventList.clear();


}
void  KeyviaReports2Widget::showProtectionFDreport()
{

    int relaynumber = ProtectionEvent->reports->currentIndex().row();
    if(ProtectionEventList.length() < relaynumber)
        return;
    ProtectionEvent->informationGBox->setTitle(ProtectionEvent->m_Model->index(relaynumber,1).data().toString());
    QString str;
    QString strTmp = "";
    TAlarmEventStruct protection = ProtectionEventList.at(relaynumber);

    for(int i = 0 ; i < protection.nSection ; i++)
    {
        TRelayEventHead event = protection.TAlarmEvent;

        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(event.nINF));
        }
        else
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }
        if(true == strTmp.isEmpty())
        {
            strTmp =QString( GetRENameFormInf(event.nINF));

            if(true == strTmp.isEmpty())
            {
               strTmp = QString("Inf:")+QString::number(event.nINF);
            }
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
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;
            T130_RM_Disp rmDisp;
            rmDisp = GetFDFormIndex(wFDIndex);
            if(0x55 == rmDisp.wRsv[0])
            {
                strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
            }
            else
            {
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strSymbol)) + "=";
                strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strUnit)) + " ";
            }
        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";
    }

    ProtectionEvent->information->setPlainText(str);

}
void  KeyviaReports2Widget::showProtectionFDreport(QModelIndex item)
{

    int relaynumber = item.row();
    if(ProtectionEventList.length() < relaynumber)
        return;
    if(item.column() == 1)
        ProtectionEvent->show_detail_full_page();

    ProtectionEvent->informationGBox->setTitle(ProtectionEvent->m_Model->index(relaynumber,1).data().toString());
    QString str;
    QString strTmp = "";
    TAlarmEventStruct protection = ProtectionEventList.at(relaynumber);

    for(int i = 0 ; i < protection.nSection ; i++)
    {
        TRelayEventHead event = protection.TAlarmEvent;

        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(event.nINF));
        }
        else
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }
        if(true == strTmp.isEmpty())
        {
            strTmp =QString( GetRENameFormInf(event.nINF));

            if(true == strTmp.isEmpty())
            {
               strTmp = QString("Inf:")+QString::number(event.nINF);
            }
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
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;
            T130_RM_Disp rmDisp;
            rmDisp = GetFDFormIndex(wFDIndex);
            if(0x55 == rmDisp.wRsv[0])
            {
                strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
            }
            else
            {
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strSymbol)) + "=";
                strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strUnit)) + " ";
            }
        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";
    }

    ProtectionEvent->information->setPlainText(str);
}

void  KeyviaReports2Widget::showProtectionFDreportCurrentChanged(QModelIndex current, QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int relaynumber = item.row();
    if(ProtectionEventList.length() < relaynumber)
        return;
    if(relaynumber<0)
        return;
    ProtectionEvent->informationGBox->setTitle(ProtectionEvent->m_Model->index(relaynumber,1).data().toString());
    QString str;
    QString strTmp = "";
    TAlarmEventStruct protection = ProtectionEventList.at(relaynumber);

    for(int i = 0 ; i < protection.nSection ; i++)
    {

        TRelayEventHead event = protection.TAlarmEvent;

        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(event.nINF));
        }
        else
        {
            strTmp =QString( GetRENameFormInf(event.nINF));
        }
        if(true == strTmp.isEmpty())
        {
            strTmp =QString( GetRENameFormInf(event.nINF));

            if(true == strTmp.isEmpty())
            {
               strTmp = QString("Inf:")+QString::number(event.nINF);
            }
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
            wFDIndex = event.FD_vector[j].nFDIndex;
            fFDdata =event.FD_vector[j].fFDdata;
            T130_RM_Disp rmDisp;
            rmDisp = GetFDFormIndex(wFDIndex);
            if(0x55 == rmDisp.wRsv[0])
            {
                strTmp += QString("FD id %1:%2; ").arg(wFDIndex).arg(fFDdata);
            }
            else
            {
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strSymbol)) + "=";
                strTmp += QString::number((double)fFDdata, 'f', rmDisp.wDec);
                strTmp += GetCorrectUnicode(QByteArray(rmDisp.strUnit)) + " ";
            }


        }
        if(false == str.isEmpty())
            str += strTmp + "\r\n";
        strTmp = "";
    }

    ProtectionEvent->information->setPlainText(str);
}
void  KeyviaReports2Widget::initOperationData()
{
    wOperationMaxCount = 10;       //一次读取的个数
    wOperationCurrentNo = 0;       //当前的报告数
    OperateRecList.clear();        //数据缓存列表
    isOperationStartFlush = false;      //读取数据标识
    //初始化时钟

    connect(operation->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanoperatedata()));
    connect(operation->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshoperatedata()));
    connect(operation->pBtnRun,SIGNAL(clicked()),this,SLOT(runoperatedata()));
    connect(operation->pBtnStop,SIGNAL(clicked()),this,SLOT(stopoperatedata()));
    connect(operation,SIGNAL(FreshDate()),this,SLOT(runoperatedata()));
    connect(operation,SIGNAL(StopDate()),this,SLOT(stopoperatedata()));
    connect(operation->reports->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(showOperateFDreportCurrentChanged(QModelIndex,QModelIndex)));
    connect(operation->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(showOperateFDreport(QModelIndex)));
    connect(operation,SIGNAL(MySelectRow(int)),this,SLOT(showOperateFDreport()));
}
void  KeyviaReports2Widget::timeOutOperate()
{
    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(tr("Read") == operation->pBtnFreshStop->text())
    {
      i_CountofDelayOperateMessage=6;
      return;
    }
    if(b_reciveOperateMessage)
        return;

//    if(!refreshMPULog)
//        return;

    if(!b_startflag&&this->isHidden())    //reduce freq when hidden after startup
    {
        if(i_CountofDelayOperateMessageWhenHidden<15)
        {
            i_CountofDelayOperateMessageWhenHidden++;
            return;
        }
        else
        {
            i_CountofDelayOperateMessageWhenHidden=0;
        }

    }
    else                                 //nomal mode.retry when send message to mpu but not get message from mpu (5s)
    {
        if(b_sendOperateMessage)
        {
            if(i_CountofDelayOperateMessage>5)
            {
                i_CountofDelayOperateMessage=0;
            }
            else
            {
                i_CountofDelayOperateMessage++;
                return;
            }
        }
    }

    b_sendOperateMessage=true;

    TRXMessage message;
    message.type = 0;
    message.id = ID_OPERATOREVENT;

    message.data[0] = LOBYTE(wOperationCurrentNo);
    message.data[1] = HIBYTE(wOperationCurrentNo);
    message.data[2] = LOBYTE(wOperationMaxCount);
    message.data[3] = HIBYTE(wOperationMaxCount);
    emit sendReportMessage(message);



}
void  KeyviaReports2Widget::refreshoperatedata()
{
    if (bHaveGetVersion ==true)
    {
        wOperationCurrentNo=0;
        if(operation->pBtnReturnNormal->isVisible())
            operation->on_pBtnReturnNoram_clicked();

        isOperationStartFlush = true;
        wOperationCurrentNo = 0;
        operation->informationGBox->setTitle("");
        operation->information->clear();
        operation->m_Model->setRowCount(0);
        OperateRecListMutex.lock();
        OperateRecList.clear();
        OperateRecListMutex.unlock();
    }else if (bHaveGetVersion ==false)
    {
    }
}
void  KeyviaReports2Widget::runoperatedata()
{
    if(0 == wOperationCurrentNo)
    {
        refreshoperatedata();
        return;
    }

    isOperationStartFlush = true;
}
void  KeyviaReports2Widget::stopoperatedata()
{
    isOperationStartFlush = false;
}
void  KeyviaReports2Widget::cleanoperatedata()
{


        isOperationStartFlush = true;
        operation->informationGBox->setTitle("");
        operation->information->clear();
        operation->m_Model->setRowCount(0);
        OperateRecList.clear();


}
void  KeyviaReports2Widget::showOperateFDreport()
{

    int relaynumber = operation->reports->currentIndex().row();
    if(OperateRecList.length() < relaynumber)
        return;

    operation->informationGBox->setTitle(operation->m_Model->index(relaynumber,1).data().toString());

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

    strTmp = OperateValue(event.dwValue,event.nClass,event.dwAttr);
    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";

    strTmp = OperateAttr(event.dwAttr,event.nClass);
    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";

    operation->information->setPlainText(str);

}
void  KeyviaReports2Widget::showOperateFDreport(QModelIndex item)
{

    int relaynumber = item.row();
    if(OperateRecList.length() < relaynumber)
        return;

    operation->informationGBox->setTitle(operation->m_Model->index(relaynumber,1).data().toString());

    if(item.column() == 1)
        operation->show_detail_full_page();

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

    strTmp = OperateValue(event.dwValue,event.nClass,event.dwAttr);
    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";

    strTmp = OperateAttr(event.dwAttr,event.nClass);
    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";

    operation->information->setPlainText(str);

}
void  KeyviaReports2Widget::showOperateFDreportCurrentChanged(QModelIndex current, QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int relaynumber = item.row();
    if(OperateRecList.length() < relaynumber)
        return;
    if(relaynumber<0)
        return;

    operation->informationGBox->setTitle(operation->m_Model->index(relaynumber,1).data().toString());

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

    strTmp = OperateValue(event.dwValue,event.nClass,event.dwAttr);
    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";

    strTmp = OperateAttr(event.dwAttr,event.nClass);
    if(false == strTmp.isEmpty())
        str += strTmp + "\r\n";

    operation->information->setPlainText(str);
}
void  KeyviaReports2Widget::initSOEData()
{

    SOE_filter1 = 0;
    SOE_filter2 = 50;
    wSOEMaxCount = 10;       //一次读取的个数
    wSOECurrentNo = 0;       //当前的报告数
    isSOEStartFlush = false;      //读取数据标识
    SOECacheList.clear();
    //初始化时钟

    connect(soe->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanSOEdata()));
    connect(soe->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshSOEdata()));
    connect(soe->pBtnRun,SIGNAL(clicked()),this,SLOT(runSOEdata()));
    connect(soe->pBtnStop,SIGNAL(clicked()),this,SLOT(stopSOEdata()));
    connect(soe,SIGNAL(FreshDate()),this,SLOT(runSOEdata()));
    connect(soe,SIGNAL(StopDate()),this,SLOT(stopSOEdata()));
    connect(soe->reports->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(showSOEFDreportCurrentChanged(QModelIndex,QModelIndex)));
    connect(soe->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(showSOEInfo(QModelIndex)));
}
void  KeyviaReports2Widget::initDSOEData()
{

    DSOE_filter1 = 0;
    DSOE_filter2 = 50;
    wDSOEMaxCount = 10;       //一次读取的个数
    wDSOECurrentNo = 0;       //当前的报告数
    DSOECacheList.clear();        //数据缓存列表
    isDSOEStartFlush = false;      //读取数据标识
    //初始化时钟

    connect(dsoe->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanDSOEdata()));
    connect(dsoe->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshDSOEdata()));
    connect(dsoe->pBtnRun,SIGNAL(clicked()),this,SLOT(runDSOEdata()));
    connect(dsoe->pBtnStop,SIGNAL(clicked()),this,SLOT(stopDSOEdata()));
    connect(dsoe,SIGNAL(FreshDate()),this,SLOT(runDSOEdata()));
    connect(dsoe,SIGNAL(StopDate()),this,SLOT(stopDSOEdata()));
    connect(dsoe->reports->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(showDSOEFDreportCurrentChanged(QModelIndex,QModelIndex)));
    connect(dsoe->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(showDSOEInfo(QModelIndex)));
}
void  KeyviaReports2Widget::showDSOEInfo(QModelIndex item)
{
    int row = item.row();
    int column = item.column();

    if(row < 0 || column < 0)
        return;
    dsoe->showInfoLabelStr(dsoe->m_Model->item(row,1)->text() + "\r\n"
                          + dsoe->m_Model->item(row,2)->text() + "  "
                          + dsoe->m_Model->item(row,3)->text());

}
void  KeyviaReports2Widget::showSOEInfo(QModelIndex item)
{
    int row = item.row();
    int column = item.column();

    if(row < 0 || column < 0)
        return;
    soe->showInfoLabelStr(soe->m_Model->item(row,1)->text() + "\r\n"
                          + soe->m_Model->item(row,2)->text() + "  "
                          + soe->m_Model->item(row,3)->text());

}
void  KeyviaReports2Widget::showhistoryEInfo(QModelIndex item)
{
    history->showInfoLabel();
    int row = item.row();
    int column = item.column();
    if(row < 0 || column < 0)
        return;
    history->showInfoLabelStr(history->m_Model->item(row,5)->text()+" "+ history->m_Model->item(row,2)->text() + "  "+
                              history->m_Model->item(row,3)->text()+ history->m_Model->item(row,4)->text() + "  "
                              );
}
void  KeyviaReports2Widget::showhistoryEInfo2(QModelIndex item,QModelIndex item2)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)item2;
    history->showInfoLabel();
    int row = item.row();
    int column = item.column();
    if(row < 0 || column < 0)
        return;
    history->showInfoLabelStr(history->m_Model->item(row,5)->text()+" "+ history->m_Model->item(row,2)->text() + "  "+
                              history->m_Model->item(row,3)->text()+ history->m_Model->item(row,4)->text() + "  "
                              );
}


void  KeyviaReports2Widget::showSOEFDreportCurrentChanged(QModelIndex current, QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int row = item.row();
    int column = item.column();

    if(row < 0 || column < 0)
        return;
    soe->showInfoLabelStr(soe->m_Model->item(row,1)->text() + "\r\n"
                          + soe->m_Model->item(row,2)->text() + "  "
                          + soe->m_Model->item(row,3)->text());
}
void  KeyviaReports2Widget::showDSOEFDreportCurrentChanged(QModelIndex current, QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int row = item.row();
    int column = item.column();

    if(row < 0 || column < 0)
        return;
    dsoe->showInfoLabelStr(dsoe->m_Model->item(row,1)->text() + "\r\n"
                          + dsoe->m_Model->item(row,2)->text() + "  "
                          + dsoe->m_Model->item(row,3)->text());
}

void  KeyviaReports2Widget::refreshOperateReportTableSlot()
{

    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(!this->isVisible())//页面在后台，禁止刷新
        return;

    if(!b_refreshOperatetable)//不刷新
        return;



    if(OperateRecList.length()==0)//没数据
        return;

   // qDebug()<<"refreshOperateReportTableSlot";


    operation->reports->setVisible(false);//防止出现未构建好的条目，条目未构建好以前操作概条目会导致溢出

    operation->m_Model->setRowCount(OperateRecList.length());

    QString strTmp;
    QModelIndex s;

    OperateRecListMutex.lock();
    for(int i=0;i<OperateRecList.length();i++)
    {
        s = operation->m_Model->index(i,0,QModelIndex());
        operation->m_Model->setData(s,i+1);
        operation->reports->setRowHeight(i,40);

        strTmp =OperationEventName(OperateRecList.at(i).nClass);
        s = operation->m_Model->index(i,1,QModelIndex());
        operation->m_Model->setData(s,strTmp);
        //载入时间列
        strTmp = GetTimeFormData(OperateRecList.at(i).absTime);
        s = operation->m_Model->index(i,2,QModelIndex());
        operation->m_Model->setData(s,strTmp);
    }

    OperateRecListMutex.unlock();
    operation->reports->setVisible(true);

    b_refreshOperatetable=false;

}

void  KeyviaReports2Widget::refreshAlarmReportTableSlot()
{
    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(!this->isVisible())
        return;

    if(!b_refreshAlarmtable)
        return;



    if(AlarmEventList.length()==0)
        return;

    //qDebug()<<"refreshAlarmReportTableSlot";

    alarmReport->reports->setVisible(false);

    alarmReport->m_Model->setRowCount(AlarmEventList.length());

    AlarmEventListMutex.lock();

    for(int i=0;i<AlarmEventList.length();i++)
    {
        WORD  wInf=AlarmEventList.at(i).TAlarmEvent.nINF;        //inf号
        TAbsTime tAbsTime=AlarmEventList.at(i).TAlarmEvent.stTime;
        QModelIndex s;
        QString strTmp;

        s = alarmReport->m_Model->index(i,0,QModelIndex());
        alarmReport->m_Model->setData(s,i+1);
        alarmReport->reports->setRowHeight(i,40);


        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(wInf));
        }
        else
        {
            strTmp =QString( GetRENameFormInf(wInf));
        }
        if(true == strTmp.isEmpty())
        {
            strTmp = QString( GetRENameFormInf(wInf));

            if(true == strTmp.isEmpty())
            {
               strTmp = QString("Inf:")+QString::number(wInf);
            }
        }
        s = alarmReport->m_Model->index(i,1,QModelIndex());
        alarmReport->m_Model->setData(s,strTmp);

        //载入时间列
        strTmp = GetTimeFormData(tAbsTime);
        s = alarmReport->m_Model->index(i,2,QModelIndex());
        alarmReport->m_Model->setData(s,strTmp);
    }

    AlarmEventListMutex.unlock();

    alarmReport->reports->setVisible(true);

    b_refreshAlarmtable=false;

}

void  KeyviaReports2Widget::refreshTripReporttableSlot()
{
    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(!this->isVisible())
        return;

    if(!b_refreshTRIPtable)
        return;



    if(RelayEventList.length()==0)
        return;


   //qDebug()<<"refreshTripReporttableSlot";

    RelayEventListMutex.lock();

    tripReport->reports->setVisible(false);

    tripReport->m_Model->setRowCount(RelayEventList.length());

    for(int i=0;i<RelayEventList.length();i++)
    {

       if(RelayEventList.at(i).RelayEventVect.length()==0)
           continue;

       WORD  wInf=65535;        //inf号
       TAbsTime tAbsTime;
       QModelIndex s;
       QString strTmp;

       wInf=RelayEventList.at(i).RelayEventVect.at(0).nINF;
       tAbsTime=RelayEventList.at(i).RelayEventVect.at(0).stTime;

       //显示为倒叙，最新收到的显示为1

       s = tripReport->m_Model->index(i,0,QModelIndex());
       tripReport->m_Model->setData(s,i+1);

       tripReport->reports->setRowHeight(i,40);


       if (g_dbTranslator.m_bIsDBTransOk == true)
       {
           strTmp = QString::fromUtf8( g_dbTranslator.GetReTr(wInf));
       }
       else
       {
           strTmp = QString( GetRENameFormInf(wInf));
       }

       if(true == strTmp.isEmpty())
       {
           strTmp = QString( GetRENameFormInf(wInf));

           if(true == strTmp.isEmpty())
           {
               strTmp = QString("Inf:")+QString::number(wInf);
           }
       }
       s = tripReport->m_Model->index(i,1,QModelIndex());
       tripReport->m_Model->setData(s,strTmp);

       //载入时间列
       strTmp = GetTimeFormData(tAbsTime);

       s = tripReport->m_Model->index(i,2,QModelIndex());
       tripReport->m_Model->setData(s,strTmp);

    }

    RelayEventListMutex.unlock();

    tripReport->reports->setVisible(true);

    b_refreshTRIPtable=false;

}

void  KeyviaReports2Widget::refreshDSOEtableSlot()
{
    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(!this->isVisible())
        return;

    if(!b_refreshDSOEtable)
        return;

    dsoe->reports->setVisible(false);
    dsoe->m_Model->setRowCount(DSOECacheList.length());

    //qDebug()<<"refreshDSOEtableSlot";

    QModelIndex s;
    QString strTmp;

    for(int i = 0 ; i < DSOECacheList.length() ; i++)
    {

        s = dsoe->m_Model->index(i,0,QModelIndex());
        dsoe->m_Model->setData(s,QString::number(i+1));


        strTmp.clear();
        strTmp=QString::fromUtf8(DSOECacheList.at(i).cColumnAt1);
        s = dsoe->m_Model->index(i,1,QModelIndex());
        dsoe->m_Model->setData(s,strTmp);

        strTmp.clear();
        strTmp=QString::fromUtf8(DSOECacheList.at(i).cColumnAt2);
        s = dsoe->m_Model->index(i,2,QModelIndex());
        dsoe->m_Model->setData(s,strTmp);


        strTmp.clear();
        strTmp=QString::fromUtf8(DSOECacheList.at(i).cColumnAt3);
        s = dsoe->m_Model->index(i,3,QModelIndex());
        dsoe->m_Model->setData(s,strTmp);

        dsoe->reports->setRowHeight(i,40);
    }

    dsoe->reports->setVisible(true);

    b_refreshDSOEtable=false;
}

void  KeyviaReports2Widget::refreshSOEtableSlot()
{
    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(!this->isVisible())
        return;

    if(!b_refreshSOEtable)
        return;



    soe->reports->setVisible(false);

    soe->m_Model->setRowCount(SOECacheList.length());

    QModelIndex s;
    QString strTmp;

    //qDebug()<<"refreshSOEtableSlot";

    for(int i = 0 ; i < SOECacheList.length() ; i++)
    {
        s = soe->m_Model->index(i,0,QModelIndex());
        soe->m_Model->setData(s,QString::number(i+1));


        strTmp.clear();
        strTmp=QString::fromUtf8(SOECacheList.at(i).cColumnAt1);
        s = soe->m_Model->index(i,1,QModelIndex());
        soe->m_Model->setData(s,strTmp);

        strTmp.clear();
        strTmp=QString::fromUtf8(SOECacheList.at(i).cColumnAt2);
        s = soe->m_Model->index(i,2,QModelIndex());
        soe->m_Model->setData(s,strTmp);


        strTmp.clear();
        strTmp=QString::fromUtf8(SOECacheList.at(i).cColumnAt3);
        s = soe->m_Model->index(i,3,QModelIndex());
        soe->m_Model->setData(s,strTmp);

        soe->reports->setRowHeight(i,40);
    }
    soe->reports->setVisible(true);

    b_refreshSOEtable=false;
}

void  KeyviaReports2Widget::timeOutSOE()
{

    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(tr("Read") == soe->pBtnFreshStop->text())
    {
      i_CountofDelaySOEMessage=6;
      return;
    }
    if(b_reciveSOEMessage)
        return;

    if(!b_startflag&&this->isHidden())    //reduce freq when hidden after startup
    {
        if(i_CountofDelaySOEMessageWhenHidden<15)
        {
            i_CountofDelaySOEMessageWhenHidden++;
            return;
        }
        else
        {
            i_CountofDelaySOEMessageWhenHidden=0;
        }

    }
    else                                 //nomal mode.retry when send message to mpu but not get message from mpu (5s)
    {
        if(b_sendSOEMessage)
        {
            if(i_CountofDelaySOEMessage>5)
            {
                i_CountofDelaySOEMessage=0;
            }
            else
            {
                i_CountofDelaySOEMessage++;
                return;
            }
        }
    }

    b_sendSOEMessage=true;

    TRXMessage message;
    message.type = 0;
    message.id = ID_SOE;

    message.data[0] = LOBYTE(wSOECurrentNo);
    message.data[1] = HIBYTE(wSOECurrentNo);
    message.data[2] = LOBYTE(wSOEMaxCount);
    message.data[3] = HIBYTE(wSOEMaxCount);
    emit sendReportMessage(message);



}

void  KeyviaReports2Widget::timeOutDSOE()
{

    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(tr("Read") == dsoe->pBtnFreshStop->text())
    {
      i_CountofDelayDSOEMessage=6;
      return;
    }
    if(b_reciveDSOEMessage)
        return;

    if(!b_startflag&&this->isHidden())    //reduce freq when hidden after startup
    {
        if(i_CountofDelayDSOEMessageWhenHidden<15)
        {
            i_CountofDelayDSOEMessageWhenHidden++;
            return;
        }
        else
        {
            i_CountofDelayDSOEMessageWhenHidden=0;
        }

    }
    else                                 //nomal mode.retry when send message to mpu but not get message from mpu (5s)
    {
        if(b_sendDSOEMessage)
        {
            if(i_CountofDelayDSOEMessage>5)
            {
                i_CountofDelayDSOEMessage=0;
            }
            else
            {
                i_CountofDelayDSOEMessage++;
                return;
            }
        }
    }

    b_sendDSOEMessage=true;

    TRXMessage message;
    message.type = 0;
    message.id = ID_DSOE;

    message.data[0] = LOBYTE(wDSOECurrentNo);
    message.data[1] = HIBYTE(wDSOECurrentNo);
    message.data[2] = LOBYTE(wDSOEMaxCount);
    message.data[3] = HIBYTE(wDSOEMaxCount);
    emit sendReportMessage(message);




}
void  KeyviaReports2Widget::refreshDSOEdata()
{
    if (bHaveGetVersion ==true)
    {
        wDSOECurrentNo=0;
        if(dsoe->pBtnReturnNormal->isVisible())
            dsoe->on_pBtnReturnNoram_clicked();

        isDSOEStartFlush = true;
        wDSOECurrentNo = 0;
        dsoe->informationGBox->setTitle("");
        dsoe->information->clear();
        dsoe->m_Model->setRowCount(0);

        DSOEListMutex.lock();
        DSOEList.clear();
        DSOEListMutex.unlock();

    }else if (bHaveGetVersion ==false)
    {
    }
}
void  KeyviaReports2Widget::refreshSOEdata()
{
    if (bHaveGetVersion ==true)
    {
        wSOECurrentNo=0;
        if(soe->pBtnReturnNormal->isVisible())
            soe->on_pBtnReturnNoram_clicked();

        isSOEStartFlush = true;
        wSOECurrentNo = 0;
        soe->informationGBox->setTitle("");
        soe->information->clear();
        soe->m_Model->setRowCount(0);

        SOEListMutex.lock();
        SOECacheList.clear();
        SOEListMutex.unlock();

    }else if (bHaveGetVersion ==false)
    {
    }
}
void  KeyviaReports2Widget::runSOEdata()
{
    if(0 == wSOECurrentNo)
    {
        refreshSOEdata();
        return;
    }

    isSOEStartFlush = true;
}
void  KeyviaReports2Widget::runDSOEdata()
{
    if(0 == wDSOECurrentNo)
    {
        refreshDSOEdata();
        return;
    }

    isDSOEStartFlush = true;
}
void  KeyviaReports2Widget::stopSOEdata()
{

    isSOEStartFlush = false;
}
void  KeyviaReports2Widget::stopDSOEdata()
{

    isDSOEStartFlush = false;
}
void  KeyviaReports2Widget::cleanSOEdata()
{

        isSOEStartFlush = true;
        soe->informationGBox->setTitle("");
        soe->information->clear();
        soe->m_Model->setRowCount(0);



}
void  KeyviaReports2Widget::cleanDSOEdata()
{

        isDSOEStartFlush = true;
        dsoe->informationGBox->setTitle("");
        dsoe->information->clear();
        dsoe->m_Model->setRowCount(0);



}
void  KeyviaReports2Widget::ShowSOELine(int iNo)
{
   (void)iNo;
}
void  KeyviaReports2Widget::ShowSOENewLine()
{

}

void  KeyviaReports2Widget::initHMIData()
{
    wHMIRowCount = 0;       //当前的报告数
    hmievent->pBtnFreshStop->setText(tr("Clear"));

    if(hmievent->m_Model->rowCount()!=256)
    {
       hmievent->m_Model->setRowCount(256);

       for(int i=0; i<256;i++)
       {
           hmievent->reports->hideRow(i);
           hmievent->reports->setRowHeight(i,40);
       }
    }


    connect(hmievent->pBtnFreshStop,SIGNAL(clicked()),this,SLOT(cleanHMIdata()));
    connect(hmievent->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(showHMIFDreport(QModelIndex)));

}
void  KeyviaReports2Widget::timeOutHMI()
{

}
void  KeyviaReports2Widget::refreshHMIdata()
{

    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(!bHMILogFileInfoListRefresh)
        return;

    if(!this->isVisible())
        return;

    if(refreshHMILog)
        return;

    if(b_refreshHMItable)
        return;

    b_refreshHMItable=true;

   // qDebug()<<"refreshHMIdata"<<HMILogFileMessageList.length();

    QModelIndex s;
    QDateTime dateTime;

    if(iHMIlogLength<HMILogFileMessageList.length())
    {
        iHMIlogLength=HMILogFileMessageList.length();

        if(iHMIlogLength>255)
            iHMIlogLength=255;

        for(int i=0;i<iHMIlogLength;i++)
            if(iHMIlogLength<=255)
               hmievent->reports->showRow(i);

        hmievent->reports->setProperty("length",iHMIlogLength);
    }



    HMILogMutex.lock();

    bHMILogFileInfoListRefresh=false;

    //qDebug()<<"refreshHMIdata 2"<<HMILogFileMessageList.length()<<bStartHMIRefreshLogFileList;
    for(int i=0;i<HMILogFileMessageList.length(),i<256;i++)
    {
        s = hmievent->m_Model->index(i,0,QModelIndex());
        hmievent->m_Model->setData(s,i+1);

        QByteArray tmp;
        tmp.resize(64);
        if(i<HMILogFileMessageList.length())
           memcpy(tmp.data(),&(HMILogFileMessageList[i].title),64);

        QString str=QString::fromUtf8(tmp);

        s = hmievent->m_Model->index(i,1,QModelIndex());
        hmievent->m_Model->setData(s,str);



        s = hmievent->m_Model->index(i,2,QModelIndex());

        if(i<HMILogFileMessageList.length())
        dateTime.setMSecsSinceEpoch(HMILogFileMessageList[i].Time);

        if(i<HMILogFileMessageList.length())
        {
        if(HMILogFileMessageList[i].Time!=0)
            hmievent->m_Model->setData(s,dateTime.date().toString("yyyy-MM-dd") + dateTime.time().toString(" hh:mm:ss"));
        else
            hmievent->m_Model->setData(s,tr("NULL"));
        }
    }

    HMILogMutex.unlock();


    b_refreshHMItable=false;
    //qDebug()<<"refreshHMIdata 3";
}

void  KeyviaReports2Widget::cleanHMIdata()
{

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    QFile logListfile("/usr/local/log/log.list");

    if(logListfile.exists())
        logListfile.remove();


    QFile updatafilesh("/usr/updata/delLog.sh");
    if(updatafilesh.open(QIODevice::WriteOnly))
    {
        updatafilesh.write("cd /var/log/\n");
        updatafilesh.write("rm -f /var/log/*\n");
        updatafilesh.close();
        QProcess::execute("sh /usr/updata/delLog.sh");
    }


    iHMIlogLength=0;


    for(int i=0; i<256;i++)
    {
        hmievent->reports->hideRow(i);
        hmievent->reports->setRowHeight(i,40);
    }


}
void  KeyviaReports2Widget::showHMIFDreport(QModelIndex item)
{
    int relaynumber = item.row();
    if(HMILogFileMessageList.length() < relaynumber)
        return;

    QByteArray tmp;
    tmp.resize(64);
    memcpy(tmp.data(),&(HMILogFileMessageList[relaynumber].title),64);
    QString str(tmp);

    hmievent->informationGBox->setTitle(str);

    if(item.column() == 1)
        hmievent->show_detail_full_page();

    tmp.resize(0);
    tmp.resize(2240);
    memcpy(tmp.data(),(HMILogFileMessageList[relaynumber].details),2240);
    QString str2=QString::fromUtf8(tmp);

    hmievent->information->setPlainText(str2);
}
void  KeyviaReports2Widget::initWaveData()
{
//    disturbance->m_Model->delAlignLeftColumn(1);
//    disturbance->pBtnRun->setVisible(false);
//    disturbance->pBtnStop->setVisible(false);
//    disturbance->pBtnFreshStop->setVisible(false);
//    disturbance->pBtnRefresh->setVisible(true);
//    disturbance->pBtnRefresh->setText(tr("Read"));
//    disconnect(disturbance->pBtnRefresh,SIGNAL(clicked()),disturbance,SLOT(on_pBtnRefresh_clicked()));
//    connect(disturbance->pBtnClean,SIGNAL(clicked()),this,SLOT(cleanWavedata()));
//    connect(disturbance->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshWavedata()));



}

void  KeyviaReports2Widget::hideWaveAnalysisPage()
{
//    disturbance->reports->show();
//    disturbance->pBtnRefresh->setVisible(true);
//    disturbance->pBtnGo->setVisible(true);
//    disturbance->pLabelGo->setVisible(true);
//    disturbance->pLineEditGo->setVisible(true);
//    disturbance->pLabelItemCount->setVisible(true);
}

void  KeyviaReports2Widget::showWaveAnalysisPage()
{
//    disturbance->reports->hide();
//    disturbance->pBtnRefresh->setVisible(false);
//    disturbance->pBtnGo->setVisible(false);
//    disturbance->pLabelGo->setVisible(false);
//    disturbance->pLineEditGo->setVisible(false);
//    disturbance->pLabelItemCount->setVisible(false);
}

void  KeyviaReports2Widget::analysisWavedata(QModelIndex Waveitem)
{
 (void)Waveitem;
}

void  KeyviaReports2Widget::getWavedataFromMpu()
{
    emit getWaveCfgFileFromMpuSignal();
}
void  KeyviaReports2Widget::getWaveCfgFileFromMpu()
{

    if(!b_FinishedTransmit)
    {
        if(Bus_is_busy>50)
        {
            NoteBox(tr(""),tr("Bus is busy, Please try again later."),this,QMessageBox::Information);
            return;
        }
        else
        {
            Bus_is_busy++;
            QTimer::singleShot(100,this,SLOT(getWaveCfgFileFromMpu()));
            return;
        }
    }
    Bus_is_busy=0;

    QString fileName = wavefileName+".cfg";

    emit setTransmitThreadStatus(true);
    TFileTransmitMessage fileParam;
    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());
    fileParam.isDownload = false;
    startUploadFile(fileParam);

}
void  KeyviaReports2Widget::getWaveDatFileFromMpu()
{
    if(!b_FinishedTransmit)
    {
        if(Bus_is_busy>50)
        {
            NoteBox(tr(""),tr("Bus is busy,Please try again later."),this,QMessageBox::Information);
            return;
        }
        else
        {
            Bus_is_busy++;
            QTimer::singleShot(100,this,SLOT(getWaveDatFileFromMpu()));
            return;
        }
    }
    Bus_is_busy=0;


    QString fileName = wavefileName+".dat";
    emit setTransmitThreadStatus(true);
    TFileTransmitMessage fileParam;
    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());
    fileParam.isDownload = false;

    memset(ReadWaveDataName,0,sizeof(ReadWaveDataName));
    memcpy(ReadWaveDataName,fileParam.fileName,32);

    emit startTransmateDat();
    startUploadFile(fileParam);

}

void  KeyviaReports2Widget::refreshWavedata()
{
    emit setTransmitThreadStatus(true);
    TFileTransmitMessage fileParam;
    fileName = "DistList.ind";
    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());
    fileParam.isDownload = false;
    startUploadFile(fileParam);
}
void  KeyviaReports2Widget::cleanWavedata()
{
//    disturbance->m_Model->setRowCount(0);
}
void  KeyviaReports2Widget::pBtnsWaveCheckClicked()
{
}

void  KeyviaReports2Widget::finishUploadFile(bool ok)
{
    if (true == ok)
    {
        BYTE *pData = uploadFileData;
        char name[32];
        memcpy(name, uploadFileData, 32);
        QString strName =  QString(QLatin1String(name));

        DWORD dwLength = MAKEDWORD(MAKEWORD(pData[32],pData[33]), MAKEWORD(pData[34], pData[35]));
        if (wavefileName+".cfg" == strName)
        {

            QDir Dir(QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH + "/Wavelog/");
            if(!Dir.exists())
                Dir.mkdir(QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH + "/Wavelog/");

            QFile file(QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH + "/Wavelog/" +strName);
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36, dwLength);
                file.close();
                emit loadcfg();
            }
            else
            {
                qDebug()<<"download failed"<<strName;
            }
        }
        else if (wavefileName+".dat" == strName)
        {
            emit hideWavedataProcessBar();
            emit stopTransmateDat();
            QFile file(QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH + "/Wavelog/" +strName);
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36, dwLength);
                file.close();
                emit loaddat();
            }
            else
            {
                qDebug()<<"download failed"<<strName;
            }
        }
        else
        {
            QFile file(QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH + "/" +strName);
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36, dwLength);
                file.close();
                if (fileName == "DistList.ind")
                {
                    loadWaveList();
                }
            }
            else
            {
            }
        }
    }
    else
    {
        emit setTransmitThreadStatus(false);
    }
}

void  KeyviaReports2Widget::reloadWaveDatFile()
{
    emit getWaveDatFileFromMpuSignal();
}

void  KeyviaReports2Widget::loadWaveList()
{

}
void  KeyviaReports2Widget::setHistoryRowCount()
{
    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int count = 0;
    while(i.hasNext())
    {
        rmDisp = i.next();
        if (0x08 == (rmDisp.dwCtrlWord /*& 0x08*/))
        {
            count++;
            if (i.hasNext())
                i.next();
            if(i.hasNext())
                i.next();

        }
    }

    history->m_Model->setRowCount(count);

    pHistoryTimer=new QTimer(this);
    connect(pHistoryTimer, SIGNAL(timeout()), this, SLOT(timeOutHistory()));

    pHistoryTimer->start(10000);

    connect(history->pBtnRun,SIGNAL(clicked()),this,SLOT(runHistorydata()));
//    connect(history->pBtnStop,SIGNAL(clicked()),this,SLOT(stopHistorydata()));


    connect(history,SIGNAL(FreshDate()),this,SLOT(runHistorydata()));
//    connect(history,SIGNAL(StopDate()),this,SLOT(stopHistorydata()));

    connect(history->reports->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(showhistoryEInfo2(QModelIndex,QModelIndex)));
    connect(history->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(showhistoryEInfo(QModelIndex)));

    wHistoryRowCount=count;
    wDecHistory= (WORD *) malloc ( sizeof( WORD ) * count );
}

void  KeyviaReports2Widget::initHistoryData()
{
    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int n = 0;
    setHistoryRowCount();

    while((i.hasNext()) && (n < wHistoryRowCount))
    {
        QTime delayTime = QTime::currentTime().addMSecs(4);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents();
        }

        rmDisp = i.next();

        if((rmDisp.dwCtrlWord/* &0x08*/) == 0x08)
        {
            QModelIndex s;

            s = history->m_Model->index(n,0,QModelIndex());
            history->m_Model->setData(s,n+1);

            QString  str;
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                str= QString::fromUtf8(g_dbTranslator.GetBITr(n));
            }
            else
            {
                str = GetCorrectUnicode(QByteArray(rmDisp.strCHName));
            }

            s = history->m_Model->index(n,1,QModelIndex());
            history->m_Model->setData(s,str);


            str = GetCorrectUnicode(QByteArray(rmDisp.strSymbol));
            s = history->m_Model->index(n,2,QModelIndex());
            history->m_Model->setData(s,str);

            str = GetCorrectUnicode(QByteArray(rmDisp.strUnit));
            s = history->m_Model->index(n,4,QModelIndex());
            history->m_Model->setData(s,str);


            str = GetCorrectUnicode(QByteArray(rmDisp.strUnit));
            s = history->m_Model->index(n,3,QModelIndex());
            history->m_Model->setData(s,"");
            history->m_Model->item(n,3)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);


            str = GetCorrectUnicode(QByteArray(rmDisp.strUnit));
            s = history->m_Model->index(n,5,QModelIndex());
            history->m_Model->setData(s,"");
            history->m_Model->item(n,5)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);


            wDecHistory[n] = rmDisp.wDec;


            history->reports->setRowHeight(n,40);

            n++;

            if (i.hasNext())
                i.next();
            if(i.hasNext())
                i.next();

        }
    }
    history->pBtnRefresh->setVisible(true);
    history->pBtnFreshStop->setVisible(false);


    connect(history->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshhistorydata()));
}
void  KeyviaReports2Widget::refreshhistorydata()
{
    b_reciveHistoryMessage=false;
}

void  KeyviaReports2Widget::initTripCountData()
{
/********************************************/
// 1   （Relay Trip Counter）保护动作跳闸次数（2字节）
// 2   （Static Trip Counter）大电流保护动作跳闸次数（2字节）
// 3   （CB Trip Counter）断路器跳闸次数（2字节）
// 4   （Forward IOP Trip Counter）正向瞬时过流动作次数（2字节）
// 5   （Reverse IOP Trip Counter）负向瞬时过流动作次数（2字节）
// 6   （Forward OCP Trip Counter）正向延时过流动作次数（2字节）
// 7   （Reverse OCP Trip Counter）负向延时过流动作次数（2字节）
// 8   （ Forward ROR(INS) Trip Counter）正向增量INS保护动作次数（2字节）
// 9   （ Forward ROR(DEL) Trip Counter）正向增量DEL保护动作次数（2字节）
// 10   （ Reverse ROR(INS) Trip Counter）负向增量INS保护动作次数（2字节）
// 11   （ Reverse ROR(DEL) Trip Counter）负向增量DEL保护动作次数（2字节）
// 12   （ Thermal Overload Trip Counter）热过负荷动作次数（2字节）
// 13   （ Undervoltage Trip Counter）低压保护动作次数（2字节）
// 14   （ Overvoltage Trip Counter）过压保护动作次数（2字节）
// 15   （ Cable 1 Trip Counter）绝缘电缆1动作次数（2字节）
// 16   （ Cable 2 Trip Counter）绝缘电缆2动作次数（2字节）
// 17   （ Forward Rectifier 1 Trip Counter）正向整流1动作次数（2字节）
// 18   （ Reverse Rectifier 1 Trip Counter）负向整流1动作次数（2字节）
// 19   （ Forward Rectifier 2 Trip Counter）正向整流2动作次数（2字节）
// 20   （ Reverse Rectifier 2 Trip Counter）负向整流2动作次数（2字节）
// 21   （ Touch Voltage 1 Trip Counter）框架过压1动作次数（2字节）
// 22   （ Touch Voltage 2 Trip Counter）框架过压2动作次数（2字节）
// 23   （ Frame Leakage Current 1 Trip Counter）框架泄露电流1动作次数（2字节）
// 24   （ Frame Leakage Current2 Trip Counter）框架泄露电流2动作次数（2字节）
//     备用（8字节）
/*********************************************************************/



    for(int i = 0 ; i < TRIP_COUNT_ROW_COUNT ; i++)
    {
        wTripCounts[i] = -1;
    }
    QStringList tripcountName;
    QString DeviceNameFromMPUstr(moduleobject->DeviceNameList.DeviceNameFromMPU);

    if(isdcp3vld)
    {
        tripcountName<<tr("Contactor");
    }
    else
    {
        tripcountName<<tr("Relay");
    }


    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        enable=true;
    else
    {
        if(iMPUVersion>=10116)
            enable=true;
    }

    if(enable)
        tripcountName<< tr("Static Trip") << tr("CB Trip") << tr("Forward IOP") << tr("Reverse IOP")
                     <<tr("Forward OCP") << tr("Reverse OCP") << tr("Forward ROR(INS)") << tr("Forward ROR(DEL)") << tr("Reverse ROR(INS)")
                    <<tr("Reverse ROR(DEL)") << tr("Thermal Overload") << tr("Undervoltage") << tr("Overvoltage") << tr("Cable 1")
                   <<tr("Cable 2") << tr("Forward Rectifier 1") << tr("Reverse Rectifier 1") << tr("Forward Rectifier 2") << tr("Reverse Rectifier 2")
                  <<tr("Touch Voltage 1") << tr("Touch Voltage 2") << tr("Frame Leakage Current 1") << tr("Frame Leakage Current 2")<< tr("Frame Leakage Current 3") << tr("Frame Leakage Current 4")
                 <<tr("Impedance Protection")<<tr("Reserve Protection")<<tr("CB Break Count at Rated Current")<<tr("CB Break Count at High Current")
                <<tr("Reserve")<<tr("Reserve")<<tr("Reserve")<<tr("Reserve")<<tr("Reserve")<<tr("Reserve")<<tr("Reserve")<<tr("Reserve");
    else
        tripcountName<< tr("Static Trip") << tr("CB Trip") << tr("Forward IOP") << tr("Reverse IOP")
                     <<tr("Forward OCP") << tr("Reverse OCP") << tr("Forward ROR(INS)") << tr("Forward ROR(DEL)") << tr("Reverse ROR(INS)")
                    <<tr("Reverse ROR(DEL)") << tr("Thermal Overload") << tr("Undervoltage") << tr("Overvoltage") << tr("Cable 1")
                   <<tr("Cable 2") << tr("Forward Rectifier 1") << tr("Reverse Rectifier 1") << tr("Forward Rectifier 2") << tr("Reverse Rectifier 2")
                  <<tr("Touch Voltage 1") << tr("Touch Voltage 2") << tr("Frame Leakage Current 1") << tr("Frame Leakage Current 2")
                 <<tr("Impedance Protection")<<tr("Reserve Protection")<<tr("CB Break Count at Rated Current")<<tr("CB Break Count at High Current");
    //Relay NO show
    QModelIndex s;

    for(int i = 0 ; i < tripcount->m_Model->rowCount() ; i++)
    {

        s = tripcount->m_Model->index(i,0,QModelIndex());
        tripcount->m_Model->setData(s,i+1);

        s = tripcount->m_Model->index(i,1,QModelIndex());
        tripcount->m_Model->setData(s,tripcountName[i]);

        s = tripcount->m_Model->index(i,2,QModelIndex());
        tripcount->m_Model->setData(s,"");

        s = tripcount->m_Model->index(i,3,QModelIndex());
        tripcount->m_Model->setData(s,tr("Clear"));
        tripcount->reports->setRowHeight(i,40);
    }


    if(DeviceNameFromMPUstr=="DCP3")
    {
    }
    else if(isdcp3vld)
    {
        QModelIndex s;
        s = tripcount->m_Model->index(0,0,QModelIndex());
        tripcount->m_Model->setData(s,1);

        for(int i = 1 ; i < tripcount->m_Model->rowCount() ; i++)
        {
           s = tripcount->m_Model->index(i,0,QModelIndex());
           tripcount->m_Model->setData(s,i+1);

           tripcount->m_Model->item(i,0)->setEnabled(false);
           tripcount->m_Model->item(i,1)->setEnabled(false);
           tripcount->m_Model->item(i,2)->setEnabled(false);
           tripcount->m_Model->item(i,3)->setEnabled(false);
        }
    }
    connect(tripcount->reports->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(TCTripCountTableViewCurrentChanged(QModelIndex,QModelIndex)));
    connect(tripcount->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(TCTripCountTableViewClick(QModelIndex)));

    connect(tripcount->pBtnFreshStop,SIGNAL(clicked(bool)),this,SLOT(timeOutTC()));

    tripcount->pBtnFreshStop->setText( tr("Stop"));

    QTimer::singleShot(100, this, SLOT(timeOutTC()));

}
void  KeyviaReports2Widget::TCTripCountTableViewClick(QModelIndex item)
{
    int row = item.row();
    int column = item.column();

    if(isdcp3vld)
    {
        if(row!=0)
            return;
    }
    if( 3 == column )
    {
        tripcount->reports->setCurrentIndex(tripcount->m_Model->index(row,2));

        ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
        KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
        if(dlg->exec() != QDialog::Accepted)
        {
            ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

            return;
        }
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();


        TCTripClearN(convertTCTripRow(row,false));
    }
}
void  KeyviaReports2Widget::TCTripCountTableViewCurrentChanged(QModelIndex current, QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int row = item.row();
    tripcount->showInfoLabelStr(tripcount->m_Model->item(row,1)->text());

}
int  KeyviaReports2Widget::convertTCTripRow(int row,bool direction)
{
    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        enable=true;
    else
    {
        if(iMPUVersion>=10116)
            enable=true;
    }

    if(enable)
    {
        if(direction)
        {
            if(row>=24&&row<=27)
                return row+=2;
            else if(row==28||row==29)
                return row-=4;
            else
                return row;
        }
        else
        {
            if(row>=26&&row<=29)
                return row-=2;
            else if(row==24||row==25)
                return row+=4;
            else
                return row;
        }
    }
    else
        return row;

}

void  KeyviaReports2Widget::TCTripClearN(int row)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_TRIPCOUNTCLEAR;
    for(int i = 0 ; i < TRIP_COUNT_ROW_COUNT ; i++)
    {
        message.data[i*2 ] = LOBYTE(wTripCounts[i]);
        message.data[i*2 +1] = HIBYTE(wTripCounts[i]);
    }

    message.data[row*2 ] = LOBYTE(0);
    message.data[row*2 +1] = HIBYTE(0);

    emit sendReportMessage(message);
    QTimer::singleShot(1000, this, SLOT(timeOutTC()));
}
void  KeyviaReports2Widget::pbtnClearTripCountClickd()
{

}
void  KeyviaReports2Widget::TCRelayTripClear()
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
void  KeyviaReports2Widget::TCCBTripClear()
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
void  KeyviaReports2Widget::TCHCTripClear()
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
void  KeyviaReports2Widget::refreshtripcount()
{

    if(!bFinishLoadWidget)//没构建完毕，不刷新
        return;

    if(tr("Read")==tripcount->pBtnFreshStop->text())
      return;


    if(b_reciveTtripcountMessage)
        return;

    if(b_reciveTtripcountMessage)
        return;

    if(!b_startflag&&this->isHidden())    //reduce freq when hidden after startup
    {
        if(i_CountofDelaytripcountMessageWhenHidden<15)
        {
            i_CountofDelaytripcountMessageWhenHidden++;
            return;
        }
        else
        {
            i_CountofDelaytripcountMessageWhenHidden=0;
        }

    }
    else                                 //nomal mode.retry when send message to mpu but not get message from mpu (5s)
    {
        if(b_sendTtripcountMessage)
        {
            if(i_CountofDelaytripcountMessage>5)
            {
                i_CountofDelaytripcountMessage=0;
            }
            else
            {
                i_CountofDelaytripcountMessage++;
                return;
            }
        }
    }

    b_sendTtripcountMessage=true;

    TRXMessage message;
    message.type = 0;
    message.id = ID_TRIPCOUNT;
    emit sendReportMessage(message);


}

void  KeyviaReports2Widget::timeOutTC()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_TRIPCOUNT;
    emit sendReportMessage(message);

}
void  KeyviaReports2Widget::receiveReportMessage(TRXMessage message)
{

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(!bFinishLoadWidget)
      return;              //reini时预防崩溃

   // qDebug()<<message.data.mid(0,16).toHex();


    if(message.id == ID_TRIPREPORT)
    {


        b_reciveTRIPREMessage=true;

        TRelayEventStruct tripEvent;
        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);
        WORD wSubReportCount = MAKEWORD(data[17],data[18]);

        //状态有效
        if (0x20 == (data[10]&0x20))
        {
            qDebug()<<"ID_TRIPREPORT not right";
            return;
        }

        WORD ReportActionMax=0;
        if(wReportActionMax==0)
            ReportActionMax=127;
        else
            ReportActionMax=wReportActionMax;

        if((wStart != wTripReportCurrentNo))
        {
            if(wCount==0)
            {
            }
            b_reciveTRIPREMessage=false;


            return;
        }

        if(wCount == 0)
        {
            if(b_fristgettrip)
            {
              if(wTripReportCurrentNo!=0)
                 wTripReportCurrentNo=0;
            }
            b_reciveTRIPREMessage=false;
            b_sendTRIPREMessage=false;
            b_canCheckTRIPREMList=true;
            return;
        }


        b_canCheckTRIPREMList=false;
        b_sendTRIPREMessage=false;

        WORD  wInf=65535;        //inf号
        WORD  wStatus;          //状态。1：动作产生；0：动作复归
        WORD  wFDCount;         //故障电量个数
        TAbsTime tAbsTime;

        WORD  wFDIndex;         //故障电量索引
        float fFDdata;          //故障电量数值

        RelayEventListMutex.lock();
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

            //分报告中的故障电量列表
            for(int j = 0; j < wFDCount; j++)
            {
                //处理故障电量
                DWORD dwTemp;
                wFDIndex=MAKEWORD(data[wDataOffset+j*6+31],data[wDataOffset+j*6+32]);
                dwTemp=MAKEDWORD(MAKEWORD(data[wDataOffset+j*6+33],data[wDataOffset+j*6+34]), MAKEWORD(data[wDataOffset+j*6+35],data[wDataOffset+j*6+36]));

                float *fFDdatatemp;
                fFDdatatemp=(float*)&dwTemp;
                fFDdata =*fFDdatatemp;
                relayeventhead.FD_vector[j].nFDIndex = wFDIndex; //故障电量索引
                relayeventhead.FD_vector[j].fFDdata = fFDdata;   //故障电量数值
            }
            tripEvent.RelayEventVect.append(relayeventhead);    //添加故障结构
            wDataOffset += (12+wFDCount*6);
         }
        tripEvent.nSection = wSubReportCount; //分报告数
        //zjm 18.4.4倒叙存储，最新的存放在0位置
        RelayEventList.insert(0,tripEvent);

        if(RelayEventList.length()>ReportActionMax)
        {
           RelayEventList.removeLast();
        }

        RelayEventListMutex.unlock();

        b_refreshTRIPtable=true;

        //存储完成
        wTripReportCurrentNo++;

        b_fristgettrip=false;
        b_reciveTRIPREMessage=false;

        QTimer::singleShot(1,this,SLOT(timeOutTrip()));
    }
    else if(message.id == ID_ALARMREPORT)
    {

        b_reciveAlarmMessage=true;

        TAlarmEventStruct alarmEvent;
        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if (0x20 == (data[10]&0x20))
        {
            return;
        }


        if((wStart != wAlarmReportCurrentNo))
        {
            if(wCount==0)
            {

            }
            b_reciveAlarmMessage=false;
            return;
        }
        else
        {
            if(wCount == 0)
            {
                b_reciveAlarmMessage=false;
                b_sendAlarmMessage=false;
                b_canCheckAlarmList=true;
                return;
            }


        }

        b_canCheckAlarmList=false;
        b_sendAlarmMessage=false;

        WORD  wInf;             //inf号
        WORD  wStatus;          //状态。1：动作产生；0：动作复归
        WORD  wFDCount;         //故障电量个数
        TAbsTime tAbsTime;

        WORD  wFDIndex;         //故障电量索引
        float fFDdata;          //故障电量数值

        AlarmEventListMutex.lock();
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

            for(int j = 0; j < wFDCount; j++)
            {
                //处理故障电量
                DWORD dwTemp;
                wFDIndex=MAKEWORD(data[wDataOffset+j*6+29],data[wDataOffset+j*6+30]);
                dwTemp=MAKEDWORD(MAKEWORD(data[wDataOffset+j*6+31],data[wDataOffset+j*6+32]), MAKEWORD(data[wDataOffset+j*6+33],data[wDataOffset+j*6+34]));

                float *fFDdatatemp;
                fFDdatatemp=(float*)&dwTemp;
                fFDdata =*fFDdatatemp;

                relayeventhead.FD_vector[j].nFDIndex = wFDIndex; //故障电量索引
                relayeventhead.FD_vector[j].fFDdata = fFDdata;   //故障电量数值
            }
            alarmEvent.TAlarmEvent = relayeventhead;    //添加故障结构
            wDataOffset += (12+wFDCount*6);

            alarmEvent.nSection = 1; //分报告数
            //zjm 18.4.8 倒叙显示
            AlarmEventList.insert(0,alarmEvent);

            WORD ReportAlarmMax=0;
            if(wReportAlarmMax==0)
                ReportAlarmMax=127;
            else
                ReportAlarmMax=wReportAlarmMax;

            if(AlarmEventList.length()>ReportAlarmMax)
            {
               AlarmEventList.removeLast();
            }

            //存储完成
            b_refreshAlarmtable=true;
            wAlarmReportCurrentNo++;

        }

        AlarmEventListMutex.unlock();
        b_reciveAlarmMessage=false;

        QTimer::singleShot(1,this,SLOT(timeOutAlarm()));

    }
    else if(message.id == ID_PROTECTEVENT)
    {

       b_reciveProtectionMessage=true;

        TAlarmEventStruct protectionEvent;
        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);


        if (0x20 == (data[10]&0x20))
        {
            return;
        }

        if((wStart != wProtectionReportCurrentNo))
        {
            if(wCount==0)
            {
            }
            b_reciveProtectionMessage=false;
            return;
        }

        if(wCount == 0)
        {
            b_reciveProtectionMessage=false;
            b_sendProtectionMessage=false;
            b_canCheckProtectionList=true;
            return;
        }
        b_canCheckProtectionList=false;
        b_sendProtectionMessage=false;

        WORD  wInf;             //inf号
        WORD  wStatus;          //状态。1：动作产生；0：动作复归
        WORD  wFDCount;         //故障电量个数
        TAbsTime tAbsTime;

        WORD  wFDIndex;         //故障电量索引
        float fFDdata;          //故障电量数值

        ProtectionEventListMutex.lock();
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

            for(int j = 0; j < wFDCount; j++)
            {
                //处理故障电量
                DWORD dwTemp;
                wFDIndex=MAKEWORD(data[wDataOffset+j*6+29],data[wDataOffset+j*6+30]);
                dwTemp=MAKEDWORD(MAKEWORD(data[wDataOffset+j*6+31],data[wDataOffset+j*6+32]), MAKEWORD(data[wDataOffset+j*6+33],data[wDataOffset+j*6+34]));

                float *fFDdatatemp;
                fFDdatatemp=(float*)&dwTemp;
                fFDdata =*fFDdatatemp;
                relayeventhead.FD_vector[j].nFDIndex = wFDIndex; //故障电量索引
                relayeventhead.FD_vector[j].fFDdata = fFDdata;   //故障电量数值
            }
            protectionEvent.TAlarmEvent = relayeventhead;    //添加故障结构
            wDataOffset += (12+wFDCount*6);

            protectionEvent.nSection = 1; //分报告数
            ProtectionEventList.insert(0,protectionEvent);


            WORD ReportProtectionMax=0;
            if(wReportProtectionMax==0)
                ReportProtectionMax=255;
            else
                ReportProtectionMax=wReportProtectionMax;

            if(ProtectionEventList.length()>ReportProtectionMax)
            {
               ProtectionEventList.removeLast();
               ProtectionEvent->m_Model->removeRow(ProtectionEvent->m_Model->rowCount()-1);
            }
            QModelIndex s;
            ProtectionEvent->m_Model->insertRow(0);
            s = ProtectionEvent->m_Model->index(0,0,QModelIndex());
            ProtectionEvent->m_Model->setData(s,1);


            //显示为倒叙，最新收到的显示为1
            int length = ProtectionEvent->m_Model->rowCount();
            for(int i = 0 ; i < length ; i++)
            {
                s = ProtectionEvent->m_Model->index(i,0,QModelIndex());
                ProtectionEvent->m_Model->setData(s,i+1);
                ProtectionEvent->reports->setRowHeight(i,40);
            }



            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                strTmp =QString::fromUtf8( g_dbTranslator.GetReTr(wInf));
            }
            else
            {
                strTmp =QString( GetRENameFormInf(wInf));
            }

            if(true == strTmp.isEmpty())
            {
                strTmp = QString( GetRENameFormInf(wInf));

                if(true == strTmp.isEmpty())
                {
                   strTmp = QString("Inf:")+QString::number(wInf);
                }
            }
            s = ProtectionEvent->m_Model->index(0,1,QModelIndex());
            ProtectionEvent->m_Model->setData(s,strTmp);

            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);
            s = ProtectionEvent->m_Model->index(0,2,QModelIndex());
            ProtectionEvent->m_Model->setData(s,strTmp);
            //存储完成
            wProtectionReportCurrentNo++;
        }

        ProtectionEventListMutex.unlock();

        b_reciveProtectionMessage=false;
        QTimer::singleShot(1,this,SLOT(timeOutProtection()));

    }
    else if(message.id == ID_OPERATOREVENT)
    {


        b_reciveOperateMessage=true;

        OperateRecord operateEvent;
        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if (0x20 == (data[10]&0x20))
        {
            return;
        }


        if((wStart != wOperationCurrentNo))
        {
            if(wCount==0)
            {

            }
            b_reciveOperateMessage=false;
            return;
        }

        if(wCount == 0)
        {
            b_reciveOperateMessage=false;
            b_sendOperateMessage=false;
            b_canCheckOperateList=true;
            return;
        }
        b_canCheckOperateList=false;
        b_sendOperateMessage=false;


        WORD   wClass;            //操作类型
        DWORD  dwOperator;	  //操作源
        DWORD  dwValue;        //操作值dwFirstCode;       //码1
        DWORD  dwAttr;         //操作属性dwSecCode;         //码2
        TAbsTime tAbsTime;


        OperateRecListMutex.lock();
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

            if(OperateRecList.length()>255)
            {
               OperateRecList.removeLast();
            }

            if(7==wClass)
            {
                strTmp = GetTimeFormData(operateEvent.absTime);
                ((MainWindow *)pKeyviaMainWindow)->qslastTimeSettingBeingChanged=strTmp;
                emit SettingBeingChanged();
            }

            wDataOffset += 20;

            wOperationCurrentNo++;

        }

        OperateRecListMutex.unlock();
        b_refreshOperatetable=true;

        b_reciveOperateMessage=false;

        QTimer::singleShot(1,this,SLOT(timeOutOperate()));

    }
    else if(message.id == ID_SOE)
    {

        b_reciveSOEMessage=true;
        SOE_Struct soeEvent;
        SOE_Cache_Struct soeCacheEvent;

        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if (0x20 == (data[10]&0x20))
        {
            return;
        }

        if((wStart != wSOECurrentNo))
        {
            if(wCount==0)
            {


            }
            b_reciveSOEMessage=false;
            return;
        }

        if(wCount == 0)
        {
            b_reciveSOEMessage=false;
            b_sendSOEMessage=false;
            b_canCheckSOEList=true;
            return;
        }
        b_canCheckSOEList=false;
        b_sendSOEMessage=false;


        WORD  wIndex;          //索引号
        BYTE  bValue;          //变化状态
        TAbsTime tAbsTime;

        //依次读取分报告

        SOEListMutex.lock();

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



            strTmp="";
            if(moduleobject->m_TNameConfTable.wBICount!=0)
            {
                bool ok = true;
                strTmp = moduleobject->GetBIName(wIndex,&ok);
                if(ok == false)
                {
                    QByteArray arry;
                    if(wIndex<moduleobject->KF130_BIList.length())
                    {
                    arry.append(moduleobject->KF130_BIList.at(wIndex).strCHName,MAX_NAME_LEN);
                    strTmp = GetCorrectUnicode(QByteArray(arry));
                    }
                }
            }
            else if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                strTmp = QString::fromUtf8(g_dbTranslator.GetBITr(wIndex));
            }
            else
            {
                if(wIndex<moduleobject->KF130_BIList.length())
                {
                QByteArray arry;
                arry.append(moduleobject->KF130_BIList.at(wIndex).strCHName,MAX_NAME_LEN);
                strTmp = GetCorrectUnicode(QByteArray(arry));
                }
            }

            memset(&soeCacheEvent,0,sizeof(SOE_Cache_Struct));

            memcpy(soeCacheEvent.cColumnAt1,strTmp.toUtf8().data(),(64<strTmp.toUtf8().size())?64:strTmp.toUtf8().size());

            if(1 == bValue)
            {
                strTmp = ("0->1");
            }
            else
            {
                strTmp = ("1->0");
            }
            memcpy(soeCacheEvent.cColumnAt2,strTmp.toUtf8().data(),(16<strTmp.toUtf8().size())?16:strTmp.toUtf8().size());
            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);
            memcpy(soeCacheEvent.cColumnAt3,strTmp.toUtf8().data(),(64<strTmp.toUtf8().size())?64:strTmp.toUtf8().size());

            SOECacheList.insert(0,soeCacheEvent);
            //存储完成
            wDataOffset += 9;
            wSOECurrentNo++;
        }

        while(SOECacheList.length()>1023)
        {
            SOECacheList.removeLast();
        }

        SOEListMutex.unlock();


        b_reciveSOEMessage=false;
        b_refreshSOEtable=true;
        QTimer::singleShot(1,this,SLOT(timeOutSOE()));
    }
    else if(message.id == ID_DSOE)
    {

        b_reciveDSOEMessage=true;

        QByteArray data = message.data;
        WORD wDataOffset = 0;
        QString strTmp;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if (0x20 == (data[10]&0x20))
        {
            return;
        }



        if((wStart != wDSOECurrentNo))
        {
            if(wCount==0)
            {


            }
            b_reciveDSOEMessage=false;
            return;
        }

        if(wCount == 0)
        {
            b_reciveDSOEMessage=false;
            b_sendDSOEMessage=false;
            b_canCheckDSOEList=true;
            return;
        }
        b_canCheckDSOEList=false;
        b_sendDSOEMessage=false;


        WORD  wIndex;          //索引号
        BYTE  bValue;          //变化状态
        TAbsTime tAbsTime;
        SOE_Cache_Struct soeCacheEvent;

        //依次读取分报告


        DSOEListMutex.lock();

        for(int i = 0; i < wCount; i++)//wReportCount代表分报告个数
        {
            wIndex = MAKEWORD(data[wDataOffset+17],data[wDataOffset+18]);
            bValue = data[wDataOffset+19];

            WORD wLoLo   = MAKEWORD(data[wDataOffset+20],data[wDataOffset+21]);
            WORD wLoHi   = MAKEWORD(data[wDataOffset+22],data[wDataOffset+23]);
            tAbsTime.Hi   = MAKEWORD(data[wDataOffset+24],data[wDataOffset+25]);
            tAbsTime.Lo  =  MAKEDWORD(wLoLo,wLoHi);


            strTmp="";

            if(moduleobject->m_TNameConfTable.wDBICount!=0)
            {
                bool ok = true;
                strTmp = moduleobject->GetDBIName(wIndex,&ok);
                if(ok == false)
                {
                    if(wIndex<moduleobject->KF130_DBIList.length())
                    {
                    QByteArray arry;

                    arry.append(moduleobject->KF130_DBIList.at(wIndex).strCHName,MAX_NAME_LEN);
                    strTmp = GetCorrectUnicode(QByteArray(arry));
                    }
                }
            }
            else
            {
                QByteArray arry;
                if(wIndex<moduleobject->KF130_DBIList.length())
                {
                arry.append(moduleobject->KF130_DBIList.at(wIndex).strCHName,MAX_NAME_LEN);
                strTmp = GetCorrectUnicode(QByteArray(arry));
                }
            }

            memset(&soeCacheEvent,0,sizeof(SOE_Cache_Struct));

            memcpy(soeCacheEvent.cColumnAt1,strTmp.toUtf8().data(),(64<strTmp.toUtf8().size())?64:strTmp.toUtf8().size());

            if(0 == bValue)
            {
                strTmp = ("00");
            }
            else if(1 == bValue)
            {
                strTmp = ("01");
            }
            else if(2 == bValue)
            {
                strTmp = ("10");
            }
            else if(3 == bValue)
            {
                strTmp = ("11");
            }
            memcpy(soeCacheEvent.cColumnAt2,strTmp.toUtf8().data(),(16<strTmp.toUtf8().size())?16:strTmp.toUtf8().size());
            //载入时间列
            strTmp = GetTimeFormData(tAbsTime);

            memcpy(soeCacheEvent.cColumnAt3,strTmp.toUtf8().data(),(64<strTmp.toUtf8().size())?64:strTmp.toUtf8().size());
            //存储完成
            wDataOffset += 9;
            wDSOECurrentNo++;
            DSOECacheList.insert(0,soeCacheEvent);

//            qDebug()<<wDSOECurrentNo<<soeCacheEvent.cColumnAt1<<soeCacheEvent.cColumnAt2<<soeCacheEvent.cColumnAt3;

        }



        while(DSOECacheList.length()>1023)
        {
            DSOECacheList.removeLast();
        }

        DSOEListMutex.unlock();


        b_reciveDSOEMessage=false;
        b_refreshDSOEtable=true;


        QTimer::singleShot(1,this,SLOT(timeOutDSOE()));



    }
    else if(message.id == ID_TRIPCOUNT)
    {

        b_sendTtripcountMessage=true;
        b_reciveTtripcountMessage=true;

         QByteArray data = message.data;
         if (0x20 == (data[10]&0x20))
         {
             return ;
         }

         for(int i = 0 ; i < TRIP_COUNT_ROW_COUNT; i ++)
         {
             wTripCounts[i] = MAKEWORD(data[13 + 2*i], data[14 + 2 *i]);
         }
         QModelIndex s;

         for(int i = 0 ; i < tripcount->m_Model->rowCount(); i ++)
         {
             s = tripcount->m_Model->index(convertTCTripRow(i,true),2,QModelIndex());
             tripcount->m_Model->setData(s,wTripCounts[i]);
             QString DeviceNameFromMPUstr(moduleobject->DeviceNameList.DeviceNameFromMPU);

             if(DeviceNameFromMPUstr=="DCP3")
             {
              tripcount->m_Model->item(i,3)->setForeground(QBrush(QColor(0,0,0)));
             }
             else if(isdcp3vld)
             {
                 if(i==0)
                   tripcount->m_Model->item(i,3)->setForeground(QBrush(QColor(0,0,0)));
                 else if(i>24)
                     continue;
             }

         }

         b_reciveTtripcountMessage=false;
     }
    else if(message.id == ID_HISTORYDATA)
    {


        long lRMValue;
        double dRMValue;
        QString strTemp;
        QByteArray data = message.data;
        for(int i= 0; i < wHistoryRowCount; i++)
        {

            memcpy(&lRMValue, data.data() + 10 * i + 14, 4);

            dRMValue = (float)lRMValue;
            for (int j = 0; j < wDecHistory[i]; j++)
            {
                dRMValue = dRMValue/10;
            }
            switch(wDecHistory[0])
            {
            case 0:
                strTemp =  QString::number(dRMValue, 'f', 0);
                break;
            case 1:
                strTemp =  QString::number(dRMValue, 'f', 1);
                break;
            case 2:
                strTemp =  QString::number(dRMValue, 'f', 2);
                break;
            case 3:
                strTemp =  QString::number(dRMValue, 'f', 3);
                break;
            case 4:
                strTemp =  QString::number(dRMValue, 'f', 4);
                break;
            default:
                strTemp =  QString::number(dRMValue, 'f', 5);
                break;
            }
            history->m_Model->item(i, 3)->setText(strTemp);

            strTemp = GetTimeStringFormData(data.data() + 10 * i + 18, 6);

            history->m_Model->item(i, 5)->setText(strTemp);
        }

        b_reciveHistoryMessage=true;

        //qDebug()<<"get";

    }
}
QString KeyviaReports2Widget::GetBINameFormIndex(WORD index)
{
    QString name;

    if(moduleobject->KF130_BIList.count() > index)
    {
        if(moduleobject->m_TNameConfTable.wBICount!=0)
        {
            bool ok = true;
            name = moduleobject->GetBIName(index,&ok);

            if(ok == false)
            {
                QByteArray arry;
                arry.append(moduleobject->KF130_BIList.at(index).strCHName,MAX_NAME_LEN);
                name = GetCorrectUnicode(QByteArray(arry));
            }
        }
        else  if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            name = QString::fromUtf8(g_dbTranslator.GetBITr(index));
        }
        else
        {
            QByteArray arry;
            arry.append(moduleobject->KF130_BIList.at(index).strCHName,MAX_NAME_LEN);
            name = GetCorrectUnicode(QByteArray(arry));
        }
    }

    return name;
}
//根据inf号寻找动作名词名称
QString KeyviaReports2Widget::GetRENameFormInf(WORD Inf)
{
    QString name;

        T130_RE_Disp reDisp;
        QList<T130_RE_Disp> *list = &(moduleobject->KF130_REList);
        QListIterator<T130_RE_Disp> i(*list);

        while(i.hasNext())
        {
            reDisp = i.next();
            if(Inf == reDisp.wInf)
            {
                name = GetCorrectUnicode(QByteArray(reDisp.strCHName));
                return name;
            }
        }

    return name;
}
T130_RM_Disp KeyviaReports2Widget::GetFDFormIndex(WORD index)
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


QString KeyviaReports2Widget::OperationEventName(WORD wClass)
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
        name = tr("DI modified");
        break;
    case 17:
        name = tr("Original Energy modified");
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
    case 22:
        name = tr("GOOSE sub change");
        break;
    case 31:
        name = tr("Power fluctuations/5s");
        break;
    case 32:
        name = tr("HMI Start");
        break;
    default:
        name = QString("Unknown: 0x%1").arg(wClass, 0, 16);
        break;
    }

    return name;
}

QString KeyviaReports2Widget::OperateOperator(DWORD dwOperator, WORD wClass)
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

QString KeyviaReports2Widget::OperateValue(int dwValue, WORD wClass,int dwAttr)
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

    case 22:
     {
        result = tr("Goose status :%1 %2").arg(dwValue).arg(dwAttr);
        break;
     }
    case 23:
     {
        QString strName;
        strName = tr("DPI index");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;

        break;
     }
    case 31:
     {
        QString strName;
        strName = tr("Count‌");
        temp = QString(": %1").arg(dwValue);
        result = strName + temp;

        break;
     }
    case 32:
     {
        QString strName;
        strName = tr("Start Type");
        if(dwValue==1)
            temp=":Power On";
        else         if(dwValue==2)
            temp=":WDOG";
        else
            temp = QString(": %1").arg(dwValue);

        result = strName + temp;

        break;
     }
    }

    if (result.isEmpty())
    {
        result = tr("Unknown") + ": " +  QString("0x%1").arg(dwValue, 0, 16);
    }

    return result;

}

QString KeyviaReports2Widget::OperateAttr(int dwAttr, WORD wClass)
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
    case 23:
    {

        if(dwAttr==0)
            result = tr("Open")+QString::number(dwAttr);
        else if(dwAttr==1)
            result = tr("Close")+QString::number(dwAttr);
        else if(dwAttr==2)
            result = tr("Close")+QString::number(dwAttr);
        else if(dwAttr==3)
            result = tr("Fault")+QString::number(dwAttr);
        else
            result = tr("Unknown");

    }
        break;
    case 31:
    {
        result =" ";
    }
    break;
    case 32:
    {
        result =" ";
    }
    break;
    }


    if (result.isEmpty())
    {
        result = tr("Unknown") + ": " +  QString("0x%1").arg(dwAttr, 0, 16);
    }

    return result;
}

QString KeyviaReports2Widget::GetTimeFormData(TAbsTime stTime)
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

    dataTime.setMSecsSinceEpoch(allTime);
    timeString =  dataTime.toString("yyyy/MM/dd hh:mm:ss:");
    msec = dataTime.time().msec();
    timeString += QString::number(msec, 10);

    return timeString;
}
void  KeyviaReports2Widget::test()
{
    KeyviaDebug()<< "";
}
void  KeyviaReports2Widget::hideHMItab()
{

}
void  KeyviaReports2Widget::showHMItab()
{

}
void  KeyviaReports2Widget::showHMICrashInfo()
{

    hmievent->informationGBox->setTitle("HMI Crash Log");
    hmievent->show_detail_full_page();

    QFile file("/usr/local/log/SystemError.txt");

    if(file.open(QIODevice::ReadOnly))
    {

        QByteArray sFileDate;

        if(file.size()>10240)
        {
            file.seek(file.size()-10240);
            sFileDate=file.read(10240);
        }
        else
        {
          sFileDate=file.readAll();
        }

        file.close();

        hmievent->information->setPlainText(QString::fromUtf8(sFileDate));
    }



}


void  KeyviaReports2Widget::pBtnSaveFileToUSBClicked()
{

    QFile systemErrorfile("/usr/local/log/SystemError.txt");
    if(!systemErrorfile.exists())
    {
        systemErrorfile.open(QIODevice::WriteOnly);
        systemErrorfile.close();
    }


    QFile updatafilesh("/usr/local/log/tarfile.sh");
    updatafilesh.open(QIODevice::WriteOnly);
    updatafilesh.write("cd /usr/local/log/\n");
//    updatafilesh.write("tar -zcvf hmicrashlog.tar.gz SystemError.txt\n");
    updatafilesh.write("tar -zcvf hmicrashlog.tar.gz log2.list\n");
    updatafilesh.close();

    QProcess::execute("sync");

    int ok=QProcess::execute("sh /usr/local/log/tarfile.sh");

    if(ok!=0)
    {
        NoteBox(QString(""),tr("Creat hmiCrashLog failed!"),this,QMessageBox::Information);
       return;
    }

    QDateTime dateTime=QDateTime::currentDateTime();
    QString fileName="hmicrashlog"+dateTime.date().toString("yyMMdd") + dateTime.time().toString("hhmmss")+".tar.gz";


    TFileTransmitMessage fileParam;
    QByteArray array = fileName.toLatin1();
    memset(fileParam.fileName, 0, 32);
    memcpy(fileParam.fileName, array.data(), array.size());

    QFile backfile("/usr/local/log/hmicrashlog.tar.gz");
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
    startUploadFile(fileParam);


}
bool KeyviaReports2Widget::mallocRows(KeyviaTableWidget *table)
{
    table->setRowCount(100 + table->rowCount());
    for(int i = 0 ; i< 100;i ++)
    {
        table->setRowHidden(table->rowCount()-i-1,true);
    }
    unusedRowsLeft = 100;
    return true;
}
int  KeyviaReports2Widget::showRow(KeyviaTableWidget *table)
{
    if(unusedRowsLeft <= 0)
        mallocRows(table);
    table->setRowHidden(table->rowCount()-unusedRowsLeft,false);
    unusedRowsLeft--;

    emit test(table->rowCount()-unusedRowsLeft);
    return table->rowCount()-unusedRowsLeft-1;

}
QString KeyviaReports2Widget::rowText(KeyviaTableWidget *table,int row ,int col)
{
    QString l = table->item(row ,col)->text();
    return l;
}

void  KeyviaReports2Widget::setHideThisPage()
{

    if(this->isHidden())
        return;

    this->setHidden(true);
    ((MainWindow*)(this->parent()->parent()))->showMain();

    emit reflashWhenHidden();
}


void  KeyviaReports2Widget::setshowThisPage()
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;



    this->setHidden(false);
    refreshHMILog=true;



    if(bDebugMode)
    {
        hmievent->pBtnSaveFileToUSB->setVisible(true);
        hmievent->pBtnShowCrashLog->setVisible(true);
    }
    else
    {
        hmievent->pBtnSaveFileToUSB->setVisible(false);
        hmievent->pBtnShowCrashLog->setVisible(false);
    }

    tripReport->on_pBtnReturnNoram_clicked();
    alarmReport->on_pBtnReturnNoram_clicked();
    ProtectionEvent->on_pBtnReturnNoram_clicked();
    operation->on_pBtnReturnNoram_clicked();
    hmievent->on_pBtnReturnNoram_clicked();

}

void  KeyviaReports2Widget::waitingForTransmitFinished()
{
     b_FinishedTransmit=false;
}

void  KeyviaReports2Widget::TransmitFinished()
{
     b_FinishedTransmit=true;
}

void  KeyviaReports2Widget::on_EnterKeyPressed()
{
    if(!bFinishLoadWidget)
      return;

    if(bOnTimerTask)
        return;



        if(tripReport->reports->hasFocus())
            emit tripReport->reports->clicked(
                    tripReport->reports->selectionModel()->currentIndex());
        else if(alarmReport->reports->hasFocus())
            emit alarmReport->reports->clicked(
                    alarmReport->reports->selectionModel()->currentIndex());
        else if(ProtectionEvent->reports->hasFocus())
            emit ProtectionEvent->reports->clicked(
                    ProtectionEvent->reports->selectionModel()->currentIndex());
        else if(soe->reports->hasFocus())
            emit soe->reports->clicked(
                    soe->reports->selectionModel()->currentIndex());
        else if(tripcount->reports->hasFocus())
            emit tripcount->reports->clicked(
                    tripcount->reports->selectionModel()->currentIndex());
        else if(hmievent->reports->hasFocus())
            emit hmievent->reports->clicked(
                    hmievent->reports->selectionModel()->currentIndex());
        else if(operation->reports->hasFocus())
            emit operation->reports->clicked(
                    operation->reports->selectionModel()->currentIndex());
}

#if 1
void  KeyviaReports2Widget::keyReleaseEvent(QKeyEvent *event)
{

    if(!bFinishLoadWidget)
    {
      QWidget::keyReleaseEvent(event);
      return;
    }

     switch (event->key())
     {
     case Qt::Key_ChannelUp:
         break;

     case Qt::Key_ChannelDown:
         break;
     case Qt::Key_Tab://数字键盘的Tab键
         break;
     case Qt::Key_Return://数字键盘的Enter键
     case Qt::Key_Enter://Enter键
     {
#if 1
         //qDebug()<<"keyReleaseEvent";
         if((bFinishLoadWidget)&&(!bOnTimerTask))
         {
             //qDebug()<<"keyReleaseEvent 2";

             if(tripReport->reports->hasFocus())
                 emit tripReport->reports->clicked(
                         tripReport->reports->selectionModel()->currentIndex());
             else if(alarmReport->reports->hasFocus())
                 emit alarmReport->reports->clicked(
                         alarmReport->reports->selectionModel()->currentIndex());
             else if(ProtectionEvent->reports->hasFocus())
                 emit ProtectionEvent->reports->clicked(
                         ProtectionEvent->reports->selectionModel()->currentIndex());
             else if(soe->reports->hasFocus())
                 emit soe->reports->clicked(
                         soe->reports->selectionModel()->currentIndex());
             else if(tripcount->reports->hasFocus())
                 emit tripcount->reports->clicked(
                         tripcount->reports->selectionModel()->currentIndex());
             else if(hmievent->reports->hasFocus())
                 emit hmievent->reports->clicked(
                         hmievent->reports->selectionModel()->currentIndex());
             else if(operation->reports->hasFocus())
                 emit operation->reports->clicked(
                         operation->reports->selectionModel()->currentIndex());
         }
#endif
     }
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
#endif
