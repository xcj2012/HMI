#include "keyviasettings2widget.h"
#include "keyviatablewidget.h"

#include "QtWidgets"


MyTabItem2Widget::MyTabItem2Widget(QWidget *basicparent ,QWidget *parent)
{
    mybasicparent = basicparent;
    wFunctionNumber = -1;
    wCustomizeNumber = 14;

    pSETDatas = NULL;
    setContentsMargins(0,0,0,0);
    QVBoxLayout *protectionVLayout = new QVBoxLayout();
    protectionVLayout->setContentsMargins(1,1,1,1);
    setLayout(protectionVLayout);

    protectionGroupBox = new QGroupBox(this);
    protectionGroupBox->setContentsMargins(0,0,0,0);
    protectionVLayout->addWidget(protectionGroupBox);
    protectionGroupBox->setTitle(tr("Function"));


    protectionGroupTableWidget = new QTableView(this);
    m_ModelprotectionGroup = new KeyviaCenterModel(this);
    protectionGroupTableWidget->setModel(m_ModelprotectionGroup);
    QVBoxLayout *protectionGroupTableVBox = new QVBoxLayout(this);
    protectionGroupTableVBox->setContentsMargins(1,0,1,0);
    protectionGroupBox->setLayout(protectionGroupTableVBox);
    protectionGroupTableVBox->addWidget(protectionGroupTableWidget);
    status_combobox = new KeyviaItemComboboxOFF_ON(mybasicparent);

    //表基本属性
    protectionGroupTableWidget->setEditTriggers(QAbstractItemView::AllEditTriggers);
    //protectionGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    protectionGroupTableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    protectionGroupTableWidget->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
    protectionGroupTableWidget->verticalHeader()->setHidden(true);
    protectionGroupTableWidget->horizontalHeader()->setStretchLastSection(true);
    protectionGroupTableWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    protectionGroupTableWidget->verticalScrollBar()->setStyleSheet(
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

    //protectionGroupTableWidget->setColumnCount(3);
    //protectionGroupTableWidget->setRowCount(2);

    wConfigWordCount = moduleobject->m_T130_RelayDispTable.wConfigWordCount;
    //zjm 去掉commonset项 18.4.3
    //2018.4.3 zjm 显示commonset
    wGroupRowCount = wConfigWordCount+1;
    //wGroupRowCount = wConfigWordCount/*+1*/;
    WORD wGroupColCount = 3;

    //设置table的大小
    m_ModelprotectionGroup->setRowCount(wGroupRowCount);
    m_ModelprotectionGroup->setColumnCount(wGroupColCount);
    //设置表头
    QStringList headers;
    headers<<tr("No.") << tr("Function")<<tr("Status");
    m_ModelprotectionGroup->setHorizontalHeaderLabels(headers);

    protectionGroupTableWidget->setColumnWidth(0,50);
    protectionGroupTableWidget->setColumnWidth(1,290);
    protectionGroupTableWidget->setColumnWidth(2,50);
    protectionGroupTableWidget->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    protectionGroupTableWidget->setItemDelegateForColumn(2,status_combobox);

    protectionAttributeGroupBox = new QGroupBox(this);
    protectionVLayout->addWidget(protectionAttributeGroupBox);
    protectionAttributeGroupBox->setContentsMargins(0,1,0,1);
    protectionAttributeGroupBox->setTitle(tr(""));
    protectionAttributeGroupBox->setVisible(false);
    //protectionAttributeGroupBox->setMaximumHeight(150);

//

    protectionAttributeTableWidget = new QTableView(this);
    m_ModelAttributeT = new KeyviaCenterModel(this);
    protectionAttributeTableWidget->setModel(m_ModelAttributeT);

    protectionAttributeTable2FixedWidget =  new QTableView(this);
    m_ModelAttributeT2Fixed = new KeyviaCenterModel(this);
    protectionAttributeTable2FixedWidget->setModel(m_ModelAttributeT2Fixed);


    QVBoxLayout *protectionAttributeTableVBox = new QVBoxLayout(this);
    protectionAttributeTableVBox->setContentsMargins(0,0,0,0);
    protectionAttributeGroupBox->setLayout(protectionAttributeTableVBox);

    QHBoxLayout *protectionAttributeCustomizedHBox = new QHBoxLayout(this);
    pbtnProAttrCustomizedNumber = new QPushButton(this);
    pCheckBoxAttrCustomizeEnable = new QCheckBox(this);
    QString checked = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/QtFrame/clickBox_checked.png");
    QString unchecked = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/QtFrame/clickBox_unchecked.png");
    QString clickStyle = QString("QCheckBox::indicator {width: 20px; height: 20px; }")
            + "QCheckBox::indicator:checked{border-image:url("+checked+")}"
            + "QCheckBox::indicator:unchecked{border-image:url("+unchecked+")}";
    pCheckBoxAttrCustomizeEnable->setStyleSheet(clickStyle);
    pLabelAttrCustomizeNumber = new QLabel(this);
    pLineEditAttrCustomizeNumer = new KeyviaLineEdit(this);
    pLineEditAttrCustomizeNumer->installEventFilter(mybasicparent->parentWidget()->parentWidget()
                                                    );
    pLineEditAttrCustomizeNumer->setFixedWidth(40);

    pbtnProAttrCustomizedNumber->setText(tr("Enable"));

    pLabelAttrCustomizeNumber->setText(tr("Zone Count"));
    //pLabelAttrCustomizeNumber->setFixedWidth(60);
    pCheckBoxAttrCustomizeEnable->setText(tr("Customized"));
    //pCheckBoxAttrCustomizeEnable->setFixedWidth(60);
    //pbtnProAttrCustomizedNumber->setFixedWidth(50);

    protectionAttributeCustomizedHBox->addWidget(pCheckBoxAttrCustomizeEnable);
    protectionAttributeCustomizedHBox->addStretch();
    protectionAttributeCustomizedHBox->addWidget(pLabelAttrCustomizeNumber);
    protectionAttributeCustomizedHBox->addWidget(pLineEditAttrCustomizeNumer);
    protectionAttributeCustomizedHBox->addWidget(pbtnProAttrCustomizedNumber);
    protectionAttributeCustomizedHBox->addStretch();
    protectionAttributeTableVBox->addLayout(protectionAttributeCustomizedHBox);

    protectionAttributeTableVBox->addWidget(protectionAttributeTableWidget);
    protectionAttributeTableVBox->addWidget(protectionAttributeTable2FixedWidget);

    QHBoxLayout *protectionAttributeBtnHBox = new QHBoxLayout(this);
    QPushButton     *pbtnProAttrReturn = new QPushButton(this);
    pbtnProAttrReturn->setText(tr("OK"));
    pbtnProAttrReturn->setFixedWidth(70);
    protectionAttributeBtnHBox->addStretch();
    protectionAttributeBtnHBox->addWidget(pbtnProAttrReturn);
    protectionAttributeBtnHBox->addStretch();
    protectionAttributeTableVBox->addLayout(protectionAttributeBtnHBox);



    protectionAttributeTableWidget->setEditTriggers(QAbstractItemView::EditKeyPressed);
    //table->setEditTriggers(QAbstractItemView::AnyKeyPressed);
    protectionAttributeTableWidget->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    protectionAttributeTableWidget->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    protectionAttributeTableWidget->horizontalHeader()->setStretchLastSection(true);
    protectionAttributeTableWidget->verticalHeader()->setHidden(true);
    protectionAttributeTableWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    protectionAttributeTableWidget->verticalScrollBar()->setStyleSheet(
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
    m_ModelAttributeT->setColumnCount(3);
    m_ModelAttributeT->setRowCount(0);

    QStringList headers2;
    headers2<<tr("Settings")<<tr("Value")<<tr("Limits");
    m_ModelAttributeT->setHorizontalHeaderLabels(headers2);
    protectionAttributeTableWidget->setColumnWidth(0,200);
    protectionAttributeTableWidget->setColumnWidth(1,100);
    protectionAttributeTableWidget->setColumnWidth(2,100);






    protectionAttributeTable2FixedWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    //table->setEditTriggers(QAbstractItemView::AnyKeyPressed);
    protectionAttributeTable2FixedWidget->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    protectionAttributeTable2FixedWidget->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    protectionAttributeTable2FixedWidget->horizontalHeader()->setStretchLastSection(true);
    protectionAttributeTable2FixedWidget->verticalHeader()->setHidden(true);
    protectionAttributeTable2FixedWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    protectionAttributeTable2FixedWidget->verticalScrollBar()->setStyleSheet(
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
    m_ModelAttributeT2Fixed->setColumnCount(3);
    m_ModelAttributeT2Fixed->setRowCount(14);

    QStringList headers4;
    headers4<<tr("Settings")<<tr("Value")<<tr("Limits");
    m_ModelAttributeT2Fixed->setHorizontalHeaderLabels(headers4);
    protectionAttributeTable2FixedWidget->setColumnWidth(0,200);
    protectionAttributeTable2FixedWidget->setColumnWidth(1,100);
    protectionAttributeTable2FixedWidget->setColumnWidth(2,100);

    //connect(protectionGroupTableWidget,SIGNAL(cellClicked(int,int)),this,SLOT(showAttributeTableWidgetData()));
    //connect(protectionGroupTableWidget,SIGNAL(cellDoubleClicked(int,int)),this,SLOT(showAttributeTableFixedWidgetData()));

    connect(pCheckBoxAttrCustomizeEnable,SIGNAL(stateChanged(int)),this,SLOT(CheckBoxAttrCustomizeChanged()));
    connect(pbtnProAttrCustomizedNumber,SIGNAL(clicked()),this,SLOT(customizeChange()));
    connect(pbtnProAttrReturn,SIGNAL(clicked()),this,SLOT(return2ProtectGroup()));
    //pCheckBoxAttrCustomizeEnable->setChecked(true);
    //pCheckBoxAttrCustomizeEnable->setChecked(false);

    pLabelAttrCustomizeNumber->setVisible(false);
    pLineEditAttrCustomizeNumer->setVisible(false);
    pbtnProAttrCustomizedNumber->setVisible(false);
    protectionAttributeTableWidget->setVisible(true);

    protectionAttributeTable2FixedWidget->setVisible(false);



}
//根据收到的cfgword设置投退
void MyTabItem2Widget::loadCfg(BYTE *data, int count)
{
    //拷贝数据
    memcpy(cfgData, data, 4*count);
    wCfgCount = count;
    //从数据中导出到界面
    for(int i = 0 ; i < wConfigWordCount ; i++)
    {
        //zjm 去掉commonset项 18.4.3
        //2018.4.3 zjm 显示commonset
//        QComboBox *comBox = (QComboBox *)protectionGroupTableWidget->cellWidget(i+1,2);
//        //QComboBox *comBox = (QComboBox *)protectionGroupTableWidget->cellWidget(i,2);

//        comBox->setCurrentIndex(((cfgData[i/8])>>(i%8)) &0x01);
        //m_ModelprotectionGroup->item(i+1,2)->setText(QString::number(((cfgData[i/8])>>(i%8)) &0x01));
        m_ModelprotectionGroup->item(i+1,2)->setData(QString::number(((cfgData[i/8])>>(i%8)) &0x01),Qt::UserRole);
        //m_ModelprotectionGroup->item(i+1,2)->setText("2");
    }
}
//导入定值数据
void MyTabItem2Widget::loadSettingDatas(QByteArray *data)
{
    pSETDatas = data;

    //如果显示的是详细定值栏，更新数据
    if(protectionAttributeGroupBox->isVisible())
    {
        showAttributeTableWidgetData();
        //showAttributeTableFixedWidgetData();
    }
}
void MyTabItem2Widget::initDatas()
{
    //initProtectGroupTableData();
}
void MyTabItem2Widget::initProtectGroupTableData()
{
    //初始化数据
    memset(cfgData, 0, 12);
    T130_CFG_Disp cfgDisp;
    QList<T130_CFG_Disp> *list = &(moduleobject->KF130_configWordList);
    QListIterator<T130_CFG_Disp> i(*list);

    wFunctionFrameOvercurrent1 = -1;
    wFunctionFrameOvercurrent2 = -1;
    int n = 0;
    QTableWidgetItem *item;
    QModelIndex s;
    //zjm 去掉commonset项 18.4.3
    //2018.4.3 zjm 显示commonset
    s = m_ModelprotectionGroup->index(n,0,QModelIndex());
    m_ModelprotectionGroup->setData(s,n+1);


    s = m_ModelprotectionGroup->index(n,1,QModelIndex());
    m_ModelprotectionGroup->setData(s,tr("CommonSet"));

    n++;
    while(i.hasNext())
    {
        cfgDisp = i.next();
        //添加列序号
        s = m_ModelprotectionGroup->index(n,0,QModelIndex());
        m_ModelprotectionGroup->setData(s,n+1);
        //
        QString str;
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {

            //zjm 去掉commonset项 18.4.3
            //str=loadQStringDateFromGBK(g_dbTranslator.GetCFGTr(n-1));
            str=QString::fromUtf8(g_dbTranslator.GetCFGTr(n));


            //QTextCodec *codec=QTextCodec::codecForName("GB2312");
            //QString str=codec->toUnicode(g_dbTranslator.GetCFGTr(n),strlen(g_dbTranslator.GetCFGTr(n)));
            //item = new QTableWidgetItem(str);
        }
        else
        {
            //std::string s=(cfgDisp.strCHName);
            //QTextCodec *codec=QTextCodec::codecForName("GB2312");
            //QString str=codec->toUnicode(cfgDisp.strCHName,strlen(cfgDisp.strCHName));
            str=loadQStringDateFromGBK(cfgDisp.strCHName);

            //            //测试
            //            QString l = QString("瞬时过流保护");
            //            if(l == str)
            //                qDebug()<< "good in";
            //item = new QTableWidgetItem(str);
        }

        //记录下框架1和2的在下拉列表中的位置
        if(tr("框架1过压保护")  == str)
            wFunctionFrameOvercurrent1 = n;
        else if(tr("框架2过压保护")  == str)
            wFunctionFrameOvercurrent2 = n;
//        KeyviaLabel *name = new KeyviaLabel(this);
//        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
//        name->setText(str);
//        protectionGroupTableWidget->setCellWidget(n, 1, name);
//        //connect(name,SIGNAL(clicked()),protectionGroupTableWidget,SLOT(myselectRow()));
//        //connect(name,SIGNAL(clicked()),this,SLOT(showAttributeTableWidgetData()));
//        connect(name,SIGNAL(clicked()),this,SLOT(cellWidgetLabelClicked()));

//        connect(index,SIGNAL(clicked()),name,SLOT(startscroll()));
        s = m_ModelprotectionGroup->index(n,1,QModelIndex());
        m_ModelprotectionGroup->setData(s,str);




        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //protectionGroupTableWidget->setItem(n, 1, item);
        m_ModelprotectionGroup->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelprotectionGroup->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        s = m_ModelprotectionGroup->index(n,2,QModelIndex());
        QStandardItem *item =new QStandardItem;
        item->setFlags(Qt::ItemIsEnabled|Qt::ItemIsEditable);
        item->setText(tr("OFF"));
        item->setData(1,Qt::UserRole);
        m_ModelprotectionGroup->setItem(n,2,item);
        //m_ModelprotectionGroup->setData(s,1);
        //m_ModelprotectionGroup->item(n,2)->setFlags(Qt::ItemIsSelectable|Qt::ItemIsEnabled|Qt::ItemIsEditable);
        n++;
    }



}
void MyTabItem2Widget::showAttributeTableWidgetData(bool bOnLine)
{
//    if(0 == protectionGroupTableWidget->currentColumn() )
//        ((KeyviaLabel *)(protectionGroupTableWidget->cellWidget(protectionGroupTableWidget->currentRow(),1)))->startscroll();
//    if( 1 != protectionGroupTableWidget->currentColumn() )
//        return;
    protectionAttributeGroupBox->setVisible(true);
    protectionGroupBox->setVisible(false);

    pLineEditAttrCustomizeNumer->setText(QString::number(wCustomizeNumber));
    //清空列表
    int iLen = m_ModelAttributeT->rowCount();
    for(int i=0;i<iLen;i++)
    {
        m_ModelAttributeT->removeRow(0);
    }
    int row = wFunctionNumber;
    //int row = this->protectionGroupTableWidget->currentRow();
    if(row < 0)
        return;
    if(NULL != m_ModelprotectionGroup->item(row,1))
        protectionAttributeGroupBox->setTitle(m_ModelprotectionGroup->item(row,1)->text());

    else protectionAttributeGroupBox->setTitle(tr("Detail"));


    if(row == wFunctionFrameOvercurrent1)
    {
        bFunctionFrameOvercurrent1 =  true;
        bFunctionFrameOvercurrent2 =  false;
        pCheckBoxAttrCustomizeEnable->setVisible(true);
    }
    else if(row == wFunctionFrameOvercurrent2)
    {
        bFunctionFrameOvercurrent1 =  false;
        bFunctionFrameOvercurrent2 =  true;
        pCheckBoxAttrCustomizeEnable->setVisible(true);
    }
    else
    {
        bFunctionFrameOvercurrent1 = false;
        bFunctionFrameOvercurrent2 = false;
        pCheckBoxAttrCustomizeEnable->setVisible(false);
    }



    T130_SET_Disp setDisp;
    QList<T130_SET_Disp> *setlist = &(moduleobject->KF130_SETList);
    //QListIterator<T130_SET_Disp> seti(*setlist);

    int n = 0;
    int settingNumber = 0;//记录在定值的位置
    QTableWidgetItem *item;
    //2018.4.3 zjm 不显示commonset
    //2018.4.11 zjm 显示commonset
    int functionNumber = row-1; //function的位置
    //int functionNumber = row;
    static bool first = true;
    setsshowlist.clear();
    setsshowFramelist.clear();

    //    for(WORD k = 0; k < wCfgCount; k++)
    //    {
    //        if(seti.hasNext())
    //        {
    //            seti.next();
    //        }
    //    }
    int i = wCfgCount;//开始为配置字，剔除配置字个数//记录KF130_SETList中位置
    int length = setlist->length();
    QModelIndex s;
    while(i < length)
    {
        setDisp = setlist->at(i);
        i++;
        settingNumber++;
        //找出配置字中配置了显示项的定值
        bool isincfg= false;
        if(-1 == functionNumber)
        {
            //commonSet位置，所有未配置的定值都归到该处
            if (0 == setDisp.wCFG)
                isincfg = true;
            if(!isincfg) continue;
        }
        else
        {
            for(int m = 0 ; m  < setDisp.wCFG ;m++)
            {
                if(setDisp.byCfgList[m] == functionNumber)
                    isincfg = true;
            }
            if(!isincfg) continue;
        }
        //18.04.12有两项是固定值，改为从界面判断有定值个数,超出范围不显示
        //            if(showlist.length() >= (2 +2 *wCustomizeNumber))
        //            {
        //                break;
        //            }
        if(bFunctionFrameOvercurrent1|| bFunctionFrameOvercurrent2)
        {
            if(setsshowFramelist.length()  < 2)
                setsshowFramelist.append(settingNumber);
            if(m_ModelAttributeT->rowCount() >= (2 +2 *wCustomizeNumber))
            {
                break;
            }
        }

        setsshowlist.append(settingNumber);
        QString str1;
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str1=loadQStringDateFromGBK(g_dbTranslator.GetSetTr(settingNumber));
        }
        else
        {
            //std::string s=(setDisp.strCHName);
            //QString  str = QString::fromUtf8(GBKToUTF8(s));

            //QTextCodec *codec=QTextCodec::codecForName("GB2312");
            //QString str=codec->toUnicode(setDisp.strCHName,strlen(setDisp.strCHName));
            str1=loadQStringDateFromGBK(setDisp.strCHName);
            //item = new QTableWidgetItem(str);
        }
        if(bFunctionFrameOvercurrent1||bFunctionFrameOvercurrent2)
        {
            if(tr("框架1动作曲线类型") == str1 || tr("框架2动作曲线类型") == str1 )
            {
                wFFOCustomEnableLocation = settingNumber;
                if(bOnLine)
                {
                    if(NULL != pSETDatas )
                    {
                        float fValue;
                        memcpy(&fValue, (pSETDatas->data()+ (4 * (settingNumber))), 4);
                        if( 0 == fValue)
                        {
                            bUseCustomize = false;
                        }
                        else
                        {
                            bUseCustomize = true;
                        }
                        pCheckBoxAttrCustomizeEnable->setChecked(bUseCustomize);

                    }
                }
                else
                {
                    bUseCustomize = pCheckBoxAttrCustomizeEnable->isChecked();
                }
                CheckBoxAttrCustomizeChanged();
                //pCheckBoxAttrCustomizeEnable->setChecked(!bUseCustomize);
                //pCheckBoxAttrCustomizeEnable->setChecked(bUseCustomize);//刷新界面
                continue;
            }
            else if(tr("框架1动作区段数目") == str1 || tr("框架2动作区段数目")== str1  )
            {
                wFFOCustomNumber = settingNumber;
                if(bOnLine)
                {
                    if(NULL != pSETDatas )
                    {
                        float fValue;
                        memcpy(&fValue, (pSETDatas->data()+ (4 * (settingNumber))), 4);
                        wCustomizeNumber = fValue;

                    }
                    pLineEditAttrCustomizeNumer->setText(QString::number(wCustomizeNumber));
                }
                else
                {
                    wCustomizeNumber = pLineEditAttrCustomizeNumer->text().toInt();
                }
                continue;
            }


        }


        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);

        m_ModelAttributeT->insertRow(n);
        s = m_ModelAttributeT->index(n,0,QModelIndex());
        m_ModelAttributeT->setData(s,str1);
        QString str;
        if(NULL != pSETDatas )
        {
            float fValue;
            memcpy(&fValue, (pSETDatas->data()+ (4 * (settingNumber))), 4);
            str = QString::number(fValue, 'f', setDisp.wDec) ;
        }
        else str = QString("");
        //item = new QTableWidgetItem(str);
        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        ////item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //protectionAttributeTableWidget->setItem(n, 1, item);
        s = m_ModelAttributeT->index(n,1,QModelIndex());
        m_ModelAttributeT->setData(s,str);


        str = QString::number(setDisp.fMinValue, 'f', setDisp.wDec) + "~" +
                QString::number(setDisp.fMaxValue, 'f', setDisp.wDec) +
                QString::fromLocal8Bit(QByteArray(setDisp.strUnit));

        s = m_ModelAttributeT->index(n,2,QModelIndex());
        m_ModelAttributeT->setData(s,str);
        //item = new QTableWidgetItem(str);
        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //protectionAttributeTableWidget->setItem(n, 2, item);
        n++;
    }



}
void MyTabItem2Widget::showAttributeTableFixed2WidgetData(int statge)
{
    QString str;
    KeyviaLabel *name;

    QModelIndex s;
    switch(statge)
    {

    case 1:
    {
        str = tr("U1>1 20ms");
        s = m_ModelAttributeT2Fixed->index(0,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("870V");
        s = m_ModelAttributeT2Fixed->index(0,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(0,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U1>2 20ms");
        s = m_ModelAttributeT2Fixed->index(1,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("735V");
        s = m_ModelAttributeT2Fixed->index(1,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(1,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U1>3 50ms");
        s = m_ModelAttributeT2Fixed->index(2,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("625V");
        s = m_ModelAttributeT2Fixed->index(2,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(2,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U1>4 100ms");
        s = m_ModelAttributeT2Fixed->index(3,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("520V");
        s = m_ModelAttributeT2Fixed->index(3,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(3,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U1>5 200ms");
        s = m_ModelAttributeT2Fixed->index(4,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("460V");
        s = m_ModelAttributeT2Fixed->index(4,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(4,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = tr("U1>6 300ms");
        s = m_ModelAttributeT2Fixed->index(5,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("420V");
        s = m_ModelAttributeT2Fixed->index(5,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(5,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U1>7 400ms");
        s = m_ModelAttributeT2Fixed->index(6,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("870V");
        s = m_ModelAttributeT2Fixed->index(6,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(6,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U1>8 500ms");
        s = m_ModelAttributeT2Fixed->index(7,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("360V");
        s = m_ModelAttributeT2Fixed->index(7,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(7,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = tr("U1>9 600ms");
        s = m_ModelAttributeT2Fixed->index(8,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("175V");
        s = m_ModelAttributeT2Fixed->index(8,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(8,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U1>10 700ms");
        s = m_ModelAttributeT2Fixed->index(9,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("170V");
        s = m_ModelAttributeT2Fixed->index(9,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(9,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = tr("U1>11 800ms");
        s = m_ModelAttributeT2Fixed->index(10,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("165V");
        s = m_ModelAttributeT2Fixed->index(10,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(10,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = tr("U1>12 900ms");
        s = m_ModelAttributeT2Fixed->index(11,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("160V");
        s = m_ModelAttributeT2Fixed->index(11,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(11,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = tr("U1>13 1S");
        s = m_ModelAttributeT2Fixed->index(12,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("150V");
        s = m_ModelAttributeT2Fixed->index(12,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(12,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U1>14 300S");
        s = m_ModelAttributeT2Fixed->index(13,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("120V");
        s = m_ModelAttributeT2Fixed->index(13,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(13,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);
    }
        break;
    case 2:
    {
        str = tr("U2>1 20ms");
        s = m_ModelAttributeT2Fixed->index(0,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("870V");
        s = m_ModelAttributeT2Fixed->index(0,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(0,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U2>2 20ms");
        s = m_ModelAttributeT2Fixed->index(1,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("735V");
        s = m_ModelAttributeT2Fixed->index(1,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(1,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U2>3 50ms");
        s = m_ModelAttributeT2Fixed->index(2,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("625V");
        s = m_ModelAttributeT2Fixed->index(2,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(2,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U2>4 100ms");
        s = m_ModelAttributeT2Fixed->index(3,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("520V");
        s = m_ModelAttributeT2Fixed->index(3,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(3,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U2>5 200ms");
        s = m_ModelAttributeT2Fixed->index(4,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("460V");
        s = m_ModelAttributeT2Fixed->index(4,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(4,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = tr("U2>6 300ms");
        s = m_ModelAttributeT2Fixed->index(5,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("420V");
        s = m_ModelAttributeT2Fixed->index(5,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(5,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U2>7 400ms");
        s = m_ModelAttributeT2Fixed->index(6,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("870V");
        s = m_ModelAttributeT2Fixed->index(6,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(6,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U2>8 500ms");
        s = m_ModelAttributeT2Fixed->index(7,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("360V");
        s = m_ModelAttributeT2Fixed->index(7,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(7,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U2>9 600ms");
        s = m_ModelAttributeT2Fixed->index(8,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("175V");
        s = m_ModelAttributeT2Fixed->index(8,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(8,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U2>10 700ms");
        s = m_ModelAttributeT2Fixed->index(9,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("170V");
        s = m_ModelAttributeT2Fixed->index(9,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(9,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = tr("U2>11 800ms");
        s = m_ModelAttributeT2Fixed->index(10,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("165V");
        s = m_ModelAttributeT2Fixed->index(10,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(10,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = tr("U2>12 900ms");
        s = m_ModelAttributeT2Fixed->index(11,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("160V");
        s = m_ModelAttributeT2Fixed->index(11,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(11,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = tr("U2>13 1S");
        s = m_ModelAttributeT2Fixed->index(12,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("150V");
        s = m_ModelAttributeT2Fixed->index(12,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("————");
        s = m_ModelAttributeT2Fixed->index(12,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("U2>14 300S");
        s = m_ModelAttributeT2Fixed->index(13,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("120V");
        s = m_ModelAttributeT2Fixed->index(13,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = tr("");
        s = m_ModelAttributeT2Fixed->index(13,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);
    }
        break;
    default:
        break;

    }

        //QModelIndex s;
    T130_SET_Disp setDisp;
    QList<T130_SET_Disp> *setlist = &(moduleobject->KF130_SETList);
    for(int i = 0 ; i < setsshowFramelist.length() ;i ++)
    {
        setDisp = setlist->at(setsshowFramelist.at(i));

        QString str1;
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str1=loadQStringDateFromGBK(g_dbTranslator.GetSetTr(setsshowFramelist.at(i)));
        }
        else
        {
            //std::string s=(setDisp.strCHName);
            //QString  str = QString::fromUtf8(GBKToUTF8(s));

            //QTextCodec *codec=QTextCodec::codecForName("GB2312");
            //QString str=codec->toUnicode(setDisp.strCHName,strlen(setDisp.strCHName));
            str1=loadQStringDateFromGBK(setDisp.strCHName);
            //item = new QTableWidgetItem(str);
        }


        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);

        m_ModelAttributeT2Fixed->insertRow(i);
        s = m_ModelAttributeT2Fixed->index(i,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str1);
        connect(name,SIGNAL(clicked()),protectionAttributeTable2FixedWidget,SLOT(myselectRow()));
        QString str;
        if(NULL != pSETDatas )
        {
            float fValue;
            memcpy(&fValue, (pSETDatas->data()+ (4 * (setsshowFramelist.at(i)))), 4);
            str = QString::number(fValue, 'f', setDisp.wDec) ;
        }
        else str = QString("");
        //item = new QTableWidgetItem(str);
        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        ////item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //protectionAttributeTableWidget->setItem(n, 1, item);
//        KeyviaLineEdit *pline = new KeyviaLineEdit(this);
//        pline->setText(str);
//        protectionAttributeTable2FixedWidget->setCellWidget(i , 1,pline);
//        pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
//        pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
//        pline->installEventFilter(mybasicparent->parentWidget()->parentWidget()
//                                  ->parentWidget()
//                                  );
//        connect(pline,SIGNAL(clicked()),protectionAttributeTable2FixedWidget,SLOT(myselectRow()));

        s = m_ModelAttributeT2Fixed->index(i,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString::number(setDisp.fMinValue, 'f', setDisp.wDec) + "~" +
                QString::number(setDisp.fMaxValue, 'f', setDisp.wDec) +
                QString::fromLocal8Bit(QByteArray(setDisp.strUnit));


        s = m_ModelAttributeT2Fixed->index(i,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);
    }

}
/*点击第一列序号列，选中该行，点击第二列名称列，进入该Function的定值界面*/
void MyTabItem2Widget::cellWidgetLabelClicked()
{

//    int column = protectionGroupTableWidget->cellwidgetColumnCount((QWidget *)sender());
//    int row = protectionGroupTableWidget->cellwidgetRowCount((QWidget *)sender());
//    protectionGroupTableWidget->selectRow(row);
//    if (0 == column)
//        ((KeyviaLabel*)(protectionGroupTableWidget->cellWidget(row,1)))->startscroll();
//    if(1 == column)
//    {
//        wFunctionNumber = row;
//        showAttributeTableWidgetData();
//    }

}
void MyTabItem2Widget::return2ProtectGroup()
{
    //恢复到正常状态
    if(pLabelAttrCustomizeNumber->isVisible())
        pLabelAttrCustomizeNumber->setVisible(false);
    if(pLineEditAttrCustomizeNumer->isVisible())
        pLineEditAttrCustomizeNumer->setVisible(false);
    if(pbtnProAttrCustomizedNumber->isVisible())
        pbtnProAttrCustomizedNumber->setVisible(false);

    if(protectionAttributeTable2FixedWidget->isVisible())
        protectionAttributeTable2FixedWidget->setVisible(false);
    if(!protectionAttributeTableWidget->isVisible())
        protectionAttributeTableWidget->setVisible(true);
    wCustomizeNumber = 14;


    protectionAttributeGroupBox->setVisible(false);
    protectionGroupBox->setVisible(true);



}
void MyTabItem2Widget::CheckBoxAttrCustomizeChanged()
{
    bUseCustomize = pCheckBoxAttrCustomizeEnable->isChecked();
    if(pCheckBoxAttrCustomizeEnable->isChecked())
    {
        pLabelAttrCustomizeNumber->setVisible(true);
        pLineEditAttrCustomizeNumer->setVisible(true);
        pbtnProAttrCustomizedNumber->setVisible(true);
        protectionAttributeTableWidget->setVisible(true);

        protectionAttributeTable2FixedWidget->setVisible(false);
    }
    else
    {
        pLabelAttrCustomizeNumber->setVisible(false);
        pLineEditAttrCustomizeNumer->setVisible(false);
        pbtnProAttrCustomizedNumber->setVisible(false);
        protectionAttributeTableWidget->setVisible(false);

        protectionAttributeTable2FixedWidget->setVisible(true);
        if(bFunctionFrameOvercurrent1)
        {
            //showAttributeTableFixedWidgetData(1);
            showAttributeTableFixed2WidgetData(1);
        }
        else if(bFunctionFrameOvercurrent2)
        {
            //showAttributeTableFixedWidgetData(2);
            showAttributeTableFixed2WidgetData(2);
        }
    }
}
void MyTabItem2Widget::customizeChange()
{
    wCustomizeNumber = pLineEditAttrCustomizeNumer->text().toInt();
    bUseCustomize = true;
    showAttributeTableWidgetData(false);
}
/**/
KeyviaSettings2Widget::KeyviaSettings2Widget(QWidget *parent) :
    QWidget(parent)
{
    //isGetArea = false;
    targetArea = 0;

    setContentsMargins(0,0,0,0);
    settingLayout = new QVBoxLayout(this);
    settingLayout->setContentsMargins(0,0,0,0);

    setLayout(settingLayout);
        //testdata();
    if(isKF13Device(strCurrentDeviceName))
    {
        wCfgCount = moduleobject->m_T130_RelayDispTable.wConfigWordCount;
        wCfgItemCount = ((wCfgCount + 31)/32);
        wAllItemCount = moduleobject->m_T130_RelayDispTable.wSETCount;;
        wSettingCount = wAllItemCount - wCfgItemCount;       //定值个数

        wRowCount = wSettingCount + 1;      //所有的配置项只站一行
        wColCount = 6;
    }
    else
    {
        wCfgCount = moduleobject->m_T650_RelayDispTable.wConfigWordCount;
        wCfgItemCount = ((wCfgCount + 31)/32);
        wAllItemCount = moduleobject->m_T650_RelayDispTable.wSETCount;;
        wSettingCount = wAllItemCount - wCfgItemCount;       //定值个数


        wRowCount = wSettingCount + 1;      //所有的配置项只站一行
        wColCount = 6;
    }

    //计算帧的个数
    if (wComSETRowCount <= PREFRAME_MAXCOUNT)
    {
        isComSETMultiFrame = false;
    }
    else
    {
        isComSETMultiFrame = true;
    }

    //计算帧的个数
    if (wAllItemCount <= PREFRAME_MAX_SETCOUNT)
    {
        isMultiFrame = false;
    }
    else
    {
        isMultiFrame = true;
    }



}
void KeyviaSettings2Widget::setupWidget()
{
    setupSettingsName();
    setupTabWidgets();
    setupButtons();

    //setupDateWidget();

}
void KeyviaSettings2Widget::setupDateWidget()
{
    setupTabWidget();


    memset(cfgStatus,0,wCfgItemCount*4);
    groupwidget2->initProtectGroupTableData();
    groupwidget2->loadCfg(cfgStatus,wCfgItemCount);

    connect(setsCombBox,SIGNAL(currentIndexChanged(int)),this,SLOT(targetAreaChanged(int)));
    initWidgetData();
}

void KeyviaSettings2Widget::setupSettingsName()
{
    settingNameLayout = new QHBoxLayout(this);
    settingLayout->addLayout(settingNameLayout);

    //当前定值区显示
    //QString name = QString("Active Group:") + QString::number("activeArea");
    QString name = QString(tr("Active Group:"))/* + QString::number("activeArea")*/;
    currentSettinglabel = new QLabel();
    currentSettinglabel->setText(name);

    //定值区选择
    QHBoxLayout *groupHlayout  = new QHBoxLayout(this);
    QLabel *groupNofixed = new QLabel("Group No.:");
    setsCombBox = new QComboBox(this->parentWidget());

    QStyledItemDelegate *delegate = new QStyledItemDelegate(this);
    setsCombBox->setItemDelegate(delegate);
    setsCombBox->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 50px;} "
                                     "QScrollBar:vertical {"
                                     "margin: 0px 0px 0px 0px;"
                                     "width: 30px;"
                                     "}");
    setsCombBox->setFixedWidth(60);

    QStringList groupStringlist;
    //2018.4.3 zjm 修改界面显示为1-4,原0-15
    groupStringlist << "1" << "2" << "3" << "4" ;
    setsCombBox->addItems(groupStringlist);
    groupHlayout->addWidget(groupNofixed);
    groupHlayout->addSpacing(5);
    groupHlayout->addWidget(setsCombBox);


    settingNameLayout->addStretch();
    settingNameLayout->addWidget(currentSettinglabel);
    settingNameLayout->addStretch();
    settingNameLayout->addLayout(groupHlayout);
    settingNameLayout->addStretch();
    //settingsnamelayout->addWidget(currentSettingName);

    //设置字号
    QFont ft;
    ft.setPointSize(12);
    //设置字体颜色
    QPalette pa;
    pa.setColor(QPalette::WindowText,QColor(50,50,50)/*Qt::white*/);
    currentSettinglabel->setFont(ft);
    currentSettinglabel->setPalette(pa);
    groupNofixed->setFont(ft);
    groupNofixed->setPalette(pa);
}
/**/
void KeyviaSettings2Widget::setupTabWidgets()
{
    QTabWorkArea = new QTabWidget(this);
    settingLayout->addWidget(QTabWorkArea);

    //保护定值
    groupwidget2 = new MyTabItem2Widget(this,this);
    //memset(cfgStatus,0,wCfgItemCount*4);
    //groupwidget2->loadCfg(cfgStatus,wCfgItemCount);
    settingLayout->addWidget(groupwidget2);
    //groupwidget2->setColumnCount(5);
    //groupwidget2->setRowCount(5);
    QString groupname;
    groupname = QString("Group") + QString::number(targetArea+1);
    QTabWorkArea->addTab(groupwidget2,groupname);
    QTabWorkArea->setStyleSheet("QTabBar::tab{width:230;hight:40;}");

    connect(QTabWorkArea,SIGNAL(currentChanged(int)),this,SLOT(refreshPBtnClicked()));

    //UserIDDelegate userIDDelegate;
    //comsetwidget->setItemDelegateForColumn(3, &userIDDelegate);

    //公共定值界面
    comsetwidget = new QTableView(this);
    m_Model = new KeyviaCenterModel(this);
    comsetwidget->setModel(m_Model);


    QTabWorkArea->addTab(comsetwidget,QString("General"));
    //表基本属性
    //comsetwidget->setStyleSheet("QTableWidget::item{border:1px solid ;}");
    //comsetwidget->setStyleSheet("QTableWidget::item{border:1px;}");

    //设置列表大小
    wComSETColCount = 5;
    wComSETRowCount = moduleobject->m_T130_RelayDispTable.wPublicSETCount;
    m_Model->setColumnCount(wComSETColCount);
    m_Model->setRowCount(wComSETRowCount);
    //设置表头
    QStringList ComSETheader;
    ComSETheader<<tr("No.")<<tr("Name")<<tr("Index")<<tr("Value")<<tr("Limits");
    m_Model->setHorizontalHeaderLabels(ComSETheader);
    //设置第一列列宽
    comsetwidget->setColumnWidth(0, 30);
    comsetwidget->setColumnWidth(1, 160);
    comsetwidget->setColumnWidth(2, 70);
    comsetwidget->setColumnWidth(3, 80);
    comsetwidget->setColumnWidth(4, 100);

    comsetwidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    //table->setEditTriggers(QAbstractItemView::AnyKeyPressed);
    comsetwidget->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    comsetwidget->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行

    comsetwidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    comsetwidget->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
    comsetwidget->verticalHeader()->setHidden(true);
    comsetwidget->horizontalHeader()->setStretchLastSection(true);
    comsetwidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    comsetwidget->verticalScrollBar()->setStyleSheet(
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

}
void KeyviaSettings2Widget::setupTabWidget()
{

    //初始化数据
    wComSETDecslist.clear();
    T130_PublicSET_Disp comSETDiso;
    QList<T130_PublicSET_Disp> *list = &(moduleobject->KF130_publicSETList);
    QListIterator<T130_PublicSET_Disp> i(*list);

    int n = 0;
    QModelIndex s;
    QTableWidgetItem *item;
    while(i.hasNext())
    {
        comSETDiso = i.next();
        //获取小数点个数
        wComSETDecslist.append(comSETDiso.wDec);
        //添加列序号
        //zjm 18.4.4 序号从1开始
        //item = new QTableWidgetItem(QString::number(n+1));
        //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //comsetwidget->setItem(n, 0, item);

        s = m_Model->index(n,0,QModelIndex());
        m_Model->setData(s,n+1);

        QString  str;
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            QByteArray byte;
            byte = QByteArray(g_dbTranslator.GetSysSetTr(n));
            str = QString::fromLocal8Bit(byte);
        }
        else
        {
            QByteArray byte;
            byte = QByteArray(comSETDiso.strCHName);
            str = QString::fromLocal8Bit(byte);
        }
        s = m_Model->index(n,1,QModelIndex());
        m_Model->setData(s,str);
        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //comsetwidget->setItem(n, 0, item);

        //std::string s=(comSETDiso.strCHName);
        //QString  str = QString::fromUtf8(GBKToUTF8(s));
        /*item = new QTableWidgetItem(str);
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        comsetwidget->setItem(n, 1, item);*/




        s = m_Model->index(n,2,QModelIndex());
        m_Model->setData(s,QString(comSETDiso.strSymbol));

        m_Model->item(n,2)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        m_Model->item(n,2)->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);

        str = QString::number(comSETDiso.fMinValue, 'f', comSETDiso.wDec) + "~" +
                QString::number(comSETDiso.fMaxValue, 'f', comSETDiso.wDec) +
                QString::fromLocal8Bit(QByteArray(comSETDiso.strUnit));
        //范围太长，改为自动旋转
        s = m_Model->index(n,4,QModelIndex());
        m_Model->setData(s,QString(str));
        //item = new QTableWidgetItem(str);
        //item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        //item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //comsetwidget->setItem(n, 4, item);


        //        item = new QTableWidgetItem("");
        //        item->setTextColor(QColor(0, 0, 255));
        //        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);

        //        comsetwidget->setItem(n, 3, item);
        s = m_Model->index(n,3,QModelIndex());
        m_Model->setData(s,"");

        //connect(comsetwidget,SIGNAL(cellClicked(int ,int )),comsetwidget,SLOT(selectRow(int )));
        //connect(comsetwidget,SIGNAL(clicked(QModelIndex)),name,SLOT(startscroll()));
        /*string unit=(comSETDiso.strUnit);

       QString  ustr = QString::fromUtf8(GBKToUTF8(unit));
        item = new QTableWidgetItem(ustr);
       //  item = new QTableWidgetItem(QString(comSETDiso.strUnit));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        comsetwidget->setItem(n, 5, item);*/

        n++;
    }


    //comsetwidget->selectRow(5);
    //comsetwidget->rowCountChanged(0,1);



    return;
}
/**/
void KeyviaSettings2Widget::setupButtons()
{

    buttonsLayout = new QHBoxLayout();
    settingLayout->addLayout(buttonsLayout);
    pBtnCopy = new QPushButton();
    pBtnSwitch = new QPushButton();
    pBtnSave = new QPushButton();
    pBtnRefresh = new QPushButton();

    buttonsLayout->addStretch();
    buttonsLayout->addWidget(pBtnCopy);
    buttonsLayout->addWidget(pBtnSwitch);
    buttonsLayout->addWidget(pBtnSave);
    buttonsLayout->addWidget(pBtnRefresh);
    buttonsLayout->addStretch();

    //pBtnCopy->setMaximumWidth(100);
    pBtnCopy->setText(tr("Copy"));
    connect(pBtnCopy,SIGNAL(clicked()),this,SLOT(checkedBtnCopy()));
    //pBtnSwitch->setMaximumWidth(100);
    pBtnSwitch->setText(tr("Activate"));
    connect(pBtnSwitch,SIGNAL(clicked()),this,SLOT(checkedBtnSwitch()));
    // pBtnSave->setMaximumWidth(100);
    pBtnSave->setText(tr("Save"));
    connect(pBtnSave,SIGNAL(clicked()),this,SLOT(savePBtnClicked()));
    //pBtnReturn->setMaximumWidth(50);
    pBtnRefresh->setText("Refresh");
    connect(pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshPBtnClicked()));

    //pBtnSave->setDisabled(true);
    return;
}

void KeyviaSettings2Widget::testdata()
{
    activeArea = 1;
    targetArea = activeArea;

}

void KeyviaSettings2Widget::savePBtnClicked()
{
    if (isConnectedToService ==true)
    {
        if(1 == QTabWorkArea->currentIndex() )
        {
            //只发送第一帧，其他帧在收到第一帧后继续发送
            setComSETValue(0, ((isComSETMultiFrame == true) ? PREFRAME_MAXCOUNT : wComSETRowCount));
        }
        else if(0 == QTabWorkArea->currentIndex())
        {
            setCurrentSETValue(0, ((isMultiFrame == true) ? PREFRAME_MAX_SETCOUNT : wAllItemCount));
            //setCurrentSETValue(0, ((isMultiFrame == true) ? PREFRAME_MAX_SETCOUNT-1 : wAllItemCount));

        }
    }
    else if (isConnectedToService ==false)
    {

        //NoteBox( tr("Note"), tr("Read data from Local"));
        {
            //m_SETDataList = pModuleObject->SETDataList;
            //moduleobject->analysisDataFile();
            //DisplayComLocalSetting();
        }
    }

}

void KeyviaSettings2Widget::refreshPBtnClicked()
{
    if (isConnectedToService ==true)
    {
        if(1 == QTabWorkArea->currentIndex() )
        {
            getComSETValue();

        }
        else if(0 == QTabWorkArea->currentIndex())
        {
            //getActiveSETArea();
            getCurrentSETValue();
        }
    }
    else if (isConnectedToService ==false)
    {

        //NoteBox( tr("Note"), tr("Read data from Local"));
        {
            //m_SETDataList = pModuleObject->SETDataList;
            //moduleobject->analysisDataFile();
            //DisplayComLocalSetting();
        }
    }
}
//获得公共定值
void KeyviaSettings2Widget::getComSETValue()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETPUBLICSET;

    emit sendComSETMessage(message);

}
//设置公共定值
void KeyviaSettings2Widget::setComSETValue()
{
    //只发送第一帧，其他帧在收到第一帧后继续发送
    setComSETValue(0, ((isComSETMultiFrame == true) ? PREFRAME_MAXCOUNT : wComSETRowCount));
    //ui->label->setText(tr("Saving ..."));

}
void KeyviaSettings2Widget::setComSETValue(WORD start, WORD count)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETPUBLICSET;
    message.data[0] = LOBYTE(start);
    message.data[1] = HIBYTE(start);
    message.data[2] = LOBYTE(count);
    message.data[3] = HIBYTE(count);

    if ((true == isComSETMultiFrame))
    {
        if ((start == 0))
            message.reserve1 = 0x80;
        else if ((start + count == wComSETRowCount))
            message.reserve1 = 0x40;
        else
            message.reserve1 = 0x00;
    }
    else if ((false == isComSETMultiFrame))
    {
        message.reserve1 = 0xC0;
    }

    float  value;

    QModelIndex s;
    for (int i = start; i < (start + count); i++)
    {
        //value = comsetwidget->item(i, 3)->text().toFloat();
        s = m_Model->index(i,3,QModelIndex());
        value = m_Model->item(i, 3)->text().toFloat();
        message.data += dwordToByte(*(DWORD*)&value);
    }

    emit sendComSETMessage(message);

}
void KeyviaSettings2Widget::DisplayComLocalSetting()
{
    float fValue;

    QTableWidgetItem *item;

    for(WORD i = 0; i < wComSETRowCount; i++)
    {

        fValue = moduleobject->publicSETDataList[i].fSysSetData;
        //comsetwidget->item(i, 3)->setText(QString::number((double)fValue, 'f', wComSETDecslist.at(i)));
        m_Model->item(i, 3)->setText(QString::number((double)fValue, 'f', wComSETDecslist.at(i)));
    }
    memset(cfgStatus,0,wCfgItemCount*4);
    groupwidget2->loadCfg(cfgStatus,wCfgItemCount);
}
void KeyviaSettings2Widget::receiveComSETMessage(TRXMessage message)
{
    if (message.id == ID_GETPUBLICSET)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13],data[14]);
        //       WORD wCount = MAKEWORD(data[15],data[16]);

        if ((0x20 == (data[10]&0x20)))
        {
            return;
        }

        if (wStart == 0)
        {
            cacheComSETData.clear();
        }

        cacheComSETData += data.mid(17, data.size() - 17 -1);

        //最后一帧
        if (((data[8] & 0x40) == 0x40)
                || ((data[8] & 0xC0) == 0xC0))
        {
            /*   if(wStart + wCount != wRowCount)
            {
                ui->label->setText(tr("Read failed."));
                return;
            }
*/
            float fValue;
            QTableWidgetItem *item;

            for(WORD i = 0; i < wComSETRowCount; i++)
            {

                memcpy(&fValue, cacheComSETData.data()+ 4 *i, 4);
                //comsetwidget->item(i, 3)->setText(QString::number((double)fValue, 'f', wComSETDecslist.at(i)));
                m_Model->item(i, 3)->setText(QString::number((double)fValue, 'f', wComSETDecslist.at(i)));

            }

            //            if(currentUserType >= AdvancedUser)
            //            {
            //                ui->pushButtonSet->setEnabled(true);
            //            }

            //ui->label->setText(tr("Read successfully."));
        }
    }
    else if (message.id == ID_SETPUBLICSET)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13],data[14]);
        WORD wCount = MAKEWORD(data[15],data[16]);

        if (0x20 == (data[10]&0x20))
        {
            //ui->label->setText(tr("Save failed."));
            return;
        }

        if (wStart + wCount == wComSETRowCount)
        {
            //ui->label->setText(tr("Save successfully."));
        }
        else
        {
            if (wStart + wCount  + PREFRAME_MAXCOUNT <= wComSETRowCount)
            {
                setComSETValue(wStart + wCount, PREFRAME_MAXCOUNT);
            }
            else
            {
                setComSETValue(wStart + wCount, wComSETRowCount - (wStart + wCount));
            }
        }
    }
}
void KeyviaSettings2Widget::receiveSETMessage(TRXMessage message)
{
    if(message.id == ID_GETSETAREA)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            //ui->label->setText(tr("Read group failed."));
            return;
        }


        activeArea = MAKEWORD(data[13], data[14]);
        //2018.4.3 zjm 修改界面显示为1-4
        //currentSettinglabel->setText(tr("Activate group: ") + QString::number(activeArea));
        currentSettinglabel->setText(tr("Activate group: ") + QString::number(activeArea+1));


        targetArea = activeArea;

        if(isKF13Device(strCurrentDeviceName))
        {
            if((targetArea >= 0) && (targetArea <= KF13_MAX_GROUP_NUM))
            {
                setsCombBox->setCurrentIndex(targetArea);
                emit setsCombBox->currentIndexChanged(targetArea);
            }
        }
        else
        {
            if((targetArea >= 0) && (targetArea <= KF65_MAX_GROUP_NUM))
            {
                setsCombBox->setCurrentIndex(targetArea);
                emit setsCombBox->currentIndexChanged(targetArea);
            }
        }
        //获取当前定值区定值
        getCurrentSETValue();
    }
    else if (message.id == ID_GETSET)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[15],data[16]);
        WORD wCount = MAKEWORD(data[17],data[18]);

        if ((0x20 == (data[10]&0x20)))
        {
            //ui->label->setText(tr("Read failed"));
            return;
        }

        if (targetArea != MAKEWORD(data[13], data[14]))
        {
            //ui->label->setText(tr("Read failed"));
            return;
        }


        if (wStart == 0)
        {
            cacheSETData.clear();
        }

        cacheSETData += data.mid(21, data.size() - 21 -1);

        //最后一个报文
        if (((data[8] & 0x40) == 0x40) || ((data[8] & 0xC0) == 0xC0))
        {
            if(wStart + wCount != wAllItemCount)
            {
                //ui->label->setText(tr("Read failed."));
                return;
            }

            DWORD dwCfgValue = 0;
            memcpy(cfgStatus,  cacheSETData.data(), 4*wCfgItemCount);


            groupwidget2->loadCfg(cfgStatus,wCfgItemCount);
            groupwidget2->loadSettingDatas(&cacheSETData);
            //groupwidget2->updata()

            for(int i =0; i < wCfgCount/8; i++)
            {
                for(int j = 0; j < 8; j++)
                {
                    dwCfgValue += ((cfgStatus[i] >> j) & 0x01);
                }
            }

            if (wCfgCount%8 != 0)
            {
                WORD wLastCount = wCfgCount%8;
                WORD wIndex =wCfgCount/8;
                for(int j = 0; j < wLastCount; j++)
                {
                    dwCfgValue += ((cfgStatus[wIndex] >> j) & 0x01);
                }
            }





            //ui->tableWidget->item(0, 4)->setText(QString("%1").arg(dwCfgValue/*, 8, 16, QLatin1Char('0')*/));

            float fValue;
            //     float fMaxValue;
            //     float fMinValue;
            QTableWidgetItem *item;

            //            for(int k = 1; k < wRowCount; k++)
            //            {
            //                item =  ui->tableWidget->item(k, 4);
            //                memcpy(&fValue, (cacheSETData.data()+ (4 * (wCfgItemCount - 1 + k))), 4);
            //                /*
            //                fMaxValue = ui->tableWidget->item(k, 3)->text().toFloat();
            //                fMinValue = ui->tableWidget->item(k, 2)->text().toFloat();
            //                if ((fValue >= fMinValue) && (fValue <= fMaxValue))
            //                {
            //                item->setTextColor(QColor(0, 0, 255));
            //                }
            //                else
            //                {
            //                item->setTextColor(QColor(255, 0, 0));
            //                }
            //                */
            //                item->setText(QString::number((double)fValue, 'f', wSetDec[k]));
            //            }

            //            if(currentUserType >= AdvancedUser)
            //            {
            //                ui->pushButtonSet->setEnabled(true);
            //            }

            //ui->label->setText(tr("Read successfully"));
        }
    }
    else if (message.id == ID_SETSET)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[15],data[16]);
        WORD wCount = MAKEWORD(data[17],data[18]);

        if (0x20 == (data[10]&0x20))
        {
            //ui->label->setText(tr("Save failed"));
            return;
        }

        if (wStart + wCount == wAllItemCount)
        {
            //ui->label->setText(tr("Save successfully."));
        }
        else
        {
            sleep(2);
            if (wStart + wCount  + PREFRAME_MAX_SETCOUNT <= wAllItemCount)
                setCurrentSETValue(wStart + wCount, PREFRAME_MAX_SETCOUNT);
            else
                setCurrentSETValue(wStart + wCount, wAllItemCount - (wStart + wCount));

        }
    }
    else if (message.id == ID_COPYSETAREA)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            //ui->label->setText(tr("Read group failed."));
            return;
        }
        BYTE source = data[14];
        BYTE start = data[15];
        BYTE end = data[16];
        QString str = tr("COPY ")+ QString::number(source) + tr("success:From") +
                QString::number(start) + tr(" to ")
                + QString::number(end);
        //QMessageBox::warning(NULL, tr("Note"), str, QMessageBox::Ok,
        //                     QMessageBox::Cancel != QMessageBox::Ok);
    }
    else if (message.id == ID_SETSETAREA)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            //ui->label->setText(tr("Read group failed."));
            return;
        }

        WORD area = MAKEWORD(data[13], data[14]);
        QString str = tr("SettingArea set:")+ QString::number(area) +tr("success");
        //QMessageBox::warning(NULL, tr("Note"), str, QMessageBox::Ok,
        //                     QMessageBox::Cancel != QMessageBox::Ok);

        //获取当前定值区定值
        getActiveSETArea();
    }

}
//申请当前定值区号
void KeyviaSettings2Widget::getActiveSETArea()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETSETAREA;

    emit sendSETMessage(message);
}
//申请当前定值值
void KeyviaSettings2Widget::getCurrentSETValue()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETSET;
    message.data[0] = LOBYTE(targetArea);
    message.data[1] = HIBYTE(targetArea);
    message.data[2] = 0;
    message.data[3] = 0;

    emit sendSETMessage(message);
}
//申请当前定值值
void KeyviaSettings2Widget::getCurrentConfigWord()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCFG;
    message.data[0] = LOBYTE(targetArea);
    message.data[1] = HIBYTE(targetArea);
    message.data[2] = 0;
    message.data[3] = 0;

    emit sendSETMessage(message);
}
//设置当前定值区值
void KeyviaSettings2Widget::setCurrentSETArea(WORD area)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETSETAREA;
    //2018.4.3 zjm 修改界面显示为1-4
    //message.data[0] = LOBYTE(area);
    //message.data[1] = HIBYTE(area);
    message.data[0] = LOBYTE(area);
    message.data[1] = HIBYTE(area);

    emit sendSETMessage(message);
}
//设置当前定值值
void KeyviaSettings2Widget::setSETValue()
{
    setCurrentSETValue(0, ((isMultiFrame == true) ? PREFRAME_MAX_SETCOUNT : wAllItemCount));
}

void KeyviaSettings2Widget::setCurrentSETValue(WORD start, WORD count)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETSET;
    message.data[0] = LOBYTE(targetArea);
    message.data[1] = HIBYTE(targetArea);
    message.data[2] = LOBYTE(start);
    message.data[3] = HIBYTE(start);
    message.data[4] = LOBYTE(count);
    message.data[5] = HIBYTE(count);
    message.data[6] = 0;
    message.data[7] = 0;

    if ((true == isMultiFrame))
    {
        if ((start == 0))
            message.reserve1 = 0x80;
        else if ((start + count >= wRowCount))
            message.reserve1 = 0x40;
        else
            message.reserve1 = 0x00;
    }
    else if ((false == isMultiFrame))
    {
        message.reserve1 = 0xC0;
    }

    float  value;

    if (start == 0)
    {
        memset(cfgStatus,0,wCfgItemCount*4);
        //memset(cfgStatus, groupwidget2->cfgData, wCfgItemCount*4);
        //18.04.12增加commonset行 i 由1开始
        for(int i = 0; i < groupwidget2->wGroupRowCount-1; i++)
        {

            if(NULL != groupwidget2->m_ModelprotectionGroup->item(i+1,2))
            {
//                if (0 ==((QComboBox*)(groupwidget2->protectionGroupTableWidget->cellWidget(i+1,2)))->currentIndex() )
//                {
//                    cfgStatus[i/8] &= ~(0x1 << (i%8));
//                }
//                else if (1 ==((QComboBox*)(groupwidget2->protectionGroupTableWidget->cellWidget(i+1,2)))->currentIndex())
//                {
//                    cfgStatus[i/8] |= (0x1 << (i%8));
//                }
            }
        }
        QByteArray cfgworddata((char*)cfgStatus, wCfgItemCount*4);
        message.data += cfgworddata;
        //        static BYTE l= 0;
        //        l++;
        //        message.data[8] = l;
        //        message.data[9] = 0x00;
        //        message.data[10] = 0x00;
        //        message.data[11] = 0x00;



        start += 1;
        for (int i = start; i < (count + 1 - wCfgItemCount); i++)
        {
            memcpy(&value, ((groupwidget2->pSETDatas->data())+ (4 * i)), 4);
            if(groupwidget2->bFunctionFrameOvercurrent1 || groupwidget2->bFunctionFrameOvercurrent2)
            {
                if(groupwidget2->bUseCustomize)
                {
                //用m记录的是列表的行号，j记录的是显示的setshowlist的号
                for(int j = 0; j < groupwidget2->setsshowlist.length();j++)
                {

                    if(groupwidget2->setsshowlist.at(j) == i)
                    {
                        //value = groupwidget2->protectionAttributeTableWidget->item(j,1)->text().toFloat();
                        if(j == 2)
                        {
                            if(groupwidget2->pCheckBoxAttrCustomizeEnable->isChecked())
                                value = 1;
                            else
                                value = 0;
                        }
                        else if(j == 3)
                        {
                            value = groupwidget2->pLineEditAttrCustomizeNumer->text().toFloat();
                        }
                        else if(j < 2)
                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();

                            //value = ((KeyviaLineEdit *)(groupwidget2->protectionAttributeTableWidget->cellWidget(j,1)))->text().toFloat();
                        else if( j >= 4)
                            value = groupwidget2->m_ModelAttributeT2Fixed->item(j-2,1)->text().toFloat();

                            //value = ((KeyviaLineEdit *)(groupwidget2->protectionAttributeTableWidget->cellWidget(j-2,1)))->text().toFloat();

                        break;
                    }
                }
                }
                else
                {
                    for(int j = 0; j < groupwidget2->setsshowFramelist.length();j++)
                    {


                        if(groupwidget2->setsshowFramelist.at(j) == i)
                        {
                            //value = groupwidget2->protectionAttributeTableWidget->item(j,1)->text().toFloat();
                            if(j < 2)
                                value = groupwidget2->m_ModelAttributeT2Fixed->item(j,1)->text().toFloat();

                                //value = ((KeyviaLineEdit *)(groupwidget2->protectionAttributeTable2FixedWidget->cellWidget(j,1)))->text().toFloat();
                            break;
                        }
                    }

                }
            }
            else
            {
                for(int j = 0; j < groupwidget2->setsshowlist.length();j++)
                {
                    if(groupwidget2->setsshowlist.at(j) == i)
                    {
                        value = groupwidget2->m_ModelAttributeT2Fixed->item(j,1)->text().toFloat();
                        //value = ((KeyviaLineEdit *)(groupwidget2->protectionAttributeTableWidget->cellWidget(j,1)))->text().toFloat();

                        break;
                    }
                }
            }
            message.data += dwordToByte(*(DWORD*)&value);
        }
    }
    else
    {
        start = start - wCfgItemCount + 1;
        for (int i = start; i < (start + count); i++)
        {
            memcpy(&value, ((groupwidget2->pSETDatas->data())+ (4 * i)), 4);
            if(groupwidget2->bFunctionFrameOvercurrent1 || groupwidget2->bFunctionFrameOvercurrent2)
            {
                if(groupwidget2->bUseCustomize)
                {
                //用m记录的是列表的行号，j记录的是显示的setshowlist的号
                for(int j = 0; j < groupwidget2->setsshowlist.length();j++)
                {

                    if(groupwidget2->setsshowlist.at(j) == i)
                    {
                        //value = groupwidget2->protectionAttributeTableWidget->item(j,1)->text().toFloat();
                        if(j == 2)
                        {
                            if(groupwidget2->pCheckBoxAttrCustomizeEnable->isChecked())
                                value = 1;
                            else
                                value = 0;
                        }
                        else if(j == 3)
                        {
                            value = groupwidget2->pLineEditAttrCustomizeNumer->text().toFloat();
                        }
                        else if(j < 2)
                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                            //value = ((KeyviaLineEdit *)(groupwidget2->protectionAttributeTableWidget->cellWidget(j,1)))->text().toFloat();
                        else if( j >= 4)
                            value = groupwidget2->m_ModelAttributeT->item(j-2,1)->text().toFloat();
                            //value = ((KeyviaLineEdit *)(groupwidget2->protectionAttributeTableWidget->cellWidget(j-2,1)))->text().toFloat();

                        break;
                    }
                }
                }
                else
                {
                    for(int j = 0; j < groupwidget2->setsshowFramelist.length();j++)
                    {


                        if(groupwidget2->setsshowFramelist.at(j) == i)
                        {
                            //value = groupwidget2->protectionAttributeTableWidget->item(j,1)->text().toFloat();
                            if(j < 2)
                                value = groupwidget2->m_ModelAttributeT2Fixed->item(j,1)->text().toFloat();
                                //value = ((KeyviaLineEdit *)(groupwidget2->protectionAttributeTable2FixedWidget->cellWidget(j,1)))->text().toFloat();
                            break;
                        }
                    }

                }
            }
            else
            {
                for(int j = 0; j < groupwidget2->setsshowlist.length();j++)
                {
                    if(groupwidget2->setsshowlist.at(j) == i)
                    {
                        //value = ((KeyviaLineEdit *)(groupwidget2->protectionAttributeTableWidget->cellWidget(j,1)))->text().toFloat();
                        value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();

                        break;
                    }
                }
            }
            message.data += dwordToByte(*(DWORD*)&value);

        }
    }
    emit sendSETMessage(message);
}
//拷贝定值
void KeyviaSettings2Widget::copySETAreas(BYTE source,BYTE targe_start,BYTE target_end)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_COPYSETAREA;
    message.data[0] = 0x3;//拷贝定值区的操作码为3
    message.data[1] = source;
    message.data[2] = targe_start;
    message.data[3] = target_end;

    emit sendSETMessage(message);
}
void KeyviaSettings2Widget::checkedBtnCopy()
{
    //    SaveForm *dlg = new SaveForm(this);
    //    dlg->show();
    //    //dlg->exec();
    //    //    connect(dlg,SIGNAL(copySignalSettingSlot(BYTE,BYTE,BYTE)),this,SLOT(SettingSlotcopySignal(BYTE,BYTE,BYTE)));
    //    //    connect(dlg,SIGNAL(dialogClosed()),this,SLOT(childWidgetClosed()));
    //    //    connect(dlg,SIGNAL(accepted()),this,SLOT(childWidgetClosed()));
    //    //    connect(dlg,SIGNAL(rejected()),this,SLOT(childWidgetClosed()));
    //    //    connect(dlg,SLOT(deleteLater()),this,SLOT(childWidgetClosed()));
    //    //connect(dlg,SIGNAL(()),this,SLOT(childWidgetClosed()));
    //    //(dlg,SIGNAL(accepted()),this,SLOT(childWidgetClosed()));

    //    //this->parentWidget()->setEnabled(false);
    //    //this->setEnabled(false);
    //    dlg->setEnabled(true);
    //    //dlg->setupCurrentAreaLineEdit(activeArea);
    //    //dlg->exec();


    KeyviaSettingCopyFrame *dlg  = new KeyviaSettingCopyFrame(this);
    dlg->setGeometry(40,200,300,150);
    dlg->show();
    dlg->setupCurrentAreaLineEdit(activeArea);
    //    KeyviaSettingCopyDialog *dlg = new KeyviaSettingCopyDialog(this);
    //    dlg->show();
    //dlg->exec();
    connect(dlg,SIGNAL(copySignalSettingSlot(BYTE,BYTE,BYTE)),this,SLOT(SettingSlotcopySignal(BYTE,BYTE,BYTE)));
    connect(dlg,SIGNAL(dialogClosed()),this,SLOT(childWidgetClosed()));
    //connect(dlg,SIGNAL(accepted()),this,SLOT(childWidgetClosed()));
    //connect(dlg,SIGNAL(rejected()),this,SLOT(childWidgetClosed()));
    //connect(dlg,SLOT(deleteLater()),this,SLOT(childWidgetClosed()));
    //connect(dlg,SIGNAL(()),this,SLOT(childWidgetClosed()));
    //(dlg,SIGNAL(accepted()),this,SLOT(childWidgetClosed()));


    //this->parentWidget()->setEnabled(false);

    setsCombBox->setEnabled(false);
    QTabWorkArea->setEnabled(false);
    pBtnCopy->setEnabled(false);
    pBtnSwitch->setEnabled(false);
    pBtnSave->setEnabled(false);
    pBtnRefresh->setEnabled(false);
    dlg->setEnabled(true);



    //dlg->setupCurrentAreaLineEdit(activeArea);
    //dlg->exec();

}
void KeyviaSettings2Widget::checkedBtnSwitch()
{
    //    SwitchKDialog *dlg = new SwitchKDialog(this);
    //    dlg->show();
    //    dlg->setupCurrentAreaLineEdit(activeArea);
    //    connect(dlg,SIGNAL(switchSignalSettingSlot(WORD)),this,SLOT(SettingSlotsetSiganl(WORD)));

    KeyviaSettingSwitchFrame *dlg  = new KeyviaSettingSwitchFrame(this);
    dlg->setGeometry(40,200,300,150);
    connect(dlg,SIGNAL(switchSignalSettingSlot(WORD)),this,SLOT(SettingSlotsetSiganl(WORD)));
    connect(dlg,SIGNAL(dialogClosed()),this,SLOT(childWidgetClosed()));
    dlg->show();

    dlg->setupCurrentAreaLineEdit(activeArea);

    setsCombBox->setEnabled(false);
    QTabWorkArea->setEnabled(false);
    pBtnCopy->setEnabled(false);
    pBtnSwitch->setEnabled(false);
    pBtnSave->setEnabled(false);
    pBtnRefresh->setEnabled(false);


    //dlg->exec();
}

void KeyviaSettings2Widget::targetAreaChanged(int area)
{
    targetArea = area;
    QTabWorkArea->setTabText(0,QString(tr("Group")) +QString::number(targetArea+1));
    getCurrentSETValue();
    //ADD CODE
}
void KeyviaSettings2Widget::SettingSlotcopySignal(BYTE from,BYTE start,BYTE end)
{
    copySETAreas(from,start,end);
}

void KeyviaSettings2Widget::SettingSlotsetSiganl(WORD area)
{
    setCurrentSETArea(area);
}
void KeyviaSettings2Widget::initWidgetData()
{
    if (isConnectedToService ==true)
    {
        getComSETValue();
        getActiveSETArea();
        //getCurrentSETValue();
    }
    else if (isConnectedToService ==false)
    {

        //NoteBox( tr("Note"), tr("Read data from Local"));
        {
            //m_SETDataList = pModuleObject->SETDataList;
            //moduleobject->analysisDataFile();
            //DisplayComLocalSetting();
        }
    }
}
void KeyviaSettings2Widget::childWidgetClosed()
{
    //this->parentWidget()->setEnabled(true);
    //this->parentWidget()->setEnabled(true);
    setsCombBox->setEnabled(true);
    QTabWorkArea->setEnabled(true);
    pBtnCopy->setEnabled(true);
    pBtnSwitch->setEnabled(true);
    pBtnSave->setEnabled(true);
    pBtnRefresh->setEnabled(true);
}

