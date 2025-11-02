#include "keyviaanaloginputwidget.h"

KeyviaAnalogInputWidget::KeyviaAnalogInputWidget(QWidget *parent) :
    QWidget(parent)
{
    //setupAIWidget();
    tr("No use this class");
}

void KeyviaAnalogInputWidget::setupAIWidget()
{
    inputLayout = new QVBoxLayout(this);
    //this->setGeometry(0,0,480,570);
    setLayout(inputLayout);

    setContentsMargins(0,0,0,0);
    inputLayout->setContentsMargins(0,0,0,0);



    inputTabWidget = new QTabWidget(this);
    inputLayout->addWidget(inputTabWidget);


    measureRangeWidget = new QWidget(this);
    inputTabWidget->addTab(measureRangeWidget,tr("AI Range"));

    channelChoseWidget = new QWidget(this);
    inputTabWidget->addTab(channelChoseWidget,tr("AI Map"));
    //    measureSourceWidget = new QWidget(this);
    //    inputTabWidget->addTab(measureSourceWidget,tr("Measure Source"));

    manualCalobrationWidget = new QWidget(this);
    inputTabWidget->addTab(manualCalobrationWidget,tr("Manual Calibration"));

    autoCalobrationWidget = new QWidget(this);
    inputTabWidget->addTab(autoCalobrationWidget,tr("Auto Calibration"));



    setupAIMeasureRangeWidget();
    //setupAIMeasureSourceWidget();
    setupAIMeasureCalobrationWidget();
    setupAIAutoCalobrationWidget();
    setupAIChannelChoseWidget();

    //QTimer::singleShot(100,this,SLOT(setupAIDataWidget()));
}
void KeyviaAnalogInputWidget::setupAIDataWidget()
{
    qDebug()<<"refresh data";
    setupAIMeasureRangeDataWidget();
    setupAIMeasureCalobrationDataWidget();
    setupAIChannelChoseDataWidget();
}
void KeyviaAnalogInputWidget::setupAIMeasureRangeWidget()
{

    QVBoxLayout *measureRangeVLayout = new QVBoxLayout(this);
    measureRangeWidget->setLayout(measureRangeVLayout);
    MRTable =  new KeyviaTableWidget(this->parentWidget());
    measureRangeVLayout->addWidget(MRTable);


    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnMRRefresh  = new QPushButton(this);
    pBtnMRRefresh->setText(tr("Refresh"));
    pBtnMRRefresh->setFixedWidth(70);
    pBtnMRSave  = new QPushButton(this);
    pBtnMRSave->setText(tr("Save"));
    pBtnMRSave->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnMRRefresh);
    pPbtnHBox->addWidget(pBtnMRSave);
    pPbtnHBox->addStretch();
    measureRangeVLayout->addLayout(pPbtnHBox);

    connect(pBtnMRRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnMRRefresh_clicked()));
    connect(pBtnMRSave ,SIGNAL(clicked()),this,SLOT(on_pBtnMRSave_clicked()));

    wMRRowCount = moduleobject->m_T130_RelayDispTable.wInChannelCount;

    //MM?
    wMRRowCount = 6;
    wMRCurrentRow = 5;

    MRTable->setColumnCount(wMRCurrentRow);
    MRTable->setRowCount(wMRRowCount);

    MRTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.")<<tr("Polarity")<< tr("Type") << tr("Range") << tr("Limits");
    MRTable->setHorizontalHeaderLabels(headers);

    //MRTable->setItem(0,0,new QTableWidgetItem(QString(tr("1"))));
    MRTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    MRTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位

    MRTable->horizontalHeader()->setStretchLastSection(true);
    MRTable->verticalScrollBar()->setStyleSheet(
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
    MRTable->setColumnWidth(0,35);
    MRTable->setColumnWidth(1,95);
    MRTable->setColumnWidth(2,95);
    MRTable->setColumnWidth(3,80);
    MRTable->setColumnWidth(4,100);
}
void KeyviaAnalogInputWidget::setupAIMeasureRangeDataWidget()
{
    wRangeMinlist.clear();
    wRangeMaxlist.clear();
    //初始化数据
    TChannel_Disp inChannelRangeDisp;
    QList<TChannel_Disp> *list = &(moduleobject->inChannelList);
    QListIterator<TChannel_Disp> i(*list);

    int n = 0;
    QTableWidgetItem *item;
    //KeyviaComboBox *comBox;
    while(i.hasNext())
    {
        inChannelRangeDisp = i.next();
        if (n >= wMRRowCount) continue;//

        QString str = QString::number(n+1);
        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        MRTable->setCellWidget(n, 0, name);
        connect(name,SIGNAL(clicked()),MRTable,SLOT(myselectRow()));

        wRangeMinlist.append(inChannelRangeDisp.wRangeMin);
        wRangeMaxlist.append(inChannelRangeDisp.wRangeMax);
        str = QString::number(inChannelRangeDisp.wRangeMin)+
                                    "~" +
                                    QString::number(inChannelRangeDisp.wRangeMax);
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        MRTable->setCellWidget(n, 4, name);
        connect(name,SIGNAL(clicked()),MRTable,SLOT(myselectRow()));

        /* item = new QTableWidgetItem(QString::number(inChannelRangeDisp.wRangeMax));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        ui->tableWidget->setItem(n, 2, item);*/


        KeyviaComboBox2 *comBox = new KeyviaComboBox2(this->parentWidget());
        comBox->addItem(tr("Positive"));
        comBox->addItem(tr("Negative"));
        MRTable->setCellWidget(n, 1, comBox);
        connect(comBox,SIGNAL(clicked()),MRTable,SLOT(myselectRow()));
        //comBox->setParent(MRTable);

        KeyviaLineEdit *pline = new KeyviaLineEdit(this);
        //pline->setText(str);
        MRTable->setCellWidget(n , 3,pline);
        pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        pline->installEventFilter(this->parentWidget()->parentWidget()
                                  );

        connect(pline,SIGNAL(clicked()),MRTable,SLOT(myselectRow()));

        //老状态，区分1-5,6-7,8-9
        //        if (n < 5)
        //        {
        //            KeyviaComboBox *comBox = new KeyviaComboBox(this->parentWidget());
        //            comBox->setRot((KeyviaComboBox::WIDGETROT)(pglobal->getRot()));
        //            comBox->addItem("-20~20 mA");
        //            comBox->addItem("4~20 mA");
        //            MRTable->setCellWidget(n, 2, comBox);
        //        }
        //        else if ((n >=5) && (n <=6))
        //        {
        //            item = new QTableWidgetItem(tr("Fiber 1"));
        //            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //            MRTable->setItem(n, 2, item);
        //        }
        //        else if ((n >=7) && (n <=8))
        //        {
        //            item = new QTableWidgetItem(tr("Fiber 2 "));
        //            item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        //            MRTable->setItem(n, 2, item);
        //        }
        //18.4.16新状态
        comBox = new KeyviaComboBox2(this->parentWidget());
        comBox->addItem("-20~20mA");
        comBox->addItem(" 4 ~20mA");
        MRTable->setCellWidget(n, 2, comBox);
        connect(comBox,SIGNAL(clicked()),MRTable,SLOT(myselectRow()));
        n++;
    }



    /*
    QComboBox *com0_1 = new QComboBox();
    com0_1->addItem(tr("positive"));
    com0_1->addItem(tr("nagative"));
    MRTable->setCellWidget(0,1,com0_1);

    QComboBox *com0_2 = new QComboBox();
    com0_2->addItem(tr("-20~20mA"));
    com0_2->addItem(tr("4~20mA"));
    MRTable->setCellWidget(0,2,com0_2);

    MRTable->setItem(0,3,new QTableWidgetItem(QString(tr("2000"))));
    MRTable->setItem(0,4,new QTableWidgetItem(QString(tr("50~20000"))));

    MRTable->setItem(1,0,new QTableWidgetItem(QString(tr("2"))));

    QComboBox *com1_1 = new QComboBox();
    com1_1->addItem(tr("positive"));
    com1_1->addItem(tr("nagative"));
    MRTable->setCellWidget(1,1,com1_1);

    QComboBox *com1_2 = new QComboBox();
    com1_2->addItem(tr("-20~20mA"));
    com1_2->addItem(tr("4~20mA"));
    MRTable->setCellWidget(1,2,com1_2);

    MRTable->setItem(1,3,new QTableWidgetItem(QString(tr("2000"))));
    MRTable->setItem(1,4,new QTableWidgetItem(QString(tr("50~20000"))));


    MRTable->setItem(2,0,new QTableWidgetItem(QString(tr("3"))));

    QComboBox *com2_1 = new QComboBox();
    com2_1->addItem(tr("positive"));
    com2_1->addItem(tr("nagative"));
    MRTable->setCellWidget(2,1,com2_1);

    QComboBox *com2_2 = new QComboBox();
    com2_2->addItem(tr("-20~20mA"));
    com2_2->addItem(tr("4~20mA"));
    MRTable->setCellWidget(2,2,com2_2);

    MRTable->setItem(2,3,new QTableWidgetItem(QString(tr("2000"))));
    MRTable->setItem(2,4,new QTableWidgetItem(QString(tr("50~20000"))));

    MRTable->setItem(3,0,new QTableWidgetItem(QString(tr("4"))));

    QComboBox *com3_1 = new QComboBox();
    com3_1->addItem(tr("positive"));
    com3_1->addItem(tr("nagative"));
    MRTable->setCellWidget(3,1,com3_1);

    QComboBox *com3_2 = new QComboBox();
    com3_2->addItem(tr("-20~20mA"));
    com3_2->addItem(tr("4~20mA"));
    MRTable->setCellWidget(3,2,com3_2);

    MRTable->setItem(3,3,new QTableWidgetItem(QString(tr("2000"))));
    MRTable->setItem(3,4,new QTableWidgetItem(QString(tr("50~20000"))));

    MRTable->setItem(4,0,new QTableWidgetItem(QString(tr("5"))));

    QComboBox *com4_1 = new QComboBox();
    com4_1->addItem(tr("positive"));
    com4_1->addItem(tr("nagative"));
    MRTable->setCellWidget(4,1,com4_1);

    QComboBox *com4_2 = new QComboBox();
    com4_2->addItem(tr("-20~20mA"));
    com4_2->addItem(tr("4~20mA"));
    MRTable->setCellWidget(4,2,com4_2);

    MRTable->setItem(4,3,new QTableWidgetItem(QString(tr("2000"))));
    MRTable->setItem(4,4,new QTableWidgetItem(QString(tr("50~20000"))));

   // MRTable->setItem(5,0,new QTableWidgetItem(QString(tr("6"))));

   // QComboBox *com5_1 = new QComboBox();
   // com5_1->addItem(tr("positive"));
   // com5_1->addItem(tr("nagative"));
   // MRTable->setCellWidget(5,1,com5_1);

   // MRTable->setItem(5,2,new QTableWidgetItem(QString(tr("Fiber1"))));
  //  MRTable->setItem(5,3,new QTableWidgetItem(QString(tr("2000"))));
  //  MRTable->setItem(5,4,new QTableWidgetItem(QString(tr("50~20000"))));

 //   MRTable->setItem(6,0,new QTableWidgetItem(QString(tr("7"))));

//    QComboBox *com6_1 = new QComboBox();
  //  com6_1->addItem(tr("positive"));
//    com6_1->addItem(tr("nagative"));
   // MRTable->setCellWidget(6,1,com6_1);

   // MRTable->setItem(6,2,new QTableWidgetItem(QString(tr("Fiber1"))));
    //MRTable->setItem(6,3,new QTableWidgetItem(QString(tr("2000"))));
   // MRTable->setItem(6,4,new QTableWidgetItem(QString(tr("50~20000"))));

   // MRTable->setItem(7,0,new QTableWidgetItem(QString(tr("8"))));

   // QComboBox *com7_1 = new QComboBox();
   // com7_1->addItem(tr("positive"));
    //com7_1->addItem(tr("nagative"));
   // MRTable->setCellWidget(7,1,com7_1);

    //MRTable->setItem(7,2,new QTableWidgetItem(QString(tr("Fiber2"))));
    //MRTable->setItem(7,3,new QTableWidgetItem(QString(tr("2000"))));
   // MRTable->setItem(7,4,new QTableWidgetItem(QString(tr("50~20000"))));
//
   // MRTable->setItem(8,0,new QTableWidgetItem(QString(tr("9"))));

    //QComboBox *com8_1 = new QComboBox();
    //com8_1->addItem(tr("positive"));
    //com8_1->addItem(tr("nagative"));
    //MRTable->setCellWidget(8,1,com8_1);

   // MRTable->setItem(8,2,new QTableWidgetItem(QString(tr("Fiber2"))));
    //MRTable->setItem(8,3,new QTableWidgetItem(QString(tr("2000"))));
    //MRTable->setItem(8,4,new QTableWidgetItem(QString(tr("50~20000"))));


    //居中

    for(int i = 0 ; i < 5 ; i++ )
    {
        for(int j = 3 ; j < 5 ;j++ )
        {

            MRTable->item(i,j)->setTextAlignment(Qt::AlignCenter);
        }
    }

    for(int i = 0 ; i < 5 ; i++ )
        MRTable->item(i,0)->setTextAlignment(Qt::AlignCenter);
    //添加新行
    //int rowIndex = measureRangeWidget->rowCount();
    //measureRangeWidget->setRowCount(rowIndex+1);


    //设置列宽
    MRTable->setColumnWidth(0,40);
    MRTable->setColumnWidth(1,100);
    MRTable->setColumnWidth(2,100);
    MRTable->setColumnWidth(3,90);
    MRTable->setColumnWidth(4,100);*/

}
void KeyviaAnalogInputWidget::setupAIMeasureSourceWidget()
{
    //测量源

    /*QVBoxLayout *measureSourceVLayout = new QVBoxLayout();
    measureSourceWidget->setLayout(measureSourceVLayout);*/

    QVBoxLayout *VLay = new QVBoxLayout();
    measureSourceWidget->setLayout(VLay);
    QHBoxLayout *source1HLay = new QHBoxLayout();
    QHBoxLayout *source2HLay = new QHBoxLayout();
    QHBoxLayout *source3HLay = new QHBoxLayout();


    QLabel *source1Label = new QLabel();
    source1Com = new QComboBox(this->parentWidget());
    source1Com->setEnabled(false);

    source1Label->setText(tr("Current Loop"));
    source1Com->addItem(tr("Active"));
    source1Com->addItem(tr("Inactive"));
    source1HLay->addSpacing(100);
    source1HLay->addWidget(source1Label);
    source1HLay->addWidget(source1Com);
    source1HLay->addSpacing(100);

    QLabel *source2Label = new QLabel();
    source2Com = new QComboBox(this->parentWidget());
    source2Label->setText(tr("Fiber1"));
    source2Com->addItem(tr("Active"));
    source2Com->addItem(tr("Inactive"));
    source2HLay->addSpacing(100);
    source2HLay->addWidget(source2Label);
    source2HLay->addWidget(source2Com);
    source2HLay->addSpacing(100);

    QLabel *source3Label = new QLabel();
    source3Com = new QComboBox(this->parentWidget());
    source3Label->setText(tr("Fiber2"));
    source3Com->addItem(tr("Active"));
    source3Com->addItem(tr("Inactive"));
    source3HLay->addSpacing(100);
    source3HLay->addWidget(source3Label);
    source3HLay->addWidget(source3Com);
    source3HLay->addSpacing(100);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnMSRefresh  = new QPushButton(this);
    pBtnMSRefresh->setText(tr("Refresh"));
    pBtnMSRefresh->setFixedWidth(70);
    pBtnMSSave  = new QPushButton(this);
    pBtnMSSave->setText(tr("Save"));
    pBtnMSSave->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnMSRefresh);
    pPbtnHBox->addWidget(pBtnMSSave);
    pPbtnHBox->addStretch();
    //measureRangeVLayout->addLayout(pPbtnHBox);

    VLay->setSpacing(70);
    VLay->addStretch();
    VLay->addLayout(source1HLay);
    VLay->addLayout(source2HLay);
    VLay->addLayout(source3HLay);
    VLay->addSpacing(40);
    VLay->addLayout(pPbtnHBox);
    VLay->addStretch();

    connect(pBtnMSRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnMSRefresh_clicked()));
    connect(pBtnMSSave ,SIGNAL(clicked()),this,SLOT(on_pBtnMSSave_clicked()));
}
void KeyviaAnalogInputWidget::setupAIMeasureCalobrationWidget()
{
    QVBoxLayout *manualCalibrationVLayout = new QVBoxLayout();
    manualCalobrationWidget->setLayout(manualCalibrationVLayout);
    MCTable =  new KeyviaTableWidget(this->parentWidget());
    manualCalibrationVLayout->addWidget(MCTable);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnMCRefresh  = new QPushButton(this);
    pBtnMCRefresh->setText(tr("Refresh"));
    pBtnMCRefresh->setFixedWidth(70);
    pBtnMCSave  = new QPushButton(this);
    pBtnMCSave->setText(tr("Save"));
    pBtnMCSave->setFixedWidth(70);


    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnMCRefresh);
    pPbtnHBox->addWidget(pBtnMCSave);
    pPbtnHBox->addStretch();
    manualCalibrationVLayout->addLayout(pPbtnHBox);
    connect(pBtnMCRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnMCRefresh_clicked()));
    connect(pBtnMCSave ,SIGNAL(clicked()),this,SLOT(on_pBtnMCSave_clicked()));



    wMCRowCount = moduleobject->m_T130_RelayDispTable.wInChannelCount;
    wMCCurrentRow = 4;

    MCTable->setColumnCount(wMCCurrentRow);
    MCTable->setRowCount(wMCRowCount);

    MCTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("AI")<<tr("Name")<<tr("Zero Drift")<<tr("Max. Range");
    MCTable->setHorizontalHeaderLabels(headers);

    MCTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    MCTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    MCTable->horizontalHeader()->setStretchLastSection(true);
    MCTable->verticalScrollBar()->setStyleSheet(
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
    MCTable->setColumnWidth(0,45);
    MCTable->setColumnWidth(1,110);
    MCTable->setColumnWidth(1,120);
    MCTable->setColumnWidth(2,150);
}
void KeyviaAnalogInputWidget::setupAIMeasureCalobrationDataWidget()
{
    //初始化数据
    TChannel_Disp inChannelRangeDisp;
    QList<TChannel_Disp> *list = &(moduleobject->inChannelList);
    QListIterator<TChannel_Disp> i(*list);

    int n = 0;
    QTableWidgetItem *item;
    while(i.hasNext())
    {
        inChannelRangeDisp = i.next();

        item = new QTableWidgetItem(QString("%1").arg(n+1));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        MCTable->setItem(n, 0, item);

        item = new QTableWidgetItem(tr("AI ") + QString("%1").arg(n+1));
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
        MCTable->setItem(n, 1, item);

        KeyviaLineEdit *pline = new KeyviaLineEdit(this);
        //pline->setText(str);
        MCTable->setCellWidget(n , 2,pline);
        pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        pline->installEventFilter(this->parentWidget()->parentWidget()
                                  );
        connect(pline,SIGNAL(clicked()),MCTable,SLOT(myselectRow()));

        pline = new KeyviaLineEdit(this);
        //pline->setText(str);
        MCTable->setCellWidget(n , 3,pline);
        pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        pline->installEventFilter(this->parentWidget()->parentWidget()
                                  );
        //connect(pline,SIGNAL(cursorPositionChanged(int,int)),MCTable,SLOT(myselectRow()));
        connect(pline,SIGNAL(clicked()),MCTable,SLOT(myselectRow()));

        n++;
    }

}
void KeyviaAnalogInputWidget::setupAIAutoCalobrationWidget()
{
    //自动校验
    QVBoxLayout *VLay4 = new QVBoxLayout();
    QHBoxLayout *objectHLay = new QHBoxLayout();
    QHBoxLayout *typeHLay = new QHBoxLayout();
    QHBoxLayout *channelHLay = new QHBoxLayout();
    QHBoxLayout *resoultHLay = new QHBoxLayout();

    autoCalobrationWidget->setLayout(VLay4);

    QLabel *objectLabel = new QLabel();
    pComACObject = new QComboBox(this->parentWidget());
    objectLabel->setText(tr("Object"));
    pComACObject->addItem(tr("Zero Drift"));
    pComACObject->addItem(tr("Max. Range"));
    pComACObject->setCurrentIndex(0);
    pComACObject->setFixedWidth(150);

    objectHLay->addSpacing(50);
    objectHLay->addWidget(objectLabel);
    objectHLay->addWidget(pComACObject);
    objectHLay->addSpacing(50);

    QLabel *typeLabel = new QLabel();
    pComACType = new QComboBox(this->parentWidget());
    typeLabel->setText(tr("AI Type"));
    pComACType->addItem(tr("Current Loop"));
    pComACType->addItem(tr("Fiber. 1"));
    pComACType->addItem(tr("Fiber. 2"));
    pComACType->setCurrentIndex(0);
    pComACType->setFixedWidth(150);
    //MM?
    pComACType->setVisible(false);
    typeLabel->setVisible(false);

    typeHLay->addSpacing(50);
    typeHLay->addWidget(typeLabel);
    //typeHLay->addStretch();
    typeHLay->addWidget(pComACType);
    typeHLay->addSpacing(50);

    QLabel *channelLabel = new QLabel();
    pComACChannel = new QComboBox(this->parentWidget());
    channelLabel->setText(tr("Select AI"));
    pComACChannel->addItem(tr("AI 1"));
    pComACChannel->addItem(tr("AI 2"));
    pComACChannel->addItem(tr("AI 3"));
    pComACChannel->addItem(tr("AI 4"));
    pComACChannel->addItem(tr("AI 5"));
    pComACChannel->addItem(tr("AI 6"));
    pComACChannel->setCurrentIndex(0);

    pComACChannel->setFixedWidth(150);

    channelHLay->addSpacing(50);
    channelHLay->addWidget(channelLabel);
    //channelHLay->addStretch();
    channelHLay->addWidget(pComACChannel);
    channelHLay->addSpacing(50);

    resoultLabel = new QLabel();
    pLineEditFullSource = new QLineEdit();
    pLineEditFullSource->installEventFilter(this->parent()->parent());
    //pLineEditFullSource->setMaximumWidth(50);

    resoultLabel->setText(tr("Source Input"));
    resoultLabel->hide();
    pLineEditFullSource->hide();
    pLineEditFullSource->setFixedWidth(150);


    resoultHLay->addSpacing(50);
    resoultHLay->addWidget(resoultLabel);
    //resoultHLay->addStretch();
    resoultHLay->addWidget(pLineEditFullSource);
    resoultHLay->addSpacing(50);

    QHBoxLayout *pInfoHBox  = new QHBoxLayout(this);
    labelNote = new QLabel(this);
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    labelNote->setPalette(paWhite);
    labelNote->setText(tr(""));
    labelNote->setFixedHeight(50);
    //pInfoHBox->addStretch();
    pInfoHBox->addWidget(labelNote);
    pInfoHBox->addStretch();

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnACRefresh  = new QPushButton(this);
    pBtnACRefresh->setText(tr("Refresh"));
    pBtnACRefresh->setFixedWidth(70);
    pBtnACSave  = new QPushButton(this);
    pBtnACSave->setText(tr("Save"));
    pBtnACSave->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnACRefresh);
    pPbtnHBox->addWidget(pBtnACSave);
    pPbtnHBox->addStretch();

    //VLay4->setSpacing(60);
    VLay4->addSpacing(50);
    VLay4->addLayout(typeHLay);
    VLay4->addSpacing(50);
    VLay4->addLayout(objectHLay);
    VLay4->addSpacing(50);
    VLay4->addLayout(channelHLay);
    VLay4->addSpacing(50);
    VLay4->addLayout(resoultHLay);
    VLay4->addSpacing(50);
    VLay4->addLayout(pInfoHBox);
    VLay4->addStretch();
    //VLay4->addSpacing(40);
    VLay4->addLayout(pPbtnHBox);
    //VLay4->addStretch();


    connect(pComACType,SIGNAL(currentIndexChanged(int)),this,SLOT(on_ComACType_currentIndexChanged(int)));
    connect(pComACObject,SIGNAL(currentIndexChanged(int)),this,SLOT(on_ComACObject_currentIndexChanged(int)));
    connect(pBtnACRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnACRefresh_clicked()));
    connect(pBtnACSave ,SIGNAL(clicked()),this,SLOT(on_pBtnACSave_clicked()));
}
void KeyviaAnalogInputWidget::setupAIAutoCalobrationDataWidget()
{
    isACOnCfg = true;
    initACComboxCurrent = true;

    wACCfgItemCount = ((moduleobject->m_T130_RelayDispTable.wConfigWordCount + 31)/32);
    pBtnACSave->setDisabled(true);
    QTimer::singleShot(100, this, SLOT(on_pBtnACRefresh_clicked()));


}
void KeyviaAnalogInputWidget::setupAIChannelChoseWidget()
{
    QVBoxLayout *channelChooseHBoxLayout = new QVBoxLayout();
    channelChoseWidget->setLayout(channelChooseHBoxLayout);
    CCTable = new KeyviaTableWidget();

    channelChooseHBoxLayout->addWidget(CCTable);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnCCRefresh  = new QPushButton(this);
    pBtnCCRefresh->setText(tr("Refresh"));
    pBtnCCRefresh->setFixedWidth(70);
    pBtnCCSave  = new QPushButton(this);
    pBtnCCSave->setText(tr("Save"));
    pBtnCCSave->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnCCRefresh);
    pPbtnHBox->addWidget(pBtnCCSave);
    pPbtnHBox->addStretch();
    channelChooseHBoxLayout->addLayout(pPbtnHBox);

    connect(pBtnCCRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnCCRefresh_clicked()));
    connect(pBtnCCSave ,SIGNAL(clicked()),this,SLOT(on_pBtnCCSave_clicked()));
    wCCRowCount = 0;
    wCCColCount = 4;
    if (isKF13Device(strCurrentDeviceName))
    {
        T130_RM_Disp rmDisp;
        QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
        QListIterator<T130_RM_Disp> i(*list);

        int count = 0;

        while(i.hasNext())
        {
            rmDisp = i.next();

            if (0x10 != (rmDisp.dwCtrlWord & 0x10))
            {
                break;
            }

            count++;
        }
        wCCRowCount = count;
    }


    CCTable->setColumnCount(wCCColCount);
    CCTable->setRowCount(wCCRowCount);

    CCTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.")<<tr("Name")<<tr("Index")<< tr("AI");
    CCTable->setHorizontalHeaderLabels(headers);

    CCTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    CCTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    CCTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    CCTable->horizontalHeader()->setStretchLastSection(true);
    CCTable->verticalScrollBar()->setStyleSheet(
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
    CCTable->setColumnWidth(0,40);
    CCTable->setColumnWidth(1,200);
    CCTable->setColumnWidth(2,70);
    CCTable->setColumnWidth(3,100);

}
void KeyviaAnalogInputWidget::setupAIChannelChoseDataWidget()
{

    //初始化数据
    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int n = 0;
    QTableWidgetItem *item;
    while(i.hasNext())
    {
        rmDisp = i.next();
        if (0x10 != (rmDisp.dwCtrlWord & 0x10))
        {
            break;
        }
        QString str = QString::number(n+1);
        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        CCTable->setCellWidget(n, 0, name);
        connect(name,SIGNAL(clicked()),CCTable,SLOT(myselectRow()));

        str = "";
        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            //string s=(g_dbTranslator.GetRMTr(n));
            str = loadQStringDateFromGBK(g_dbTranslator.GetRMTr(n));
            //  ui.tableWidget->setItem(n,0,new QTableWidgetItem(QString(g_dbTranslator.GetRMTr(n))));

        }
        else
        {
            str = loadQStringDateFromGBK(rmDisp.strCHName);
        }

        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        CCTable->setCellWidget(n, 1, name);
        connect(name,SIGNAL(clicked()),CCTable,SLOT(myselectRow()));

        str = loadQStringDateFromGBK(rmDisp.strSymbol);
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        CCTable->setCellWidget(n, 2, name);
        connect(name,SIGNAL(clicked()),CCTable,SLOT(myselectRow()));

        KeyviaComboBox2 *comBox = new KeyviaComboBox2(this->parentWidget());
        comBox->addItem(tr("Null"));
        comBox->addItem(tr("AI 1"));
        comBox->addItem(tr("AI 2"));
        comBox->addItem(tr("AI 3"));
        comBox->addItem(tr("AI 4"));
        comBox->addItem(tr("AI 5"));
        comBox->addItem(tr("AI 6"));
        //comBox->addItem(tr("AI 7"));
        //comBox->addItem(tr("AI 8"));
        //comBox->addItem(tr("AI 9"));
        connect(comBox,SIGNAL(clicked()),CCTable,SLOT(myselectRow()));



        CCTable->setCellWidget(n, 3,comBox);
        n++;
    }
}
void KeyviaAnalogInputWidget::on_pBtnMRRefresh_clicked()
{
    if (isConnectedToService==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETINCHNNELRANGE;

        emit sendInMessage(message);
    }
}
void KeyviaAnalogInputWidget::on_pBtnMRSave_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETINCHNNELRANGE;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wMRRowCount);
    message.data[3] = HIBYTE(wMRRowCount);

    WORD wRange;
    WORD wControl = 0;
    WORD wPolarity = 0;
    for (int i = 0; i < wMRRowCount; i++)
    {
        //wRange = MRTable->item(i, 3)->text().toUShort();
        wRange = ((KeyviaLineEdit *)(MRTable->cellWidget(i, 3)))->text().toUShort();

        message.data[4+i*6] = LOBYTE(wRange);
        message.data[5+i*6] = HIBYTE(wRange);

        if (i < 6)
        {
            if(0 == ((QComboBox *)(MRTable->cellWidget(i, 2)))->currentIndex())
                wControl = 0;
            else
                wControl = 1;
        }
//        else if ((i == 5) || (i == 6))
//        {
//            wControl = 2;
//        }
//        else if ((i == 7) || (i == 8))
//        {
//            wControl = 3;
//        }

        message.data[6+i*6] = LOBYTE(wControl);
        message.data[7+i*6] = HIBYTE(wControl);

        if(0 == ((QComboBox *)(MRTable->cellWidget(i, 1)))->currentIndex())
            wPolarity = 0;
        else
            wPolarity = 1;
        message.data[8+i*6] = LOBYTE(wPolarity);
        message.data[9+i*6] = HIBYTE(wPolarity);
    }

    emit sendInMessage(message);
}
void KeyviaAnalogInputWidget::on_pBtnMSRefresh_clicked()
{
    if (isConnectedToService==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETINCHNNELSOURCE;

        emit sendInMessage(message);
    }
}
void KeyviaAnalogInputWidget::on_pBtnMSSave_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETINCHNNELSOURCE;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = 3;
    message.data[3] = 0;
    DWORD valueOn = SOURCEVALIED;
    DWORD valueOff = 0;

    //电流环
    if(0 == source1Com->currentIndex())
        message.data += dwordToByte(valueOn);
    else
        message.data += dwordToByte(valueOff);

    //光纤1
    if(0 == source2Com->currentIndex())
        message.data += dwordToByte(valueOn);
    else
        message.data += dwordToByte(valueOff);

    //光纤2数据
    if(0 == source3Com->currentIndex())
        message.data += dwordToByte(valueOn);
    else
        message.data += dwordToByte(valueOff);

    emit sendInMessage(message);
}


