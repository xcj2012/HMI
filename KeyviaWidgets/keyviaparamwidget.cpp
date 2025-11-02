#include "keyviaparamwidget.h"
KeyviaParamWidget::KeyviaParamWidget(QWidget *parent) :
    QWidget(parent)
{
    setupOtherWidget();

}

void KeyviaParamWidget::setupOtherWidget()
{
    otherLayout = new QVBoxLayout(this);
    setLayout(otherLayout);

    setContentsMargins(0,0,0,0);
    otherLayout->setContentsMargins(0,0,0,0);

    otherTabWidget = new QTabWidget(this);
    otherLayout->addWidget(otherTabWidget);


    BIWidget = new QWidget(this);
    otherTabWidget->addTab(BIWidget,tr("Digital Input"));

    RCWidget = new QWidget(this);
    otherTabWidget->addTab(RCWidget,tr("RC timer pulse"));

    EnergyWidget = new QWidget(this);
    otherTabWidget->addTab(EnergyWidget,tr("Original Energy"));

    LCDWidget = new QWidget(this);
    otherTabWidget->addTab(LCDWidget,tr("LCD Backlight"));


    setupOtherBIWidget();
    setupOtherRCWidget();
    setupOtherEnergyWidget();
    setupOtherLCDWidget();

}
void KeyviaParamWidget::setupOtherDataWidget()
{
    setupOtherBIDataWidget();
    setupOtherRCDataWidget();
    setupOtherEnergyDataWidget();
    setupOtherLCDDataWidget();
}

void KeyviaParamWidget::setupOtherBIWidget()
{

    QVBoxLayout *BIVLayout = new QVBoxLayout(this);
    BIVLayout->setContentsMargins(0,0,0,0);
    BIWidget->setLayout(BIVLayout);
    BITable =  new KeyviaTableWidget(this);
    BIVLayout->addWidget(BITable);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnBIRefresh  = new QPushButton(this);
    pBtnBIRefresh->setText(tr("Refresh"));
    pBtnBIRefresh->setFixedWidth(70);
    pBtnBISave  = new QPushButton(this);
    pBtnBISave->setText(tr("Save"));
    pBtnBISave->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnBIRefresh);
    pPbtnHBox->addWidget(pBtnBISave);
    pPbtnHBox->addStretch();
    BIVLayout->addLayout(pPbtnHBox);

    connect(pBtnBIRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnBIRefresh_clicked()));
    connect(pBtnBISave ,SIGNAL(clicked()),this,SLOT(on_pBtnBISave_clicked()));


    wBIRowCount = moduleobject->KF130_BIList.length();
    wBIColCount = 5;
    qDebug() << QString::number(wBIRowCount);

    BITable->setColumnCount(wBIColCount);
    BITable->setRowCount(wBIRowCount);

    //设置表头
    QStringList headers;
    headers<<tr("No.")<<tr("DI Name")<< tr("SOE") << tr("Inverse") << tr("Filter(ms)") ;
    BITable->setHorizontalHeaderLabels(headers);
    BITable->verticalHeader()->setHidden(true);

    BITable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    BITable->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    //增宽滑动条的宽度
    BITable->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    BITable->horizontalHeader()->setStretchLastSection(true);

    //设置列宽
    BITable->setColumnWidth(0,35);
    BITable->setColumnWidth(1,135);
    BITable->setColumnWidth(2,90);
    BITable->setColumnWidth(3,75);
    BITable->setColumnWidth(4,80);


}
//void KeyviaParamWidget::setupOtherBIDataWidget()
//{
//    dwBIFrameCount = 0;
//    //计算帧的个数
//    if (wBIRowCount <= PREFRAME_MAXCOUNT)
//    {
//        isBIParamMultiFrame = false;
//    }
//    else
//    {
//        isBIParamMultiFrame = true;
//    }

//    //ui->pushButtonSet->setDisabled(true);
//    QList<TParaDispAll> *nameList = &(moduleobject->BIDispList);
//    TParaDispAll biName;
//    QListIterator<TParaDispAll> nameIterator(*nameList);

