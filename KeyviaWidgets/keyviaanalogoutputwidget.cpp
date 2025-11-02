#include "keyviaanalogoutputwidget.h"

#define	   SCHANNELOBJECT_NUM		7
KeyviaAnalogOutputWidget::KeyviaAnalogOutputWidget(QWidget *parent) :
    QWidget(parent)
{
    tr("No use this class");
    //setupAOWidget();
/*
    QVBoxLayout *configVLayout = new QVBoxLayout(this);
    configWidget->setLayout(configVLayout);
    QTableWidget *configTable =  new QTableWidget(this);
    configVLayout->addWidget(configTable);

    QHBoxLayout *pbtnHLayout = new QHBoxLayout();
    QPushButton *pBtn = new QPushButton();
    pBtn->setMaximumWidth(100);
    pBtn->setText("Save");
    pbtnHLayout->addSpacing(200);
    pbtnHLayout->addWidget(pBtn);
    configVLayout->addLayout(pbtnHLayout);
    //measureRangeVLayout->addWidget(pBtn);


    configTable->setColumnCount(7);
    configTable->setRowCount(2);

    configTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.")<<tr("Channel")<<tr("AI related")<<tr("Channel Type")<< tr("Ammeter") << tr("Value") << tr("Limits");
    configTable->setHorizontalHeaderLabels(headers);

    configTable->setItem(0,0,new QTableWidgetItem(QString(tr("1"))));

    configTable->setItem(0,1,new QTableWidgetItem(QString(tr("A01"))));

    QStringList pathway; //Channel
    pathway<<tr("Null")<<tr("Channel1")<< tr("Channel2") << tr("Channel3") << tr("Channel4") << tr("Channel5")
             << tr("Channel6") << tr("Channel7") << tr("Channel8") << tr("Channel9");
    QComboBox *com0_2 = new QComboBox();
    com0_2->addItems(pathway);
    configTable->setCellWidget(0,2,com0_2);

    QStringList pathType;//Channel类型
    pathType << tr("0~5V") << tr("0~10V") << tr("-5~5V") << tr("-10~10V") << tr("4~2-mA")
                <<tr("0~20mA") << tr("0~24mA");
    QComboBox *com0_3 = new QComboBox();
    com0_3->addItems(pathType);
    configTable->setCellWidget(0,3,com0_3);

    QStringList meterType; //Channel
    meterType<<tr("Unipolar")<<tr("Multipolar ");
    QComboBox *com0_4 = new QComboBox();
    com0_4->addItems(meterType);
    configTable->setCellWidget(0,4,com0_4);

    configTable->setItem(0,5,new QTableWidgetItem("1000"));
    configTable->setItem(0,6,new QTableWidgetItem("100~4000"));


    configTable->setItem(1,0,new QTableWidgetItem(QString(tr("2"))));
    configTable->setItem(1,1,new QTableWidgetItem(QString(tr("A02"))));


    QComboBox *com1_2 = new QComboBox();
    com1_2->addItems(pathway);
    configTable->setCellWidget(1,2,com1_2);

    QComboBox *com1_3 = new QComboBox();
    com1_3->addItems(pathType);
    configTable->setCellWidget(1,3,com1_3);


    QComboBox *com1_4 = new QComboBox();
    com1_4->addItems(meterType);
    configTable->setCellWidget(1,4,com1_4);

    configTable->setItem(1,5,new QTableWidgetItem("1000"));
    configTable->setItem(1,6,new QTableWidgetItem("100~4000"));


    for(int i = 0 ; i < 2 ; i++ )
    {
        for(int j = 5 ; j < 7 ;j++ )
            configTable->item(i,j)->setTextAlignment(Qt::AlignCenter);
        for(int j = 0 ; j < 2 ;j++ )
            configTable->item(i,j)->setTextAlignment(Qt::AlignCenter);
    }



    //设置列宽
    configTable->setColumnWidth(0,20);
    configTable->setColumnWidth(1,60);
    configTable->setColumnWidth(2,80);
    configTable->setColumnWidth(3,75);
    configTable->setColumnWidth(4,85);
    configTable->setColumnWidth(5,40);
    configTable->setColumnWidth(6,70);


    QVBoxLayout *outputcorrectLayout = new QVBoxLayout(this);
    calibrationWidget->setLayout(outputcorrectLayout);

    QLabel *correctTypeLabel = new QLabel();
    QComboBox *correctTypeComBo = new QComboBox();
    QHBoxLayout *correctTypeLayout = new QHBoxLayout();
    correctTypeLabel->setText(tr("Object"));
    correctTypeComBo->addItem(tr("Max. Range"));
    correctTypeComBo->addItem(tr("Zero Drift"));
    correctTypeLayout->addSpacing(120);
    correctTypeLayout->addWidget(correctTypeLabel);
    correctTypeLayout->addWidget(correctTypeComBo);
    correctTypeLayout->addSpacing(120);

    QLabel *correctpathwayLabel = new QLabel(this);
    QComboBox *correctpathwayCombo = new QComboBox(       );
    QHBoxLayout *correctpathwayLayout = new QHBoxLayout(       );
    correctpathwayLabel->setText("Channel");
    correctpathwayCombo->addItem(tr("A01"));
    correctpathwayCombo->addItem(tr("A02"));
    correctpathwayLayout->addSpacing(120);
    correctpathwayLayout->addWidget(correctpathwayLabel);
    correctpathwayLayout->addWidget(correctpathwayCombo);
    correctpathwayLayout->addSpacing(120);

    QLabel *correctpathwayTypeLabel = new QLabel(       );
    QComboBox *correctpathwayTypeCombo = new QComboBox(       );
    QHBoxLayout *correctpathwayTypeLayout = new QHBoxLayout(       );
    correctpathwayTypeLabel->setText("Channel Type");
    correctpathwayTypeCombo->addItems(pathway);
    correctpathwayTypeLayout->addSpacing(120);
    correctpathwayTypeLayout->addWidget(correctpathwayTypeLabel);
    correctpathwayTypeLayout->addWidget(correctpathwayTypeCombo);
    correctpathwayTypeLayout->addSpacing(120);

    QLabel *correctFirstValueLabel = new QLabel(       );
    QLineEdit *correctFirstValueLineEdit = new QLineEdit(       );
    QHBoxLayout *correctFirstValueLayout = new QHBoxLayout(       );
    correctFirstValueLineEdit->setMaximumWidth(60);
    correctFirstValueLabel->setText(tr("Initial Value"));
    correctFirstValueLayout->addSpacing(120);
    correctFirstValueLayout->addWidget(correctFirstValueLabel);
    correctFirstValueLayout->addWidget(correctFirstValueLineEdit);
    correctFirstValueLayout->addSpacing(120);

    QLabel *correctSourceValueLabel = new QLabel(       );
    QLineEdit *correctSourceValueLineEdit = new QLineEdit(       );
    QHBoxLayout *correctSourceValueLayout = new QHBoxLayout(       );
    correctSourceValueLineEdit->setMaximumWidth(60);
    correctSourceValueLabel->setText(tr("Source Value"));
    correctSourceValueLayout->addSpacing(120);
    correctSourceValueLayout->addWidget(correctSourceValueLabel);
    correctSourceValueLayout->addWidget(correctSourceValueLineEdit);
    correctSourceValueLayout->addSpacing(120);




    //按钮
    QHBoxLayout *BtnsAllHbox = new QHBoxLayout(         );
    BtnsAllHbox->addStretch();
    QHBoxLayout *BtnLHBox = new QHBoxLayout(         );
    BtnsAllHbox->addLayout(BtnLHBox);
    BtnLHBox->setSpacing(10);
    QLabel *BtnLHLable = new QLabel(         );
    BtnLHLable->setText(tr("Coarse"));
    BtnLHBox->addWidget(BtnLHLable);
    QVBoxLayout *BtnLVBox = new QVBoxLayout(         );
    BtnLHBox->addLayout(BtnLVBox);
    BtnLVBox->setSpacing(0);

    KeyviaButton *pBtnLU = new KeyviaButton(         );
    BtnLVBox->addWidget(pBtnLU);
    pBtnLU->setFixedSize(32,32);
    QString pathLULeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpUp.png");
    pBtnLU->setLeaveImage(&pathLULeave);
    QString pathLUOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpDown.png");
    pBtnLU->setOnImage(&pathLUOn);
    pBtnLU->setNoramlImage(&pathLULeave);
    pBtnLU->setStyleSheet("border:none");

    KeyviaButton *pBtnLD = new KeyviaButton(         );
    BtnLVBox->addWidget(pBtnLD);
    pBtnLD->setFixedSize(32,32);
    QString pathLDLeave =QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownUp.png");
    pBtnLD->setLeaveImage(&pathLDLeave);
    QString pathLDOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownDown.png");
    pBtnLD->setOnImage(&pathLDOn);
    pBtnLD->setNoramlImage(&pathLDLeave);
    pBtnLD->setStyleSheet("border:none");


    QHBoxLayout *BtnNHBox = new QHBoxLayout(         );
    BtnsAllHbox->addLayout(BtnNHBox);
    BtnNHBox->setSpacing(10);
    QLabel *BtnNHLable = new QLabel(         );
    BtnNHLable->setText(tr("Middle"));
    BtnNHBox->addWidget(BtnNHLable);
    QVBoxLayout *BtnNVBox = new QVBoxLayout(         );
    BtnNHBox->addLayout(BtnNVBox);
    BtnNVBox->setSpacing(0);

    KeyviaButton *pBtnNU = new KeyviaButton(         );
    BtnNVBox->addWidget(pBtnNU);
    pBtnNU->setFixedSize(32,32);
    QString pathNULeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpUp.png");
    pBtnNU->setLeaveImage(&pathNULeave);
    QString pathNUOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpDown.png");
    pBtnNU->setOnImage(&pathNUOn);
    pBtnNU->setNoramlImage(&pathNULeave);
    pBtnNU->setStyleSheet("border:none");

    KeyviaButton *pBtnND = new KeyviaButton(         );
    BtnNVBox->addWidget(pBtnND);
    pBtnND->setFixedSize(32,32);
    QString pathNDLeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownUp.png");
    pBtnND->setLeaveImage(&pathNDLeave);
    QString pathNDOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownDown.png");
    pBtnND->setOnImage(&pathNDOn);
    pBtnND->setNoramlImage(&pathNDLeave);
    pBtnND->setStyleSheet("border:none");



    QHBoxLayout *BtnSHBox = new QHBoxLayout(       );
    BtnsAllHbox->addLayout(BtnSHBox);
    BtnsAllHbox->addStretch();
    BtnSHBox->setSpacing(10);
    QLabel *BtnSHLable = new QLabel(       );
    BtnSHLable->setText(tr("Fine"));
    BtnSHBox->addWidget(BtnSHLable);
    QVBoxLayout *BtnSVBox = new QVBoxLayout(       );
    BtnSHBox->addLayout(BtnSVBox);
    BtnSVBox->setSpacing(0);

    KeyviaButton *pBtnSU = new KeyviaButton(       );
    BtnSVBox->addWidget(pBtnSU);
    pBtnSU->setFixedSize(32,32);
    QString pathSULeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpUp.png");
    pBtnSU->setLeaveImage(&pathSULeave);
    QString pathSUOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpDown.png");
    pBtnSU->setOnImage(&pathSUOn);
    pBtnSU->setNoramlImage(&pathSULeave);
    pBtnSU->setStyleSheet("border:none");

    KeyviaButton *pBtnSD = new KeyviaButton(       );
    BtnSVBox->addWidget(pBtnSD);
    pBtnSD->setFixedSize(32,32);
    QString pathSDLeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownUp.png");
    pBtnSD->setLeaveImage(&pathSDLeave);
    QString pathSDOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownDown.png");
    pBtnSD->setOnImage(&pathSDOn);
    pBtnSD->setNoramlImage(&pathSDLeave);
    pBtnSD->setStyleSheet("border:none");


    QHBoxLayout *pbtnSaveHLayout = new QHBoxLayout();
    QPushButton *pBtnSave = new QPushButton();
    pBtnSave->setMaximumWidth(100);
    pBtnSave->setText("Save");
    pbtnSaveHLayout->addSpacing(200);
    pbtnSaveHLayout->addWidget(pBtnSave);


    outputcorrectLayout->setSpacing(40);
    outputcorrectLayout->addStretch();
    outputcorrectLayout->addLayout(correctTypeLayout);
    outputcorrectLayout->addLayout(correctpathwayLayout);
    outputcorrectLayout->addLayout(correctpathwayTypeLayout);
    outputcorrectLayout->addLayout(correctFirstValueLayout);
    outputcorrectLayout->addLayout(correctSourceValueLayout);
    outputcorrectLayout->addLayout(BtnsAllHbox);
    outputcorrectLayout->addLayout(pbtnSaveHLayout);
    //outputcorrectLayout->addLayout(BtnNHBox);
    //outputcorrectLayout->addLayout(BtnSHBox);
    outputcorrectLayout->addStretch();
*/
}