void KeyviaAnalogInputWidget::on_pBtnMCRefresh_clicked()
{
    if (isConnectedToService==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETINCHNNELMANUAL;

        emit sendInMessage(message);
    }
}
void KeyviaAnalogInputWidget::on_pBtnMCSave_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETINCHNNELMANUAL;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wMCRowCount);
    message.data[3] = HIBYTE(wMCRowCount);

    long lLPValue;
    WORD wFullValue;
    for (int i = 0; i < wMCRowCount; i++)
    {
        lLPValue = ((KeyviaLineEdit*)(MCTable->cellWidget(i, 2)))->text().toLong();
        wFullValue = ((KeyviaLineEdit*)(MCTable->cellWidget(i, 3)))->text().toUShort();

        message.data += longToByte(lLPValue);
        message.data += wordToByte(wFullValue);
    }


    emit sendInMessage(message);
}

void KeyviaAnalogInputWidget::on_pBtnACRefresh_clicked()
{
    getConfigWord();
}
void KeyviaAnalogInputWidget::on_pBtnACSave_clicked()
{
    BYTE byChannel;
    BYTE byObject;
    WORD value = 0;
    TRXMessage message;
    message.type = 0;
    message.id = ID_CALIBRCHNNELAUTO;
    int object = pComACObject->currentIndex();
    int channel = pComACChannel->currentIndex();
    int type = pComACType->currentIndex();

    if (type == 0)
    {
        byObject = 0;
        byChannel = 0;
    }
    else if (type == 1)
    {
        byObject = 2;
        byChannel = 5;
    }
    else
    {
        byObject = 4;
        byChannel = 7;
    }

    byObject += object;
    byChannel += channel;

    message.data[0] = byObject;
    message.data[1] = byChannel;

    if (object == 1)
    {
        value =  (pLineEditFullSource->text().toUShort()*100);
    }

    message.data[2] = LOBYTE(value);
    message.data[3] = HIBYTE(value);

    emit sendInMessage(message);

    labelNote->setText(tr("Calibrating..."));
    pBtnACSave->setDisabled(true);
}

