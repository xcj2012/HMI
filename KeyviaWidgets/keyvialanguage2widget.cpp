/*************************************************************************
*
*   keyvialanguage2widget
*
*
*   软件模块：语言选择页面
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
#include "keyvialanguage2widget.h"
/*********************************************************************************************
*函数名 : KeyviaLanguage2Widget
*函数功能描述 : 初始化变量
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
KeyviaLanguage2Widget::KeyviaLanguage2Widget(QWidget *parent) :
    QWidget(parent)
{
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    bFocusInTableEnd=false;
    bFocusInTable=false;
    maxOfTable=0;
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
void  KeyviaLanguage2Widget::setupWidget()
{
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    this->setAutoFillBackground(true);

    QPalette paMain(this->palette());
    paMain.setColor(QPalette::Background,QColor(255,  //设置界面背景颜色
                                                255,255));
    setPalette(paWhite);
    QVBoxLayout *mainVLayout = new QVBoxLayout(this);

    setLayout(mainVLayout);


    QHBoxLayout *ProcessBarHBoxLayout = new QHBoxLayout();
    m_pProcessBar=new QProgressBar;
    m_pProcessBar->setRange(0,100);
    m_pProcessBar->setMinimum(0);
    m_pProcessBar->setMaximum(100);
    m_pProcessBar->setValue(0);
    m_pProcessBar->setVisible(false);
    m_pProcessBar->setFixedSize(200,35);

    ProcessBarHBoxLayout->addStretch();
    ProcessBarHBoxLayout->addWidget(m_pProcessBar);
    ProcessBarHBoxLayout->addStretch();

    QHBoxLayout *languagechose = new QHBoxLayout();
    languageTable =  new QTableView(this);
#if defined(Q_OS_WIN)
    languageTable->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif
    m_Model = new ModelCenter(this);
    languageTable->setModel(m_Model);

    languagechose->addWidget(languageTable);

    QPalette pll = languageTable->palette();
    pll.setBrush(QPalette::Base,QBrush(QColor(255,255,255,0)));

    RowLanguageTable = 1+languagelist->langList.length();
    ColumnLanguageTable = 1;
    languageTable->setShowGrid(false);//
    m_Model->setColumnCount(ColumnLanguageTable);
    m_Model->setRowCount(RowLanguageTable);

    languageTable->verticalHeader()->setHidden(true);
    languageTable->horizontalHeader()->setHidden(true);
    languageTable->verticalHeader()->setDefaultSectionSize(50);
    languageTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    languageTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    languageTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行

    languageTable->horizontalHeader()->setStretchLastSection(true);
    languageTable->verticalScrollBar()->setStyleSheet(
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

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBbtnSave  = new QPushButton(this);
    pBbtnSave->setText(tr("SAVE"));
    pBbtnSave->setFixedHeight(40);

#ifdef Q_OS_LINUX
    pBbtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBbtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pPbtnHBox->setSpacing(50);
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBbtnSave);
    pPbtnHBox->addStretch();


    mainVLayout->addLayout(ProcessBarHBoxLayout);
    mainVLayout->addLayout(languagechose);
    mainVLayout->addLayout(pPbtnHBox);


    messagea = new QMessageBox(QMessageBox::Information,"","",QMessageBox::Yes|QMessageBox::No,this);



    connect(messagea->button(QMessageBox::Yes),SIGNAL(clicked(bool)),this,SLOT(on_pBtnProgramRestartHMI_clicked()));
    messagea->hide();

}
/*********************************************************************************************
*函数名 : setupDataWidget
*函数功能描述 : 初始化数据后创建连接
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
void  KeyviaLanguage2Widget::setupDataWidget()
{
    setupData2Widget();
    languageTable->installEventFilter(this);
    connect(pBbtnSave,SIGNAL(clicked(bool)),this,SLOT(onPbtnSaveClicked()));
    connect(this,SIGNAL(signal_saveTabLanguage()),this,SLOT(onPbtnSaveClicked()));

    connect(this , SIGNAL(signal_saveLanguage()),this,SLOT(setupData2Widget()));

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
}
/*********************************************************************************************
*函数名 : setupData2Widget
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
void  KeyviaLanguage2Widget::setupData2Widget()
{
    QModelIndex s;
    s = m_Model->index(0,0,QModelIndex());
    m_Model->setData(s,"English");
    m_Model->item(0,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

    QString filePath;
    QString qmFileName;
    QFile   fileLan;
    for(int i = 0 ; i < RowLanguageTable-1 ; i++ )
    {

        QModelIndex s;
        s = m_Model->index(i+1,0,QModelIndex());
        m_Model->setData(s,languagelist->langList.at(i).showText);
        m_Model->item(i+1,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
    }

    currentRowLanguage = 0;
    for(int i = 0 ; i < RowLanguageTable-1 ; i++ )
    {
        qmFileName = QString("lang_") + languagelist->langList.at(i).code + ".qm";

        if(qByteArrayCurrentLanguage == languagelist->langList.at(i).code)
        {
            currentRowLanguage = i+1;
        }
        filePath = QDir::currentPath() + CONFIG_LANGUAGE_PATH + qmFileName;;
        fileLan.setFileName(filePath);
        if(!fileLan.exists())
        {
            languageTable->setRowHidden(i+1,true);
        }
        else
        {
            maxOfTable=i;
        }

    }
    selectLanguageUseRow(currentRowLanguage);

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;

}
/*********************************************************************************************
*函数名 : selectLanguageUseRow
*函数功能描述 : 标记当前语言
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
void  KeyviaLanguage2Widget::selectLanguageUseRow(int row)
{
    QModelIndex s;
    s = m_Model->index(row,0,QModelIndex());
    m_Model->setData(s,"√ "+s.data().toString());
    languageTable->selectRow(row);
}
/*********************************************************************************************
*函数名 : onPbtnSaveClicked
*函数功能描述 : 保存按钮功能：保存当前语言到language.ind，并且刷新主页文字，然后刷新报告页面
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
void  KeyviaLanguage2Widget::onPbtnSaveClicked()
{


    m_pProcessBar->setVisible(true);
    int row = languageTable->currentIndex().row();
    if( 0 == row)
    {
        memcpy(qByteArrayCurrentLanguage.data(), "nouse" ,5);
    }
    else
    {
         memcpy(qByteArrayCurrentLanguage.data(),languagelist->langList.at(row-1).code.toLatin1().data(),5);
    }

    m_pProcessBar->setValue(10);

    QString filePath =  QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
    QFile fileCfg(filePath);
    if(true == fileCfg.open(QIODevice::ReadWrite))
    {
        fileCfg.seek(0);
        fileCfg.write(qByteArrayCurrentLanguage.data(), 5);
        fileCfg.close();
        currentRowLanguage = row;
        emit signal_saveLanguage();
    }

    m_pProcessBar->setValue(20);

    QDir dir("/usr/mmcblk1p6/");
    if(dir.exists())
    {
        filePath =  "/usr/mmcblk1p6/"+QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
        QFile fileCfg2(filePath);
        if(true == fileCfg2.open(QIODevice::ReadWrite))
        {
            fileCfg2.seek(0);
            fileCfg2.write(qByteArrayCurrentLanguage.data(), 5);
            fileCfg2.close();
        }
    }
    else
    {
        filePath =  "/usr/mmcblk1p7/"+QDir::currentPath() + CONFIG_LANGUAGE_PATH + "language.ind";
        QFile fileCfg2(filePath);
        if(true == fileCfg2.open(QIODevice::ReadWrite))
        {
            fileCfg2.seek(0);
            fileCfg2.write(qByteArrayCurrentLanguage.data(), 5);
            fileCfg2.close();
        }
    }

    m_pProcessBar->setValue(30);


      bSkipDBlang=false;

      if( 0 == row)
      {

          QByteArray log;
          log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+68,0,"en-en",0));


          QByteArray title;
          title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+67,0,"",0));
          emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

      }
      else
      {
          QByteArray log;
          log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+68,0,languagelist->langList.at(row-1).code.toLatin1(),0));


          QByteArray title;
          title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+67,0,"",0));
          emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

      }

      m_pProcessBar->setValue(60);

      pBbtnSave->setText(tr("SAVE"));

      QApplication::processEvents(QEventLoop::AllEvents, 500);
      m_pProcessBar->setValue(65);
      QApplication::processEvents(QEventLoop::AllEvents, 500);
      m_pProcessBar->setValue(70);
      QApplication::processEvents(QEventLoop::AllEvents, 500);
      m_pProcessBar->setValue(75);
      QApplication::processEvents(QEventLoop::AllEvents, 500);
      m_pProcessBar->setValue(80);
      QApplication::processEvents(QEventLoop::AllEvents, 500);
      m_pProcessBar->setValue(85);
      QApplication::processEvents(QEventLoop::AllEvents, 500);
      m_pProcessBar->setValue(90);


      m_pProcessBar->setVisible(false);
      m_pProcessBar->setValue(0);


      messagea->setText(tr("Restart HMI APP Now, or Restart HMI APP Later"));
      messagea->setButtonText(QMessageBox::Yes,tr("Now"));
      messagea->setButtonText(QMessageBox::No,tr("Later"));
      messagea->button(QMessageBox::Yes)->setFixedSize(80,40);
      messagea->button(QMessageBox::No)->setFixedSize(80,40);

#ifdef Q_OS_LINUX
      messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
      messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
      messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
      messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

      messagea->show();

      m_pProcessBar->hide();

      ((KeyviaFrameBase*)(this->parentWidget()))->refreshLanguageText();

        #ifdef Q_OS_WIN
    ((MainWindow*)(pKeyviaMainWindow))->sendLocalHMIconfigToWindows();
#endif

}

void  KeyviaLanguage2Widget::on_pBtnProgramRestartHMI_clicked()
{

    QProcess::execute("/usr/local/tslibtest/bin/ts_calibrate -s \"Restarting, please waiting for 30 seconds at most\" 1");

    QProcess::execute("killall -9 \"dcp3\"");

}
KeyviaLanguage2Widget::~KeyviaLanguage2Widget()
{
    if(NULL!=messagea)
       messagea->close();
}

/*********************************************************************************************
*函数名 : eventFilter
*函数功能描述 : 处理tab按键，防止跳不出列表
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
bool KeyviaLanguage2Widget::eventFilter(QObject *obj, QEvent *event)
{


    if(event->type() == QEvent::FocusIn)
    {
        bFocusInTable=true;
        return true;
    }

    QKeyEvent *key_event = static_cast<QKeyEvent*>(event);

    if(key_event->key() == Qt::Key_Tab)
    {
        if(event->type() == QEvent::KeyPress)
        {
            bFocusInTableEnd=false;
            pBbtnSave->setFocus();
            return true;
        }
    }

    return QWidget::eventFilter(obj,event);
}