//    if(isKF13Device(strCurrentDeviceName))
//    {
//        QList<T130_BIPara> *list = &(moduleobject->KF130_BIList);


//        //初始化数据
//        T130_BIPara biPara;

//        QListIterator<T130_BIPara> i(*list);

//        int n = 0;
//        QTableWidgetItem *item;
//        KeyviaComboBox *comBox;
//        while(i.hasNext())
//        {
//            biPara = i.next();
//            QString str = QString::number(n+1);
//            KeyviaLabel *name = new KeyviaLabel(this);
//            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
//            name->setText(str);

//            BITable->setCellWidget(n, 0, name);
//            connect(name,SIGNAL(clicked()),BITable,SLOT(myselectRow()));
//            if (nameIterator.hasNext())
//            {
//                biName = nameIterator.next();
//                //item = new QTableWidgetItem(loadQStringDateFromGBK(biName.strCHName));
//                if (g_dbTranslator.m_bIsDBTransOk == true)
//                {
//                    str = loadQStringDateFromGBK(g_dbTranslator.GetBITr(n));
//                    //ui->tableWidget->setItem(n,0,new QTableWidgetItem(QString(g_dbTranslator.GetBITr(n))));
//                }
//                else
//                {
//                    str = loadQStringDateFromGBK(biName.strCHName);
//                    //ui->tableWidget->setItem(n,0,new QTableWidgetItem(QString(biParaDsip.strCHName)));
//                }
//                name = new KeyviaLabel(this);
//                name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
//                name->setText(str);

//                BITable->setCellWidget(n, 1, name);
//                connect(name,SIGNAL(clicked()),BITable,SLOT(myselectRow()));
//            }
//            else
//            {
//                str = "";
//                name = new KeyviaLabel(this);
//                name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
//                name->setText(str);

//                BITable->setCellWidget(n, 1, name);
//                connect(name,SIGNAL(clicked()),BITable,SLOT(myselectRow()));
//            }
//            comBox = new KeyviaComboBox(this->parentWidget());
//            comBox->setRot((KeyviaComboBox::WIDGETROT)(pglobal->getRot()));
//            comBox->addItem(tr("Enable"));
//            comBox->addItem(tr("Disable"));
//            BITable->setCellWidget(n,2,comBox);
//            connect(comBox,SIGNAL(clicked()),BITable,SLOT(myselectRow()));

//            comBox = new KeyviaComboBox(this->parentWidget());
//            comBox->setRot((KeyviaComboBox::WIDGETROT)(pglobal->getRot()));
//            comBox->addItem(tr("Yes"));
//            comBox->addItem(tr("No"));
//            BITable->setCellWidget(n,3,comBox);
//            connect(comBox,SIGNAL(clicked()),BITable,SLOT(myselectRow()));

//            KeyviaLineEdit *pline = new KeyviaLineEdit(this);
//            //pline->setText(str);
//            BITable->setCellWidget(n , 4,pline);
//            pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
//            pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
//            pline->installEventFilter(this->parentWidget()->parentWidget());
//            connect(pline,SIGNAL(clicked()),BITable,SLOT(myselectRow()));

////            item = new QTableWidgetItem(tr("ms"));
////            item->setTextColor(QColor(0, 0, 255));
////            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
////            item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
////            BITable->setItem(n, 5, item);

//            n++;
//        }
//    }