void KeyviaAnalogInputWidget::on_ComACType_currentIndexChanged(int index)
{
    pBtnACSave->setDisabled(true);
    pComACChannel->clear();

    if (0 == index)
    {
        if (initACComboxCurrent == true)
        {
            initACComboxCurrent = false;
            return;
        }

        pComACChannel->addItem(tr("Channel 1"));
        pComACChannel->addItem(tr("Channel 2"));
        pComACChannel->addItem(tr("Channel 3"));
        pComACChannel->addItem(tr("Channel 4"));
        pComACChannel->addItem(tr("Channel 5"));
        pComACChannel->setCurrentIndex(0);

        if (isACOnCfg == true)
        {
            labelNote->setText(tr("Please disable all the protective functions first."));
        }
        else
        {
            if (wACSourceState[0] == 0)
            {
                labelNote->setText(tr("Current loop is invalid,calibration failed."));
            }
            else
            {
                labelNote->setText(tr("Calibration can't be canceled once start."));
                pBtnACSave->setEnabled(true);
            }
        }
    }
    else if (1 == index)
    {
        pComACChannel->addItem(tr("Channel 6"));
        pComACChannel->addItem(tr("Channel 7"));
        pComACChannel->setCurrentIndex(0);

        if (isACOnCfg == true)
        {
            labelNote->setText(tr("Please disable all the protective functions first."));
        }
        else
        {
            if (wACSourceState[1] == 0)
            {
                labelNote->setText(tr("Fiber 1 is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
    }
    else if (2 == index)
    {
        pComACChannel->addItem(tr("Channel 8"));
        pComACChannel->addItem(tr("Channel 9"));
        pComACChannel->setCurrentIndex(0);

        if (isACOnCfg == true)
        {
            labelNote->setText(tr("Please disable all the protective functions first."));
        }
        else
        {
            if (wACSourceState[2] == 0)
            {
                labelNote->setText(tr("Fiber 2 is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
    }
}
void KeyviaAnalogInputWidget::on_ComACObject_currentIndexChanged(int index)
{
    if(index == 0)
    {
        resoultLabel->hide();
        pLineEditFullSource->hide();
    }
    else
    {
        resoultLabel->show();
        pLineEditFullSource->show();
    }
}

void KeyviaAnalogInputWidget::on_pBtnCCRefresh_clicked()
{
    if (isConnectedToService==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCHANNELCHOSE;

        emit sendInMessage(message);
    }
}
void KeyviaAnalogInputWidget::on_pBtnCCSave_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCHANNELCHOSE;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wCCRowCount);
    message.data[3] = HIBYTE(wCCRowCount);

    for (int i = 0; i < wCCRowCount; i++)
    {
        KeyviaComboBox2 *combox = ((KeyviaComboBox2 *)(CCTable->cellWidget(i, 3)));
        int value = combox->currentIndex();
        if (value !=0)
        {
            message.data[i*2+4] = LOBYTE(value-1);
            message.data[i*2+5] = HIBYTE(value-1);
        }
        else if (value ==0)
        {
            message.data[i*2+4] = LOBYTE(0xFFFF);
            message.data[i*2+5] = HIBYTE(0xFFFF);
        }
    }
    for (int i =wCCRowCount;i<moduleobject->KF130_RMList.size();i++)
    {
        message.data[i*2+4] = LOBYTE(0xFFFF);
        message.data[i*2+5] = HIBYTE(0xFFFF);
    }

    emit sendInMessage(message);
}
void KeyviaAnalogInputWidget::getConfigWord()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCFG;

    emit sendInMessage(message);
    labelNote->setText(tr("Reading configuration ..."));
}

void KeyviaAnalogInputWidget::getInChannelSource()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETINCHNNELSOURCE;

    emit sendInMessage(message);
}
void KeyviaAnalogInputWidget::hotRset()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;
    //热重启
    message.data[0] = 0;

    emit sendInMessage(message);

    //    QMessageBox::information(this, tr("Note"), tr("Reset successfuly"), QMessageBox::Ok);
}
void KeyviaAnalogInputWidget::receiveInMessage(TRXMessage message)
{
    if(message.id == ID_GETINCHNNELRANGE)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        //MM？
        //if ((wStart != 0)|| (wCount != wMRRowCount) || (0x20 == (data[10]&0x20)))
        if ((wStart != 0)|| (0x20 == (data[10]&0x20)))
        {
            return;
        }

        WORD wRange;
        WORD wControl;
        WORD wMaxValue;
        WORD wMinValue;
        WORD wPolarity;

        for(int i = 0; i < wCount; i++)
        {
            if(i  >= wMRRowCount) continue;
            wRange = MAKEWORD(data[17 + i*6], data[18 + i*6]);
            wControl = MAKEWORD(data[19 + i*6], data[20 + i*6]);
            wPolarity = MAKEWORD(data[21 + i*6], data[22 + i*6]);

            wMaxValue = wRangeMaxlist.at(i+wStart);
            wMinValue = wRangeMinlist.at(i+wStart);
            if ((wRange >= wMinValue) && (wRange <= wMaxValue))
            {
                //ui->tableWidget->item(i, 3)->setTextColor(QColor(0, 0, 255));
            }
            else
            {
                //ui->tableWidget->item(i, 3)->setTextColor(QColor(255, 0, 0));
            }

            ((KeyviaLineEdit *)(MRTable->cellWidget(i, 3)))->setText(QString::number(wRange));
            if (i < 6)
            {
                ((QComboBox *)(MRTable->cellWidget(i+wStart, 2)))->setCurrentIndex(wControl);
            }

            if((wPolarity == 0) || (wPolarity == 1))
            {
                ((QComboBox *)(MRTable->cellWidget(i+wStart, 1)))->setCurrentIndex(wPolarity);
            }
            else
            {

                //    return;
            }
        }

        if(currentUserType >= AdvancedUser)
        {
            //ui->pushButtonSet->setEnabled(true);
        }

    }
    else if(message.id == ID_SETINCHNNELRANGE)
    {
        QByteArray data = message.data;

        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wMRRowCount) || (0x20 == (data[10]&0x20)))
        {
            //ui->labelNote->setText(tr("Save failed."));
            return;
        }

        WORD wRange;
        WORD wControl;
        WORD wPolarity;
        for(int i = 0; i < wCount; i++)
        {
            wRange = MAKEWORD(data[17 + i*6], data[18 + i*6]);
            wControl = MAKEWORD(data[19 + i*6], data[20 + i*6]);
            wPolarity = MAKEWORD(data[21 + i*6], data[22 + i*6]);

            ((KeyviaLineEdit *)(MRTable->cellWidget(i, 3)))->setText(QString::number(wRange));
            //MRTable->item(i, 3)->setText(QString::number(wRange));

            if (i < 6)
            {
                ((QComboBox *)(MRTable->cellWidget(i, 2)))->setCurrentIndex(wControl);
            }

            if((wPolarity == 0) || (wPolarity == 1))
            {
                ((QComboBox *)(MRTable->cellWidget(i, 1)))->setCurrentIndex(wPolarity);
            }
            else
            {
                //ui->labelNote->setText(tr("Save failed."));
                return;
            }
        }

        //ui->labelNote->setText(tr("Save successfully."));
    }
    else if (message.id == ID_GETCHANNELCHOSE)
    {
        QByteArray data = message.data;
        for (int i =0;i<wCCRowCount;i++)
        {
            WORD wChannel = MAKEWORD(data[17+i*2],data[18+i*2]);
            if (wChannel==0xFFFF)
            {
                ((QComboBox *)(CCTable->cellWidget(i, 3)))->setCurrentIndex(0);
                continue;
            }
            ((QComboBox *)(CCTable->cellWidget(i, 3)))->setCurrentIndex(wChannel+1);
        }

        //pBtnCCSave->setDisabled(false);

    }
    else if (message.id == ID_SETCHANNELCHOSE)
    {
        QByteArray data = message.data;
        for (int i =0;i<wCCRowCount;i++)
        {
            KeyviaComboBox *combox = ((KeyviaComboBox *)(CCTable->cellWidget(i, 3)));
            int value = combox->currentIndex();
            WORD wChannel = MAKEWORD(data[17+i*2],data[18+i*2]);
            if (wChannel==0xFFFF)
            {
                if (value!=0)
                {
                    return;
                }
                continue;
            }
            else if (wChannel!=0xFFFF)
            {
                if (value !=wChannel+1)
                {
                    return;
                }
            }
        }
    }
    else if(message.id == ID_GETINCHNNELMANUAL)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wMCRowCount) || (0x20 == (data[10]&0x20)))
        {
            //ui->labelNote->setText(tr("Read failed."));
            return;
        }

        long lLPValue;
        WORD wFullValue;
        for(int i = 0; i < wCount; i++)
        {
            memcpy(&lLPValue, data.data()+17+i*6, 4);
            wFullValue = MAKEWORD(data[21 + i*6], data[22 + i*6]);

            //MCTable->item(i, 2)->setText(QString::number(lLPValue));
            //MCTable->item(i, 3)->setText(QString::number(wFullValue));
            ((KeyviaLineEdit *)MCTable->cellWidget(i,2))->setText(QString::number(lLPValue));
            ((KeyviaLineEdit *)MCTable->cellWidget(i,3))->setText(QString::number(wFullValue));
        }

        if(currentUserType >= AdvancedUser)
        {
            //ui->pushButtonSet->setEnabled(true);
        }

        //ui->labelNote->setText(tr("Read successfully."));
    }
    else if(message.id == ID_SETINCHNNELMANUAL)
    {
        QByteArray data = message.data;

        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wMCRowCount) || (0x20 == (data[10]&0x20)))
        {
            //ui->labelNote->setText(tr("Save failed."));
            return;
        }

        long lLPValue;
        WORD wFullValue;
        for(int i = 0; i < wCount; i++)
        {
            memcpy(&lLPValue, data.data()+17+i*6, 4);
            wFullValue = MAKEWORD(data[21 + i*6], data[22 + i*6]);

            ((KeyviaLineEdit *)MCTable->cellWidget(i,2))->setText(QString::number(lLPValue));
            ((KeyviaLineEdit *)MCTable->cellWidget(i,3))->setText(QString::number(wFullValue));

        }
    }
    else if(message.id == ID_GETINCHNNELSOURCE)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != 3) || (0x20 == (data[10]&0x20)))
        {

            return;
        }
        DWORD value;
        value =  MAKEDWORD(MAKEWORD(data[17],data[18]), MAKEWORD(data[19],data[20]));
        if (SOURCEVALIED == value)
            source1Com->setCurrentIndex(0);
        else
            source1Com->setCurrentIndex(1);

        value =  MAKEDWORD(MAKEWORD(data[21],data[22]), MAKEWORD(data[23],data[24]));
        if (SOURCEVALIED == value)
            source2Com->setCurrentIndex(0);
        else
            source2Com->setCurrentIndex(1);

        value =  MAKEDWORD(MAKEWORD(data[25],data[26]), MAKEWORD(data[27],data[28]));
        if (SOURCEVALIED == value)
            source3Com->setCurrentIndex(0);
        else
            source3Com->setCurrentIndex(1);

        if(currentUserType >= AdvancedUser)
        {
            //ui->pushButtonSet->setEnabled(true);
        }

        //ui->labelNote->setText(tr("Read successfully."));
    }
    else if(message.id == ID_SETINCHNNELSOURCE)
    {
        QByteArray data = message.data;

        if ((0x20 == (data[10]&0x20)))
        {
            //ui->labelNote->setText(tr("Save failed."));
            return;
        }

        //返回值有误 需要模块端调整规约

        //ui->labelNote->setText(tr("Save successfully."));

        //if (QMessageBox::warning(this, tr("Note"), tr("Enabled by restarting, restart rightnow?"),
        //                            QMessageBox::Ok, QMessageBox::Cancel) == QMessageBox::Ok)
        //{
        //    hotRset();
        //}
    }
    else if(message.id == ID_GETCFG)
    {
        QByteArray data = message.data;
        DWORD  dwCfgValue;
        int i = 0;
        for(; i < wACCfgItemCount; i++)
        {
            memcpy(&dwCfgValue, data.data()+ 15 + 4 *i, 4);
            if ((dwCfgValue | 0x00000000)!= 0x00000000)
            {
                isACOnCfg = true;
                break;
            }
        }

        if (i == wACCfgItemCount)
        {
            isACOnCfg = false;
        }

        if (true == isACOnCfg)
        {
            labelNote->setText(tr("Please disable all the protective functions first."));
        }
        else
        {
            getInChannelSource();
            labelNote->setText(tr("Ready"));
        }
    }
    else if(message.id == ID_GETINCHNNELSOURCE)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != 3) || (0x20 == (data[10]&0x20)))
        {
            labelNote->setText(tr("Read input source  status failed."));
            return;
        }
        DWORD value;
        value =  MAKEDWORD(MAKEWORD(data[17],data[18]), MAKEWORD(data[19],data[20]));
        if (SOURCEVALIED == value)
            wACSourceState[0] = 1;
        else
            wACSourceState[0] = 0;

        value =  MAKEDWORD(MAKEWORD(data[21],data[22]), MAKEWORD(data[23],data[24]));
        if (SOURCEVALIED == value)
            wACSourceState[1] = 1;
        else
            wACSourceState[1] = 0;

        value =  MAKEDWORD(MAKEWORD(data[25],data[26]), MAKEWORD(data[27],data[28]));
        if (SOURCEVALIED == value)
            wACSourceState[2] = 1;
        else
            wACSourceState[2] = 0;

        int currentIndex = pComACType->currentIndex();

        if (0 == currentIndex)
        {
            if (wACSourceState[0] == 0)
            {
                labelNote->setText(tr("Current loop is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
        else if (1 == currentIndex)
        {
            if (wACSourceState[1] == 0)
            {
                labelNote->setText(tr("Fiber 1 is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
        else if (2 == currentIndex)
        {
            if (wACSourceState[2] == 0)
            {
                labelNote->setText(tr("Fiber 2 is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
    }
    else if(message.id == ID_CALIBRCHNNELAUTO)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            labelNote->setText(tr("Calibration failed."));
            pBtnACSave->setEnabled(true);
        }
        else
        {
            labelNote->setText(tr("Calibration successfully."));
            pBtnACSave->setEnabled(true);
        }
    }

}
