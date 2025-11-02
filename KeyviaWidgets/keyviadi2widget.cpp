
/*************************************************************************
*
*   KeyviaDI2Widget
*
*
*   软件模块：DI&DO页面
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
#include "keyviadi2widget.h"
Index_Line::Index_Line(QObject *parent)
    :QItemDelegate(parent)
{

}


ModelCenter::ModelCenter(QObject *parent)
    :QStandardItemModel(parent)
{

}
ModelCenter::ModelCenter(int row ,int column,QObject *parent)
    :QStandardItemModel(parent)
{
    (void)row;
    (void)column;
}

QVariant ModelCenter::data(const QModelIndex &index,int role ) const
{
    if(Qt::TextAlignmentRole == role)
        return Qt::AlignCenter;
    return QStandardItemModel::data(index,role);
}

KeyviaDI2Widget::KeyviaDI2Widget(QWidget *parent) : QWidget(parent)
{

}
/*********************************************************************************************
*函数名 : setupWidget
*函数功能描述 : 创建DI&DO页面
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
void  KeyviaDI2Widget::setupWidget()
{
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);
    setContentsMargins(0,0,0,0);
    mainLayout->setContentsMargins(0,0,0,0);

    QTabWidget *DIDOTabWidget=new QTabWidget(this);
    mainLayout->addWidget(DIDOTabWidget);

#ifdef Q_OS_LINUX
    DIDOTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                    QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                    QTabBar::tab{height:45}\
                                    QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                    QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                    QTabBar::tab{width:90}");
#else
    DIDOTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                    QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                    QTabBar::tab{height:45}\
                                    QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                    QTabBar QToolButton:focus{background-color:rgb(288,170,85)}\
                                    QTabBar::tab{width:90}");
#endif


    DIWidget = new QWidget(this);
    DIDOTabWidget->addTab(DIWidget,tr("DI"));
    DPIWidget = new QWidget(this);
    DIDOTabWidget->addTab(DPIWidget,tr("DPI"));
    DOWidget = new QWidget(this);
    DIDOTabWidget->addTab(DOWidget,tr("DO"));

    connect(DIDOTabWidget,SIGNAL(currentChanged(int)),this,SLOT(currentTabChanger(int)));




    info = new QLabel(this);
    info->setText("");

    QHBoxLayout *pInfoHBox  = new QHBoxLayout();

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
    info->setPalette(paWhite);

    pInfoHBox->addWidget(info);
    pInfoHBox->addStretch();
    info->setAlignment(Qt::AlignLeft);
    mainLayout->addLayout(pInfoHBox);
    info->setHidden(true);
    setupDIWidget();
    setupDOWidget();
    setupDPIWidget();

    pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeDone()));
    pTimer->stop();

    pDOTimer = new QTimer(this);
    connect(pDOTimer, SIGNAL(timeout()), this, SLOT(getDO()));
    pDOTimer->start(1000);

    pDPITimer = new QTimer(this);
    connect(pDPITimer, SIGNAL(timeout()), this, SLOT(getDPI()));
    pDPITimer->start(1000);
}
void  KeyviaDI2Widget::currentTabChanger(int tab)
{
    (void)tab;

    if(((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
    {
        info->setText("");
        info->setHidden(true);
    }
}
/*********************************************************************************************
*函数名 : setupDataWidget
*函数功能描述 : 初始化DI&DO页面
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
void  KeyviaDI2Widget::setupDataWidget()
{
    setupDIDataWidget();
    setupDODataWidget();
    setupDPIDataWidget();
    startFlush();

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
}
/*********************************************************************************************
*函数名 : setupDIWidget
*函数功能描述 : 构建DI页面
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
void  KeyviaDI2Widget::setupDIWidget()
{
    QVBoxLayout *DI1VLayout = new QVBoxLayout();
    DI1VLayout->setContentsMargins(0,0,0,0);
    DIWidget->setLayout(DI1VLayout);
    DITable =  new QTableView(this);
#if defined(Q_OS_WIN)
    DITable->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif

    m_Model = new KeyviaCenterModel(this);
    DITable->setModel(m_Model);

    DI1VLayout->addWidget(DITable);

    QStringList headers;
    headers<<tr("No.") << tr("Status")<< tr("Name");

    wDIRowCount = moduleobject->KF130_BIList.length();
    wDIColCount = 3;
    Index_Line *index = new Index_Line;
    m_Model->setColumnCount(wDIColCount);
    m_Model->setRowCount(wDIRowCount);

    DITable->verticalHeader()->setHidden(true);

    m_Model->setHorizontalHeaderLabels(headers);

    DITable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    DITable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    DITable->setEditTriggers(QAbstractItemView::NoEditTriggers);


    DITable->horizontalHeader()->setStretchLastSection(true);
    DITable->verticalScrollBar()->setStyleSheet(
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

    DITable->setItemDelegateForColumn(0,index);
    DITable->setItemDelegateForColumn(1,index);
    DITable->setItemDelegateForColumn(2,index);
#ifdef Q_OS_LINUX
    QString background_color_sheet = "background-color:rgb(40,143,218);";
#else
    QString background_color_sheet = "background-color:rgb(218,143,40);";
#endif

    QString fontsize_sheet = QString("font-size:16px;"); //设置字号
    QString font_sheet = QString("font: SimSun;");//宋体
    QString stylesheet = QString("QHeaderView::section{") + background_color_sheet/* + font_sheet*/
            + fontsize_sheet + "}" ;
    DITable->horizontalHeader()->setStyleSheet(stylesheet);
    DITable->verticalHeader()->setStyleSheet(stylesheet);

    DITable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    DITable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    //设置列宽

    DITable->setColumnWidth(0,50);
    DITable->setColumnWidth(1,60);
    DITable->setColumnWidth(2,320);

    m_Model->addAlignLeftColumn(2);


}
/*********************************************************************************************
*函数名 : setupDOWidget
*函数功能描述 : 构建DO页面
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
void  KeyviaDI2Widget::setupDOWidget()
{
    QVBoxLayout *DO1VLayout = new QVBoxLayout();
    DO1VLayout->setContentsMargins(0,0,0,0);
    DOWidget->setLayout(DO1VLayout);
    DOTable =  new QTableView(this);
#if defined(Q_OS_WIN)
    DOTable->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif

    m_DO_Model = new KeyviaCenterModel(this);
    DOTable->setModel(m_DO_Model);

    DO1VLayout->addWidget(DOTable);

    QStringList headers;
    headers<<tr("No.") << tr("Status")<< tr("Name");



    if(moduleobject->m_TNameConfTable.wDOGOCount==0)
        wDORowCount = MAXBO;
    else
        wDORowCount = moduleobject->m_TNameConfTable.wDOGOCount;

    wDOColCount = 3;

    Index_Line *index = new Index_Line;

    m_DO_Model->setColumnCount(wDOColCount);
    m_DO_Model->setRowCount(wDORowCount);

    DOTable->verticalHeader()->setHidden(true);

    m_DO_Model->setHorizontalHeaderLabels(headers);

    DOTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    DOTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    DOTable->setEditTriggers(QAbstractItemView::NoEditTriggers);


    DOTable->horizontalHeader()->setStretchLastSection(true);
    DOTable->verticalScrollBar()->setStyleSheet(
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

    DOTable->setItemDelegateForColumn(0,index);
    DOTable->setItemDelegateForColumn(1,index);
    DOTable->setItemDelegateForColumn(2,index);
#ifdef Q_OS_LINUX
    QString background_color_sheet = "background-color:rgb(40,143,218);";
#else
    QString background_color_sheet = "background-color:rgb(218,143,40);";
#endif

    QString fontsize_sheet = QString("font-size:16px;"); //设置字号
    QString font_sheet = QString("font: SimSun;");//宋体
    QString stylesheet = QString("QHeaderView::section{") + background_color_sheet/* + font_sheet*/
            + fontsize_sheet + "}" ;
    DOTable->horizontalHeader()->setStyleSheet(stylesheet);
    DOTable->verticalHeader()->setStyleSheet(stylesheet);

    DOTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    DOTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    //设置列宽

    DOTable->setColumnWidth(0,50);
    DOTable->setColumnWidth(1,60);
    DOTable->setColumnWidth(2,320);

    m_DO_Model->addAlignLeftColumn(2);
}
/*********************************************************************************************
*函数名 : setupDPIWidget
*函数功能描述 : 构建DPI页面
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
void  KeyviaDI2Widget::setupDPIWidget()
{
    QVBoxLayout *DPIVLayout = new QVBoxLayout();
    DPIVLayout->setContentsMargins(0,0,0,0);
    DPIWidget->setLayout(DPIVLayout);
    DPITable =  new QTableView(this);
#if defined(Q_OS_WIN)
    DPITable->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif

    m_DPI_Model = new KeyviaCenterModel(this);
    DPITable->setModel(m_DPI_Model);

    DPIVLayout->addWidget(DPITable);

    QStringList headers;
    headers<<tr("No.") << tr("Status")<< tr("Name");

    wDPIRowCount = moduleobject->KF130_DBIList.length();
    wDPIColCount = 3;
    Index_Line *index = new Index_Line;
    m_DPI_Model->setColumnCount(wDPIColCount);
    m_DPI_Model->setRowCount(wDPIRowCount);

    DPITable->verticalHeader()->setHidden(true);

    m_DPI_Model->setHorizontalHeaderLabels(headers);

    DPITable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    DPITable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    DPITable->setEditTriggers(QAbstractItemView::NoEditTriggers);


    DPITable->horizontalHeader()->setStretchLastSection(true);
    DPITable->verticalScrollBar()->setStyleSheet(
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

    DPITable->setItemDelegateForColumn(0,index);
    DPITable->setItemDelegateForColumn(1,index);
    DPITable->setItemDelegateForColumn(2,index);
#ifdef Q_OS_LINUX
    QString background_color_sheet = "background-color:rgb(40,143,218);";
#else
    QString background_color_sheet = "background-color:rgb(218,143,40);";
#endif

    QString fontsize_sheet = QString("font-size:16px;"); //设置字号
    QString font_sheet = QString("font: SimSun;");//宋体
    QString stylesheet = QString("QHeaderView::section{") + background_color_sheet/* + font_sheet*/
            + fontsize_sheet + "}" ;
    DPITable->horizontalHeader()->setStyleSheet(stylesheet);
    DPITable->verticalHeader()->setStyleSheet(stylesheet);

    DPITable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    DPITable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    //设置列宽

    DPITable->setColumnWidth(0,50);
    DPITable->setColumnWidth(1,60);
    DPITable->setColumnWidth(2,320);

    m_DPI_Model->addAlignLeftColumn(2);
}
/*********************************************************************************************
*函数名 : setupDIDataWidget
*函数功能描述 : 初始化DI页面数据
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
void  KeyviaDI2Widget::setupDIDataWidget()
{

    //初始化数据
    T130_BIPara tcDisp;
    QList<T130_BIPara> *list = &(moduleobject->KF130_BIList);
    QListIterator<T130_BIPara> i(*list);

    int n = 0;
    QModelIndex s;
    while(i.hasNext())
    {
        tcDisp = i.next();

        QString str;
        str = QString::number(n+1);
        s = m_Model->index(n,0,QModelIndex());
        m_Model->setData(s,n+1);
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


        s = m_Model->index(n,2,QModelIndex());
        m_Model->setData(s,str);
        s = m_Model->index(n,1,QModelIndex());
        m_Model->setData(s,"");
        DITable->setRowHeight(n,40);
        n++;
    }
    connect(this,SIGNAL(sendDIMessage(TRXMessage)),
            ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_BIMessage(TRXMessage)),
            this,SLOT(receiveDIMessage(TRXMessage)));
    connect(DITable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellDITableCurrentChanged(QModelIndex,QModelIndex)));
}
/*********************************************************************************************
*函数名 : setupDPIDataWidget
*函数功能描述 : 初始化DPI页面数据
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
void  KeyviaDI2Widget::setupDPIDataWidget()
{

    //初始化数据
    T130_BIPara tcDisp;
    QList<T130_BIPara> *list = &(moduleobject->KF130_BIList);
    QListIterator<T130_BIPara> i(*list);

    int n = 0;
    QModelIndex s;
    while(i.hasNext())
    {
        tcDisp = i.next();

        QString str;
        str = QString::number(n+1);
        s = m_DPI_Model->index(n,0,QModelIndex());
        m_DPI_Model->setData(s,n+1);
        if(moduleobject->m_TNameConfTable.wBICount!=0)
        {
            bool ok = true;
            str = moduleobject->GetDBIName(n,&ok);
            if(ok == false)
            {
                str = "DPI "+QString::number(n+1);
            }
        }

        s = m_DPI_Model->index(n,2,QModelIndex());
        m_DPI_Model->setData(s,str);
        s = m_DPI_Model->index(n,1,QModelIndex());
        m_DPI_Model->setData(s,"");
        DPITable->setRowHeight(n,40);
        n++;
    }
    connect(this,SIGNAL(sendDPIMessage(TRXMessage)),
            ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_DPIMessage(TRXMessage)),
            this,SLOT(receiveDPIMessage(TRXMessage)));
    connect(DPITable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellDPITableCurrentChanged(QModelIndex,QModelIndex)));
}
/*********************************************************************************************
*函数名 : setupDODataWidget
*函数功能描述 : 初始化DO页面数据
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
void  KeyviaDI2Widget::setupDODataWidget()
{

     int n = 0;
     QModelIndex s;
     for(int i=0;i<m_DO_Model->rowCount();i++)
     {
         QString str;
         str = QString::number(n+1);
         s = m_DO_Model->index(n,0,QModelIndex());
         m_DO_Model->setData(s,n+1);

         bool ok=false;
         str=moduleobject->GetDOGOName(i,&ok);
         if(!ok)
         {
             if(i<MAXBO)
             str =tr("DO ")+ QString::number(n+1);
             else
              str =tr("GO ")+ QString::number(n+1);

         }

         s = m_DO_Model->index(n,2,QModelIndex());
         m_DO_Model->setData(s,str);


         s = m_DO_Model->index(n,1,QModelIndex());
         m_DO_Model->setData(s,"");

         DOTable->setRowHeight(n,40);
         n++;
     }

     connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_BOStatusMessage(TRXMessage)),this,SLOT(receiveDOMessage(TRXMessage)));
     connect(DOTable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellDOTableCurrentChanged(QModelIndex,QModelIndex)));
    return;
    //初始化数据
    T130_BOPara tcDisp;
    QList<T130_BOPara> *list = &(moduleobject->KF130_BOList);
    QListIterator<T130_BOPara> i(*list);



    while(i.hasNext())
    {
        tcDisp = i.next();

        QString str;
        str = QString::number(n+1);
        s = m_DO_Model->index(n,0,QModelIndex());
        m_DO_Model->setData(s,n+1);
        if(moduleobject->m_TNameConfTable.wBOCount!=0)
        {
            bool ok = true;
            str = moduleobject->GetBOName(n,&ok);

            if(ok == false)
            {
                QByteArray arry;
                arry.append(moduleobject->KF130_BOList.at(n).strCHName,MAX_NAME_LEN);
                str = GetCorrectUnicode(QByteArray(arry));
            }
        }
        else if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str = QString::fromUtf8(g_dbTranslator.GetBOTr(n));
        }
        else {

            QByteArray arry;
            arry.append(moduleobject->KF130_BOList.at(n).strCHName,MAX_NAME_LEN);
            str = GetCorrectUnicode(QByteArray(arry));
        }


        s = m_DO_Model->index(n,2,QModelIndex());
        m_DO_Model->setData(s,str);
        s = m_DO_Model->index(n,1,QModelIndex());
        m_DO_Model->setData(s,"");

        DOTable->setRowHeight(n,40);
        n++;
    }
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_BOStatusMessage(TRXMessage)),this,SLOT(receiveDOMessage(TRXMessage)));
    connect(DOTable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellDOTableCurrentChanged(QModelIndex,QModelIndex)));
}

/*********************************************************************************************
*函数名 : getDI
*函数功能描述 : 获取DI数据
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
void  KeyviaDI2Widget::getDI()
{
    if(!isConnectToMpu)
       return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETBI;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wDIRowCount);
    message.data[3] = HIBYTE(wDIRowCount);
    emit sendDIMessage(message);
}
/*********************************************************************************************
*函数名 : getDO
*函数功能描述 : 获取DO数据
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
void  KeyviaDI2Widget::getDO()
{
    if(!isConnectToMpu)
       return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETBOSTATUS;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wDORowCount);
    message.data[3] = HIBYTE(wDORowCount);
    emit sendDIMessage(message);
}

void  KeyviaDI2Widget::getDPI()
{
    if(!isConnectToMpu)
       return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETDPI;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wDPIRowCount);
    message.data[3] = HIBYTE(wDPIRowCount);
    emit sendDPIMessage(message);
}
/*********************************************************************************************
*函数名 : timeDone
*函数功能描述 : 定时刷新DI数据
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
void  KeyviaDI2Widget::timeDone()
{
    getDI();
}
/*********************************************************************************************
*函数名 : receiveDOMessage
*函数功能描述 : DO页面帧处理函数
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
void  KeyviaDI2Widget::receiveDOMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(pDOTimer->isActive())
    {
        pDOTimer->stop();
    }

    if(message.id == ID_GETBOSTATUS)
    {

        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount > wDORowCount) || (0x20 == (data[10]&0x20)))
        {
            return;
        }

        BYTE  bValue;
        QModelIndex s;
        for(int i= 0; i < wCount; i++)
        {
            bValue = data[i+17];

            //状态
            if(0x00 == bValue)
            {
                s = m_DO_Model->index(i,1,QModelIndex());
                m_DO_Model->setData(s,QString("□"));
            }
            else
            {
                s = m_DO_Model->index(i,1,QModelIndex());
                m_DO_Model->setData(s,QString("√"));

            }
        }
    }

    if(!pDOTimer->isActive())
    {
        pDOTimer->start(1000);
    }

}
/*********************************************************************************************
*函数名 : receiveDIMessage
*函数功能描述 : DI页面帧处理函数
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
void  KeyviaDI2Widget::receiveDIMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(false == m_bStartFlush)
        return;
    if(pTimer->isActive())
    {
        pTimer->stop();
    }
    if(message.id == ID_GETBI)
    {

        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wDIRowCount) || (0x20 == (data[10]&0x20)))
        {
            return;
        }

        BYTE  bValue;
        QModelIndex s;
        for(int i= 0; i < wCount; i++)
        {
            bValue = data[i+17];

            //状态
            if(0x01 == ((bValue>>7)&0x01))
            {

                s = m_Model->index(i,1,QModelIndex());
                m_Model->setData(s,QString("√"));
            }
            else
            {
                s = m_Model->index(i,1,QModelIndex());
                m_Model->setData(s,QString("□"));

            }
        }
    }

    if(!pTimer->isActive())
    {
        pTimer->start(1000);
    }

}

void  KeyviaDI2Widget::receiveDPIMessage(TRXMessage message)
{

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(message.id == ID_GETDPI)
    {

        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wDPIRowCount) || (0x20 == (data[10]&0x20)))
        {
            return;
        }

        BYTE  bValue;
        QModelIndex s;
        for(int i= 0; i < wCount; i++)
        {
            bValue = data[i+17];

            //状态
            if(0x00 == bValue>>6)
            {
                s = m_DPI_Model->index(i,1,QModelIndex());
                m_DPI_Model->setData(s,QString("00"));
            }
            else if(0x01 == bValue>>6)
            {
                s = m_DPI_Model->index(i,1,QModelIndex());
                m_DPI_Model->setData(s,QString("01"));
            }
            else if(0x02 == bValue>>6)
            {
                s = m_DPI_Model->index(i,1,QModelIndex());
                m_DPI_Model->setData(s,QString("10"));
            }
            else if(0x03 == bValue>>6)
            {
                s = m_DPI_Model->index(i,1,QModelIndex());
                m_DPI_Model->setData(s,QString("11"));
            }

        }
    }


}
/*********************************************************************************************
*函数名 : cellDITableClicked
*函数功能描述 : DI页面点击表格后底部显示信息条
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
void  KeyviaDI2Widget::cellDITableClicked(QModelIndex item)
{
    int row = item.row();
    if(row < 0)
        return;
    info->setText(m_Model->item(row,2)->text());
    info->setHidden(false);
}
/*********************************************************************************************
*函数名 : cellDITableCurrentChanged
*函数功能描述 : DI页面点击表格后底部显示信息条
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
void  KeyviaDI2Widget::cellDITableCurrentChanged(QModelIndex current,QModelIndex previous)
{

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int row = item.row();
    if(row < 0)
        return;
    info->setText(m_Model->item(row,2)->text());
    info->setHidden(false);
}
void  KeyviaDI2Widget::cellDPITableCurrentChanged(QModelIndex current,QModelIndex previous)
{

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int row = item.row();
    if(row < 0)
        return;
    info->setText(m_DPI_Model->item(row,2)->text());
    info->setHidden(false);
}
/*********************************************************************************************
*函数名 : cellDOTableCurrentChanged
*函数功能描述 : DO页面点击表格后底部显示信息条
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
void  KeyviaDI2Widget::cellDOTableCurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int row = item.row();
    if(row < 0)
        return;
    info->setText(m_DO_Model->item(row,2)->text());
    info->setHidden(false);
}
/*********************************************************************************************
*函数名 : startFlush
*函数功能描述 : 定时刷新DI数据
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
void  KeyviaDI2Widget::startFlush()
{
    m_bStartFlush = true;
    if(!pTimer->isActive())
    {
        pTimer->start(1000);
    }
}
/*********************************************************************************************
*函数名 : stopFlush
*函数功能描述 : 停止刷新DI数据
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
void  KeyviaDI2Widget::stopFlush()
{
    m_bStartFlush = false;
    if(pTimer->isActive())
    {
        pTimer->stop();
    }
}
/*********************************************************************************************
*函数名 : startDOFlush
*函数功能描述 : 定时刷新DO数据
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
void  KeyviaDI2Widget::startDOFlush()
{
    m_bDOStartFlush = true;
    if(!pDOTimer->isActive())
    {
        pDOTimer->start(1000);
    }
}
/*********************************************************************************************
*函数名 : stopDOFlush
*函数功能描述 : 停止刷新DO数据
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
void  KeyviaDI2Widget::stopDOFlush()
{
    m_bDOStartFlush = false;
    if(pDOTimer->isActive())
    {
        pDOTimer->stop();
    }
}
