#include "keyviasettings3widget.h"
#include "keyviatablewidget.h"
#include "QtWidgets"



MyTabItem3Widget::MyTabItem3Widget(QWidget *basicparent ,QWidget *parent)
{
    mybasicparent = basicparent;
    wFunctionNumber = -1;
    wCustomizeNumber = 16;
    skipNumber=255;
    bzonesChenged=false;
    wCustomizeNumberFromEnable=-1;
    wCustomizeNumberFromMPU=-1;
    bhidenZones1=false;
    bhidenZones2=false;
    bhidenZones3=false;
    bSkipRfreshEditableRows=false;
    bDisplaySettingByDefine=false;
    bShouldBeRestartForVLD=false;

    pSETDatas = NULL;
    setContentsMargins(0,0,0,0);
    QVBoxLayout *protectionVLayout = new QVBoxLayout();
    protectionVLayout->setContentsMargins(1,1,1,1);
    setLayout(protectionVLayout);

    protectionGroupBox = new QGroupBox(this);
    protectionGroupBox->setContentsMargins(0,0,0,0);
    protectionVLayout->addWidget(protectionGroupBox);
    protectionGroupBox->setTitle(tr("Function"));

    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        protectionGroupBox->setPalette(paWhite);
    }

    protectionGroupTableWidget = new QTableView(this);
#if defined(Q_OS_WIN)
    protectionGroupTableWidget->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif
    m_ModelprotectionGroup = new KeyviaCenterModel(this);
    protectionGroupTableWidget->setModel(m_ModelprotectionGroup);

    QVBoxLayout *protectionGroupTableVBox = new QVBoxLayout();
    protectionGroupTableVBox->setContentsMargins(1,0,1,0);
    protectionGroupBox->setLayout(protectionGroupTableVBox);
    protectionGroupTableVBox->addWidget(protectionGroupTableWidget);
    status_combobox = new KeyviaItemComboboxOFF_ON(mybasicparent);

    connect(status_combobox,SIGNAL(exitFromKeyviaItemComboboxOFF_ONSignal(int,int)),this,SLOT(exitFromKeyviaItemComboboxOFF_ONSlot(int,int)));

    //表基本属性
    protectionGroupTableWidget->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);

    protectionGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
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

    wConfigWordCount = moduleobject->m_T130_RelayDispTable.wConfigWordCount;

    wGroupRowCount = wConfigWordCount+1;
    WORD wGroupColCount = 3;

    m_ModelprotectionGroup->setRowCount(wGroupRowCount);
    m_ModelprotectionGroup->setColumnCount(wGroupColCount);
    QStringList headers;
    headers<<tr("No.") << tr("Function")<<tr("Status");
    m_ModelprotectionGroup->setHorizontalHeaderLabels(headers);


    protectionGroupTableWidget->setColumnWidth(0,50);
    protectionGroupTableWidget->setColumnWidth(1,290);
    protectionGroupTableWidget->setColumnWidth(2,50);
    m_ModelprotectionGroup->addAlignLeftColumn(1);

    protectionGroupTableWidget->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    protectionGroupTableWidget->setItemDelegateForColumn(2,status_combobox);


    protectionAttributeGroupBox = new QGroupBox(this);
    protectionVLayout->addWidget(protectionAttributeGroupBox);
    protectionAttributeGroupBox->setContentsMargins(0,1,0,1);
    protectionAttributeGroupBox->setTitle("");
    protectionAttributeGroupBox->setVisible(false);



    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        protectionAttributeGroupBox->setPalette(paWhite);
    }

    protectionAttributeTableWidget = new QTableView(this);
#if defined(Q_OS_WIN)
    protectionAttributeTableWidget->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif
    m_ModelAttributeT = new KeyviaCenterModel(this);
    protectionAttributeTableWidget->setModel(m_ModelAttributeT);
    edit_text_AttributeT_value = new class KeyviaItemCustomForGroupSetting(this);

    protectionAttributeTable2FixedWidget =  new QTableView(this);
    m_ModelAttributeT2Fixed = new KeyviaCenterModel(this);
    protectionAttributeTable2FixedWidget->setModel(m_ModelAttributeT2Fixed);

    QVBoxLayout *protectionAttributeTableVBox = new QVBoxLayout();
    protectionAttributeTableVBox->setContentsMargins(0,0,0,0);
    protectionAttributeGroupBox->setLayout(protectionAttributeTableVBox);

    protectionAttributeCustomizedHBox = new QHBoxLayout();
    pbtnProAttrCustomizedNumber = new QPushButton(this);

    pCheckBoxAttrCustomizeEnable = new QCheckBox(this);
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
    pCheckBoxAttrCustomizeEnable->setStyleSheet(clickStyle);
    pLabelAttrCustomizeNumber = new QLabel(this);
    pLineEditAttrCustomizeNumer = new KeyviaSpinBox(this);
    pLineEditAttrCustomizeNumer->setObjectName("spinbox");

    if(Screentype)
      pLineEditAttrCustomizeNumer->setButtonSymbols(QAbstractSpinBox::NoButtons);

    pLineEditAttrCustomizeNumer->installEventFilter((MainWindow *) pKeyviaMainWindow);
    pLineEditAttrCustomizeNumer->setFixedWidth(40);

    zonesUp=new QPushButton;
    zonesDown=new QPushButton;
    zonesUp->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconUp);
    zonesUp->setStyleSheet("border:none");
    zonesUp->setFixedSize(32,32);
    zonesUp->setIconSize(zonesUp->size());

    zonesDown->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconDown);
    zonesDown->setStyleSheet("border:none");
    zonesDown->setFixedSize(32,32);
    zonesDown->setIconSize(zonesDown->size());

    QVBoxLayout *zonesVlayout=new QVBoxLayout;
    zonesVlayout->addWidget(zonesUp);
    zonesVlayout->addWidget(zonesDown);


    pbtnProAttrCustomizedNumber->setText(tr("Enable"));
    pLabelAttrCustomizeNumber->setText(tr("Zones"));

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    pLabelAttrCustomizeNumber->setPalette(paWhite);
    pCheckBoxAttrCustomizeEnable->setText(tr("Customized"));
    protectionAttributeCustomizedHBox->addWidget(pCheckBoxAttrCustomizeEnable);
    protectionAttributeCustomizedHBox->addStretch();
    protectionAttributeCustomizedHBox->addWidget(pLabelAttrCustomizeNumber);
    protectionAttributeCustomizedHBox->addWidget(pLineEditAttrCustomizeNumer);
    protectionAttributeCustomizedHBox->addLayout(zonesVlayout);
    protectionAttributeCustomizedHBox->addWidget(pbtnProAttrCustomizedNumber);
    protectionAttributeCustomizedHBox->addStretch();
    protectionAttributeTableVBox->addLayout(protectionAttributeCustomizedHBox);



    protectionAttributeTableVBox->addWidget(protectionAttributeTableWidget);
    protectionAttributeTableVBox->addWidget(protectionAttributeTable2FixedWidget);

    QHBoxLayout *protectionAttributeBtnHBox = new QHBoxLayout();
    pbtnProAttrReturn = new QPushButton(this);

    pbtnProAttrReturn->setText(tr("Return"));
    pbtnProAttrReturn->setFixedHeight(40);
    protectionAttributeBtnHBox->addStretch();
    protectionAttributeBtnHBox->addWidget(pbtnProAttrReturn);
    protectionAttributeBtnHBox->addStretch();
    protectionAttributeTableVBox->addLayout(protectionAttributeBtnHBox);
#ifdef Q_OS_LINUX
    pbtnProAttrCustomizedNumber->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    zonesUp->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    zonesDown->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pbtnProAttrReturn->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pbtnProAttrCustomizedNumber->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    zonesUp->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    zonesDown->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pbtnProAttrReturn->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    protectionAttributeTableWidget->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);
    protectionAttributeTableWidget->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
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
    protectionAttributeTableWidget->setItemDelegateForColumn(1,edit_text_AttributeT_value);
    m_ModelAttributeT->setColumnCount(6);
    m_ModelAttributeT->setRowCount(0);

    QStringList headers2;
    headers2<<tr("Settings")<<tr("Value")<<tr("Limits");
    m_ModelAttributeT->setHorizontalHeaderLabels(headers2);

    protectionAttributeTableWidget->setColumnWidth(0,200);
    protectionAttributeTableWidget->setColumnWidth(1,100);
    protectionAttributeTableWidget->setColumnWidth(2,100);
    protectionAttributeTableWidget->hideColumn(3);
    protectionAttributeTableWidget->hideColumn(4);
    protectionAttributeTableWidget->hideColumn(5);


    m_ModelAttributeT->addAlignLeftColumn(0);

    protectionAttributeTable2FixedWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    protectionAttributeTable2FixedWidget->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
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
    m_ModelAttributeT2Fixed->addAlignLeftColumn(0);
    connect(pCheckBoxAttrCustomizeEnable,SIGNAL(stateChanged(int)),this,SLOT(CheckBoxAttrCustomizeChanged()));
    connect(pbtnProAttrCustomizedNumber,SIGNAL(clicked()),this,SLOT(customizeChange()));

    connect(pbtnProAttrReturn,SIGNAL(clicked()),this,SLOT(return2ProtectGroup()));

    connect(this,SIGNAL(on_pBtnReturn_signal_clicked()),(KeyviaSettings3Widget*)parent,SLOT(savePBtnClicked()));

    connect(protectionAttributeTableWidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellAttributeTableCurrentChanged(QModelIndex,QModelIndex)));
    connect(protectionAttributeTableWidget,SIGNAL(clicked(QModelIndex)),this,SLOT(cellAttributeTableRowClicked(QModelIndex)));
    connect(protectionAttributeTable2FixedWidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellAttributeTable2FixedCurrentChanged(QModelIndex,QModelIndex)));
    connect(protectionAttributeTable2FixedWidget,SIGNAL(clicked(QModelIndex)),this,SLOT(cellAttributeTable2FixedRowClicked(QModelIndex)));

    connect(zonesUp,SIGNAL(clicked()),this,SLOT(zonesUpClicked()));
    connect(zonesDown,SIGNAL(clicked()),this,SLOT(zonesDownClicked()));
    pLabelAttrCustomizeNumber->setVisible(false);
    pLineEditAttrCustomizeNumer->setVisible(false);
    pbtnProAttrCustomizedNumber->setVisible(false);
    zonesUp->setVisible(true);
    zonesDown->setVisible(true);

    zonesUp->setFocusPolicy(Qt::ClickFocus);
    zonesDown->setFocusPolicy(Qt::ClickFocus);

    protectionAttributeTableWidget->setVisible(true);
    protectionAttributeTable2FixedWidget->setVisible(false);

    bFunctionFrameOvercurrent1 = false;
    bFunctionFrameOvercurrent2 = false;
    bFunctionFrameOvercurrent3 = false;

    bFocusInGroupTable                = false;
    bFocusInprotectionAttributeTable = false;
    bFocusInprotectionAttributeTable2 = false;
    zoneEnableLine=65535;
    ActionModeLine=65535;

    pLineEditAttrCustomizeNumer->setRange(0,9999);

    this->setTabOrder(protectionAttributeTableWidget,pLineEditAttrCustomizeNumer);
    this->setTabOrder(pLineEditAttrCustomizeNumer,pbtnProAttrCustomizedNumber);
    this->setTabOrder(pbtnProAttrCustomizedNumber,pbtnProAttrReturn);
    protectionGroupTableWidget->installEventFilter(this);
    protectionAttributeTableWidget->installEventFilter(this);
    protectionAttributeTable2FixedWidget->installEventFilter(this);

    connect(this,SIGNAL(zoneEnableSignal()),this,SLOT(zoneEnableSlot()));
    connect(this,SIGNAL(ActionModeSignal()),this,SLOT(ActionModeSlot()));

    zoneSet=new KeyviaSettingZoneWidget(protectionAttributeTableWidget);
    zoneSet->move(50,100);
    zoneSet->hide();
    connect(zoneSet,SIGNAL(SavePressedSignal(long long)),this,SLOT(zoneEnableSaveSlot(long long)));

    connect(this,SIGNAL(hideProtectionGroupTableSignal()),zoneSet,SLOT(buttonCancelPressed()));


    ActionMode=new KeyviaSettingActionModeLineWidget(protectionAttributeTableWidget);
    ActionMode->move(50,100);
    ActionMode->hide();
    connect(ActionMode,SIGNAL(SavePressedSignal(long long)),this,SLOT(ActionModeSaveSlot(long long)));
    connect(this,SIGNAL(hideProtectionGroupTableSignal()),ActionMode,SLOT(buttonCancelPressed()));


    connect(pNumWidget,SIGNAL(frmNumIsClosed()),this,SLOT(exitFromFrmNum()));

}
void  MyTabItem3Widget::exitFromKeyviaItemComboboxOFF_ONSlot(int row,int column)
{

    //跳转到下一个焦点，然后跳转回来，否则键盘操作时候会出问题
    focusNextChild();
    if((row-1)<0)
        return;

    if(((row-1)<bCfgDataFromList.length())&&(NULL!=m_ModelprotectionGroup->item(row,column)))
    {
        if(m_ModelprotectionGroup->item(row,column)->text()!=bCfgDataFromList.at(row-1))
            m_ModelprotectionGroup->addMarkLine(row,column);
        else
            m_ModelprotectionGroup->clearMarkLine(row,column);
    }
    //跳转到上一个焦点
    focusPreviousChild();

}

void  MyTabItem3Widget::itemChanged(int row,int column)
{
    //记录当前的行列
    iLastRowHasBeenChanged=row;
    iLastColumnHasBeenChanged=column;
}
void  MyTabItem3Widget::exitFromFrmNum()
{

    //退出段号框以后，处理列表
    if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
    {
    if(pLineEditAttrCustomizeNumer->value()>15)
        pLineEditAttrCustomizeNumer->setValue(15);
    }
    else
    {
        if(pLineEditAttrCustomizeNumer->value()>14)
            pLineEditAttrCustomizeNumer->setValue(14);
    }

    if(pLineEditAttrCustomizeNumer->value()<1)
        pLineEditAttrCustomizeNumer->setValue(1);


    focusNextChild();
    //标记更改
    markChangedLine();


    if(!isdcp3vld)
        return;

    if(protectionAttributeTableWidget->isVisible())
    {
        if(wFunctionNumber==1)
        {
           if(protectionAttributeTableWidget->currentIndex().row()==0)
           {
               //操作VLD子页面的第一行后，处理一下列表
              refreshAttributePageForVld();
              markChangedLine();
           }

           bSkipRfreshEditableRows=false;
        }

    }
}

void  MyTabItem3Widget::zoneEnableSlot()
{
    //段号显示的槽函数
    zoneSet->show();
}

void  MyTabItem3Widget::zoneEnableSaveSlot(long long zoneData)
{
    //段号设置完以后处理列表
    if(bFunctionFrameOvercurrent1||bFunctionFrameOvercurrent2)
    {
        if(zoneEnableLine<m_ModelAttributeT->rowCount())
        {

           showAttributeTableWidgetData();

           m_ModelAttributeT->item(zoneEnableLine,1)->setText(QString::number(zoneData));

           zoneEnableRefreshSlot();

        }
    }
}

