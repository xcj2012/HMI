/*************************************************************************
*
*   KeyviaMeasurement2Widget
*
*
*   软件模块：Measurement页面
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
#include "keyviameasurement2widget.h"
/*********************************************************************************************
*函数名 : KeyviaMeasurement2Widget
*函数功能描述 : 初始化数据
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaMeasurement2Widget::KeyviaMeasurement2Widget(QWidget *parent) :
    QWidget(parent)
{
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    memset(iSkipShow,255,40);
    iSkipedCount=0;
    reTryGetAIparaTimes=0;
    bFocusInTable=false;
    bRefreshEnergyTable=true;
    bGetAIPara=false;
    CBkeepONTimerow=65535;
}
/*********************************************************************************************
*函数名 : setupWidget
*函数功能描述 : 构建页面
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
void  KeyviaMeasurement2Widget::setupWidget()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);
    setContentsMargins(0,0,0,0);
    mainLayout->setContentsMargins(0,0,0,0);

    MeasurementTabWidget = new QTabWidget(this);
    mainLayout->addWidget(MeasurementTabWidget);

    MeasurementWidget = new QWidget(this);
    MeasurementTabWidget->addTab(MeasurementWidget,tr("Measurement"));

    AISourceWidget = new QWidget(this);
    MeasurementTabWidget->addTab(AISourceWidget,tr("AI Source"));

    EnergyWidget = new QWidget(this);
    MeasurementTabWidget->addTab(EnergyWidget,tr("Energy"));

    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
    {
      FaultLocationWidget = new QWidget(this);
      MeasurementTabWidget->addTab(FaultLocationWidget,tr("Fault Location"));
    }

    info = new QLabel(this);
    info->setText("");
    QHBoxLayout *pInfoHBox  = new QHBoxLayout();
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    info->setPalette(paWhite);
    pInfoHBox->addWidget(info);
    pInfoHBox->addStretch();
    mainLayout->addLayout(pInfoHBox);

    info->setAlignment(Qt::AlignLeft);

    connect(MeasurementTabWidget,SIGNAL(currentChanged(int)),this,SLOT(TabChanged()));

    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
      setupFaultLocationWidget();


    setupMeasurementWidget();


    pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeDone()));

    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeOutEnergy()));

    pTimer->start(1000);

    QTimer *pGetMeasurementParaTimer = new QTimer(this);
    connect(pGetMeasurementParaTimer, SIGNAL(timeout()), this, SLOT(getMeasurementPara()));

    pGetMeasurementParaTimer->start(1000);


#ifdef Q_OS_LINUX
    MeasurementTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                        QTabBar::tab{height:45}\
                                  QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                  QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                  QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                  ");
#else
    MeasurementTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                        QTabBar::tab{height:45}\
                                  QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                  QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                  QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                                  ");
#endif

}
/*********************************************************************************************
*函数名 : setupDataWidget
*函数功能描述 : 初始化数据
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
void  KeyviaMeasurement2Widget::setupDataWidget()
{

    setupMeasurementDataWidget();
    setupAISourceWidget();
    setupAISourceDataWidget();

    setupOtherEnergyWidget();
    setupOtherEnergyDataWidget();


    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
       setupFaultLocationDataWidget();


    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
}
/*********************************************************************************************
*函数名 : setupAISourceWidget
*函数功能描述 : 创建AI Source页面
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
void  KeyviaMeasurement2Widget::setupAISourceWidget()
{
    QVBoxLayout *ChannelSourceVLayout = new QVBoxLayout();
    AISourceWidget->setLayout(ChannelSourceVLayout);
    AISourceTable =  new KeyviaTableView(this);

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
    pBtnChannelSourceStop->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnChannelSourceRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnChannelSourceStop->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnChannelSourceRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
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

    pListAISource.clear();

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
            pListAISource.append(allCount);

            count++;
        }
        allCount++;
    }


    wAISourceRowCount = count;
    wAISourceCurrentRow = 5;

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
    AISourceTable->setColumnWidth(1,170);
    AISourceTable->setColumnWidth(2,90);
    AISourceTable->setColumnWidth(3,80);
    AISourceTable->setColumnWidth(4,80);
    m_Model_AISource->addAlignLeftColumn(1);
}
/*********************************************************************************************
*函数名 : setupAISourceDataWidget
*函数功能描述 : 初始化AI Source页面数据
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
void  KeyviaMeasurement2Widget::setupAISourceDataWidget()
{
    pAISourceTimer = new QTimer(this);
    stopTimer(pAISourceTimer);
    pBtnChannelSourceRefresh->setEnabled(true);
    pBtnChannelSourceStop->setEnabled(false);

    strlist_Test_AISource_Unit << "mA" << "mA" << "mV" << "V" << "V" << "mA";
    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    QModelIndex s;
    QString str;
    int n = 0;
    for(int i = 0; i < pListAISource.length(); i++)
    {
        int index=pListAISource.at(i);

        rmDisp = list->at(index);

        s = m_Model_AISource->index(n,0,QModelIndex());
        m_Model_AISource->setData(s,n+1);

        str = "";

        bool ok = false;
        if(moduleobject->m_TNameConfTable.wRMCount!=0)
        {
            str = moduleobject->GetRMName(index,&ok);
        }

        if(!ok)
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                str = QString::fromUtf8(g_dbTranslator.GetRMTr(index));
            }
            else
            {
                str = GetCorrectUnicode(QByteArray(rmDisp.strCHName));
            }
        }



        s = m_Model_AISource->index(n,1,QModelIndex());
        m_Model_AISource->setData(s,str);

        str = QString(rmDisp.strSymbol);

        s = m_Model_AISource->index(n,2,QModelIndex());
        m_Model_AISource->setData(s,str);

        ok=false;
        str = moduleobject->GetRMUnitByIndex(index,&ok);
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

    connect(AISourceTable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellAISourcewidgetCurrentChanged(QModelIndex,QModelIndex)));

    pBtnChannelSourceRefresh->setHidden(true);
    pBtnChannelSourceStop->setHidden(true);
    on_pBtnAISourceRefresh_clicked();
    AISourceTable->installEventFilter(this);



}
/*********************************************************************************************
*函数名 : cellAISourcewidgetCurrentChanged
*函数功能描述 : AI Source表格聚焦位置变化后，更新底部信息条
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
void  KeyviaMeasurement2Widget::cellFaultLocationwidgetCurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;

    QString strTemp = MeasurementTabWidget->tabText(MeasurementTabWidget->currentIndex());
    if(!strTemp.contains(tr("Fault Location")) )
    {
        return;
    }

    QModelIndex item = current;

    int row = item.row();

    if(row < 0)
        return;
    info->setText(m_Model_FaultLocation->item(row,1)->text());
    info->setHidden(false);
}


void  KeyviaMeasurement2Widget::cellAISourcewidgetCurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;

    QString strTemp = MeasurementTabWidget->tabText(MeasurementTabWidget->currentIndex());
    if(!strTemp.contains(tr("AI Source")) )
    {
        return;
    }

    QModelIndex item = current;

    int row = item.row();

    if(row < 0)
        return;
    info->setText(m_Model_AISource->item(row,1)->text());
    info->setHidden(false);
}
/*********************************************************************************************
*函数名 : timeOutChannelSource
*函数功能描述 : 获取AI Source 数据，然后获取AI Source单位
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
void  KeyviaMeasurement2Widget::timeOutChannelSource()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETAI;


    WORD Length=pListAISource.at(pListAISource.length()-1)-wAISourceStartId+1;


    message.data[0] = LOBYTE(wAISourceStartId);
    message.data[1] = HIBYTE(wAISourceStartId);
    message.data[2] = LOBYTE(Length);
    message.data[3] = HIBYTE(Length);
    emit sendMeasurementMessage(message);


    TRXMessage message2;
    message2.type = 0;
    message2.id = ID_GETINCHNNELRANGE;

    emit sendMeasurementMessage(message2);


    bSendMeasurement=false;
    bSendAISource=true;
    reTryTimes=5;     //skip retry

}
/*********************************************************************************************
*函数名 : on_pBtnAISourceRefresh_clicked
*函数功能描述 : 刷新AI Source数据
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
void  KeyviaMeasurement2Widget::on_pBtnAISourceRefresh_clicked()
{
    QModelIndex s;
    for(int i = 0; i < wAISourceRowCount; i++)
    {
        s = m_Model_AISource->index(i,3,QModelIndex());
        m_Model_AISource->setData(s,"");
    }
    pBtnChannelSourceRefresh->setEnabled(false);
    pBtnChannelSourceStop->setEnabled(true);
    startTimer(pAISourceTimer,1);
}
/*********************************************************************************************
*函数名 : setupMeasurementWidget
*函数功能描述 : 构建Measurement页面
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
void  KeyviaMeasurement2Widget::setupMeasurementWidget()
{


    QVBoxLayout *MeasurementVLayout = new QVBoxLayout();
    MeasurementVLayout->setContentsMargins(0,0,0,0);
    MeasurementWidget->setLayout(MeasurementVLayout);

    MeasurementTable =  new QTableView(this);
#if defined(Q_OS_WIN)
    MeasurementTable->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif
    m_Model = new KeyviaCenterModel(this);
    MeasurementTable->setModel(m_Model);
    MeasurementVLayout->addWidget(MeasurementTable);


    MeasurementTable->hide();

    KeyviaItemText *No_text     = new KeyviaItemText(this);
    KeyviaItemText *Name_text   = new KeyviaItemText(this);
    KeyviaItemText *Index_text  = new KeyviaItemText(this);
    KeyviaItemText *Value_text  = new KeyviaItemText(this);
    KeyviaItemText *Unit_text   = new KeyviaItemText(this);

    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);
    int count = 0;
    if(isdcp3vld)
    {
        while(i.hasNext())
        {
            rmDisp = i.next();

            if (0x02 != (rmDisp.dwCtrlWord & 0x06))
            {
                break;
            }

            count++;
        }
    }
    else
    {
        while(i.hasNext())
        {
            rmDisp = i.next();

            if (0x02 != (rmDisp.dwCtrlWord & 0x06))
            {
                iSkipShow[iSkipedCount]=count;
                iSkipedCount++;
            }
            count++;
        }
    }

    wMeasurementRowCount = count;
    wMeasurementColCount = 5;

    m_Model->setColumnCount(wMeasurementColCount);
    m_Model->setRowCount(wMeasurementRowCount-iSkipedCount-pListFalutShow.length());
    MeasurementTable->verticalHeader()->setHidden(true);


    QStringList headers;
    headers<<tr("No.") << tr("Name")<< tr("Index") << tr("Value")<< tr("Unit");
    m_Model->setHorizontalHeaderLabels(headers);

    MeasurementTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    MeasurementTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    MeasurementTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    MeasurementTable->horizontalHeader()->setStretchLastSection(true);
    MeasurementTable->verticalScrollBar()->setStyleSheet(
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

    MeasurementTable->setItemDelegateForColumn(0,No_text);
    MeasurementTable->setItemDelegateForColumn(1,Name_text);
    MeasurementTable->setItemDelegateForColumn(2,Index_text);
    MeasurementTable->setItemDelegateForColumn(3,Value_text);
    MeasurementTable->setItemDelegateForColumn(4,Unit_text);

#ifdef Q_OS_LINUX
    QString background_color_sheet = "background-color:rgb(40,143,218);";
#else
    QString background_color_sheet = "background-color:rgb(218,143,40);";
#endif
    QString fontsize_sheet = QString("font-size:16px;"); //设置字号
    QString font_sheet = QString("font: SimSun;");//宋体
    QString stylesheet = QString("QHeaderView::section{") + background_color_sheet/* + font_sheet*/
            + fontsize_sheet + "}" ;
    MeasurementTable->verticalHeader()->setStyleSheet(stylesheet);
    MeasurementTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    MeasurementTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    MeasurementTable->setColumnWidth(0,35);
    MeasurementTable->setColumnWidth(1,180);
    MeasurementTable->setColumnWidth(2,60);
    MeasurementTable->setColumnWidth(3,90);
    MeasurementTable->setColumnWidth(4,50);
    MeasurementTable->installEventFilter(this);


}


