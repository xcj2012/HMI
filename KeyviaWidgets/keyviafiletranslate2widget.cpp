#include "keyviafiletranslate2widget.h"

KeyviaFileTranslate2Widget::KeyviaFileTranslate2Widget(QWidget *parent) :
    QWidget(parent)
{

    creatWidget();
    //setupWidget();
    //mytest();

}

void KeyviaFileTranslate2Widget::creatWidget()
{
    initLoadImage();


    QDir mmcblk1p6local("/mnt/mmcblk1p6");

    localPath="/usr/local/";
    if(mmcblk1p6local.exists())
    {
        backupPath="/usr/mmcblk1p7/usr/local/";
    }
    else
    {
        backupPath="/usr/mmcblk1p6/usr/local/";
    }


    m_pChildProcessBar = new QProgressBar;
    m_pChildProcessBar->setRange(0,100);
    m_pChildProcessBar->setMinimum(0);
    m_pChildProcessBar->setMaximum(100);
    m_pChildProcessBar->setValue(0);
    m_pChildProcessBar->setVisible(false);
    m_pChildProcessBar->setGeometry(240,300,150,30);

    m_pParentProcessBar = new QProgressBar;
    m_pParentProcessBar->setRange(0,100);
    m_pParentProcessBar->setMinimum(0);
    m_pParentProcessBar->setMaximum(100);
    m_pParentProcessBar->setValue(0);
    m_pParentProcessBar->setVisible(false);
    m_pParentProcessBar->setGeometry(240,260,150,30);
    progressbarcount=0;
    progressbarcurrent=0;
    Compresslength=0;
    UpdataTreelength=0;




    QPalette paWhite;
    paWhite.setColor(QPalette::Background,QColor(0xf0,0xf0,0xf0));

    QPalette paBack;
    paBack.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B));

    QFont ft;
    ft.setPointSize(15);

    QVBoxLayout *mainVLayout = new QVBoxLayout(this);
    setGeometry(0,0,480,570);
    setLayout(mainVLayout);


    UpdataAndBackup = new QTabWidget(this);
    UpdataAndBackup->setStyleSheet("QTabWidget::tab-bar{border-width:0px;hight:60;margin-left:0; margin-right:120;}\
                                    QTabBar::scroller {\
                                        width:45;\
                                        border:0;\
                                        padding: 0px;}\
                                    ");
    mainVLayout->addWidget(UpdataAndBackup);


    MPUUpdataWidget = new QWidget(this);
    HMIUpdataWidget = new QWidget(this);
    BackUpWidget = new QWidget(this);

    UpdataAndBackup->addTab(MPUUpdataWidget,tr("Mainboard Updata"));
    UpdataAndBackup->addTab(HMIUpdataWidget,tr("HMI Updata"));
    UpdataAndBackup->addTab(BackUpWidget,tr("BackUp"));



    MPUUpdataLayout = new QVBoxLayout();
    MPUUpdataWidget->setLayout(MPUUpdataLayout);
    HMIUpdataLayout = new QVBoxLayout();
    HMIUpdataWidget->setLayout(HMIUpdataLayout);
    BackupLayout = new QVBoxLayout();
    BackUpWidget->setLayout(BackupLayout);

    HMIUpdataLayout->installEventFilter(this);
    MPUUpdataWidget->installEventFilter(this);
    MPUUpdataWidget->setObjectName("MPUUpdata");

    MPUUpdataWidget->setPalette(paWhite);
    MPUUpdataWidget->setAutoFillBackground(true);
    HMIUpdataWidget->setPalette(paWhite);
    HMIUpdataWidget->setAutoFillBackground(true);
    BackUpWidget->setPalette(paWhite);
    BackUpWidget->setAutoFillBackground(true);

    pBtnUSBstatus  = new QPushButton(this);
    pBtnUSBstatus->setStyleSheet("border:2px groove gray;border-radius:10px;padding:2px 4px;");
    pBtnUSBstatus->setFixedSize(QSize(40,40));
    pBtnUSBstatus->setIcon(PixmapImageUSBdown);
    pBtnUSBstatus->setIconSize(QSize(40,40));
    pBtnUSBstatus->setGeometry(415,60,40,40);
    pBtnUSBstatus->setFocusPolicy(Qt::NoFocus);

    initMPUUpdataWidget();
    initHMIUpdataWidget();
    initBackupWidget();






    connect(this,SIGNAL(sendUPDTBCUPMessage(TRXMessage)),
                ((MainWindow*)(pKeyviaMainWindow))->pSendObject, SLOT(sendMessageToService(TRXMessage)));
}
void KeyviaFileTranslate2Widget::initMPUUpdataWidget()
{
    QGroupBox *pMPUUpdataGBox = new QGroupBox(this);
    MPUUpdataLayout->addWidget(pMPUUpdataGBox);
    pMPUUpdataGBox->setTitle(tr("Mainboard Updata"));

    pMPUUpdataGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                  ");//OK
    QHBoxLayout *keyMPUUpdataHLayout = new QHBoxLayout();
    QVBoxLayout *keyMPUUpdataVLayout = new QVBoxLayout();
    keyMPUUpdataVLayout->addLayout(keyMPUUpdataHLayout);
    pMPUUpdataGBox->setLayout(keyMPUUpdataVLayout);
    keyMPUUpdataHLayout->setContentsMargins(0,0,0,0);

    QPushButton *pBtnMPUUpdata  = new QPushButton(MPUUpdataWidget);
    pBtnMPUUpdata->setText(tr("Start"));
    pBtnMPUUpdata->setFixedWidth(100);
    keyMPUUpdataHLayout->addStretch();
    keyMPUUpdataHLayout->addSpacing(20);
    keyMPUUpdataHLayout->addWidget(pBtnMPUUpdata);
    keyMPUUpdataHLayout->addSpacing(20);
    keyMPUUpdataHLayout->addStretch();

    QLabel *MPUUpdataInfoLabel = new QLabel(this);
    MPUUpdataInfoLabel->setWordWrap(true);
    keyMPUUpdataHLayout->addStretch();
    keyMPUUpdataHLayout->addWidget(MPUUpdataInfoLabel);
    keyMPUUpdataHLayout->addStretch();
    keyMPUUpdataHLayout->addSpacing(40);
    MPUUpdataInfoLabel->setText(tr("Step 1:Select file\nStep 2:Click \"Start\""));


    QComboBox *MPUUpdatacomBox = new QComboBox(MPUUpdataWidget);
    MPUUpdatacomBox->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    MPUUpdatacomBox->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 50px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 30px;"
                               "}");
    MPUUpdatacomBox->setFixedHeight(30);

    MPUUpdatacomBox->addItem(icon,tr("All Files"));
    MPUUpdatacomBox->addItem(icon,".os");
    MPUUpdatacomBox->addItem(icon,".DAR .bin");
    MPUUpdatacomBox->addItem(icon,".plc");
    MPUUpdatacomBox->addItem(icon,".DBbhs .bhs");
    MPUUpdatacomBox->addItem(icon,".ccd .cid");
    MPUUpdatacomBox->addItem(icon,".xml .ini .txt");

    connect(MPUUpdatacomBox,SIGNAL(currentTextChanged(QString)),this,SLOT(selectMPUUpdataFileType(QString)));


    QLabel *MPUUpdataTypePre = new QLabel;
    MPUUpdataTypePre->setText(tr("File type filter:"));
    QLabel *MPUUpdataFileNamePre = new QLabel;
    MPUUpdataFileNamePre->setText(tr("File Selected:"));
    MPUUpdataName = new QLabel;
    MPUUpdataName->setText(tr("NULL"));

    QHBoxLayout *MPUUpdataTypeHLayout = new QHBoxLayout();
    MPUUpdataTypeHLayout->addSpacing(30);
    MPUUpdataTypeHLayout->addWidget(MPUUpdataTypePre);
    MPUUpdataTypeHLayout->addSpacing(5);
    MPUUpdataTypeHLayout->addWidget(MPUUpdatacomBox);
    MPUUpdataTypeHLayout->addStretch();

    QHBoxLayout *MPUUpdataFileNameHLayout = new QHBoxLayout();
    MPUUpdataFileNameHLayout->addSpacing(30);
    MPUUpdataFileNameHLayout->addWidget(MPUUpdataFileNamePre);
    MPUUpdataFileNameHLayout->addSpacing(5);
    MPUUpdataFileNameHLayout->addWidget(MPUUpdataName);
    MPUUpdataFileNameHLayout->addStretch();

    pNumWidget->showforwardback();
    keyMPUUpdataVLayout->addSpacing(10);
    keyMPUUpdataVLayout->addLayout(MPUUpdataTypeHLayout);
    keyMPUUpdataVLayout->addLayout(MPUUpdataFileNameHLayout);


    MPUFileListModel = new KeyviaCenterModel(this);
    MPUFileListGroupTableWidget=new KeyviaTableView;
    MPUFileListGroupTableWidget->setModel(MPUFileListModel);
    MPUUpdataLayout->addWidget(MPUFileListGroupTableWidget);
    QStringList headers;
    headers<<tr("No.")<<tr("Files in USB Disk");
    MPUFileListModel->setColumnCount(2);
    MPUFileListModel->setRowCount(0);
    MPUFileListModel->setHorizontalHeaderLabels(headers);
    MPUFileListGroupTableWidget->setColumnWidth(0,50);


    //MPUFileListGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    MPUFileListGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    MPUFileListGroupTableWidget->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    MPUFileListGroupTableWidget->verticalHeader()->setHidden(true);
    //增宽滑动条的宽度
    MPUFileListGroupTableWidget->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    MPUFileListGroupTableWidget->horizontalHeader()->setStretchLastSection(true);
    //BackUpFileListGroupTableWidget->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);

    connect(MPUFileListGroupTableWidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(selectMPUUpdataFileList(QModelIndex,QModelIndex)));