void  MyTabItem3Widget::zoneEnableRefreshSlot()
{

    int zoneData;

    if(zoneEnableLine==65535)
        return;

    //获取段信息
    if(zoneEnableLine<m_ModelAttributeT->rowCount())
       zoneData= m_ModelAttributeT->item(zoneEnableLine,1)->text().toLongLong();
    else
        return;


    int rowCount=m_ModelAttributeT->rowCount();

    if(rowCount<=0)
        return;

    //处理列表，隐藏用不到的段条目
    for(int i=14;i>=0;i--)
    {
        if(((zoneData>>i)&0x1)==0)
        {
            //三态配置字有错位
            if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
            {
                m_ModelAttributeT->removeRow(rowCount-28-3+2*i);
                m_ModelAttributeT->removeRow(rowCount-28-3+2*i);

                setsshowlist.removeAt(rowCount-28-3+2*i);
                setsshowlist.removeAt(rowCount-28-3+2*i);
            }
            else
            {
                m_ModelAttributeT->removeRow(rowCount-28-2+2*i);
                m_ModelAttributeT->removeRow(rowCount-28-2+2*i);

                setsshowlist.removeAt(rowCount-28-2+2*i);
                setsshowlist.removeAt(rowCount-28-2+2*i);
            }
        }
    }




}
//V1 118以后，显示触摸选择段启用页面，这个是此功能的槽函数
void  MyTabItem3Widget::ActionModeSlot()
{

//    if(ActionModeLine<m_ModelAttributeT->rowCount())
//    {
//        long long zoneData=m_ModelAttributeT->item(ActionModeLine,1)->text().toLongLong();
//        QString infoText=tr("Enable")+":";

//        for(int i=0;i<15;i++)
//        {
//            if(((zoneData>>i)&0x1)==1)
//            {
//                infoText.append(QString("%1").arg(i,2,10,QLatin1Char('0'))+",");
//            }
//        }

//        showInfo(infoText);
//    }

    ActionMode->show();
}
//V1 118以后，显示触摸选择段后，传数据到列表对应条目
void  MyTabItem3Widget::ActionModeSaveSlot(long long zoneData)
{
    if(bFunctionFrameOvercurrent1||bFunctionFrameOvercurrent2)
    {
        if(ActionModeLine<m_ModelAttributeT->rowCount())
        {
           m_ModelAttributeT->item(ActionModeLine,1)->setText(QString::number(zoneData));
        }
    }

//    QString infoText=tr("Enable")+":";

//    for(int i=0;i<15;i++)
//    {
//        if(((zoneData>>i)&0x1)==1)
//        {
//            infoText.append(QString("%1").arg(i,2,10,QLatin1Char('0'))+",");
//        }
//    }

//    showInfo(infoText);
}
//段--上--按键槽函数
void  MyTabItem3Widget::zonesUpClicked()
{
    //VLD是15个段
    if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        pLineEditAttrCustomizeNumer->setValue( (pLineEditAttrCustomizeNumer->value() + 15)%15+1);
    else
        pLineEditAttrCustomizeNumer->setValue( (pLineEditAttrCustomizeNumer->value() + 14)%14+1);
}
//段--下--按键槽函数
void  MyTabItem3Widget::zonesDownClicked()
{
    //VLD是15个段
    if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        pLineEditAttrCustomizeNumer->setValue( (pLineEditAttrCustomizeNumer->value()+ 15- 2)%15 +1);
    else
        pLineEditAttrCustomizeNumer->setValue( (pLineEditAttrCustomizeNumer->value()+ 14- 2)%14 +1);
}
void  MyTabItem3Widget::setpRotectionAttributeTableFocus()
{

    if(protectionAttributeTableWidget->currentIndex().row()==-1)
    {

        QModelIndex s;
        s = protectionAttributeTableWidget->model()->index(0,0,QModelIndex());
        protectionAttributeTableWidget->setCurrentIndex(s);
    }
    else
    {
        protectionAttributeTableWidget->setCurrentIndex(protectionAttributeTableWidget->currentIndex());
        protectionAttributeTableWidget->selectRow(protectionAttributeTableWidget->currentIndex().row());
    }

}
bool MyTabItem3Widget::eventFilter(QObject *obj, QEvent *event)
{

    //过滤器，主要用来处理焦点位置，
    
    
    if(obj==m_ModelAttributeT)
    {

    }
    if(obj == protectionAttributeTableWidget)
    {
        if(event->type() == QEvent::Hide)
            emit hideProtectionGroupTableSignal();
    }
    if((obj == protectionGroupTableWidget)&&(protectionGroupTableWidget->isVisible()))
    {

        if(event->type() == QEvent::FocusIn)
        {
            bFocusInGroupTable=true;
        }

        if(event->type() == QEvent::FocusOut)
        {
            protectionGroupTableWidget->clearSelection();
        }
        if(event->type() == QEvent::KeyRelease)
        {
            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);

            if(key_event->key() == Qt::Key_Tab)
            {
                if(protectionGroupTableWidget->hasFocus())
                {
                    if(bFocusInGroupTable)
                    {
                        bFocusInGroupTable=false;
                        QModelIndex s;
                        s = m_ModelprotectionGroup->index(0,1,QModelIndex());
                        protectionGroupTableWidget->setCurrentIndex(s);
                        protectionGroupTableWidget->selectRow(protectionGroupTableWidget->currentIndex().row());
                        return true;
                    }else
                    {
                        bFocusInGroupTable=false;
                        protectionGroupTableWidget->clearSelection();
                        focusNextChild();
                        return true;
                    }
                    return true;
                }

            }
        }

    }

    else if((obj == protectionAttributeTableWidget)&&(protectionAttributeTableWidget->isVisible()))
    {



        if((event->type() == QEvent::FocusIn))
        {
            bFocusInprotectionAttributeTable=true;

            QTimer::singleShot(200,this,SLOT(setpRotectionAttributeTableFocus()));

        }

        if(event->type() == QEvent::FocusOut)
        {
            protectionAttributeTableWidget->clearSelection();

        }
        if(event->type() == QEvent::KeyPress)
        {

            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);
            if(key_event->key() == Qt::Key_Tab)
            {

                if(protectionAttributeTableWidget->hasFocus())
                {

                    bFocusInprotectionAttributeTable=false;
                    protectionAttributeTableWidget->clearSelection();
                    focusNextChild();
                    return true;
                }
                return true;


            }
        }

    }

    else if((obj == protectionAttributeTable2FixedWidget)&&(protectionAttributeTable2FixedWidget->isVisible()))
    {
      if(event->type() == QEvent::FocusIn)
        {
            bFocusInprotectionAttributeTable2=true;
        }

        if(event->type() == QEvent::FocusOut)
        {
            protectionAttributeTable2FixedWidget->clearSelection();
        }
        if(event->type() == QEvent::KeyRelease)
        {
            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);
            if(key_event->key() == Qt::Key_Tab)
            {
                if(protectionAttributeTable2FixedWidget->hasFocus())
                {
                    if(bFocusInprotectionAttributeTable2)
                    {
                        bFocusInprotectionAttributeTable2=false;
                        QModelIndex s;
                        s = m_ModelAttributeT2Fixed->index(0,0,QModelIndex());
                        protectionAttributeTable2FixedWidget->setCurrentIndex(s);
                        protectionAttributeTable2FixedWidget->selectRow(protectionAttributeTable2FixedWidget->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInprotectionAttributeTable2=false;
                        protectionAttributeTable2FixedWidget->clearSelection();
                        focusNextChild();
                        return true;
                    }
                    return true;
                }

            }
        }

    }

        return QWidget::eventFilter(obj,event);

}
//根据收到的cfgword设置投退
void  MyTabItem3Widget::loadCfg(BYTE *data, int count)
{
    //拷贝数据
    memcpy(cfgData, data, 4*count);
    wCfgCount = count;
    QModelIndex s;
    //从数据中导出到界面
    bCfgDataFromList.clear();
    m_ModelprotectionGroup->clearMarkLine();
    for(int i = 0 ; i < wConfigWordCount ; i++)
    {
        s = m_ModelprotectionGroup->index(i+1,2,QModelIndex());
        ((((cfgData[i/8])>>(i%8)) &0x01) == 0x01 )?m_ModelprotectionGroup->setData(s,tr("ON")):m_ModelprotectionGroup->setData(s,tr("OFF"));
        bCfgDataFromList.append(m_ModelprotectionGroup->item(i+1,2)->text());
    }
}
void  MyTabItem3Widget::loadCfg(float *data, int count,int type)
{

    if(type!=TYPE_NEW_CFG_VERSION)
        return;

    float  cfgStatusNew[128];

    memcpy(cfgStatusNew,data,sizeof(cfgStatusNew));


    wCfgCount = count;
    QModelIndex s;
    //从数据中导出到界面
    bCfgDataFromList.clear();
    m_ModelprotectionGroup->clearMarkLine();
    for(int i = 0 ; i < wConfigWordCount ; i++)
    {
        if(i>=128)
            continue;

        if(i>m_ModelprotectionGroup->rowCount()-1)
            continue;

        s = m_ModelprotectionGroup->index(i+1,2,QModelIndex());


        if(cfgStatusNew[i]==0)
            m_ModelprotectionGroup->setData(s,tr("OFF"));
        else if(cfgStatusNew[i]==1)
            m_ModelprotectionGroup->setData(s,tr("ON"));
        else if(cfgStatusNew[i]==2)
            m_ModelprotectionGroup->setData(s,tr("Test"));

        bCfgDataFromList.append(m_ModelprotectionGroup->item(i+1,2)->text());
    }
}




//导入定值数据
void  MyTabItem3Widget::loadSettingDatas(QByteArray *data)
{
    pSETDatas = data;

    //如果显示的是详细定值栏，更新数据
    if(protectionAttributeGroupBox->isVisible())
    {
        showAttributeTableWidgetData();
        refreshAttributePageForVld();

        m_ModelAttributeT->clearMarkLine();

    }
}

void  MyTabItem3Widget::loadSettingDatas(QByteArray *data,int type)
{

    if(TYPE_NEW_CFG_VERSION!=type)
        return;

    pSETDatas = data;

    //如果显示的是详细定值栏，更新数据
    if(protectionAttributeGroupBox->isVisible())
    {
        showAttributeTableWidgetData();

        refreshAttributePageForVld();

        m_ModelAttributeT->clearMarkLine();

    }
}