void  KeyviaMeasurement2Widget::setupFaultLocationWidget()
{


    pListFalutShow.clear();
    pListFalutDec.clear();

    QVBoxLayout *MeasurementVLayout = new QVBoxLayout();
    MeasurementVLayout->setContentsMargins(0,0,0,0);
    FaultLocationWidget->setLayout(MeasurementVLayout);

    FaultLocationTable =  new QTableView(this);
#if defined(Q_OS_WIN)
    FaultLocationTable->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif
    m_Model_FaultLocation = new KeyviaCenterModel(this);
    FaultLocationTable->setModel(m_Model_FaultLocation);
    MeasurementVLayout->addWidget(FaultLocationTable);

    KeyviaItemText *No_text     = new KeyviaItemText(this);
    KeyviaItemText *Name_text   = new KeyviaItemText(this);
    KeyviaItemText *Index_text  = new KeyviaItemText(this);
    KeyviaItemText *Value_text  = new KeyviaItemText(this);
    KeyviaItemText *Unit_text   = new KeyviaItemText(this);

    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);
    int count = 0;

    while(i.hasNext())
    {
        rmDisp = i.next();

        if ((0 != (rmDisp.dwCtrlWord>>5 & 0x1))&&(0 != (rmDisp.dwCtrlWord>>1 & 0x1)))
        {
            pListFalutShow.append(count);
            pListFalutDec.append(rmDisp.wDec);

        }
        count++;
    }

    wFaultLocationCount = pListFalutShow.length();
    wFaultLocationColCount = 5;

    m_Model_FaultLocation->setColumnCount(wFaultLocationColCount);
    m_Model_FaultLocation->setRowCount(wFaultLocationCount);
    FaultLocationTable->verticalHeader()->setHidden(true);


    QStringList headers;
    headers<<tr("No.") << tr("Name")<< tr("Index") << tr("Value")<< tr("Unit");
    m_Model_FaultLocation->setHorizontalHeaderLabels(headers);

    FaultLocationTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    FaultLocationTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    FaultLocationTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    FaultLocationTable->horizontalHeader()->setStretchLastSection(true);
    FaultLocationTable->verticalScrollBar()->setStyleSheet(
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

    FaultLocationTable->setItemDelegateForColumn(0,No_text);
    FaultLocationTable->setItemDelegateForColumn(1,Name_text);
    FaultLocationTable->setItemDelegateForColumn(2,Index_text);
    FaultLocationTable->setItemDelegateForColumn(3,Value_text);
    FaultLocationTable->setItemDelegateForColumn(4,Unit_text);

#ifdef Q_OS_LINUX
    QString background_color_sheet = "background-color:rgb(40,143,218);";
#else
    QString background_color_sheet = "background-color:rgb(218,143,40);";
#endif
    QString fontsize_sheet = QString("font-size:16px;"); //设置字号
    QString font_sheet = QString("font: SimSun;");//宋体
    QString stylesheet = QString("QHeaderView::section{") + background_color_sheet/* + font_sheet*/
            + fontsize_sheet + "}" ;
    FaultLocationTable->verticalHeader()->setStyleSheet(stylesheet);
    FaultLocationTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    FaultLocationTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    FaultLocationTable->setColumnWidth(0,35);
    FaultLocationTable->setColumnWidth(1,180);
    FaultLocationTable->setColumnWidth(2,60);
    FaultLocationTable->setColumnWidth(3,90);
    FaultLocationTable->setColumnWidth(4,50);
    FaultLocationTable->installEventFilter(this);



}
/*********************************************************************************************
*函数名 : startTimer
*函数功能描述 : 开启定时器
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
void  KeyviaMeasurement2Widget::startTimer(QTimer *timer,int state)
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
/*********************************************************************************************
*函数名 : startTimer
*函数功能描述 : 关闭定时器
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
void  KeyviaMeasurement2Widget::stopTimer(QTimer *timer)
{
    if(timer->isActive())
    {
        timer->stop();
    }
}
/*********************************************************************************************
*函数名 : setupMeasurementDataWidget
*函数功能描述 : 初始化Measurement页面数据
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
void  KeyviaMeasurement2Widget::setupMeasurementDataWidget()
{
    wMeasurementDecslist.clear();
    T130_RM_Disp tcDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int n = 0;
    int skiped=0;
    int rawid=0;
    iShowCount=0;
    QModelIndex s;
    while(i.hasNext())
    {

        if(n >= wMeasurementRowCount-iSkipedCount)
            break;

        if(rawid==iSkipShow[skiped])
        {
            skiped++;
            tcDisp = i.next();
            rawid++;

            continue;
        }

        bool bSkipShowFalut=false;
        for(int ii=0;ii<pListFalutShow.length();ii++)
        {
            if(rawid==pListFalutShow.at(ii))
            {
                bSkipShowFalut=true;
                break;

            }
        }
        if(bSkipShowFalut)
        {
            tcDisp = i.next();
            rawid++;
            continue;
        }

        iShow[iShowCount]=rawid;
        iShowCount++;


        tcDisp = i.next();
        QString str;

        s = m_Model->index(n,0,QModelIndex());
        m_Model->setData(s,n+1);
        m_Model->item(n,0)->setTextAlignment(Qt::AlignHCenter);


        bool ok = false;
        if(moduleobject->m_TNameConfTable.wRMCount!=0)
        {

            str = moduleobject->GetRMName(rawid,&ok);
        }

        if(!ok)
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                str = QString::fromUtf8(g_dbTranslator.GetRMTr(rawid));
            }
            else
            {
                str = GetCorrectUnicode(QByteArray(tcDisp.strCHName));
            }
        }


        QString strEng = GetCorrectUnicode(QByteArray(tcDisp.strCHName)).mid(0,MAX_NAME_LEN);

        if(QString("CB keep ON Time")  == strEng)
        {
            CBkeepONTimerow=n;
        }

        s = m_Model->index(n,1,QModelIndex());
        m_Model->setData(s,str);

        str = "";
        str = GetCorrectUnicode(QByteArray(tcDisp.strSymbol));

        s = m_Model->index(n,2,QModelIndex());
        m_Model->setData(s,str);

        str = "";
        s = m_Model->index(n,3,QModelIndex());
        m_Model->setData(s,str);

        str = "";
        str = GetCorrectUnicode(QByteArray(tcDisp.strUnit));
        s = m_Model->index(n,4,QModelIndex());
        m_Model->setData(s,str);

        wMeasurementDecslist.append(tcDisp.wDec);
        MeasurementTable->setRowHeight(n,40);
        n++;
        rawid++;
    }

    connect(this,SIGNAL(sendMeasurementMessage(TRXMessage)),
            ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_AIMessage(TRXMessage)),
            this,SLOT(receiveMeasurementMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_inChannelRangeMessage(TRXMessage)),
            this,SLOT(receiveMeasurementMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_CIMessage(TRXMessage)),
            this,SLOT(receiveMeasurementMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_cleanCBKeepOnTimeMessage(TRXMessage)),
            this,SLOT(receiveMeasurementMessage(TRXMessage)));
    connect((((MainWindow*)pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_AIParaMessage(TRXMessage)),
            this,SLOT(receiveMeasurementMessage(TRXMessage)));

    connect(MeasurementTable,SIGNAL(clicked(QModelIndex)),this,SLOT(cellMeasurementTableClicked(QModelIndex)));
    connect(MeasurementTable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellMeasurementcurrentChanged(QModelIndex,QModelIndex)));

}


void  KeyviaMeasurement2Widget::setupFaultLocationDataWidget()
{
    T130_RM_Disp tcDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);

    int count = 0;
    int rawid=0;
    QModelIndex s;


    for(int i=0;i<pListFalutShow.length();i++)
    {

        if(pListFalutShow.at(i)>list->length())
            continue;

        rawid = pListFalutShow.at(i);

        tcDisp=moduleobject->KF130_RMList.at(rawid);

        QString str;
        s = m_Model_FaultLocation->index(i,0,QModelIndex());
        m_Model_FaultLocation->setData(s,i+1);
        m_Model_FaultLocation->item(i,0)->setTextAlignment(Qt::AlignHCenter);


        bool ok = false;
        if(moduleobject->m_TNameConfTable.wRMCount!=0)
        {

            str = moduleobject->GetRMName(rawid,&ok);
        }

        if(!ok)
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                str = QString::fromUtf8(g_dbTranslator.GetRMTr(rawid));
            }
            else
            {
                str = GetCorrectUnicode(QByteArray(tcDisp.strCHName));
            }
        }

        s = m_Model_FaultLocation->index(i,1,QModelIndex());
        m_Model_FaultLocation->setData(s,str);

        str = "";
        str = GetCorrectUnicode(QByteArray(tcDisp.strSymbol));

        s = m_Model_FaultLocation->index(i,2,QModelIndex());
        m_Model_FaultLocation->setData(s,str);

        str = "";
        s = m_Model_FaultLocation->index(i,3,QModelIndex());
        m_Model_FaultLocation->setData(s,str);

        str = "";
        str = GetCorrectUnicode(QByteArray(tcDisp.strUnit));
        s = m_Model_FaultLocation->index(i,4,QModelIndex());
        m_Model_FaultLocation->setData(s,str);

        wFaultLocationDecslist.append(tcDisp.wDec);
        FaultLocationTable->setRowHeight(i,40);

    }

    wFaultLocationCount=count;

    connect(FaultLocationTable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellFaultLocationwidgetCurrentChanged(QModelIndex,QModelIndex)));


}

/*********************************************************************************************
*函数名 : timeDone
*函数功能描述 : 定时器槽函数，获取getMeasurement数据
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
void  KeyviaMeasurement2Widget::timeDone()
{
    getMeasurement();
}
/*********************************************************************************************
*函数名 : getMeasurement
*函数功能描述 : 获取getMeasurement数据，发送数据帧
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
void  KeyviaMeasurement2Widget::getMeasurement()
{

    if((bSendAISource)&&(!bSendMeasurement)&&(reTryTimes<5))
    {
        reTryTimes++;
        return;
    }

    reTryTimes=0;

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETAI;

    message.data[0] = LOBYTE(0);
    message.data[1] = HIBYTE(0);
    message.data[2] = LOBYTE(wMeasurementRowCount+pListFalutShow.length());
    message.data[3] = HIBYTE(wMeasurementRowCount+pListFalutShow.length());
    emit sendMeasurementMessage(message);

    bSendMeasurement=true;
    bSendAISource=false;

}

void  KeyviaMeasurement2Widget::getMeasurementPara()
{



    if(bGetAIPara)
        return;

    if((bSendAIPara))
        reTryGetAIparaTimes++;

    if(reTryGetAIparaTimes>1)
    {
        MeasurementTable->setHidden(false);
        bGetAIPara=true;
        return;
    }

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETAIPARA;

    message.data[0] = LOBYTE(0);
    message.data[1] = HIBYTE(0);
    message.data[2] = LOBYTE(wMeasurementRowCount);
    message.data[3] = HIBYTE(wMeasurementRowCount);
    emit sendMeasurementMessage(message);



    bSendAIPara=true;
}

/*********************************************************************************************
*函数名 : receiveMeasurementMessage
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
void  KeyviaMeasurement2Widget::receiveMeasurementMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

//    if(false == m_bStartFlush)
//        return;

//    if(pTimer->isActive())
//    {
//        pTimer->stop();
//    }

    if(message.id == ID_GETAIPARA)//获取测量参数，如果获取不到超过5次
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        //WORD wCount = MAKEWORD(data[15], data[16]);

        MeasurementTable->show();

        if ((wStart != 0)|| (0x20 == (data[10]&0x20)))
        {
            return;
        }

       // qDebug()<<message.data.toHex();


        int rawID=0;
        int rowShownCount=0;
        for(int i = 0; i < iShowCount; i++)
        {
            rawID=iShow[i];

            if(message.data.length()<(20+4*rawID))//防止溢出
                break;

            DWORD dwControl = MAKEDWORD(MAKEWORD(data[17+4*rawID],data[18+4*rawID]), MAKEWORD(data[19+4*rawID],data[20+4*rawID]));

            if (i < m_Model->rowCount())
            {

                if (0x1 != ((dwControl >>1)&0x1))//只需要关注控制字的第二位，1=显示 0=不显示
                {
                    MeasurementTable->hideRow(i);

                   // qDebug()<<"hide:"<<rawID<<QString::number(dwControl)<<m_Model->item(i,2)->text();

                }
                else
                {
                   m_Model->item(i,0)->setText(QString::number(++rowShownCount));//重新整理序号

                   // qDebug()<<"show:"<<rawID<<QString::number(dwControl)<<m_Model->item(i,2)->text();
                }

            }
            else
                qDebug()<<"above:"<<rawID<<QString::number(dwControl);
        }

        bGetAIPara=true;
    }
    if(message.id == ID_GETINCHNNELRANGE)
    {

//        QByteArray data = message.data;
//        WORD wStart = MAKEWORD(data[13], data[14]);
//        WORD wCount = MAKEWORD(data[15], data[16]);

//        if ((wStart != 0)|| (0x20 == (data[10]&0x20)))
//        {

//            return;
//        }

//        if(!bAnalysisDispFile)
//        {
//            NoteBox(tr("Warning"), tr("Disp File is Not ready"));
//            return;
//        }

//        WORD wControl;

//        for(int i = 0; i < wCount; i++)
//        {
//            if(message.data.length()<(20+6*i))
//                break;


//            wControl = MAKEWORD(data[19 + i*6], data[20 + i*6]);



//            if (i < moduleobject->m_T130_RelayDispTable.wInChannelCount)
//            {
//                if((i+wStart)>(m_Model_AISource->rowCount()-1))
//                    return;

//                if(wControl>strlist_Test_AISource_Unit.length())
//                    return;

//                m_Model_AISource->item(i+wStart,4)->setText(strlist_Test_AISource_Unit.at(wControl));

//            }
//        }

        if(currentUserType >= AdvancedUser)
        {
        }

    }
    else if(message.id == ID_GETAI)
    {

        if((!bSendAISource)&&(bSendMeasurement))
        {
            QByteArray data = message.data;
            WORD wStart = MAKEWORD(data[13], data[14]);
            WORD wCount = MAKEWORD(data[15], data[16]);

            if ((wStart != 0)|| (wCount != wMeasurementRowCount) || (0x20 == (data[10]&0x20)))
            {
                return;
            }



            long lRMValue;
            double dRMValue;
            QString strRMValue;
            WORD    wDec=0;
            QModelIndex s;
            int skiped=0;
            int n=0;
            bool bShowFault=false;
            int  iShowFaultCurrentRow=0;
            for(int i= 0; i < wCount; i++)
            {
                bShowFault=false;

                 for(int ii=0;ii<pListFalutShow.length();ii++)
                 {
                     if(i==pListFalutShow.at(ii))
                     {
                         wDec=pListFalutDec.at(ii);
                         iShowFaultCurrentRow=ii;
                         bShowFault=true;
                         break;
                     }
                 }
                 if(!bShowFault)
                 {
                     if(i==iSkipShow[skiped])
                     {
                         skiped++;
                         continue;
                     }

                     if(n<wMeasurementDecslist.length())
                        wDec = wMeasurementDecslist.at(n);
                 }

                memcpy(&lRMValue, data.data()+ 5 *i + 17, 4);
                dRMValue = (float)lRMValue;
                for (int j = 0; j < wDec; j++)
                {
                    dRMValue = dRMValue/10;
                }

                switch(wDec)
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

                if(!bShowFault)
                {
                    if(n>m_Model->rowCount())
                        return;

                    s = m_Model->index(n,3,QModelIndex());
                    m_Model->setData(s,strRMValue);
                    n++;
                }
                else
                {
                    if(m_Model_FaultLocation->rowCount()>iShowFaultCurrentRow)
                    {
                        s = m_Model_FaultLocation->index(iShowFaultCurrentRow,3,QModelIndex());
                        m_Model_FaultLocation->setData(s,strRMValue);
                    }
                }


            }

            timeOutChannelSource();

        }



        if((bSendAISource)&&(!bSendMeasurement))
        {



            QByteArray data = message.data;
            WORD wStart = MAKEWORD(data[13], data[14]);
            WORD wCount = MAKEWORD(data[15], data[16]);


            WORD Length=pListAISource.at(pListAISource.length()-1)-wAISourceStartId+1;



            if ((wStart != wAISourceStartId)|| (wCount != Length) || (0x20 == (data[10]&0x20)))
            {
                 return;
            }

            long lRMValue;
            double dRMValue;
            QString strRMValue;
            QModelIndex s;
            int n=0;

            for(int i= 0; i < wCount; i++)
            {
                memcpy(&lRMValue, data.data()+ 5 *i + 17, 4);

                bool bFind=false;

                for(int j=0;j<pListAISource.length();j++)
                {
                    if(pListAISource.at(j)==i+wAISourceStartId)
                    {
                        bFind=true;
                        break;
                    }
                }

                if(!bFind)
                    continue;


                dRMValue = (float)lRMValue;
                for (int j = 0; j < wAISourceDec[n]; j++)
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
                s = m_Model_AISource->index(n,3,QModelIndex());
                m_Model_AISource->setData(s,strRMValue);




                n++;
            }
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
    else if(message.id == ID_CLEANKEEPONTIME)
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

//    if(!pTimer->isActive())
//    {
//        pTimer->start(1000);
//    }
}
/*********************************************************************************************
*函数名 : cellMeasurementTableClicked
*函数功能描述 : 当点击到需要清零的行以后发送清零指令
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
void  KeyviaMeasurement2Widget::cellMeasurementTableClicked(QModelIndex item)
{
    QString strTemp = MeasurementTabWidget->tabText(MeasurementTabWidget->currentIndex());
    if(!strTemp.contains(tr("Measurement")) )
    {
        return;
    }

    int row = item.row();
    if(row < 0)
        return;
    if(row==CBkeepONTimerow)
    {

        cleanKeepOntimeSlot();

    }

}
/*********************************************************************************************
*函数名 : cellMeasurementcurrentChanged
*函数功能描述 : 点进入Measurement表格后，更新底部信息框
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
void  KeyviaMeasurement2Widget::cellMeasurementcurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int row = item.row();
    if(row < 0)
        return;
    info->setText(m_Model->item(row,1)->text());
    info->setHidden(false);
}
/*********************************************************************************************
*函数名 : startFlush
*函数功能描述 : 开始刷新数据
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
void  KeyviaMeasurement2Widget::startFlush()
{
//    m_bStartFlush = true;
//    if(!pTimer->isActive())
//    {
//         pTimer->start(1000);
//    }
}
/*********************************************************************************************
*函数名 : stopFlush
*函数功能描述 : 停止刷新数据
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
void  KeyviaMeasurement2Widget::stopFlush()
{
//    m_bStartFlush = false;
//    if(pTimer->isActive())
//    {
//         pTimer->stop();
//    }
}
/*********************************************************************************************
*函数名 : setupOtherEnergyWidget
*函数功能描述 : 创建Energy页面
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
void  KeyviaMeasurement2Widget::setupOtherEnergyWidget()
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
    pBtnEnergyRefresh->setText(tr("Stop"));

    pBtnEnergyRefresh->setFixedHeight(40);

    pBtnEnergyStop  = new QPushButton(this);
    pBtnEnergyStop->setText(tr("Stop"));

    pBtnEnergySave  = new QPushButton(this);
    pBtnEnergySave->setFixedHeight(40);
    pBtnEnergySave->setText(tr("Save"));

#ifdef Q_OS_LINUX
    pBtnEnergySave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnEnergyStop->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnEnergyRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnEnergySave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnEnergyStop->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnEnergyRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnEnergyRefresh);
    pPbtnHBox->addWidget(pBtnEnergyStop);
    pPbtnHBox->addWidget(pBtnEnergySave);
    pPbtnHBox->addStretch();
    EnergyVLayout->addLayout(pPbtnHBox);

    pBtnEnergyRefresh->setEnabled(true);
    pBtnEnergySave->setEnabled(false);
    pBtnEnergyStop->setDisabled(true);

    connect(pBtnEnergySave ,SIGNAL(clicked()),this,SLOT(on_pBtnEnergySave_clicked()));

    connect(pBtnEnergyRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnEnergyRefresh_clicked()));

    connect(EnergyTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));

    pBtnEnergyStop->setVisible(false);

    wEnergyRowCount = moduleobject->m_ParaConfigTable.wCICount;
    wEnergyColCount = 4;


    m_Model_Engergy->setColumnCount(wEnergyColCount);
    m_Model_Engergy->setRowCount(wEnergyRowCount);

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

    edit_text_Engergy_Value->setmax(99999.99);

    //设置列宽
    EnergyTable->setColumnWidth(0,35);
    EnergyTable->setColumnWidth(1,230);
    EnergyTable->setColumnWidth(2,100);
    EnergyTable->setColumnWidth(3,100);
    m_Model_Engergy->addAlignLeftColumn(1);

}
/*********************************************************************************************
*函数名 : setupOtherEnergyDataWidget
*函数功能描述 : 初始化Energy页面数据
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
void  KeyviaMeasurement2Widget::setupOtherEnergyDataWidget()
{
#if 1

        //初始化数据
        T130_CIPara ciPara;
        QList<T130_CIPara> *list = &(moduleobject->KF130_CIList);
        QListIterator<T130_CIPara> i(*list);

        int n = 0;
        QModelIndex s;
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


            str = QString("0~99999.99")+GetCorrectUnicode(QByteArray(ciPara.strUnit));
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
//    pBtnEnergyRefresh->setHidden(true);
    EnergyTable->installEventFilter(this);

#endif
}
/*********************************************************************************************
*函数名 : cellEngergywidgetClicked
*函数功能描述 : 当点击Engergy页面表格后更新底部信息条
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
void  KeyviaMeasurement2Widget::cellEngergywidgetClicked(QModelIndex item)
{
    int row = item.row();
    QString strTemp = MeasurementTabWidget->tabText(MeasurementTabWidget->currentIndex());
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
*函数名 : timeOutEnergy
*函数功能描述 : 定时更新Energy页面数据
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
void  KeyviaMeasurement2Widget::timeOutEnergy()
{
    if (wEnergyRowCount <= 0)
        return;

    if (!bRefreshEnergyTable)
        return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCI;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wEnergyRowCount);
    message.data[3] = HIBYTE(wEnergyRowCount);
    emit sendMeasurementMessage(message);
}
/*********************************************************************************************
*函数名 : cleanKeepOntimeSlot
*函数功能描述 : 发送清零CB Keep ON Time指令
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
void  KeyviaMeasurement2Widget::cleanKeepOntimeSlot()
{
    QString setStyleSheetstr;
#ifdef Q_OS_LINUX
    setStyleSheetstr="QMessageBox{color:white;border: 5px;}";
#else
    setStyleSheetstr="QMessageBox{color:white;border: 5px;}";
#endif

    QMessageBox messagebox(QMessageBox::NoIcon, "Warning", "     "+tr("Reset?"), QMessageBox::Yes | QMessageBox::No);

    ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&messagebox);

    messagebox.setStyleSheet(setStyleSheetstr);
    messagebox.setButtonText(QMessageBox::Yes,tr("Yes"));
    messagebox.setButtonText(QMessageBox::No,tr("No"));
    messagebox.buttons().at(0)->setFixedSize(80,35);
    messagebox.buttons().at(1)->setFixedSize(80,35);

    if(messagebox.exec() == QMessageBox::Yes)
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
        message.id = ID_CLEANKEEPONTIME;

        message.data[0] = 0;
        message.data[1] = 0;
        message.data[2] = 0;
        message.data[3] = 0;
        emit sendMeasurementMessage(message);
    }
}
/*********************************************************************************************
*函数名 : on_pBtnEnergySave_clicked
*函数功能描述 : 保存电度底数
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

void  KeyviaMeasurement2Widget::on_pBtnEnergyRefresh_clicked()
{
    if(pBtnEnergyRefresh->text()==tr("Refresh"))
    {
       bRefreshEnergyTable=true;
       pBtnEnergyRefresh->setText(tr("Stop"));
       pBtnEnergySave->setEnabled(false);
    }
    else if(pBtnEnergyRefresh->text()==tr("Stop"))
    {
       bRefreshEnergyTable=false;
       pBtnEnergyRefresh->setText(tr("Refresh"));
       pBtnEnergySave->setEnabled(true);
    }

}

void  KeyviaMeasurement2Widget::on_pBtnEnergySave_clicked()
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

    QByteArray log;

    for(int i = 0 ; i < wEnergyRowCount; i++)
    {
        BYTE bs = LOBYTE(i);
        message.data += bs;
        float value = m_Model_Engergy->item(i, 2)->text().toFloat();
        DWORD dwValue = (DWORD)(value *100);
        message.data += dwordToByte(dwValue);

        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETCI,i,0,QString::number(float(dwValue)/100,'f',2).toUtf8(),0));

    }
    emit sendMeasurementMessage(message);


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+87,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


#endif
}

/*********************************************************************************************
*函数名 : TabChanged
*函数功能描述 : tab改变时，重置底部信息条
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
void  KeyviaMeasurement2Widget::TabChanged()
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;
    info->setText("");
}
/*********************************************************************************************
*函数名 : on_EnterKeyPressed
*函数功能描述 : 处理回车按键，当在Energy表内时，编辑对应的数字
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
void  KeyviaMeasurement2Widget::on_EnterKeyPressed()
{
    if(EnergyTable->hasFocus())
    {
        emit EnergyTable->edit(EnergyTable->selectionModel()->currentIndex());
    }
}
/*********************************************************************************************
*函数名 : eventFilter
*函数功能描述 : 1、处理tab焦点位置，防止一直在表内打转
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
bool KeyviaMeasurement2Widget::eventFilter(QObject *obj, QEvent *event)
{

    if(
            obj == MeasurementTable
            ||obj == AISourceTable
            ||obj == EnergyTable
            )
    {

        if(event->type() == QEvent::FocusIn)
        {
            bFocusInTable=true;
        }



        if(event->type() == QEvent::KeyRelease)
        {
            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);
            bool di_foucs = MeasurementTable->hasFocus();
            bool rc_foucs = AISourceTable->hasFocus();
            bool renergy_foucs = EnergyTable->hasFocus();

            if(key_event->key() == Qt::Key_Return)
            {
                if(di_foucs)
                {
                    if(CBkeepONTimerow==MeasurementTable->currentIndex().row())
                    {
                        MeasurementTable->clearFocus();
                        MeasurementTable->clearSelection();

                        cleanKeepOntimeSlot();
                        return QWidget::eventFilter(obj,event);
                    }
                }
            }


            if(key_event->key() == Qt::Key_Tab)
            {

                if(di_foucs)
                {

                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_Model->index(0,1,QModelIndex());
                        MeasurementTable->setCurrentIndex(s);
                        MeasurementTable->selectRow(MeasurementTable->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInTable=false;
                        MeasurementTable->clearSelection();
                        MeasurementTabWidget->setFocus();
                        return true;
                    }
                }
                else if(rc_foucs)
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_Model_AISource->index(0,1,QModelIndex());
                        AISourceTable->setCurrentIndex(s);
                        AISourceTable->selectRow(AISourceTable->currentIndex().row());
                        return true;
                    }else
                    {
                        bFocusInTable=false;
                        AISourceTable->clearSelection();
                        MeasurementTabWidget->setFocus();
                        return true;
                    }

                    return true;
                }

                else if(renergy_foucs)
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_Model_Engergy->index(0,1,QModelIndex());
                        EnergyTable->setCurrentIndex(s);
                        EnergyTable->selectRow(EnergyTable->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInTable=false;
                        EnergyTable->clearSelection();
                        pBtnEnergySave->setFocus();
                        return true;
                    }
                    return true;
                }
            }
        }

    }

        return QWidget::eventFilter(obj,event);

}