//    setTabOrder(UpdataAndBackup,pBtnMPUUpdata);
//    setTabOrder(pBtnMPUUpdata,MPUUpdatacomBox);
//    setTabOrder(MPUUpdatacomBox,MPUFileListGroupTableWidget);
//    setTabOrder(MPUFileListGroupTableWidget,UpdataAndBackup);

    QModelIndex s;
    QString str;
    str="test.os";
    MPUFileListModel->insertRow(0);
    s = MPUFileListModel->index(0,0,QModelIndex());
    MPUFileListModel->setData(s,1);
    s = MPUFileListModel->index(0,1,QModelIndex());
    MPUFileListModel->setData(s,str);
    MPUFileListGroupTableWidget->setRowHeight(0,50);

    str="test2.bin";
    MPUFileListModel->insertRow(1);
    s = MPUFileListModel->index(1,0,QModelIndex());
    MPUFileListModel->setData(s,2);
    s = MPUFileListModel->index(1,1,QModelIndex());
    MPUFileListModel->setData(s,str);
    MPUFileListGroupTableWidget->setRowHeight(1,50);
    str="test3";
    MPUFileListModel->insertRow(2);
    s = MPUFileListModel->index(2,0,QModelIndex());
    MPUFileListModel->setData(s,3);
    s = MPUFileListModel->index(2,1,QModelIndex());
    MPUFileListModel->setData(s,str);
    MPUFileListGroupTableWidget->setRowHeight(2,50);

    MPUFileListModel->item(0,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
    MPUFileListModel->item(1,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
    MPUFileListModel->item(2,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

}

void KeyviaFileTranslate2Widget::initHMIUpdataWidget()
{
    QGroupBox *pHMIUpdataGBox = new QGroupBox(this);
    HMIUpdataLayout->addWidget(pHMIUpdataGBox);
    pHMIUpdataGBox->setTitle(tr("Mainboard Updata"));

    pHMIUpdataGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                  ");//OK
    QHBoxLayout *keyHMIUpdataHLayout = new QHBoxLayout();
    QVBoxLayout *keyHMIUpdataVLayout = new QVBoxLayout();
    keyHMIUpdataVLayout->addLayout(keyHMIUpdataHLayout);
    pHMIUpdataGBox->setLayout(keyHMIUpdataVLayout);
    keyHMIUpdataHLayout->setContentsMargins(0,0,0,0);

    QPushButton *pBtnHMIUpdata  = new QPushButton(MPUUpdataWidget);
    pBtnHMIUpdata->setText(tr("Start"));
    pBtnHMIUpdata->setFixedWidth(100);
    keyHMIUpdataHLayout->addStretch();
    keyHMIUpdataHLayout->addSpacing(20);
    keyHMIUpdataHLayout->addWidget(pBtnHMIUpdata);
    keyHMIUpdataHLayout->addSpacing(20);
    keyHMIUpdataHLayout->addStretch();

    QLabel *HMIUpdataInfoLabel = new QLabel(this);
    HMIUpdataInfoLabel->setWordWrap(true);
    keyHMIUpdataHLayout->addStretch();
    keyHMIUpdataHLayout->addWidget(HMIUpdataInfoLabel);
    keyHMIUpdataHLayout->addStretch();
    keyHMIUpdataHLayout->addSpacing(40);
    HMIUpdataInfoLabel->setText(tr("Step 1:Select file\nStep 2:Click \"Start\""));

    QLabel *HMIUpdataFileNamePre = new QLabel;
    HMIUpdataFileNamePre->setText(tr("File Selected:"));
    HMIUpdataName = new QLabel;
    HMIUpdataName->setText(tr("NULL"));


    QHBoxLayout *HMIUpdataFileNameHLayout = new QHBoxLayout();
    HMIUpdataFileNameHLayout->addSpacing(30);
    HMIUpdataFileNameHLayout->addWidget(HMIUpdataFileNamePre);
    HMIUpdataFileNameHLayout->addSpacing(5);
    HMIUpdataFileNameHLayout->addWidget(HMIUpdataName);
    HMIUpdataFileNameHLayout->addStretch();

    pNumWidget->showforwardback();
    keyHMIUpdataVLayout->addSpacing(10);
    keyHMIUpdataVLayout->addLayout(HMIUpdataFileNameHLayout);


    HMIFileListModel = new KeyviaCenterModel(this);
    HMIFileListGroupTableWidget=new KeyviaTableView;
    HMIFileListGroupTableWidget->setModel(HMIFileListModel);
    HMIUpdataLayout->addWidget(HMIFileListGroupTableWidget);
    QStringList headers;
    headers<<tr("No.")<<tr("Files in USB Disk");
    HMIFileListModel->setColumnCount(2);
    HMIFileListModel->setRowCount(0);
    HMIFileListModel->setHorizontalHeaderLabels(headers);
    HMIFileListGroupTableWidget->setColumnWidth(0,50);

    HMIFileListGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    HMIFileListGroupTableWidget->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    HMIFileListGroupTableWidget->verticalHeader()->setHidden(true);
    //增宽滑动条的宽度
    HMIFileListGroupTableWidget->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    HMIFileListGroupTableWidget->horizontalHeader()->setStretchLastSection(true);
    //BackUpFileListGroupTableWidget->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);

    connect(HMIFileListGroupTableWidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(selectHMIUpdataFileList(QModelIndex,QModelIndex)));

    QModelIndex s;
    QString str;
    str="test.os";
    HMIFileListModel->insertRow(0);
    s = HMIFileListModel->index(0,0,QModelIndex());
    HMIFileListModel->setData(s,1);
    s = HMIFileListModel->index(0,1,QModelIndex());
    HMIFileListModel->setData(s,str);
    HMIFileListGroupTableWidget->setRowHeight(0,50);

    str="test2.bin";
    HMIFileListModel->insertRow(1);
    s = HMIFileListModel->index(1,0,QModelIndex());
    HMIFileListModel->setData(s,2);
    s = HMIFileListModel->index(1,1,QModelIndex());
    HMIFileListModel->setData(s,str);
    HMIFileListGroupTableWidget->setRowHeight(1,50);
    str="test3";
    HMIFileListModel->insertRow(2);
    s = HMIFileListModel->index(2,0,QModelIndex());
    HMIFileListModel->setData(s,3);
    s = HMIFileListModel->index(2,1,QModelIndex());
    HMIFileListModel->setData(s,str);
    HMIFileListGroupTableWidget->setRowHeight(2,50);

    HMIFileListModel->item(0,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
    HMIFileListModel->item(1,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
    HMIFileListModel->item(2,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

}

void KeyviaFileTranslate2Widget::initBackupWidget()
{

    QGroupBox *pBackUpGBox = new QGroupBox(this);
    BackupLayout->addWidget(pBackUpGBox);
    pBackUpGBox->setTitle(tr("BackUp"));

    pBackUpGBox->setStyleSheet("QGroupBox::title{subcontrol-origin: margin;subcontrol-position: top center;left:0px;top:0;margin-left: 0px;padding:0 1px;} \
                                 QGroupBox{ subcontrol-origin: margin;margin-top:10 ;top:20 ;border:2px groove gray;border-radius:10px;padding:2px 4px;} \
                                  ");//OK
    QHBoxLayout *keyBackUpHLayout = new QHBoxLayout();
    QVBoxLayout *keyBackUpVLayout = new QVBoxLayout();
    keyBackUpVLayout->addLayout(keyBackUpHLayout);
    pBackUpGBox->setLayout(keyBackUpVLayout);
    keyBackUpHLayout->setContentsMargins(0,0,0,0);

    QPushButton *pBtnBackUp  = new QPushButton(BackUpWidget);
    pBtnBackUp->setText(tr("Start"));
    pBtnBackUp->setFixedWidth(100);
    keyBackUpHLayout->addStretch();
    keyBackUpHLayout->addSpacing(20);
    keyBackUpHLayout->addWidget(pBtnBackUp);
    keyBackUpHLayout->addSpacing(20);
    keyBackUpHLayout->addStretch();

    QLabel *BackUpInfoLabel = new QLabel(this);
    BackUpInfoLabel->setWordWrap(true);
    keyBackUpHLayout->addStretch();
    keyBackUpHLayout->addWidget(BackUpInfoLabel);
    keyBackUpHLayout->addStretch();
    keyBackUpHLayout->addSpacing(40);
    BackUpInfoLabel->setText(tr("Please click \"Start\" to backup main os to USB,The file will be overwritten if it has the same name."));

    KeyviaDoubleSpinBox *pLineEditBackUpNameEditor = new KeyviaDoubleSpinBox(this);
    ptrLineEditBackUpNameEditor=(int)pLineEditBackUpNameEditor;

    pLineEditBackUpNameEditor->setObjectName("Doublespinbox");

    if(Screentype)
      pLineEditBackUpNameEditor->setButtonSymbols(QAbstractSpinBox::NoButtons);

    pLineEditBackUpNameEditor->setFixedWidth(160);
    pLineEditBackUpNameEditor->adjustSize();
    pLineEditBackUpNameEditor->setDecimals(0);
    pLineEditBackUpNameEditor->setRange(0,99999999999999999);
    pLineEditBackUpNameEditor->installEventFilter((MainWindow *)pKeyviaMainWindow);
    QString strname;
    QDateTime time = QDateTime::currentDateTime();
    strname=time.toString("yyyyMMddhhmmss");
    pLineEditBackUpNameEditor->setValue(strname.toDouble());

    connect(pLineEditBackUpNameEditor,SIGNAL(valueChanged(QString)),(MainWindow *)pKeyviaMainWindow,SLOT(SpinBoxvalueChanged(QString)));
    connect(pLineEditBackUpNameEditor,SIGNAL(editingFinished()),(MainWindow *)pKeyviaMainWindow,SLOT(SpinBoxeditingFinished()));


    QLabel *pLineEditBackUpNamePre = new QLabel;
    pLineEditBackUpNamePre->setText(tr("BackUp file Name:"));
    QLabel *pLineEditBackUpNameSuffix = new QLabel;
    pLineEditBackUpNameSuffix->setText(tr(".os"));

    QHBoxLayout *BackUpNameEditHLayout = new QHBoxLayout();

    BackUpNameEditHLayout->addSpacing(20);
    BackUpNameEditHLayout->addWidget(pLineEditBackUpNamePre);
    BackUpNameEditHLayout->addSpacing(5);
    BackUpNameEditHLayout->addWidget(pLineEditBackUpNameEditor);
    BackUpNameEditHLayout->addWidget(pLineEditBackUpNameSuffix);

    pNumWidget->showforwardback();

    keyBackUpVLayout->addSpacing(10);
    keyBackUpVLayout->addLayout(BackUpNameEditHLayout);


    BackUpFileListModel = new KeyviaCenterModel(this);
    BackUpFileListGroupTableWidget=new KeyviaTableView;
    BackUpFileListGroupTableWidget->setModel(BackUpFileListModel);
    BackupLayout->addWidget(BackUpFileListGroupTableWidget);
    QStringList headers;
    headers<<tr("No.")<<tr("OS Files in USB Disk");
    BackUpFileListModel->setColumnCount(2);
    BackUpFileListModel->setRowCount(0);
    BackUpFileListModel->setHorizontalHeaderLabels(headers);
    BackUpFileListGroupTableWidget->setColumnWidth(0,50);
    BackUpFileListGroupTableWidget->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    BackUpFileListGroupTableWidget->setSelectionMode(QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    BackUpFileListGroupTableWidget->verticalHeader()->setHidden(true);
    //增宽滑动条的宽度
    BackUpFileListGroupTableWidget->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                                "width: 30px;"
                                                "}");
    BackUpFileListGroupTableWidget->horizontalHeader()->setStretchLastSection(true);
    //BackUpFileListGroupTableWidget->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);

    connect(BackUpFileListGroupTableWidget->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),this,SLOT(selectBackupFileList(QModelIndex,QModelIndex)));

    QModelIndex s;
    QString str;
    str="2019.os";
    BackUpFileListModel->insertRow(0);
    s = BackUpFileListModel->index(0,0,QModelIndex());
    BackUpFileListModel->setData(s,1);
    s = BackUpFileListModel->index(0,1,QModelIndex());
    BackUpFileListModel->setData(s,str);

    str="2018a.os";
    BackUpFileListModel->insertRow(1);
    s = BackUpFileListModel->index(1,0,QModelIndex());
    BackUpFileListModel->setData(s,1);
    s = BackUpFileListModel->index(1,1,QModelIndex());
    BackUpFileListModel->setData(s,str);
}

void KeyviaFileTranslate2Widget::selectMPUUpdataFileType(QString types)
{
    qDebug()<<types;

}
void KeyviaFileTranslate2Widget::selectMPUUpdataFileList(QModelIndex scurrent,QModelIndex spre)
{

    QModelIndex s2;
    s2=MPUFileListModel->index(scurrent.row(),1,QModelIndex());
    QString str=s2.data().toString();
    int dotcut;
    dotcut=str.indexOf(".");

    MPUUpdataName->setText(str);

    qDebug()<<str.left(dotcut)<<str.right(dotcut-1)<<spre.row()<<scurrent.row();
}

void KeyviaFileTranslate2Widget::selectHMIUpdataFileList(QModelIndex scurrent,QModelIndex spre)
{

    QModelIndex s2;
    s2=HMIFileListModel->index(scurrent.row(),1,QModelIndex());
    QString str=s2.data().toString();
    int dotcut;
    dotcut=str.indexOf(".");

    HMIUpdataName->setText(str);

}

void KeyviaFileTranslate2Widget::selectBackupFileList(QModelIndex scurrent,QModelIndex spre)
{

    QModelIndex s2;
    s2=BackUpFileListModel->index(spre.row(),1,QModelIndex());
    QString str=s2.data().toString();
    int dotcut;
    dotcut=str.indexOf(".");

    if(0!=str.left(dotcut).toDouble())
    {
      ((KeyviaDoubleSpinBox *)ptrLineEditBackUpNameEditor)->setValue(str.left(dotcut).toDouble());
    }
    else
    {
        qDebug()<<"1111111";
    }

}

void KeyviaFileTranslate2Widget::initLoadImage()
{
    QString pathImageUSBup;
    QString pathImageUSBdown;
    if(iColorStyle==1)
    {
        pathImageUSBup = QDir::currentPath() + PNG_RELATIVE_PATH +QString("USBgreen.png");
        pathImageUSBdown = QDir::currentPath() + PNG_RELATIVE_PATH +QString("USBgray.png");
    }
    else
    {
        pathImageUSBup = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("USBgreen.png");
        pathImageUSBdown = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("USBgray.png");
    }

    if(ImageUSBup.load(pathImageUSBup))
    {
        //KeyviaDebug() << "loading";
#ifdef KF_BGR_COLOR
        PixmapImageUSBup=QPixmap::fromImage(ImageUSBup.rgbSwapped());
#else
        PixmapImageUSBup.fromImage(ImageUSBup.);
#endif
    }

    if(ImageUSBdown.load(pathImageUSBdown))
    {
        //KeyviaDebug() << "loading";
#ifdef KF_BGR_COLOR
        PixmapImageUSBdown=QPixmap::fromImage(ImageUSBdown.rgbSwapped());
#else
        PixmapImageUSBdown.fromImage(ImageUSBdown);
#endif
    }

}

void KeyviaFileTranslate2Widget::setUsbUp()
{
    pBtnUSBstatus->setIcon(PixmapImageUSBup);
}

void KeyviaFileTranslate2Widget::setUsbDown()
{
    pBtnUSBstatus->setIcon(PixmapImageUSBdown);
}

void KeyviaFileTranslate2Widget::sendOnykeyBackupMessage()
{
    TRXMessage message;
    char fileName[32]="Main.os";
    message.type = 0;
    message.id = ID_OnekeybackuptoUSB;
    message.data[0]=3;
    message.data[1]=0;
    message.data.resize(34);

    memcpy(message.data.data()+2, fileName, 32);

    emit sendUPDTBCUPMessage(message);

}
void KeyviaFileTranslate2Widget::sendSaveWaveLogToUSBMessage()
{
    TRXMessage message;
    char fileName[32]="a.log";
    message.type = 0;
    message.id = ID_SaveWaveLogToUSB;
    message.data[0]=3;
    message.data[1]=0;
    message.data.resize(34);
    memcpy(message.data.data()+2, fileName, 32);
    emit sendUPDTBCUPMessage(message);
}

bool KeyviaFileTranslate2Widget::creatLocalCheckFile()
{
    // delete LocalTree if exists
    QFile LocalTree("/usr/updata/LocalTree");
    if(LocalTree.exists())
    {
        LocalTree.remove();
    }

    //get number of all folder for ProgressBar
    if(FindFile(localPath)==-1)
    {
        return false;
    }

    m_pParentProcessBar->setRange(0,8);
    m_pParentProcessBar->setMinimum(0);
    m_pParentProcessBar->setMaximum(8);
    m_pParentProcessBar->setValue(1);
    m_pParentProcessBar->setVisible(true);

    m_pChildProcessBar->setRange(0,progressbarcount);
    m_pChildProcessBar->setMinimum(0);
    m_pChildProcessBar->setMaximum(progressbarcount);
    m_pChildProcessBar->setVisible(true);

    // init ProgressBar
    m_pParentProcessBar->setValue(1);

    bHaveDCP3File=false;

    // 1~sync working partation to backup partation ,2~creat LocalTree
    if(syncFile(localPath)==-1)
    {
        return false;
    }
    // Select files to upgrade
    m_pParentProcessBar->setValue(2);

    if(!releaseUpdatatreecomefromMPU())
    {
        return  false;
    }
    m_pParentProcessBar->setValue(3);
    if(!processCompressFile())
    {
        return false;
    }

    m_pParentProcessBar->setValue(4);
    if(!checkHMIUpgradeFiles())
    {
        return false;
    }
    m_pParentProcessBar->setValue(5);
    if(!getIncrementalFileList())
    {
        return false;
    }

    m_pParentProcessBar->setValue(6);
    if(!updataHMIFiles())
    {
        return  false;
    }
    m_pParentProcessBar->setValue(7);

    progressbarcurrent=0;
    m_pChildProcessBar->setRange(0,progressbarcount);
    m_pChildProcessBar->setMinimum(0);
    m_pChildProcessBar->setMaximum(progressbarcount);
    m_pChildProcessBar->setVisible(true);

    if(syncFile(localPath)==-1)
    {
        return false;
    }


    m_pParentProcessBar->setValue(8);
    m_pChildProcessBar->setVisible(false);
    m_pParentProcessBar->setVisible(false);

    if(bHaveDCP3File)
    {
        QFile runsh("/usr/updata/updcp3.sh");
        if(!runsh.exists())
            runsh.rename("/usr/updata/updcp3.sh");
        else
        {
            runsh.remove();
            runsh.rename("/usr/updata/updcp3.sh");
        }

        runsh.open(QIODevice::Append);

        QString shfile = QString("killall -9 ")+'"'+QString("qtTiny.sh")+'"'+QString("\n");
        runsh.write(shfile.toLatin1());
        shfile = QString("killall -9 ")+'"'+QString("dcp3")+'"'+QString("\n");
        runsh.write(shfile.toLatin1());
        shfile = QString("cp -p /usr/updata/tartempfolder/dcp3 /usr/local/dcp3\n");
        runsh.write(shfile.toLatin1());
        shfile = QString("cp -p /usr/updata/tartempfolder/dcp3 ")+backupPath+QString("/dcp3\n");
        runsh.write(shfile.toLatin1());
        shfile = QString("cd /usr/local/\n");
        runsh.write(shfile.toLatin1());
        shfile = QString("./qtTiny.sh &\n");
        runsh.write(shfile.toLatin1());
        runsh.close();

        QString runUpdata = QString("chmod 777 /usr/updata/updcp3.sh");

        QTime delayTime = QTime::currentTime().addMSecs(1000);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 900);
        }

        QProcess::startDetached(runUpdata);

        runUpdata = QString("sh /usr/updata/updcp3.sh");
        QProcess::startDetached(runUpdata);

    }

    return true;
}

int KeyviaFileTranslate2Widget::FindFile(const QString& filePath)
{
    QDir dir(filePath);
        if (!dir.exists())
        {
            return -1;
        }
        dir.setFilter(QDir::Dirs|QDir::Files|QDir::NoDotAndDotDot);
        dir.setSorting(QDir::DirsFirst);
        QFileInfoList list = dir.entryInfoList();
        if(list.size()< 1 )
        {
            return -1;
        }
        int i=0;
        do{
            QFileInfo fileInfo = list.at(i);
            bool bisDir = fileInfo.isDir();
            if(bisDir)
            {
                progressbarcount++;
                FindFile(fileInfo.filePath());
            }
            i++;
        }while(i < list.size());

}




int KeyviaFileTranslate2Widget::syncFile(const QString& filePath)
{

    QDir dir(filePath);
    if (!dir.exists()) {
        return -1;
    }
    dir.setFilter(QDir::Dirs|QDir::Files|QDir::NoDotAndDotDot);
    dir.setSorting(QDir::DirsFirst);
    QFileInfoList list = dir.entryInfoList();
    if(list.size()< 1 ) {
        return -1;
    }
    int i=0;
    do{
        QFileInfo fileInfo = list.at(i);
        bool bisDir = fileInfo.isDir();
        if(bisDir) {
            syncFile(fileInfo.filePath());
        }
        else{
            QStringList currentFilelist;
            currentFilelist=fileInfo.filePath().split("/local/");

            QString fileSuffixInfo=fileInfo.suffix();
            //KeyviaDebug()<<fileSuffixInfo;

            if(fileSuffixInfo!="back")
            {
                QString synSrcPath=fileInfo.filePath();
                QString synDstPath=backupPath+currentFilelist[1];
                QFile synSrc(synSrcPath);
                QFile synDst(synDstPath);
                // case : file is not exists
                if(!synDst.exists())
                {
                    QStringList templist;
                    QString     tempname=fileInfo.fileName();
                    templist=synDstPath.split(tempname);

                    QDir tempDir(templist[0]);

                    if(!tempDir.exists())
                    {
                        tempDir.mkpath(templist[0]);
                    }

                    if(!QFile::copy(synSrcPath, synDstPath))
                    {
                        QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Sync When copy File "+synDstPath+" err !", QMessageBox::Ok);
                        if(messageb.exec() == QMessageBox::Ok)
                        {
                            return false;
                        }
                        return false;
                    }
                }
                //case : file is exists
                //get md5
                synSrc.open(QIODevice::ReadOnly);
                synDst.open(QIODevice::ReadOnly);
                QByteArray baSrc = QCryptographicHash::hash(synSrc.readAll(), QCryptographicHash::Md5);
                QByteArray baDst = QCryptographicHash::hash(synDst.readAll(), QCryptographicHash::Md5);
                synSrc.close();
                synDst.close();

                QString SrcMD5=baSrc.toHex().constData();
                QString DstMD5=baDst.toHex().constData();

                QString MD5ofLocalFilepath;

                MD5ofLocalFilepath=SrcMD5+"\t/usr/updata/file/"+currentFilelist[1]+"\n";

                QFile LocalTree("/usr/updata/LocalTree");

                LocalTree.open(QIODevice::Append);

                LocalTree.write(MD5ofLocalFilepath.toLatin1());

                LocalTree.close();

                //check srcfile and dst file
                if(SrcMD5!=DstMD5)
                {
                    QString synDstBackPath=synDstPath+".back";
                    QFile synDstBack(synDstBackPath);

                    if(synDstBack.exists())
                    {
                        synDstBack.remove();
                    }

                    synDst.rename(synDstPath,synDstBackPath);
                    if(!QFile::copy(synSrcPath, synDstPath))
                    {
                        QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Sync When copy File "+synDstPath+" err !", QMessageBox::Ok);
                        if(messageb.exec() == QMessageBox::Ok)
                        {
                            return false;
                        }
                        return false;
                    }

                    synSrc.open(QIODevice::ReadOnly);
                    synDst.open(QIODevice::ReadOnly);
                    QByteArray ba2Src = QCryptographicHash::hash(synSrc.readAll(), QCryptographicHash::Md5);
                    QByteArray ba2Dst = QCryptographicHash::hash(synDst.readAll(), QCryptographicHash::Md5);
                    synSrc.close();
                    synDst.close();

                    QString Src2MD5=ba2Src.toHex().constData();
                    QString Dst2MD5=ba2Dst.toHex().constData();
                    if(Src2MD5!=Dst2MD5)
                    {
                        QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Sync When check File "+synDstPath+" check err !", QMessageBox::Ok);
                        if(messageb.exec() == QMessageBox::Ok)
                        {
                            return false;
                        }
                        return false;
                    }
                }
            }
        }
        i++;

        QTime delayTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }

    } while(i < list.size());

    progressbarcurrent++;
   // KeyviaDebug()<<progressbarcurrent;
    m_pChildProcessBar->setVisible(true);
    m_pChildProcessBar->setValue(progressbarcurrent);

}

bool KeyviaFileTranslate2Widget::releaseUpdatatreecomefromMPU()
{

    QFile CompressUpdataFile("/usr/updata/CompressFile");
    QFile UpdatatreeTempfile("/usr/updata/UpdatatreeTemp");
    QFile CompressMapTempfile("/usr/updata/CompressMapFileTemp");
    QFileInfo CompressUpdataFileInfo("/usr/updata/CompressFile");

    if(!CompressUpdataFileInfo.isFile())
    {
        QMessageBox messagea(QMessageBox::NoIcon, "Warning", "File is not exist !", QMessageBox::Ok);
        if(messagea.exec() == QMessageBox::Ok)
        {
            return false;
        }
    }

        CompressUpdataFile.open(QIODevice::ReadOnly);


        char UpdataTreelengthChar[16];
        char CompresslengthChar[16];

        int length=0;
        //get CompressMaplength and UpdataTreelength
        length=CompressUpdataFile.read(CompresslengthChar,16);
        CompressUpdataFile.seek(16);
        length=CompressUpdataFile.read(UpdataTreelengthChar,16);

        for (int i=0;i<15;i++)
        {
            if((CompresslengthChar[i]>47)&&(CompresslengthChar[i]<58))
            {
                Compresslength+=pow(10,14-i)*(CompresslengthChar[i]-48);
            }
        }
        for (int i=0;i<15;i++)
        {
            if((UpdataTreelengthChar[i]>47)&&(UpdataTreelengthChar[i]<58))
            {
                UpdataTreelength+=pow(10,14-i)*(UpdataTreelengthChar[i]-48);
            }
        }

        //write UpdatatreeTempfile and CompressMapTempfile to emmc
        UpdatatreeTempfile.open(QIODevice::WriteOnly);
        CompressMapTempfile.open(QIODevice::WriteOnly);

        CompressUpdataFile.seek(32);

        CompressMapTempfile.write(CompressUpdataFile.read(Compresslength));
        CompressUpdataFile.seek(32+Compresslength);
        UpdatatreeTempfile.write(CompressUpdataFile.read(UpdataTreelength));

        UpdatatreeTempfile.close();
        CompressMapTempfile.close();

}


bool KeyviaFileTranslate2Widget::getIncrementalFileList()
{
    QFile DstFileList("/usr/updata/UpdataTree");
    QFile SrcFileList("/usr/updata/UpdatatreeTemp");
    QFile comparedFileList("/usr/updata/LocalTree");

    QStringList SrcFileListTemp;
    QStringList comparedFileListTemp;



    int SrcCount=0,DstCount=0;

    if(DstFileList.exists())
    {
        DstFileList.remove();
        DstFileList.setFileName("/usr/updata/UpdataTree");
    }
    else
    {
        DstFileList.setFileName("/usr/updata/UpdataTree");
    }
    if(!SrcFileList.exists())
        return false;
    if(!comparedFileList.exists())
        return false;

    if(SrcFileList.isOpen())
        SrcFileList.close();

    if(comparedFileList.isOpen())
        comparedFileList.close();
    SrcFileList.open(QIODevice::ReadOnly);
    comparedFileList.open(QIODevice::ReadOnly);

    while(!SrcFileList.atEnd())
    {
        SrcFileListTemp.append(SrcFileList.readLine());
        SrcCount++;
    }
    while(!comparedFileList.atEnd())
    {
        comparedFileListTemp.append(comparedFileList.readLine());
        DstCount++;
    }

    SrcFileList.close();
    comparedFileList.close();

    m_pChildProcessBar->setRange(0,SrcCount);
    m_pChildProcessBar->setMaximum(SrcCount);
    m_pChildProcessBar->setVisible(true);

    DstFileList.open(QIODevice::Append);

    for(int i=0;i<SrcCount;i++)
    {
        QString StringSrcTemp = SrcFileListTemp[i];
        QStringList StringSrcListTemp;
        StringSrcListTemp=StringSrcTemp.split("\t");
        QString SrcPath=(StringSrcListTemp[1].split("\n"))[0];
        QTime delayTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }
        m_pChildProcessBar->setValue(i);


        for(int j=0;j<DstCount;j++)
        {
            QString StringDstTemp = comparedFileListTemp[j];
            QStringList StringDstListTemp;
            StringDstListTemp=StringDstTemp.split("\t");
            QString DstPath=(StringDstListTemp[1].split("\n"))[0];

            if(SrcPath==DstPath)
            {

                if(StringSrcListTemp[0]!=StringDstListTemp[0])
                {
                    QString tmp=StringSrcListTemp[0]+"\t"+SrcPath+"\n";
                    DstFileList.write(tmp.toLatin1());
                    //continue;
                }
            }
        }
    }
    DstFileList.close();
    return true;


}