//}
void KeyviaParamWidget::setupOtherBIDataWidget()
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

    //ui->pushButtonSet->setDisabled(true);


    if(isKF13Device(strCurrentDeviceName))
    {
        QList<T130_BIPara> *list = &(moduleobject->KF130_BIList);


        //初始化数据
        T130_BIPara biPara;

        QListIterator<T130_BIPara> i(*list);

        int n = 0;
        QTableWidgetItem *item;
        KeyviaComboBox2 *comBox;
        while(i.hasNext())
        {
            biPara = i.next();
            QString str = QString::number(n+1);
            KeyviaLabel *name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(str);

            BITable->setCellWidget(n, 0, name);
            connect(name,SIGNAL(clicked()),BITable,SLOT(myselectRow()));
//            if (nameIterator.hasNext())
//            {
//                biName = nameIterator.next();
                //item = new QTableWidgetItem(loadQStringDateFromGBK(biName.strCHName));
//                if (g_dbTranslator.m_bIsDBTransOk == true)
//                {
//                    str = loadQStringDateFromGBK(g_dbTranslator.GetBITr(n));
//                    //ui->tableWidget->setItem(n,0,new QTableWidgetItem(QString(g_dbTranslator.GetBITr(n))));
//                }
//                else
//                {
//                    str = loadQStringDateFromGBK(biName.strCHName);
//                    //ui->tableWidget->setItem(n,0,new QTableWidgetItem(QString(biParaDsip.strCHName)));
//                }
//                name = new KeyviaLabel(this);
//                name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
//                name->setText(str);

//                BITable->setCellWidget(n, 1, name);
//                connect(name,SIGNAL(clicked()),BITable,SLOT(myselectRow()));
//            }
//            else
//            {
//                str = "";
//                name = new KeyviaLabel(this);
//                name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
//                name->setText(str);

//                BITable->setCellWidget(n, 1, name);
//                connect(name,SIGNAL(clicked()),BITable,SLOT(myselectRow()));
//            }

            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                str = QString::fromUtf8(g_dbTranslator.GetBITr(n));
                //ui->tableWidget->setItem(n,0,new QTableWidgetItem(QString(g_dbTranslator.GetBITr(n))));
            }
            else
            {
                QByteArray arry;
                arry.append(moduleobject->KF130_BIList.at(n).strCHName,32);
                str = loadQStringDateFromGBK(arry);
            }

            name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(str);

            BITable->setCellWidget(n, 1, name);
            connect(name,SIGNAL(clicked()),BITable,SLOT(myselectRow()));
            comBox = new KeyviaComboBox2(this->parentWidget());
            comBox->addItem(tr("Enable"));
            comBox->addItem(tr("Disable"));
            BITable->setCellWidget(n,2,comBox);
            connect(comBox,SIGNAL(clicked()),BITable,SLOT(myselectRow()));

            comBox = new KeyviaComboBox2(this->parentWidget());
            comBox->addItem(tr("Yes"));
            comBox->addItem(tr("No"));
            BITable->setCellWidget(n,3,comBox);
            connect(comBox,SIGNAL(clicked()),BITable,SLOT(myselectRow()));

            KeyviaLineEdit *pline = new KeyviaLineEdit(this);
            //pline->setText(str);
            BITable->setCellWidget(n , 4,pline);
            pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            pline->installEventFilter(this->parentWidget()->parentWidget());
            connect(pline,SIGNAL(clicked()),BITable,SLOT(myselectRow()));

//            item = new QTableWidgetItem(tr("ms"));
//            item->setTextColor(QColor(0, 0, 255));
//            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
//            item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
//            BITable->setItem(n, 5, item);

            n++;
        }
    }

}