void  MyTabItem3Widget::initDatas()
{
}
void  MyTabItem3Widget::initProtectGroupTableData()
{
    //初始化数据
    memset(cfgData, 0, 12);
    T130_CFG_Disp cfgDisp;
    QList<T130_CFG_Disp> *list = &(moduleobject->KF130_configWordList);
    QListIterator<T130_CFG_Disp> i(*list);

    wFunctionFrameOvercurrent1 = 65535;
    wFunctionFrameOvercurrent2 = 65535;
    wFunctionFrameOvercurrent3 = 65535;
    int n = 0;
    QModelIndex s;
    s = m_ModelprotectionGroup->index(n,0,QModelIndex());
    m_ModelprotectionGroup->setData(s,n+1);
    m_ModelprotectionGroup->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);


    s = m_ModelprotectionGroup->index(n,1,QModelIndex());
    m_ModelprotectionGroup->setData(s,tr("Common Set"));
    m_ModelprotectionGroup->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

    s = m_ModelprotectionGroup->index(n,2,QModelIndex());
    m_ModelprotectionGroup->setData(s,"");
    m_ModelprotectionGroup->item(n,2)->setFlags(Qt::ItemIsEnabled);

    protectionGroupTableWidget->setRowHeight(n,40);

    n++;
    while(i.hasNext())
    {
        cfgDisp = i.next();
        //添加列序号
        s = m_ModelprotectionGroup->index(n,0,QModelIndex());
        m_ModelprotectionGroup->setData(s,n+1);

        QString str;
        QString strEng;

        bool ok=false;

      //  qDebug()<<"str 1"<<moduleobject->m_TNameConfTable.wAICount;

        if(moduleobject->m_TNameConfTable.wAICount!=0)
        {
            str = moduleobject->GetAIName(n-1,&ok);


           // qDebug()<<"str 1"<<str;
        }

        if(ok == false)
        {
            if ((g_dbTranslator.m_bIsDBTransOk == true)&&(g_dbTranslator.GetSetCount()==moduleobject->GetSetCount()))
            {
                str=QString::fromUtf8(g_dbTranslator.GetCFGTr(n-1));

               // qDebug()<<"str 2"<<str;
            }
            else
            {  
                str=GetCorrectUnicode(QByteArray(cfgDisp.strCHName)).mid(0,MAX_NAME_LEN);

                //qDebug()<<"str 3"<<str;
            }
        }

        strEng = GetCorrectUnicode(QByteArray(cfgDisp.strCHName)).mid(0,MAX_NAME_LEN);
        //记录下框架1和2的在下拉列表中的位置

        if(QString("Touch Voltage Supervision 1")  == strEng)
        {
            wFunctionFrameOvercurrent1 = n;
        }
        else if(QString("Touch Voltage Supervision 2")  == strEng)
            wFunctionFrameOvercurrent2 = n;

        if(isdcp3vld)
        {
           if(QString("U Protection")  == strEng)
           {
               wFunctionFrameOvercurrent3 = n;
           }
        }
        s = m_ModelprotectionGroup->index(n,1,QModelIndex());
        m_ModelprotectionGroup->setData(s,str);
        m_ModelprotectionGroup->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelprotectionGroup->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        s = m_ModelprotectionGroup->index(n,2,QModelIndex());

        m_ModelprotectionGroup->setData(s,"",Qt::UserRole);

        if((n<63)&&(n>0))
        {
           if(0==(((BYTE)(llredaysetting>>(n-1)))&0x01))
            {
              m_ModelprotectionGroup->item(n,2)->setEnabled(false);
              if(wFunctionFrameOvercurrent1!=65535)
                 bhidenZones1=true;
              if(wFunctionFrameOvercurrent2!=65535)
                 bhidenZones2=true;
              if(wFunctionFrameOvercurrent3!=65535)
                 bhidenZones3=true;
            }

        }
        protectionGroupTableWidget->setRowHeight(n,40);

        n++;
    }

    connect(protectionGroupTableWidget,SIGNAL(clicked(QModelIndex)),this,SLOT(cellWidgetLabelClicked(QModelIndex)));
    connect(protectionGroupTableWidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellWidgetLabelCurrentChanged(QModelIndex,QModelIndex)));



}
void  MyTabItem3Widget::showAttributeTableWidgetData(bool bOnLine)
{
    skipNumber=255;

    protectionAttributeGroupBox->setVisible(true);
    protectionGroupTableWidget->setVisible(false);
    protectionGroupBox->setVisible(false);

    pLineEditAttrCustomizeNumer->setValue(wCustomizeNumber);
    //清空列表
    int iLen = m_ModelAttributeT->rowCount();
    for(int i=0;i<iLen;i++)
    {
        m_ModelAttributeT->removeRow(0);
    }
    int row = wFunctionNumber;

    if(row < 0)
        return;

    if(NULL != m_ModelprotectionGroup->item(row,1))
    {

        protectionAttributeGroupBox->setTitle(m_ModelprotectionGroup->item(row,1)->text());

    }
    else protectionAttributeGroupBox->setTitle(tr("Detail"));
    //下边几行是版本控制，最小mpu版本是v1.118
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

    /*这里判断详细页面的类型  wFunctionFrameOvercurrent1   Touch Voltage Supervision 1
    *                     wFunctionFrameOvercurrent2   Touch Voltage Supervision 2
    *                     wFunctionFrameOvercurrent3   仅DCP3-VLD U Protection
    *判断完类型以后，显示对应的页面，有两类，一类是protectionAttributeTableWidget (正在使用)
    *                                 一类是protectionAttributeTableWidget2 (不再使用，为了兼容性，代码保留)
    */


    if(row == wFunctionFrameOvercurrent1)
    {
        bFunctionFrameOvercurrent1 =  true;
        bFunctionFrameOvercurrent2 =  false;
        bFunctionFrameOvercurrent3 =  false;

        protectionAttributeTableWidget->setVisible(true);
        protectionAttributeTable2FixedWidget->setVisible(false);

        pCheckBoxAttrCustomizeEnable->setVisible(false);

        //v1 118以前区段好是独立显示和输入的，后来改成了用每个区段可单独开闭
        if(!enable)
        {
            pbtnProAttrCustomizedNumber->setVisible(true);
            pLabelAttrCustomizeNumber->setVisible(true);
            pLineEditAttrCustomizeNumer->setVisible(true);
            zonesUp->setVisible(true);
            zonesDown->setVisible(true);
        }
        else
        {
            pbtnProAttrCustomizedNumber->setVisible(false);
            pLabelAttrCustomizeNumber->setVisible(false);
            pLineEditAttrCustomizeNumer->setVisible(false);
            zonesUp->setVisible(false);
            zonesDown->setVisible(false);
        }
    }
    else if(row == wFunctionFrameOvercurrent2)
    {
        bFunctionFrameOvercurrent1 =  false;
        bFunctionFrameOvercurrent2 =  true;
        bFunctionFrameOvercurrent3 =  false;

        protectionAttributeTableWidget->setVisible(true);
        protectionAttributeTable2FixedWidget->setVisible(false);

        pCheckBoxAttrCustomizeEnable->setVisible(false);
        if(!enable)
        {
            pbtnProAttrCustomizedNumber->setVisible(true);
            pLabelAttrCustomizeNumber->setVisible(true);
            pLineEditAttrCustomizeNumer->setVisible(true);
            zonesUp->setVisible(true);
            zonesDown->setVisible(true);
        }
        else
        {
            pbtnProAttrCustomizedNumber->setVisible(false);
            pLabelAttrCustomizeNumber->setVisible(false);
            pLineEditAttrCustomizeNumer->setVisible(false);
            zonesUp->setVisible(false);
            zonesDown->setVisible(false);
        }

    }
    else if(row == wFunctionFrameOvercurrent3)
    {
        bFunctionFrameOvercurrent1 =  false;
        bFunctionFrameOvercurrent2 =  false;
        bFunctionFrameOvercurrent3 =  true;

        protectionAttributeTableWidget->setVisible(true);
        protectionAttributeTable2FixedWidget->setVisible(false);

        pCheckBoxAttrCustomizeEnable->setVisible(false);
        pbtnProAttrCustomizedNumber->setVisible(true);
        pLabelAttrCustomizeNumber->setVisible(true);
        pLineEditAttrCustomizeNumer->setVisible(true);
        zonesUp->setVisible(true);
        zonesDown->setVisible(true);

    }
    else
    {
        bFunctionFrameOvercurrent1 = false;
        bFunctionFrameOvercurrent2 = false;
        bFunctionFrameOvercurrent3 =  false;
        pCheckBoxAttrCustomizeEnable->setVisible(false);

        protectionAttributeTableWidget->setVisible(true);
        protectionAttributeTable2FixedWidget->setVisible(false);

        pbtnProAttrCustomizedNumber->setVisible(false);
        pCheckBoxAttrCustomizeEnable->setVisible(false);
        pLabelAttrCustomizeNumber->setVisible(false);
        pLineEditAttrCustomizeNumer->setVisible(false);
        zonesUp->setVisible(false);
        zonesDown->setVisible(false);
    }

    //页面类型选择完毕后，开始构建列表内容
    T130_SET_Disp setDisp;
    QList<T130_SET_Disp> *setlist = &(moduleobject->KF130_SETList);
    int n = 0;

    int settingNumber=0;

    if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
        settingNumber = -1;//记录在定值的位置




    int functionNumber = row-1; //function的位置

    //这两个列表记录的是当前页面每一行存储的定值号
    //一开始只有setsshowFramelist，后来为了记录隐藏项目新增了setsshowlist，再后来这两个内容记载了同样的东西，为了兼容性没删除其中一个
    //后续修改需要注意两个列表要同时操作
    setsshowlist.clear();
    setsshowFramelist.clear();

    int i = wCfgCount;//开始为配置字，剔除配置字个数//记录KF130_SETList中位置

    //适配三态配置字用的，因为三态配置字取消了头四个字节的配置字信息，定值是float的，每个定值占用4个字节
    //最后的结果是三态配置字需要从0开始计数，二态配置字需要从1开始计数
    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        i=0;

    int length = setlist->length();

    //从moduleobject->KF130_SETList列表里面搜索需要显示的内容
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
            if(setDisp.wCFG<16)//防止溢出，出过问题
            {
                for(int m = 0 ; m  < setDisp.wCFG ;m++)
                {
                    if(setDisp.byCfgList[m] == functionNumber)
                        isincfg = true;
                }
            }
            if(!isincfg) continue;
        }

        //这句的意思是，最后记录配置字的定值，需要跳过去
        if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
           if(i>(moduleobject->KF130_SETList.length()-moduleobject->m_T130_RelayDispTable.wConfigWordCount))
              continue;

        //下边适配VLD
        if((isdcp3vld)&&(bFunctionFrameOvercurrent3))
        {
            if(setsshowFramelist.length()<2)
            {
                setsshowFramelist.append(settingNumber);
            }
            //iDisplayTypeForVLDxml有两类，一类等于2，表示从区段输入框获取段数
            //                            一类等于3，意思是从列表获取段数
            //
            else if(iDisplayTypeForVLDxml==2)
            {
                //改成三态配置字以后，段数也改成了15段，版本控制纯属巧合
                if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
                {
                    //过滤掉不需要显示的条目
                    if(((settingNumber)>=5)&&((settingNumber)<5+15))
                        continue;

                    if(((settingNumber)>=5+15+wCustomizeNumber)&&((settingNumber)<5+15+15))
                        continue;

                    if(((settingNumber)>=5+15+15+wCustomizeNumber)&&((settingNumber)<5+15+15+15))
                        continue;

                }
                else
                {

                    if(((settingNumber)>=5)&&((settingNumber)<5+14))
                        continue;

                    if(((settingNumber)>=14+5+wCustomizeNumber)&&((settingNumber)<5+14+14))
                        continue;

                    if(((settingNumber+9)%14) >= wCustomizeNumber)
                        continue;

                }
                //记录当前页面每一行的定值号
                setsshowFramelist.append(settingNumber);

            }
            else if(iDisplayTypeForVLDxml==3)
            {

                if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
                {
                    if(((settingNumber)>=5+wCustomizeNumber)&&((settingNumber)<5+15))
                        continue;

                    if(((settingNumber)>=5+15)&&((settingNumber)<5+15+15))
                        continue;

                    if(((settingNumber)>=5+15+15+wCustomizeNumber)&&((settingNumber)<5+15+15+15))
                        continue;
                }
                else
                {
                    if(((settingNumber)>=5+wCustomizeNumber)&&((settingNumber)<5+14))
                        continue;

                    if(((settingNumber)>=14+5)&&((settingNumber)<5+14+14))
                        continue;

                    if(((settingNumber+9)%14) >= wCustomizeNumber)
                        continue;
                }
                setsshowFramelist.append(settingNumber);
            }
            //下边这两句的意思是过滤掉不需要显示的条目
            else if((((settingNumber+9)%14) >= wCustomizeNumber)&&((moduleobject->GetVersion())<=MIN_SETTING_CFG_VERSION))
                continue;
            else if((((settingNumber+9)%15) >= wCustomizeNumber)&&((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION))
                continue;

        }
        else if(bFunctionFrameOvercurrent1|| bFunctionFrameOvercurrent2)
        {
            if(setsshowFramelist.length()  <= 3)
                setsshowFramelist.append(settingNumber);
            if(m_ModelAttributeT->rowCount() >= (3 +2 *wCustomizeNumber))
            {
                break;
            }
        }
        //另一个列表也需要同步记录
          setsshowlist.append(settingNumber);

        //记录完定值号后，进行翻译
        QString str1;
        if( (g_dbTranslator.m_bIsDBTransOk == true)&&(g_dbTranslator.GetSetCount()==moduleobject->GetSetCount()))
        {
            //新的三态配置字需要处理一下定值号，防止错位
            if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
               str1=QString::fromUtf8(g_dbTranslator.GetSetTr(settingNumber));
            else
               str1=QString::fromUtf8(g_dbTranslator.GetSetTr(settingNumber));
        }
        else
        {
            str1=GetCorrectUnicode(QByteArray(setDisp.strCHName));
        }
       //判断页面上是否显示段数输入框
        if(bFunctionFrameOvercurrent1||bFunctionFrameOvercurrent2||bFunctionFrameOvercurrent3)
        {

            if(((wFunctionFrameOvercurrent1!=65535)&&bhidenZones1)
                    ||((wFunctionFrameOvercurrent2!=65535)&&bhidenZones2)
                    ||((wFunctionFrameOvercurrent3!=65535)&&bhidenZones3))
            {
               pLineEditAttrCustomizeNumer->setEnabled(false);
               zonesUp->setEnabled(false);
               zonesDown->setEnabled(false);
               pbtnProAttrCustomizedNumber->setEnabled(false);
            }

            QString strEng = GetCorrectUnicode(QByteArray(setDisp.strCHName)).mid(0,MAX_NAME_LEN);

            //这句话不清楚干什么的
            if(QString("Warn Value") == strEng)
            {


            }
            //这句话的意思是判断列表里面的条目是不是Zone Number，然后把值赋值给段数输入
            else if(QString("Zone Number") == strEng)
            {
                wFFOCustomNumber = settingNumber;
                //默认bOnLine==true，选择段数输入框的数据来源
                if(bOnLine)
                {
                    if(NULL != pSETDatas )
                    {
                        float fValue;
                        if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
                           memcpy(&fValue, (pSETDatas->data()+ (4 * (settingNumber+2))), 4);
                        else
                           memcpy(&fValue, (pSETDatas->data()+ (4 * (settingNumber))), 4);
                        wCustomizeNumber = fValue;
                        wCustomizeNumberFromMPU= wCustomizeNumber;
                        wCustomizeNumberFromEnable= wCustomizeNumber;
                    }
                    pLineEditAttrCustomizeNumer->setValue(wCustomizeNumber);
                }
                else
                {
                    if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
                    {
                    if(pLineEditAttrCustomizeNumer->value()>15)
                        pLineEditAttrCustomizeNumer->setValue(15);
                    }
                    else
                    {
                        if(pLineEditAttrCustomizeNumer->value()>14)
                            pLineEditAttrCustomizeNumer->setValue(14);
                    }

                    if(pLineEditAttrCustomizeNumer->value()<1)
                        pLineEditAttrCustomizeNumer->setValue(1);

                    wCustomizeNumber = pLineEditAttrCustomizeNumer->value();
                }
                skipNumber=n;
                continue;
            }
            //用来记录列表中段数所在行号
            else if(QString("Zone Enable") == strEng)
            {
                zoneEnableLine=n;
            }
            //用来记录列表中分段号位置
            else if(QString("Action Mode(0:TR/1:AR)") == strEng)
            {
                ActionModeLine=n;
            }

        }


        m_ModelAttributeT->insertRow(n);
        s = m_ModelAttributeT->index(n,0,QModelIndex());

        //把名称填到列表中
        m_ModelAttributeT->setData(s,str1);
        QString str;
        if(NULL != pSETDatas )
        {
            float fValue;
            if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
             memcpy(&fValue, (pSETDatas->data()+ (4 * (settingNumber+2))), 4);
            else
             memcpy(&fValue, (pSETDatas->data()+ (4 * (settingNumber))), 4);
            str = QString::number(fValue, 'f', setDisp.wDec) ;
        }
        else str = QString("");

       // qDebug()<<settingNumber<<moduleobject->GetVersion();

        //把定值填到列表中
        s = m_ModelAttributeT->index(n,1,QModelIndex());
        m_ModelAttributeT->setData(s,str);


        str = QString::number(setDisp.fMinValue, 'f', setDisp.wDec) + "~" +
                QString::number(setDisp.fMaxValue, 'f', setDisp.wDec) +
                GetCorrectUnicode(QByteArray(setDisp.strUnit));

        //把单位和区间填到列表中
        s = m_ModelAttributeT->index(n,2,QModelIndex());
        m_ModelAttributeT->setData(s,str);

        //下边三个记录最大最小值和小数点位置，用来限定定值区间
        s = m_ModelAttributeT->index(n,3,QModelIndex());
        m_ModelAttributeT->setData(s,QString::number(setDisp.fMinValue)); //min

        s = m_ModelAttributeT->index(n,4,QModelIndex());
        m_ModelAttributeT->setData(s,QString::number(setDisp.fMaxValue)); //max

        s = m_ModelAttributeT->index(n,5,QModelIndex());
        m_ModelAttributeT->setData(s,QString::number(setDisp.wDec)); //dec

        m_ModelAttributeT->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelAttributeT->item(n,2)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelAttributeT->item(n,3)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelAttributeT->item(n,4)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelAttributeT->item(n,5)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

        //一个页面最多63条信息
        if((row<63)&&(row>0))
        {
            if(0==(((BYTE)(llredaysetting>>(row-1)))&0x01))
            {
              m_ModelAttributeT->item(n,0)->setEnabled(false);
              m_ModelAttributeT->item(n,1)->setEnabled(false);
              m_ModelAttributeT->item(n,2)->setEnabled(false);
            }
        }
        //设定每一行的高度
        protectionAttributeTableWidget->setRowHeight(n,40);
        n++;
    }




}

void  MyTabItem3Widget::deleteAttributePageForVld()
{
    //下边两条防止误操作
    if(!isdcp3vld)
        return;

    if(moduleobject->GetVersion()<=MIN_SETTING_CFG_VERSION)
        return;

    if(wFunctionNumber==0)
        return;

    VLDSettingDeleteValueList.clear();

    QString str;
    if(VLDSettingDeleteList.length()!=0)
    {
        for(int i=0;i<VLDSettingDeleteList.length();i++)
        {
            //需要倒序删，不然容易出现错位
            for(int j=setsshowlist.length()-2;j>=0;j--)
            {
                //根据index判断是否需要删除
                //if(str==QString::fromUtf8(VLDSettingDeleteList.at(i).Name))

                if(setsshowlist.at(j+1)==VLDSettingDeleteList.at(i).index)
                {

//                    str=m_ModelAttributeT->item(j,1)->text();

//                    //要现memset一下否则数据不干净
//                    VLDSettingRedefineDelete VLDSettingRedefineDeletes;
//                    memset(&VLDSettingRedefineDeletes,0,sizeof(VLDSettingRedefineDelete));

//                    //记录需要删除的行号
//                    VLDSettingRedefineDeletes.wWhichLineToDDelete=j;

//                    //处理俩列表，需要删除的项目列表没有zone，而setsshowlist里面有这一项，所以需要加一位
//                    if(j<setsshowlist.length())
//                       VLDSettingRedefineDeletes.iSetNumber=setsshowlist.at(j);
//                    if(j<setsshowFramelist.length())
//                       VLDSettingRedefineDeletes.iSetsshowFrameNumber=setsshowFramelist.at(j);

//                    memcpy(VLDSettingRedefineDeletes.Value,str.toUtf8().data(),(16<str.toUtf8().size())?16:str.toUtf8().size());
//                    str=m_ModelAttributeT->item(j,0)->text();
//                    memcpy(VLDSettingRedefineDeletes.Name,str.toUtf8().data(),(64<str.toUtf8().size())?64:str.toUtf8().size());

//                    VLDSettingDeleteValueList.append(VLDSettingRedefineDeletes);

                    protectionAttributeTableWidget->hideRow(j);

//                    m_ModelAttributeT->removeRow(j);
//                    //需要删除的项目列表没有zone，而setsshowlist里面有这一项，所以需要加一位
//                    if(j<setsshowlist.length()-1)
//                       setsshowlist.removeAt(j+1);
//                    if(j<setsshowFramelist.length()-1)
//                       setsshowFramelist.removeAt(j+1);
                }
            }
        }
    }

}