bool KeyviaFileTranslate2Widget::processCompressFile()
{
    QFile CompressUpdataFile("/usr/updata/CompressFile");
    QFile CompressMapTempfile("/usr/updata/CompressMapFileTemp");
    QFileInfo CompressUpdataFileInfo("/usr/updata/CompressFile");

    if(!CompressUpdataFileInfo.isFile())
    {
        QMessageBox messagea(QMessageBox::NoIcon, "Warning", "File is not exist !", QMessageBox::Ok);
        if(messagea.exec() == QMessageBox::Ok)
        {
            return false;
        }
    }


    /**************************************/
    QProcess::startDetached("sync");
    QDir folder("/usr/updata/tartempfolder");

    //clean temp folder
    folder.setFilter(QDir::Files);
    int fileCount = folder.count();
    for (int i = 0; i < fileCount; i++)
    {
        folder.remove(folder[i]);
    }
    folder.rmdir("/usr/updata/tartempfolder");
    folder.mkdir("/usr/updata/tartempfolder");

    CompressUpdataFile.open(QIODevice::ReadOnly);
    CompressUpdataFile.seek(32+Compresslength+UpdataTreelength);
    CompressMapTempfile.open(QIODevice::ReadOnly);


    progressbarcount = folder.count();
    m_pChildProcessBar->setRange(0,progressbarcount); //设置进度条最小值和最大值(取值范围)
    m_pChildProcessBar->setMinimum(0); //设置进度条最小值
    m_pChildProcessBar->setMaximum(progressbarcount); //设置进度条最大值
    m_pChildProcessBar->setVisible(true);

    int i=0;

    while(!CompressMapTempfile.atEnd())
    {
        i++;
        m_pChildProcessBar->setValue(i);

        QStringList StringFileListTemp;
        QString StringTemp =  CompressMapTempfile.readLine();
        QString tarName;
        QString tarNamelengthchar;
        QString uncompressFileName;
        int tarLength=0;



        //split string by '\t' and '\n'
        StringFileListTemp=StringTemp.split("\t");
        tarName="/usr/updata/tartempfolder/"+StringFileListTemp[0]+".tar.gz";
        uncompressFileName="/usr/updata/tartempfolder/"+StringFileListTemp[0];
        tarNamelengthchar=(StringFileListTemp[1].split("\n"))[0];
        int tmplength=tarNamelengthchar.size();

        //convert string length to int length
        for (int i=0;i<tmplength;i++)
        {
            if((tarNamelengthchar[i]>47)&&(tarNamelengthchar[i]<58))
            {
                tarLength+=pow(10,tmplength-1-i)*(tarNamelengthchar[i].toLatin1()-48);
            }
        }


        QFile tarTempFile(tarName);
        tarTempFile.open(QIODevice::WriteOnly);
        // tarTempFile.write(CompressUpdataFile.read(tarLength));
        if(!tarTempFile.write(CompressUpdataFile.read(tarLength)))
        {
            QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Write File "+tarName+" err !", QMessageBox::Ok);
            if(messageb.exec() == QMessageBox::Ok)
            {
                return false;
            }
            return false;
        }
        tarTempFile.close();

        //uncompress file
        QString runUpdata = QString("tar -xzf /usr/updata/tartempfolder/" + StringFileListTemp[0]+".tar.gz" + " -C /usr/updata/tartempfolder/");
        QProcess::startDetached(runUpdata);
        QFile uncompressFile(uncompressFileName);
        // make sure that the file is decompress completely

        int decompresstimes=0;
        while(!uncompressFile.exists())
        {
            QTime delayTime = QTime::currentTime().addMSecs(10);
            while( QTime::currentTime() < delayTime)
            {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 5);
            }
            decompresstimes++;
            if(decompresstimes>10000)
            {
                QMessageBox messagea(QMessageBox::NoIcon, "Warning", "Hash File "+StringFileListTemp[0]+" decompress err !", QMessageBox::Ok);
                if(messagea.exec() == QMessageBox::Ok)
                {
                    return false;
                }
                return false;
            }
        }
        decompresstimes=0;

        while(!uncompressFile.open(QIODevice::ReadWrite))
        {
            //KeyviaDebug()<<"2";
            QTime delayTime = QTime::currentTime().addMSecs(10);
            while( QTime::currentTime() < delayTime)
            {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 5);
            }
            decompresstimes++;
            if(decompresstimes>10000)
            {
                QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Hash File "+StringFileListTemp[0]+" syn err !", QMessageBox::Ok);
                if(messageb.exec() == QMessageBox::Ok)
                {
                    return false;
                }
                return false;
            }
        }
        uncompressFile.close();
        // remove tarfile
        tarTempFile.remove();
    }

    CompressMapTempfile.close();
    CompressUpdataFile.close();
    CompressMapTempfile.remove();

    m_pChildProcessBar->setVisible(false);


}
bool KeyviaFileTranslate2Widget::checkHMIUpgradeFiles()
{

    QDir dir("/usr/updata/tartempfolder/");
    QFileInfoList    fileList;
    QFileInfo        curFile;

    fileList=dir.entryInfoList(QDir::Dirs|QDir::Files |QDir::Readable|QDir::Writable |QDir::Hidden|QDir::NoDotAndDotDot,QDir::Name);
    int fileCount = fileList.size();

    progressbarcount = fileCount;
    m_pChildProcessBar->setRange(0,progressbarcount); //设置进度条最小值和最大值(取值范围)
    m_pChildProcessBar->setMinimum(0); //设置进度条最小值
    m_pChildProcessBar->setMaximum(progressbarcount); //设置进度条最大值
    m_pChildProcessBar->setVisible(true);


    for (int i = 0; i < fileCount; i++)
    {
        m_pChildProcessBar->setValue(i);

        QTime delayTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }

        curFile=fileList[i];
        QString filePathFull=curFile.filePath();
        QString filename=curFile.fileName();
        QFile fileUnderCheck(filePathFull);
        fileUnderCheck.open(QIODevice::ReadOnly);
        QByteArray ba = QCryptographicHash::hash(fileUnderCheck.readAll(), QCryptographicHash::Md5);
        if(filename!=ba.toHex().constData())
        {
            QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Hash File "+filename+" check err !", QMessageBox::Ok);
            if(messageb.exec() == QMessageBox::Ok)
            {
                return false;
            }
            return false;
        }
        else
        {
            KeyviaDebug()<<"check pass"<<filename;
        }
    }

    m_pChildProcessBar->setVisible(false);

    return true;
}
bool KeyviaFileTranslate2Widget::updataHMIFiles()
{
    QFile UpdatatreeTempfile("/usr/updata/UpdataTree");

    UpdatatreeTempfile.open(QIODevice::ReadOnly);

    updatabarccount=0;
    while(!UpdatatreeTempfile.atEnd())
    {
        QString StringTemp = UpdatatreeTempfile.readLine();
        updatabarccount++;
    }
    UpdatatreeTempfile.close();
    UpdatatreeTempfile.open(QIODevice::ReadOnly);

    m_pChildProcessBar->setRange(0,updatabarccount); //设置进度条最小值和最大值(取值范围)
    m_pChildProcessBar->setMinimum(0); //设置进度条最小值
    m_pChildProcessBar->setMaximum(updatabarccount); //设置进度条最大值
    m_pChildProcessBar->setVisible(true);


    int i=0;
    while(!UpdatatreeTempfile.atEnd())
    {
        i++;
        m_pChildProcessBar->setValue(i);
        QTime delayTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }

        QString StringTemp =  UpdatatreeTempfile.readLine();
        QStringList StringFileListTemp=StringTemp.split("\t");
        QString SrcFileName="/usr/updata/tartempfolder/"+StringFileListTemp[0];
        QString DstNameTemp=(StringFileListTemp[1].split("\n"))[0];
        QStringList DstNameSplitTemp=DstNameTemp.split("/usr/updata/file");
        QString DstFileName="/usr/local"+DstNameSplitTemp[1];

        QFile DstFile(DstFileName);
        QFile SrcFile(SrcFileName);
        //SrcFile.open(QIODevice::ReadOnly);
        //DstFile.open(QIODevice::WriteOnly);
        if(DstNameSplitTemp[1]=="/dcp3")
        {
            bHaveDCP3File=true;
            QString DstFileNameTarFolder="/usr/updata/tartempfolder/dcp3";

            QFile::copy(SrcFileName, DstFileNameTarFolder);
            QProcess::startDetached("sync");
            //KeyviaDebug()<<"****************"<<SrcFileName<<DstFileNameTarFolder;
        }
        else
        {
            if(SrcFile.size()!=0)
            {

                QString DstBackFileName=DstFileName+".back";

                QFile synDstBack(DstBackFileName);

                if(synDstBack.exists())
                {
                    synDstBack.remove();
                }

                DstFile.rename(DstFileName,DstBackFileName);

                if(!QFile::copy(SrcFileName, DstFileName))
                {
                    //SrcFile.size();
                    QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Write File "+DstFileName+" err !", QMessageBox::Ok);
                    if(messageb.exec() == QMessageBox::Ok)
                    {
                        return false;
                    }
                    return false;
                }
                else
                {
                    KeyviaDebug()<<"updata successful"<<DstFileName;
                }
            }

            // DstFile.close();
            // SrcFile.close();
            DstFile.open(QIODevice::ReadOnly);
            QByteArray ba = QCryptographicHash::hash(DstFile.readAll(), QCryptographicHash::Md5);
            if(StringFileListTemp[0]!=ba.toHex().constData())
            {
                QMessageBox messageb(QMessageBox::NoIcon, "Warning", "Hash File "+DstFileName+" err !", QMessageBox::Ok);
                if(messageb.exec() == QMessageBox::Ok)
                {
                    return false;
                }
                return false;
            }
        }
    }

    m_pChildProcessBar->setVisible(false);
    return true;
}



