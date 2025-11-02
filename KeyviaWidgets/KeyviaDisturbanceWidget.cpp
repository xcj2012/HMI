/*************************************************************************
*
*   KeyviaDisturbanceWidget
*
*
*   软件模块：录波列表页面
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
#include "global/global.h"
#include "KeyviaDisturbanceWidget.h"
#include "keyviareports2widget.h"
/*********************************************************************************************
*函数名 : KeyviaDisturbanceWidget
*函数功能描述 : 构建录波列表页面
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
KeyviaDisturbanceWidget::KeyviaDisturbanceWidget(QWidget *parent)
    :QWidget(parent)
{


    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    bOnTimerTask=false;
    bFinishLoadWidget=false;
    Bus_is_busy=0;
    bshowNoteBox=false;
    bpBtnGoHasFocus=false;
    bTabPressed=false;
    b_FinishedTransmit=true;
    bloadWaveList=false;
    bloadWaveListRelay=false;
    bleaveDisturbance=false;
    QVBoxLayout *ReportLayout = new QVBoxLayout();
    setLayout(ReportLayout);
    ReportLayout->setContentsMargins(0,0,0,0);
    disturbance = new MyTabReort2Widget(this);

    m_pProcessBar=new QProgressBar(this);
    m_pProcessBar->setHidden(true);
    timeoutCount=0;
    ProcessBarLabel=new QLabel(this);
    ProcessBarLabel->setText(tr("Load file list, please wait"));
    ProcessBarLabel->setHidden(true);

    QString setStyleSheetstr;
    setStyleSheetstr="QLabel{color:white;background-color:rgb(0xf0,0xf0,0xf0)}";
    ProcessBarLabel->setStyleSheet(setStyleSheetstr);

    m_pProcessBar->setStyleSheet("QProgressBar{color:white;background-color:rgb(0xf0,0xf0,0xf0)}");
    QHBoxLayout *ReportHayout = new QHBoxLayout();

    ReportHayout->addWidget(ProcessBarLabel);
    ReportHayout->addWidget(m_pProcessBar);

    ReportLayout->addLayout(ReportHayout);


    QPalette paWhite;
    QPalette paMain(this->palette());

#ifdef Q_OS_LINUX
    if(iColorStyle==1)
    {
        paWhite.setColor(QPalette::WindowText,Qt::black);
        paMain.setColor(QPalette::Background,Qt::white);
    }
    else
    {
        paWhite.setColor(QPalette::WindowText,Qt::white);
        paMain.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_B_2));
    }
#else
    if(iColorStyle==1)
    {
        paWhite.setColor(QPalette::WindowText,Qt::black);
        paMain.setColor(QPalette::Background,Qt::white);
    }
    else
    {
        paWhite.setColor(QPalette::WindowText,Qt::white);
        paMain.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_R_2));

    }
#endif

    QHBoxLayout *dateHBox = new QHBoxLayout();

    yearLabel = new QLabel(this);
    monthLabel = new QLabel(this);
    dayLabel = new QLabel(this);
    yearCom = new QComboBox(this->parentWidget());
    monthCom = new QComboBox(this->parentWidget());
    dayCom = new QComboBox(this->parentWidget());

    yearLabel->setText(tr("Between Y:"));
    monthLabel->setText(tr("M:"));
    dayLabel->setText(tr("D:"));
    yearLabel->setAlignment(Qt::AlignCenter);
    monthLabel->setAlignment(Qt::AlignCenter);
    dayLabel->setAlignment(Qt::AlignCenter);

    yearLabel->setPalette(paWhite);
    monthLabel->setPalette(paWhite);
    dayLabel->setPalette(paWhite);

    yearLabel->setFixedWidth(120);
    monthLabel->setFixedWidth(55);
    dayLabel->setFixedWidth(35);
    yearCom->setFixedWidth(82);
    yearCom->setFixedHeight(40);
    monthCom->setFixedWidth(82);
    monthCom->setFixedHeight(40);
    dayCom->setFixedWidth(82);
    dayCom->setFixedHeight(40);


    dateHBox->setSpacing(2);
    dateHBox->addStretch();
    dateHBox->addWidget(yearLabel);
    dateHBox->addWidget(yearCom);
    dateHBox->addStretch();
    dateHBox->addWidget(monthLabel);
    dateHBox->addWidget(monthCom);
    dateHBox->addStretch();
    dateHBox->addWidget(dayLabel);
    dateHBox->addWidget(dayCom);
    dateHBox->addStretch();
    dateHBox->addSpacing(20);


    QHBoxLayout *dateHBox2 = new QHBoxLayout();

    yearLabel2 = new QLabel(this);
    monthLabel2 = new QLabel(this);
    dayLabel2 = new QLabel(this);
    yearCom2 = new QComboBox(this->parentWidget());
    monthCom2 = new QComboBox(this->parentWidget());
    dayCom2 = new QComboBox(this->parentWidget());

    yearLabel2->setText(tr("And Y:"));
    monthLabel2->setText(tr("M:"));
    dayLabel2->setText(tr("D:"));
    yearLabel2->setAlignment(Qt::AlignCenter);
    monthLabel2->setAlignment(Qt::AlignCenter);
    dayLabel2->setAlignment(Qt::AlignCenter);
    yearLabel2->setPalette(paWhite);
    monthLabel2->setPalette(paWhite);
    dayLabel2->setPalette(paWhite);

    yearLabel2->setFixedWidth(120);
    monthLabel2->setFixedWidth(55);
    dayLabel2->setFixedWidth(35);
    yearCom2->setFixedWidth(82);
    yearCom2->setFixedHeight(40);
    monthCom2->setFixedWidth(82);
    monthCom2->setFixedHeight(40);
    dayCom2->setFixedWidth(82);
    dayCom2->setFixedHeight(40);


    yearCom->setIconSize(QSize(1,40));
    yearCom2->setIconSize(QSize(1,40));
    monthCom->setIconSize(QSize(1,40));
    monthCom2->setIconSize(QSize(1,40));
    dayCom->setIconSize(QSize(1,40));
    dayCom2->setIconSize(QSize(1,40));


    yearCom->setVisible(false);
    monthCom->setVisible(false);
    dayCom->setVisible(false);

    yearCom2->setVisible(false);
    monthCom2->setVisible(false);
    dayCom2->setVisible(false);

    yearLabel->setVisible(false);
    monthLabel->setVisible(false);
    dayLabel->setVisible(false);

    yearLabel2->setVisible(false);
    monthLabel2->setVisible(false);
    dayLabel2->setVisible(false);

    yearCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                           "QScrollBar:vertical {"
                           "margin: 0px 0px 0px 0px;"
                           "width: 40px;"
                           "}");
    monthCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                            "QScrollBar:vertical {"
                            "margin: 0px 0px 0px 0px;"
                            "width: 40px;"
                            "}");
    dayCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                          "QScrollBar:vertical {"
                          "margin: 0px 0px 0px 0px;"
                          "width: 40px;"
                          "}");
    yearCom2->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                           "QScrollBar:vertical {"
                           "margin: 0px 0px 0px 0px;"
                           "width: 40px;"
                           "}");
    monthCom2->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                            "QScrollBar:vertical {"
                            "margin: 0px 0px 0px 0px;"
                            "width: 40px;"
                            "}");
    dayCom2->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                          "QScrollBar:vertical {"
                          "margin: 0px 0px 0px 0px;"
                          "width: 40px;"
                          "}");

    
    connect(yearCom,SIGNAL(currentIndexChanged(int)),this,SLOT(selectTimeAndShowSlot()));
    connect(yearCom2,SIGNAL(currentIndexChanged(int)),this,SLOT(selectTimeAndShowSlot()));
    connect(monthCom,SIGNAL(currentIndexChanged(int)),this,SLOT(selectTimeAndShowSlot()));
    connect(monthCom2,SIGNAL(currentIndexChanged(int)),this,SLOT(selectTimeAndShowSlot()));
    connect(dayCom,SIGNAL(currentIndexChanged(int)),this,SLOT(selectTimeAndShowSlot()));
    connect(dayCom2,SIGNAL(currentIndexChanged(int)),this,SLOT(selectTimeAndShowSlot()));


    dateHBox2->setSpacing(2);
    dateHBox2->addStretch();
    dateHBox2->addWidget(yearLabel2);
    dateHBox2->addWidget(yearCom2);
    dateHBox2->addStretch();
    dateHBox2->addWidget(monthLabel2);
    dateHBox2->addWidget(monthCom2);
    dateHBox2->addStretch();
    dateHBox2->addWidget(dayLabel2);
    dateHBox2->addWidget(dayCom2);
    dateHBox2->addStretch();
    dateHBox2->addSpacing(20);



    m_pProcessSaveToUsbBar=new QProgressBar(this);
    m_pProcessSaveToUsbBar->setHidden(true);
    m_pProcessSaveToUsbBar->setStyleSheet("QProgressBar{color:white;background-color:rgb(0xf0,0xf0,0xf0)}");



    ReportLayout->addLayout(dateHBox);
    ReportLayout->addSpacing(5);
    ReportLayout->addLayout(dateHBox2);
    ReportLayout->addWidget(disturbance);
    ReportLayout->addWidget(m_pProcessSaveToUsbBar);
    disturbance->setupWidget();

    disturbance->reports->installEventFilter(this);


    disturbance->m_Model->setColumnCount(4);
    disturbance->m_Model->setRowCount(0);
    QStringList disturbanceheaders;
    disturbanceheaders<<tr("No.") << tr("Disturbance") << tr("Operation")<< tr("Operation");
    disturbance->m_Model->setHorizontalHeaderLabels(disturbanceheaders);


    disturbance->reports->setColumnWidth(0,40);
    disturbance->reports->setColumnWidth(1,300);
    disturbance->reports->setColumnWidth(3,50);
    disturbance->reports->setColumnHidden(2,true);


    disturbance->pBtnStop->setVisible(false);
    disturbance->informationGBox->setVisible(false);
    disturbance->detailLabel->setVisible(false);

    disturbance->setupDataWidget();

    setTabOrder(yearCom,monthCom);
    setTabOrder(monthCom,dayCom);
    setTabOrder(dayCom,yearCom2);
    setTabOrder(yearCom2,monthCom2);
    setTabOrder(monthCom2,dayCom2);
    setTabOrder(dayCom2,disturbance->reports);
    setTabOrder(disturbance->reports,disturbance->pBtnRefresh);
    setTabOrder(disturbance->pBtnRefresh,disturbance->pLineEditGo);
    setTabOrder(disturbance->pLineEditGo,disturbance->pBtnGo);
    setTabOrder(disturbance->pBtnGo,yearCom);


    wavefileName="";
    connect(this,SIGNAL(getWaveCfgFileFromMpuSignal()),this,SLOT(getWaveCfgFileFromMpu()));
    connect(this,SIGNAL(getWaveDatFileFromMpuSignal()),this,SLOT(getWaveDatFileFromMpu()));




    connect(this,SIGNAL(sendUPDTBCUPMessage(TRXMessage)),
                ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread,SIGNAL(Rxd_getUpdataAndBackupMessage(TRXMessage)),
           this, SLOT(receiveUPDTBCUPMessage(TRXMessage)));

    connect(this,SIGNAL(keyTabPresssignal()),this,SLOT(TabPressed()));


    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaNoteBoxSetRange(int)),this,SLOT(setProcessBarRange(int)));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaNoteBoxSetValue(int)),this,SLOT(setProcessBarValue(int)));

    DisturbanceAnalysis =new KeyviaDisturbanceAnalysis(this);
    DisturbanceAnalysis->hide();

    connect(DisturbanceAnalysis,SIGNAL(getWaveCfgFileFromMpuSignal()),this,SIGNAL(getWaveCfgFileFromMpuSignal()));

    initWaveData();

    QTimer::singleShot(100,this, SLOT(refreshWavedata()));

    QTimer *checkTimeoutTimer=new QTimer(this);
    connect(checkTimeoutTimer,SIGNAL(timeout()),this,SLOT(checkTimeout()));
    checkTimeoutTimer->start(1000);

    bFinishLoadWidget=true;
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;


}
/*********************************************************************************************
*函数名 : ~KeyviaDisturbanceWidget
*函数功能描述 : 退出时停止文件传输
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
KeyviaDisturbanceWidget::~KeyviaDisturbanceWidget()
{
    bDownloadDisturbance=false;
    bleaveDisturbance=true;
    emit stopTransimitFileSignal();
}
/*********************************************************************************************
*函数名 : setProcessBarRange
*函数功能描述 : 设置进度条范围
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
void KeyviaDisturbanceWidget::setProcessBarRange(int range)
{

    m_pProcessBar->setRange(0,range);
}
/*********************************************************************************************
*函数名 : setProcessBarValue
*函数功能描述 : 设置进度条的值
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
void KeyviaDisturbanceWidget::setProcessBarValue(int value)
{
    m_pProcessBar->setValue(value);
}
/*********************************************************************************************
*函数名 : setTableFocusSelection
*函数功能描述 : 提示框消失后设定焦点位置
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
void  KeyviaDisturbanceWidget::setTableFocusSelection()
{

    disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());

}
/*********************************************************************************************
*函数名 : receiveUPDTBCUPMessage
*函数功能描述 : 显示备份录波到USB的反馈消息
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
void  KeyviaDisturbanceWidget::receiveUPDTBCUPMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    QByteArray data = message.data;
    if(message.id==ID_ONEKEYBACKUPTOUSB)
    {
        m_pProcessSaveToUsbBar->hide();
        m_pProcessSaveToUsbBar->setValue(0);

        QMessageBox *infoNote = new QMessageBox(QMessageBox::Information,"","",QMessageBox::Close,this);

        ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(infoNote);

        infoNote->setButtonText(QMessageBox::Close,tr("Close"));

        connect(infoNote,SIGNAL(destroyed()),this,SLOT(setTableFocusSelection()));

        QTimer::singleShot(5000,infoNote,SLOT(close()));

        BYTE OpType=data[14];

        if((int)OpType!=0)
        {
            switch ((int)OpType) {
            case 1:
                infoNote->setText(tr("File length exception"));
                infoNote->show();
                disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());
                bshowNoteBox=true;
                break;
            case 2:
                infoNote->setText(tr("Memory allocation exception"));
                infoNote->show();
                disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());
                bshowNoteBox=true;
                break;
            case 3:
                infoNote->setText(tr("File read exception"));
                infoNote->show();
                disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());
                bshowNoteBox=true;
                break;
            case 4:
                infoNote->setText(tr("File Writing to USB Exception"));
                infoNote->show();
                disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());
                bshowNoteBox=true;
                break;
            case 5:
                infoNote->setText(tr("File transfer timeout interruption"));
                infoNote->show();
                disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());
                bshowNoteBox=true;
                break;
            case 6:
                infoNote->setText(tr("File Check Error"));
                infoNote->show();
                disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());
                bshowNoteBox=true;
                break;
            case 7:
                infoNote->setText(tr("Forced interruption"));
                infoNote->show();
                disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());
                bshowNoteBox=true;
                break;
            case 8:
                infoNote->setText(tr("USB disk not inserted"));
                infoNote->show();
                disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());
                bshowNoteBox=true;
                break;
            default:
                break;
            }
            return;
        }
        else
        {
            infoNote->setText(tr("Backup Successfully"));
            infoNote->show();
            disturbance->reports->setCurrentIndex(disturbance->reports->currentIndex());
            bshowNoteBox=true;
        }
    }
}
/*********************************************************************************************
*函数名 : initWaveData
*函数功能描述 : 初始化录波列表页面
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
void  KeyviaDisturbanceWidget::initWaveData()
{
    disturbance->m_Model->delAlignLeftColumn(1);  
    disturbance->pBtnRun->setVisible(false);
    disturbance->pBtnStop->setVisible(false);
    disturbance->pBtnFreshStop->setVisible(false);
    disturbance->pBtnRefresh->setVisible(true);
    disturbance->pBtnRefresh->setText(tr("Read"));
    disconnect(disturbance->pBtnRefresh,SIGNAL(clicked()),disturbance,SLOT(on_pBtnRefresh_clicked()));
    connect(disturbance->pBtnRefresh,SIGNAL(clicked()),this,SLOT(refreshWavedata()));
}
/*********************************************************************************************
*函数名 : hideWaveAnalysisPage
*函数功能描述 : 进入绘图页面后，隐藏列表页面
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
void  KeyviaDisturbanceWidget::hideWaveAnalysisPage()
{

    emit stopTransimitFileSignal();
    b_FinishedTransmit=true;

    disconnect(DisturbanceAnalysis,SIGNAL(datErr()),this,SLOT(reloadWaveDatFile()));
    disconnect(DisturbanceAnalysis,SIGNAL(loadDatFromMpu()),this,SLOT(getWaveDatFileFromMpu()));
    disconnect(DisturbanceAnalysis,SIGNAL(hidethis()),this,SLOT(hideWaveAnalysisPage()));
    disconnect(DisturbanceAnalysis,SIGNAL(hidethis()),((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SLOT(skipUploadWaveFile()));
    disconnect(this,SIGNAL(loadcfg()),DisturbanceAnalysis,SLOT(loadCfg()));
    disconnect(this,SIGNAL(loaddat()),DisturbanceAnalysis,SLOT(loadDat()));
    disconnect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaNoteBoxSetValue(int)),this,SLOT(waitingForTransmitFinished()));
    disconnect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(FinishUploadTransimitFile(bool)),this,SLOT(TransmitFinished(bool)));
    disconnect(this,SIGNAL(startTransmateDat()),DisturbanceAnalysis,SLOT(startTransmateDatSlot()));
    disconnect(this,SIGNAL(stopTransmateDat()),DisturbanceAnalysis,SLOT(stopTransmateDatSlot()));


    disturbance->setHidden(false);
    disturbance->reports->show();
    disturbance->pBtnRefresh->setVisible(true);
    disturbance->pBtnGo->setVisible(true);
    disturbance->pLabelGo->setVisible(true);
    disturbance->pLineEditGo->setVisible(true);
    disturbance->pLabelItemCount->setVisible(true);

    yearCom->setVisible(true);
    monthCom->setVisible(true);
    dayCom->setVisible(true);

    yearCom2->setVisible(true);
    monthCom2->setVisible(true);
    dayCom2->setVisible(true);

    yearLabel->setVisible(true);
    monthLabel->setVisible(true);
    dayLabel->setVisible(true);

    yearLabel2->setVisible(true);
    monthLabel2->setVisible(true);
    dayLabel2->setVisible(true);

}
/*********************************************************************************************
*函数名 : showWaveAnalysisPage
*函数功能描述 : 显示绘图页面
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
void  KeyviaDisturbanceWidget::showWaveAnalysisPage()
{

    disturbance->setHidden(true);
    disturbance->reports->hide();
    disturbance->pBtnRefresh->setVisible(false);
    disturbance->pBtnGo->setVisible(false);
    disturbance->pLabelGo->setVisible(false);
    disturbance->pLineEditGo->setVisible(false);
    disturbance->pLabelItemCount->setVisible(false);
    disturbance->reports->clearSelection();

    yearCom->setVisible(false);
    monthCom->setVisible(false);
    dayCom->setVisible(false);

    yearCom2->setVisible(false);
    monthCom2->setVisible(false);
    dayCom2->setVisible(false);

    yearLabel->setVisible(false);
    monthLabel->setVisible(false);
    dayLabel->setVisible(false);

    yearLabel2->setVisible(false);
    monthLabel2->setVisible(false);
    dayLabel2->setVisible(false);

    DisturbanceAnalysis->show();
    DisturbanceAnalysis->plot1Combox->setFocus();
}
/*********************************************************************************************
*函数名 : analysisWavedata
*函数功能描述 : 初始化录波绘图页面数据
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
void  KeyviaDisturbanceWidget::analysisWavedata(QModelIndex Waveitem)
{



    int column = Waveitem.column();
    int row = Waveitem.row();
    if(row < 0)
        return;

    if(row>=disturbance->m_Model->rowCount())
        return;


    if(column==1)
    {
    if(!DisturbanceAnalysis->isHidden())
        return;



    connect(DisturbanceAnalysis,SIGNAL(datErr()),this,SLOT(reloadWaveDatFile()));
    connect(DisturbanceAnalysis,SIGNAL(loadDatFromMpu()),this,SLOT(getWaveDatFileFromMpu()));

    connect(DisturbanceAnalysis,SIGNAL(hidethis()),this,SLOT(hideWaveAnalysisPage()));
    connect(DisturbanceAnalysis,SIGNAL(hidethis()),((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SLOT(skipUploadWaveFile()));

    connect(this,SIGNAL(loadcfg()),DisturbanceAnalysis,SLOT(loadCfg()));
    connect(this,SIGNAL(loaddat()),DisturbanceAnalysis,SLOT(loadDat()));

    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(KeyviaNoteBoxSetValue(int)),this,SLOT(waitingForTransmitFinished()));
    connect(((MainWindow *)pKeyviaMainWindow)->pTransimitObject, SIGNAL(FinishUploadTransimitFile(bool)),this,SLOT(TransmitFinished(bool)));

    connect(this,SIGNAL(startTransmateDat()),DisturbanceAnalysis,SLOT(startTransmateDatSlot()));
    connect(this,SIGNAL(stopTransmateDat()),DisturbanceAnalysis,SLOT(stopTransmateDatSlot()));


    connect(DisturbanceAnalysis,SIGNAL(stopTransimitFileSignal()),this,SIGNAL(stopTransimitFileSignal()));

    wavefileName = QString(disturbance->m_Model->item(Waveitem.row(),1)->text());

    if(wavefileName.mid(0,6)=="LOGIC_")
        wavefileName=wavefileName.mid(6,wavefileName.length()-6);

    getWavedataFromMpu();

    DisturbanceAnalysis->initDisturbanceAnalysisPage(wavefileName);

    }

    if(column==3)
    {

      wavefileName = QString(disturbance->m_Model->item(Waveitem.row(),1)->text());

      if(wavefileName.mid(0,6)=="LOGIC_")
          wavefileName=wavefileName.mid(6,wavefileName.length()-6);

      saveWaveLogToUSBMessage();


      return;
    }

    bDownloadDisturbance=false;
    emit stopTransimitFileSignal();

    showWaveAnalysisPage();



}
/*********************************************************************************************
*函数名 : getWavedataFromMpu
*函数功能描述 : 获取*.cfg文件，防止死循环，所以此函数内只发出消息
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
void  KeyviaDisturbanceWidget::getWavedataFromMpu()
{
       emit getWaveCfgFileFromMpuSignal();
}
/*********************************************************************************************
*函数名 : getWaveCfgFileFromMpu
*函数功能描述 : 获取*.cfg文件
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
void  KeyviaDisturbanceWidget::getWaveCfgFileFromMpu()
{
    if(!b_FinishedTransmit)
    {
        if(Bus_is_busy>50)
        {
            //NoteBox(tr(""),tr("Bus is busy, Please try again later."),this,QMessageBox::Information);
            bshowNoteBox=true;
            return;
        }
        else
        {
            Bus_is_busy++;
            QTimer::singleShot(1000,this,SLOT(getWaveCfgFileFromMpu()));
            return;
        }
    }
    Bus_is_busy=0;

    QString  fileName = wavefileName+".cfg";
    emit setTransmitThreadStatus(true,false);
    TFileTransmitMessage fileParam;
    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());
    fileParam.isDownload = false;

   // qDebug()<<"";


    startUploadFile(fileParam);

    bloadWaveList=false;

    bStartGetDisturbance=false;

}

int  KeyviaDisturbanceWidget::getFileType(QString wavefileName)
{

    int length=waveLogNameListFull.length();

    for(int i=0;i<length;i++)
    {
        QString tmpStr=waveLogNameListFull[i].mid(6,waveLogNameListFull[i].length());

        if(wavefileName==tmpStr)
        {

            if(waveLogNameListFull[i].mid(0,6)=="LOGIC_")
                return TYPE_LOGIC;

            if(waveLogNameListFull[i].mid(0,6)=="RELAY_")
                return TYPE_RELAY;
        }

    }

    return TYPE_NOMAL;
}

/*********************************************************************************************
*函数名 : getWaveDatFileFromMpu
*函数功能描述 : 获取*.dat文件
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
void  KeyviaDisturbanceWidget::getWaveDatFileFromMpu()
{
    if(!b_FinishedTransmit)
    {
        if(Bus_is_busy>50)
        {
            //NoteBox(tr(""),tr("Bus is busy,Please try again later."),this,QMessageBox::Information);
            return;
        }
        else
        {
            Bus_is_busy++;
            QTimer::singleShot(1000,this,SLOT(getWaveDatFileFromMpu()));
            return;
        }
    }


    Bus_is_busy=0;



    QString fileName = wavefileName+".dat";


    emit setTransmitThreadStatus(true,false);
    TFileTransmitMessage fileParam;
    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());
    fileParam.isDownload = false;

    memset(ReadWaveDataName,0,32);
    memcpy(ReadWaveDataName,fileParam.fileName,32);

    emit startTransmateDat();
    //qDebug()<<"";
    startUploadFile(fileParam);


    bStartGetDisturbance=false;

}
/*********************************************************************************************
*函数名 : refreshWavedata
*函数功能描述 : 获取*.dat文件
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
void  KeyviaDisturbanceWidget::refreshWavedata()
{


    disturbance->m_Model->setRowCount(0);
    waveLogNameListFull.clear();
    waveLogNameList.clear();

    bloadWaveList=false;
    bloadWaveListRelay=false;

    emit setTransmitThreadStatus(true,false);
    TFileTransmitMessage fileParam;
    fileName = "DistList.ind";
    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());
    fileParam.isDownload = false;
    //qDebug()<<"";
    startUploadFile(fileParam);

    bStartGetDisturbance=false;

    bDownloadDisturbance=true;

    ProcessBarLabel->setHidden(false);
    m_pProcessBar->setHidden(false);
    timeoutCount=0;

    disturbance->pLineEditGo->setEnabled(false);
    disturbance->pBtnRefresh->setEnabled(false);
    disturbance->pLineEditGo->setEnabled(true);

}

void  KeyviaDisturbanceWidget::refreshRelayRecordWavedata()
{
    emit setTransmitThreadStatus(true,false);
    TFileTransmitMessage fileParam;
    QString fileName = "RelayRecordDistList.ind";
    memset(fileParam.fileName, 0, 32);
    QByteArray array = fileName.toLatin1();
    memcpy(fileParam.fileName, array.data(), array.size());
    fileParam.isDownload = false;
    //qDebug()<<"";
    startUploadFile(fileParam);
}

/*********************************************************************************************
*函数名 : saveWaveLogToUSBMessage
*函数功能描述 : 备份录波文件到USB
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
void KeyviaDisturbanceWidget::saveWaveLogToUSBMessage()
{
    bshowNoteBox=true;
    if(0 == QMessageBox::question(this,NULL,tr("Backup File To USB Disk?"),tr("OK") , tr("Cancel")) )
    {
        char DirName[32];
        QByteArray array = wavefileName.toLatin1();
        memset(DirName,0,32);
        memcpy(DirName,array.data(), array.size());

        TRXMessage message;
        message.type = 0;
        message.id = ID_ONEKEYBACKUPTOUSB;
        message.data[0]=3;
        message.data[1]=0;
        message.data.resize(34);
        memcpy(message.data.data()+2, DirName, 32);
        emit sendUPDTBCUPMessage(message);

        QByteArray log;
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+5,LOG_CUT_BASE,wavefileName.toLatin1(),LOG_VALUE_BASE+1));
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+5,LOG_CUT_BASE,wavefileName.toLatin1(),LOG_VALUE_BASE+10));
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+5,LOG_CUT_BASE,wavefileName.toLatin1(),LOG_VALUE_BASE+11));

        QByteArray title;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+4,0,"",0));

        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    }
    else
        return;

    QModelIndex s;
    s=disturbance->reports->selectionModel()->currentIndex();
    disturbance->reports->setCurrentIndex(s);

    m_pProcessSaveToUsbBar->setRange(0,100);
    m_pProcessSaveToUsbBar->setValue(0);
    m_pProcessSaveToUsbBar->show();

}

/*********************************************************************************************
*函数名 : finishUploadFile
*函数功能描述 : 当传输完数据后，保存数据到本地，并且根据不同文件名处理不同的文件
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
void  KeyviaDisturbanceWidget::finishUploadFile(bool ok)
{

    ProcessBarLabel->setHidden(true);
    m_pProcessBar->setHidden(true);
    timeoutCount=0;
    disturbance->pBtnRefresh->setEnabled(true);
    if (true == ok)
    {
        BYTE *pData = uploadFileData;
        char name[32];
        memcpy(name, uploadFileData, 32);
        QString strName =  QString(QLatin1String(name));

        DWORD dwLength = MAKEDWORD(MAKEWORD(pData[32],pData[33]), MAKEWORD(pData[34], pData[35]));

        bStartGetDisturbance=true;

        if (wavefileName+".cfg" == strName)
        {
            QDir Dir(QDir::currentPath()+"/config/Wavelog/");
            if(!Dir.exists())
                Dir.mkdir(QDir::currentPath()+"/config/Wavelog/");

            QFile file(QDir::currentPath()+"/config/Wavelog/" +strName);
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36, dwLength);
                file.close();
                emit loadcfg();

                QFile file(QDir::currentPath()+"/config/" +strName);
                if(file.exists())
                    file.remove(QDir::currentPath()+"/config/" +strName);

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
            QFile file(QDir::currentPath()+"/config/Wavelog/" +strName);
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36, dwLength);
                file.close();
                emit loaddat();

                QFile file(QDir::currentPath()+"/config/" +strName);
                if(file.exists())
                    file.remove(QDir::currentPath()+"/config/" +strName);
            }
            else
            {
                qDebug()<<"download failed"<<strName;
            }
        }
        else if(strName=="DistList.ind")
        {

            QFile file(QDir::currentPath()+"/config/" +strName);
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write((char *)pData+36, dwLength);
                file.close();

                QByteArray tmp;
                tmp.resize(100);

                memcpy(tmp.data(),pData+36,100);

                if (fileName == "DistList.ind")
                {
                    bDownloadDisturbance=false;

                    if(!loadWaveList())
                    {
                        return;
                    }

                    refreshRelayRecordWavedata();
                }
            }
        }

        else if(strName=="RelayRecordDistList.ind")
        {

            QFile file(QDir::currentPath()+"/config/RelayRecordDistList.ind");
            if(true == file.open(QIODevice::ReadWrite))
            {


                file.seek(file.size());
                file.write((char *)pData+36, dwLength);
                file.close();

               if(!appendWaveList())
               {

                 return;
               }
            }
        }
    }
    else
    {
        if (fileName == "DistList.ind")
        {
            bDownloadDisturbance=false;
        }
        emit setTransmitThreadStatus(false);
    }
}
/*********************************************************************************************
*函数名 : reloadWaveDatFile
*函数功能描述 : 传输失败后重试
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
void  KeyviaDisturbanceWidget::reloadWaveDatFile()
{
    Bus_is_busy=0;
    emit getWaveDatFileFromMpuSignal();
}
/*********************************************************************************************
*函数名 : loadWaveList
*函数功能描述 : 加载录波列表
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
bool  KeyviaDisturbanceWidget::loadWaveList()
{

    if(bloadWaveList)
        return true;


    yearCom->clear();
    monthCom->clear();
    dayCom->clear();

    yearCom2->clear();
    monthCom2->clear();
    dayCom2->clear();


    QString name =  QDir::currentPath()+"/config/DistList.ind";
    disturbance->m_Model->setRowCount(0);

    QFile file(name);
    if(true == file.open(QIODevice::ReadWrite))
    {

        DWORD dwLen = file.size();
        BYTE indFileData[dwLen];
        memset(indFileData,0,dwLen);
        BYTE *pData =indFileData;

        file.seek(0);
        file.read((char *)indFileData, dwLen);
        file.close();

        WORD wFileCount = MAKEWORD(pData[3],pData[2]);
        WORD wStartIndex = MAKEWORD(pData[5],pData[4]);
        WORD wNextIndex = MAKEWORD(pData[7],pData[6]);
        WORD wOffset = 16;

        char cFileName[32];

        char cFileNameFull[32];

        char cIndex[7];
        memset(cIndex,0,7);
        QString strFileName;
        QString strFileNameFull;

        connect(disturbance->reports,SIGNAL(clicked(QModelIndex)),this,SLOT(analysisWavedata(QModelIndex)));

        QModelIndex s;
        waveLogNameList.clear();
        waveLogNameListFull.clear();

        if(wStartIndex<=wNextIndex)
        {

            for(int i = wStartIndex; i <= (wNextIndex-wStartIndex); i++)
            {
                if(wOffset+i*32+32>(int)dwLen)
                    break;


                memset(&cFileNameFull,0,32);
                memset(&cFileName,0,32);
                memcpy(cFileName, pData+wOffset+(i+wStartIndex)*32+6, 26);
                memcpy(cFileNameFull, pData+wOffset+(i+wStartIndex)*32, 32);
                strFileNameFull= QString("%1").arg(cFileNameFull);

                strFileName = QString("%1").arg(cFileName);

                if(strFileName=="")
                    continue;


                if(strFileName.toLongLong()!=0)
                {

                  //  qDebug()<<wStartIndex<<1<<strFileNameFull<<strFileName;


                  waveLogNameList.append(strFileName.toLongLong());

                  waveLogNameListFull.append(strFileNameFull);

                }

            }
        }else
        {
            for(int i = wStartIndex; i <wFileCount; i++)
            {

                if(wOffset+i*32+32>(int)dwLen)
                    break;

                memset(&cFileName,0,32);
                memset(&cFileNameFull,0,32);
                memcpy(cFileNameFull, pData+wOffset+i*32, 32);
                memcpy(cFileName, pData+wOffset+i*32+6, 26);

                strFileName = QString("%1").arg(cFileName);
                strFileNameFull= QString("%1").arg(cFileNameFull);


               // qDebug()<<i<<wStartIndex<<2<<strFileName<<strFileNameFull<<"******************";

                if(strFileName=="")
                    continue;


                if(strFileName.toLongLong()!=0)
                {
                //    qDebug()<<i<<wStartIndex<<2<<strFileNameFull<<strFileName;

                  waveLogNameList.append(strFileName.toLongLong());
                  waveLogNameListFull.append(strFileNameFull);

                }

            }


            for(int i = 0; i <=wNextIndex; i++)
            {
                if(wOffset+i*32+32>(int)dwLen)
                    break;

                memset(&cFileNameFull,0,32);
                memset(&cFileName,0,32);
                memcpy(cFileName, pData+wOffset+i*32+6, 26);

                memcpy(cFileNameFull, pData+wOffset+i*32, 32);
                strFileNameFull= QString("%1").arg(cFileNameFull);
                strFileName = QString("%1").arg(cFileName);





                if(strFileName=="")
                    continue;


                if(strFileName.toLongLong()!=0)
                {

                   // qDebug()<<wStartIndex<<3<<strFileNameFull<<strFileName;

                  waveLogNameList.append(strFileName.toLongLong());
                  waveLogNameListFull.append(strFileNameFull);

                }

            }
        }



        if(waveLogNameList.length()==0)
            return false;

        qSort(waveLogNameList.begin(), waveLogNameList.end());




        QList<int> yeartemp;
        QList<int> monthtemp;
        QList<int> daytemp;

        QPixmap imap(1,40);
        imap.fill(Qt::transparent);
        QIcon icon(imap);

        for(int i=0;i<waveLogNameList.length();i++)
        {
            long long waveLogNameTolanglang=waveLogNameList[i];

            int year=waveLogNameTolanglang/10000000000000;
            int month=(waveLogNameTolanglang/100000000000)%100;
            int day=(waveLogNameTolanglang/1000000000)%100;

            bool ishere=false;


            for(int ii=0;ii<yeartemp.length();ii++)
            {
                if(yeartemp[ii]==year)
                {
                   ishere=true;
                }
            }

            if(!ishere)
            {
                yeartemp.append(year);
            }

            ishere=false;

            for(int ii=0;ii<monthtemp.length();ii++)
            {
                if(monthtemp[ii]==month)
                {
                   ishere=true;
                }
            }

            if(!ishere)
            {
                monthtemp.append(month);
            }

            ishere=false;

            for(int ii=0;ii<daytemp.length();ii++)
            {
                if(daytemp[ii]==day)
                {
                   ishere=true;
                }
            }

            if(!ishere)
            {
                daytemp.append(day);
            }

            strFileName = QString("%1").arg(waveLogNameList[i],15,10,QLatin1Char('0'));



            if(getFileType(strFileName)==TYPE_RELAY)
                continue;


            disturbance->m_Model->insertRow(0);
            s = disturbance->m_Model->index(0,1,QModelIndex());



            if(getFileType(strFileName)==TYPE_LOGIC)
                strFileName = "LOGIC"+strFileName;

            disturbance->m_Model->setData(s,strFileName);
        }

        qSort(yeartemp.begin(), yeartemp.end());
        for(int ii=0;ii<yeartemp.length();ii++)
        {
            yearCom->addItem(icon,QString("%1").arg(yeartemp[ii],2,10,QLatin1Char('0')));
            yearCom2->addItem(icon,QString("%1").arg(yeartemp[ii],2,10,QLatin1Char('0')));
        }

        qSort(monthtemp.begin(), monthtemp.end());
        for(int ii=0;ii<monthtemp.length();ii++)
        {
            monthCom->addItem(icon,QString("%1").arg(monthtemp[ii],2,10,QLatin1Char('0')));
            monthCom2->addItem(icon,QString("%1").arg(monthtemp[ii],2,10,QLatin1Char('0')));
        }

        qSort(daytemp.begin(), daytemp.end());
        for(int ii=0;ii<daytemp.length();ii++)
        {
            dayCom->addItem(icon,QString("%1").arg(daytemp[ii],2,10,QLatin1Char('0')));
            dayCom2->addItem(icon,QString("%1").arg(daytemp[ii],2,10,QLatin1Char('0')));
        }


        long long waveLogNameTolanglang=waveLogNameList[0];
        int year=waveLogNameTolanglang/10000000000000;
        int month=(waveLogNameTolanglang/100000000000)%100;
        int day=(waveLogNameTolanglang/1000000000)%100;


        yearCom->setCurrentText(QString("%1").arg(year,2,10,QLatin1Char('0')));
        monthCom->setCurrentText(QString("%1").arg(month,2,10,QLatin1Char('0')));
        dayCom->setCurrentText(QString("%1").arg(day,2,10,QLatin1Char('0')));

        waveLogNameTolanglang=waveLogNameList.last();
        year=waveLogNameTolanglang/10000000000000;
        month=(waveLogNameTolanglang/100000000000)%100;
        day=(waveLogNameTolanglang/1000000000)%100;
        yearCom2->setCurrentText(QString("%1").arg(year,2,10,QLatin1Char('0')));
        monthCom2->setCurrentText(QString("%1").arg(month,2,10,QLatin1Char('0')));
        dayCom2->setCurrentText(QString("%1").arg(day,2,10,QLatin1Char('0')));

        //显示为倒叙，最新收到的显示为1
        int length = disturbance->m_Model->rowCount();
        for(int i = 0 ; i < length ; i++)
        {
            s = disturbance->m_Model->index(i,0,QModelIndex());
            disturbance->m_Model->setData(s,i+1);
            s = disturbance->m_Model->index(i,3,QModelIndex());
            disturbance->m_Model->setData(s,tr("Backup"));
            disturbance->reports->setRowHeight(i,50);
        }
        for(int i = 0 ; i < length ; i++)
        {
            disturbance->m_Model->item(i,3)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        }

        QStringList l;
        QDir dir(QDir::currentPath()+"/config/Wavelog/");
        QStringList nameFilters;
        nameFilters << "*.dat"<< "*.cfg";
        l=dir.entryList(nameFilters,QDir::Files|QDir::Readable, QDir::Name);
        
        for(int i=0;i<l.length();i++)
        {
            bool isInList=false;
            QString checkStr;
            for(int j=0;j<length;j++)
            {
                s = disturbance->m_Model->index(j,1,QModelIndex());
                checkStr=disturbance->reports->model()->data(s).toString();

                if((checkStr+".dat"==l.at(i))||checkStr+".cfg"==l.at(i))
                {
                    isInList=true;
                }
            }


            if(!isInList)
            {
                QFile removedatFile(QDir::currentPath()+"/config/Wavelog/"+l.at(i));
                removedatFile.remove(QDir::currentPath()+"/config/Wavelog/"+l.at(i));
            }

        }

    }

    yearCom->setVisible(true);
    monthCom->setVisible(true);
    dayCom->setVisible(true);

    yearCom2->setVisible(true);
    monthCom2->setVisible(true);
    dayCom2->setVisible(true);

    yearLabel->setVisible(true);
    monthLabel->setVisible(true);
    dayLabel->setVisible(true);

    yearLabel2->setVisible(true);
    monthLabel2->setVisible(true);
    dayLabel2->setVisible(true);

    yearCom->setFocus();

    bloadWaveList=true;
    return true;
}



bool  KeyviaDisturbanceWidget::appendWaveList()
{

    if(bloadWaveListRelay)
        return true;

    yearCom->clear();
    monthCom->clear();
    dayCom->clear();

    yearCom2->clear();
    monthCom2->clear();
    dayCom2->clear();


    QString name =  QDir::currentPath()+"/config/RelayRecordDistList.ind";
    disturbance->m_Model->setRowCount(0);

    QFile file(name);
    if(true == file.open(QIODevice::ReadWrite))
    {

        DWORD dwLen = file.size();
        BYTE indFileData[dwLen];
        memset(indFileData,0,dwLen);
        BYTE *pData =indFileData;

        file.seek(0);
        file.read((char *)indFileData, dwLen);
        file.close();

        WORD wFileCount = MAKEWORD(pData[3],pData[2]);
        WORD wStartIndex = MAKEWORD(pData[5],pData[4]);
        WORD wNextIndex = MAKEWORD(pData[7],pData[6]);
        WORD wOffset = 16;

        char cFileName[32];
        char cFileNameFull[32];

        char cIndex[7];
        memset(cIndex,0,7);
        QString strFileName;
        QString strFileNameFull;


        QModelIndex s;


        if(wStartIndex<=wNextIndex)
        {

            for(int i = wStartIndex; i <= (wNextIndex-wStartIndex); i++)
            {
                if(wOffset+i*32+32>(int)dwLen)
                    break;

                memset(&cFileNameFull,0,32);
                memset(&cFileName,0,32);
                memcpy(cFileNameFull, pData+wOffset+(i+wStartIndex)*32, 32);
                strFileNameFull= QString("%1").arg(cFileNameFull);
                memcpy(cFileName, pData+wOffset+(i+wStartIndex)*32+6, 26);
                strFileName = QString("%1").arg(cFileName);

                if(strFileName=="")
                    continue;
                if(strFileName.toLongLong()!=0)
                {
                  // qDebug()<<wStartIndex<<wNextIndex<<4<<strFileNameFull<<strFileName;

                  waveLogNameList.append(strFileName.toLongLong());

                  waveLogNameListFull.append(strFileNameFull);

                }

            }
        }else
        {
            for(int i = wStartIndex; i <wFileCount; i++)
            {

                if(wOffset+i*32+32>(int)dwLen)
                    break;

                memset(&cFileNameFull,0,32);
                memset(&cFileNameFull,0,32);
                memcpy(cFileNameFull, pData+wOffset+(i)*32, 32);
                strFileNameFull= QString("%1").arg(cFileNameFull);
                memcpy(cFileName, pData+wOffset+i*32+6, 26);

                strFileName = QString("%1").arg(cFileName);

                if(strFileName=="")
                    continue;

                if(strFileName.toLongLong()!=0)
                {

                    //qDebug()<<5<<strFileNameFull<<strFileName;

                  waveLogNameList.append(strFileName.toLongLong());

                  waveLogNameListFull.append(strFileNameFull);
                }

            }


            for(int i = 0; i <=wNextIndex; i++)
            {
                if(wOffset+i*32+32>(int)dwLen)
                    break;
                memset(&cFileNameFull,0,32);
                memset(&cFileName,0,32);
                memcpy(cFileNameFull, pData+wOffset+(i)*32, 32);
                strFileNameFull= QString("%1").arg(cFileNameFull);
                memcpy(cFileName, pData+wOffset+i*32+6, 26);
                strFileName = QString("%1").arg(cFileName);

                if(strFileName=="")
                    continue;
                if(strFileName.toLongLong()!=0)
                {

                   // qDebug()<<6<<strFileNameFull<<strFileName;

                  waveLogNameList.append(strFileName.toLongLong());

                  waveLogNameListFull.append(strFileNameFull);
                }

            }
        }

        if(waveLogNameList.length()==0)
            return false;

        qSort(waveLogNameList.begin(), waveLogNameList.end());

        QList<int> yeartemp;
        QList<int> monthtemp;
        QList<int> daytemp;

        QPixmap imap(1,40);
        imap.fill(Qt::transparent);
        QIcon icon(imap);

        for(int i=0;i<waveLogNameList.length();i++)
        {
            long long waveLogNameTolanglang=waveLogNameList[i];

            int year=waveLogNameTolanglang/10000000000000;
            int month=(waveLogNameTolanglang/100000000000)%100;
            int day=(waveLogNameTolanglang/1000000000)%100;

            bool ishere=false;


            for(int ii=0;ii<yeartemp.length();ii++)
            {
                if(yeartemp[ii]==year)
                {
                   ishere=true;
                }
            }

            if(!ishere)
            {
                yeartemp.append(year);
            }

            ishere=false;

            for(int ii=0;ii<monthtemp.length();ii++)
            {
                if(monthtemp[ii]==month)
                {
                   ishere=true;
                }
            }

            if(!ishere)
            {
                monthtemp.append(month);
            }

            ishere=false;

            for(int ii=0;ii<daytemp.length();ii++)
            {
                if(daytemp[ii]==day)
                {
                   ishere=true;
                }
            }

            if(!ishere)
            {
                daytemp.append(day);
            }

            strFileName = QString("%1").arg(waveLogNameList[i],15,10,QLatin1Char('0'));




            if(getFileType(strFileName)==TYPE_RELAY)
                continue;



            if(getFileType(strFileName)==TYPE_LOGIC)
                strFileName = "LOGIC_"+strFileName;


            disturbance->m_Model->insertRow(0);
            s = disturbance->m_Model->index(0,1,QModelIndex());

            disturbance->m_Model->setData(s,strFileName);
        }

        qSort(yeartemp.begin(), yeartemp.end());
        for(int ii=0;ii<yeartemp.length();ii++)
        {
            yearCom->addItem(icon,QString("%1").arg(yeartemp[ii],2,10,QLatin1Char('0')));
            yearCom2->addItem(icon,QString("%1").arg(yeartemp[ii],2,10,QLatin1Char('0')));
        }

        qSort(monthtemp.begin(), monthtemp.end());
        for(int ii=0;ii<monthtemp.length();ii++)
        {
            monthCom->addItem(icon,QString("%1").arg(monthtemp[ii],2,10,QLatin1Char('0')));
            monthCom2->addItem(icon,QString("%1").arg(monthtemp[ii],2,10,QLatin1Char('0')));
        }

        qSort(daytemp.begin(), daytemp.end());
        for(int ii=0;ii<daytemp.length();ii++)
        {
            dayCom->addItem(icon,QString("%1").arg(daytemp[ii],2,10,QLatin1Char('0')));
            dayCom2->addItem(icon,QString("%1").arg(daytemp[ii],2,10,QLatin1Char('0')));
        }


        long long waveLogNameTolanglang=waveLogNameList[0];
        int year=waveLogNameTolanglang/10000000000000;
        int month=(waveLogNameTolanglang/100000000000)%100;
        int day=(waveLogNameTolanglang/1000000000)%100;


        yearCom->setCurrentText(QString("%1").arg(year,2,10,QLatin1Char('0')));
        monthCom->setCurrentText(QString("%1").arg(month,2,10,QLatin1Char('0')));
        dayCom->setCurrentText(QString("%1").arg(day,2,10,QLatin1Char('0')));

        waveLogNameTolanglang=waveLogNameList.last();
        year=waveLogNameTolanglang/10000000000000;
        month=(waveLogNameTolanglang/100000000000)%100;
        day=(waveLogNameTolanglang/1000000000)%100;
        yearCom2->setCurrentText(QString("%1").arg(year,2,10,QLatin1Char('0')));
        monthCom2->setCurrentText(QString("%1").arg(month,2,10,QLatin1Char('0')));
        dayCom2->setCurrentText(QString("%1").arg(day,2,10,QLatin1Char('0')));

        //显示为倒叙，最新收到的显示为1
        int length = disturbance->m_Model->rowCount();
        for(int i = 0 ; i < length ; i++)
        {
            s = disturbance->m_Model->index(i,0,QModelIndex());
            disturbance->m_Model->setData(s,i+1);
            s = disturbance->m_Model->index(i,3,QModelIndex());
            disturbance->m_Model->setData(s,tr("Backup"));
            disturbance->reports->setRowHeight(i,50);
        }
        for(int i = 0 ; i < length ; i++)
        {
            disturbance->m_Model->item(i,3)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
        }

        QStringList l;
        QDir dir(QDir::currentPath()+"/config/Wavelog/");
        QStringList nameFilters;
        nameFilters << "*.dat"<< "*.cfg";
        l=dir.entryList(nameFilters,QDir::Files|QDir::Readable, QDir::Name);

        for(int i=0;i<l.length();i++)
        {
            bool isInList=false;
            QString checkStr;
            for(int j=0;j<length;j++)
            {
                s = disturbance->m_Model->index(j,1,QModelIndex());
                checkStr=disturbance->reports->model()->data(s).toString();

                if((checkStr+".dat"==l.at(i))||checkStr+".cfg"==l.at(i))
                {
                    isInList=true;
                }
            }


            if(!isInList)
            {
                QFile removedatFile(QDir::currentPath()+"/config/Wavelog/"+l.at(i));
                removedatFile.remove(QDir::currentPath()+"/config/Wavelog/"+l.at(i));
            }

        }

    }

    yearCom->setVisible(true);
    monthCom->setVisible(true);
    dayCom->setVisible(true);

    yearCom2->setVisible(true);
    monthCom2->setVisible(true);
    dayCom2->setVisible(true);

    yearLabel->setVisible(true);
    monthLabel->setVisible(true);
    dayLabel->setVisible(true);

    yearLabel2->setVisible(true);
    monthLabel2->setVisible(true);
    dayLabel2->setVisible(true);

    yearCom->setFocus();

    bloadWaveListRelay=true;
    return true;
}


/*********************************************************************************************
*函数名 : selectTimeAndShowSlot
*函数功能描述 : 根据选择的时间段过滤列表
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
void  KeyviaDisturbanceWidget::selectTimeAndShowSlot()
{
    if(!bloadWaveList)
        return;

    int yearfrom=0;
    int monthfrom=0;
    int dayfrom=0;

    int yearto=0;
    int monthto=0;
    int dayto=0;


    if((yearCom->currentText().toInt()>=0)&&(yearCom->currentText().toInt()<100))
    {
        yearfrom=(yearCom->currentText().toInt());
    }

    if((monthCom->currentText().toInt()>=0)&&(monthCom->currentText().toInt()<13))
    {
        monthfrom=(monthCom->currentText().toInt());
    }
    if((dayCom->currentText().toInt()>=0)&&(dayCom->currentText().toInt()<32))
    {
        dayfrom=(dayCom->currentText().toInt());
    }

    if((yearCom2->currentText().toInt()>=0)&&(yearCom2->currentText().toInt()<100))
    {
        yearto=(yearCom2->currentText().toInt());
    }

    if((monthCom2->currentText().toInt()>=0)&&(monthCom2->currentText().toInt()<13))
    {
        monthto=(monthCom2->currentText().toInt());
    }
    if((dayCom2->currentText().toInt()>=0)&&(dayCom2->currentText().toInt()<32))
    {
        dayto=(dayCom2->currentText().toInt());
    }

    long long datefrom=0,dateto=0;

    datefrom=yearfrom*(long long)10000000000000+monthfrom*(long long)100000000000+(dayfrom)*(long long)1000000000;

    dateto=yearto*(long long)10000000000000+monthto*(long long)100000000000+(dayto+1)*(long long)1000000000;

    if(datefrom==dateto)
    {
        if(datefrom==datepri)
            return;
        else
            datepri=datefrom;
    }


    if(datefrom>dateto)
    {
        long long temp=datefrom;
        datefrom=dateto;
        dateto=temp;
    }

    while(disturbance->m_Model->rowCount()!=0)
    {
        disturbance->m_Model->removeRow(0);
    }


    QModelIndex s;
    for(int ii=0;ii<waveLogNameList.length();ii++)
    {
        if((waveLogNameList[ii]>=datefrom)&&(waveLogNameList[ii]<=dateto))
        {
            QString strFileName;
            strFileName = QString("%1").arg(waveLogNameList[ii],15,10,QLatin1Char('0'));


            if(getFileType(strFileName)==TYPE_RELAY)
                continue;


            disturbance->m_Model->insertRow(0);
            s = disturbance->m_Model->index(0,1,QModelIndex());


            if(getFileType(strFileName)==TYPE_LOGIC)
                strFileName = "LOGIC_"+strFileName;


            disturbance->m_Model->setData(s,strFileName);
        }
    }

    int length = disturbance->m_Model->rowCount();
    for(int i = 0 ; i < length ; i++)
    {
        s = disturbance->m_Model->index(i,0,QModelIndex());
        disturbance->m_Model->setData(s,i+1);
        s = disturbance->m_Model->index(i,3,QModelIndex());
        disturbance->m_Model->setData(s,tr("Backup"));
        disturbance->reports->setRowHeight(i,50);
    }
    for(int i = 0 ; i < length ; i++)
    {
        disturbance->m_Model->item(i,3)->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    }
}
/*********************************************************************************************
*函数名 : waitingForTransmitFinished
*函数功能描述 : 开始传输后，置位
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
void  KeyviaDisturbanceWidget::waitingForTransmitFinished()
{
     b_FinishedTransmit=false;
}
/*********************************************************************************************
*函数名 : TransmitFinished
*函数功能描述 : 结束传输后，置位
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
void  KeyviaDisturbanceWidget::TransmitFinished(bool ok)
{
     b_FinishedTransmit=true;

     if(!ok)
         emit readFileError();
}

/*********************************************************************************************
*函数名 : eventFilter
*函数功能描述 : 处理TAB按键，焦点位置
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
bool KeyviaDisturbanceWidget::eventFilter(QObject *obj, QEvent *event)
{
    if(bFinishLoadWidget)
    {
    if(obj == disturbance->reports)
    {
        if(event->type() == QEvent::FocusIn)
        {
            if(!bshowNoteBox)
               bFocusInTable=true;
        }


        if(event->type() == QEvent::KeyRelease)
        {
            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);

            if(key_event->key() == Qt::Key_Tab)
            {

                if(disturbance->reports->hasFocus())
                {

                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = disturbance->m_Model->index(0,1,QModelIndex());
                        disturbance->reports->setCurrentIndex(s);
                        disturbance->reports->selectRow(disturbance->reports->currentIndex().row());
                        return true;
                    }else
                    {
                        bFocusInTable=false;
                        disturbance->reports->clearSelection();
                        disturbance->pBtnRefresh->setFocus();
                        return true;
                    }
                }

            }
        }

    }
    }

   return QWidget::eventFilter(obj,event);

}
/*********************************************************************************************
*函数名 : keyReleaseEvent
*函数功能描述 : 处理回车按键，当选中备份时，发送备份消息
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
void KeyviaDisturbanceWidget::keyReleaseEvent(QKeyEvent *event)
{

    if(!bFinishLoadWidget)
        return;
   switch (event->key())
   {
   case Qt::Key_ChannelUp:
   case Qt::Key_ChannelDown:
       break;
   case Qt::Key_Tab://数字键盘的Tab键



       break;
   case Qt::Key_Return://数字键盘的Enter键

       if(bshowNoteBox)
       {
        bshowNoteBox=false;
        break;
       }
       else if((disturbance->reports->hasFocus())&&disturbance->isVisible())
       {

           QModelIndex s;
           s=disturbance->reports->selectionModel()->currentIndex();
           if(s.column()==1)
             analysisWavedata(s);
           else if(s.column()==3)
             {

               wavefileName = QString(disturbance->m_Model->item(s.row(),1)->text());


               if(wavefileName.mid(0,6)=="LOGIC_")
                   wavefileName=wavefileName.mid(6,wavefileName.length()-6);


              saveWaveLogToUSBMessage();
             }
       }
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
   case Qt::Key_Stop:
      break;
   case Qt::Key_Open:
       break;

       default:
       break;
   }
   QWidget::keyReleaseEvent(event);
}
void  KeyviaDisturbanceWidget::receiveKeyEvent(input_event ev)
{
    if(ev.type != 1)
        return;
    if(ev.value==0)
    {

    switch(ev.code)
    {
    case KEY_F1:

        break;
    case KEY_F2:

        break;
    case KEY_F3:

        break;
    case KEY_F4:

        break;
    case KEY_STOP:

        break;
    case KEY_OPEN:

        break;


    case KEY_CHANNELUP:

        break;
    case KEY_CHANNELDOWN:

        break;


    case KEY_LEFT:

        break;
    case KEY_RIGHT:

        break;
    case KEY_UP:

        break;
    case KEY_DOWN:

        break;
    case KEY_ENTER:

        break;

    case KEY_FRAMEBACK:

        break;
    case KEY_TAB:

        break;
    default:
        return;
    }
    }
    return;
}

void  KeyviaDisturbanceWidget::TabPressed()
{

}
void  KeyviaDisturbanceWidget::setReportFocus()
{

}
/*********************************************************************************************
*函数名 : checkTimeout
*函数功能描述 : 当传输数据长时间进度不动时，显示超时提示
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
void  KeyviaDisturbanceWidget::checkTimeout()
{

    if(bOnTimerTask)
        return;

    bOnTimerTask=true;


    if(!m_pProcessSaveToUsbBar->isHidden())
    {
        if(m_pProcessSaveToUsbBar->value()<95)
          m_pProcessSaveToUsbBar->setValue(m_pProcessSaveToUsbBar->value()+5);
    }


    if(m_pProcessBar->isHidden())
        return;

    if(timeoutCount>30)
    {
        m_pProcessBar->setHidden(true);
        NoteBox(QString(""),tr("Time Out"),this,QMessageBox::Information);
        return;
    }
    if(m_pProcessBar->value()==preProcessBarValue)
    {
        timeoutCount++;
    }
    else
    {
        timeoutCount=0;
        preProcessBarValue=m_pProcessBar->value();
    }

    bOnTimerTask=false;

}