void KeyviaParamWidget::setupOtherRCWidget()
{

    QVBoxLayout *RCVLayout = new QVBoxLayout(this);
    RCWidget->setLayout(RCVLayout);
    RCTable =  new KeyviaTableWidget(this);
    RCVLayout->addWidget(RCTable);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnRCRefresh  = new QPushButton(this);
    pBtnRCRefresh->setText(tr("Refresh"));
    pBtnRCRefresh->setFixedWidth(70);
    pBtnRCSave  = new QPushButton(this);
    pBtnRCSave->setText(tr("Save"));
    pBtnRCSave->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnRCRefresh);
    pPbtnHBox->addWidget(pBtnRCSave);
    pPbtnHBox->addStretch();
    RCVLayout->addLayout(pPbtnHBox);


    connect(pBtnRCRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnRCRefresh_clicked()));
    connect(pBtnRCSave ,SIGNAL(clicked()),this,SLOT(on_pBtnRCSave_clicked()));


    wRCRowCount = moduleobject->m_ParaConfigTable.wBOCount;
    //MM?
    wRCColCount = 5;
    wRCColCount = 4;


    RCTable->setColumnCount(wRCColCount);
    RCTable->setRowCount(wRCRowCount);

    //设置表头
    QStringList headers;
    //headers<<tr("No.")<<tr("Name")<< tr("Index") << tr("RC Debounce") << tr("Unit");
    headers<<tr("No.")<<tr("Name")<< tr("Index") << tr("Pulse(ms)");
    RCTable->setHorizontalHeaderLabels(headers);
    RCTable->verticalHeader()->setHidden(true);

    RCTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    RCTable->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    //增宽滑动条的宽度
    RCTable->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    RCTable->horizontalHeader()->setStretchLastSection(true);

    //设置列宽
    RCTable->setColumnWidth(0,35);
    RCTable->setColumnWidth(1,190);
    RCTable->setColumnWidth(2,60);
    RCTable->setColumnWidth(3,90);
}
void KeyviaParamWidget::setupOtherRCDataWidget()
{
    //初始化数据
    T130_BOPara boPara;
    QList<T130_BOPara> *list = &(moduleobject->KF130_BOList);
    QListIterator<T130_BOPara> i(*list);

    int n = 0;
    QTableWidgetItem *item;
    QString strtemp;
    while(i.hasNext())
    {
        boPara = i.next();

        QString str = QString::number(n+1);
        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);

        RCTable->setCellWidget(n, 0, name);
        connect(name,SIGNAL(clicked()),RCTable,SLOT(myselectRow()));

        //item = new QTableWidgetItem(loadQStringDateFromGBK(boPara.strCHName));
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strtemp = (QString::fromUtf8(g_dbTranslator.GetBOTr(n)));
            //ui->tableWidget->setItem(n,0,new QTableWidgetItem(QString(g_dbTranslator.GetBITr(n))));
        }
        else
        {
            strtemp = (loadQStringDateFromGBK(boPara.strCHName));
            //ui->tableWidget->setItem(n,0,new QTableWidgetItem(QString(biParaDsip.strCHName)));
        }
        if (strtemp.isEmpty())
        {
            strtemp = tr("Remote Control ")+ QString::number(n+1);
        }
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(strtemp);

        RCTable->setCellWidget(n, 1, name);
        connect(name,SIGNAL(clicked()),RCTable,SLOT(myselectRow()));


        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(QString(boPara.strSymbol));

        RCTable->setCellWidget(n, 2, name);
        connect(name,SIGNAL(clicked()),RCTable,SLOT(myselectRow()));

        KeyviaLineEdit *pline = new KeyviaLineEdit(this);
        //pline->setText(str);
        RCTable->setCellWidget(n , 3,pline);
        pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        pline->installEventFilter(this->parentWidget()->parentWidget());
        connect(pline,SIGNAL(clicked()),RCTable,SLOT(myselectRow()));

        n++;
    }
}

