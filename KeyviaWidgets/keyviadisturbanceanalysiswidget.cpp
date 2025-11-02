/*************************************************************************
*
*   KeyviaDisturbanceAnalysis
*
*
*   软件模块：录波绘图页面，上级页面是录波列表页面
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
#include "keyvianotebox.h"
#include "global/global.h"

#include "keyviadisturbanceanalysiswidget.h"

KeyviaDisturbanceAnalysis::KeyviaDisturbanceAnalysis(QWidget *parent)
    :QWidget(parent)
{


    QVBoxLayout *mainVLayout = new QVBoxLayout(this);
    setGeometry(0,0,480,600);

    bloadCFG=false;            //是否已经加载完CFG数据
    bloadDAT=false;            //是否已经加载完DAT数据
    binitDat=false;            //是否使用过DAT文件，用于析构时释放内存
    bisPlot1focus=false;

    bstartTransmateDat=false;
    brefreshALL=false;


    rangemax=5;
    rangemin=0;

    message=new QMessageBox(this);
    QString setStyleSheetstr;
#ifdef Q_OS_LINUX
     setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200)}";
#else
      setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80)}";
#endif

    message->setStyleSheet(setStyleSheetstr);
    message->removeButton(message->button(QMessageBox::Close));
    message->removeButton(message->button(QMessageBox::Ok));
    message->addButton(QMessageBox::Close);
    message->addButton(QMessageBox::Ok);

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    setLayout(mainVLayout);

    channelname = new QLabel(this);
    channelname->setText(tr("Channel"));
    channelname->setFixedWidth(70);
    channelname->setAlignment(Qt::AlignCenter);
    channelname->setPalette(paWhite);

    wavedata = new QLabel(this);
    wavedata->setText(tr("Wave"));
    wavedata->setAlignment(Qt::AlignCenter);
    wavedata->setPalette(paWhite);

    QHBoxLayout *titleHlayout = new QHBoxLayout();
    titleHlayout->addWidget(channelname);
    titleHlayout->addWidget(wavedata);

//三排下拉框
    plot1Combox = new QComboBox(this);
    plot1ComboxA = new QComboBox(this);
    plot1ComboxB = new QComboBox(this);

    plot1Combox  ->setObjectName("plot1Combox");
    plot1ComboxA ->setObjectName("plot1Combox");
    plot1ComboxB ->setObjectName("plot1Combox");

    plot1Combox->setFixedWidth(60);
    plot1ComboxA->setFixedWidth(60);
    plot1ComboxB->setFixedWidth(60);

    plot1Combox->setFixedHeight(40);
    plot1ComboxA->setFixedHeight(40);
    plot1ComboxB->setFixedHeight(40);


    plot1Combox->setIconSize(QSize(1,50));
    plot1ComboxA->setIconSize(QSize(1,50));
    plot1ComboxB->setIconSize(QSize(1,50));
#ifdef Q_OS_LINUX
    plot1Combox->setStyleSheet("QScrollBar:vertical {width: 45px;} \
                                QComboBox{background-color:rgb(160,0,0);color:rgb(255,255,255);}\
                               ");
    plot1ComboxA->setStyleSheet("QScrollBar:vertical {width: 45px;} \
                                QComboBox{background-color:rgb(0,160,0);color:rgb(255,255,255);}\
                               ");
    plot1ComboxB->setStyleSheet("QScrollBar:vertical {width: 45px;} \
                                QComboBox{background-color:rgb(0,0,160);color:rgb(255,255,255);}\
                               ");
#else
    plot1Combox->setStyleSheet("QScrollBar:vertical {width: 45px;} \
                                QComboBox{background-color:rgb(0,0,160);color:rgb(255,255,255);}\
                               ");
    plot1ComboxA->setStyleSheet("QScrollBar:vertical {width: 45px;} \
                                QComboBox{background-color:rgb(0,160,0);color:rgb(255,255,255);}\
                               ");
    plot1ComboxB->setStyleSheet("QScrollBar:vertical {width: 45px;} \
                                QComboBox{background-color:rgb(160,0,0);color:rgb(255,255,255);}\
                               ");
#endif

    plot1Combox->installEventFilter(this);
    plot1ComboxA->installEventFilter(this);
    plot1ComboxB->installEventFilter(this);

    connect(plot1Combox,SIGNAL(currentIndexChanged(int)),this,SLOT(plotWaveSlot()));
    connect(plot1ComboxA,SIGNAL(currentIndexChanged(int)),this,SLOT(plotWaveSlot()));
    connect(plot1ComboxB,SIGNAL(currentIndexChanged(int)),this,SLOT(plotWaveSlot()));

    plot1=new QCustomPlot(this);

    QFont ft;
    ft.setPointSize(20);
    QFont yft;
    ft.setPointSize(14);

    plot1->setNotAntialiasedElements(QCP::aeAll);
    plot1->xAxis->setLabelFont(ft);
    plot1->xAxis->setTickLabelFont(ft);
    plot1->yAxis->setLabelFont(ft);
    plot1->yAxis->setTickLabelFont(yft);
    plot1->axisRect()->setupFullAxesBox();
    plot1->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    plot1->xAxis->setLabelPadding(0);

    plot1->setObjectName("plot1");

    plot1->installEventFilter(this);

    xEnlarge=new QPushButton(this);
    xEnlarge->setText(tr("←→"));
    xEnlarge->setFixedWidth(60);
    xEnlarge->setFixedHeight(40);
    xEnlarge->hide();
    connect(xEnlarge,SIGNAL(clicked(bool)),this,SLOT(plotXEnlargeSlot()));

    xNarrow=new QPushButton(this);
    xNarrow->setText(tr("→←"));
    xNarrow->setFixedWidth(60);
    xNarrow->setFixedHeight(40);
    xNarrow->hide();
    connect(xNarrow,SIGNAL(clicked(bool)),this,SLOT(plotXNarrowSlot()));

    yEnlarge=new QPushButton(this);
    yEnlarge->setText(tr("↑\n↓"));   
    yEnlarge->setFixedWidth(40);
    yEnlarge->setFixedHeight(60);
    yEnlarge->hide();
    connect(yEnlarge,SIGNAL(clicked(bool)),this,SLOT(plotYEnlargeSlot()));

    yNarrow=new QPushButton(this);
    yNarrow->setText(tr("↓\n↑")); 
    yNarrow->setFixedWidth(40);
    yNarrow->setFixedHeight(60);
    yNarrow->hide();
    connect(yNarrow,SIGNAL(clicked(bool)),this,SLOT(plotYNarrowSlot()));

    normalSize=new QPushButton(this);
    normalSize->setText(tr("Original Range"));
    normalSize->setFixedWidth(150);
    normalSize->setFixedHeight(40);
    normalSize->hide();
    connect(normalSize,SIGNAL(clicked(bool)),this,SLOT(plotNormalSizeSlot()));
#ifdef Q_OS_LINUX
    xEnlarge->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    xNarrow->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    yEnlarge->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    yNarrow->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    normalSize->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    xEnlarge->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    xNarrow->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    yEnlarge->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    yNarrow->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    normalSize->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    QVBoxLayout *plot1Vlayout = new QVBoxLayout();
    QHBoxLayout *plot1Hlayout = new QHBoxLayout();
    QVBoxLayout *plot1VLayout = new QVBoxLayout();
    QVBoxLayout *plot1buttonVLayout = new QVBoxLayout();
    QHBoxLayout *plot1HlayoutA = new QHBoxLayout();


    plot1VLayout->addStretch();
    plot1VLayout->addWidget(plot1Combox);
    plot1VLayout->addWidget(plot1ComboxA);
    plot1VLayout->addWidget(plot1ComboxB);
    plot1VLayout->addStretch();

    plot1buttonVLayout->addStretch();
    plot1buttonVLayout->addWidget(yEnlarge);
    plot1buttonVLayout->addWidget(yNarrow);
    plot1buttonVLayout->addStretch();

    plot1HlayoutA->addWidget(normalSize);
    plot1HlayoutA->addStretch();
    plot1HlayoutA->addWidget(xEnlarge);
    plot1HlayoutA->addWidget(xNarrow);
    plot1HlayoutA->addStretch();

    plot1Hlayout->addLayout(plot1VLayout);
    plot1Hlayout->addLayout(plot1buttonVLayout);
    plot1Hlayout->addWidget(plot1);
    plot1Vlayout->addLayout(plot1Hlayout);
    plot1Vlayout->addLayout(plot1HlayoutA);

    pplot1GBox = new QGroupBox(this);
    pplot1GBox->setStyleSheet("QGroupBox{border:none} border:none");
    pplot1GBox->setLayout(plot1Vlayout);

    QVBoxLayout *detailsVlayout = new QVBoxLayout();
//定义信息条
    QLabel   *Station_name_pri =new QLabel(this);
    QLabel   *Dev_type_pri =new QLabel(this);
    QLabel   *Year_pri =new QLabel(this);
    QLabel   *Total_count_pri =new QLabel(this);
    QLabel   *A_Count_pri =new QLabel(this);
    QLabel   *D_Count_pri =new QLabel(this);
    QLabel   *Primary_pri =new QLabel(this);
    QLabel   *Secondary_pri =new QLabel(this);
    QLabel   *PS_pri =new QLabel(this);
    QLabel   *Grid_Frequency_pri =new QLabel(this);
    QLabel   *Sampling_Frequency_pri =new QLabel(this);

//cfg文件记载的信息
    Station_name_pri->setText(tr("Station Name:"));
    Dev_type_pri->setText(tr("Dev Type:"));
    Year_pri->setText(tr("Year:"));
    Total_count_pri->setText(tr("Total Channels:"));
    A_Count_pri->setText(tr("Analog Channels:"));
    D_Count_pri->setText(tr("Digital Channels:"));
    Primary_pri->setText(tr("Primary:"));
    Secondary_pri->setText(tr("Secondary:"));
    PS_pri->setText(tr("PS:"));
    Grid_Frequency_pri->setText(tr("Grid Frequency:"));
    Sampling_Frequency_pri->setText(tr("Sampling Frequency:"));

    int fixPreWidth =160;

    Station_name_pri->setFixedWidth(fixPreWidth);
    Dev_type_pri->setFixedWidth(fixPreWidth);
    Year_pri->setFixedWidth(fixPreWidth);
    Total_count_pri->setFixedWidth(fixPreWidth);
    A_Count_pri->setFixedWidth(fixPreWidth);
    D_Count_pri->setFixedWidth(fixPreWidth);
    Primary_pri->setFixedWidth(fixPreWidth);
    Secondary_pri->setFixedWidth(fixPreWidth);
    PS_pri->setFixedWidth(fixPreWidth);
    Grid_Frequency_pri->setFixedWidth(fixPreWidth);
    Sampling_Frequency_pri->setFixedWidth(fixPreWidth);

    Station_name_pri->setPalette(paWhite);
    Dev_type_pri->setPalette(paWhite);
    Year_pri->setPalette(paWhite);
    Total_count_pri->setPalette(paWhite);
    A_Count_pri->setPalette(paWhite);
    D_Count_pri->setPalette(paWhite);
    Primary_pri->setPalette(paWhite);
    Secondary_pri->setPalette(paWhite);
    PS_pri->setPalette(paWhite);
    Grid_Frequency_pri->setPalette(paWhite);
    Sampling_Frequency_pri->setPalette(paWhite);

    Station_name =new QLabel(this);
    Dev_type =new QLabel(this);
    Year =new QLabel(this);
    Total_count =new QLabel(this);
    A_Count =new QLabel(this);
    D_Count =new QLabel(this);
    Primary =new QLabel(this);
    Secondary =new QLabel(this);
    PS =new QLabel(this);
    Grid_Frequency =new QLabel(this);
    Sampling_Frequency =new QLabel(this);

    Station_name ->setText("");
    Dev_type->setText("");
    Year->setText("");
    Total_count->setText("");
    A_Count->setText("");
    D_Count->setText("");
    Primary->setText("");
    Secondary->setText("");
    PS->setText("");
    Grid_Frequency ->setText("");
    Sampling_Frequency->setText("");

    Station_name ->setPalette(paWhite);
    Dev_type->setPalette(paWhite);
    Year->setPalette(paWhite);
    Total_count->setPalette(paWhite);
    A_Count->setPalette(paWhite);
    D_Count->setPalette(paWhite);
    Primary->setPalette(paWhite);
    Secondary->setPalette(paWhite);
    PS->setPalette(paWhite);
    Grid_Frequency ->setPalette(paWhite);
    Sampling_Frequency->setPalette(paWhite);


    QHBoxLayout *Station_nameHlayout = new QHBoxLayout();
    QHBoxLayout *Dev_typeHlayout = new QHBoxLayout();
    QHBoxLayout *YearHlayout = new QHBoxLayout();
    QHBoxLayout *Total_countHlayout = new QHBoxLayout();
    QHBoxLayout *A_CountHlayout = new QHBoxLayout();
    QHBoxLayout *D_CountHlayout = new QHBoxLayout();
    QHBoxLayout *PrimaryHlayout = new QHBoxLayout();
    QHBoxLayout *SecondaryHlayout = new QHBoxLayout();
    QHBoxLayout *PSHlayout = new QHBoxLayout();
    QHBoxLayout *Grid_FrequencyHlayout = new QHBoxLayout();
    QHBoxLayout *Sampling_FrequencyHlayout = new QHBoxLayout();

    int WIDTH_PRESPACE =40;

    Station_nameHlayout->addSpacing(WIDTH_PRESPACE);
    Station_nameHlayout->addWidget(Station_name_pri);
    Station_nameHlayout->addSpacing(WIDTH_PRESPACE);
    Station_nameHlayout->addWidget(Station_name);

    Dev_typeHlayout->addSpacing(WIDTH_PRESPACE);
    Dev_typeHlayout->addWidget(Dev_type_pri);
    Dev_typeHlayout->addSpacing(WIDTH_PRESPACE);
    Dev_typeHlayout->addWidget(Dev_type);

    YearHlayout ->addSpacing(WIDTH_PRESPACE);
    YearHlayout ->addWidget(Year_pri);
    YearHlayout ->addSpacing(WIDTH_PRESPACE);
    YearHlayout ->addWidget(Year);

    Total_countHlayout ->addSpacing(WIDTH_PRESPACE);
    Total_countHlayout ->addWidget(Total_count_pri);
    Total_countHlayout ->addSpacing(WIDTH_PRESPACE);
    Total_countHlayout ->addWidget(Total_count);


    A_CountHlayout ->addSpacing(WIDTH_PRESPACE);
    A_CountHlayout ->addWidget(A_Count_pri);
    A_CountHlayout ->addSpacing(WIDTH_PRESPACE);
    A_CountHlayout ->addWidget(A_Count);

    D_CountHlayout->addSpacing(WIDTH_PRESPACE);
    D_CountHlayout->addWidget(D_Count_pri);
    D_CountHlayout->addSpacing(WIDTH_PRESPACE);
    D_CountHlayout->addWidget(D_Count);

    PrimaryHlayout ->addSpacing(WIDTH_PRESPACE);
    PrimaryHlayout ->addWidget(Primary_pri);
    PrimaryHlayout ->addSpacing(WIDTH_PRESPACE);
    PrimaryHlayout ->addWidget(Primary);

    SecondaryHlayout ->addSpacing(WIDTH_PRESPACE);
    SecondaryHlayout ->addWidget(Secondary_pri);
    SecondaryHlayout ->addSpacing(WIDTH_PRESPACE);
    SecondaryHlayout ->addWidget(Secondary);


    PSHlayout->addSpacing(WIDTH_PRESPACE);
    PSHlayout->addWidget(PS_pri);
    PSHlayout->addSpacing(WIDTH_PRESPACE);
    PSHlayout->addWidget(PS);

    Grid_FrequencyHlayout ->addSpacing(WIDTH_PRESPACE);
    Grid_FrequencyHlayout ->addWidget(Grid_Frequency_pri);
    Grid_FrequencyHlayout ->addSpacing(WIDTH_PRESPACE);
    Grid_FrequencyHlayout ->addWidget(Grid_Frequency);

    Sampling_FrequencyHlayout ->addSpacing(WIDTH_PRESPACE);
    Sampling_FrequencyHlayout ->addWidget(Sampling_Frequency_pri);
    Sampling_FrequencyHlayout ->addSpacing(WIDTH_PRESPACE);
    Sampling_FrequencyHlayout ->addWidget(Sampling_Frequency);

    detailsVlayout->addSpacing(60);
    detailsVlayout->addLayout(Station_nameHlayout);
    detailsVlayout->addLayout(Dev_typeHlayout);
    detailsVlayout->addLayout(YearHlayout);
    detailsVlayout->addLayout(Total_countHlayout);
    detailsVlayout->addLayout(A_CountHlayout);
    detailsVlayout->addLayout(D_CountHlayout);
    detailsVlayout->addLayout(PrimaryHlayout);
    detailsVlayout->addLayout(SecondaryHlayout);
    detailsVlayout->addLayout(PSHlayout);
    detailsVlayout->addLayout(Grid_FrequencyHlayout);
    detailsVlayout->addLayout(Sampling_FrequencyHlayout);
    detailsVlayout->addSpacing(120);


    detailsGBox = new QGroupBox(this);
    detailsGBox->setLayout(detailsVlayout);
    detailsGBox->setStyleSheet("QGroupBox{border:none} border:none");
    detailsGBox->hide();
    detailsGBox->setPalette(paWhite);


    QLabel *startTimePre = new QLabel(this);
    startTimePre->setText(tr("Start Time:"));
    startTimePre->setPalette(paWhite);

    startTime = new QLabel(this);
    startTime->setText("");
    startTime->setPalette(paWhite);

    QLabel *triggerdateTimePre = new QLabel(this);
    triggerdateTimePre->setText(tr("Trigger Time:"));
    triggerdateTimePre->setPalette(paWhite);

    triggerdateTime = new QLabel(this);
    triggerdateTime->setText("");
    triggerdateTime->setPalette(paWhite);


    QHBoxLayout *returnHlayout = new QHBoxLayout();

    returnToDistrubance=new QPushButton(this);
    returnToDistrubance->setText(tr("Back to Distrubance List"));
    returnToDistrubance->setFixedWidth(220);

    connect(returnToDistrubance,SIGNAL(clicked(bool)),this,SLOT(closeThisPage()));

    returnToComparison=new QPushButton(this);
    returnToComparison->setText(tr("Back to Normal"));
    returnToComparison->setFixedWidth(180);
    returnToComparison->hide();

    details=new QPushButton(this);
    details->setText(tr("Details"));    
    details->setFixedWidth(100);
    details->hide();

#ifdef Q_OS_LINUX
    details->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    returnToComparison->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    returnToDistrubance->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    details->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    returnToComparison->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    returnToDistrubance->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    connect(details,SIGNAL(clicked(bool)),this,SLOT(showdetailsSlot()));
    connect(returnToComparison,SIGNAL(clicked(bool)),this,SLOT(backToComparisonSlot()));

    returnHlayout->addStretch();
    returnHlayout->addWidget(details);
    returnHlayout->addWidget(returnToComparison);
    returnHlayout->addWidget(returnToDistrubance);
    returnHlayout->addStretch();


    QHBoxLayout *deviceInformationCHlayout = new QHBoxLayout();
    QHBoxLayout *deviceInformationDHlayout = new QHBoxLayout();



    deviceInformationCHlayout->addWidget(startTimePre);
    deviceInformationCHlayout->addWidget(startTime);

    deviceInformationDHlayout->addWidget(triggerdateTimePre);
    deviceInformationDHlayout->addWidget(triggerdateTime);



    mainVLayout->addLayout(titleHlayout);
    mainVLayout->addWidget(pplot1GBox);
    mainVLayout->addWidget(detailsGBox);
    mainVLayout->addLayout(returnHlayout);
    mainVLayout->addLayout(deviceInformationCHlayout);
    mainVLayout->addLayout(deviceInformationDHlayout);

    connect(this,SIGNAL(hideEnlargeNarrowSignal()),this,SLOT(hideEnlargeNarrowSlot()));
    connect(this,SIGNAL(showEnlargeNarrowSignal()),this,SLOT(showEnlargeNarrowSlot()));

    connect(this,SIGNAL(replot()),this,SLOT(replotAll()));

    QTimer *refreshWaveDataTimer=new QTimer(this);
    connect(refreshWaveDataTimer,SIGNAL(timeout()),this,SLOT(replotAll()));
    refreshWaveDataTimer->start(2000);


    loadWaveDataTimeOutCount=0;
    QTimer *loadWaveDataTimeOutTimer=new QTimer(this);
    connect(loadWaveDataTimeOutTimer,SIGNAL(timeout()),this,SLOT(loadWaveDataTimeOutSlot()));
    loadWaveDataTimeOutTimer->start(1000);


    ProcessBarWhenLoadingWavefile = new KeyviaNoteBox3(this);
    ProcessBarWhenLoadingWavefile->setGeometry(50,200,360,150);
    ProcessBarWhenLoadingWavefile->hide();
    ProcessBarWhenLoadingWavefile->setText(tr("Getting Wavelog"));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaNoteBoxSetRange(int)),ProcessBarWhenLoadingWavefile,SLOT(setProcessBarRange(int)));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaNoteBoxSetValue(int)),ProcessBarWhenLoadingWavefile,SLOT(setProcessBarValue(int)));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaNoteBoxSetValue(int)),this,SLOT(refreshProcessBarTimeOut()));
    ProcessBarWhenLoadingWavefile->hide();
    dataFile = new wavelogDatFileAInformation;
    memset(dataFile,0,sizeof(wavelogDatFileAInformation));

}
/*********************************************************************************************
*函数名 : showProcessBar
*函数功能描述 : 召录波文件的时候出现进度条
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
void  KeyviaDisturbanceAnalysis::showProcessBar()
{
    bDownloadDisturbance=true;
    ProcessBarWhenLoadingWavefile->show();

    loadWaveDataTimeOutCount=TIMEOUT;
}

void  KeyviaDisturbanceAnalysis::loadWaveDataTimeOutSlot()
{

    if(ProcessBarWhenLoadingWavefile->isHidden())
    {
        loadWaveDataTimeOutCount=0;
        return;
    }

    if(loadWaveDataTimeOutCount==1)
        loadWaveDataTimeOutCount=0;
    else
    {
        loadWaveDataTimeOutCount--;
        return;
    }



    stopTransimitFileSignal();

    if(bloadCFG)
         loadDatFromMpuSlot();
    else
    emit getWaveCfgFileFromMpuSignal();

}

void  KeyviaDisturbanceAnalysis::refreshProcessBarTimeOut()
{
    loadWaveDataTimeOutCount=TIMEOUT;
}
/*********************************************************************************************
*函数名 : showProcessBar
*函数功能描述 : 召录波文件完毕后隐藏进度条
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
void  KeyviaDisturbanceAnalysis::hideProcessBar()
{
    bDownloadDisturbance=false;
    ProcessBarWhenLoadingWavefile->hide();

    loadWaveDataTimeOutCount=0;
}
/*********************************************************************************************
*函数名 : initDisturbanceAnalysisPage
*函数功能描述 : 初始化录波显示页面（录波列表点击后进入的页面）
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
void  KeyviaDisturbanceAnalysis::initDisturbanceAnalysisPage(QString WavedatafileName)
{


    fileName = WavedatafileName;

/*可以强制自定义文件名，需要注释掉上级页面loadWaveList（）函数里面的删除非表内文件的功能            if(!isInList)
                                                                                           {
                                                                                               QFile removedatFile(QDir::currentPath()+"/config/Wavelog/"+l.at(i));
                                                                                               removedatFile.remove(QDir::currentPath()+"/config/Wavelog/"+l.at(i));
                                                                                            }*/