void  MyTabItem3Widget::patchAttributePageForVld()
{

    return;

    if(!isdcp3vld)
        return;

    if(moduleobject->GetVersion()<=MIN_SETTING_CFG_VERSION)
        return;

    if(wFunctionNumber==0)
        return;

    QModelIndex s;

    if(VLDSettingDeleteValueList.length()>0)
    {
        //倒序补回来
        for(int i=VLDSettingDeleteValueList.length()-1;i>=0;i--)
        {

            if(i<VLDSettingDeleteValueList.length())
            {
                //有个坑，不能在列表最后insertRow，要先setRowCount，然后填东西
                if(VLDSettingDeleteValueList.at(i).wWhichLineToDDelete==m_ModelAttributeT->rowCount())
                  m_ModelAttributeT->setRowCount(m_ModelAttributeT->rowCount()+1);
                else
                  m_ModelAttributeT->insertRow(VLDSettingDeleteValueList.at(i).wWhichLineToDDelete);
              //判断一下防止崩溃
              if(m_ModelAttributeT->rowCount()>VLDSettingDeleteValueList.at(i).wWhichLineToDDelete)
              {
                  //填东西，不能用settext，不然崩溃
                  s = m_ModelAttributeT->index(VLDSettingDeleteValueList.at(i).wWhichLineToDDelete,0,QModelIndex());
                  m_ModelAttributeT->setData(s,QString::fromUtf8( VLDSettingDeleteValueList.at(i).Name));

                  s = m_ModelAttributeT->index(VLDSettingDeleteValueList.at(i).wWhichLineToDDelete,1,QModelIndex());
                  m_ModelAttributeT->setData(s,QString::fromUtf8( VLDSettingDeleteValueList.at(i).Value));

                  //处理俩列表
                 if(setsshowlist.length()<=VLDSettingDeleteValueList.at(i).wWhichLineToDDelete+1)
                    setsshowlist.insert(VLDSettingDeleteValueList.at(i).wWhichLineToDDelete+1,VLDSettingDeleteValueList.at(i).iSetNumber);

                 if(setsshowFramelist.length()<=VLDSettingDeleteValueList.at(i).wWhichLineToDDelete+1)
                    setsshowFramelist.insert(VLDSettingDeleteValueList.at(i).wWhichLineToDDelete+1,VLDSettingDeleteValueList.at(i).iSetsshowFrameNumber);

              }
            }
        }
    }

}

void  MyTabItem3Widget::refreshAttributePageForVld()
{
    //首先将标志位置否，不然容易出现问题
    bDisplaySettingByDefine=false;

    if(!isdcp3vld)
        return;

    if(m_ModelAttributeT->rowCount()==0)
        return;

    QModelIndex s;

    int iEditCount=0;

    iDisplayTypeForVLDxml=65535;
    //判断是否需要xml进行重定义
    if(DisplaySettingByDefine(m_ModelAttributeT->item(0,1)->text().toInt()))
    {
        //统计可以编辑的条目
        for(int i=0;i<VLDSettingRedefineList.length();i++)
        {
            if(VLDSettingRedefineList.at(i).index==65535)
            {
                  iEditCount++;
            }
        }

        QString str;
        //清理标记
        m_ModelAttributeT->clearMarkLine();

        if(VLDSettingRedefineList.length()==0) //没找到需要替换的条目
        {
            //先记下来U Curve Type，等刷新完成以后再填回去，如果不这么做会出现改完以后不起作用的问题
            str=m_ModelAttributeT->item(0,1)->text();

            setsshowlist.clear();
            //重新构造页面
            showAttributeTableWidgetData();
            //填回去
            if(m_ModelAttributeT->rowCount()>0)
            {
                s = m_ModelAttributeT->index(0,1,QModelIndex());
                m_ModelAttributeT->setData(s,str);
            }
            //删除一些项目 20230315新加
          deleteAttributePageForVld();
            return;
        }

        bDisplaySettingByDefine=true;
        skipNumber=255;

        //如果需要替换，执行下面代码
        m_ModelAttributeT->setRowCount(iEditCount);
        m_ModelAttributeT->setRowCount(VLDSettingRedefineList.length());

        //清理列表
        setsshowlist.clear();

        //构造列表
        for(int i=0;i<VLDSettingRedefineList.length();i++)
        {

            str=QString::fromUtf8(VLDSettingRedefineList.at(i).Unit);
            s = m_ModelAttributeT->index(i,2,QModelIndex());
            m_ModelAttributeT->setData(s,str);

            if(VLDSettingRedefineList.at(i).index==65535)//如果定值号是65535使用xml重定义（xml没找到也会处理成65535）
            {
                //xml里面的name
                str=QString::fromUtf8(VLDSettingRedefineList.at(i).Name);
                s = m_ModelAttributeT->index(i,0,QModelIndex());
                m_ModelAttributeT->setData(s,str);


                //xml里面的Value
                str=QString::fromUtf8(VLDSettingRedefineList.at(i).Value);
                s = m_ModelAttributeT->index(i,1,QModelIndex());
                m_ModelAttributeT->setData(s,str);

                m_ModelAttributeT->item(i,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

            }
            else
            {
                //如果找到了，根据定值号填写条目
                int settingNumber=VLDSettingRedefineList.at(i).index;

                setsshowlist.append(settingNumber);

                //翻译
                QString str1;
                if( (g_dbTranslator.m_bIsDBTransOk == true)&&(g_dbTranslator.GetSetCount()==moduleobject->GetSetCount()))
                {
                    if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
                       str1=QString::fromUtf8(g_dbTranslator.GetSetTr(settingNumber));
                    else
                       str1=QString::fromUtf8(g_dbTranslator.GetSetTr(settingNumber));

                }
                else
                {
                    if(settingNumber<moduleobject->KF130_SETList.length())
                    {
                        if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION&&(settingNumber>0))
                             str1=GetCorrectUnicode(QByteArray(moduleobject->KF130_SETList.at(settingNumber).strCHName));
                        else
                             str1=GetCorrectUnicode(QByteArray(moduleobject->KF130_SETList.at(settingNumber).strCHName));
                    }

                    else
                        str1=QString::fromUtf8(VLDSettingRedefineList.at(i).Value);
                }

                //填写首列
                s = m_ModelAttributeT->index(i,0,QModelIndex());
                m_ModelAttributeT->setData(s,str1);

                //填写定值信息
                QString str;
                if(NULL != pSETDatas )
                {
                    float fValue;
                    if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION&&(settingNumber>0))
                    {
                        memcpy(&fValue, (pSETDatas->data()+ (4 * (settingNumber+2))), 4);
                        str = QString::number(fValue, 'f', moduleobject->KF130_SETList.at(settingNumber).wDec) ;
                    }
                    else
                    {
                        memcpy(&fValue, (pSETDatas->data()+ (4 * (settingNumber))), 4);
                        str = QString::number(fValue, 'f', moduleobject->KF130_SETList.at(settingNumber).wDec) ;
                    }
                }
                else str = QString("");

                //填写第二列
                if(i!=0)
                {
                    s = m_ModelAttributeT->index(i,1,QModelIndex());
                    m_ModelAttributeT->setData(s,str);
                }


                //针对DCP3-VLD处理一下定值号，否则出现错位
                if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION&&(settingNumber>0))
                    str = QString::number(moduleobject->KF130_SETList.at(settingNumber).fMinValue, 'f', moduleobject->KF130_SETList.at(settingNumber).wDec) + "~" +
                            QString::number(moduleobject->KF130_SETList.at(settingNumber-1).fMaxValue, 'f', moduleobject->KF130_SETList.at(settingNumber).wDec) +
                            GetCorrectUnicode(QByteArray(moduleobject->KF130_SETList.at(settingNumber).strUnit));
                else
                    str = QString::number(moduleobject->KF130_SETList.at(settingNumber).fMinValue, 'f', moduleobject->KF130_SETList.at(settingNumber).wDec) + "~" +
                            QString::number(moduleobject->KF130_SETList.at(settingNumber).fMaxValue, 'f', moduleobject->KF130_SETList.at(settingNumber).wDec) +
                            GetCorrectUnicode(QByteArray(moduleobject->KF130_SETList.at(settingNumber).strUnit));


                s = m_ModelAttributeT->index(i,2,QModelIndex());
                m_ModelAttributeT->setData(s,str);

                m_ModelAttributeT->item(i,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable|Qt::ItemIsEditable);
            }

            protectionAttributeTableWidget->setRowHeight(i,40);
         }

        //根据标志字显示段号输入框
        if(iShowZoneForVLDxml!=1)
        {
            pbtnProAttrCustomizedNumber->setVisible(false);
            pLabelAttrCustomizeNumber->setVisible(false);
            pLineEditAttrCustomizeNumer->setVisible(false);
            zonesUp->setVisible(false);
            zonesDown->setVisible(false);
        }

    }
    else
    {
    }
}