void KeyviaFileTranslate2Widget::setProgressBar()
{

    //m_pChildProcessBar->reset();
    m_pChildProcessBar->setValue(m_updatatimer);
    //m_pChildProcessBar->show();
    if(m_updatatimer>99)
    {
        m_pChildProcessBar->setMinimum(0); //设置进度条最小值
        m_pChildProcessBar->setMaximum(0); //设置进度条最大值

    }
    else
    {
       m_updatatimer=m_updatatimer+1;
    }



}



void  KeyviaFileTranslate2Widget::setupWidget()
{

    QVBoxLayout *mainVLayout = new QVBoxLayout(this);

    setGeometry(0,0,480,570);
    setLayout(mainVLayout);


    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    QFont ft;
    ft.setPointSize(15);


    QTabWidget *fileTanslateTab = new QTabWidget(this);
    mainVLayout->addWidget(fileTanslateTab);

    QWidget *usb2HMIWidget = new QWidget(this);
    fileTanslateTab->addTab(usb2HMIWidget,tr("USB->HMI"));

    QWidget *usb2MPUWidget = new QWidget(this);
    fileTanslateTab->addTab(usb2MPUWidget,tr("USB->MPU"));

    QWidget *MPU2usbWidget = new QWidget(this);
    fileTanslateTab->addTab(MPU2usbWidget,tr("MPU->USB"));

    QVBoxLayout *usb2HMIVLayout = new QVBoxLayout(this);
    QVBoxLayout *usb2MPUVLayout = new QVBoxLayout(this);
    QVBoxLayout *MPU2usbVLayout = new QVBoxLayout(this);

    usb2HMIWidget->setLayout(usb2HMIVLayout);
    usb2MPUWidget->setLayout(usb2MPUVLayout);
    MPU2usbWidget->setLayout(MPU2usbVLayout);

    usb2HMITable = new KeyviaTableWidget(this);

    //表头列表
    QStringList headerlist;
    headerlist<<tr("")<<tr("")<<tr("Files");

    //表基本属性
    usb2HMITable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    usb2HMITable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    usb2HMITable->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
    usb2HMITable->verticalHeader()->setHidden(true);
    usb2HMITable->horizontalHeader()->setStretchLastSection(true);
    //表头
    usb2HMITable->setColumnCount(3);
    usb2HMITable->setColumnWidth(0, 0);
    usb2HMITable->setColumnWidth(1, 35);
    usb2HMITable->setColumnWidth(2, 300);
    usb2HMITable->setHorizontalHeaderLabels(headerlist);

    //底部按钮
    QHBoxLayout *usb2HMIBtnHLayout = new QHBoxLayout(this);
    QPushButton *pBtnusb2HMI1 = new QPushButton(this);
    QPushButton *pBtnusb2HMI2 = new QPushButton(this);
    pBtnusb2HMI1->setText(tr("Start"));
    //pBtnusb2HMI1->setFixedWidth(70);
    pBtnusb2HMI2->setText(tr("Refresh"));
    //pBtnusb2HMI2->setFixedWidth(70);
    usb2HMIBtnHLayout->addStretch();
    usb2HMIBtnHLayout->addWidget(pBtnusb2HMI1);
    usb2HMIBtnHLayout->addSpacing(50);
    usb2HMIBtnHLayout->addWidget(pBtnusb2HMI2);
    usb2HMIBtnHLayout->addStretch();

    //downloadVLayout->addLayout(downloadTextHLayout);
    usb2HMIVLayout->addWidget(usb2HMITable);
    usb2HMIVLayout->addLayout(usb2HMIBtnHLayout);



    usb2MPUTable = new KeyviaTableWidget(this);

    //表头列表
    //QStringList headerlist;
    //headerlist<<tr("")<<tr("")<<tr("Files");

    //表基本属性
    usb2MPUTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    usb2MPUTable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    usb2MPUTable->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
    usb2MPUTable->verticalHeader()->setHidden(true);
    usb2MPUTable->horizontalHeader()->setStretchLastSection(true);
    //表头
    usb2MPUTable->setColumnCount(3);
    usb2MPUTable->setColumnWidth(0, 0);
    usb2MPUTable->setColumnWidth(1, 35);
    usb2MPUTable->setColumnWidth(2, 300);
    usb2MPUTable->setHorizontalHeaderLabels(headerlist);

    //底部按钮
    QHBoxLayout *usb2MPUBtnHLayout = new QHBoxLayout(this);
    QPushButton *pBtnusb2MPU1 = new QPushButton(this);
    QPushButton *pBtnusb2MPU2 = new QPushButton(this);
    pBtnusb2MPU1->setText(tr("Start"));
    //pBtnusb2MPU1->setFixedWidth(70);
    pBtnusb2MPU2->setText(tr("Refresh"));
    //pBtnusb2MPU2->setFixedWidth(70);
    usb2MPUBtnHLayout->addStretch();
    usb2MPUBtnHLayout->addWidget(pBtnusb2MPU1);
    usb2MPUBtnHLayout->addSpacing(50);
    usb2MPUBtnHLayout->addWidget(pBtnusb2MPU2);
    usb2MPUBtnHLayout->addStretch();

    //downloadVLayout->addLayout(downloadTextHLayout);
    usb2MPUVLayout->addWidget(usb2MPUTable);
    usb2MPUVLayout->addLayout(usb2MPUBtnHLayout);


    MPU2usbTable = new KeyviaTableWidget(this);

    //表头列表
    //QStringList headerlist;
    //headerlist<<tr("")<<tr("")<<tr("Files");

    //表基本属性
    MPU2usbTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    MPU2usbTable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    MPU2usbTable->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
    MPU2usbTable->verticalHeader()->setHidden(true);
    MPU2usbTable->horizontalHeader()->setStretchLastSection(true);
    //表头
    MPU2usbTable->setColumnCount(3);
    MPU2usbTable->setColumnWidth(0, 0);
    MPU2usbTable->setColumnWidth(1, 35);
    MPU2usbTable->setColumnWidth(2, 300);
    MPU2usbTable->setHorizontalHeaderLabels(headerlist);

    //底部按钮
    QHBoxLayout *MPU2usbBtnHLayout = new QHBoxLayout(this);
    QPushButton *pBtnMPU2usb1 = new QPushButton(this);
    QPushButton *pBtnMPU2usb2 = new QPushButton(this);
    pBtnMPU2usb1->setText(tr("Start"));
    //pBtnMPU2usb1->setFixedWidth(70);
    pBtnMPU2usb2->setText(tr("Refresh"));
    //pBtnMPU2usb2->setFixedWidth(70);
    MPU2usbBtnHLayout->addStretch();
    MPU2usbBtnHLayout->addWidget(pBtnMPU2usb1);
    MPU2usbBtnHLayout->addSpacing(50);
    MPU2usbBtnHLayout->addWidget(pBtnMPU2usb2);
    MPU2usbBtnHLayout->addStretch();

    //downloadVLayout->addLayout(downloadTextHLayout);
    MPU2usbVLayout->addWidget(MPU2usbTable);
    MPU2usbVLayout->addLayout(MPU2usbBtnHLayout);

/*
    //以下为下载
    downloadGroupBox = new QGroupBox(this);
    downloadGroupBox->setFlat(true);
    downloadGroupBox->setTitle(tr("Download"));
    downloadGroupBox->setAlignment(Qt::AlignCenter);
    downloadGroupBox->setStyleSheet("QGroupBox:title{color:white;}");

    QVBoxLayout *downloadVLayout = new QVBoxLayout(this);

    QHBoxLayout *MPU2USBLayout = new QHBoxLayout(this);
    QLabel *MPU2USBLabel = new QLabel(this);
    QPushButton *MPU2USBpBtn = new QPushButton(this);

    MPU2USBLabel->setText(tr("MPU One Key Backup"));
    MPU2USBLabel->setPalette(paWhite);
    MPU2USBpBtn->setText(tr("Download"));

    MPU2USBLayout->addStretch();
    MPU2USBLayout->addWidget(MPU2USBLabel);
    MPU2USBLayout->addSpacing(50);
    MPU2USBLayout->addWidget(MPU2USBpBtn);
    MPU2USBLayout->addStretch();
/*
    //pdownloadTab = new QTabWidget(this);
    pwaveTable = new KeyviaTableWidget(this);

    //表头列表
    QStringList headerlist;
    headerlist<<tr("")<<tr("")<<tr("WaveFile");

    //表基本属性
    pwaveTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    pwaveTable->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    pwaveTable->verticalHeader()->setDefaultAlignment(Qt::AlignCenter);
    pwaveTable->verticalHeader()->setHidden(true);
    pwaveTable->horizontalHeader()->setStretchLastSection(true);
    //表头
    pwaveTable->setColumnCount(3);
    pwaveTable->setColumnWidth(0, 0);
    pwaveTable->setColumnWidth(1, 35);
    pwaveTable->setColumnWidth(2, 300);
    pwaveTable->setHorizontalHeaderLabels(headerlist);


    //pdownloadTab->addTab(pwaveTable,QString(tr("WaveFile")));
    //pdownloadTab->setStyleSheet("QTabBar::tab{width:200;hight:40}");

    //底部按钮
    QHBoxLayout *downloadBtnHLayout = new QHBoxLayout(this);
    pBtnDownLoad = new QPushButton(this);
    pBtnRefreshDownLoad = new QPushButton(this);
    pBtnDownLoad->setText(tr("Start"));
    pBtnDownLoad->setFixedWidth(70);
    pBtnRefreshDownLoad->setText(tr("Refresh"));
    pBtnRefreshDownLoad->setFixedWidth(70);
    downloadBtnHLayout->addStretch();
    downloadBtnHLayout->addWidget(pBtnRefreshDownLoad);
    downloadBtnHLayout->addSpacing(50);
    downloadBtnHLayout->addWidget(pBtnDownLoad);
    downloadBtnHLayout->addStretch();

    //downloadVLayout->addLayout(downloadTextHLayout);
    downloadVLayout->addLayout(MPU2USBLayout);
    downloadVLayout->addWidget(pwaveTable);
    downloadVLayout->addLayout(downloadBtnHLayout);

    downloadGroupBox->setLayout(downloadVLayout);
    //以下为上传
    //标题

    uploadGroupBox = new QGroupBox(this);
    uploadGroupBox->setFlat(true);
    uploadGroupBox->setTitle(tr("Updata"));
    //pCommunFunctionGBox->setFixedHeight(90);
    //pCommunFunctionGBox->setFixedWidth(420);
    uploadGroupBox->setAlignment(Qt::AlignCenter);
    uploadGroupBox->setStyleSheet("QGroupBox:title{color:white;}");

    QVBoxLayout *uploadVLayout = new QVBoxLayout(this);

    //uploadVLayout->addWidget(puploadTab);
    uploadGroupBox->setLayout(uploadVLayout);

    QHBoxLayout *USB2HMILayout = new QHBoxLayout(this);
    QLabel *USB2HMILabel = new QLabel(this);
    QPushButton *USB2HMIpBtn = new QPushButton(this);

    USB2HMILabel->setText(tr("HMI One Key Updata"));
    USB2HMILabel->setPalette(paWhite);
    USB2HMIpBtn->setText(tr("Upload"));


    USB2HMILayout->addStretch();
    USB2HMILayout->addWidget(USB2HMILabel);
    USB2HMILayout->addSpacing(50);
    USB2HMILayout->addWidget(USB2HMIpBtn);
    USB2HMILayout->addStretch();


    QHBoxLayout *USB2MPULayout = new QHBoxLayout(this);
    QLabel *USB2MPULabel = new QLabel(this);
    QPushButton *USB2MPUpBtn = new QPushButton(this);

    USB2MPULabel->setText(tr("MPU One Key Updata"));
    USB2MPULabel->setPalette(paWhite);
    USB2MPUpBtn->setText(tr("Upload"));

    USB2MPULayout->addStretch();
    USB2MPULayout->addWidget(USB2MPULabel);
    USB2MPULayout->addSpacing(50);
    USB2MPULayout->addWidget(USB2MPUpBtn);
    USB2MPULayout->addStretch();

    uploadVLayout->addLayout(USB2HMILayout);
    uploadVLayout->addLayout(USB2MPULayout);

    mainVLayout->addWidget(uploadGroupBox);
    mainVLayout->addWidget(downloadGroupBox);*/

}
void  KeyviaFileTranslate2Widget::addWave(QString &filename)
{

}
void  KeyviaFileTranslate2Widget::addPara(QString &filename)
{

}
void  KeyviaFileTranslate2Widget::addData2Table(KeyviaTableWidget *widget,QString name)
{
    //在末尾处添加新行
    int icount = widget->rowCount();
    widget->insertRow(icount);

    QTableWidgetItem *item;
    item = new QTableWidgetItem(QString::number(icount+1));
    item->setTextAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
    item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
    widget->setItem(icount, 0, item);

    QCheckBox *selectCheckBox = new QCheckBox(this);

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
    selectCheckBox->setStyleSheet(clickStyle);
    selectCheckBox->setText(QString::number(icount+1));
    widget->setCellWidget(icount,1,selectCheckBox);

    KeyviaLabel *text = new KeyviaLabel();
    text->setFocusPolicy(Qt::NoFocus);
    text->setText(name);
    widget->setCellWidget(icount,2,text);

    return;

}
void  KeyviaFileTranslate2Widget::mytest()
{
    addData2Table(MPU2usbTable,QString("main.os"));
    addData2Table(MPU2usbTable,QString("logic.plc"));
    addData2Table(MPU2usbTable,QString("ParaConf.DAR"));
    addData2Table(MPU2usbTable,QString("ParaDisp.DAR"));
    addData2Table(MPU2usbTable,QString("RelayData.DAR"));
    addData2Table(MPU2usbTable,QString("RelayDisp.DAR"));
    addData2Table(MPU2usbTable,QString("waveFile1:waveFileyyyymmddhhmmss"));
    addData2Table(MPU2usbTable,QString("waveFile2:waveFileyyyymmddhhmmss"));
    addData2Table(MPU2usbTable,QString("waveFile3:waveFileyyyymmddhhmmss"));
    //addData2Table(MPU2usbTable,QString("waveFile4:waveFileyyyymmddhhmmss"));

    addData2Table(usb2HMITable,QString("HMI.os"));
    addData2Table(usb2HMITable,QString("trfile1"));
    addData2Table(usb2HMITable,QString("trfile2"));
    addData2Table(usb2HMITable,QString("trfile3"));


    addData2Table(usb2MPUTable,QString("main.os"));
    addData2Table(usb2MPUTable,QString("logic.plc"));
    addData2Table(usb2MPUTable,QString("ParaConf.DAR"));
    addData2Table(usb2MPUTable,QString("ParaDisp.DAR"));
    addData2Table(usb2MPUTable,QString("RelayData.DAR"));
    addData2Table(usb2MPUTable,QString("RelayDisp.DAR"));
    addData2Table(usb2MPUTable,QString("SingleLineFile1"));
    addData2Table(usb2MPUTable,QString("SingleLineFile2"));

    //addData2Table(pparaTable,QString("logic.plc"));
    //addData2Table(pparaTable,QString("ParaConf.DAR"));
    //addData2Table(pparaTable,QString("ParaDisp.DAR"));
    //addData2Table(pparaTable,QString("RelayData.DAR"));
    //addData2Table(pparaTable,QString("RelayDisp.DAR"));


    //addData2Table(pHMITable,QString("log.txt"));
}
bool KeyviaFileTranslate2Widget::eventFilter(QObject *obj, QEvent *event)
{
    //qDebug()<<event->type()<<obj->objectName();
}
void KeyviaFileTranslate2Widget::keyReleaseEvent(QKeyEvent *event)
{

   //qDebug()<<event->type()<<event->key();

   switch (event->key())
   {
   case Qt::Key_ChannelUp:
   case Qt::Key_ChannelDown:
       break;
   case Qt::Key_Tab://数字键盘的Tab键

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
   case Qt::Key_Stop:
      break;
   case Qt::Key_Open:
       //Never do here
       break;

       default:
       break;
   }
   QWidget::keyReleaseEvent(event);
}

void  KeyviaFileTranslate2Widget::receiveKeyEvent(input_event ev)
{
    //捕获释放态
    if(ev.value != 0) return ;
    if(ev.type != 1) return;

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
        if(MPUFileListGroupTableWidget->hasFocus())
        {
            QModelIndex s;
            s = MPUFileListModel->index(0,0,QModelIndex());


            MPUFileListGroupTableWidget->setCurrentIndex(s);
        }

            //UpdataAndBackup->setFocus();
       qDebug()<<"*********************"<<MPUFileListGroupTableWidget->selectionModel()->currentIndex();
        break;
    default:
        return;
    }
}