//    fileName="191008142326874";



    startTime->setText("");
    triggerdateTime->setText("");
    plot1Combox->clear();
    plot1ComboxA->clear();
    plot1ComboxB->clear();
    if (plot1->plottableCount() != 0)
    {
        plot1->clearPlottables();
        plot1->replot();
    }
    ProcessBarWhenLoadingWavefile->setProcessBarName(fileName+".cfg");
    ProcessBarWhenLoadingWavefile->setProcessBarShow(true);
    showProcessBar();

    backToComparisonSlot();


}
/*********************************************************************************************
*函数名 : loadCfg
*函数功能描述 : 录波文件*.cfg传上来以后判断本地是否有相应的*.dat文件，如果有提示是否从本地加载，如果没有开始召*.dat文件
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
void  KeyviaDisturbanceAnalysis::loadCfg()
{
    hideProcessBar();

    if(!loadCfgFile(fileName))
    {
//        NoteBox("",tr("Open ")+fileName+ ".cfg "+tr("failed."),this,QMessageBox::Information);
        bloadCFG=false;
        emit getWaveCfgFileFromMpuSignal();
        return;
    }
    else
    {
        bloadCFG=true;
    }

    iniDatFile();
    loadDetails();
    QFile file2(QDir::currentPath()+"/config/Wavelog/" +fileName+".dat");
    if(file2.exists())
    {
        QString messagestr=fileName+".dat"+tr("\nis found in cache,Loading from cache or reloading from MPU?");

        message->setText(messagestr);
        message->setButtonText(QMessageBox::Close,tr("Cache file"));
        message->setButtonText(QMessageBox::Ok,tr("Reload file"));


        message->show();
        connect(message->button(QMessageBox::Close),SIGNAL(clicked(bool)),this,SLOT(loadDat()));
        connect(message->button(QMessageBox::Ok),SIGNAL(clicked(bool)),this,SLOT(loadDatFromMpuSlot()));

    }
    else
    {
        loadDatFromMpuSlot();
    }


}

void  KeyviaDisturbanceAnalysis::loadDatFromMpuSlot()
{
    message->hide();
    emit loadDatFromMpu();
    ProcessBarWhenLoadingWavefile->setProcessBarName(fileName+".dat");
    showProcessBar();
}




/*********************************************************************************************
*函数名 : loadCfg
*函数功能描述 : 加载*.dat文件，并且添加下拉框内容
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
void  KeyviaDisturbanceAnalysis::loadDat()
{



    emit hideProcessBar();
    message->hide();

        if(!loadDatFile(fileName))
        {
            qDebug()<<"load Dat File faile";

            bloadDAT=false;
        }
        else
        {

            plot1Combox->setCurrentText("NULL");
            plot1ComboxA->setCurrentText("NULL");
            plot1ComboxB->setCurrentText("NULL");


            plot1->xAxis->setRange(0,5);
            plot1->yAxis->setRange(0,5);


            plot1Combox->setFocus();

            bloadDAT=true;

            setCommbox();
        }



}
/*********************************************************************************************
*函数名 : setCommbox
*函数功能描述 : 初始化下拉框内容，2021.08.12修改了下拉框排序功能：让有数据的数字量排在最前面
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
void  KeyviaDisturbanceAnalysis::setCommbox()
{

    plot1Combox->clear();
    plot1ComboxA->clear();
    plot1ComboxB->clear();

    startTime->setText(QString::fromLatin1(cfgfile.startdate,10)+" "+QString::fromLatin1(cfgfile.starttime,16));
    triggerdateTime->setText(QString::fromLatin1(cfgfile.triggerdate,10)+" "+QString::fromLatin1(cfgfile.triggertime,16));

    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    plot1Combox->addItem(icon,"NULL");
    plot1ComboxA->addItem(icon,"NULL");
    plot1ComboxB->addItem(icon,"NULL");

    sortComboBoxShows();

    for(int i=0;i<cfgfile.a_number;i++)
    {
        plot1Combox->addItem(icon,tr("A")+QString::fromLatin1(cfgfile.Ainformation[i].An)+"    "+QString::fromUtf8(cfgfile.Ainformation[i].ch_id));
        plot1ComboxA->addItem(icon,tr("A")+QString::fromLatin1(cfgfile.Ainformation[i].An)+"    "+QString::fromUtf8(cfgfile.Ainformation[i].ch_id));
        plot1ComboxB->addItem(icon,tr("A")+QString::fromLatin1(cfgfile.Ainformation[i].An)+"    "+QString::fromUtf8(cfgfile.Ainformation[i].ch_id));
    }
    for(int i=0;i<cfgfile.d_number;i++)
    {
        plot1Combox->addItem(icon,tr("D")+QString::fromLatin1(cfgfile.Dinformation[sortComboBoxList[i]].Dn)+"    "+QString::fromUtf8(cfgfile.Dinformation[sortComboBoxList[i]].ch_id));
        plot1ComboxA->addItem(icon,tr("D")+QString::fromLatin1(cfgfile.Dinformation[sortComboBoxList[i]].Dn)+"    "+QString::fromUtf8(cfgfile.Dinformation[sortComboBoxList[i]].ch_id));
        plot1ComboxB->addItem(icon,tr("D")+QString::fromLatin1(cfgfile.Dinformation[sortComboBoxList[i]].Dn)+"    "+QString::fromUtf8(cfgfile.Dinformation[sortComboBoxList[i]].ch_id));
   }

}
/*********************************************************************************************
*函数名 : sortComboBoxShows
*函数功能描述 : 下拉框排序功能：让有数据的数字量排在最前面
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
void  KeyviaDisturbanceAnalysis::sortComboBoxShows()
{
    sortComboBoxList.clear();

    int dataFromDatafile;

    for(int i=0;i<cfgfile.d_number;i++)
    {
        dataFromDatafile=dataFile->D[i][0];
        int endsamp=QString(cfgfile.endsamp).toInt();
        for(int j=0;j<endsamp;j++)
        {
            if(dataFromDatafile!=dataFile->D[i][j])
            {
                sortComboBoxList.append(i);
                break;
            }
        }
    }

    for(int i=0;i<cfgfile.d_number;i++)
    {
        bool ok=false;
        for(int j=0;j<sortComboBoxList.length();j++)
        {
            if(i==sortComboBoxList[j])
            {
                ok=true;
                break;
            }
        }

        if(ok)
            continue;
        else
            sortComboBoxList.append(i);
    }
}
/*********************************************************************************************
*函数名 : loadDatFile
*函数功能描述 : 加载*.dat文件
*函数参数 :
*函数返回值 : bool
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool  KeyviaDisturbanceAnalysis::loadDatFile(QString fileName)
{
    if(!bloadCFG) return false;
    (void)fileName;
    analysisDatFile();
    return true;

}
/*********************************************************************************************
*函数名 : analysisDatFile
*函数功能描述 : 解析*.dat文件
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
void  KeyviaDisturbanceAnalysis::analysisDatFile()
{
    QFile file(QDir::currentPath()+"/config/Wavelog/" +fileName+".dat");
    char  datFileTempAllData[file.size()];
    if(true == file.open(QIODevice::ReadOnly))
    {
        //qDebug()<<"opened";
        file.read(datFileTempAllData,file.size());
        file.close();
    }
    else
    {
        NoteBox("",tr("Open ")+fileName+ ".dat "+tr("Failed.Reload from MPU and Try It Again"),this,QMessageBox::Information);
        return;
    }

    QString endsampstr(cfgfile.endsamp);



    if(endsampstr.toInt()!=file.size()/groupLength)
    {
        QString messagestr=tr("Wrong File length\nDo you want to load it forcedly or try to Fix it?");
        message->setText(messagestr);
        message->setButtonText(QMessageBox::Close,tr("Force"));
        message->setButtonText(QMessageBox::Ok,tr("Fix"));
        if(message->exec() == QMessageBox::Ok)
        {
            fixFiles(fileName);
        }
    }
    int length=file.size();
    char datFileTemp[groupLength];

    for(int i=0;i<length;i+=groupLength)
    {

        memcpy(datFileTemp,datFileTempAllData+i,groupLength);
        double A;
        DWORD D;

        for(int j=0;j<cfgfile.a_number;j++)
        {
            A=((double)((short)(MAKEWORD(datFileTemp[8+2*j],datFileTemp[9+2*j]))))*cfgfile.Ainformation[j].a;
            dataFile->A[j][i/groupLength]=A;
        }

        for(int jj=0;jj<(cfgfile.d_number)/16;jj++)
        {

            D=MAKEWORD(datFileTemp[8+2*cfgfile.a_number+2*jj],datFileTemp[8+2*cfgfile.a_number+2*jj+1]);

            for(int k=0;k<16;k++)
            {
                dataFile->D[jj*16+k][i/groupLength]=(D>>k)&0x01;
            }
        }

        D=MAKEWORD(datFileTemp[8+2*cfgfile.a_number+(cfgfile.d_number-(cfgfile.d_number)%16)/8],datFileTemp[8+2*cfgfile.a_number+(cfgfile.d_number-(cfgfile.d_number)%16)/8+1]);
        for(int k=0;k<cfgfile.d_number%16;k++)
        {
            dataFile->D[cfgfile.d_number-(cfgfile.d_number)%16+k][i/groupLength]=(D>>k)&0x01;
        }
    }

}
/*********************************************************************************************
*函数名 : plotWaveSlot
*函数功能描述 : 绘制下拉框选中的数据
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
void  KeyviaDisturbanceAnalysis::plotWaveSlot()
{

    QString sampstr(cfgfile.samp);
    QString endsampstr(cfgfile.endsamp);
    double startSampleTime=0-((endsampstr.toDouble())/2)/sampstr.toDouble();
    double endSampleTime=((endsampstr.toDouble())/2)/sampstr.toDouble();
    plot1->xAxis->setRange(startSampleTime,endSampleTime);
    plot1->xAxis->setLabel(tr("Unit/s"));
    plot1->yAxis->setRange(-100,100);

    QFont ft;
    ft.setPointSize(12);
    plot1->xAxis->setLabelFont(ft);
    plot1->yAxis->setLabelFont(ft);
    plot1->yAxis->setTickLabelRotation(90);
    plot1->yAxis->setTickLabelFont(ft);


    int num=plot1->graphCount();
    for(int i=0;i<num;i++)
    {
       plot1->removeGraph(i);
    }

    if (plot1->plottableCount()!= 0)
        plot1->clearPlottables();

    plot1->addGraph();
    plot1->addGraph();
    plot1->addGraph();

    int row=-1;
    int row2=-1;
    int row3=-1;

    double max=0;
    double min=0;


    int temp=plot1Combox->currentIndex()-1;

    if(temp<cfgfile.a_number)
        row=plot1Combox->currentIndex()-1;
    else
        row=sortComboBoxList[temp-cfgfile.a_number]+cfgfile.a_number;


    temp=plot1ComboxA->currentIndex()-1;

    if(temp<cfgfile.a_number)
        row2=plot1ComboxA->currentIndex()-1;
    else
        row2=sortComboBoxList[temp-cfgfile.a_number]+cfgfile.a_number;


    temp=plot1ComboxB->currentIndex()-1;

    if(temp<cfgfile.a_number)
        row3=plot1ComboxB->currentIndex()-1;
    else
        row3=sortComboBoxList[temp-cfgfile.a_number]+cfgfile.a_number;



    if(row>=0)
    {
        if(row<cfgfile.a_number)
        {
            max=cfgfile.Ainformation[row].max*cfgfile.Ainformation[row].a+cfgfile.Ainformation[row].b;
            min=cfgfile.Ainformation[row].min*cfgfile.Ainformation[row].a+cfgfile.Ainformation[row].b;
        }
    }

    if(row2>=0)
    {
        if(row2<cfgfile.a_number)
        {
            if(cfgfile.Ainformation[row2].max*cfgfile.Ainformation[row2].a+cfgfile.Ainformation[row2].b>max)
               max=cfgfile.Ainformation[row2].max*cfgfile.Ainformation[row2].a+cfgfile.Ainformation[row2].b;
            if(cfgfile.Ainformation[row2].min*cfgfile.Ainformation[row2].a+cfgfile.Ainformation[row2].b<min)
               min=cfgfile.Ainformation[row2].min*cfgfile.Ainformation[row2].a+cfgfile.Ainformation[row2].b;
        }
    }

    if(row3>=0)
    {
        if(row3<cfgfile.a_number)
        {
            if(cfgfile.Ainformation[row3].max*cfgfile.Ainformation[row3].a+cfgfile.Ainformation[row3].b>max)
               max=cfgfile.Ainformation[row3].max*cfgfile.Ainformation[row3].a+cfgfile.Ainformation[row3].b;
            if(cfgfile.Ainformation[row3].min*cfgfile.Ainformation[row3].a+cfgfile.Ainformation[row3].b<min)
               min=cfgfile.Ainformation[row3].min*cfgfile.Ainformation[row3].a+cfgfile.Ainformation[row3].b;
        }
    }


    int fixrange=0;
    if(max!=0)
       fixrange=abs(max)/3;
    else
       fixrange=1;



    if((max==0)&&(min==0))
    {
        rangemax=5;
        rangemin=0;
    }
    else
    {
        rangemax=max;
        rangemin=min;
    }

    plot1->yAxis->setRangeLower(rangemin);
    plot1->yAxis->setRangeUpper(rangemax);

    if(row>=0)
    {
        if(row<cfgfile.a_number)
        {
            for(int i=0;i<endsampstr.toInt();i++)
            {
                double currentTime=startSampleTime+(i/sampstr.toDouble());
                plot1->graph(0)->addData(currentTime,dataFile->A[row][i]);
                plot1->graph(0)->setPen(QColor(160,0,0));
            }
        }
        else
        {
            for(int i=0;i<endsampstr.toInt();i++)
            {
                double currentTime=startSampleTime+(i/sampstr.toDouble());
                if(i>0)
                {
                    if(dataFile->D[row-cfgfile.a_number][i]-dataFile->D[row-cfgfile.a_number][i-1]>0)
                    {
                        plot1->graph(0)->addData(currentTime,0);
                    }

                    if(dataFile->D[row-cfgfile.a_number][i]-dataFile->D[row-cfgfile.a_number][i-1]<0)
                    {
                        plot1->graph(0)->addData(currentTime,fixrange);
                    }
                }
                plot1->graph(0)->addData(currentTime,dataFile->D[row-cfgfile.a_number][i]*fixrange);
                plot1->graph(0)->setPen(QColor(160,0,0));
            }

        }
    }
    if(row2>=0)
    {
        if(row2<cfgfile.a_number)
        {
            for(int i=0;i<endsampstr.toInt();i++)
            {
                double currentTime=startSampleTime+(i/sampstr.toDouble());
                plot1->graph(1)->addData(currentTime,dataFile->A[row2][i]);
                plot1->graph(1)->setPen(QColor(0,160,0));
            }
        }
        else
        {
            for(int i=0;i<endsampstr.toInt();i++)
            {
                double currentTime=startSampleTime+(i/sampstr.toDouble());
                if(i>0)
                {
                    if(dataFile->D[row2-cfgfile.a_number][i]-dataFile->D[row2-cfgfile.a_number][i-1]>0)
                    {
                        plot1->graph(1)->addData(currentTime,0);
                    }

                    if(dataFile->D[row2-cfgfile.a_number][i]-dataFile->D[row2-cfgfile.a_number][i-1]<0)
                    {
                        plot1->graph(1)->addData(currentTime,fixrange);
                    }
                }
                plot1->graph(1)->addData(currentTime,dataFile->D[row2-cfgfile.a_number][i]*fixrange);
                plot1->graph(1)->setPen(QColor(0,160,0));
            }
        }
    }

    if(row3>=0)
    {
        if(row3<cfgfile.a_number)
        {
            for(int i=0;i<endsampstr.toInt();i++)
            {
                double currentTime=startSampleTime+(i/sampstr.toDouble());
                plot1->graph(2)->addData(currentTime,dataFile->A[row3][i]);
                plot1->graph(2)->setPen(QColor(0,0,160));
            }
        }
        else
        {
            for(int i=0;i<endsampstr.toInt();i++)
            {
                double currentTime=startSampleTime+(i/sampstr.toDouble());
                if(i>0)
                {
                    if(dataFile->D[row3-cfgfile.a_number][i]-dataFile->D[row3-cfgfile.a_number][i-1]>0)
                    {
                        plot1->graph(2)->addData(currentTime,0);
                    }
                    if(dataFile->D[row3-cfgfile.a_number][i]-dataFile->D[row3-cfgfile.a_number][i-1]<0)
                    {
                        plot1->graph(2)->addData(currentTime,fixrange);
                    }
                }
                plot1->graph(2)->addData(currentTime,dataFile->D[row3-cfgfile.a_number][i]*fixrange);
                plot1->graph(2)->setPen(QColor(0,0,160));
            }
        }
    }

    plot1->replot();
}

/*********************************************************************************************
*函数名 : iniDatFile
*函数功能描述 : 根据cfg记录的数据初始化*.dat内存数据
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
void  KeyviaDisturbanceAnalysis::iniDatFile()
{

    QString endsampstr(cfgfile.endsamp);
    int     endSample=endsampstr.toInt();

    dataFile->n=new int[endSample];
    dataFile->timestamp=new int[endSample];
    memset(dataFile->n,0,sizeof(int)*endSample);
    memset(dataFile->timestamp,0,sizeof(int)*endSample);


    if(cfgfile.a_number>0)
        dataFile->bHasAData=true;

    if(dataFile->bHasAData)
        dataFile->A=new double *[cfgfile.a_number];


    dataFile->D=new char   *[cfgfile.d_number];

    for(int i=0;i<cfgfile.a_number;i++)
    {
        dataFile->A[i]=new double[endSample];
        memset(dataFile->A[i],0,sizeof(double)*endSample);
    }
    for(int i=0;i<cfgfile.d_number;i++)
    {
        dataFile->D[i]=new char[endSample];
        memset(dataFile->D[i],0,sizeof(char)*endSample);
    }

    binitDat=true;



}
/*********************************************************************************************
*函数名 : fixFiles
*函数功能描述 : 修复文件（已经弃用）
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
bool  KeyviaDisturbanceAnalysis::fixFiles(QString fileName)
{
    (void)fileName;
    int a_number_temp=cfgfile.a_number;
    for(int i=0;i<cfgfile.a_number;i++)
    {
        if(QString::fromLatin1(cfgfile.Ainformation[i].ch_id)=="")
        {
            a_number_temp--;
        }
    }
    int d_number_temp=cfgfile.d_number;

    for(int i=0;i<cfgfile.d_number;i++)
    {
        if(QString::fromLatin1(cfgfile.Dinformation[i].ch_id)=="")
        {
            d_number_temp--;
        }
    }



    groupLength=2*a_number_temp+2*((d_number_temp+15)/16) + 4 + 4;
    loadDetails();
    return true;
}

/*********************************************************************************************
*函数名 : loadCfgFile
*函数功能描述 : 初始化内存，加载*.cfg文件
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
bool  KeyviaDisturbanceAnalysis::loadCfgFile(QString fileName)
{



    memset(cfgfile.station_name,0,64);
    memset(cfgfile.dev_id,0,64);
    memset(cfgfile.year,0,4);
    memset(cfgfile.If,0,32);
    memset(cfgfile.nrates,0,32);
    memset(cfgfile.samp,0,32);
    memset(cfgfile.endsamp,0,32);
    memset(cfgfile.startdate,0,10);
    memset(cfgfile.starttime,0,16);
    memset(cfgfile.triggerdate,0,10);
    memset(cfgfile.triggertime,0,16);
    memset(cfgfile.ft,0,6);
    memset(cfgfile.endsamp,0,32);
    memset(cfgfile.timemult,0,32);
    cfgfile.total_number=0;
    cfgfile.a_number=0;
    cfgfile.d_number=0;

    QFile file(QDir::currentPath()+"/config/Wavelog/" +fileName+".cfg");
    if(true == file.open(QIODevice::ReadOnly))
    {
        int location=0;
        char temp;

        for(int i=0;i<file.size();i++)
        {
            file.read(&temp,1);
            if((int)temp==44)
            {
                if(i>64)
                   return false;

                if(i==0)
                {
                    location=location+i+1;
                    break;
                }

                file.seek(0);
                location=location+i+1;
                memcpy(cfgfile.station_name,file.read(i),i);
                break;
            }
        }
        file.seek(location);

        for(int i=0;i<file.size();i++)
        {
            file.read(&temp,1);
            if((int)temp==44)
            {
                if(i>64)
                   return false;
                if(i==0)
                {
                    location=location+i+1;
                    break;
                }

                file.seek(location);
                location=location+i+1;
                memcpy(cfgfile.dev_id,file.read(i),i);
                break;
            }
        }

        file.seek(location);
        for(int i=0;i<file.size();i++)
        {
            file.read(&temp,1);
            if((int)temp==13)
            {
                if(i>4)
                   return false;
                if(i==0)
                {
                    location=location+i+1;
                    break;
                }
                file.seek(location);
                location=location+i+1;
                memcpy(cfgfile.year,file.read(i),i);
                break;
            }
        }
  file.seek(location);
  for(int i=0;i<file.size();i++)
  {
      file.read(&temp,1);
      if((int)temp==44)
      {
          if(i>7)
             return false;
          if(i==0)
          {
              location=location+i+1;
              break;
          }
          file.seek(location);
          location=location+i+1;
          char tempA[7]="";
          memcpy(tempA,file.read(i),i);
          QString tempAstr(tempA);
          cfgfile.total_number=tempAstr.toInt();
          break;
      }
  }

file.seek(location);
for(int i=0;i<file.size();i++)
{
    file.read(&temp,1);
    if((int)temp==65)
    {
        if(i>7)
           return false;
        if(i==0)
        {
            location=location+i+1;
            break;
        }
        file.seek(location);
        location=location+i+2;
        char tempA[7]="";
        memcpy(tempA,file.read(i),i);
        QString tempAstr(tempA);
        cfgfile.a_number=tempAstr.toInt();
        break;
    }
}

file.seek(location);
for(int i=0;i<file.size();i++)
{
    file.read(&temp,1);
    if((int)temp==68)
    {
        if(i>7)
           return false;
        if(i==0)
        {
            location=location+i+1;
            break;
        }

        file.seek(location);
        location=location+i+2;
        char tempA[7]="";
        memcpy(tempA,file.read(i),i);
        QString tempAstr(tempA);
        cfgfile.d_number=tempAstr.toInt();
        break;
    }
}

groupLength=2*cfgfile.a_number+2*((cfgfile.d_number+15)/16) + 4 + 4;

   cfgfile.Ainformation=new wavelogCfgFileAInformation[cfgfile.a_number];
   for(int i=0;i<cfgfile.a_number;i++)
   {
       memset(cfgfile.Ainformation[i].An,0,sizeof(cfgfile.Ainformation[i].An));
       memset(cfgfile.Ainformation[i].ph,0,sizeof(cfgfile.Ainformation[i].ph));
       memset(cfgfile.Ainformation[i].ccbm,0,sizeof(cfgfile.Ainformation[i].ccbm));
       memset(cfgfile.Ainformation[i].ch_id,0,sizeof(cfgfile.Ainformation[i].ch_id));
       memset(cfgfile.Ainformation[i].primary,0,sizeof(cfgfile.Ainformation[i].primary));
       memset(cfgfile.Ainformation[i].PS,0,sizeof(cfgfile.Ainformation[i].PS));
       memset(cfgfile.Ainformation[i].secondary,0,sizeof(cfgfile.Ainformation[i].secondary));
       memset(cfgfile.Ainformation[i].skew,0,sizeof(cfgfile.Ainformation[i].skew));
       memset(cfgfile.Ainformation[i].uu,0,sizeof(cfgfile.Ainformation[i].uu));
       cfgfile.Ainformation[i].min=0;
       cfgfile.Ainformation[i].max=0;
       cfgfile.Ainformation[i].a=0;
       cfgfile.Ainformation[i].b=0;

       file.seek(location);
       for(int j=0;j<file.size();j++)
       {
           file.read(&temp,1);
           if((int)temp==13)
           {
               file.seek(location+1);
               location=location+j+1;

               char tempchar[j];
               memcpy(tempchar,file.read(j-1),j-1);
               if(!loadCfgAFile(tempchar,cfgfile.Ainformation,j-1,i))
                   return false;
               break;
           }
       }
   }



   cfgfile.Dinformation=new wavelogCfgFileDInformation[cfgfile.d_number];
   for(int i=0;i<cfgfile.d_number;i++)
   {
       memset(cfgfile.Dinformation[i].Dn,0,sizeof(cfgfile.Dinformation[i].Dn));
       memset(cfgfile.Dinformation[i].ch_id,0,sizeof(cfgfile.Dinformation[i].ch_id));
       memset(cfgfile.Dinformation[i].ph,0,sizeof(cfgfile.Dinformation[i].ph));
       memset(cfgfile.Dinformation[i].ccbm,0,sizeof(cfgfile.Dinformation[i].ccbm));
       cfgfile.Dinformation[i].y=false;


       file.seek(location);
       for(int j=0;j<file.size();j++)
       {
           file.read(&temp,1);
           if((int)temp==13)
           {
               file.seek(location+1);
               location=location+j+1;
               char tempchar[j];
               memcpy(tempchar,file.read(j-1),j-1);
               if(!loadCfgDFile(tempchar,cfgfile.Dinformation,j-1,i))
                   return false;
               break;
           }
       }
   }

   location+=1;
   file.seek(location);
   for(int i=0;i<file.size();i++)
   {
       file.read(&temp,1);
       if((int)temp==13)
       {
           if(i>32)
              return false;
           if(i==0)
           {
               location=location+i+1;
               break;
           }

           file.seek(location);
           location=location+i+2;

           memcpy(cfgfile.If,file.read(i),i);
           break;
       }
   }
   file.seek(location);
   for(int i=0;i<file.size();i++)
   {
       file.read(&temp,1);
       if((int)temp==13)
       {
           if(i>3)
              return false;
           file.seek(location);
           location=location+i+2;

           memcpy(cfgfile.nrates,file.read(i),i);
           break;
       }
   }
   file.seek(location);
   for(int i=0;i<file.size();i++)
   {
       file.read(&temp,1);
       if((int)temp==44)
       {
           if(i>32)
              return false;
           file.seek(location);
           location=location+i+1;

           memcpy(cfgfile.samp,file.read(i),i);
           break;
       }
   }
   file.seek(location);
   for(int i=0;i<file.size();i++)
   {
       file.read(&temp,1);
       if((int)temp==13)
       {
           if(i>32)
              return false;
           file.seek(location);
           location=location+i+2;

           memcpy(cfgfile.endsamp,file.read(i),i);
           break;
       }
   }
   file.seek(location);
   for(int i=0;i<file.size();i++)
   {
       file.read(&temp,1);
       if((int)temp==44)
       {
           if(i>10)
              return false;
           file.seek(location);
           location=location+i+1;

           memcpy(cfgfile.startdate,file.read(i),i);
           break;
       }
   }
   file.seek(location);
   for(int i=0;i<file.size();i++)
   {
       file.read(&temp,1);
       if((int)temp==13)
       {
           if(i>16)
              return false;
           file.seek(location);
           location=location+i+2;

           memcpy(cfgfile.starttime,file.read(i),i);
           break;
       }
   }

   file.seek(location);
   for(int i=0;i<file.size();i++)
   {
       file.read(&temp,1);
       if((int)temp==44)
       {
           if(i>10)
              return false;
           file.seek(location);
           location=location+i+1;

           memcpy(cfgfile.triggerdate,file.read(i),i);
           break;
       }
   }

   file.seek(location);
   for(int i=0;i<file.size();i++)
   {
       file.read(&temp,1);
       if((int)temp==13)
       {
           if(i>16)
              return false;
           file.seek(location);
           location=location+i+2;

           memcpy(cfgfile.triggertime,file.read(i),i);
           break;
       }
   }
   file.seek(location);
   for(int i=0;i<file.size();i++)
   {
       file.read(&temp,1);
       if((int)temp==13)
       {
           if(i>6)
              return false;
           if(i<5)
              return false;
           file.seek(location);
           location=location+i+2;

           memcpy(cfgfile.ft,file.read(i),i);
           break;
       }
   }
   file.seek(location);
   memcpy(cfgfile.timemult,file.read(file.size()-location-2),file.size()-location-2);

   if(file.size()-location-2<1)
       return false;

        file.close();

    }



    return true;
}
/*********************************************************************************************
*函数名 : loadDetails
*函数功能描述 : 显示详细信息（已经被隐藏）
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
void KeyviaDisturbanceAnalysis::loadDetails()
{
    Station_name ->setText(QString::fromLatin1(cfgfile.station_name));
    Dev_type->setText(QString::fromLatin1(cfgfile.dev_id));
    Year->setText(QString::fromLatin1(cfgfile.year,4));
    Total_count->setText(QString::number(cfgfile.total_number));
    A_Count->setText(QString::number(cfgfile.a_number));
    D_Count->setText(QString::number(cfgfile.d_number));
    Primary->setText(QString::fromLatin1(cfgfile.Ainformation->primary));
    Secondary->setText(QString::fromLatin1(cfgfile.Ainformation->secondary));
    PS->setText(QString::fromLatin1(cfgfile.Ainformation->PS,1));
    Grid_Frequency ->setText(QString::fromLatin1(cfgfile.If));
    Sampling_Frequency->setText(QString::fromLatin1(cfgfile.samp));
}
/*********************************************************************************************
*函数名 : loadCfgDFile
*函数功能描述 : 加载数字量数据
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
bool  KeyviaDisturbanceAnalysis::loadCfgDFile(char *Dchar,wavelogCfgFileDInformation *Dinformation,int sizeDchar,int row)
{
     int location=0;
     for(int i=1;i<sizeDchar;i++)
     {
         if((int)Dchar[i]==44)
         {
             if(i>6)
                return false;
             if(i-location==0)
             {
                 location=i+1;
                 break;
             }
             memcpy(Dinformation[row].Dn,&(Dchar[location]),i);
             location=location+i+1;
             break;
         }
     }

     for(int i=location;i<sizeDchar;i++)
     {
         if((int)Dchar[i]==44)
         {
             if(i-location>64)
                return false;
             if(i-location==0)
             {
                 location=i+1;
                 break;
             }
             memcpy(Dinformation[row].ch_id,&(Dchar[location]),i-location);
             location=i+1;
             break;
         }
     }

     for(int i=location;i<sizeDchar;i++)
     {
         if((int)Dchar[i]==44)
         {
             if(i-location>64)
                return false;
             if(i-location==0)
             {
                 location=i+1;
                 break;
             }
             memcpy(Dinformation[row].ph,&(Dchar[location]),i-location);
             location=i+1;
             break;
         }
     }
     for(int i=location;i<sizeDchar;i++)
     {
         if((int)Dchar[i]==44)
         {
             if(i-location>64)
                return false;
             if(i-location==0)
             {
                 location=i+1;
                 break;
             }
             memcpy(Dinformation[row].ccbm,&(Dchar[location]),i-location);
             location=i+1;
             break;
         }
     }
     if((int)Dchar[location]==48)
         Dinformation[row].y=false;
     else if((int)Dchar[location]==49)
         Dinformation[row].y=true;

     return true;
}
/*********************************************************************************************
*函数名 : loadCfgAFile
*函数功能描述 : 加载模拟量数据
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
bool  KeyviaDisturbanceAnalysis::loadCfgAFile(char *Achar,wavelogCfgFileAInformation *Ainformation,int sizeAchar,int row)
{

      int location=0;
      for(int i=1;i<sizeAchar;i++)
      {
          if((int)Achar[i]==44)
          {
              if(i>6)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }
              memcpy(Ainformation[row].An,&(Achar[location]),i);
              location=location+i+1;
              break;
          }
      }

      for(int i=location;i<sizeAchar;i++)
      {
          if((int)Achar[i]==44)
          {
              if(i-location>64)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }
              memcpy(Ainformation[row].ch_id,&(Achar[location]),i-location);
              location=i+1;
              break;
          }
      }

      for(int i=location;i<sizeAchar;i++)
      {
         if((int)Achar[i]==44)
          {
              if(i-location>2)
                 return false;

              if(i-location==0)
              {
                  location=i+1;
                  break;
              }


              memcpy(Ainformation[row].ph,&(Achar[location]),i-location);
              location=i+1;
              break;
          }
      }

      for(int i=location;i<sizeAchar;i++)
      {
        if((int)Achar[i]==44)
          {
              if(i-location>64)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }
              memcpy(Ainformation[row].ccbm,&(Achar[location]),i-location);
              location=i+1;
             break;
          }
      }

      for(int i=location;i<sizeAchar;i++)
      {
         if((int)Achar[i]==44)
          {
              if(i-location>32)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }
              memcpy(Ainformation[row].uu,&(Achar[location]),i-location);
              location=i+1;
             break;
          }
      }

      for(int i=location;i<sizeAchar;i++)
      {
        if((int)Achar[i]==44)
          {
              if(i-location>32)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }

              char tempA[32]="";
              memcpy(tempA,&(Achar[location]),i-location);
              QString tempAstr(tempA);
              Ainformation[row].a=tempAstr.toDouble();
              location=i+1;
             break;
          }
      }


      for(int i=location;i<sizeAchar;i++)
      {
         if((int)Achar[i]==44)
          {
              if(i-location>32)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }
              char tempA[32]="";
              memcpy(tempA,&(Achar[location]),i-location);
              QString tempAstr(tempA);
              Ainformation[row].b=tempAstr.toDouble();
              location=i+1;
            break;
          }
      }


      for(int i=location;i<sizeAchar;i++)
      {
          if((int)Achar[i]==44)
          {
              if(i-location>32)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }
              memcpy(Ainformation[row].skew,&(Achar[location]),i-location);
              location=i+1;
              break;
          }
      }

      for(int i=location;i<sizeAchar;i++)
      {
          if((int)Achar[i]==44)
          {
              if(i-location>6)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }

              char tempA[6]="";
              memcpy(tempA,&(Achar[location]),i-location);

              if((int)tempA[0]==45)
              {
                  for(int ii=1;ii<6;ii++)
                  {
                      Ainformation[row].min=Ainformation[row].min+(int)(tempA[ii]-48)*pow(10,6-ii-1);
                  }

                  Ainformation[row].min=Ainformation[row].min*-1;
              }
              else
              {
                  for(int ii=0;ii<5;ii++)
                  {
                      Ainformation[row].min=Ainformation[row].min+(int)(tempA[ii]-48)*pow(10,6-ii-1);
                  }
                  for(int ii=1;ii<6;ii++)
                  {
                      if((int)(tempA[5])==0)
                          Ainformation[row].min=Ainformation[row].min/10;
                      else
                          Ainformation[row].min=Ainformation[row].min+(int)(tempA[5]-48);
                  }
              }
              location=i+1;
             break;
          }
      }

      for(int i=location;i<sizeAchar;i++)
      {
         if((int)Achar[i]==44)
          {
              if(i-location>6)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }


              char tempA[6]="";
              memcpy(tempA,&(Achar[location]),i-location);

              Ainformation[row].max=0;

              if((int)tempA[0]==45)
              {
                  for(int ii=0;ii<6;ii++)
                  {
                      Ainformation[row].max=Ainformation[row].max+(int)(tempA[ii]-48)*pow(10,6-ii-1);
                  }

                  Ainformation[row].max=Ainformation[row].max*-1;
              }
              else
              {
                  for(int ii=0;ii<5;ii++)
                  {
                      Ainformation[row].max=Ainformation[row].max+(int)(tempA[ii]-48)*pow(10,6-ii-1);
                  }
                  if((int)(tempA[5])==0)
                      Ainformation[row].max=Ainformation[row].max/10;
                  else
                      Ainformation[row].max=Ainformation[row].max+(int)(tempA[5]-48);
              }
              location=i+1;
              break;
          }
      }

      for(int i=location;i<sizeAchar;i++)
      {
         if((int)Achar[i]==44)
          {
              if(i-location>32)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }
              memcpy(Ainformation[row].primary,&(Achar[location]),i-location);
              location=i+1;
              break;
          }
      }

      for(int i=location;i<sizeAchar;i++)
      {
          if((int)Achar[i]==44)
          {
              if(i-location>32)
                 return false;
              if(i-location==0)
              {
                  location=i+1;
                  break;
              }
              memcpy(Ainformation[row].secondary,&(Achar[location]),i-location);
              location=i+1;
              break;
          }
      }

      memcpy(Ainformation[row].PS,&(Achar[sizeAchar-1]),1);

      return true;
}
/*********************************************************************************************
*函数名 : plotXEnlargeSlot
*函数功能描述 : 槽函数，x轴拉伸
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
void KeyviaDisturbanceAnalysis::plotXEnlargeSlot()
{
    double lowerOri=plot1->xAxis->range().lower;
    double upperOri=plot1->xAxis->range().upper;
    double lower=lowerOri+(upperOri-lowerOri)/5;
    double upper=upperOri-(upperOri-lowerOri)/5;
    plot1->xAxis->setRangeLower(lower);
    plot1->xAxis->setRangeUpper(upper);
    plot1->replot();
}
/*********************************************************************************************
*函数名 : plotXNarrowSlot
*函数功能描述 : 槽函数，x轴压缩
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
void KeyviaDisturbanceAnalysis::plotXNarrowSlot()
{
    double lowerOri=plot1->xAxis->range().lower;
    double upperOri=plot1->xAxis->range().upper;
    double lower=lowerOri-(upperOri-lowerOri)/5;
    double upper=upperOri+(upperOri-lowerOri)/5;
    plot1->xAxis->setRangeLower(lower);
    plot1->xAxis->setRangeUpper(upper);
    plot1->replot();
}
/*********************************************************************************************
*函数名 : plotYEnlargeSlot
*函数功能描述 : 槽函数，y轴拉伸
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
void KeyviaDisturbanceAnalysis::plotYEnlargeSlot()
{
    double lowerOri=plot1->yAxis->range().lower;
    double upperOri=plot1->yAxis->range().upper;
    double lower=lowerOri+(upperOri-lowerOri)/5;
    double upper=upperOri-(upperOri-lowerOri)/5;
    plot1->yAxis->setRangeLower(lower);
    plot1->yAxis->setRangeUpper(upper);
    plot1->replot();
}
/*********************************************************************************************
*函数名 : plotYNarrowSlot
*函数功能描述 : 槽函数，y轴压缩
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
void KeyviaDisturbanceAnalysis::plotYNarrowSlot()
{
    double lowerOri=plot1->yAxis->range().lower;
    double upperOri=plot1->yAxis->range().upper;
    double lower=lowerOri-(upperOri-lowerOri)/5;
    double upper=upperOri+(upperOri-lowerOri)/5;
    plot1->yAxis->setRangeLower(lower);
    plot1->yAxis->setRangeUpper(upper);
    plot1->replot();
}
/*********************************************************************************************
*函数名 : plotNormalSizeSlot
*函数功能描述 : 槽函数，Original Range恢复默认坐标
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
void KeyviaDisturbanceAnalysis::plotNormalSizeSlot()
{
    QString sampstr(cfgfile.samp);
    QString endsampstr(cfgfile.endsamp);
    double startSampleTime=0-((endsampstr.toDouble())/2)/sampstr.toDouble();
    double endSampleTime=((endsampstr.toDouble())/2)/sampstr.toDouble();
    plot1->xAxis->setRange(startSampleTime,endSampleTime);
    plot1->yAxis->setRange(rangemin,rangemax);
    plot1->replot();
}
/*********************************************************************************************
*函数名 : hideEnlargeNarrowSlot
*函数功能描述 : 槽函数，隐藏拉伸收缩按钮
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
void KeyviaDisturbanceAnalysis::hideEnlargeNarrowSlot()
{
    if(!returnToComparison->isHidden())
        returnToComparison->hide();
    if(channelname->isHidden())
        channelname->show();
    if(bisPlot1focus)
    {

        if(plot1Combox->isHidden())
            plot1Combox->show();
        if(plot1ComboxA->isHidden())
            plot1ComboxA->show();
        if(plot1ComboxB->isHidden())
            plot1ComboxB->show();
    }
    else
    {
        xEnlarge->hide();
        xNarrow->hide();
        yEnlarge->hide();
        yNarrow->hide();
        normalSize->hide();
        if(plot1Combox->isHidden())
            plot1Combox->show();
        if(plot1ComboxA->isHidden())
            plot1ComboxA->show();
        if(plot1ComboxB->isHidden())
            plot1ComboxB->show();

    }
}
/*********************************************************************************************
*函数名 : showEnlargeNarrowSlot
*函数功能描述 : 槽函数，显示拉伸收缩按钮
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
void KeyviaDisturbanceAnalysis::showEnlargeNarrowSlot()
{
    if(returnToComparison->isHidden())
       returnToComparison->show();

    if(!channelname->isHidden())
       channelname->hide();

    if(bisPlot1focus)
    {
        xEnlarge->show();
        xNarrow->show();
        yEnlarge->show();
        yNarrow->show();
        normalSize->show();

        plot1Combox->hide();
        plot1ComboxA->hide();
        plot1ComboxB->hide();

        return;
    }

}
/*********************************************************************************************
*函数名 : backToComparisonSlot
*函数功能描述 : 恢复比较绘图（列表点击后进入的第一个图）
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
void KeyviaDisturbanceAnalysis::backToComparisonSlot()
{

    bisPlot1focus=false;
    channelname->show();
    wavedata->show();
    emit hideEnlargeNarrowSignal();
    pplot1GBox->show();
    returnToComparison->hide();

}
/*********************************************************************************************
*函数名 : showdetailsSlot
*函数功能描述 : 已停用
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

void KeyviaDisturbanceAnalysis::showdetailsSlot()
{
    channelname->hide();
    wavedata->hide();
    pplot1GBox->hide();
    returnToComparison->show();

}
/*********************************************************************************************
*函数名 : refreshWaveData
*函数功能描述 : 置标志位brefreshALL，让重绘函数重绘当前页面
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
void KeyviaDisturbanceAnalysis::refreshWaveData()
{

  if(!bstartTransmateDat)
      return;

  brefreshALL=true;
  bloadDAT=true;
}
/*********************************************************************************************
*函数名 : startTransmateDatSlot
*函数功能描述 : 开始传输*.dat后置标志位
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
void KeyviaDisturbanceAnalysis::startTransmateDatSlot()
{
    bstartTransmateDat=true;
}
/*********************************************************************************************
*函数名 : stopTransmateDatSlot
*函数功能描述 : 停止传输*.dat后置标志位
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
void KeyviaDisturbanceAnalysis::stopTransmateDatSlot()
{
    bstartTransmateDat=false;
}
/*********************************************************************************************
*函数名 : replotAll
*函数功能描述 : 重绘当前当前页面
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
void KeyviaDisturbanceAnalysis::replotAll()
{
    if(!brefreshALL)
        return;

    analysisDatFile();
    brefreshALL=false;
    plotWaveSlot();

}
/*********************************************************************************************
*函数名 : closeThisPage
*函数功能描述 : 隐藏绘图页面，显示上级列表页面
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
void KeyviaDisturbanceAnalysis::closeThisPage()
{
    this->hide();
    emit hidethis();
}

/*********************************************************************************************
*函数名 : eventFilter
*函数功能描述 : 当下拉框被点击后设定下拉框大小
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
bool KeyviaDisturbanceAnalysis::eventFilter(QObject *obj, QEvent *event)
{

    if(event->type()==QEvent::MouseButtonPress)
    {
        if(obj->objectName()=="plot1Combox")
        {
            plot1Combox->setFixedWidth(240);
            plot1ComboxA->setFixedWidth(240);
            plot1ComboxB->setFixedWidth(240);
        }


    }

    if(event->type()==QEvent::FocusIn)
    {
        if(obj->objectName()=="plot1Combox")
        {
            plot1Combox->setFixedWidth(60);
            plot1ComboxA->setFixedWidth(60);
            plot1ComboxB->setFixedWidth(60);
        }


        if(obj->objectName()=="plot1")
        {
            bisPlot1focus=true;
            emit showEnlargeNarrowSignal();
        }

    }


    if(event->type()==QEvent::FocusOut)
    {
        if(obj==plot1ComboxB)
        {
            bisPlot1focus=true;
        }

    }

    if(event->type() == QEvent::KeyRelease)
    {
        QKeyEvent *key_event = static_cast<QKeyEvent*>(event);

        if(key_event->key() == Qt::Key_Tab)
        {
            if(bisPlot1focus)

            emit showEnlargeNarrowSignal();
        }
    }

    return QWidget::eventFilter(obj,event);
}
/*********************************************************************************************
*函数名 : KeyviaDisturbanceAnalysis
*函数功能描述 : 析构时删除创建的数组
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
KeyviaDisturbanceAnalysis::~KeyviaDisturbanceAnalysis()
{

    if(bloadCFG)
    {
        delete [] cfgfile.Ainformation;
        delete [] cfgfile.Dinformation;
    }

    if(binitDat)
    {

        for(int j=0;j<cfgfile.a_number;j++)
        {
           delete [] dataFile->A[j];
        }
        delete [] dataFile->A;

        for(int j=0;j<cfgfile.d_number;j++)
        {
           delete [] dataFile->D[j];
        }
        delete [] dataFile->D;

        delete [] dataFile->n;
        delete [] dataFile->timestamp;

        delete [] dataFile;
    }

    delete plot1Combox;
    delete plot1ComboxA;
    delete plot1ComboxB;

    delete ProcessBarWhenLoadingWavefile;
    delete returnToDistrubance;
    delete returnToComparison;
    delete details;
//    QApplication::sendEvent(message->button(QMessageBox::Close), &keyPressENTER);

    delete message;

    delete channelname;
    delete wavedata;
    delete plot1;

}