void  MyTabItem3Widget::showAttributeTableFixed2WidgetData(int statge)
{
    //构建自定义页面（接手以后没见用过）
    QString str;
    QModelIndex s;
    switch(statge)
    {

    case 1:
    {
        str = QString("U1>1 20ms");
        s = m_ModelAttributeT2Fixed->index(0,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("870V");
        s = m_ModelAttributeT2Fixed->index(0,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(0,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U1>2 20ms");
        s = m_ModelAttributeT2Fixed->index(1,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("735V");
        s = m_ModelAttributeT2Fixed->index(1,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(1,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U1>3 50ms");
        s = m_ModelAttributeT2Fixed->index(2,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("625V");
        s = m_ModelAttributeT2Fixed->index(2,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(2,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U1>4 100ms");
        s = m_ModelAttributeT2Fixed->index(3,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("520V");
        s = m_ModelAttributeT2Fixed->index(3,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(3,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U1>5 200ms");
        s = m_ModelAttributeT2Fixed->index(4,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("460V");
        s = m_ModelAttributeT2Fixed->index(4,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(4,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U1>6 300ms");
        s = m_ModelAttributeT2Fixed->index(5,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("420V");
        s = m_ModelAttributeT2Fixed->index(5,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(5,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U1>7 400ms");
        s = m_ModelAttributeT2Fixed->index(6,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("870V");
        s = m_ModelAttributeT2Fixed->index(6,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(6,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U1>8 500ms");
        s = m_ModelAttributeT2Fixed->index(7,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("360V");
        s = m_ModelAttributeT2Fixed->index(7,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(7,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = QString("U1>9 600ms");
        s = m_ModelAttributeT2Fixed->index(8,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("175V");
        s = m_ModelAttributeT2Fixed->index(8,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(8,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U1>10 700ms");
        s = m_ModelAttributeT2Fixed->index(9,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("170V");
        s = m_ModelAttributeT2Fixed->index(9,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(9,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = QString("U1>11 800ms");
        s = m_ModelAttributeT2Fixed->index(10,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("165V");
        s = m_ModelAttributeT2Fixed->index(10,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(10,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = QString("U1>12 900ms");
        s = m_ModelAttributeT2Fixed->index(11,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("160V");
        s = m_ModelAttributeT2Fixed->index(11,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(11,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = QString("U1>13 1S");
        s = m_ModelAttributeT2Fixed->index(12,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("150V");
        s = m_ModelAttributeT2Fixed->index(12,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(12,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U1>14 300S");
        s = m_ModelAttributeT2Fixed->index(13,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("120V");
        s = m_ModelAttributeT2Fixed->index(13,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(13,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);
    }
        break;
    case 2:
    {
        str = QString("U2>1 20ms");
        s = m_ModelAttributeT2Fixed->index(0,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("870V");
        s = m_ModelAttributeT2Fixed->index(0,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(0,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U2>2 20ms");
        s = m_ModelAttributeT2Fixed->index(1,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("735V");
        s = m_ModelAttributeT2Fixed->index(1,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(1,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U2>3 50ms");
        s = m_ModelAttributeT2Fixed->index(2,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("625V");
        s = m_ModelAttributeT2Fixed->index(2,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(2,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U2>4 100ms");
        s = m_ModelAttributeT2Fixed->index(3,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("520V");
        s = m_ModelAttributeT2Fixed->index(3,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(3,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U2>5 200ms");
        s = m_ModelAttributeT2Fixed->index(4,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("460V");
        s = m_ModelAttributeT2Fixed->index(4,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(4,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = QString("U2>6 300ms");
        s = m_ModelAttributeT2Fixed->index(5,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("420V");
        s = m_ModelAttributeT2Fixed->index(5,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(5,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U2>7 400ms");
        s = m_ModelAttributeT2Fixed->index(6,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("870V");
        s = m_ModelAttributeT2Fixed->index(6,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(6,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U2>8 500ms");
        s = m_ModelAttributeT2Fixed->index(7,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("360V");
        s = m_ModelAttributeT2Fixed->index(7,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(7,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U2>9 600ms");
        s = m_ModelAttributeT2Fixed->index(8,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("175V");
        s = m_ModelAttributeT2Fixed->index(8,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(8,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U2>10 700ms");
        s = m_ModelAttributeT2Fixed->index(9,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("170V");
        s = m_ModelAttributeT2Fixed->index(9,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(9,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = QString("U2>11 800ms");
        s = m_ModelAttributeT2Fixed->index(10,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("165V");
        s = m_ModelAttributeT2Fixed->index(10,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(10,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = QString("U2>12 900ms");
        s = m_ModelAttributeT2Fixed->index(11,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("160V");
        s = m_ModelAttributeT2Fixed->index(11,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(11,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);


        str = QString("U2>13 1S");
        s = m_ModelAttributeT2Fixed->index(12,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("150V");
        s = m_ModelAttributeT2Fixed->index(12,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("————");
        s = m_ModelAttributeT2Fixed->index(12,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("U2>14 300S");
        s = m_ModelAttributeT2Fixed->index(13,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("120V");
        s = m_ModelAttributeT2Fixed->index(13,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString("");
        s = m_ModelAttributeT2Fixed->index(13,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);
    }
        break;
    default:
        break;

    }

    //翻译
    T130_SET_Disp setDisp;
    QList<T130_SET_Disp> *setlist = &(moduleobject->KF130_SETList);
    for(int i = 0 ; i < setsshowFramelist.length() ;i ++)
    {
        setDisp = setlist->at(setsshowFramelist.at(i));

        QString str1;
        if ((g_dbTranslator.m_bIsDBTransOk == true)&&(g_dbTranslator.GetSetCount()==moduleobject->GetSetCount()))
        {
            str1=QString::fromUtf8(g_dbTranslator.GetSetTr(setsshowFramelist.at(i)));
        }
        else
        {
            str1=GetCorrectUnicode(QByteArray(setDisp.strCHName));
        }

        m_ModelAttributeT2Fixed->insertRow(i);
        s = m_ModelAttributeT2Fixed->index(i,0,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str1);
        QString str;
        if(NULL != pSETDatas )
        {
            float fValue;
            memcpy(&fValue, (pSETDatas->data()+ (4 * (setsshowFramelist.at(i)))), 4);
            str = QString::number(fValue, 'f', setDisp.wDec) ;
        }
        else str = QString("");
        s = m_ModelAttributeT2Fixed->index(i,1,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);

        str = QString::number(setDisp.fMinValue, 'f', setDisp.wDec) + "~" +
                QString::number(setDisp.fMaxValue, 'f', setDisp.wDec) +
                GetCorrectUnicode(QByteArray(setDisp.strUnit));


        s = m_ModelAttributeT2Fixed->index(i,2,QModelIndex());
        m_ModelAttributeT2Fixed->setData(s,str);
    }

}
/*点击第一列序号列，选中该行，点击第二列名称列，进入该Function的定值界面*/
void  MyTabItem3Widget::cellWidgetLabelClicked(QModelIndex item)
{

    int column = item.column();
    int row = item.row();

    if(row < 0)
        return;

    //点击第二行进入子页面
    if(1 == column)
    {
        emit showInfo("");
        wFunctionNumber = row;

        //构建页面
        showAttributeTableWidgetData(false);

        //根据段号处理列表
        zoneEnableRefreshSlot();

        //根据xml处理子页面
        refreshAttributePageForVld();
    }
    else
    {

    }

}
void  MyTabItem3Widget::cellWidgetLabelCurrentChanged(QModelIndex current, QModelIndex previous)
{
    //页面下部显示info条信息
    if(!((KeyviaSettings3Widget*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item  = current;
    int row = item.row();

    if(row < 0)
        return;
    emit showInfo(m_ModelprotectionGroup->item(row,1)->text());
}
void  MyTabItem3Widget::cellAttributeTable2FixedRowClicked(QModelIndex item)
{
    //按键操作，选择当前条目
    int row = item.row();
    if(row < 0)
        return;
    protectionAttributeTable2FixedWidget->selectRow(row);

}
void  MyTabItem3Widget::cellAttributeTable2FixedCurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaSettings3Widget*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;

    //显示第二类信息条
    QModelIndex item = current;
    int column = item.column();
    int row = item.row();
    if(row < 0)
        return;
    protectionAttributeTable2FixedWidget->selectRow(row);

    if(column == 0)
        emit showInfo(m_ModelAttributeT2Fixed->item(row,0)->text());
    else if(column == 2)
        emit showInfo(m_ModelAttributeT2Fixed->item(row,2)->text());
    else
        emit showInfo(m_ModelAttributeT2Fixed->item(row,0)->text()+ "    "+m_ModelAttributeT2Fixed->item(row,2)->text());

}
void  MyTabItem3Widget::cellAttributeTableRowClicked(QModelIndex item)
{
    //没用到
    int row = item.row();
    if(row < 0)
        return;
    if(row < 0)
        return;
}
void  MyTabItem3Widget::cellAttributeTableCurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaSettings3Widget*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;

    //显示第一类信息条
    QModelIndex item = current;
    int column = item.column();
    int row = item.row();
    if(row < 0)
        return;
    if(row < 0)
        return;
    if(column == 0)
        emit showInfo(m_ModelAttributeT->item(row,0)->text());
    else if(column == 2)
        emit showInfo(m_ModelAttributeT->item(row,2)->text());
    else
        emit showInfo(m_ModelAttributeT->item(row,0)->text()+ "    "+m_ModelAttributeT->item(row,2)->text());


}

void  MyTabItem3Widget::markChangedLine()
{
    //有更改时候，使用MarkLineRowList作记录
    bShouldBeRestartForVLD=false;
    for(int i=0,ii=0;i<setsshowlist.length()&&ii<setsshowlist.length();i++)
    {

        if(i==skipNumber)
        {
            ii++;
        }


        if(NULL != pSETDatas )
        {
            float fValue;

            if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
               memcpy(&fValue, (pSETDatas->data()+ (4 * (setsshowlist.at(ii)+2))), 4);
            else
               memcpy(&fValue, (pSETDatas->data()+ (4 * (setsshowlist.at(ii)))), 4);


            if(i>=m_ModelAttributeT->rowCount())
                return;

            QString str = QString::number(fValue, 'f', m_ModelAttributeT->item(i,5)->text().toInt()) ;
            QString str_from_screen = m_ModelAttributeT->item(i,1)->text();


            if(str != str_from_screen)
            {
                //记录当前标记的序号
                m_ModelAttributeT->addMarkLine(i,1);
            }
            else
            {
                m_ModelAttributeT->clearMarkLine(i,1);
            }

            //当vld时，有更改需要重启，所以置标志字
            if(((setsshowlist.at(ii)==1)&&(isdcp3vld)&&(str != str_from_screen))
                    ||((setsshowlist.at(ii)==2)&&(isdcp3vld)&&(str != str_from_screen)))
            {
                bShouldBeRestartForVLD=true;
            }

        }

        ii++;
    }
}

void  MyTabItem3Widget::return2ProtectGroup()
{

    emit showInfo("");

    bool bChenged = false;
    int ii=0;
    for(int i=0;i<setsshowlist.length()&&ii<setsshowlist.length();i++)
    {
        if(i==skipNumber)
        {
            ii++;
        }

        if(NULL != pSETDatas )
        {
            float fValue;

            if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
               memcpy(&fValue, (pSETDatas->data()+ (4 * (setsshowlist.at(ii)+2))), 4);
            else
               memcpy(&fValue, (pSETDatas->data()+ (4 * (setsshowlist.at(ii)))), 4);

            if(i>=m_ModelAttributeT->rowCount())
                break;

            QString str = QString::number(fValue, 'f', m_ModelAttributeT->item(i,5)->text().toInt()) ;
            QString str_from_screen = m_ModelAttributeT->item(i,1)->text();
            bChenged = (str != str_from_screen);

            if(true==bChenged)
            {
                break;
            }
        }
        ii++;

    }

    ((KeyviaFrameBase*)(mybasicparent->parentWidget()))->disableReturnKey();


    if(wCustomizeNumberFromMPU!=wCustomizeNumberFromEnable)
    {
        bChenged=true;
    }

    if(bChenged)
    {
        if(0 == QMessageBox::question(this,NULL,tr("Save The Modification Just Made?"),tr("OK") , tr("Cancel")) )
        {
            ((KeyviaFrameBase*)(mybasicparent->parentWidget()))->enableReturnKey();


            emit on_pBtnReturn_signal_clicked();
            //退出时清理列表
            VLDSettingDeleteList.clear();

            return;
        }

    }
    ((KeyviaFrameBase*)(mybasicparent->parentWidget()))->enableReturnKey();




    //恢复到正常状态
    if(pLabelAttrCustomizeNumber->isVisible())
        pLabelAttrCustomizeNumber->setVisible(false);
    if(pLineEditAttrCustomizeNumer->isVisible())
        pLineEditAttrCustomizeNumer->setVisible(false);
    if(pbtnProAttrCustomizedNumber->isVisible())
        pbtnProAttrCustomizedNumber->setVisible(false);
    if(zonesUp->isVisible())
        zonesUp->setVisible(false);
    if(zonesDown->isVisible())
        zonesDown->setVisible(false);
    if(protectionAttributeTable2FixedWidget->isVisible())
        protectionAttributeTable2FixedWidget->setVisible(false);
    if(protectionAttributeTableWidget->isVisible())
        protectionAttributeTableWidget->setVisible(false);
    wCustomizeNumber = 16;
    bFunctionFrameOvercurrent1 = false;
    bFunctionFrameOvercurrent2 = false;
    bFunctionFrameOvercurrent3 = false;
    setsshowlist.clear();

    protectionAttributeGroupBox->setVisible(false);
    protectionGroupBox->setVisible(true);
    protectionGroupTableWidget->setVisible(true);
    protectionGroupTableWidget->setFocus();

    m_ModelAttributeT->clearMarkLine();
    bShouldBeRestartForVLD=false;


    zoneEnableLine=65535;
    ActionModeLine=65535;
    skipNumber=255;

    VLDSettingDeleteList.clear();

}
void  MyTabItem3Widget::CheckBoxAttrCustomizeChanged()
{



    bUseCustomize = pCheckBoxAttrCustomizeEnable->isChecked();
    if(pCheckBoxAttrCustomizeEnable->isChecked())
    {
        pLabelAttrCustomizeNumber->setVisible(true);
        pLineEditAttrCustomizeNumer->setVisible(true);
        pbtnProAttrCustomizedNumber->setVisible(true);
        protectionAttributeTableWidget->setVisible(true);
        zonesUp->setVisible(true);
        zonesDown->setVisible(true);

        protectionAttributeTable2FixedWidget->setVisible(false);
    }
    else
    {
        pLabelAttrCustomizeNumber->setVisible(false);
        pLineEditAttrCustomizeNumer->setVisible(false);
        pbtnProAttrCustomizedNumber->setVisible(false);
        protectionAttributeTableWidget->setVisible(false);
        zonesUp->setVisible(false);
        zonesDown->setVisible(false);

        protectionAttributeTable2FixedWidget->setVisible(true);
        if(bFunctionFrameOvercurrent1)
        {
            showAttributeTableFixed2WidgetData(1);
        }
        else if(bFunctionFrameOvercurrent2)
        {
            showAttributeTableFixed2WidgetData(2);
        }
    }
}
void  MyTabItem3Widget::customizeChange()
{
    if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
    {

        if(pLineEditAttrCustomizeNumer->value()>15)
            pLineEditAttrCustomizeNumer->setValue(15);

        if(pLineEditAttrCustomizeNumer->value()<1)
            pLineEditAttrCustomizeNumer->setValue(1);
    }
    else
    {
        if(pLineEditAttrCustomizeNumer->value()>14)
            pLineEditAttrCustomizeNumer->setValue(14);

        if(pLineEditAttrCustomizeNumer->value()<1)
            pLineEditAttrCustomizeNumer->setValue(1);

    }


    wCustomizeNumber = pLineEditAttrCustomizeNumer->value();
    bUseCustomize = true;
    wCustomizeNumberFromEnable=wCustomizeNumber;
    showAttributeTableWidgetData(false);


    if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
     {
        //删除一些项目
        deleteAttributePageForVld();
    }

}


bool MyTabItem3Widget::DisplaySettingByDefine(int UCureTypeValue)
{

    int FunctionIndex=wFunctionNumber-1;
    if(FunctionIndex<0)
        return false;

//set file name
    QString xmlfile = QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH +"DCP3V2-VLD.xml";
    if(!QFile(xmlfile).exists())
    {
        xmlfile = QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH +"DCP3V2_VLD.xml";
        if(!QFile(xmlfile).exists())
        {
           xmlfile = QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH +"DCP3V2-VLD.XML";
           if(!QFile(xmlfile).exists())
           {
              xmlfile = QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH +"DCPV2_VLD.XML";
              if(!QFile(xmlfile).exists())
                  return false;
           }
        }
    }

    if(!readDomXmlFile(xmlfile))
    {
        KeyviaDebug() << "File :" << xmlfile << "read error.";
        return false;
    }

    QDomElement root = doc.documentElement();
//check file
    if (root.tagName() != "SCL") {
        KeyviaDebug() << "file is not " <<" file";
        return false;
    }

    QDomNode child=root.firstChild();
    QDomElement tempElemnt;
    bool bFindNode=false;

/*寻找规则
 * 1、首先找到第五层 识别Value        （轨电位电压保护）
 * 2、然后找到第四层 识别System Type  （公共定值里面的System Type项）
 *
 *
 *
 */


//第一层  "Function"
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt=child.toElement();

            if(tempElemnt.tagName()=="Function")
            {
                int m_index=tempElemnt.attribute("index").toInt();
                if(FunctionIndex==m_index)
                {
                    bFindNode=true;
                    child=tempElemnt.firstChild();
                    break;
                }
            }
        }
        child=child.nextSibling();
    }

    if(!bFindNode)
        return false;

//第二层 "Setting" 用来判断是不是U Cure Type

    bFindNode=false;

    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt=child.toElement();
            if(tempElemnt.tagName()=="Setting")
            {
                if(tempElemnt.attribute("name")=="U Cure Type")
                {
                 bFindNode=true;
                 child=tempElemnt.firstChild();
                 break;
                }
            }
        }

        child=child.nextSibling();
    }

    if(!bFindNode)
        return false;


    bFindNode=false;

    QList<T130_SET_Disp> *setlist = &(moduleobject->KF130_SETList);

//第三层 是子页面里面的三个状态 Station Depot User，根据这三个状态值加载对应的块
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt=child.toElement();

            if(tempElemnt.tagName()=="Value")
            {
                int m_index=tempElemnt.attribute("Value").toInt();

                //寻找轨电位电压保护里面的三个状态
                if(UCureTypeValue==m_index)
                {
                    bFindNode=true;
                    child=tempElemnt.firstChild();
                    break;
                }

                if(bFindNode)
                    break;


            }
        }
        child=child.nextSibling();
    }

    if(!bFindNode)
        return false;




//第四层 读取公共定值里面的System Type定值号
    bFindNode=false;

    int iSettingIndexValue=65535;

    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt=child.toElement();
            if(tempElemnt.tagName()=="Setting")
            {
                int m_index=tempElemnt.attribute("index").toInt();

                //三态配置字编号向后错一位
                if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
                    m_index+=2;

                if(m_index>setlist->length())
                    return false;

                if(NULL == pSETDatas )
                    return false;
                //取定值，然后记载在iSettingIndexValue里面
                float fValue;
                memcpy(&fValue, pSETDatas->data()+ (4 * (m_index)), 4);

                iSettingIndexValue=int(fValue);

                bFindNode=true;
                child=tempElemnt.firstChild();

                break;

            }
        }
        child=child.nextSibling();
    }

    if(!bFindNode)
        return false;


//第五层，根据第四层的定值信息，读取数据块
    bFindNode=false;

    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt=child.toElement();
            if(tempElemnt.tagName()=="Value")
            {
                int m_index=tempElemnt.attribute("Value").toInt();

                //有一些属性没有定义，所以需要处理一下变量，防止异常情况

                //Zone属性用来决定现实不显示Zone控件
                QString tempStr=tempElemnt.attribute("Zone");
                if(tempStr=="")
                    iShowZoneForVLDxml=65535;
                else
                    iShowZoneForVLDxml=tempStr.toInt();

                //当type=2的时候，区段数量取Zones控件的值，否则取列表里面的值
                tempStr=tempElemnt.attribute("Type");
                if(tempStr=="")
                    iDisplayTypeForVLDxml=65535;
                else
                    iDisplayTypeForVLDxml=tempStr.toInt();

                //公共定值号匹配上以后读取数据
                if(iSettingIndexValue==m_index)
                {

                    QDomNode  tempchild=tempElemnt.firstChild();
                    //VLDSettingRedefineList列表用来记录重定义的VLD定值属性，当列表为空的时候加载默认值
                    VLDSettingRedefineList.clear();
                    VLDSettingDeleteList.clear();
                    VLDSettingDeleteValueList.clear();

                    QString strTmp;

                    while(!tempchild.isNull())
                    {
                        if(tempchild.isElement())
                        {
                            tempElemnt=tempchild.toElement();

                            if(tempElemnt.tagName()=="Item")
                            {
                                VLDSettingRedefine VLDSettingRedefines;
                                memset(&VLDSettingRedefines,0,sizeof(VLDSettingRedefine));

                                strTmp.clear();
                                strTmp=tempElemnt.attribute("name");
                                memcpy(VLDSettingRedefines.Name,strTmp.toUtf8().data(),(64<strTmp.toUtf8().size())?64:strTmp.toUtf8().size());


                                strTmp.clear();
                                //index数值记载的是定值号，如果找到这个号了，说明这一条需要从定值里面取，然后可以修改
                                strTmp=tempElemnt.attribute("Index");

                                if(strTmp=="")
                                {
                                    VLDSettingRedefines.index=65535;

                                    strTmp.clear();
                                    strTmp=tempElemnt.attribute("Unit");
                                    memcpy(VLDSettingRedefines.Unit,strTmp.toUtf8().data(),(64<strTmp.toUtf8().size())?64:strTmp.toUtf8().size());

                                    strTmp.clear();
                                    strTmp=tempElemnt.attribute("Value");
                                    memcpy(VLDSettingRedefines.Value,strTmp.toUtf8().data(),(16<strTmp.toUtf8().size())?16:strTmp.toUtf8().size());

                                }
                                else
                                {

                                    if((isdcp3vld)&&(moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
                                       VLDSettingRedefines.index=strTmp.toInt();
                                    else
                                       VLDSettingRedefines.index=strTmp.toInt();

                                    strTmp.clear();

                                    if(moduleobject->KF130_SETList.length()<VLDSettingRedefines.index)
                                        return false;

                                    T130_SET_Disp setDisp=moduleobject->KF130_SETList.at(VLDSettingRedefines.index);

                                    strTmp = QString::number(setDisp.fMinValue, 'f', setDisp.wDec) + "~" +
                                            QString::number(setDisp.fMaxValue, 'f', setDisp.wDec) +
                                            GetCorrectUnicode(QByteArray(setDisp.strUnit));

                                    memcpy(VLDSettingRedefines.Unit,strTmp.toUtf8().data(),(64<strTmp.toUtf8().size())?64:strTmp.toUtf8().size());

                                }

                                strTmp.clear();
                                //Remove记载的是需要删除的条目
                                strTmp=tempElemnt.attribute("Remove");

                                if(strTmp=="YES")
                                   VLDSettingDeleteList.append(VLDSettingRedefines);
                                else
                                   VLDSettingRedefineList.append(VLDSettingRedefines);
                            }

                            tempchild=tempchild.nextSibling();
                        }
                    }
                    bFindNode=true;
                    break;
                }
            }
        }
        child=child.nextSibling();
    }

    if(!bFindNode)
        return false;

    return true;
}

bool MyTabItem3Widget::readDomXmlFile(const QString &fileName)
{
    QFile file(fileName);
    if(!file.open(QFile::ReadOnly | QFile::Text))
    {
        return false;
    }
    QString errorStr;
    int errorLine;
    int errorColumn;

    if (!doc.setContent(&file, false, &errorStr, &errorLine,
                        &errorColumn)) {
        std::cerr << "Error: Parse error at file "<< fileName.toLatin1().data() << " line " << errorLine << ", "
                  << "column " << errorColumn << ": "
                  << qPrintable(errorStr) << std::endl;
        return false;
    }
    file.close();
    return true;
}














































/**/
KeyviaSettings3Widget::KeyviaSettings3Widget(QWidget *parent) :
    QWidget(parent)
{
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    bFinishLoadWidget=false;
    targetArea = 0;
    bFocusInComsetTable=false;
    timeoutWhenPressPBtnSave=0;


    bGetDataFromComSet=false;
    bGetDataFromPubSet=false;

    setContentsMargins(0,0,0,0);
    settingLayout = new QVBoxLayout(this);
    settingLayout->setContentsMargins(0,0,0,0);

    setLayout(settingLayout);

    wCfgCount = moduleobject->m_T130_RelayDispTable.wConfigWordCount;
    wCfgItemCount = ((wCfgCount + 31)/32);
    wAllItemCount = moduleobject->m_T130_RelayDispTable.wSETCount;
    wSettingCount = wAllItemCount - wCfgItemCount;       //定值个数

    wRowCount = wSettingCount + 1;      //所有的配置项只站一行
    wColCount = 6;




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
void  KeyviaSettings3Widget::setupWidget()
{
    setupSettingsName();
    setupTabWidget();
    setupButtons();


    info = new QLabel(this);
    info->setFixedWidth(420);

    if(!bDebugMode)
    {
       info->setText("");
       //info->setHidden(true);
    }
    else
    {
        info->setText("DBBHS Set:"+QString::number(g_dbTranslator.GetSetCount())+" Relaydisp:"
                      +QString::number(moduleobject->GetSetCount())
                      +"\nDBBHS common:"+QString::number(g_dbTranslator.GetSysSetCount())
                      +" Relaydisp common:"+QString::number(moduleobject->m_T130_RelayDispTable.wPublicSETCount));
    }

    QHBoxLayout *infolayout =new QHBoxLayout;

    infolayout->addWidget(info);
    infolayout->addStretch();
    settingLayout->addLayout(infolayout);

    info->setAlignment(Qt::AlignLeft);

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    info->setAutoFillBackground(true);
    info->setPalette(paWhite);

    pTimerGetDataFromMpu=new QTimer(this);
    connect(pTimerGetDataFromMpu,SIGNAL(timeout()),this,SLOT(getDataFromMpuTimer()));


    QTimer *pTimerRefresh=new QTimer(this);
    connect(pTimerRefresh,SIGNAL(timeout()),this,SLOT(timerRefreshSlot()));
    pTimerRefresh->start(1000);

}
void  KeyviaSettings3Widget::setupDateWidget()
{
    b_tabFoucsChangeNextTime=false;

    setupSettingsNameData();
    setupTabWidgetData();
    setupButtonsData();

    initWidgetData();

    connect(groupwidget2,SIGNAL(showInfo(QString)),this,SLOT(showInfo(QString)));


    //20181229 and mod 2020 03 18 by du
    this->setTabOrder(QTabWorkArea->tabBar(),setsCombBox);
    this->setTabOrder(setsCombBox,QTabWorkArea->widget(1));
    this->setTabOrder(QTabWorkArea->widget(1),pBtnCopy);
    this->setTabOrder(pBtnCopy,pBtnSwitch);
    this->setTabOrder(pBtnSwitch,pBtnSave);
    this->setTabOrder(pBtnSave,pBtnRefresh);
    this->setTabOrder(pBtnRefresh,QTabWorkArea->tabBar());


    QTabWorkArea->tabBar()->setFocus();

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
    bFinishLoadWidget=true;
}

void  KeyviaSettings3Widget::setupSettingsName()
{
    settingNameLayout = new QHBoxLayout();
    settingLayout->addLayout(settingNameLayout);

    currentSettinglabel = new QLabel();
    currentSettinglabel->setText(tr("Active Group:"));


    //定值区选择
    QHBoxLayout *groupHlayout  = new QHBoxLayout();
    QLabel *groupNofixed = new QLabel(tr("Group No.:"));
    setsCombBox = new QComboBox(this);




//    setsCombBox->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 50px;} "
//                               "QScrollBar:vertical {"
//                               "margin: 0px 0px 0px 0px;"
//                               "width: 30px;"
//                               "}");

    setsCombBox->setFixedWidth(60);

    QStringList groupStringlist;
    int iMaxSettingsGroup;
    //2018.4.3 zjm 修改界面显示为1-4,原0-15
    if(bDebugMode)
       groupStringlist << "1" << "2" << "3" << "4" << "5" << "6" << "7" << "8" << "9" << "10" << "11" << "12" << "13" << "14" << "15" << "16";
    else if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
       groupStringlist << "1" << "2" << "3" << "4"<<"5"<<"6"<<"7"<<"8" ;
    else
       groupStringlist << "1" << "2" << "3" << "4" ;


    if(bDebugMode)
       iMaxSettingsGroup=16;
    else if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
       iMaxSettingsGroup=8;
    else
       iMaxSettingsGroup=4;

    QPixmap imap(1,40);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    setsCombBox->setIconSize(QSize(1,40));
    setsCombBox->setFixedHeight(35);

    for(int i=0;i<iMaxSettingsGroup;i++)
        setsCombBox->addItem(icon,QString::number(i+1));



    groupHlayout->addWidget(groupNofixed);
    groupHlayout->addSpacing(5);
    groupHlayout->addWidget(setsCombBox);


    settingNameLayout->addStretch();
    settingNameLayout->addWidget(currentSettinglabel);
    settingNameLayout->addStretch();
    settingNameLayout->addLayout(groupHlayout);
    settingNameLayout->addStretch();

    //设置字号
    QFont ft;
    ft.setPointSize(12);
    //设置字体颜色
    QPalette pa;
    pa.setColor(QPalette::WindowText,QColor(50,50,50)/*Qt::white*/);
    currentSettinglabel->setFont(ft);
    if(iColorStyle==1)
    {
        currentSettinglabel->setPalette(pa);
    }
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        currentSettinglabel->setPalette(paWhite);
    }


    groupNofixed->setFont(ft);
    if(iColorStyle==1)
    {
        groupNofixed->setPalette(pa);
    }
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
        groupNofixed->setPalette(paWhite);
    }
}
/**/
void  KeyviaSettings3Widget::setupTabWidget()
{
    QTabWorkArea = new QTabWidget(this);
    settingLayout->addWidget(QTabWorkArea);


    QString setStyleSheetstr;
#ifdef Q_OS_LINUX
    setStyleSheetstr="QWidge{background-color: rgb(255,255,255);}\
                      QTabWidge{color:rgb(255,255,255)}\
                      QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                      QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                      QTabBar::tab{width:230}}";
#else
    setStyleSheetstr="QWidge{background-color: rgb(255,255,255);}\
                      QTabWidge{color:rgb(255,255,255)}\
                      QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                      QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                      QTabBar::tab{width:230}}";
#endif

    QTabWorkArea->setStyleSheet(setStyleSheetstr);

    //保护定值
    groupwidget2 = new MyTabItem3Widget(this,this);
    settingLayout->addWidget(groupwidget2);
    QString groupname;
    groupname = QString(tr("Group")) + QString::number(targetArea+1);
    QTabWorkArea->addTab(groupwidget2,groupname);

    //公共定值界面
    comsetwidget = new QTableView(this);
#if defined(Q_OS_WIN)
    comsetwidget->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif

    m_Model = new KeyviaCenterModel(this);
    comsetwidget->setModel(m_Model);

    edit_text_comSet_value = new class KeyviaItemCustomForGeneralSetting(this);

    connect(edit_text_comSet_value,SIGNAL(exitFromGeneralSettingSignal(int,int)),this,SLOT(exitFromGeneralSettingSlot(int,int)));

    QTabWorkArea->addTab(comsetwidget,tr("General"));
    //设置列表大小
    wComSETColCount = 7;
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
    comsetwidget->setColumnHidden(5,true);
    comsetwidget->setColumnHidden(6,true);

    m_Model->addAlignLeftColumn(1);

    comsetwidget->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);

    comsetwidget->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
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
    comsetwidget->setItemDelegateForColumn(3,edit_text_comSet_value);
    QTabWorkArea->setFocus();

    comsetwidget->installEventFilter(this);
    //计算帧的个数
    if (wComSETRowCount <= PREFRAME_MAXCOUNT)
    {
        isComSETMultiFrame = false;

    }
    else
    {
        isComSETMultiFrame = true;

    }

}

void  KeyviaSettings3Widget::exitFromGeneralSettingSlot(int row,int column)
{
    focusNextChild();

    if((row)<0)
        return;

    if(((row-1)<comsetDataFromList.length())&&(NULL!=m_Model->item(row,column)))
    {
        if(m_Model->item(row,column)->text()!=comsetDataFromList.at(row))
            m_Model->addMarkLine(row,column);
        else
            m_Model->clearMarkLine(row,column);
    }
    focusPreviousChild();
}
/**/
void  KeyviaSettings3Widget:: setupButtons()
{

    buttonsLayout = new QHBoxLayout();
    settingLayout->addLayout(buttonsLayout);
//    settingLayout->addSpacing(30);
    pBtnCopy = new QPushButton();

    pBtnCopy->setFixedHeight(40);
    pBtnSwitch = new QPushButton();

    pBtnSwitch->setFixedHeight(40);
    pBtnSave = new QPushButton();

    pBtnSave->setFixedHeight(40);
    pBtnRefresh = new QPushButton();

    pBtnRefresh->setFixedHeight(40);
#ifdef Q_OS_LINUX
    pBtnCopy->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnSwitch->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnCopy->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnSwitch->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    buttonsLayout->addStretch();
    buttonsLayout->addWidget(pBtnCopy);
    buttonsLayout->addWidget(pBtnSwitch);
    buttonsLayout->addWidget(pBtnSave);
    buttonsLayout->addWidget(pBtnRefresh);
    buttonsLayout->addStretch();


    pBtnCopy->setText(tr("Copy"));
    pBtnSwitch->setText(tr("Activate"));
    pBtnSave->setText(tr("Save"));
    pBtnRefresh->setText(tr("Refresh"));
    pBtnSave->setEnabled(false);
    return;
}


void  KeyviaSettings3Widget::setupSettingsNameData()
{
    connect(setsCombBox,SIGNAL(currentIndexChanged(int)),this,SLOT(targetAreaChanged(int)));
}

void  KeyviaSettings3Widget::getDataFromMpuTimer()
{
    if(m_Model->rowCount()>0)
    {
        if(""==m_Model->item(0,3)->text())
            initWidgetData();
        else
            pTimerGetDataFromMpu->stop();
    }



}

void  KeyviaSettings3Widget::setupTabWidgetData()
{

    //初始化数据
    wComSETDecslist.clear();
    T130_PublicSET_Disp comSETDiso;
    QList<T130_PublicSET_Disp> *list = &(moduleobject->KF130_publicSETList);
    QListIterator<T130_PublicSET_Disp> i(*list);

    int n = 0;
    QModelIndex s;
    while(i.hasNext())
    {
        comSETDiso = i.next();
        //获取小数点个数
        wComSETDecslist.append(comSETDiso.wDec);
        //添加列序号
        s = m_Model->index(n,0,QModelIndex());
        m_Model->setData(s,n+1);

        QString  str;
        bool ok = false;
        if(moduleobject->m_TNameConfTable.wSystemSETCount!=0)
        {
            str = moduleobject->GetSystemSETName(n,&ok);



            if(ok == false)
            {
                QByteArray byte;
                byte.append(moduleobject->KF130_publicSETList.at(n).strCHName,MAX_NAME_LEN);
                str = QString::fromLocal8Bit(byte);


            }
            else
            {

            }
        }
        if(ok==false)
        {


            if ((g_dbTranslator.m_bIsDBTransOk == true)&&(g_dbTranslator.GetSysSetCount()==moduleobject->m_T130_RelayDispTable.wPublicSETCount))
            {
                str = QString::fromUtf8(g_dbTranslator.GetSysSetTr(n));
            }
            else
            {
                QByteArray byte;
                byte.append(moduleobject->KF130_publicSETList.at(n).strCHName,MAX_NAME_LEN);
                str = QString::fromLocal8Bit(byte);
            }
        }



        s = m_Model->index(n,1,QModelIndex());
        m_Model->setData(s,str);

        s = m_Model->index(n,2,QModelIndex());
        m_Model->setData(s,QString(comSETDiso.strSymbol));

        m_Model->item(n,2)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        m_Model->item(n,2)->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);

        str = QString::number(comSETDiso.fMinValue, 'f', comSETDiso.wDec) + "~" +
                QString::number(comSETDiso.fMaxValue, 'f', comSETDiso.wDec) +
                GetCorrectUnicode(QByteArray(comSETDiso.strUnit));

        //范围太长，改为自动旋转
        s = m_Model->index(n,4,QModelIndex());
        m_Model->setData(s,QString(str));

        s = m_Model->index(n,3,QModelIndex());
        m_Model->setData(s,"");

        s = m_Model->index(n,5,QModelIndex());
        m_Model->setData(s,QString::number(comSETDiso.fMinValue, 'f', comSETDiso.wDec));

        s = m_Model->index(n,6,QModelIndex());
        m_Model->setData(s,QString::number(comSETDiso.fMaxValue, 'f', comSETDiso.wDec));

        m_Model->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model->item(n,2)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Model->item(n,3)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsEditable|Qt::ItemIsSelectable);
        m_Model->item(n,4)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        comsetwidget->setRowHeight(n,40);
        n++;
    }

    connect(QTabWorkArea,SIGNAL(currentChanged(int)),this,SLOT(refreshPBtnClicked()));
    connect(QTabWorkArea,SIGNAL(currentChanged(int)),this,SLOT(tabChanged()));


    memset(cfgStatus,0,wCfgItemCount*4);
    groupwidget2->initProtectGroupTableData();
    groupwidget2->loadCfg(cfgStatus,wCfgItemCount);

    connect(comsetwidget,SIGNAL(clicked(QModelIndex)),this,SLOT(cellComsetTableClicked(QModelIndex)));
    connect(comsetwidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(cellComsetTableCurrentChanged(QModelIndex,QModelIndex)));

    return;
}
void  KeyviaSettings3Widget::setupButtonsData()
{

    connect(pBtnCopy,SIGNAL(clicked()),this,SLOT(checkedBtnCopy()));
    connect(pBtnSwitch,SIGNAL(clicked()),this,SLOT(checkedBtnSwitch()));
    connect(pBtnSave,SIGNAL(clicked()),this,SLOT(savePBtnClicked()));
    connect(pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshPBtnClicked()));
}
void  KeyviaSettings3Widget::testdata()
{
    activeArea = 1;
    targetArea = activeArea;

}

void  KeyviaSettings3Widget::savePBtnClicked()
{
    if (isConnectedToService ==true)
    {
        ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();


        KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
        if(dlg->exec() != QDialog::Accepted)
        {
            ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
            return;
        }
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();


        pBtnRefresh->setEnabled(false);
        timeoutWhenPressPBtnSave=5;

        groupwidget2->patchAttributePageForVld();

        if(1 == QTabWorkArea->currentIndex() )
        {
            //只发送第一帧，其他帧在收到第一帧后继续发送
            setComSETValue(0, ((isComSETMultiFrame == true) ? PREFRAME_MAXCOUNT: wComSETRowCount));
        }
        else if(0 == QTabWorkArea->currentIndex())
        {
            setCurrentSETValue(0, ((isMultiFrame == true) ? PREFRAME_MAX_SETCOUNT : wAllItemCount));
//            QTimer::singleShot(600,pBtnRefresh,SIGNAL(clicked()));
//            QTimer::singleShot(700,pBtnRefresh,SIGNAL(clicked()));
//            QTimer::singleShot(400,pBtnRefresh,SIGNAL(clicked()));
        }
    }

}
void  KeyviaSettings3Widget::tabChanged()
{
    info->setText("");
//    info->setHidden(true);
}
void  KeyviaSettings3Widget::refreshPBtnClicked()
{
    if (isConnectedToService ==true)
    {
        pBtnSave->setEnabled(false);


        if(1 == QTabWorkArea->currentIndex() )
        {
            bGetDataFromComSet=false;
            getComSETValue();

        }
        else if(0 == QTabWorkArea->currentIndex())
        {
            bGetDataFromPubSet=false;
            getCurrentSETValue();
        }
    }

}
//获得公共定值
void  KeyviaSettings3Widget::getComSETValue()
{

    comsetDataFromList.clear();
    m_Model->clearMarkLine();

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETPUBLICSET;

    emit sendComSETMessage(message);

}
//设置公共定值
void  KeyviaSettings3Widget::setComSETValue()
{
    //只发送第一帧，其他帧在收到第一帧后继续发送
    setComSETValue(0, ((isComSETMultiFrame == true) ? PREFRAME_MAXCOUNT : wComSETRowCount));

}
void  KeyviaSettings3Widget::setComSETValue(WORD start, WORD count)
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
    QByteArray log;
    for (int i = start; i < (start + count); i++)
    {

        s = m_Model->index(i,3,QModelIndex());
        value = m_Model->item(i, 3)->text().toFloat();
        DWORD *valuetemp;
        valuetemp=(DWORD*)&value;
        message.data += dwordToByte(*valuetemp);
        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETCOMSET,i,0,m_Model->item(i, 3)->text().toUtf8(),0));
    }


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+88,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


    emit sendComSETMessage(message);

    qDebug()<<message.data.toHex();

}

void  KeyviaSettings3Widget::receiveComSETMessage(TRXMessage message)
{
    if (message.id == ID_GETPUBLICSET)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13],data[14]);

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

            float fValue;

            for(WORD i = 0; i < wComSETRowCount; i++)
            {

                memcpy(&fValue, cacheComSETData.data()+ 4 *i, 4);
                m_Model->item(i, 3)->setText(QString::number((double)fValue, 'f', wComSETDecslist.at(i)));

                comsetDataFromList.append(m_Model->item(i, 3)->text());

            }

            bGetDataFromComSet=true;
//            if(!pBtnSave->isEnabled())
//                pBtnSave->setEnabled(true);
        }
    }
    else if (message.id == ID_SETPUBLICSET)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13],data[14]);
        WORD wCount = MAKEWORD(data[15],data[16]);

        if (0x20 == (data[10]&0x20))
        {
            NoteBox(QString(""),tr("Save General settings failed.Please check."),this,QMessageBox::Information);
            return;
        }

        if (wStart + wCount == wComSETRowCount)
        {
            getComSETValue();
            NoteBox(QString(""),tr("Save General settings successfully."),this,QMessageBox::Information);

            pBtnRefresh->setEnabled(true);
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
void  KeyviaSettings3Widget::receiveSETMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(message.id == ID_GETSETAREA)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        activeArea = MAKEWORD(data[13], data[14]);

        //2018.4.3 zjm 修改界面显示为1-4
        currentSettinglabel->setText(tr("Activate group: ") + QString::number(activeArea+1));

        targetArea = activeArea;

        if(targetArea <= KF13_MAX_GROUP_NUM)
        {
            setsCombBox->setCurrentIndex(targetArea);
            emit setsCombBox->currentIndexChanged(targetArea);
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
            return;
        }

        if (targetArea != MAKEWORD(data[13], data[14]))
        {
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
                return;
            }

            if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
            {

                if(cacheSETData.length()!=4*moduleobject->KF130_SETList.length())
                    NoteBox(QString(""),tr("Data Error"),this,QMessageBox::Information);


               // qDebug()<<cacheSETData.toHex();


                memset(cfgStatusNew,0,sizeof(cfgStatusNew));

                for(int i=0;i<wCfgCount;i++)
                {
                    if(i>=128)
                        continue;

                    if(4*moduleobject->KF130_SETList.length()-4*wCfgCount+4*i+3>cacheSETData.length())
                        continue;

                    float fValue;
                    memcpy(&fValue, (cacheSETData.data()+ 4*moduleobject->KF130_SETList.length()-4*wCfgCount+4*i), 4);

                    cfgStatusNew[i]=fValue;
                }

                QByteArray modData;
                modData.resize(8);
                memset(modData.data(),0,8);
                cacheSETData.insert(0,modData);//保持兼容性


                groupwidget2->loadCfg(cfgStatusNew,wCfgItemCount,TYPE_NEW_CFG_VERSION);
                groupwidget2->loadSettingDatas(&cacheSETData,TYPE_NEW_CFG_VERSION);
                groupwidget2->zoneEnableRefreshSlot();


                for(int i=0;i<moduleobject->KF130_SETList.length();i++)
                {
                    float fValue;
                    memcpy(&fValue, (cacheSETData.data()+ (4 * (i))), 4);

                }
            }
            else
            {
                memcpy(cfgStatus,  cacheSETData.data(), 4*wCfgItemCount);
                groupwidget2->loadCfg(cfgStatus,wCfgItemCount);
                groupwidget2->loadSettingDatas(&cacheSETData);
                groupwidget2->zoneEnableRefreshSlot();
            }

            DWORD dwCfgValue = 0;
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
            bGetDataFromPubSet=true;

//            if(!pBtnSave->isEnabled())
//                pBtnSave->setEnabled(true);
        }
    }
    else if (message.id == ID_SETSET)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[15],data[16]);
        WORD wCount = MAKEWORD(data[17],data[18]);

        if (0x20 == (data[10]&0x20))
        {
            NoteBox(QString(""),tr("Save settings failed.Please check."),this,QMessageBox::Information);

            groupwidget2->deleteAttributePageForVld();

            return;
        }



            if (wStart + wCount == wAllItemCount)
            {
                pBtnRefresh->setEnabled(true);
                timeoutWhenPressPBtnSave=0;

                if((groupwidget2->bShouldBeRestartForVLD)&&(isdcp3vld))
                {
                    QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Save settings successfully\n.Restart is Required, Restart Now?"), QMessageBox::Yes | QMessageBox::No, NULL);

                    ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);

                    messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                    messagea->button(QMessageBox::Yes)->setFixedHeight(40);
                    messagea->button(QMessageBox::No)->setText(tr("No"));
                    messagea->button(QMessageBox::No)->setFixedHeight(40);


                    messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                    messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");

                    connect(messagea->button(QMessageBox::Yes),SIGNAL(clicked(bool)),this,SLOT(rebootTheDevice()));
                    messagea->show();
                }
                else
                {
                    NoteBox(QString(""),tr("Save settings successfully."),this,QMessageBox::Information);
                }

                groupwidget2->deleteAttributePageForVld();

                getCurrentSETValue();

            }
            else
            {
                sleep(2);




                if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
                {
//qDebug()<<"set";
                    if (wStart + wCount  + PREFRAME_MAX_SETCOUNT <= wAllItemCount)
                    {
                        setCurrentSETValue(wStart + wCount, PREFRAME_MAX_SETCOUNT);
                    }
                    else
                    {
                        setCurrentSETValue(wStart + wCount, wAllItemCount - (wStart + wCount));

                    }
                }
                else
                {
                    if (wStart + wCount  + PREFRAME_MAX_SETCOUNT <= wAllItemCount)
                        setCurrentSETValue(wStart + wCount, PREFRAME_MAX_SETCOUNT);
                    else

                        setCurrentSETValue(wStart + wCount, wAllItemCount - (wStart + wCount));
                }
            }

    }
    else if (message.id == ID_COPYSETAREA)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            NoteBox(QString(""),tr("Copy setting group error."),this,QMessageBox::Information);
            return;
        }
        BYTE source = data[14];
        BYTE start = data[15];
        BYTE end = data[16];
        QString str = tr("COPY ")+ QString::number(source) + tr("success:From") +
                QString::number(start) + tr(" to ")
                + QString::number(end);
        NoteBox(QString(""),tr("Copy setting group successfully."),this,QMessageBox::Information);
    }
    else if (message.id == ID_SETSETAREA)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            NoteBox(QString(""),tr("Set Active Group  error."),this,QMessageBox::Information);
            return;
        }

        WORD area = MAKEWORD(data[13], data[14]);
        QString str = tr("SettingArea set:")+ QString::number(area) +tr("success");

        NoteBox(QString(""),tr("Set Active Group successfully."),this,QMessageBox::Information);

        getActiveSETArea();
    }

}
void  KeyviaSettings3Widget::rebootTheDevice()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;
    message.data[0] = 0;
    emit sendSETMessage(message);
}


//申请当前定值区号
void  KeyviaSettings3Widget::getActiveSETArea()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETSETAREA;

    emit sendSETMessage(message);
}
//申请当前定值值
void  KeyviaSettings3Widget::getCurrentSETValue()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETSET;
    message.data[0] = LOBYTE(targetArea);
    message.data[1] = HIBYTE(targetArea);
    message.data[2] = 0;
    message.data[3] = 0;

    emit sendSETMessage(message);

    groupwidget2->bShouldBeRestartForVLD=false;
}
//申请当前定值值
void  KeyviaSettings3Widget::getCurrentConfigWord()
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
void  KeyviaSettings3Widget::setCurrentSETArea(WORD area)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETSETAREA;
    //2018.4.3 zjm 修改界面显示为1-4
    message.data[0] = LOBYTE(area);
    message.data[1] = HIBYTE(area);

    emit sendSETMessage(message);
}
//设置当前定值值
void  KeyviaSettings3Widget::setSETValue()
{
}

void  KeyviaSettings3Widget::setCurrentSETValue(WORD start, WORD count)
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


    QByteArray log;

//    qDebug()<<(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)<<moduleobject->GetVersion();

/* start case 1 */

  //  qDebug()<<message.data.toHex();

    if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
    {
            for (int i = start; i < (start + count); i++)
            {
//先获取当前记录的定值，注意:"+8"的原因是为了和原来的代码兼容，特意在pSETDatas加了8个字节
                memcpy(&value, (groupwidget2->pSETDatas->data()+ (4 * i))+8, 4);

//处理三态配置字
                if(i>(moduleobject->m_T130_RelayDispTable.wSETCount-moduleobject->m_T130_RelayDispTable.wConfigWordCount-1))
                {

                    int row=moduleobject->m_T130_RelayDispTable.wConfigWordCount-(moduleobject->m_T130_RelayDispTable.wSETCount-i)+1;

                    if((row < groupwidget2->wGroupRowCount)&&(row>0))
                    {

                        if(NULL != groupwidget2->m_ModelprotectionGroup->item(row,2))
                        {
                            QByteArray cfgworddata;
                            cfgworddata.resize(4);
                            memset(cfgworddata.data(),0,4);

                            if (tr("OFF") ==groupwidget2->m_ModelprotectionGroup->item(row,2)->text() )
                            {
                                cfgworddata=floatToByte(0);
                                log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSYSTEMSET,row,LOG_VALUE_BASE+8,"",0));

                            }
                            else if(tr("ON") == groupwidget2->m_ModelprotectionGroup->item(row,2)->text())
                            {

                                cfgworddata=floatToByte(1);
                                log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSYSTEMSET,row,LOG_VALUE_BASE+9,"",0));
                            }
                            else if(tr("Test") == groupwidget2->m_ModelprotectionGroup->item(row,2)->text())
                            {

                                cfgworddata=floatToByte(2);
                                log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSYSTEMSET,row,LOG_VALUE_BASE+9,"",0));
                            }

                            message.data += cfgworddata;
//
                           // qDebug()<<row<<cfgworddata.toHex();
                        }
                    }
                }
//处理子页面数据
                else
                {

                if(groupwidget2->bFunctionFrameOvercurrent1 || groupwidget2->bFunctionFrameOvercurrent2||groupwidget2->bFunctionFrameOvercurrent3)
                {
                    if(true)
                    {
                        //用m记录的是列表的行号，j记录的是显示的setshowlist的号
                        for(int j = 0; j < groupwidget2->setsshowlist.length();j++)
                        {

                            if(groupwidget2->setsshowlist.at(j) == i)
                            {
                                if(isdcp3vld)
                                {
                                    if(j == 1)
                                    {
                                        if(!groupwidget2->bDisplaySettingByDefine)
                                            value = groupwidget2->pLineEditAttrCustomizeNumer->value();
                                        else
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    }
                                    else if(j < 1)
                                    {
                                        value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    }
                                    else if( j > 1)
                                    {
                                        if(!groupwidget2->bDisplaySettingByDefine)
                                            value = groupwidget2->m_ModelAttributeT->item(j-1,1)->text().toFloat();
                                        else
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    }
                                    log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));
                                    break;
                                }
                                else
                                {

                                    bool enable=false;
                                    QStringList currentMPUVersionStrlist;
                                    currentMPUVersionStrlist=iMPUVersionStr.split(".");
                                    if(currentMPUVersionStrlist[0]!="")
                                        enable=true;
                                    else
                                    {
                                        if(iMPUVersion>=10118)
                                            enable=true;
                                    }

                                    if(!enable)
                                    {


                                        if(j == 3)
                                        {
                                            value = groupwidget2->pLineEditAttrCustomizeNumer->value();
                                        }
                                        else if(j < 3)
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                        }
                                        else if( j > 3)
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j-1,1)->text().toFloat();
                                        }

                                        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));
                                    }
                                    else
                                    {
                                        if((j==groupwidget2->zoneEnableLine)||(j==groupwidget2->ActionModeLine))
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toInt();
                                        }
                                        else
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                        }
                                        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        for(int j = 0; j < groupwidget2->setsshowFramelist.length();j++)
                        {

                            if(groupwidget2->setsshowFramelist.at(j) == i)
                            {
                                if(j < 2)
                                {
                                    value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));
                                }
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
                            //qDebug()<<"******"<<i<<value;

                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                            log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));
                            break;
                        }
                    }
                }

                DWORD *valuetemp;
                valuetemp=(DWORD*)&value;
                message.data += dwordToByte(*valuetemp);


                //qDebug()<<i<<dwordToByte(*valuetemp).toHex();

            }
            }
        if(log.length()>0)
        {

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+89,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        }

    }




/*end case 1*/
    if(moduleobject->GetVersion()<=MIN_SETTING_CFG_VERSION)
    {

        if (start == 0)
        {

          // qDebug()<<"******************"<<start;

            memset(cfgStatus,0,wCfgItemCount*4);

            for(int i = 0; i < groupwidget2->wGroupRowCount-1; i++)
            {
                if(NULL != groupwidget2->m_ModelprotectionGroup->item(i+1,2))
                {
                    if (tr("OFF") ==groupwidget2->m_ModelprotectionGroup->item(i+1,2)->text() )
                    {
                        cfgStatus[i/8] &= ~(0x1 << (i%8));

                        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSYSTEMSET,i,LOG_VALUE_BASE+8,"",0));

                    }
                    else if(tr("ON") == groupwidget2->m_ModelprotectionGroup->item(i+1,2)->text())
                    {
                        cfgStatus[i/8] |= (0x1 << (i%8));
                        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSYSTEMSET,i,LOG_VALUE_BASE+9,"",0));
                    }
                }
            }
            QByteArray cfgworddata((char*)cfgStatus, wCfgItemCount*4);
            message.data += cfgworddata;


            start += 1;
            for (int i = start; i < (count + 1 - wCfgItemCount); i++)
            {
                memcpy(&value, ((groupwidget2->pSETDatas->data())+ (4 * i)), 4);
                if(groupwidget2->bFunctionFrameOvercurrent1 || groupwidget2->bFunctionFrameOvercurrent2||groupwidget2->bFunctionFrameOvercurrent3)
                {
                    if(true)
                    {
                        //用m记录的是列表的行号，j记录的是显示的setshowlist的号
                        for(int j = 0; j < groupwidget2->setsshowlist.length();j++)
                        {
                            if(groupwidget2->setsshowlist.at(j) == i)
                            {
                                if(isdcp3vld)
                                {
                                    if(j == 1)
                                    {
                                        if(!groupwidget2->bDisplaySettingByDefine)
                                            value = groupwidget2->pLineEditAttrCustomizeNumer->value();
                                        else
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();

                                        if((isdcp3vld)&&(groupwidget2->bFunctionFrameOvercurrent3)&&(groupwidget2->iDisplayTypeForVLDxml==2))
                                        {
                                            value = groupwidget2->pLineEditAttrCustomizeNumer->value();
                                        }
                                    }
                                    else if(j < 1)
                                    {
                                        value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    }
                                    else if( j > 1)
                                    {
                                        if(!groupwidget2->bDisplaySettingByDefine)
                                           value = groupwidget2->m_ModelAttributeT->item(j-1,1)->text().toFloat();
                                        else
                                           value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    }

                                    log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowFramelist.at(j),0,QString::number(value).toUtf8(),0));
                                    break;
                                }
                                else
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

                                    if(!enable)
                                    {
                                        if(j == 3)
                                        {
                                            value = groupwidget2->pLineEditAttrCustomizeNumer->value();
                                        }
                                        else if(j < 3)
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                        }
                                        else if( j > 3)
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j-1,1)->text().toFloat();
                                        }

                                        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowFramelist.at(j),0,QString::number(value).toUtf8(),0));
                                    }
                                    else
                                    {
                                        if((j==groupwidget2->zoneEnableLine)||(j==groupwidget2->ActionModeLine))
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toInt();
                                        }
                                        else
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                        }

                                        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowFramelist.at(j),0,QString::number(value).toUtf8(),0));
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        for(int j = 0; j < groupwidget2->setsshowFramelist.length();j++)
                        {


                            if(groupwidget2->setsshowFramelist.at(j) == i)
                            {
                                if(j < 3)
                                {
                                    value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();

                                    log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowFramelist.at(j),0,QString::number(value).toUtf8(),0));
                                }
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
                           value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                           log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,i,0,QString::number(value).toUtf8(),0));
                            break;
                        }
                    }
                }
                DWORD *valuetemp;
                valuetemp=(DWORD*)&value;
                message.data += dwordToByte(*valuetemp);
            }
        }
        else
        {
            start = start - wCfgItemCount + 1;
            for (int i = start; i < (start + count); i++)
            {
                memcpy(&value, ((groupwidget2->pSETDatas->data())+ (4 * i)), 4);
                if(groupwidget2->bFunctionFrameOvercurrent1 || groupwidget2->bFunctionFrameOvercurrent2||groupwidget2->bFunctionFrameOvercurrent3)
                {
                    if(true)
                    {
                        //用m记录的是列表的行号，j记录的是显示的setshowlist的号
                        for(int j = 0; j < groupwidget2->setsshowlist.length();j++)
                        {

                            if(groupwidget2->setsshowlist.at(j) == i)
                            {
                                if(isdcp3vld)
                                {
                                    if(j == 1)
                                    {
                                        if(!groupwidget2->bDisplaySettingByDefine)
                                            value = groupwidget2->pLineEditAttrCustomizeNumer->value();
                                        else
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    }
                                    else if(j < 1)
                                    {
                                        value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    }
                                    else if( j > 1)
                                    {
                                        if(!groupwidget2->bDisplaySettingByDefine)
                                            value = groupwidget2->m_ModelAttributeT->item(j-1,1)->text().toFloat();
                                        else
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    }
                                    log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));
                                    break;
                                }
                                else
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

                                    if(!enable)
                                    {


                                        if(j == 3)
                                        {
                                            value = groupwidget2->pLineEditAttrCustomizeNumer->value();
                                        }
                                        else if(j < 3)
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                        }
                                        else if( j > 3)
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j-1,1)->text().toFloat();
                                        }

                                        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));
                                    }
                                    else
                                    {
                                        if((j==groupwidget2->zoneEnableLine)||(j==groupwidget2->ActionModeLine))
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toInt();
                                        }
                                        else
                                        {
                                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                        }
                                        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    else
                    {
                        for(int j = 0; j < groupwidget2->setsshowFramelist.length();j++)
                        {

                            if(groupwidget2->setsshowFramelist.at(j) == i)
                            {
                                if(j < 2)
                                {
                                    value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                                    log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));
                                }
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
                            value = groupwidget2->m_ModelAttributeT->item(j,1)->text().toFloat();
                            log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETSET,groupwidget2->setsshowlist.at(j),0,QString::number(value).toUtf8(),0));

                            break;
                        }
                    }
                }

                DWORD *valuetemp;
                valuetemp=(DWORD*)&value;
                message.data += dwordToByte(*valuetemp);

            }
        }

     //  qDebug()<<message.data.toHex();

        if(log.length()>0)
        {
            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+89,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        }

    }


   // qDebug()<<message.data.toHex();

    emit sendSETMessage(message);

}
//拷贝定值
void  KeyviaSettings3Widget::copySETAreas(BYTE source,BYTE targe_start,BYTE target_end)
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
void  KeyviaSettings3Widget::cellComsetTableClicked(QModelIndex item)
{
    int row = item.row();
    if(row < 0)
        return;
}
void  KeyviaSettings3Widget::cellComsetTableCurrentChanged(QModelIndex current,QModelIndex previous)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;
    QModelIndex item = current;
    int column = item.column();

    int row = item.row();
    info->setHidden(false);

    QTimer::singleShot(300,this,SLOT(fixVerticalScrollBar()));

    if(row < 0)
        return;
    if(column == 1)
        info->setText(m_Model->item(row,1)->text());
    else if(column == 4)
        info->setText(m_Model->item(row,4)->text());
    else
        info->setText(m_Model->item(row,1)->text() + "    "+m_Model->item(row,4)->text());

}
void  KeyviaSettings3Widget::showInfo(QString str)
{
    info->setHidden(false);

    info->setText(str);
    if(info->text()=="")
        info->setHidden(true);
    else
    {
        info->setHidden(false);
        QTimer::singleShot(300,this,SLOT(fixVerticalScrollBar()));
    }
}
void  KeyviaSettings3Widget::fixVerticalScrollBar()
{

    if(groupwidget2->protectionGroupTableWidget->currentIndex().row()+1==groupwidget2->protectionGroupTableWidget->model()->rowCount())
    {
        groupwidget2->protectionGroupTableWidget->verticalScrollBar()->setValue(0);
        groupwidget2->protectionGroupTableWidget->verticalScrollBar()->setValue(groupwidget2->protectionGroupTableWidget->currentIndex().row());
    }

    if(comsetwidget->currentIndex().row()+1==comsetwidget->model()->rowCount())
    {
        comsetwidget->verticalScrollBar()->setValue(0);
        comsetwidget->verticalScrollBar()->setValue(comsetwidget->currentIndex().row());
    }
}

void  KeyviaSettings3Widget::checkedBtnCopy()
{

    KeyviaSettingCopyFrame *dlg  = new KeyviaSettingCopyFrame(this);
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    dlg->setGeometry(90,120,300,240);
    dlg->show();
    dlg->setupCurrentAreaLineEdit(activeArea);

    connect(dlg,SIGNAL(copySignalSettingSlot(BYTE,BYTE,BYTE)),this,SLOT(SettingSlotcopySignal(BYTE,BYTE,BYTE)));
    connect(dlg,SIGNAL(dialogClosed()),this,SLOT(childWidgetClosed()));

    setsCombBox->setEnabled(false);
    QTabWorkArea->setEnabled(false);
    pBtnCopy->setEnabled(false);
    pBtnSwitch->setEnabled(false);
    pBtnSave->setEnabled(false);
    pBtnRefresh->setEnabled(false);
    dlg->setEnabled(true);

}
void  KeyviaSettings3Widget::checkedBtnSwitch()
{
    KeyviaSettingSwitchFrame *dlg  = new KeyviaSettingSwitchFrame(this);
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    dlg->setGeometry(90,160,300,180);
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

}

void  KeyviaSettings3Widget::targetAreaChanged(int area)
{

    if((area>=0)&&(area<=KF13_MAX_GROUP_NUM))
    {
        if((area>setsCombBox->count()-1)&&(area<KF13_MAX_GROUP_NUM))
            QTabWorkArea->setTabText(0,QString(tr("Group")+"--"));
        else
        {
            targetArea = area;
            QTabWorkArea->setTabText(0,QString(tr("Group")) +QString::number(targetArea+1));
            getCurrentSETValue();
        }
    }
    else
    {
        QTabWorkArea->setTabText(0,QString(tr("Group")+"--") );
    }
}
void  KeyviaSettings3Widget::SettingSlotcopySignal(BYTE from,BYTE start,BYTE end)
{
    copySETAreas(from,start,end);
}

void  KeyviaSettings3Widget::SettingSlotsetSiganl(WORD area)
{
    setCurrentSETArea(area);
}
void  KeyviaSettings3Widget::initWidgetData()
{
    if (isConnectedToService ==true)
    {
        getComSETValue();
        getActiveSETArea();
        pTimerGetDataFromMpu->start(5000);

    }

}
void  KeyviaSettings3Widget::childWidgetClosed()
{

    info->setText("");
    setsCombBox->setEnabled(true);
    QTabWorkArea->setEnabled(true);
    pBtnCopy->setEnabled(true);
    pBtnSwitch->setEnabled(true);

    if((0 == QTabWorkArea->currentIndex()&&bGetDataFromPubSet)||(1 == QTabWorkArea->currentIndex()&&bGetDataFromComSet))
       pBtnSave->setEnabled(true);
    pBtnRefresh->setEnabled(true);
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
}

bool KeyviaSettings3Widget::eventFilter(QObject *obj, QEvent *event)
{

    if(pNumWidget->isVisible())
    {
        return true;
    }

    if(!bFinishLoadWidget)
       return QWidget::eventFilter(obj,event);

    if((obj == comsetwidget)&&(comsetwidget->isVisible()))
    {

        if(event->type() == QEvent::FocusIn)
        {
            bFocusInComsetTable=true;
        }

        if(event->type() == QEvent::FocusOut)
        {
            comsetwidget->clearSelection();
        }
        if(event->type() == QEvent::KeyRelease)
        {
            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);

            if(key_event->key() == Qt::Key_Tab)
            {
                if(comsetwidget->hasFocus())
                {
                    if(bFocusInComsetTable)
                    {
                        bFocusInComsetTable=false;
                        QModelIndex s;
                        s = m_Model->index(0,1,QModelIndex());
                        comsetwidget->setCurrentIndex(s);
                        comsetwidget->selectRow(comsetwidget->currentIndex().row());
                        return true;
                    }else
                    {
                        bFocusInComsetTable=false;
                        comsetwidget->clearSelection();
                        pBtnCopy->setFocus();
                        return true;
                    }
                    return true;
                }

            }
        }

    }

    return QWidget::eventFilter(obj,event);

}
void  KeyviaSettings3Widget::keyPressEvent(QKeyEvent *event)
{
    if(!bFinishLoadWidget)
       return;

    if(pNumWidget->isVisible())
    {
        return;
    }
    else
    {
        }
     switch (event->key())
     {
     case Qt::Key_Tab://数字键盘的Enter键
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

         default:
         break;
     }
}
void  KeyviaSettings3Widget::keyReleaseEvent(QKeyEvent *event)
{

    if(!bFinishLoadWidget)
       return;

    if(pNumWidget->isVisible())
    {
        return;
    }
    else
    {
     }
     switch (event->key())
     {
     case Qt::Key_ChannelUp:
     case Qt::Key_ChannelDown:
         break;
     case Qt::Key_Tab://数字键盘的Tab键
         break;
     case Qt::Key_Return://数字键盘的Enter键

     case Qt::Key_Enter://Enter键
     {
         if(pNumWidget->isVisible())
             return;
         if(groupwidget2->protectionGroupTableWidget->hasFocus())
         {

             if(groupwidget2->protectionGroupTableWidget->selectionModel()->currentIndex().column()==1)
                 emit groupwidget2->protectionGroupTableWidget->clicked(
                         groupwidget2->protectionGroupTableWidget->selectionModel()->currentIndex());
             else if (groupwidget2->protectionGroupTableWidget->selectionModel()->currentIndex().column()==2)
             {
                 if(b_protectionGroupTable)
                 {
                     emit groupwidget2->protectionGroupTableWidget->edit(groupwidget2->protectionGroupTableWidget->selectionModel()->currentIndex());
                     b_protectionGroupTable=false;
                 }

                 else
                 {
                     b_protectionGroupTable=true;
                     emit groupwidget2->protectionGroupTableWidget->setCurrentIndex(groupwidget2->protectionGroupTableWidget->selectionModel()->currentIndex());
                 }
             }
         }
         else if(groupwidget2->protectionAttributeTableWidget->hasFocus())
         {
             if(b_protectionAttributeTable)
             {
                 b_protectionAttributeTable=false;
                 emit groupwidget2->protectionAttributeTableWidget->edit(
                         groupwidget2->protectionAttributeTableWidget->selectionModel()->currentIndex());
             }
             else
             {
                 b_protectionAttributeTable=true;
                 emit groupwidget2->protectionAttributeTableWidget->setCurrentIndex(
                         groupwidget2->protectionAttributeTableWidget->selectionModel()->currentIndex());
             }

         }
         else if(comsetwidget->hasFocus())
         {
           if(b_comsetwidgetTable)
           {
               b_comsetwidgetTable=false;
               comsetwidget->edit(comsetwidget->selectionModel()->currentIndex());
           }
           else
           {
              b_comsetwidgetTable=true;
              comsetwidget->setCurrentIndex(comsetwidget->selectionModel()->currentIndex());

           }
         }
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
bool KeyviaSettings3Widget::event(QEvent *e)
{
    if(pNumWidget->isVisible())
    {
        return true;
    }
    else
    {
    }
    if(e->type() == QEvent::KeyRelease)
    {
        QKeyEvent *key_event = static_cast<QKeyEvent*>(e);
        if(key_event->key() == Qt::Key_Return)
        {
        }
    }
    else     if(e->type() == QEvent::KeyPress)
    {
        QKeyEvent *key_event = static_cast<QKeyEvent*>(e);
        if(key_event->key() == Qt::Key_Return)
        {
        }
    }
    return QWidget::event(e);
}

void  KeyviaSettings3Widget::timerRefreshSlot()
{
    if(timeoutWhenPressPBtnSave>1)
    {
        timeoutWhenPressPBtnSave--;
    }
    else if(timeoutWhenPressPBtnSave==1)
    {
        timeoutWhenPressPBtnSave=0;
        pBtnRefresh->setEnabled(true);

    }

    if((0 == QTabWorkArea->currentIndex()&&bGetDataFromPubSet)||(1 == QTabWorkArea->currentIndex()&&bGetDataFromComSet))
        pBtnSave->setEnabled(true);



}