void KeyviaParamWidget::setupOtherEnergyWidget()
{

    QVBoxLayout *EnergyVLayout = new QVBoxLayout(this);
    EnergyWidget->setLayout(EnergyVLayout);
    EnergyTable =  new KeyviaTableWidget(this);
    EnergyVLayout->addWidget(EnergyTable);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnEnergyRefresh  = new QPushButton(this);
    pBtnEnergyRefresh->setText(tr("Refresh"));
    pBtnEnergyRefresh->setFixedWidth(70);
    pBtnEnergyStop  = new QPushButton(this);
    pBtnEnergyStop->setText(tr("Stop"));
    pBtnEnergyStop->setFixedWidth(70);
    pBtnEnergySave  = new QPushButton(this);
    pBtnEnergySave->setText(tr("Save"));
    pBtnEnergySave->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnEnergyRefresh);
    pPbtnHBox->addWidget(pBtnEnergyStop);
    pPbtnHBox->addWidget(pBtnEnergySave);
    pPbtnHBox->addStretch();
    EnergyVLayout->addLayout(pPbtnHBox);

    pBtnEnergyRefresh->setEnabled(true);
    //pBtnEnergySave->setDisabled(true);
    pBtnEnergyStop->setDisabled(true);

    connect(pBtnEnergyRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnEnergyRefresh_clicked()));
    connect(pBtnEnergySave ,SIGNAL(clicked()),this,SLOT(on_pBtnEnergySave_clicked()));
    connect(pBtnEnergyStop ,SIGNAL(clicked()),this,SLOT(on_pBtnEnergyStop_clicked()));

    pBtnEnergyStop->setVisible(false);

    wEnergyRowCount = moduleobject->m_ParaConfigTable.wCICount;
    wEnergyColCount = 4;


    EnergyTable->setColumnCount(wEnergyColCount);
    EnergyTable->setRowCount(wEnergyRowCount);

    //设置表头
    QStringList headers;
    headers<<tr("No.")<<tr("Name")<<tr("Value")<< tr("Limits");;
    EnergyTable->setHorizontalHeaderLabels(headers);
    EnergyTable->verticalHeader()->setHidden(true);

    EnergyTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    EnergyTable->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    //增宽滑动条的宽度
    EnergyTable->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    EnergyTable->horizontalHeader()->setStretchLastSection(true);

    //设置列宽
    EnergyTable->setColumnWidth(0,35);
    EnergyTable->setColumnWidth(1,170);
    EnergyTable->setColumnWidth(2,60);
    EnergyTable->setColumnWidth(3,160);

}
void KeyviaParamWidget::setupOtherEnergyDataWidget()
{
    if(isKF13Device(strCurrentDeviceName))
    {
        //初始化数据
        T130_CIPara ciPara;
        QList<T130_CIPara> *list = &(moduleobject->KF130_CIList);
        QListIterator<T130_CIPara> i(*list);

        int n = 0;
        QTableWidgetItem *item;
        while(i.hasNext())
        {
            ciPara = i.next();
            QString str = QString::number(n+1);
            KeyviaLabel *name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(str);

            EnergyTable->setCellWidget(n, 0, name);
            connect(name,SIGNAL(clicked()),EnergyTable,SLOT(myselectRow()));
            str = "";
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {

               str = QString::fromUtf8(g_dbTranslator.GetCItr(n));
               // item = new QTableWidgetItem(QString(g_dbTranslator.GetCItr(n)));
            }
            else
            {
                str = loadQStringDateFromGBK(ciPara.strCHName);
            }

            name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(str);

            EnergyTable->setCellWidget(n, 1, name);
            connect(name,SIGNAL(clicked()),EnergyTable,SLOT(myselectRow()));



            KeyviaLineEdit *pline = new KeyviaLineEdit(this);
            //pline->setText(str);
            EnergyTable->setCellWidget(n , 2,pline);
            pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
            pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            pline->installEventFilter(this->parentWidget()->parentWidget());
            connect(pline,SIGNAL(clicked()),EnergyTable,SLOT(myselectRow()));

            str = QString("0~9999.99")+loadQStringDateFromGBK(ciPara.strUnit);
            name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(str);

            EnergyTable->setCellWidget(n, 3, name);
            connect(name,SIGNAL(clicked()),EnergyTable,SLOT(myselectRow()));


            n++;
        }
    }

    //初始化时钟
    pEnergyTimer = new QTimer(this);
    connect(pEnergyTimer, SIGNAL(timeout()), this, SLOT(timeOutEnergy()));
    pEnergyTimer->stop();
    /*
    //初始化数据
    T130_BOPara boPara;
    QList<T130_BOPara> *list = &(moduleobject->KF130_BOList);
    QListIterator<T130_BOPara> i(*list);

    int n = 0;
    QTableWidgetItem *item;
    QString strtemp;
    while(i.hasNext())
    {
        boPara = i.next();

        item = new QTableWidgetItem(QString::number(n+1));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        RCTable->setItem(n, 0, item);

        //item = new QTableWidgetItem(loadQStringDateFromGBK(boPara.strCHName));
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            strtemp = (loadQStringDateFromGBK(g_dbTranslator.GetBOTr(n)));
            //ui->tableWidget->setItem(n,0,new QTableWidgetItem(QString(g_dbTranslator.GetBITr(n))));
        }
        else
        {
            strtemp = (loadQStringDateFromGBK(boPara.strCHName));
            //ui->tableWidget->setItem(n,0,new QTableWidgetItem(QString(biParaDsip.strCHName)));
        }
        if (strtemp.isEmpty())
        {
            strtemp = "Remote Control "+ QString::number(n+1);
        }
        item = new QTableWidgetItem(strtemp);
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        RCTable->setItem(n, 1, item);

        item = new QTableWidgetItem(QString(boPara.strSymbol));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        RCTable->setItem(n, 2, item);

        item = new QTableWidgetItem("");
        item->setTextColor(QColor(0, 0, 255));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        RCTable->setItem(n, 3, item);

        item = new QTableWidgetItem(tr("ms"));
        item->setTextColor(QColor(0, 0, 255));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        RCTable->setItem(n, 4, item);

        n++;
    }*/
}