void KeyviaAnalogOutputWidget::setupAOWidget()
{
    QVBoxLayout *outputLayout = new QVBoxLayout(this);
    setLayout(outputLayout);
    setContentsMargins(0,0,0,0);
    outputLayout->setContentsMargins(0,0,0,0);

    outputTabWidget = new QTabWidget(this);
    outputLayout->addWidget(outputTabWidget);


    configWidget = new QTableWidget(this);
    outputTabWidget->addTab(configWidget,tr("Channel Range"));

    calibrationWidget = new QWidget(this);
    outputTabWidget->addTab(calibrationWidget,tr("Calibration"));
    outputLayout = new QVBoxLayout(this);
    //this->setGeometry(0,0,480,570);
    setLayout(outputLayout);

    setupConfigWidget();
    setupCalibrationWidget();
    //setupConfigDataWidget();

}
void KeyviaAnalogOutputWidget::setupAODataWidget()
{
    setupConfigDataWidget();
    setupCalibrationDataWidget();
}
void KeyviaAnalogOutputWidget::setupConfigWidget()
{
    QVBoxLayout *configVLayout = new QVBoxLayout(this);
    configWidget->setLayout(configVLayout);
    configTable =  new KeyviaTableWidget(this);
    configVLayout->addWidget(configTable);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnCfgRefresh  = new QPushButton(this);
    pBtnCfgRefresh->setText(tr("Refresh"));
    pBtnCfgRefresh->setFixedWidth(70);
    pBtnCfgSave  = new QPushButton(this);
    pBtnCfgSave->setText(tr("Save"));
    pBtnCfgSave->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnCfgRefresh);
    pPbtnHBox->addWidget(pBtnCfgSave);
    pPbtnHBox->addStretch();
    configVLayout->addLayout(pPbtnHBox);

    //pBtnCfgSave->setDisabled(true);

    connect(pBtnCfgRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnCFGRefresh_clicked()));
    connect(pBtnCfgSave ,SIGNAL(clicked()),this,SLOT(on_pBtnCFGSave_clicked()));
    //设置table的大小
    wCfgRowCount = moduleobject->m_T130_RelayDispTable.wOutChannelCount;
    wCfgColCount = 6;

    configTable->setRowCount(wCfgRowCount);
    configTable->setColumnCount(wCfgColCount);

    configTable->verticalHeader()->setHidden(true);
    configTable->horizontalHeader()->setStretchLastSection(true);
    QStringList headers;
    headers<<tr("No.")<<tr("AI Mapping")<<tr("Polarity")<< tr("AO Type") << tr("Value") << tr("Limits");
    configTable->setHorizontalHeaderLabels(headers);

    //设置表头
    //QStringList header;
    //header<<tr("Name")<<tr("Lower Limit")<<tr("Upper Limit")<<tr("Range")<<tr("Channel Type")<<tr("Ammeter")<<tr("AI Related");

    configTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    configTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    configTable->verticalScrollBar()->setStyleSheet(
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
    //configTable->insertRow(0);
    //设置列宽
    configTable->setColumnWidth(0,36);
    configTable->setColumnWidth(1,97);
    configTable->setColumnWidth(2,93);
    configTable->setColumnWidth(3,95);
    configTable->setColumnWidth(4,57);
    configTable->setColumnWidth(5,60);


}
void KeyviaAnalogOutputWidget::setupConfigDataWidget()
{

    //初始化数据
    wCfgInChannelCount = moduleobject->m_T130_RelayDispTable.wInChannelCount;
    TOutputCH_Disp outChannelDisp;

    QList<TOutputCH_Disp> *list = &(moduleobject->outChannelList);
    QListIterator<TOutputCH_Disp> i(*list);

    int n = 0;
    QTableWidgetItem *item;
    QTableWidgetItem *item2;
    while(i.hasNext())
    {
        outChannelDisp = i.next();

        QString str = loadQStringDateFromGBK(outChannelDisp.strSymbol);

        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);

        configTable->setCellWidget(n, 0, name);
        connect(name,SIGNAL(clicked()),configTable,SLOT(myselectRow()));

        str = QString::number(outChannelDisp.wRangeMin)+"~"+QString::number(outChannelDisp.wRangeMax);
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);

        configTable->setCellWidget(n, 5, name);
        connect(name,SIGNAL(clicked()),configTable,SLOT(myselectRow()));


        KeyviaLineEdit *pline = new KeyviaLineEdit(this);
        //pline->setText(str);
        configTable->setCellWidget(n , 4,pline);
        pline->setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        pline->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        pline->installEventFilter(this->parentWidget()->parentWidget()
                                  );
        connect(pline,SIGNAL(clicked()),configTable,SLOT(myselectRow()));


        KeyviaComboBox2 *comBox = new KeyviaComboBox2(this->parentWidget());
        comBox->addItem(" 0 ~ 5 V");
        comBox->addItem(" 0 ~10 V");
        comBox->addItem("-5 ~ 5 V");
        comBox->addItem("-10~10 V");
        comBox->addItem(" 4 ~20mA");
        comBox->addItem(" 0 ~20mA");
        comBox->addItem(" 0 ~24mA");
        configTable->setCellWidget(n, 3, comBox);
        connect(comBox,SIGNAL(clicked()),configTable,SLOT(myselectRow()));

        comBox = new KeyviaComboBox2(this->parentWidget());
        comBox->addItem(tr("Bipolar"));
        comBox->addItem(tr("Unipolar"));
        configTable->setCellWidget(n, 2, comBox);
        connect(comBox,SIGNAL(clicked()),configTable,SLOT(myselectRow()));


        comBox = new KeyviaComboBox2(this->parentWidget());

        for(int j = 0; j < wCfgInChannelCount; j++)
        {

            comBox->addItem(tr("AI") + QString(" %1").arg(j+1));
        }

        comBox->addItem(tr("NULL"));
        configTable->setCellWidget(n, 1, comBox);
        connect(comBox,SIGNAL(clicked()),configTable,SLOT(myselectRow()));

       n++;
    }
}
void KeyviaAnalogOutputWidget::setupCalibrationWidget()
{
    //自动校验
    QVBoxLayout *VLay4 = new QVBoxLayout();
    QHBoxLayout *objectHLay = new QHBoxLayout();
    QHBoxLayout *channelHLay = new QHBoxLayout();
    QHBoxLayout *typeHLay = new QHBoxLayout();
    QHBoxLayout *initialHLay = new QHBoxLayout();
    QHBoxLayout *sourceHLay = new QHBoxLayout();

    QHBoxLayout *resoultHLay = new QHBoxLayout();

    calibrationWidget->setLayout(VLay4);

    QLabel *objectLabel = new QLabel();
    pComCaliObject = new QComboBox(this->parentWidget());
    pComCaliObject->setFixedWidth(130);
    objectLabel->setText(tr("Calibration Object"));
    pComCaliObject->addItem(tr("Zero Drift"));
    pComCaliObject->addItem(tr("Max. Range"));
    pComCaliObject->setCurrentIndex(0);
    objectHLay->addSpacing(70);
    objectHLay->addWidget(objectLabel);
    objectHLay->addWidget(pComCaliObject);
    objectHLay->addSpacing(70);

    QLabel *channelLabel = new QLabel();
    pComCaliChannel = new QComboBox(this->parentWidget());
    pComCaliChannel->setFixedWidth(130);
    channelLabel->setText(tr("Select AO"));
    pComCaliChannel->addItem(tr("AO 1"));
    pComCaliChannel->addItem(tr("AO 2"));
    pComCaliChannel->setCurrentIndex(0);
    channelHLay->addSpacing(70);
    channelHLay->addWidget(channelLabel);
    channelHLay->addWidget(pComCaliChannel);
    channelHLay->addSpacing(70);

    typeLabel = new QLabel();
    pComCaliType = new QComboBox(this->parentWidget());
    pComCaliType->setFixedWidth(130);
    typeLabel->setText(tr("AO Type"));
    pComCaliType->addItem("0 ~ 5  V");
    pComCaliType->addItem("0 ~ 10 V");
    pComCaliType->addItem("-5 ~ 5 V");
    pComCaliType->addItem("-10 ~ 10 V");
    pComCaliType->addItem("4 ~ 20 mA");
    pComCaliType->addItem("0 ~ 20 mA");
    pComCaliType->addItem("0 ~ 24 mA");

    pComCaliType->setCurrentIndex(0);
    typeHLay->addSpacing(70);
    typeHLay->addWidget(typeLabel);
    typeHLay->addWidget(pComCaliType);
    typeHLay->addSpacing(70);



    initvalueLabel = new QLabel();
    pLineEditInitValue = new QLineEdit();
    pLineEditInitValue->installEventFilter(this->parent()->parent());
    pLineEditInitValue->setFixedWidth(130);
    //pLineEditInitValue->setMaximumWidth(50);

    initvalueLabel->setText(tr("Digital output"));
    initialHLay->addSpacing(70);
    initialHLay->addWidget(initvalueLabel);
    initialHLay->addWidget(pLineEditInitValue);
    initialHLay->addSpacing(70);


    resoultLabel = new QLabel();
    pLineEditSourceValue = new QLineEdit();
    pLineEditSourceValue->installEventFilter(this->parent()->parent());
    pLineEditSourceValue->setFixedWidth(130);
    //pLineEditSourceValue->setMaximumWidth(50);
    resoultLabel->setText(tr("Measured Value"));
    resoultLabel->hide();
    pLineEditSourceValue->hide();

    sourceHLay->addSpacing(70);
    sourceHLay->addWidget(resoultLabel);
    sourceHLay->addWidget(pLineEditSourceValue);
    sourceHLay->addSpacing(70);

    QHBoxLayout *pInfoHBox  = new QHBoxLayout(this);
    labelNote2 = new QLabel(this);
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    //labelNote2->setPalette(paWhite);
    labelNote2->setText(tr(""));
    labelNote2->setFixedHeight(50);
    pInfoHBox->addStretch();
    pInfoHBox->addWidget(labelNote2);
    pInfoHBox->addStretch();

    //按钮
    QHBoxLayout *BtnsAllHbox = new QHBoxLayout();
    BtnsAllHbox->setSpacing(50);
    BtnsAllHbox->addStretch();
    QHBoxLayout *BtnLHBox = new QHBoxLayout();
    BtnsAllHbox->addLayout(BtnLHBox);
    BtnLHBox->setSpacing(10);
    QLabel *BtnLHLable = new QLabel(         );
    BtnLHLable->setText(tr("Coarse"));
    BtnLHBox->addWidget(BtnLHLable);
    QVBoxLayout *BtnLVBox = new QVBoxLayout(         );
    BtnLHBox->addLayout(BtnLVBox);
    BtnLVBox->setSpacing(0);

    KeyviaButton *pBtnLU = new KeyviaButton(         );
    BtnLVBox->addWidget(pBtnLU);
    pBtnLU->setFixedSize(32,32);
    QString pathLULeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpUp.png");
    pBtnLU->setLeaveImage(&pathLULeave);
    QString pathLUOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpDown.png");
    pBtnLU->setOnImage(&pathLUOn);
    pBtnLU->setNoramlImage(&pathLULeave);
    pBtnLU->setStyleSheet("border:none");

    KeyviaButton *pBtnLD = new KeyviaButton(         );
    BtnLVBox->addWidget(pBtnLD);
    pBtnLD->setFixedSize(32,32);
    QString pathLDLeave =QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownUp.png");
    pBtnLD->setLeaveImage(&pathLDLeave);
    QString pathLDOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownDown.png");
    pBtnLD->setOnImage(&pathLDOn);
    pBtnLD->setNoramlImage(&pathLDLeave);
    pBtnLD->setStyleSheet("border:none");


    QHBoxLayout *BtnNHBox = new QHBoxLayout(         );
    BtnsAllHbox->addLayout(BtnNHBox);
    BtnNHBox->setSpacing(10);
    QLabel *BtnNHLable = new QLabel(         );
    BtnNHLable->setText(tr("Middle"));
    BtnNHBox->addWidget(BtnNHLable);
    QVBoxLayout *BtnNVBox = new QVBoxLayout(         );
    BtnNHBox->addLayout(BtnNVBox);
    BtnNVBox->setSpacing(0);

    KeyviaButton *pBtnNU = new KeyviaButton(         );
    BtnNVBox->addWidget(pBtnNU);
    pBtnNU->setFixedSize(32,32);
    QString pathNULeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpUp.png");
    pBtnNU->setLeaveImage(&pathNULeave);
    QString pathNUOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpDown.png");
    pBtnNU->setOnImage(&pathNUOn);
    pBtnNU->setNoramlImage(&pathNULeave);
    pBtnNU->setStyleSheet("border:none");

    KeyviaButton *pBtnND = new KeyviaButton(         );
    BtnNVBox->addWidget(pBtnND);
    pBtnND->setFixedSize(32,32);
    QString pathNDLeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownUp.png");
    pBtnND->setLeaveImage(&pathNDLeave);
    QString pathNDOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownDown.png");
    pBtnND->setOnImage(&pathNDOn);
    pBtnND->setNoramlImage(&pathNDLeave);
    pBtnND->setStyleSheet("border:none");



    QHBoxLayout *BtnSHBox = new QHBoxLayout(       );
    BtnsAllHbox->addLayout(BtnSHBox);
    BtnsAllHbox->addStretch();
    BtnSHBox->setSpacing(10);
    QLabel *BtnSHLable = new QLabel(       );
    BtnSHLable->setText(tr("Fine"));
    BtnSHBox->addWidget(BtnSHLable);
    QVBoxLayout *BtnSVBox = new QVBoxLayout(       );
    BtnSHBox->addLayout(BtnSVBox);
    BtnSVBox->setSpacing(0);

    KeyviaButton *pBtnSU = new KeyviaButton(       );
    BtnSVBox->addWidget(pBtnSU);
    pBtnSU->setFixedSize(32,32);
    QString pathSULeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpUp.png");
    pBtnSU->setLeaveImage(&pathSULeave);
    QString pathSUOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/UpDown.png");
    pBtnSU->setOnImage(&pathSUOn);
    pBtnSU->setNoramlImage(&pathSULeave);
    pBtnSU->setStyleSheet("border:none");

    KeyviaButton *pBtnSD = new KeyviaButton(       );
    BtnSVBox->addWidget(pBtnSD);
    pBtnSD->setFixedSize(32,32);
    QString pathSDLeave = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownUp.png");
    pBtnSD->setLeaveImage(&pathSDLeave);
    QString pathSDOn = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/Test/DownDown.png");
    pBtnSD->setOnImage(&pathSDOn);
    pBtnSD->setNoramlImage(&pathSDLeave);
    pBtnSD->setStyleSheet("border:none");





    QHBoxLayout *pPbtnHBox = new QHBoxLayout();

    pBtnCaliSave  = new QPushButton(this);

    pBtnCaliReadBase = new QPushButton(this);
    pBtnCaliStart = new QPushButton(this);
    pBtnCaliStop = new QPushButton(this);
    pBtnCaliSave->setText(tr("Save"));
    pBtnCaliSave->setFixedWidth(70);
    pBtnCaliReadBase->setText(tr("Refresh"));
    pBtnCaliReadBase->setFixedWidth(70);
    pBtnCaliStart->setText(tr("Start"));
    pBtnCaliStart->setFixedWidth(70);
    pBtnCaliStop->setText(tr("Stop"));
    pBtnCaliStop->setFixedWidth(70);

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnCaliReadBase);
    pPbtnHBox->addWidget(pBtnCaliStart);
    pPbtnHBox->addWidget(pBtnCaliStop);
    pPbtnHBox->addWidget(pBtnCaliSave);
    pPbtnHBox->addStretch();

    VLay4->setSpacing(0);

    VLay4->addSpacing(50);

    VLay4->addLayout(objectHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(channelHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(typeHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(initialHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(sourceHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(pInfoHBox);
    //VLay4->addSpacing(40);
    VLay4->addStretch();
    VLay4->addLayout(BtnsAllHbox);
    VLay4->addSpacing(20);
    VLay4->addLayout(pPbtnHBox);

    //VLay4->addSpacing(40);
    //VLay4->addLayout(pPbtnHBox);
    //VLay4->addStretch();


    connect(pBtnLU,SIGNAL(clicked()),this,SLOT(on_pBtnLU_clicked()));
    connect(pBtnLD,SIGNAL(clicked()),this,SLOT(on_pBtnLD_clicked()));
    connect(pBtnNU,SIGNAL(clicked()),this,SLOT(on_pBtnNU_clicked()));
    connect(pBtnND,SIGNAL(clicked()),this,SLOT(on_pBtnND_clicked()));
    connect(pBtnSU,SIGNAL(clicked()),this,SLOT(on_pBtnSU_clicked()));
    connect(pBtnSD,SIGNAL(clicked()),this,SLOT(on_pBtnSD_clicked()));

    connect(pComCaliObject,SIGNAL(currentIndexChanged(int)),this,SLOT(on_comboBoxObject_currentIndexChanged(int)));
    connect(pComCaliChannel,SIGNAL(currentIndexChanged(int)),this,SLOT(on_comboBoxChannel_currentIndexChanged(int)));
    connect(pComCaliType,SIGNAL(currentIndexChanged(int)),this,SLOT(on_comboBoxType_currentIndexChanged(int)));

    connect(pBtnCaliSave ,SIGNAL(clicked()),this,SLOT(on_pBtnCaliSave_clicked()));
    connect(pBtnCaliReadBase ,SIGNAL(clicked()),this,SLOT(on_pBtnCaliReadBase_clicked()));
    connect(pBtnCaliStart ,SIGNAL(clicked()),this,SLOT(on_pBtnCaliRefresh_clicked()));
    connect(pBtnCaliStop ,SIGNAL(clicked()),this,SLOT(on_pBtnCaliStop_clicked()));
}

void KeyviaAnalogOutputWidget::setupCalibrationDataWidget()
{

    wCaliFrameCount = 0;

    //初始化一次时钟
    QTimer::singleShot(100, this, SLOT(on_pBtnCaliReadBase_clicked()));

    //初始化时钟
    pCaliTimer = new QTimer(this);
    connect(pCaliTimer, SIGNAL(timeout()), this, SLOT(timeOutDone()));

    pBtnCaliStart->setDisabled(true);
}
void KeyviaAnalogOutputWidget::on_pBtnLU_clicked()
{
    WORD wValue = pLineEditInitValue->text().toUShort();
    wValue += 100;
    pLineEditInitValue->setText(QString::number(wValue));
}
void KeyviaAnalogOutputWidget::on_pBtnLD_clicked()
{
    WORD wValue = pLineEditInitValue->text().toUShort();
    wValue -= 100;
    pLineEditInitValue->setText(QString::number(wValue));
}
void KeyviaAnalogOutputWidget::on_pBtnNU_clicked()
{
    WORD wValue = pLineEditInitValue->text().toUShort();
    wValue += 10;
    pLineEditInitValue->setText(QString::number(wValue));
}
void KeyviaAnalogOutputWidget::on_pBtnND_clicked()
{
    WORD wValue = pLineEditInitValue->text().toUShort();
    wValue -= 10;
    pLineEditInitValue->setText(QString::number(wValue));
}
void KeyviaAnalogOutputWidget::on_pBtnSU_clicked()
{
    WORD wValue = pLineEditInitValue->text().toUShort();
    wValue += 1;
    pLineEditInitValue->setText(QString::number(wValue));
}
void KeyviaAnalogOutputWidget::on_pBtnSD_clicked()
{
    WORD wValue = pLineEditInitValue->text().toUShort();
    wValue -= 1;
    pLineEditInitValue->setText(QString::number(wValue));
}
void KeyviaAnalogOutputWidget::on_pBtnCFGRefresh_clicked()
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETOUTCHNNELPARAM;

        emit sendOutMessage(message);
        //ui->labelNote->setText(tr("Reading ..."));
    }

}
void KeyviaAnalogOutputWidget::on_pBtnCFGSave_clicked()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETOUTCHNNELPARAM;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wCfgRowCount);
    message.data[3] = HIBYTE(wCfgRowCount);

    WORD wCtrlWord;
    WORD wInChannel;
    WORD wValue;
    int index;

    for (int i = 0; i < wCfgRowCount; i++)
    {
        index  = ((QComboBox *)(configTable->cellWidget(i, 3)))->currentIndex();

        wCtrlWord = (WORD)index;
        index = ((QComboBox *)(configTable->cellWidget(i, 2)))->currentIndex();
        wCtrlWord |= ((WORD)index << 4);

        message.data[4 + i*6] = LOBYTE(wCtrlWord);
        message.data[5 + i*6] = HIBYTE(wCtrlWord);

        //关联通道
        index = ((QComboBox *)(configTable->cellWidget(i, 1)))->currentIndex();
        wInChannel = (WORD)index;
        message.data[6 + i*6] = LOBYTE(wInChannel);
        message.data[7 + i*6] = HIBYTE(wInChannel);

        wValue = ((QLineEdit *)(configTable->cellWidget(i, 4)))->text().toUShort();
        message.data[8 + i*6] = LOBYTE(wValue);
        message.data[9 + i*6] = HIBYTE(wValue);
    }

    emit sendOutMessage(message);

}

