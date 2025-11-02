/*************************************************************************
*
*   文件名称：KeyviaConfigurationWidget
*
*
*   软件模块：Configuration页面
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
#include "keyviaconfigurationwidget.h"
/*********************************************************************************************
*函数名 : KeyviaConfigurationWidget
*函数功能描述 : 创建Configuration页面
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
KeyviaConfigurationWidget::KeyviaConfigurationWidget(QWidget *parent) :
    QWidget(parent)
{
    this->parentWidget()->setObjectName("KeyviaConfigurationWidget");
    bFinishLoadWidget = false;    //是否完成构建，防止崩溃
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;

    bRestartByChangeStyle=false; //是否更改了风格
    bFocusInTable = false;       //是否在表格内聚焦
    bEditTable = false;          //是否在编辑表格，防止在编辑表格时点tab后焦点改变
    bSkipHMIQN=false;            //是否更新HMIQN，MainWindows页面有定时器，当bSkipHMIQN为真就获取HMIQN
    bGetHMIQn=false;
    bStartGetHMIQn=false;


    setupWidget();
}

void  KeyviaConfigurationWidget::setupWidget()
{

    setupWidgetSTEP1();

}
/*********************************************************************************************
*函数名 : setupWidgetSTEP1
*函数功能描述 : 创建tab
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
void  KeyviaConfigurationWidget::setupWidgetSTEP1()
{

    bHaveGetControlModeLocalRemote=false;

    otherLayout = new QVBoxLayout();
    setLayout(otherLayout);

    setContentsMargins(0,0,0,0);
    otherLayout->setContentsMargins(0,0,0,0);

    otherTabWidget = new QTabWidget(this);
    otherLayout->addWidget(otherTabWidget);

    info = new QLabel(this);
    info->setText("");

    QHBoxLayout *infoHlayout=new QHBoxLayout;
    infoHlayout->addWidget(info);
    infoHlayout->addStretch();
    otherLayout->addLayout(infoHlayout);

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
    info->setPalette(paWhite);


    info->setHidden(true);
    info->setAlignment(Qt::AlignLeft);
    otherTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                   QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                   QTabBar::tab{height:45}\
                                   QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                   QTabBar::scroller {\
                                        width:45;\
                                        border:0;\
                                        padding: 0px;}\
                                    ");
#ifdef Q_OS_LINUX
   otherTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                 QTabBar::tab{height:45}\
                                  QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                  QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                  QTabBar::scroller {\
                                               width:45;\
                                               border:0;\
                                               padding: 0px;}\
                                     ");                                                                                                                                                                                    
#else
    otherTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                  QTabBar::tab{height:45}\
                                    QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                    QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                                    QTabBar::scroller {\
                                                 width:45;\
                                                 border:0;\
                                                 padding: 0px;}\
                                                                    ");
#endif

    BIWidget = new QWidget(this);
    otherTabWidget->addTab(BIWidget,tr("Digital Input"));

    RCWidget = new QWidget(this);
    otherTabWidget->addTab(RCWidget,tr("Remote Control"));

    DisplayWidget = new QWidget(this);
    otherTabWidget->addTab(DisplayWidget,tr("Display"));

    LocalRemoteControlModeWidget = new QWidget(this);
    otherTabWidget->addTab(LocalRemoteControlModeWidget,tr("L/R Control"));

    status_combobox = new KeyviaItemComboboxOFF_ON;
    status_combobox_yes_no              =   new KeyviaItemComboboxYes_No(this)        ;
    status_combobox_enable_disable      =   new KeyviaItemComboboxEnable_Disable(this);

    setupOtherBIWidget();

    QTimer::singleShot(10,this,SLOT(setupOtherBIDataWidget()));

}
/*********************************************************************************************
*函数名 : setupWidgetSTEP2
*函数功能描述 : 构建各子页面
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
void  KeyviaConfigurationWidget::setupWidgetSTEP2()
{

    setupOtherRCWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupOtherDisplayWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupOtherLocalRemoteControlModeWidget();


    QTimer::singleShot(10,this,SLOT(setupDataWidget()));

    connect(otherTabWidget,SIGNAL(currentChanged(int)),this,SLOT(currentTabChanger(int)));

    connect(this,SIGNAL(sendOtherMessage(TRXMessage)),
           ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_BIParamMessage(TRXMessage)),
           this,SLOT(receiveOtherMessage(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_BOMessage(TRXMessage)),
           this,SLOT(receiveOtherMessage(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_CIMessage(TRXMessage)),
           this,SLOT(receiveOtherMessage(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_setRemoteLocalControlModeMessage(TRXMessage)),
           this,SLOT(receiveOtherMessage(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_setconfigToHMIinWindowsMessage(TRXMessage)),
           this,SLOT(receiveOtherMessage(TRXMessage)));
    connect(this,SIGNAL(reloadimage()),((MainWindow*)(pKeyviaMainWindow)),SLOT(reLoadImage()));
}
/*********************************************************************************************
*函数名 : setupWidgetSTEP2
*函数功能描述 : 初始化各子页面数据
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
void  KeyviaConfigurationWidget::setupDataWidget()
{
    setupOtherRCDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupOtherDisplayDataWidget();
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    setupOtherLocalRemoteContrilModeDataWidget();

    QTimer::singleShot(10,this,SLOT(setupMIMIC()));
}
/*********************************************************************************************
*函数名 : setupOtherBIWidget
*函数功能描述 : 创建Digital Input页面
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
void  KeyviaConfigurationWidget::setupOtherBIWidget()
{

    QVBoxLayout *BIVLayout = new QVBoxLayout();
    BIVLayout->setContentsMargins(0,0,0,0);
    BIWidget->setLayout(BIVLayout);
    BITable =  new KeyviaTableView(this);
    m_Model_BI = new KeyviaCenterModel(this);
    BITable->setModel(m_Model_BI);
    edit_text_DI_FilterTime = new KeyviaItemIntSpanBoxValueWithLimit(this);
    edit_text_DI_FilterTime->setRangeValue(0,60000);

    BIVLayout->addWidget(BITable);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnBIRefresh  = new QPushButton(this);
    pBtnBIRefresh->setText(tr("Refresh"));
    pBtnBISave  = new QPushButton(this);
    pBtnBISave->setText(tr("Save"));
    pBtnBISave->setFixedHeight(40);

#ifdef Q_OS_LINUX
    pBtnBIRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnBISave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnBIRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnBISave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnBIRefresh);
    pPbtnHBox->addWidget(pBtnBISave);
    pPbtnHBox->addStretch();
    BIVLayout->addLayout(pPbtnHBox);

    connect(pBtnBIRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnBIRefresh_clicked()));
    connect(pBtnBISave ,SIGNAL(clicked()),this,SLOT(on_pBtnBISave_clicked()));


    connect(BITable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));

    wBIRowCount = moduleobject->KF130_BIList.length();
    wBIColCount = 5;
    m_Model_BI->setColumnCount(wBIColCount);
    m_Model_BI->setRowCount(wBIRowCount);
    //设置表头
    QStringList headers;
    headers<<tr("No.")<<tr("DI Name")<< tr("SOE") << tr("Reverse") << tr("Filter(ms)") ;
    m_Model_BI->setHorizontalHeaderLabels(headers);
    BITable->verticalHeader()->setHidden(true);

    BITable->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    BITable->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    //增宽滑动条的宽度
    BITable->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    BITable->horizontalHeader()->setStretchLastSection(true);
    BITable->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);
    BITable->setItemDelegateForColumn(2,status_combobox_enable_disable);
    BITable->setItemDelegateForColumn(3,status_combobox_yes_no);
    BITable->setItemDelegateForColumn(4,edit_text_DI_FilterTime);
    //设置列宽
    BITable->setColumnWidth(0,35);
    BITable->setColumnWidth(1,135);
    BITable->setColumnWidth(2,90);
    BITable->setColumnWidth(3,75);
    BITable->setColumnWidth(4,80);
    m_Model_BI->addAlignLeftColumn(1);


}
/*********************************************************************************************
*函数名 : setupOtherBIWidget
*函数功能描述 : 初始化Digital Input页面数据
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
void  KeyviaConfigurationWidget::setupOtherBIDataWidget()
{

    dwBIFrameCount = 0;
    //计算帧的个数
    if (wBIRowCount <= PREFRAME_MAXCOUNT)
    {
        isBIParamMultiFrame = false;
    }
    else
    {
        isBIParamMultiFrame = true;
    }
        QList<T130_BIPara> *list = &(moduleobject->KF130_BIList);


        //初始化数据
        T130_BIPara biPara;

        QListIterator<T130_BIPara> i(*list);

        int n = 0;

        QModelIndex s;
        QString str;
        while(i.hasNext())
        {
            biPara = i.next();

            s = m_Model_BI->index(n,0,QModelIndex());
            m_Model_BI->setData(s,n+1);

            if(moduleobject->m_TNameConfTable.wBICount!=0)
            {
                bool ok = true;
                str = moduleobject->GetBIName(n,&ok);

                if(ok == false)
                {
                    QByteArray arry;
                    arry.append(moduleobject->KF130_BIList.at(n).strCHName,MAX_NAME_LEN);
                    str = GetCorrectUnicode(QByteArray(arry));
                }
            }
            else if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                str = QString::fromUtf8(g_dbTranslator.GetBITr(n));
            }
            else
            {
                QByteArray arry;
                arry.append(moduleobject->KF130_BIList.at(n).strCHName,MAX_NAME_LEN);
                str = GetCorrectUnicode(QByteArray(arry));
            }

            s = m_Model_BI->index(n,1,QModelIndex());
            m_Model_BI->setData(s,str);

            s = m_Model_BI->index(n,2,QModelIndex());
            m_Model_BI->setData(s,"");

            s = m_Model_BI->index(n,3,QModelIndex());
            m_Model_BI->setData(s,"");

            s = m_Model_BI->index(n,4,QModelIndex());
            m_Model_BI->setData(s,"");

            m_Model_BI->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
            m_Model_BI->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
            BITable->setRowHeight(n,40);
            n++;
        }

    connect(BITable->selectionModel(),SIGNAL(currentRowChanged(QModelIndex,QModelIndex)),this,SLOT(cellBIwidgetClicked(QModelIndex)));

    pBtnBIRefresh->setHidden(true);
    BITable->installEventFilter(this);

    QTimer::singleShot(10,this,SLOT(setupWidgetSTEP2()));
}
/*********************************************************************************************
*函数名 : setupMIMIC
*函数功能描述 : 构建Mimic页面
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
void  KeyviaConfigurationWidget::setupMIMIC()
{

        MainWiringtarget = new KeyviaMainWiringWidget(this);
#ifdef Q_OS_LINUX
        connect(((MainWindow *)(pKeyviaMainWindow))->keys,SIGNAL(sentKeyEvent(input_event)),MainWiringtarget,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif
        MainWiringtarget->installEventFilter(this);

        setupOtherMainWiringWidget();

        otherTabWidget->addTab(MainWiringtarget,tr("Mimic"));

        bFinishLoadWidget = true;
        ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;


        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        on_pBtnBIRefresh_clicked();



        pTimerGetDataFromMpu=new QTimer(this);
        connect(pTimerGetDataFromMpu,SIGNAL(timeout()),this,SLOT(GetDataFromMpuTimerSlot()));
        pTimerGetDataFromMpu->start(5000);
}

/*********************************************************************************************
*函数名 : GetDataFromMpuTimerSlot
*函数功能描述 : 第一次进入本页面后刷新数据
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
void  KeyviaConfigurationWidget::GetDataFromMpuTimerSlot()
{


    if(""==m_Model_BI->item(0,4)->text())
        QTimer::singleShot(100,this,SLOT(on_pBtnBIRefresh_clicked()));
    else if(""==m_Model_RC->item(0,3)->text())
        QTimer::singleShot(100,this,SLOT(on_pBtnRCRefresh_clicked()));
    else
        pTimerGetDataFromMpu->stop();

}
/*********************************************************************************************
*函数名 : initThis
*函数功能描述 : 刷新数据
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
void  KeyviaConfigurationWidget::initThis()
{
    qDebug()<<"initThis";
    QTimer::singleShot(100,this,SLOT(on_pBtnBIRefresh_clicked()));
    QTimer::singleShot(100,this,SLOT(on_pBtnRCRefresh_clicked()));
}


/*********************************************************************************************
*函数名 : cellBIwidgetClicked
*函数功能描述 : 当点击Digital Input表格后，显示底部详细信息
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
void  KeyviaConfigurationWidget::cellBIwidgetClicked(QModelIndex item)
{
    QString strTemp = otherTabWidget->tabText(otherTabWidget->currentIndex());
    if(!strTemp.contains(tr("Digital Input")) )
    {
        return;
    }

    int row = item.row();

    if(row < 0)
        return;
    BITable->selectRow(row);
    info->setText(m_Model_BI->item(row,1)->text());
    info->setHidden(false);

}
/*********************************************************************************************
*函数名 : setupOtherRCWidget
*函数功能描述 : 构建Remote Control页面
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
void  KeyviaConfigurationWidget::setupOtherRCWidget()
{


    QVBoxLayout *RCVLayout = new QVBoxLayout();
    RCVLayout->setContentsMargins(0,0,0,0);
    RCWidget->setLayout(RCVLayout);
    RCTable =  new KeyviaTableView(this);
    m_Model_RC = new KeyviaCenterModel(this);
    RCTable->setModel(m_Model_RC);
    RCVLayout->addWidget(RCTable);

    edit_text_RC_PulseTime =new KeyviaItemIntSpanBoxValueWithLimit() ;
    edit_text_RC_PulseTime->setRangeValue(0,65535);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnRCRefresh  = new QPushButton(this);
    pBtnRCRefresh->setText(tr("Refresh"));

    pBtnRCSave  = new QPushButton(this);




    pBtnRCSave->setText(tr("Save"));
    pBtnRCSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
    pBtnRCRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRCSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnRCRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnRCSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnRCRefresh);
    pPbtnHBox->addWidget(pBtnRCSave);
    pPbtnHBox->addStretch();
    RCVLayout->addLayout(pPbtnHBox);


    connect(pBtnRCRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnRCRefresh_clicked()));
    connect(pBtnRCSave ,SIGNAL(clicked()),this,SLOT(on_pBtnRCSave_clicked()));
    connect(RCTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));


    wRCRowCount = moduleobject->m_ParaConfigTable.wBOCount;

    //MM?
    wRCColCount = 5;
    m_Model_RC->setColumnCount(wRCColCount);
    m_Model_RC->setRowCount(wRCRowCount);

    //设置表头
    QStringList headers;
    headers<<tr("No.")<<tr("Name")<< tr("Index") << tr("Pulse(ms)") << tr("Attribute");
    m_Model_RC->setHorizontalHeaderLabels(headers);
    RCTable->verticalHeader()->setHidden(true);

    RCTable->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    RCTable->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    RCTable->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);
    //增宽滑动条的宽度
    RCTable->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    RCTable->horizontalHeader()->setStretchLastSection(true);

    RCTable->setItemDelegateForColumn(3,edit_text_RC_PulseTime);

    status_combobox_attribute = new KeyviaItemComboboxConfigRemoteControlAttribute;
    RCTable->setItemDelegateForColumn(4,status_combobox_attribute);
    //设置列宽
    RCTable->setColumnWidth(0,35);
    RCTable->setColumnWidth(1,155);
    RCTable->setColumnWidth(2,55);
    RCTable->setColumnWidth(3,90);
    RCTable->setColumnWidth(4,100);
    m_Model_RC->addAlignLeftColumn(1);
}
/*********************************************************************************************
*函数名 : setupOtherRCDataWidget
*函数功能描述 : 初始化Remote Control页面数据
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
void  KeyviaConfigurationWidget::setupOtherRCDataWidget()
{

    //初始化数据
    T130_BOPara boPara;
    QList<T130_BOPara> *list = &(moduleobject->KF130_BOList);
    QListIterator<T130_BOPara> i(*list);

    int n = 0;
    QModelIndex s;
    //QTableWidgetItem *item;
    QString str;
    while(i.hasNext())
    {
        boPara = i.next();

        s = m_Model_RC->index(n,0,QModelIndex());
        m_Model_RC->setData(s,n+1);
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str = (QString::fromUtf8(g_dbTranslator.GetBOTr(n)));
        }
        else
        {
            str = (GetCorrectUnicode(QByteArray(boPara.strCHName)));
        }
        if (str.isEmpty())
        {
            str = tr("Remote Control ")+ QString::number(n+1);
        }
        s = m_Model_RC->index(n,1,QModelIndex());
        m_Model_RC->setData(s,str);

        s = m_Model_RC->index(n,2,QModelIndex());
        bool ok;
        if(moduleobject->m_TNameConfTable.wBOCount!=0)
        {
            str = moduleobject->GetBOName(n,&ok);
            if(ok == false)
            {
                if (g_dbTranslator.m_bIsDBTransOk == true)
                {
                    str = QString::fromUtf8(g_dbTranslator.GetBOTr(n));
                    if(str=="")
                    {
                        str = GetCorrectUnicode(QByteArray(boPara.strSymbol));
                    }

                }
                else
                {
                    str = GetCorrectUnicode(QByteArray(boPara.strSymbol));
                }
            }
        }


        m_Model_RC->setData(s,str);
        s = m_Model_RC->index(n,3,QModelIndex());
        m_Model_RC->setData(s,"");
        s = m_Model_RC->index(n,4,QModelIndex());
        m_Model_RC->setData(s,"");
        m_Model_RC->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_RC->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model_RC->item(n,2)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        RCTable->setRowHeight(n,40);

        n++;
    }
    connect(RCTable->selectionModel(),SIGNAL(currentRowChanged(QModelIndex,QModelIndex)),this,SLOT(cellRCwidgetClicked(QModelIndex)));

    wAttritus.clear();
    pBtnRCRefresh->setHidden(true);
    RCTable->installEventFilter(this);
}
/*********************************************************************************************
*函数名 : cellRCwidgetClicked
*函数功能描述 : 选择Remote Control页面表格后，更新底部信息条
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
void  KeyviaConfigurationWidget::cellRCwidgetClicked(QModelIndex item)
{
    int row = item.row();
    if(row < 0)
        return;
    RCTable->selectRow(row);

    info->setText(m_Model_RC->item(row,1)->text());
    info->setHidden(false);

}
/*********************************************************************************************
*函数名 : setupOtherEnergyWidget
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
void  KeyviaConfigurationWidget::setupOtherEnergyWidget()
{

    QVBoxLayout *EnergyVLayout = new QVBoxLayout();
    EnergyVLayout->setContentsMargins(0,0,0,0);
    EnergyWidget->setLayout(EnergyVLayout);
    EnergyTable =  new KeyviaTableView(this);
    m_Model_Engergy = new KeyviaCenterModel(this);
    EnergyTable->setModel(m_Model_Engergy);
    EnergyVLayout->addWidget(EnergyTable);

    edit_text_Engergy_Value = new KeyviaItemText_EngergyValue(this);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnEnergyRefresh  = new QPushButton(this);
    pBtnEnergyRefresh->setText(tr("Refresh"));
    pBtnEnergyStop  = new QPushButton(this);
    pBtnEnergyStop->setText(tr("Stop"));
    pBtnEnergySave  = new QPushButton(this);
    pBtnEnergySave->setFixedHeight(40);
    pBtnEnergySave->setText(tr("Save"));
#ifdef Q_OS_LINUX
     pBtnEnergyRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
     pBtnEnergyStop->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
     pBtnEnergySave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
     pBtnEnergyRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
     pBtnEnergyStop->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
     pBtnEnergySave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnEnergyRefresh);
    pPbtnHBox->addWidget(pBtnEnergyStop);
    pPbtnHBox->addWidget(pBtnEnergySave);
    pPbtnHBox->addStretch();
    EnergyVLayout->addLayout(pPbtnHBox);

    pBtnEnergyRefresh->setEnabled(true);
    pBtnEnergyStop->setDisabled(true);

    connect(pBtnEnergyRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnEnergyRefresh_clicked()));
    connect(pBtnEnergySave ,SIGNAL(clicked()),this,SLOT(on_pBtnEnergySave_clicked()));
    connect(pBtnEnergyStop ,SIGNAL(clicked()),this,SLOT(on_pBtnEnergyStop_clicked()));

    connect(EnergyTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));

    pBtnEnergyStop->setVisible(false);

    wEnergyRowCount = moduleobject->m_ParaConfigTable.wCICount;
    wEnergyColCount = 4;


    m_Model_Engergy->setColumnCount(wEnergyColCount);
    m_Model_Engergy->setRowCount(wEnergyRowCount);

    //设置表头
    QStringList headers;
    headers<<tr("No.")<<tr("Name")<<tr("Value")<< tr("Limits");;
    m_Model_Engergy->setHorizontalHeaderLabels(headers);
    EnergyTable->verticalHeader()->setHidden(true);

    EnergyTable->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    EnergyTable->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    EnergyTable->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);
    //增宽滑动条的宽度
    EnergyTable->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    EnergyTable->horizontalHeader()->setStretchLastSection(true);
    EnergyTable->setItemDelegateForColumn(2,edit_text_Engergy_Value);
    //设置列宽
    EnergyTable->setColumnWidth(0,35);
    EnergyTable->setColumnWidth(1,170);
    EnergyTable->setColumnWidth(2,100);
    EnergyTable->setColumnWidth(3,160);
    m_Model_Engergy->addAlignLeftColumn(1);

}
/*********************************************************************************************
*函数名 : setupOtherEnergyDataWidget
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
void  KeyviaConfigurationWidget::setupOtherEnergyDataWidget()
{
#if 1

        //初始化数据
        T130_CIPara ciPara;
        QList<T130_CIPara> *list = &(moduleobject->KF130_CIList);
        QListIterator<T130_CIPara> i(*list);

        int n = 0;
        QModelIndex s;
        //QTableWidgetItem *item;
        QString str;
        while(i.hasNext())
        {
            ciPara = i.next();

            s = m_Model_Engergy->index(n,0,QModelIndex());
            m_Model_Engergy->setData(s,n+1);

            str = "";
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
               str = QString::fromUtf8(g_dbTranslator.GetCItr(n));
            }
            else
            {
                str = GetCorrectUnicode(QByteArray(ciPara.strCHName));
            }

            s = m_Model_Engergy->index(n,1,QModelIndex());
            m_Model_Engergy->setData(s,str);


            str = "";
            s = m_Model_Engergy->index(n,2,QModelIndex());
            m_Model_Engergy->setData(s,str);


            str = QString("0~9999.99")+GetCorrectUnicode(QByteArray(ciPara.strUnit));
            s = m_Model_Engergy->index(n,3,QModelIndex());
            m_Model_Engergy->setData(s,str);


            m_Model_Engergy->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
            m_Model_Engergy->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
            m_Model_Engergy->item(n,2)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsEditable|Qt::ItemIsSelectable);
            m_Model_Engergy->item(n,3)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);


            EnergyTable->setRowHeight(n,40);
            n++;
        }


    connect(EnergyTable->selectionModel(),SIGNAL(currentRowChanged(QModelIndex,QModelIndex)),this,SLOT(cellEngergywidgetClicked(QModelIndex)));
    //初始化时钟
    pEnergyTimer = new QTimer(this);
    connect(pEnergyTimer, SIGNAL(timeout()), this, SLOT(timeOutEnergy()));
    pEnergyTimer->stop();
    pBtnEnergyRefresh->setHidden(true);
    on_pBtnEnergyRefresh_clicked();
    EnergyTable->installEventFilter(this);
#endif
}
/*********************************************************************************************
*函数名 : cellEngergywidgetClicked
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
void  KeyviaConfigurationWidget::cellEngergywidgetClicked(QModelIndex item)
{
    int row = item.row();
    QString strTemp = otherTabWidget->tabText(otherTabWidget->currentIndex());
    if(!strTemp.contains(tr("Energy")) )
    {
        return;
    }
    if(row < 0)
        return;
    EnergyTable->selectRow(row);

    info->setText(m_Model_Engergy->item(row,1)->text());
    info->setHidden(false);


}
/*********************************************************************************************
*函数名 : setupOtherDisplayWidget
*函数功能描述 : 构建Display子页面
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
void  KeyviaConfigurationWidget::setupOtherDisplayWidget()
{
    QVBoxLayout *DisplayVLayout = new QVBoxLayout();
    DisplayWidget->setLayout(DisplayVLayout);
    DisplayWidget->setAutoFillBackground(true);

    QGroupBox *pTouchScreenGBox = new QGroupBox(this);
    pTouchScreenGBox->setTitle(tr("Touch Screen"));
    pTouchScreenGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                  ");//OK
    QHBoxLayout *keyTouchScreenHLayout = new QHBoxLayout();

    pTouchScreenGBox->setLayout(keyTouchScreenHLayout);
    keyTouchScreenHLayout->setContentsMargins(0,0,0,0);

    TouchPadWidget = new QWidget(this);
    keyTouchScreenHLayout->addStretch();
    keyTouchScreenHLayout->addWidget(TouchPadWidget);
    keyTouchScreenHLayout->addStretch();


    LCDWidget = new QWidget(this);
    QGroupBox *pLcdGBox = new QGroupBox(this);
    pLcdGBox->setTitle(tr("LCD"));
    pLcdGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;margin-bottom:1 ;top:20 ;bottom:0 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                                                ");//OK
    QHBoxLayout *lcdHLayout = new QHBoxLayout();
    pLcdGBox->setLayout(lcdHLayout);
    lcdHLayout->addStretch();
    lcdHLayout->addWidget(LCDWidget);
    lcdHLayout->addStretch();


    MimicWidget = new QWidget(this);
    QGroupBox *pMimicGBox = new QGroupBox(this);
    pMimicGBox->setTitle(tr("Mimic Config"));
    pMimicGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                                                ");//OK

    QHBoxLayout *mimicHLayout = new QHBoxLayout();
    pMimicGBox->setLayout(mimicHLayout);
    mimicHLayout->addStretch();
    mimicHLayout->addWidget(MimicWidget);
    mimicHLayout->addStretch();

    DisplayVLayout->addWidget(pTouchScreenGBox);
    DisplayVLayout->addWidget(pLcdGBox);
    DisplayVLayout->addWidget(pMimicGBox);

    setupOtherTouchPadWidget();
    setupOtherLCDWidget();
    setupOtherMimicWidget();
}
/*********************************************************************************************
*函数名 : setupOtherDisplayDataWidget
*函数功能描述 : 初始化Display子页面数据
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
void  KeyviaConfigurationWidget::setupOtherDisplayDataWidget()
{

    setupOtherTouchPadDataWidget();
    setupOtherLCDDataWidget();
    setupOtherMimicDataWidget();
}
/*********************************************************************************************
*函数名 : setupOtherLCDWidget
*函数功能描述 : 构建Display--LCD子元素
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
void  KeyviaConfigurationWidget::setupOtherLCDWidget()
{

    QPixmap imap(1,40);
    imap.fill(Qt::transparent);
    QIcon icon(imap);


    //LCD backlight
    QVBoxLayout *LCDVLayout = new QVBoxLayout();
    LCDWidget->setLayout(LCDVLayout);

    QHBoxLayout *backLightLeaveHLay = new QHBoxLayout();
    QLabel *backLightLeaveLabel = new QLabel();
    backLightLeaveCom = new QComboBox(this->parentWidget());
    backLightLeaveCom->setFixedWidth(110);
    backLightLeaveLabel->setText(tr("Brightness Level"));
    backLightLeaveCom->addItem(icon,"0");
    backLightLeaveCom->addItem(icon,"1");
    backLightLeaveCom->addItem(icon,"2");
    backLightLeaveCom->addItem(icon,"3");
    backLightLeaveCom->addItem(icon,"4");

    backLightLeaveHLay->addSpacing(70);
    backLightLeaveHLay->addWidget(backLightLeaveLabel);
    backLightLeaveHLay->addWidget(backLightLeaveCom);
    backLightLeaveHLay->addSpacing(70);

    backLightLeaveCom->setIconSize(QSize(1,50));
    backLightLeaveCom->setFixedHeight(30);

    QHBoxLayout *mainwireHLay = new QHBoxLayout();
    QLabel *mainwireLabel = new QLabel();
    backmainwireCom = new QComboBox(this->parentWidget());
    backmainwireCom->setFixedWidth(110);

    mainwireLabel->setText(tr("Back To Mimic Time"));
    QMapmainwireTime.clear();
    QMapmainwireTime.insert(60000,tr("1  Min"));
    QMapmainwireTime.insert(300000,tr("5  Min"));
    QMapmainwireTime.insert(600000,tr("10 Min"));
    QMapmainwireTime.insert(1200000,tr("20 Min"));
    QMapmainwireTime.insert(-1,tr("Never"));

    QMap<int,QString>::iterator i;
    for(i = QMapmainwireTime.begin(); i !=QMapmainwireTime.end();++i)
    {
        backmainwireCom->addItem(icon,i.value());
    }

    backmainwireCom->setIconSize(QSize(1,50));
    backmainwireCom->setFixedHeight(30);

    mainwireHLay->addSpacing(70);
    mainwireHLay->addWidget(mainwireLabel);
    mainwireHLay->addWidget(backmainwireCom);
    mainwireHLay->addSpacing(70);





    QHBoxLayout *backlightDurationHLay = new QHBoxLayout();
    QLabel *backlightDurationLabel = new QLabel();
    backlightDurationCom = new QComboBox(this->parentWidget());
    backlightDurationCom->setFixedWidth(110);
    backlightDurationLabel->setText(tr("Sleep Time"));

    QMapbacklightTime.clear();
    QMapbacklightTime.insert(60000,tr("1  Min"));
    QMapbacklightTime.insert(300000,tr("5  Min"));
    QMapbacklightTime.insert(600000,tr("10 Min"));
    QMapbacklightTime.insert(1200000,tr("20 Min"));
    QMapbacklightTime.insert(1800000,tr("30 Min"));
    QMapbacklightTime.insert(3600000,tr("1 Hour"));
    QMapbacklightTime.insert(7200000,tr("2 Hour"));
    QMapbacklightTime.insert(36000000,tr("10Hour"));
    QMapbacklightTime.insert(-1,tr("Forever"));


    for(i = QMapbacklightTime.begin(); i !=QMapbacklightTime.end();++i)
    {
        backlightDurationCom->addItem(icon,i.value());
    }

    backlightDurationHLay->addSpacing(70);
    backlightDurationHLay->addWidget(backlightDurationLabel);
    backlightDurationHLay->addWidget(backlightDurationCom);
    backlightDurationHLay->addSpacing(70);

    backlightDurationCom->setIconSize(QSize(1,50));
    backlightDurationCom->setFixedHeight(30);

    QHBoxLayout *coloStyleHLay = new QHBoxLayout();
    QLabel *coloStyleLabel = new QLabel();
    coloStyleCom = new QComboBox(this->parentWidget());
    coloStyleCom->setFixedWidth(110);

    coloStyleLabel->setText(tr("Color Style"));
    QMapcoloStyle.clear();
    QMapcoloStyle.insert(1,tr("Light"));
    QMapcoloStyle.insert(2,tr("Dark"));

    for(i = QMapcoloStyle.begin(); i !=QMapcoloStyle.end();++i)
    {
        coloStyleCom->addItem(icon,i.value());
    }
    coloStyleHLay->addSpacing(70);
    coloStyleHLay->addWidget(coloStyleLabel);
    coloStyleHLay->addWidget(coloStyleCom);
    coloStyleHLay->addSpacing(70);

    coloStyleCom->setIconSize(QSize(1,50));
    coloStyleCom->setFixedHeight(30);


    QHBoxLayout *SaveBMPtoUSBHLay = new QHBoxLayout();
    QLabel *SaveBMPtoUSBLabel = new QLabel();

    SaveBMPtoUSBLabel->setText(tr("Screenshots Key")+ ":");
    SaveBMPtoUSBCom = new QComboBox(this);
    SaveBMPtoUSBCom->setFixedWidth(110);
    QMapSaveBMPtoUSB.clear();
    QMapSaveBMPtoUSB.insert(1,tr("F1"));
    QMapSaveBMPtoUSB.insert(2,tr("F2"));
    QMapSaveBMPtoUSB.insert(3,tr("F3"));
    QMapSaveBMPtoUSB.insert(4,tr("F4"));
    QMapSaveBMPtoUSB.insert(0,tr("NULL"));


    for(i = QMapSaveBMPtoUSB.begin(); i !=QMapSaveBMPtoUSB.end();++i)
    {
        SaveBMPtoUSBCom->addItem(icon,i.value());
    }

    SaveBMPtoUSBCom->setIconSize(QSize(1,50));
    SaveBMPtoUSBCom->setFixedHeight(30);

    SaveBMPtoUSBHLay->addSpacing(70);
    SaveBMPtoUSBHLay->addWidget(SaveBMPtoUSBLabel);

    SaveBMPtoUSBHLay->addWidget(SaveBMPtoUSBCom);
    SaveBMPtoUSBHLay->addSpacing(70);

    SaveBMPtoUSBLabel->setHidden(true);
    SaveBMPtoUSBCom->setHidden(true);


    QHBoxLayout *LEDTestHLay = new QHBoxLayout();
    QLabel *LEDTestLabel = new QLabel();

    LEDTestLabel->setText(tr("LED Test Key")+ ":");
    LEDTestCom = new QComboBox(this);
    LEDTestCom->setFixedWidth(110);
    QMapLEDTest.clear();
    QMapLEDTest.insert(1,tr("F1"));
    QMapLEDTest.insert(2,tr("F2"));
    QMapLEDTest.insert(3,tr("F3"));
    QMapLEDTest.insert(4,tr("F4"));
    QMapLEDTest.insert(0,tr("NULL"));


    LEDTestLabel->setHidden(true);
    LEDTestCom->setHidden(true);

    for(i = QMapLEDTest.begin(); i !=QMapLEDTest.end();++i)
    {
        LEDTestCom->addItem(icon,i.value());
    }

    LEDTestCom->setIconSize(QSize(1,50));
    LEDTestCom->setFixedHeight(30);

    LEDTestHLay->addSpacing(70);
    LEDTestHLay->addWidget(LEDTestLabel);

    LEDTestHLay->addWidget(LEDTestCom);
    LEDTestHLay->addSpacing(70);



    QHBoxLayout *ShowUpdatePageOnMainHLay = new QHBoxLayout();
    QLabel *pShowUpdatePageOnMainLabel = new QLabel();

    pShowUpdatePageOnMainLabel->setText(tr("Enable USB"));
    ShowUpdatePageOnMainCom = new QComboBox(this);
    ShowUpdatePageOnMainCom->setFixedWidth(110);

    pShowUpdatePageOnMainMap.clear();
    pShowUpdatePageOnMainMap.insert(1,tr("Enable "));
    pShowUpdatePageOnMainMap.insert(0,tr("Disable "));

    for(i = pShowUpdatePageOnMainMap.begin(); i !=pShowUpdatePageOnMainMap.end();++i)
    {
        ShowUpdatePageOnMainCom->addItem(icon,i.value());
    }

    ShowUpdatePageOnMainCom->setIconSize(QSize(1,50));
    ShowUpdatePageOnMainCom->setFixedHeight(30);

    ShowUpdatePageOnMainHLay->addSpacing(70);
    ShowUpdatePageOnMainHLay->addWidget(pShowUpdatePageOnMainLabel);
    ShowUpdatePageOnMainHLay->addWidget(ShowUpdatePageOnMainCom);
    ShowUpdatePageOnMainHLay->addSpacing(70);


    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnLCDSave  = new QPushButton(this);
    pBtnLCDSave->setText(tr("Save"));
    pBtnLCDSave->setFixedHeight(30);

#ifdef Q_OS_LINUX
     pBtnLCDSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
     pBtnLCDSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnLCDSave);
    pPbtnHBox->addStretch();

    LCDVLayout->addStretch();
    LCDVLayout->addLayout(backLightLeaveHLay);
    LCDVLayout->addStretch();
    LCDVLayout->addLayout(mainwireHLay);
    LCDVLayout->addStretch();
    LCDVLayout->addLayout(backlightDurationHLay);
    LCDVLayout->addStretch();
    LCDVLayout->addLayout(coloStyleHLay);
    LCDVLayout->addStretch();
    LCDVLayout->addLayout(SaveBMPtoUSBHLay);
    LCDVLayout->addStretch();
    LCDVLayout->addLayout(LEDTestHLay);
    LCDVLayout->addStretch();
    LCDVLayout->addLayout(ShowUpdatePageOnMainHLay);
    LCDVLayout->addStretch();
    LCDVLayout->addLayout(pPbtnHBox);
    LCDVLayout->addStretch();
#ifdef NO_USB_LCDOFF
    backLightLeaveLabel->setVisible(false);
    backLightLeaveCom->setVisible(false);
    backlightDurationCom->setVisible(false);
    backlightDurationLabel->setVisible(false);
#endif
}
/*********************************************************************************************
*函数名 : setupOtherLCDDataWidget
*函数功能描述 : 初始化Display--LCD子元素数据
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
void  KeyviaConfigurationWidget::setupOtherLCDDataWidget()
{
    ((MainWindow*)(pKeyviaMainWindow))->loadLcdini();

    backLightLeaveCom->setCurrentText(QString::number(iBackLightLeave));
    backmainwireCom->setCurrentText(QMapmainwireTime.value(iTimeShowMimic));
    backlightDurationCom->setCurrentText(QMapbacklightTime.value(iTimeBackLightOff));
    coloStyleCom->setCurrentText(QMapcoloStyle.value(iColorStyle));
    SaveBMPtoUSBCom->setCurrentText(QMapSaveBMPtoUSB.value(itransmit_file_to_usb_key));
    LEDTestCom->setCurrentText(QMapLEDTest.value(LED_test_key));
    ShowUpdatePageOnMainCom->setCurrentText(pShowUpdatePageOnMainMap.value(iShowUpdatePageOnMain));

    connect(pBtnLCDSave ,SIGNAL(clicked()),this,SLOT(on_pBtnLCDSave_clicked()));

    connect(this,SIGNAL(refreshMimicTime()),
           ((MainWindow*)(pKeyviaMainWindow))->pKeyviaHmiTime, SLOT(refreshMimicTime()));
    connect(this,SIGNAL(stopMimicTime()),
           ((MainWindow*)(pKeyviaMainWindow))->pKeyviaHmiTime, SLOT(stopMimicTime()));
}
/*********************************************************************************************
*函数名 : setupOtherTouchPadWidget
*函数功能描述 : 构建Display--Touch Screen子元素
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
void  KeyviaConfigurationWidget::setupOtherTouchPadWidget()
{
    QVBoxLayout *TouchPadVLayout = new QVBoxLayout();
    TouchPadWidget->setLayout(TouchPadVLayout);

    TouchPadVLayout->setContentsMargins(0,0,0,0);
    QHBoxLayout *TouchPadHLay = new QHBoxLayout();
    TouchPadLabel = new QLabel();
    pBtnTouchPad = new QPushButton(this);
    pBtnTouchPad->setText(tr("Start"));
    pBtnTouchPad->setFixedHeight(40);

    pBtnTouchPad->setFixedWidth(100);

#ifdef Q_OS_WIN
    pBtnTouchPad->setEnabled(false);
#endif
    pBtnTouchRestore = new QPushButton(this);
    pBtnTouchRestore->setText(tr("Restore"));
    pBtnTouchRestore->setFixedHeight(40);

    pBtnTouchRestore->setFixedWidth(100);
#ifdef Q_OS_LINUX
    pBtnTouchPad->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnTouchRestore->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnTouchPad->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnTouchRestore->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    QString gt9xxPath="/proc/gt9xx";
    QFileInfo fileInfo(gt9xxPath);

    if(fileInfo.exists())
    {
        pBtnTouchPad->hide();
        pBtnTouchRestore->show();
        TouchPadLabel->setText(tr("Press \"Restore\" key to restore touch screen."));
        TouchPadLabel->setWordWrap(true);
    }
    else
    {
        pBtnTouchPad->show();
        pBtnTouchRestore->hide();
        TouchPadLabel->setText(tr("Press \"START\" key to  start touch screen calibrate."));
        TouchPadLabel->setWordWrap(true);
    }

    QVBoxLayout *TouchPadVLay = new QVBoxLayout();

    TouchPadVLay->addStretch();
    TouchPadVLay->addWidget(pBtnTouchPad);
    TouchPadVLay->addSpacing(10);
    TouchPadVLay->addWidget(pBtnTouchRestore);
    TouchPadVLay->addStretch();

    TouchPadHLay->addSpacing(50);
    TouchPadHLay->addLayout(TouchPadVLay);
    TouchPadHLay->addSpacing(30);
    TouchPadHLay->addWidget(TouchPadLabel);
    TouchPadHLay->addSpacing(50);

    TouchPadVLayout->addSpacing(5);
    TouchPadVLayout->addStretch();
    TouchPadVLayout->addLayout(TouchPadHLay);
    TouchPadVLayout->addStretch();

}
/*********************************************************************************************
*函数名 : setupOtherTouchPadWidget
*函数功能描述 : 初始化Display--Touch Screen子元素数据，连接按钮功能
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
void  KeyviaConfigurationWidget::setupOtherTouchPadDataWidget()
{
    connect(pBtnTouchPad ,SIGNAL(clicked()),this,SLOT(on_pBtnTouchPad_clicked()));
    connect(pBtnTouchRestore ,SIGNAL(clicked()),this,SLOT(on_pBtnTouchRestore_clicked()));

}
/*********************************************************************************************
*函数名 : setupOtherMimicWidget
*函数功能描述 : 创建Display--MIMIC config子元素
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
void  KeyviaConfigurationWidget::setupOtherMimicWidget()
{
    QVBoxLayout *MimicVLayout = new QVBoxLayout();
    MimicWidget->setLayout(MimicVLayout);


    QHBoxLayout *MimicKeyHLay = new QHBoxLayout();
    QLabel *mimicKeyLabel = new QLabel();

    mimicKeyLabel->setText(tr("Mimic Key")+ ":");
    mimicKeyCom = new QComboBox(this);

    mimicKeyCom->addItem("F1");
    mimicKeyCom->addItem("F2");
    mimicKeyCom->addItem("F3");
    mimicKeyCom->addItem("F4");
    mimicKeyCom->addItem("NULL");

    mimicKeyLabel->setHidden(true);
    mimicKeyCom->setHidden(true);


    MimicKeyHLay->addSpacing(50);
    MimicKeyHLay->addWidget(mimicKeyLabel);
    MimicKeyHLay->addSpacing(30);
    MimicKeyHLay->addWidget(mimicKeyCom);
    MimicKeyHLay->addSpacing(50);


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
    QString clickStyle = QString("QCheckBox::indicator {width: 20px; height: 20px; }")
            + "QCheckBox::indicator:checked{border-image:url("+checked+")}"
            + "QCheckBox::indicator:unchecked{border-image:url("+unchecked+")}";

    QHBoxLayout *pActiveGroupHBox = new QHBoxLayout();
    showActiveGroupCheckBox = new QCheckBox(this);
    showActiveGroupCheckBox->setStyleSheet(clickStyle);
    showActiveGroupCheckBox->setText(tr("show Active group"));
    pActiveGroupHBox->addSpacing(20);
    pActiveGroupHBox->addWidget(showActiveGroupCheckBox);
    pActiveGroupHBox->addStretch();

    QHBoxLayout *pTempHBox = new QHBoxLayout();
    showTempCheckBox = new QCheckBox(this);
    showTempCheckBox->setStyleSheet(clickStyle);
    showTempCheckBox->setText(tr("show Temperature"));
    pTempHBox->addSpacing(20);
    pTempHBox->addWidget(showTempCheckBox);
    pTempHBox->addStretch();

    QHBoxLayout *pLocalRemoteHBox = new QHBoxLayout();
    showLocalRemoteCheckBox = new QCheckBox(this);
    showLocalRemoteCheckBox->setStyleSheet(clickStyle);
    showLocalRemoteCheckBox->setText(tr("show Local/Remote state"));
    pLocalRemoteHBox->addSpacing(20);
    pLocalRemoteHBox->addWidget(showLocalRemoteCheckBox);
    pLocalRemoteHBox->addStretch();

    QHBoxLayout *pLocalRemoteSwitchHBox = new QHBoxLayout();
    showLocalRemoteSwitchCheckBox = new QCheckBox(this);
    showLocalRemoteSwitchCheckBox->setStyleSheet(clickStyle);
    showLocalRemoteSwitchCheckBox->setText(tr("show Local/Remote switch"));
    pLocalRemoteSwitchHBox->addSpacing(20);
    pLocalRemoteSwitchHBox->addWidget(showLocalRemoteSwitchCheckBox);
    pLocalRemoteSwitchHBox->addStretch();


    QHBoxLayout *pLocalMimicOpConfirmchHBox = new QHBoxLayout();
    showMimicOpConfirmCheckBox = new QCheckBox(this);
    showMimicOpConfirmCheckBox->setStyleSheet(clickStyle);
    showMimicOpConfirmCheckBox->setText(tr("show Mimic Control Confirm"));
    pLocalMimicOpConfirmchHBox->addSpacing(20);
    pLocalMimicOpConfirmchHBox->addWidget(showMimicOpConfirmCheckBox);
    pLocalMimicOpConfirmchHBox->addStretch();

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnMimicSave = new QPushButton(this);
    pBtnMimicSave->setText(tr("Save"));
    pBtnMimicSave->setFixedHeight(30);

#ifdef Q_OS_WIN
    showLocalRemoteSwitchCheckBox->hide();
    showLocalRemoteCheckBox->hide();
#endif

#ifdef Q_OS_LINUX
     pBtnMimicSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnMimicSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnMimicSave);
    pPbtnHBox->addStretch();

    MimicVLayout->addStretch();
    MimicVLayout->addLayout(MimicKeyHLay);
    MimicVLayout->addStretch();
    MimicVLayout->addLayout(pActiveGroupHBox);
    MimicVLayout->addStretch();
    MimicVLayout->addLayout(pTempHBox);
    MimicVLayout->addStretch();
    MimicVLayout->addLayout(pLocalRemoteHBox);
    MimicVLayout->addStretch();
    MimicVLayout->addLayout(pLocalRemoteSwitchHBox);
    MimicVLayout->addStretch();
    MimicVLayout->addLayout(pLocalMimicOpConfirmchHBox);
    MimicVLayout->addStretch();
    MimicVLayout->addLayout(pPbtnHBox);
    MimicVLayout->addStretch();


}
/*********************************************************************************************
*函数名 : setupOtherMainWiringWidget
*函数功能描述 : 创建Display--MIMIC config子元素背景颜色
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
void KeyviaConfigurationWidget::setupOtherMainWiringWidget()
{
    QPalette pal_back(this->palette());
    pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B));

    MainWiringtarget->setPalette(pal_back);
}
/*********************************************************************************************
*函数名 : setupOtherMainWiringWidget
*函数功能描述 : 初始化Display--MIMIC config子元素数据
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

void  KeyviaConfigurationWidget::setupOtherMimicDataWidget()
{
    if(bVisableActiveGroup)
        showActiveGroupCheckBox->setCheckState(Qt::Checked);
    else
        showActiveGroupCheckBox->setCheckState(Qt::Unchecked);

    if(bVisableTemputerl)
        showTempCheckBox->setCheckState(Qt::Checked);
    else
        showTempCheckBox->setCheckState(Qt::Unchecked);

    if(bVisableLocalRemoteLed)
        showLocalRemoteCheckBox->setCheckState(Qt::Checked);
    else
        showLocalRemoteCheckBox->setCheckState(Qt::Unchecked);

    if(bVisableLocalRemoteSwitch)
        showLocalRemoteSwitchCheckBox->setCheckState(Qt::Checked);
    else
        showLocalRemoteSwitchCheckBox->setCheckState(Qt::Unchecked);

    if(bVisableMimicOpConfirmCheckBox)
        showMimicOpConfirmCheckBox->setCheckState(Qt::Checked);
    else
        showMimicOpConfirmCheckBox->setCheckState(Qt::Unchecked);



    LocalRemoteCheckBoxstateChanged();
    connect(showLocalRemoteCheckBox,SIGNAL(stateChanged(int)),this,SLOT(LocalRemoteCheckBoxstateChanged()));
    mimicKeyCom->setCurrentIndex((int)mimic_quick_key);
    connect(pBtnMimicSave ,SIGNAL(clicked()),this,SLOT(on_pBtnMimicSave_clicked()));
}
/*********************************************************************************************
*函数名 : setupOtherLocalRemoteControlModeWidget
*函数功能描述 : 创建L/R Control子页面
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
void  KeyviaConfigurationWidget::setupOtherLocalRemoteControlModeWidget()
{
    QVBoxLayout *LocalremoteVLayout = new QVBoxLayout();
    LocalRemoteControlModeWidget->setLayout(LocalremoteVLayout);


    QHBoxLayout *localremoteControlModeHLay = new QHBoxLayout();
    QLabel *localremoteControlModeLabel = new QLabel();
    localremoteControlModeLabel->setText(tr("Local/Rmote Control Mode")+ ":");
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        localremoteControlModeLabel->setPalette(paWhite);
    }

    localremoteControlModeHLay->addStretch();
    localremoteControlModeHLay->addWidget(localremoteControlModeLabel);
    localremoteControlModeHLay->addStretch();

    QHBoxLayout *localremoteControlModeComHLay = new QHBoxLayout();
    localremoteControlModeCom = new QComboBox(this);

    localremoteControlModeCom->addItem(tr("Digital input"));
    localremoteControlModeCom->addItem(tr("Software switch on mimic"));

    localremoteControlModeComHLay->addStretch();
    localremoteControlModeComHLay->addWidget(localremoteControlModeCom);
    localremoteControlModeComHLay->addStretch();

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnLocalRemoteConrolModeSave = new QPushButton(this);
    pBtnLocalRemoteConrolModeSave->setFixedHeight(40);
    pBtnLocalRemoteConrolModeSave->setText(tr("Save"));
#ifdef Q_OS_LINUX
    pBtnLocalRemoteConrolModeSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
     pBtnLocalRemoteConrolModeSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnLocalRemoteConrolModeSave);
    pPbtnHBox->addStretch();


    LocalremoteVLayout->addStretch();
    LocalremoteVLayout->addLayout(localremoteControlModeHLay);
    LocalremoteVLayout->addSpacing(30);
    LocalremoteVLayout->addLayout(localremoteControlModeComHLay);
    LocalremoteVLayout->addStretch();

    LocalremoteVLayout->addLayout(pPbtnHBox);
    LocalremoteVLayout->addStretch();


}
/*********************************************************************************************
*函数名 : refreshLocalRemoteContrilModeDataWidget
*函数功能描述 : 刷新L/R Control子页面数据，禁用按钮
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
void  KeyviaConfigurationWidget::refreshLocalRemoteContrilModeDataWidget()
{

    if(bHaveGetControlModeLocalRemote)
    {
        localremoteControlModeCom->setEnabled(true);
        localremoteControlModeCom->setCurrentIndex(iControlModeLocalRemote);
        pBtnLocalRemoteConrolModeSave->setEnabled(true);
    }
    else
    {
        localremoteControlModeCom->setEnabled(false);
        pBtnLocalRemoteConrolModeSave->setEnabled(false);
    }
}
/*********************************************************************************************
*函数名 : setupOtherLocalRemoteContrilModeDataWidget
*函数功能描述 : 初始化L/R Control子页面数据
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
void  KeyviaConfigurationWidget::setupOtherLocalRemoteContrilModeDataWidget()
{
    if(bHaveGetControlModeLocalRemote)
    {
        localremoteControlModeCom->setEnabled(true);
        localremoteControlModeCom->setCurrentIndex(iControlModeLocalRemote);
        pBtnLocalRemoteConrolModeSave->setEnabled(true);
    }
    else
    {
        localremoteControlModeCom->setEnabled(false);
        pBtnLocalRemoteConrolModeSave->setEnabled(false);
    }
    connect(pBtnLocalRemoteConrolModeSave ,SIGNAL(clicked()),this,SLOT(on_pBtnLocalRemoteControlMode_clicked()));

}
/*********************************************************************************************
*函数名 : setOtherBIParamValue
*函数功能描述 : 发送Digital Input页面数据（当行数较多时分多帧传输）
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
void  KeyviaConfigurationWidget::setOtherBIParamValue(WORD start, WORD count)
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETBIPARAM;
    message.data[0] = LOBYTE(start);
    message.data[1] = HIBYTE(start);
    message.data[2] = LOBYTE(count);
    message.data[3] = HIBYTE(count);

    if ((true == isBIParamMultiFrame))
    {
        if ((start == 0))
            message.reserve1 = 0x80;
        else if ((start + count == wBIRowCount))
            message.reserve1 = 0x40;
        else
            message.reserve1 = 0x00;
    }
    else if ((false == isBIParamMultiFrame))
    {
        message.reserve1 = 0xC0;
    }

    WORD time;
    WORD wControl;


    QByteArray log;


    int j = 0;
    for (int i = start; i < (start + count); i++, j++)
    {
        wControl = MAKEWORD(cacheBIParamData[i*4], cacheBIParamData[i*4 + 1]);
        time = (WORD)( ((m_Model_BI->item(i, 4)))->text().toUShort() );

        int item2=0;
        int item3=0;

        if (tr("Disable") == m_Model_BI->item(i,2)->text() )
        {
            wControl &= ~(0x1<< 1);
        }
        else if(tr("Enable") == m_Model_BI->item(i,2)->text())
        {
            wControl |= (0x1<< 1);
            item2=1;
        }

        if (tr("No") ==m_Model_BI->item(i,3)->text() )
        {
            wControl &= ~(0x1<< 2);
        }
        else if(tr("Yes") == m_Model_BI->item(i,3)->text())
        {
            wControl |= (0x1<< 2);
            item3=1;
        }
        message.data[4 + j*4] = LOBYTE(wControl);
        message.data[5 + j*4] = HIBYTE(wControl);
        message.data[6 + j*4] = LOBYTE(time);
        message.data[7 + j*4] = HIBYTE(time);

        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETBI,i,LOG_VALUE_BASE+2+item2,(m_Model_BI->item(i,4)->text()+"ms ").toUtf8(),LOG_VALUE_BASE+4+item3));

    }


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+60,0,"",0));
    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendOtherMessage(message);

}
/*********************************************************************************************
*函数名 : timeOutEnergy
*函数功能描述 : 禁用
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
void  KeyviaConfigurationWidget::timeOutEnergy()
{
    if (wEnergyRowCount <= 0)
        return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCI;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wEnergyRowCount);
    message.data[3] = HIBYTE(wEnergyRowCount);
    emit sendOtherMessage(message);
}
/*********************************************************************************************
*函数名 : on_pBtnBIRefresh_clicked
*函数功能描述 : 刷新Digital Input页面数据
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
void  KeyviaConfigurationWidget::on_pBtnBIRefresh_clicked()
{
    if(isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETBIPARAM;
        emit sendOtherMessage(message);
    }
}
/*********************************************************************************************
*函数名 : on_pBtnBISave_clicked
*函数功能描述 : 保存Digital Input页面数据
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
void  KeyviaConfigurationWidget::on_pBtnBISave_clicked()
{
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdvancedUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    if (false == isBIParamMultiFrame)
    {
        setOtherBIParamValue(0, wBIRowCount);
    }
    else
    {
        setOtherBIParamValue(0, PREFRAME_MAXCOUNT);
    }

}
/*********************************************************************************************
*函数名 : on_pBtnRCRefresh_clicked
*函数功能描述 : 刷新Remote Control页面数据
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
void  KeyviaConfigurationWidget::on_pBtnRCRefresh_clicked()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message2;
        message2.type = 0;
        message2.id = ID_GETRCATTRIBUTE;
        emit sendOtherMessage(message2);
    }
}
/*********************************************************************************************
*函数名 : on_pBtnRCSave_clicked
*函数功能描述 : 保存Remote Control页面数据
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
void  KeyviaConfigurationWidget::on_pBtnRCSave_clicked()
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
    message.id = ID_SETRCATTRIBUTE;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wRCRowCount);
    message.data[3] = HIBYTE(wRCRowCount);

    WORD value = 0;
    DWORD attritu = 0;
    BYTE  flag = 0;
    QByteArray log;

    if(wAttritus.length() < wRCRowCount)
    {
        NoteBox(QString(""),tr("Save wrong.Please check the datas"),this,QMessageBox::Information);
        return;
    }
    for(int row = 0; row < wRCRowCount; row++)
    {
        attritu = wAttritus.at(row);
        flag = (BYTE)(strList_Config_RC_Attribute.indexOf(m_Model_RC->item(row,4)->text()));
        if(0 != flag)
            attritu = attritu | (flag <<2);
        else
            attritu=0;

        value = (WORD)( ((m_Model_RC->item(row, 3)))->text().toUShort() );

        message.data += longToByte(attritu);
        message.data += wordToByte(value);

        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETBO,row,0,QString(m_Model_RC->item(row, 3)->text()+"ms ").toUtf8(),LOG_INDEX_BASE+62+flag));
    }


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+61,0,"",0));
    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendOtherMessage(message);


}
/*********************************************************************************************
*函数名 : on_pBtnEnergyRefresh_clicked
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
void  KeyviaConfigurationWidget::on_pBtnEnergyRefresh_clicked()
{
    pBtnEnergySave->setDisabled(false);
    if (wEnergyRowCount <= 0)
        return;
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCI;

        message.data[0] = 0;
        message.data[1] = 0;
        message.data[2] = LOBYTE(wEnergyRowCount);
        message.data[3] = HIBYTE(wEnergyRowCount);
        emit sendOtherMessage(message);
    }
}
/*********************************************************************************************
*函数名 : on_pBtnEnergyStop_clicked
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
void  KeyviaConfigurationWidget::on_pBtnEnergyStop_clicked()
{
}
/*********************************************************************************************
*函数名 : on_pBtnTouchRestore_clicked
*函数功能描述 : 恢复触摸板参数（电容屏）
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
void  KeyviaConfigurationWidget::on_pBtnTouchRestore_clicked()
{
    QFile pointercal("/usr/local/tslib1.7/etc/pointercal");

    QByteArray arry("-38804 0 41925808 0 -16384 31457288 65536 640 480 1");//电容屏校正数据


    if(!pointercal.exists())
    {
        QDir pointercalpath("/usr/local/tslib1.7/etc/");
        if(!pointercalpath.exists())
        {
            if(pointercalpath.mkpath("/usr/local/tslib1.7/etc/"))
            {
                NoteBox(QString(""),tr("Make path \"/usr/local/tslib1.7/etc/\" Failed"),this,QMessageBox::Information);
            }
        }
    }

    if(pointercal.open(QIODevice::WriteOnly))
    {
        if(!pointercal.write(arry.data(),arry.size()))
        {
            NoteBox(QString(""),tr("Restore Touch Screen Failed"),this,QMessageBox::Information);
            pointercal.close();
        }
        else
        {

            pointercal.close();

            if(0 == QMessageBox::question(this,NULL,tr("Restore Touch Screen Successful \n\nThe new configuration will take effect after restart HMI \n\nRestart it?"),tr("OK") , tr("Cancel")) )
            {
                QProcess::execute("/usr/local/tslibtest/bin/ts_calibrate -s \"Restarting, please waiting for 30 seconds at most\" 1");

                QProcess::execute("killall -9 \"dcp3\"");
                return;
            }
        }




    }
    else
    {
        NoteBox(QString(""),tr("Open \"pointercal\" Failed"),this,QMessageBox::Information);
    }

    ((MainWindow*)(pKeyviaMainWindow))->syncfiles("tslib1.7/etc/pointercal");


}
/*********************************************************************************************
*函数名 : on_pBtnTouchPad_clicked
*函数功能描述 : 保存触摸板参数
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
void  KeyviaConfigurationWidget::on_pBtnTouchPad_clicked()
{


    TouchPadLabel->setText(tr("Touch crosshair to calibrate,please wait."));
    QString runTouchCalibrate = QString("sh /usr/local/tslib1.7/tslib_environment.sh");

    ((MainWindow*)(pKeyviaMainWindow))->hide();
    ((MainWindow*)(pKeyviaMainWindow))->hidenMain();
    ((KeyviaFrameBase*)(this->parentWidget()))->bSkipKeyboardPress=true;
    this->parentWidget()->hide();

    QFile getTouchProcesssh("/usr/local/getTouchProcesssh.sh");
    getTouchProcesssh.open(QIODevice::WriteOnly);
    getTouchProcesssh.write("#!/bin/bash\n");
    getTouchProcesssh.write("testID=$(ps -ef |grep /usr/local/tslib1.7/tslib_environment.sh | awk '{print $2}' )\n");
    getTouchProcesssh.write("echo $testID\n");
    getTouchProcesssh.write("exit\n");
    getTouchProcesssh.close();

    QProcess ps2;
    ps2.startDetached(runTouchCalibrate);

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
                QFile killTouchProcesssh("/usr/local/killTouchProcesssh.sh");
                killTouchProcesssh.open(QIODevice::WriteOnly);
                killTouchProcesssh.write("#!/bin/bash\n");
                killTouchProcesssh.write("testID=$(ps -ef |grep /usr/local/tslib1.7/tslib_environment.sh | awk '{print $2}' )\n");
                killTouchProcesssh.write("kill -9 $testID\n");
                killTouchProcesssh.write("exit\n");
                killTouchProcesssh.close();

                QProcess ps2;
                ps2.startDetached("sh /usr/local/killTouchProcesssh.sh");

                finishCalibrate();
            }
        }

        QTime dieTime = QTime::currentTime().addMSecs(1000);
        while( QTime::currentTime() < dieTime )
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents,999);
        }
    }
}
void  KeyviaConfigurationWidget::finishCalibrate()
{
    ((MainWindow*)(pKeyviaMainWindow))->show();
    ((MainWindow*)(pKeyviaMainWindow))->showMain();
    if(this->parentWidget())
    {
      ((KeyviaFrameBase*)(this->parentWidget()))->bSkipKeyboardPress=false;
      this->parentWidget()->show();
    }
    repaint();

#ifdef Q_OS_LINUX
    system("sync");
#endif

    qDebug()<<"Finsh calibrate";

    stopRsponseALLEvent=false;
    if(0 == QMessageBox::question(this,NULL,tr("The new configuration will take effect after restart HMI \n\nRestart it?"),tr("OK") , tr("Cancel")) )
    {
        QProcess::execute("/usr/local/tslibtest/bin/ts_calibrate -s \"Restarting, please waiting for 30 seconds at most\" 1");
        QProcess::execute("killall -9 \"dcp3\"");
        return;
    }

    TouchPadLabel->setText(tr("New configuration has been saved ,it will be effect after reboot."));
}

/*********************************************************************************************
*函数名 : on_pBtnEnergySave_clicked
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
void  KeyviaConfigurationWidget::on_pBtnEnergySave_clicked()
{
#if 1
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
    message.id = ID_SETCI;

    message.data[0] = LOBYTE(wEnergyRowCount);

    for(int i = 0 ; i < wEnergyRowCount; i++)
    {
        BYTE bs = LOBYTE(i);
        message.data += bs;
        float value = m_Model_Engergy->item(i, 2)->text().toFloat();
        DWORD dwValue = (DWORD)(value *100);
        message.data += dwordToByte(dwValue);

    }
    emit sendOtherMessage(message);
#endif
}
/*********************************************************************************************
*函数名 : on_pBtnMimicSave_clicked
*函数功能描述 : 保存Display--MimicConfig子元素数据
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
void  KeyviaConfigurationWidget::on_pBtnMimicSave_clicked()
{
    mimic_quick_key = (MiminQuickKey)mimicKeyCom->currentIndex();
    bVisableActiveGroup = showActiveGroupCheckBox->isChecked();
    bVisableTemputerl   = showTempCheckBox->isChecked();
    bVisableLocalRemoteLed = showLocalRemoteCheckBox->isChecked();
    bVisableLocalRemoteSwitch = showLocalRemoteSwitchCheckBox->isChecked();
    bVisableMimicOpConfirmCheckBox = showMimicOpConfirmCheckBox->isChecked();
#ifdef Q_OS_LINUX
    NoteBox(QString(""),tr("Save successfully."),this,QMessageBox::Information);
#endif
    QString filePath =  QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
    QSettings   *keyMimicini = new QSettings(filePath,QSettings::IniFormat);
    keyMimicini->beginGroup("KeyMimic");
    keyMimicini->setValue("Key",(int)(mimic_quick_key));
    keyMimicini->setValue("showActiveGroup",bVisableActiveGroup);
    keyMimicini->setValue("showTemperature",bVisableTemputerl);
    keyMimicini->setValue("showLocalRemoteLed",bVisableLocalRemoteLed);
    keyMimicini->setValue("showLocalRemoteSwitch",bVisableLocalRemoteSwitch);
    keyMimicini->setValue("showMimicOpConfirm",bVisableMimicOpConfirmCheckBox);

    keyMimicini->endGroup();
    //KeyviaDebug() << "save ing mimic";
    delete keyMimicini;

//    QDir dir("/usr/mmcblk1p6/");
//    if(dir.exists())
//    {
//        filePath =  "/usr/mmcblk1p6/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
//        QSettings   *keyMimicini2 = new QSettings(filePath,QSettings::IniFormat);
//        keyMimicini2->beginGroup("KeyMimic");
//        keyMimicini2->setValue("Key",(int)(mimic_quick_key));
//        keyMimicini2->setValue("showActiveGroup",bVisableActiveGroup);
//        keyMimicini2->setValue("showTemperature",bVisableTemputerl);
//        keyMimicini2->setValue("showLocalRemoteLed",bVisableLocalRemoteLed);
//        keyMimicini2->setValue("showLocalRemoteSwitch",bVisableLocalRemoteSwitch);
//        keyMimicini2->setValue("showMimicOpConfirm",bVisableMimicOpConfirmCheckBox);
//        keyMimicini2->endGroup();
//        //KeyviaDebug() << "save ing mimic";
//        delete keyMimicini2;
//    }
//    else
//    {
//        filePath =  "/usr/mmcblk1p7/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "KeyMimic.ind";
//        QSettings   *keyMimicini2 = new QSettings(filePath,QSettings::IniFormat);
//        keyMimicini2->beginGroup("KeyMimic");
//        keyMimicini2->setValue("Key",(int)(mimic_quick_key));
//        keyMimicini2->setValue("showActiveGroup",bVisableActiveGroup);
//        keyMimicini2->setValue("showTemperature",bVisableTemputerl);
//        keyMimicini2->setValue("showLocalRemoteLed",bVisableLocalRemoteLed);
//        keyMimicini2->setValue("showLocalRemoteSwitch",bVisableLocalRemoteSwitch);
//        keyMimicini2->setValue("showMimicOpConfirm",bVisableMimicOpConfirmCheckBox);
//        keyMimicini2->endGroup();
//        //KeyviaDebug() << "save ing mimic";
//        delete keyMimicini2;
//    }

#ifdef Q_OS_LINUX
    system("sync");
#endif

    ((MainWindow*)(pKeyviaMainWindow))->syncfiles("mimic/KeyMimic.ind");

#ifdef Q_OS_WIN
    ((MainWindow*)(pKeyviaMainWindow))->sendLocalHMIconfigToWindows();
#endif

#ifdef Q_OS_LINUX
    ((MainWindow*)(pKeyviaMainWindow))->syncConfigHMItoPC();
#endif

}
/*********************************************************************************************
*函数名 : on_pBtnMimicSave_clicked
*函数功能描述 : 保存Display--LCD子元素数据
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
void  KeyviaConfigurationWidget::on_pBtnLCDSave_clicked()
{


    iBackLightLeave  = backLightLeaveCom->currentText().toInt();
    iTimeBackLightOff = QMapbacklightTime.key( backlightDurationCom->currentText());
    iTimeShowMimic = QMapmainwireTime.key(backmainwireCom->currentText()) ;

    bHaveShowedMimic=true;
    emit refreshMimicTime();

    itransmit_file_to_usb_key = QMapSaveBMPtoUSB.key(SaveBMPtoUSBCom->currentText());
    LED_test_key=QMapLEDTest.key(LEDTestCom->currentText());

    if(iColorStyle!=QMapcoloStyle.key(coloStyleCom->currentText()))
    {
        bRestartByChangeStyle=true;
    }
    else
    {
        bRestartByChangeStyle=false;
    }


    int iShowUpdatePageOnMainBset=pShowUpdatePageOnMainMap.key(ShowUpdatePageOnMainCom->currentText());

    if(iShowUpdatePageOnMain!=iShowUpdatePageOnMainBset)
    {
        ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
        KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdvancedUser);

        if(dlg->exec() != QDialog::Accepted)
        {
            ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

            return;
        }
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    }

    iShowUpdatePageOnMain=pShowUpdatePageOnMainMap.key(ShowUpdatePageOnMainCom->currentText());


#ifdef Q_OS_LINUX
    QString strSH = QString("echo ") + QString::number(iBackLightLeave+3) + QString(" > /sys/devices/platform/backlight/backlight/backlight/brightness ");
    system(strSH.toLocal8Bit());
#endif
    if(bRestartByChangeStyle)
    {
        if(0 == QMessageBox::question(this,NULL,tr("The new Style will take effect after restart HMI \n\nRestart it?"),tr("OK") , tr("Cancel")) )
        {
            iColorStyle=QMapcoloStyle.key(coloStyleCom->currentText()) ;
            QString filePath =  QDir::currentPath() + "/" +CONFIG_RELATIVE_PATH + "lcd.ini";
            QSettings  *lcdini = new QSettings(filePath,QSettings::IniFormat);
            lcdini->beginGroup("Lcd");
            lcdini->setValue("BackLightLeave",iBackLightLeave);
            lcdini->setValue("TimeBackLightOff",iTimeBackLightOff);
            lcdini->setValue("TimeShowMimic",iTimeShowMimic);
            lcdini->setValue("ColoStyle",iColorStyle);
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
#ifdef Q_OS_LINUX
            system("sync");
            ((MainWindow*)(pKeyviaMainWindow))->syncfiles("config/lcd.ini");
            QProcess::execute("/usr/local/tslibtest/bin/ts_calibrate -s \"Restarting, please waiting for 30 seconds at most\" 1");
            QProcess::execute("killall -9 \"dcp3\"");
            QProcess::execute("killall -9 \"recoverymode\"");
#endif
#ifdef Q_OS_WIN
    ((MainWindow*)(pKeyviaMainWindow))->sendLocalHMIconfigToWindows();
#endif
            return;
        }

    }
    else
    {

        QString filePath =  QDir::currentPath() + "/" +CONFIG_RELATIVE_PATH + "lcd.ini";
        QSettings   *lcdini = new QSettings(filePath,QSettings::IniFormat);
        lcdini->beginGroup("Lcd");
        lcdini->setValue("BackLightLeave",iBackLightLeave);
        lcdini->setValue("TimeBackLightOff",iTimeBackLightOff);
        lcdini->setValue("TimeShowMimic",iTimeShowMimic);
        lcdini->setValue("ColoStyle",iColorStyle);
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
#ifdef Q_OS_LINUX
        system("sync");
        ((MainWindow*)(pKeyviaMainWindow))->syncfiles("config/lcd.ini");
#endif

        bRefreshLCDBackLightOffTimer=true;
#ifdef Q_OS_LINUX
       NoteBox(QString(""),tr("Save successfully."),this,QMessageBox::Information);
#endif
    }



     ((MainWindow*)(pKeyviaMainWindow))->ShowEnableButton();

#ifdef Q_OS_WIN
    ((MainWindow*)(pKeyviaMainWindow))->sendLocalHMIconfigToWindows();
#endif


#ifdef Q_OS_LINUX
    ((MainWindow*)(pKeyviaMainWindow))->syncConfigHMItoPC();
#endif

}
/*********************************************************************************************
*函数名 : on_pBtnLocalRemoteControlMode_clicked
*函数功能描述 : 保存L/R Control子页面数据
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
void  KeyviaConfigurationWidget::on_pBtnLocalRemoteControlMode_clicked()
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
    message.id = ID_SETREMOTELOCALCONTROLMODE;
    message.data[0] = 0x09;

    if(0 == localremoteControlModeCom->currentIndex())
    {
        message.data[1] = 0;
    }
    else if(1 == localremoteControlModeCom->currentIndex())
    {
        message.data[1] = 1;
    }
    else
    {
        NoteBox(QString(""),tr("Check value"),this,QMessageBox::Information);
        return;
    }
    pBtnLocalRemoteConrolModeSave->setEnabled(false);


    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+64,0,":",LOG_INDEX_BASE+65+localremoteControlModeCom->currentIndex()));


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+64,0,"",0));
    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendOtherMessage(message);

}
/*********************************************************************************************
*函数名 : LocalRemoteCheckBoxstateChanged
*函数功能描述 : 当L/R Control子页面数据有更新时，更新下拉框状态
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
void  KeyviaConfigurationWidget::LocalRemoteCheckBoxstateChanged()
{
    if(showLocalRemoteCheckBox->isChecked())
    {
        showLocalRemoteSwitchCheckBox->setEnabled(true);
        if(bVisableLocalRemoteSwitch)
            showLocalRemoteSwitchCheckBox->setCheckState(Qt::Checked);
        else
            showLocalRemoteSwitchCheckBox->setCheckState(Qt::Unchecked);
    }
    else
    {
        showLocalRemoteSwitchCheckBox->setCheckState(Qt::Unchecked);
        showLocalRemoteSwitchCheckBox->setEnabled(false);
    }
}
/*********************************************************************************************
*函数名 : on_pTempCheckBox_enter
*函数功能描述 : 改变Display--Mimic Config--show Tempreature状态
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
void  KeyviaConfigurationWidget::on_pTempCheckBox_enter()
{
    if(showTempCheckBox->isChecked())
        showTempCheckBox->setCheckState(Qt::Unchecked);
    else
        showTempCheckBox->setCheckState(Qt::Checked);
}
/*********************************************************************************************
*函数名 : on_pActiveGroupCheckBox_enter
*函数功能描述 : 改变Display--Mimic Config--show Active Group状态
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
void  KeyviaConfigurationWidget::on_pActiveGroupCheckBox_enter()
{
    if(showActiveGroupCheckBox->isChecked())
        showActiveGroupCheckBox->setCheckState(Qt::Unchecked);
    else
        showActiveGroupCheckBox->setCheckState(Qt::Checked);
}
/*********************************************************************************************
*函数名 : on_pLocalRemoteCheckBox_enter
*函数功能描述 : 改变Display--Mimic Config--show Local Remote状态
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
void  KeyviaConfigurationWidget::on_pLocalRemoteCheckBox_enter()
{
    if(showLocalRemoteCheckBox->isChecked())
        showLocalRemoteCheckBox->setCheckState(Qt::Unchecked);
    else
        showLocalRemoteCheckBox->setCheckState(Qt::Checked);
}
/*********************************************************************************************
*函数名 : on_pLocalRemoteCheckBox_enter
*函数功能描述 : 改变Display--Mimic Config--show Remote Switch状态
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
void  KeyviaConfigurationWidget::on_pLocalRemoteSwitchCheckBox_enter()
{
    if(showLocalRemoteSwitchCheckBox->isChecked())
        showLocalRemoteSwitchCheckBox->setCheckState(Qt::Unchecked);
    else
        showLocalRemoteSwitchCheckBox->setCheckState(Qt::Checked);
}
/*********************************************************************************************
*函数名 : receiveOtherMessage
*函数功能描述 : 帧数据处理函数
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
void  KeyviaConfigurationWidget::receiveOtherMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(message.id == ID_GETBIPARAM)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);

        if ((0x20 == (data[10]&0x20)))
        {
            return;
        }

        if (wStart == 0)
        {
            cacheBIParamData.clear();
        }

        cacheBIParamData += data.mid(17, data.size() - 17 -1);

        if (((data[8] & 0x40) == 0x40) || ((data[8] & 0xC0) == 0xC0))
        {
            WORD time;
            WORD  wControl;
            QModelIndex s;
            for(int i = 0; i < wBIRowCount; i++)
            {
                time = MAKEWORD(cacheBIParamData[2+i*4], cacheBIParamData[3+i*4]);
                wControl = MAKEWORD(cacheBIParamData[i*4], cacheBIParamData[i*4 + 1]);
                s = m_Model_BI->index(i,4,QModelIndex());
                m_Model_BI->setData(s,QString::number(time));
                s = m_Model_BI->index(i,2,QModelIndex());
                (((wControl>>1) &0x01) == 0x01 )?m_Model_BI->setData(s,tr("Enable")):m_Model_BI->setData(s,tr("Disable"));
                s = m_Model_BI->index(i,3,QModelIndex());
                (((wControl>>2) &0x01) == 0x01 )?m_Model_BI->setData(s,tr("Yes")):m_Model_BI->setData(s,tr("No"));
            }

            if(currentUserType >= AdvancedUser)
            {
                pBtnBISave->setEnabled(true);
            }

        }
    }

    else if(message.id == ID_SETBIPARAM)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

//        qDebug()<<wStart<<wCount<<QString::number(data[10],16);

        if (0x20 == (data[10]&0x20))
        {
            NoteBox(QString(""),tr("Save failed."),this,QMessageBox::Information);
            return;
        }

        if (wStart + wCount == wBIRowCount)
        {
            NoteBox(QString(""),tr("Save successfully."),this,QMessageBox::Information);
        }
        else
        {
            if (wStart + wCount  + PREFRAME_MAXCOUNT <= wBIRowCount)
                setOtherBIParamValue(wStart + wCount, PREFRAME_MAXCOUNT);
            else
                setOtherBIParamValue(wStart + wCount, wBIRowCount - (wStart + wCount));

        }
    }
    else if(message.id == ID_GETRCATTRIBUTE)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wCount+ wStart > wRCRowCount) || (0x20 == (data[10]&0x20)))
        {
            return;
        }

        if((wCount+ wStart) == wRCRowCount)
        {
            pBtnRCSave->setEnabled(true);
        }

        wAttritus.clear();
        WORD wValue;
        DWORD wAttribute;
        BYTE flag;
        QModelIndex s;


        for(int i = 0; i <wCount; i++)
        {
            memcpy(&wAttribute, data.data()+ 6 *i + 17, 4);
            memcpy(&wValue, data.data()+ 6 *i + 17+4, 2);
            wAttritus.append(wAttribute);
            flag =(( wAttribute >> 2 )& 0x01) ;
            s = m_Model_RC->index(i,3,QModelIndex());
            m_Model_RC->setData(s,QString::number(wValue));
            s = m_Model_RC->index(i,4,QModelIndex());

            if(strList_Config_RC_Attribute.length() < (int)flag)
            {
                NoteBox(QString(""),tr("Get Remote Control data wrong."),this,QMessageBox::Information);
                pBtnRCSave->setEnabled(false);
                return;
            }
            m_Model_RC->setData(s,strList_Config_RC_Attribute.at(flag));
        }

    }
    else if(message.id == ID_SETRCATTRIBUTE)
    {
        QByteArray data = message.data;
        if (0x20 == (data[10]&0x20))
        {
            NoteBox(QString(""),tr("Save failed."),this,QMessageBox::Information);
        }
        else
        {
            NoteBox(QString(""),tr("Save successfully."),this,QMessageBox::Information);
        }
    }

    else if(message.id == ID_GETCI)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wEnergyRowCount) || (0x20 == (data[10]&0x20)))
        {
            return;
        }
        long lRMValue;
        double dRMValue;
        QString strValue;
        QModelIndex s;
        for(int i= 0; i < wEnergyRowCount; i++)
        {
            memcpy(&lRMValue, data.data()+ 5 *i + 17, 4);

            dRMValue = (float)lRMValue;
            for (int j = 0; j < 2; j++)
            {
                 dRMValue = dRMValue/10;
            }

            strValue =  QString::number(dRMValue, 'f', 2);
            s = m_Model_Engergy->index(i,2,QModelIndex());
            m_Model_Engergy->setData(s,strValue);
        }


    }
    else if (message.id == ID_SETCI)
    {
        QByteArray data = message.data;
        if (0x20 == (data[10]& 0x20))
        {
            NoteBox(QString(""),tr("Save failed."),this,QMessageBox::Information);
        }
        else
        {
           NoteBox(QString(""),tr("Save successfully."),this,QMessageBox::Information);
        }

    }
    else if(message.id == ID_SETREMOTELOCALCONTROLMODE)
    {
        QByteArray data = message.data;
        if (0x20 == (data[10]& 0x20))
        {
            NoteBox(QString(""),tr("Save failed."),this,QMessageBox::Information);
        }
        else
        {
           NoteBox(QString(""),tr("Save successfully."),this,QMessageBox::Information);
           iControlModeLocalRemote = data[13];
           localremoteControlModeCom->setEnabled(true);
           localremoteControlModeCom->setCurrentIndex(iControlModeLocalRemote);


        }
        pBtnLocalRemoteConrolModeSave->setEnabled(true);
    }
    else if(message.id == ID_WINDOWSWRITECONFIGTOHMI)
    {
       if(!bInScreenShow)
        NoteBox(QString(""),tr("Save successfully."),this,QMessageBox::Information);
    }
}
/*********************************************************************************************
*函数名 : currentTabChanger
*函数功能描述 : 当tab焦点改变时当前页面刷新数据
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
void  KeyviaConfigurationWidget::currentTabChanger(int tab)
{
    (void)tab;
    if(!bFinishLoadWidget)
    {
      return;
    }

    bFocusInTable=false;
    if(RCTable->hasFocus())
    {
        RCTable->clearSelection();
    }

    if(BITable->hasFocus())
    {
        BITable->clearSelection();
    }

    QString strTemp = otherTabWidget->tabText(otherTabWidget->currentIndex());
    if(strTemp.contains(tr("Digital Input")) )
    {
        on_pBtnBIRefresh_clicked();
    }
    if(strTemp.contains(tr("Remote Control")) )
    {
        on_pBtnRCRefresh_clicked();
    }

    if(strTemp.contains(tr("L/R Control")))
    {
        refreshLocalRemoteContrilModeDataWidget();
    }



    info->setText("");
    info->setHidden(true);
}

/*********************************************************************************************
*函数名 : event
*函数功能描述 : 当回车时，更改Display--Mimic Config数据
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
bool KeyviaConfigurationWidget::event(QEvent *e)
{
    if(!bFinishLoadWidget)
    {
      return true;
    }

    if(stopRsponseALLEvent)
        return true;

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
            if((QCheckBox * )focusWidget() == showTempCheckBox)
                on_pTempCheckBox_enter();
            else    if((QCheckBox * )focusWidget() == showActiveGroupCheckBox)
                on_pActiveGroupCheckBox_enter();
            else    if((QCheckBox * )focusWidget() == showLocalRemoteCheckBox)
                on_pLocalRemoteCheckBox_enter();
            else    if((QCheckBox * )focusWidget() == showLocalRemoteSwitchCheckBox)
                on_pLocalRemoteSwitchCheckBox_enter();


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
            break;

        default:
            break;
        }
    }

    return QWidget::event(e);
}
/*********************************************************************************************
*函数名 : eventFilter
*函数功能描述 : 当按tab键时，更新聚焦状态，防止在表格内循环聚焦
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
bool KeyviaConfigurationWidget::eventFilter(QObject *obj, QEvent *event)
{

    if(stopRsponseALLEvent)
        return true;

    if(!bFinishLoadWidget)
    {
      return true;
    }


    if(obj == BITable||obj == RCTable)
    {
        if(event->type() == QEvent::FocusIn)
        {
            bFocusInTable=true;
        }

        if(event->type() == QEvent::FocusAboutToChange)
        {
            if((BITable->hasFocus())||(RCTable->hasFocus()))
            {
              bEditTable=true;
            }
        }

        if(event->type() == QEvent::KeyRelease)
        {
            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);

            if(key_event->key() == Qt::Key_Tab)
            {
                if(BITable->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_Model_BI->index(0,1,QModelIndex());
                        BITable->setCurrentIndex(s);
                        BITable->selectRow(BITable->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInTable=false;
                        BITable->clearSelection();
                        pBtnBISave->setFocus();
                        return true;
                    }
                    return true;
                }
                else if(RCTable->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_Model_RC->index(0,1,QModelIndex());
                        RCTable->setCurrentIndex(s);
                        RCTable->selectRow(RCTable->currentIndex().row());
                        return true;
                    }else
                    {
                        bFocusInTable=false;
                        RCTable->clearSelection();
                        pBtnRCSave->setFocus();
                        return true;
                    }
                    return true;
                }
            }
        }

    }

    return QWidget::eventFilter(obj,event);

}
/*********************************************************************************************
*函数名 : on_EnterKeyPressed
*函数功能描述 : 当按回车键时，触发编辑（槽函数，连接到各表）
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
void  KeyviaConfigurationWidget::on_EnterKeyPressed()
{
    if(bFinishLoadWidget)
    {

        if(BITable->hasFocus())
            emit BITable->edit(
                    BITable->selectionModel()->currentIndex());
        else if(RCTable->hasFocus())
            emit RCTable->edit(
                    RCTable->selectionModel()->currentIndex());
    }


}

/*********************************************************************************************
*函数名 : keyReleaseEvent
*函数功能描述 : 当按回车键时，触发编辑（连接到按键）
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

void  KeyviaConfigurationWidget::keyReleaseEvent(QKeyEvent *event)
{
     if(!bFinishLoadWidget)
     {
       return;
     }

     if(stopRsponseALLEvent)
         return;

     switch (event->key())
     {
     case Qt::Key_ChannelUp:
     case Qt::Key_ChannelDown:
         break;
     case Qt::Key_Tab://数字键盘的Tab键
     case Qt::Key_Return://数字键盘的Enter键
     case Qt::Key_Enter://Enter键
     {
#if 1
         if(bFinishLoadWidget)
         {

             if(BITable->hasFocus())
                 emit BITable->clicked(
                         BITable->selectionModel()->currentIndex());
             else if(RCTable->hasFocus())
                 emit RCTable->clicked(
                         RCTable->selectionModel()->currentIndex());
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