void KeyviaParamWidget::setupOtherLCDWidget()
{
    //LCD backlight
    QVBoxLayout *LCDVLayout = new QVBoxLayout(this);
    LCDWidget->setLayout(LCDVLayout);



    QHBoxLayout *mainwireHLay = new QHBoxLayout();
    QLabel *mainwireLabel = new QLabel();
    QComboBox *mainwireCom = new QComboBox(this->parentWidget());
    mainwireCom->setFixedWidth(90);

    mainwireLabel->setText(tr("Fall back Time"));
    mainwireCom->addItem(tr("5 Min"));
    mainwireCom->addItem(tr("10 Min"));
    mainwireCom->addItem(tr("20 Min"));
    mainwireCom->addItem(tr("Never"));
    mainwireHLay->addSpacing(70);
    mainwireHLay->addWidget(mainwireLabel);
    mainwireHLay->addWidget(mainwireCom);
    mainwireHLay->addSpacing(70);

    QHBoxLayout *backlightDurationHLay = new QHBoxLayout();
    QLabel *backlightDurationLabel = new QLabel();
    QComboBox *backlightDurationCom = new QComboBox(this->parentWidget());
    backlightDurationCom->setFixedWidth(90);
    backlightDurationLabel->setText(tr("Backlight Duration"));
    backlightDurationCom->addItem(tr("30 Min"));
    backlightDurationCom->addItem(tr("1 Hour"));
    backlightDurationCom->addItem(tr("2 Hour"));
    backlightDurationCom->addItem(tr("10 Hour"));
    backlightDurationCom->addItem(tr("Forever"));
    backlightDurationHLay->addSpacing(70);
    backlightDurationHLay->addWidget(backlightDurationLabel);
    backlightDurationHLay->addWidget(backlightDurationCom);
    backlightDurationHLay->addSpacing(70);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnLCDSave  = new QPushButton(this);
    pBtnLCDSave->setText(tr("Save"));
    pBtnLCDSave->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnLCDSave);
    pPbtnHBox->addStretch();

    LCDVLayout->addSpacing(60);
    LCDVLayout->addStretch();
    LCDVLayout->addLayout(mainwireHLay);
    LCDVLayout->addSpacing(40);
    LCDVLayout->addLayout(backlightDurationHLay);
    LCDVLayout->addSpacing(40);
    LCDVLayout->addLayout(pPbtnHBox);
    LCDVLayout->addStretch();
}
void KeyviaParamWidget::setupOtherLCDDataWidget()
{

}
void KeyviaParamWidget::setOtherBIParamValue(WORD start, WORD count)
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

    int j = 0;
    for (int i = start; i < (start + count); i++, j++)
    {
        wControl = MAKEWORD(cacheBIParamData[i*4], cacheBIParamData[i*4 + 1]);
        //time = (WORD)(BITable->item(i, 4)->text().toUShort());
        time = (WORD)( ((KeyviaLineEdit * )(BITable->cellWidget(i, 4)))->text().toUShort() );
        //soe
        if(((QComboBox *)(BITable->cellWidget(i,2)))->currentIndex() == 0)
            wControl &= ~(0x1<< 1);
        else
            wControl |= (0x1<< 1);
        //镜像
        if(((QComboBox *)(BITable->cellWidget(i,3)))->currentIndex() == 0)
            wControl &= ~(0x1<< 2);
        else
            wControl |= (0x1<< 2);
        message.data[4 + j*4] = LOBYTE(wControl);
        message.data[5 + j*4] = HIBYTE(wControl);
        message.data[6 + j*4] = LOBYTE(time);
        message.data[7 + j*4] = HIBYTE(time);
    }

    emit sendOtherMessage(message);
}
void KeyviaParamWidget::timeOutEnergy()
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
void KeyviaParamWidget::on_pBtnBIRefresh_clicked()
{
    if(isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETBIPARAM;

        emit sendOtherMessage(message);
        //ui->labelNote->setText(tr("Reading ..."));
    }
}
void KeyviaParamWidget::on_pBtnBISave_clicked()
{
    if (false == isBIParamMultiFrame)
    {
        setOtherBIParamValue(0, wBIRowCount);
    }
    else
    {
        setOtherBIParamValue(0, PREFRAME_MAXCOUNT);
    }
}
void KeyviaParamWidget::on_pBtnRCRefresh_clicked()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETBOPara;
        emit sendOtherMessage(message);

    }
}
void KeyviaParamWidget::on_pBtnRCSave_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETBOPara;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wRCRowCount);
    message.data[3] = HIBYTE(wRCRowCount);

    if(isKF13Device(strCurrentDeviceName))
    {
        WORD value;
        for(int row = 0; row < wRCRowCount; row++)
        {
            //value = RCTable->item(row, 3)->text().toUShort();
            value = (WORD)( ((KeyviaLineEdit * )(RCTable->cellWidget(row, 3)))->text().toUShort() );
            message.data += wordToByte(value);
        }
    }


    emit sendOtherMessage(message);

}
void KeyviaParamWidget::on_pBtnEnergyRefresh_clicked()
{
//    if(!pEnergyTimer->isActive())
//    {
//        pBtnEnergyRefresh->setDisabled(true);
//        pBtnEnergySave->setDisabled(true);
//        pBtnEnergyStop->setEnabled(true);

//        pEnergyTimer->start(1000);
//    }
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
void KeyviaParamWidget::on_pBtnEnergyStop_clicked()
{
//    if(pEnergyTimer->isActive())
//    {
//        pBtnEnergyRefresh->setEnabled(true);
//        pBtnEnergySave->setEnabled(true);
//        pBtnEnergyStop->setDisabled(true);

//        pEnergyTimer->stop();
//    }
}
void KeyviaParamWidget::on_pBtnEnergySave_clicked()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCI;

    message.data[0] = LOBYTE(wEnergyRowCount);

    for(int i = 0 ; i < wEnergyRowCount; i++)
    {
        BYTE bs = LOBYTE(i);
        message.data += bs;
        //float value =  EnergyTable->item(i,2)->text().toFloat();
        float value = (WORD)( ((KeyviaLineEdit * )(EnergyTable->cellWidget(i, 2)))->text().toFloat() );
        DWORD dwValue = (DWORD)(value *100);
        message.data += dwordToByte(dwValue);

    }
    emit sendOtherMessage(message);
}