void KeyviaAnalogOutputWidget::UpdateInitAndSourceValue()
{
    int channel = pComCaliChannel->currentIndex();
    int type = pComCaliObject->currentIndex();
    int object = pComCaliType->currentIndex();

    WORD wInitValue = g_wCaliInitValue[(channel * SCHANNELOBJECT_NUM * 3) + type * SCHANNELOBJECT_NUM + object];
    WORD wSourceValue = g_wCaliInitValue[(channel * SCHANNELOBJECT_NUM * 3) + 2 * SCHANNELOBJECT_NUM + object];

    pLineEditInitValue->setText(QString::number(wInitValue));
    pLineEditSourceValue->setText(QString::number(wSourceValue));
}
void KeyviaAnalogOutputWidget::timeOutDone()
{
    WORD wInitValue;
    TRXMessage message;
    message.type = 0;
    message.id = ID_CALIBRCHNNELAUTO;
    BYTE typedata;
    BYTE type = (BYTE)(pComCaliObject->currentIndex());
    BYTE channel = (BYTE)(pComCaliChannel->currentIndex());
    BYTE object = (BYTE)(pComCaliType->currentIndex());

    if (type == 1)		//满值
    {
    //    message.data[0] = 2;
        typedata = 120 + object;
    }
    else						//零漂
    {
     //   message.data[0] = 1;
        typedata = 100 + object;
    }

    message.data[0] = typedata;
    message.data[1] = channel;

    wInitValue = pLineEditInitValue->text().toUShort();
    message.data[2] = LOBYTE(wInitValue);
    message.data[3] = HIBYTE(wInitValue);

    emit sendOutMessage(message);
}
void KeyviaAnalogOutputWidget::on_comboBoxChannel_currentIndexChanged(int index)
{
    UpdateInitAndSourceValue();
}
void KeyviaAnalogOutputWidget::on_comboBoxObject_currentIndexChanged(int index)
{
    if(index == 0)
    {
        pLineEditSourceValue->hide();
        resoultLabel->hide();
    }
    else
    {
        pLineEditSourceValue->show();
        resoultLabel->show();
    }

    UpdateInitAndSourceValue();
}
void KeyviaAnalogOutputWidget::on_comboBoxType_currentIndexChanged(int index)
{
    UpdateInitAndSourceValue();
}
void KeyviaAnalogOutputWidget::on_pBtnCaliStop_clicked()
{
    if(isConnectedToService==true)
    {
      pCaliTimer->stop();
      pBtnCaliStart->setEnabled(true);
      pBtnCaliStop->setDisabled(true);

      labelNote2->setText(tr("Stoped calibrate."));
    }
}
void KeyviaAnalogOutputWidget::on_pBtnCaliReadBase_clicked()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCHNNELAUTO;
    emit sendOutMessage(message);

    labelNote2->setText(tr("reading..."));
}
void KeyviaAnalogOutputWidget::on_pBtnCaliRefresh_clicked()
{
    pCaliTimer->start(1000);
    pBtnCaliStop->setEnabled(true);
    pBtnCaliStart->setDisabled(true);
    labelNote2->setText(tr("Start calibrating..."));

}
void KeyviaAnalogOutputWidget::on_pBtnCaliSave_clicked()
{

    WORD wInitValue;
    WORD wSourceValue;
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCHNNELAUTO;

    BYTE datatype;

    BYTE type = (BYTE)(pComCaliObject->currentIndex());
    BYTE channel = (BYTE)(pComCaliChannel->currentIndex());
    BYTE object = (BYTE)(pComCaliType->currentIndex());

    if (type == 1)		//满值
    {
        message.data[0] = 2;
        datatype = 120 + object;
    }
    else						//零漂
    {
        message.data[0] = 1;
        datatype = 100 + object;
    }

    message.data[1] = datatype;
    message.data[2] = channel;

    wInitValue = pLineEditInitValue->text().toUShort();
    message.data[3] = LOBYTE(wInitValue);
    message.data[4] = HIBYTE(wInitValue);

    if (type == 1)		//满值
    {
        datatype = 140 + object;
        message.data[5] = datatype;
        message.data[6] = channel;
        pLineEditSourceValue->text().toUShort();
        message.data[7] = LOBYTE(wSourceValue);
        message.data[8] = HIBYTE(wSourceValue);
    }

    emit sendOutMessage(message);
    labelNote2->setText(tr("Saving..."));
}
void KeyviaAnalogOutputWidget::receiveOutMessage(TRXMessage message)
{
    if (message.id == ID_GETOUTCHNNELPARAM)
    {
         QByteArray data = message.data;
         WORD wStart = MAKEWORD(data[13],data[14]);
         WORD wCount = MAKEWORD(data[15],data[16]);

         if ((0x20 == (data[10]&0x20))|| (wStart + wCount > wCfgRowCount))
         {
              //ui->labelNote->setText(tr("Read failed."));
              return;
         }
         WORD wCtrlWord;
         WORD wInChannel;
         WORD wValue;
         WORD wMaxValue;
         WORD wMinValue;

         for (int i = 0; i < wCfgRowCount; i++)
         {
             wCtrlWord = MAKEWORD(data[17 + i*6],data[18 + i*6]);
             wInChannel = MAKEWORD(data[19 + i*6],data[20 + i*6]);
             wValue = MAKEWORD(data[21 + i*6],data[22 + i*6]);

             ((QComboBox *)(configTable->cellWidget(i, 3)))->setCurrentIndex((wCtrlWord & 0x0F));
             ((QComboBox *)(configTable->cellWidget(i, 2)))->setCurrentIndex(((wCtrlWord>>4) & 0x0F));

             if (wInChannel >= wCfgInChannelCount)     //可以关联无通道 就是不关联任何输入通道
             {
                 wInChannel = wCfgInChannelCount;
             }

             ((QComboBox *)(configTable->cellWidget(i, 1)))->setCurrentIndex(wInChannel);


             //wMaxValue = configTable->item(i, 2)->text().toFloat();
             //wMinValue = configTable->item(i, 1)->text().toFloat();
//             QTableWidgetItem *item;
//             item = configTable->item(i,4);
//             if ((wValue >= wMinValue) && (wValue <= wMaxValue))
//             {
//                 item->setTextColor(QColor(0, 0, 255));
//             }
//             else
//             {
//                 item->setTextColor(QColor(255, 0, 0));
//             }

             QLineEdit * pLineEdit1 =(QLineEdit *) (configTable->cellWidget(i,4));
             pLineEdit1->setText(QString::number(wValue));
             //configTable->setItem(i,4,item);
        }

        if(currentUserType >= AdvancedUser)
        {
            pBtnCfgSave->setEnabled(true);
        }

        //ui->labelNote->setText(tr("Read successfully."));

    }
    else if (message.id == ID_SETOUTCHNNELPARAM)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13],data[14]);
        WORD wCount = MAKEWORD(data[15],data[16]);

        if (0x20 == (data[10]&0x20))
        {
            //ui->labelNote->setText(tr("Save failed."));
            return;
        }

        if (wStart + wCount == wCfgRowCount)
        {
            WORD wCtrlWord;
            WORD wInChannel;
            WORD wValue;

            for (int i = 0; i < wCfgRowCount; i++)
            {
                wCtrlWord = MAKEWORD(data[17 + i*6],data[18 + i*6]);
                wInChannel = MAKEWORD(data[19 + i*6],data[20 + i*6]);
                wValue = MAKEWORD(data[21 + i*6],data[22 + i*6]);

                ((QComboBox *)(configTable->cellWidget(i, 3)))->setCurrentIndex((wCtrlWord & 0x0F));
                ((QComboBox *)(configTable->cellWidget(i, 2)))->setCurrentIndex(((wCtrlWord>>4) & 0x0F));

                if (wInChannel >= wCfgInChannelCount)     //可以关联无通道 就是不关联任何输入通道
                {
                    wInChannel = wCfgInChannelCount;
                }

                ((QComboBox *)(configTable->cellWidget(i, 1)))->setCurrentIndex(wInChannel);


                QLineEdit * pLineEdit1 =(QLineEdit *) (configTable->cellWidget(i,4));
                pLineEdit1->setText(QString::number(wValue));
           }

           //ui->labelNote->setText(tr("Save successfully."));
        }
        else
        {
            //ui->labelNote->setText(tr("Save failed."));
        }
    }
    else if (message.id == ID_GETCHNNELAUTO)
    {
         QByteArray data = message.data;
         WORD wCount = data[13];

         if ((0x20 == (data[10]&0x20)))
         {
              labelNote2->setText(tr("Read failed."));
              return;
         }

         BYTE type;
         BYTE channel;
         WORD wValue;
         int index;
         for (int i = 0; i < wCount; i++)
         {
             type = data[14 + i*4];
             channel = data[15 + i*4];
             wValue = MAKEWORD(data[16 + i*4], data[17 + i*4]);


             if (channel == 0)		//通道 AO 1
             {
                 index = 0;
             }
             else		        //通道 AO 2
             {
                 index = SCHANNELOBJECT_NUM * 3;
             }

             if (type < 107 && type >= 100)		//零漂
             {
                 index += (type - 100);
                 g_wCaliInitValue[index] = wValue;
             }
             else if (type < 127 && type >= 120)				//满值
             {
                 index += ((type - 120) + SCHANNELOBJECT_NUM);
                 g_wCaliInitValue[index] = wValue;
             }
             else														//源值
             {
                 index += ((type - 140) +SCHANNELOBJECT_NUM *2);
                 g_wCaliInitValue[index] = wValue;
             }
         }

         UpdateInitAndSourceValue();
         pBtnCaliStart->setEnabled(true);
         pBtnCaliStop->setDisabled(true);

         labelNote2->setText(tr("Read successfully"));
    }
    else if (message.id == ID_SETCHNNELAUTO)
    {
         QByteArray data = message.data;

         if ((0x20 == (data[10]&0x20)))
         {
              labelNote2->setText(tr("Save failed."));
              return;
         }
         labelNote2->setText(tr("Save successfully."));
    }
}