void KeyviaParamWidget::receiveOtherMessage(TRXMessage message)
{
    if(message.id == ID_GETBIPARAM)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);

        if ((0x20 == (data[10]&0x20)))
        {
            //ui->labelNote->setText(tr("Read failed."));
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
            for(int i = 0; i < wBIRowCount; i++)
            {
                time = MAKEWORD(cacheBIParamData[2+i*4], cacheBIParamData[3+i*4]);
                wControl = MAKEWORD(cacheBIParamData[i*4], cacheBIParamData[i*4 + 1]);
                ((KeyviaLineEdit * )(BITable->cellWidget(i, 4)))->setText(QString::number(time));
                //soe
                ((QComboBox *)(BITable->cellWidget(i,2)))->setCurrentIndex((wControl>>1) &0x01);
                //镜像
                ((QComboBox *)(BITable->cellWidget(i,3)))->setCurrentIndex((wControl>>2) &0x01);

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

        if (0x20 == (data[10]&0x20))
        {
            //ui->labelNote->setText(tr("Save failed."));
            return;
        }

        if (wStart + wCount == wBIRowCount)
        {
            //ui->labelNote->setText(tr("Save successfully."));
        }
        else
        {
            if (wStart + wCount  + PREFRAME_MAXCOUNT <= wBIRowCount)
                setOtherBIParamValue(wStart + wCount, PREFRAME_MAXCOUNT);
            else
                setOtherBIParamValue(wStart + wCount, wBIRowCount - (wStart + wCount));

        }
    }
    else     if(message.id == ID_GETBOPara)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wCount+ wStart > wRCRowCount) || (0x20 == (data[10]&0x20)))
        {
            //ui->label->setText(tr("Read failed"));
            return;
        }

        if((wCount+ wStart) == wRCRowCount)
        {
            pBtnRCSave->setEnabled(true);
            //ui->label->setText(tr("Read successfully"));
        }

        WORD wValue;
        QString strValue;
        if(isKF13Device(strCurrentDeviceName))
        {
            for(int i = 0; i <wCount; i++)
            {
                memcpy(&wValue, data.data()+ 2 *i + 17, 2);

//                if ((wValue >= 0) && (wValue <= 65535))
//                {
//                    RCTable->item(i+wStart, 3)->setTextColor(QColor(0, 0, 255));
//                }
//                else
//                {
//                    RCTable->item(i+wStart, 3)->setTextColor(QColor(255, 0, 0));
//                }

                strValue = QString::number(wValue);
                //RCTable->item(i+wStart, 3)->setText(strValue);
                ((KeyviaLineEdit * )(RCTable->cellWidget(i, 3)))->setText(strValue);


            }
        }

    }
    else if(message.id == ID_SETBOPara)
    {
        QByteArray data = message.data;
        if (0x20 == (data[10]&0x20))
        {
            //ui->label->setText(tr("Save failed."));
        }
        else
        {
            //ui->label->setText(tr("Save successfully."));
        }
    }
    else if(message.id == ID_GETCI)
    {
        //wReadCICount++;
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wEnergyRowCount) || (0x20 == (data[10]&0x20)))
        {
            //ui->label->setText(tr("Read failed."));
            return;
        }

       // DWORD dwValue;
        long lRMValue;
        double dRMValue;
        BYTE  paramer;
        QString strValue;
        for(int i= 0; i < wEnergyRowCount; i++)
        {
          //  memcpy(&dwValue, data.data()+ 5 *i + 17, 4);
            memcpy(&lRMValue, data.data()+ 5 *i + 17, 4);

            dRMValue = (float)lRMValue;
            for (int j = 0; j < 2; j++)
            {
                 dRMValue = dRMValue/10;
            }

            strValue =  QString::number(dRMValue, 'f', 2);
           // strValue =  QString::number(dwValue);

            //EnergyTable->item(i, 2)->setText(strValue);
            ((KeyviaLineEdit * )(EnergyTable->cellWidget(i, 2)))->setText(strValue);

            /*paramer = data[17 + 5 *i + 4];

           //在线状态
           if(0x01 == (paramer & 0x01))
                ui->tableWidget->item(i, 3)->setText(tr("Yes"));
           else
                ui->tableWidget->item(i, 3)->setText(tr("No"));

           //手动设置状态
           if(0x01 == ((paramer>>1) & 0x1))
               ui->tableWidget->item(i, 4)->setText(tr("Yes"));
           else
               ui->tableWidget->item(i, 4)->setText(tr("No"));

           //是否溢出
           if(0x01 == ((paramer>>3) & 0x01))
                ui->tableWidget->item(i, 5)->setText(tr("Yes"));
           else
                ui->tableWidget->item(i, 5)->setText(tr("No"));*/
        }


    }
    else if (message.id == ID_SETCI)
    {
        QByteArray data = message.data;
        if (0x20 == (data[10]& 0x20))
        {
            //ui->label_Note->setText(tr("Save failed."));
        }
        else
        {
            //ui->label_Note->setText(tr("Save successfully."));
            qDebug()<< "122";
        }

    }




}

