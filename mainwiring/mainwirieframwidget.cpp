#include "mainwirieframwidget.h"
#include "xml/xml.h"
/*****************************
 * mimic page
 *****************************/
mainwirieframwidget::mainwirieframwidget(QWidget *parent) :
    QWidget(parent)
{

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    bShowMimic = true;
    bHaveShowedMimic = true;
//    bSkipHMIQN=false;
    bGatherMimicFileStatus=false;
    bGatherMimicGroupFileStatus=false;
    bshowMimicControlConfrim=false;

    QPalette pa;

    //设置字号
    QFont ft;

    //设置所有按钮的字体
    ft.setPointSize(NORMAL_TEXT_FT_SIZE);
#ifdef Q_OS_LINUX
    pa.setColor(QPalette::WindowText,NORMAL_TEXT_COLOR);
#else
    pa.setColor(QPalette::WindowText,NORMAL_TEXT_COLOR_2);
#endif
    setContentsMargins(0,0,0,0);
    setAutoFillBackground(true);

    QVBoxLayout *mainVLayout = new QVBoxLayout(this);
    mainVLayout->setContentsMargins(0,0,0,0);
    setLayout(mainVLayout);


    frame = new QFrame(this);

    mainVLayout->addWidget(frame);
    mainVLayout->addStretch();
    frame->resize(480,600);

    fScaleX = 1;
    fScaleY = 1;

    pBtnLocal_Remote = new  QPushButton(this);
    pBtnLocal_Remote->setObjectName("pBtnLocal_Remote");

    pLightLocal = new QLabel(this);
    pLightRemote = new QLabel(this);
    pLightLocalText = new QLabel(this);
    pLightRemoteText = new QLabel(this);
    pInfo = new QLabel(this);
    pInfo->setVisible(true);
    pInfo->setFocusPolicy(Qt::TabFocus);



    pMPUVersionInfo= new QLabel(this);
    pMPUVersionInfo->setVisible(false);
    pMPUVersionInfo->setText("MPU:"+strMPUVersion);
    pMPUVersionInfo->setFocusPolicy(Qt::NoFocus);
    pMPUVersionInfo->setGeometry(20,30,250,30);




    pActiveGroup = new QLabel(this);
    pTemputerl  = new QLabel(this);

    for(int i = 0 ; i < 10 ;i ++)
    {
        pBtnSwitch[i] = new QPushButton(frame);

#ifdef Q_OS_LINUX
        pBtnSwitch[i]->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
       pBtnSwitch[i]->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,80);}");
#endif
        pLabelAI[i] = new QLabel(frame);
        pBtnSwitch[i]->setVisible(false);
        pLabelAI[i]->setVisible(false);

        pBtnSwitch[i]->setFont(ft);
        pBtnSwitch[i]->setPalette(pa);
        pLabelAI[i]->setFont(ft);
        pLabelAI[i]->setPalette(pa);

        pLabelSwitch[i]=new QLabel(frame);
        pLabelSwitch[i]->setVisible(false);

        pLabelSwitch[i]->setFont(ft);
        pLabelSwitch[i]->setPalette(pa);
        pLabelSwitch[i]->setFixedWidth(120);

    }

    pInfo->setGeometry(20,10,250,30);

    pLightLocal->setGeometry(362,35,16,16);
    pLightLocalText->setGeometry(345,15,64,20);
    pLightRemote->setGeometry(426,35,16,16);
    pLightRemoteText->setGeometry(409,15,64,20);
    pBtnLocal_Remote->setGeometry(370,55,64,64);

    pActiveGroup->setGeometry(20,550,220,30);
    pTemputerl->setGeometry(260,550,220,30);

    pBtnLocal_Remote->setIcon(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteL);
    pBtnLocal_Remote->setIconSize(QSize(64,64));
    pBtnLocal_Remote->setAutoFillBackground(false);
    pBtnLocal_Remote->setFlat(true);//就是这句能够实现按钮透明，用png图片时很有用

    QPalette pal_led(this->palette());
    pal_led.setBrush(QPalette::Background,QBrush(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteGreen));
    pLightLocal->setAutoFillBackground(true);
    pLightLocal->setPalette(pal_led);

    pal_led.setBrush(QPalette::Background,QBrush(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteGray));
    pLightRemote->setAutoFillBackground(true);
    pLightRemote->setPalette(pal_led);


    if(bHaveGetaActiveArea)
        pActiveGroup->setText(tr("Activate group :")+QString::number(wActiveArea));
    pTemputerl->setText(tr(""));
    pLightLocalText->setText(tr("Local"));
    pLightRemoteText->setText(tr("Remote"));
    pLightLocalText->setAlignment(Qt::AlignCenter);
    pLightRemoteText->setAlignment(Qt::AlignCenter);

    pInfo->setFont(ft);
    pInfo->setPalette(pa);


    pMPUVersionInfo->setFont(ft);
    pMPUVersionInfo->setPalette(pa);




    pLightLocalText->setFont(ft);
    pLightLocalText->setPalette(pa);
    pLightRemoteText->setFont(ft);
    pLightRemoteText->setPalette(pa);

    pActiveGroup->setFont(ft);
    pActiveGroup->setPalette(pa);

    pTemputerl->setFont(ft);
    pTemputerl->setPalette(pa);

    if(true == bHaveGetControlModeLocalRemote)
    {
        pBtnLocal_Remote->setVisible(bVisableLocalRemoteSwitch);
        pLightRemote->setVisible(bVisableLocalRemoteLed);
        pLightLocal->setVisible(bVisableLocalRemoteLed);
        pLightRemoteText->setVisible(bVisableLocalRemoteLed);
        pLightLocalText->setVisible(bVisableLocalRemoteLed);
        if(1 != iControlModeLocalRemote)
            pBtnLocal_Remote->setEnabled(false);

    }
    else
    {
        pBtnLocal_Remote->setVisible(bVisableLocalRemoteSwitch);
        pLightRemote->setVisible(bVisableLocalRemoteLed);
        pLightLocal->setVisible(bVisableLocalRemoteLed);
        pLightRemoteText->setVisible(bVisableLocalRemoteLed);
        pLightLocalText->setVisible(bVisableLocalRemoteLed);
    }

    pActiveGroup->setVisible(bVisableActiveGroup);
    pTemputerl->setVisible(bVisableTemputerl);



    mainWireData = new KeyviaMainWireFrameDataClass();
    sMimicName = "";

    bLoadXmlFileSuccess = false;
    bDtailtheAIMessage  = false;


    wDICount = moduleobject->KF130_BIList.length();


    //初始化数据


    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);
    int count = 0;
    while(i.hasNext())
    {
        rmDisp = i.next();

        if (0x02 != (rmDisp.dwCtrlWord & 0x06))
        {
            //break;
        }

        count++;
    }
    wMeasurementCount = count;

    ailist = NULL;
    switchlist = NULL;

    iSwitchLocalRemoteState = 0;


    connect(this->pBtnLocal_Remote,SIGNAL(clicked(bool)),this,SLOT(OnPbtnSwitchLocalRemoteClicked()));
    pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeDone()));
    pTimer->stop();

    pTimer_Device = new QTimer(this);
    connect(pTimer_Device, SIGNAL(timeout()), this, SLOT(timeDone_Device()));
    pTimer_Device->stop();

    pTimer_Clearfocus = new QTimer(this);
    connect(pTimer_Clearfocus, SIGNAL(timeout()), this, SLOT(timeDone_Clearfocus()));
    pTimer_Clearfocus->stop();

    pBtnLocal_Remote->installEventFilter(this);

    connect(this,SIGNAL(FocusInEvent()),(MainWindow *)(pKeyviaMainWindow),SLOT(LRFocusIn()));
    connect(this,SIGNAL(FocusOutEvent()),(MainWindow *)(pKeyviaMainWindow),SLOT(LRFocusOut()));

    connect((MainWindow *)(pKeyviaMainWindow),SIGNAL(LRimgLoadsuccess()),this,SLOT(refreshLocalRemote()));
    connect((MainWindow *)(pKeyviaMainWindow),SIGNAL(LRimgLoadsuccess()),this,SLOT(refreshLocalRemoteControlMode()));

    connect(this, SIGNAL(TabPressed()),this, SLOT(restartFocusTimer()));
    connect(this,SIGNAL(KeyIClickedSignal()),this,SLOT(KeyIClicked()));
    connect(this,SIGNAL(KeyOClickedSignal()),this,SLOT(KeyOClicked()));

    QTimer::singleShot(100,this,SLOT(timeDone_Clearfocus()));

    urgentMessageFromReport=new QMessageBox;
    urgentMessageFromReport->hide();

    QString setStyleSheetstr;

#ifdef Q_OS_LINUX
    setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200);}";
#else
    setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80);}";
#endif
    urgentMessageFromReport->setIcon(QMessageBox::Warning);
    urgentMessageFromReport->setButtonText(QMessageBox::Close,tr("Close"));
    urgentMessageFromReport->setStyleSheet(setStyleSheetstr);

    QTimer *refreshUrgentMessageByQueuenTimer=new QTimer;
    connect(refreshUrgentMessageByQueuenTimer,SIGNAL(timeout()),this,SLOT(refreshUrgentMessageByQueuen()));
    refreshUrgentMessageByQueuenTimer->start(1000);

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;

    connect((MainWindow *)(pKeyviaMainWindow),SIGNAL(rePaintMimicSignal()),this,SLOT(repaintThis()));


#ifdef Q_OS_WIN
    QTimer::singleShot(1000,this,SLOT(getRemoteLocalSlot()));
#endif


}
mainwirieframwidget::~mainwirieframwidget()
{
    bShowMimic = false;
    ((MainWindow *)(pKeyviaMainWindow))->restartMimicTimeByEvent();
}
bool mainwirieframwidget::readxmlcfg(KeyviaMainWireFrameDataClass *pdataclass,QString *cfgname)
{
    xml *myxml = new xml();
    if(false == myxml->readWidgetCfg(*cfgname,MAINWIREFRAMETTYPE,(PTR)pdataclass))
    {
        delete myxml;
        qWarning() << "load config File:" + *cfgname + " fail.Use default cfg.";
        bLoadXmlFileSuccess = false;
        return false;
    }
    bLoadXmlFileSuccess = true;
    delete myxml;
    return true;
}
void  mainwirieframwidget::showScreen(KeyviaMainWireFrameDataClass *pdataclass)
{
    QString bmpfileMD5 ;
    bmpfileMD5 = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH +"public/"+pdataclass->sImgMD5;

    QString bmpfile ;
    bmpfile = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH +sMimicName+"/"+pdataclass->sBmpFile;

    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");

    if(currentMPUVersionStrlist[0]!="V1")
    {
        if(pdataclass->sImgMD5!="")
        {
            QFile md5File(bmpfileMD5);

            if(md5File.exists())
               bmpfile=bmpfileMD5;
        }
    }


//qDebug()<<"loadMainBmp"<<bmpfile;

    loadMainBmp(&bmpfile); //载入图片
    loadSwitchs(&(pdataclass->switchdatalist)); //载入开关
    if(false == loadAis(&(pdataclass->aidatalist)))         //载入ai
    {
        if(NULL!=this->parentWidget())
            this->parentWidget()->close();

        return ;
    }
    ailist = &(pdataclass->aidatalist);
    switchlist = &(pdataclass->switchdatalist);
    refreshLocalRemote();
    timeDone();
    timeDone_Device();
    pTimer->start(1000);
    pTimer_Device->start(60000);
    restartFocusTimer();
}
void mainwirieframwidget::getRemoteLocalSlot()
{
#ifdef Q_OS_WIN
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETREMOTELOCAL;
       // message.data[0] = 0x09;
        emit sendSetRemoteLocalMessage(message);
    }
#else
    return;
#endif
}

void mainwirieframwidget::restartFocusTimer()
{

    if(!pTimer_Clearfocus->isActive())
    {
        pTimer_Clearfocus->start(60000);
    }
    else
    {
        pTimer_Clearfocus->stop();
        pTimer_Clearfocus->start(60000);
    }
}

void mainwirieframwidget::stopFocusTimer()
{
    if(pTimer_Clearfocus->isActive())
    {
        pTimer_Clearfocus->stop();
    }
}


void  mainwirieframwidget::loadMainBmp(QString *bmpPath)
{

    QPixmap PixmapBackGroudMimic;
    QImage  ImageBackGround;
    if(ImageBackGround.load(*bmpPath))
    {
        float fixedwidth;
        float fixedheight;
        //以横向x满屏缩放，若y有超出范围，则对y满屏缩放。
        if(frame->height() >= (float)frame->width()*ImageBackGround.height()/ImageBackGround.width())
        {
            fixedwidth = frame->width();
            fixedheight = (float)frame->width()*ImageBackGround.height()/ImageBackGround.width();
        }
        else
        {
            fixedheight = frame->height();
            fixedwidth = (float)frame->height()*ImageBackGround.width()/ImageBackGround.height();
        }
        frame->setFixedSize(fixedwidth,fixedheight);

        fScaleX = (float)(fixedwidth)/(float)(480);
        fScaleY = (float)(fixedheight)/(float)(640);

       // qDebug()<<fScaleX<<fScaleY<<fixedheight<<ImageBackGround.height();

#ifdef KF_BGR_COLOR
        //QImage bgr = pImageClose.rgbSwapped();
        PixmapBackGroudMimic=QPixmap::fromImage(ImageBackGround.rgbSwapped().scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(fixedwidth,fixedheight,Qt::KeepAspectRatio,Qt::SmoothTransformation));
#else
        PixmapBackGroudMimic=QPixmap::fromImage(ImageBackGround.scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(fixedwidth,fixedheight,Qt::KeepAspectRatio,Qt::SmoothTransformation));
#endif

    }

    QPalette pal_back(this->palette());

#ifdef Q_OS_LINUX
    pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B));
#else
    pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_R));

#endif

    pal_back.setBrush(QPalette::Background,QBrush(PixmapBackGroudMimic));
    frame->setAutoFillBackground(true);
    frame->setPalette(pal_back);

}
void  mainwirieframwidget::loadSwitchs(QList<KeyviaMainWireSwitchDataClass *> *switchlist)
{
    int length = switchlist->length();

    //KeyviaDebug()<<length;
    for(int i = 0 ; i < length  ; i ++)
    {
        if(0 == pBtnMap.size())
        {
            pBtnMap.insert(i,0);
        }
        else
        {
            int findMax=0;
            bool flag=true;

            for(int ii=0;ii<pBtnMap.size()+1;ii++)
            {
                if( (switchlist->at(i)->iBIOffId == switchlist->at(ii)->iBIOffId)&&
                        (switchlist->at(i)->iBIOnId == switchlist->at(ii)->iBIOnId)&&
                        (switchlist->at(i)->iBitmapType == switchlist->at(ii)->iBitmapType)&&
                        (switchlist->at(i)->iBIType == switchlist->at(ii)->iBIType)&&
                        (switchlist->at(i)->iBOCloseId == switchlist->at(ii)->iBOCloseId)&&
                        (switchlist->at(i)->iBOOpenId == switchlist->at(ii)->iBOOpenId)&&
                        (switchlist->at(i)->iBOType == switchlist->at(ii)->iBOType)&&
                        (switchlist->at(i)->iNegative == switchlist->at(ii)->iNegative)
                        )
                {
                    pBtnMap.insert(i,ii);
                    flag=false;
                    break;
                }
                else
                {
                    for(int jj=0;jj<pBtnMap.size();jj++)
                    {
                        if(findMax < pBtnMap[jj])
                        {
                            findMax=pBtnMap[jj];
                        }
                    }
                }
            }
            if(flag)
            {
                pBtnMap.insert(i,findMax+1);
            }
        }
    }

    for(int i = 0 ; i < length  ; i ++)
    {
        //KeyviaDebug() << "loadSwitchs :" << QString::number(i)  ;
        if(i > 10)
            break;
        KeyviaMainWireSwitchDataClass *keyviaswitch = switchlist->at(i);



        if (switchlist->at(i)->iBitmapType<200)
        {
            sGatherMimicPath = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH+"/public";
        }
        else if (switchlist->at(i)->iBitmapType>499)
        {
            sGatherMimicPath = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH+"/private";
        }
        else
        {
            KeyviaNoteBox *note = new KeyviaNoteBox(this);
            note->setGeometry(40,200,300,150);
            QString *show=new QString;
            *show = tr("Mimic png group ")+QString::number(switchlist->at(i)->iBitmapType) +tr(" is illegal,Check the XML file");
            note->setText( *show);
            note->show();
            continue;
        }

        bool checkGatherfile;
        bool checkGatherGroupfile;
        bool checkfile;

        checkGatherfile=checkGatherMimicfile(keyviaswitch);
        checkfile=checkDispersedMimicfile(keyviaswitch);
        checkGatherGroupfile=checkGatherMimicGroupfile(keyviaswitch);

        if(!checkGatherfile&&!checkfile&&!checkGatherGroupfile)
        {
            KeyviaNoteBox *note = new KeyviaNoteBox(this);
            note->setGeometry(40,200,300,150);
            QString *show=new QString;
            *show = tr("Mimic png group ")+QString::number(switchlist->at(i)->iBitmapType) +tr(" is Missing !!!");
            qDebug()<<checkGatherfile<<checkfile<<checkGatherGroupfile;
            note->setText( *show);
        }

        loadSwitch(keyviaswitch ,i);
    }
    for (int ii=1;ii<pBtnMap.size();ii++)
    {
        bool OK=true;
        for(int jj=0;jj<ii&&OK;jj++)
        {
            if(pBtnMap[jj]==pBtnMap[ii])
            {
                pBtnSwitch[ii]->setFocusPolicy(Qt::NoFocus);
                pBtnSwitch[ii]->setCheckable(false);
                disconnect(pBtnSwitch[ii],SIGNAL(clicked(bool)),this,SLOT(pBtnSwitchClicked()));
                pBtnSwitch[jj]->installEventFilter(this);
                pBtnSwitch[ii]->setFocusProxy(pBtnSwitch[jj]);
                pBtnSwitch[ii]->setObjectName("NoFocus");
                pBtnSwitch[ii]->setProperty("skipFocus",true);
                OK=false;
            }
        }
    }
}

bool mainwirieframwidget::checkGatherMimicfile(KeyviaMainWireSwitchDataClass *keyviaSwitch)
{
    bGatherMimicFileStatus=false;
    QString strImageState0_0;
    QString strImageState0_1;
    QString strImageState1_0;
    QString strImageState1_1;
    QString strImageState2_0;
    QString strImageState2_1;

    strImageState0_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOff)+".0.png";
    strImageState0_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOff)+".1.png";
    strImageState1_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOn)+".0.png";
    strImageState1_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOn)+".1.png";
    strImageState2_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorErr)+".0.png";
    strImageState2_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorErr)+".1.png";


    QFileInfo ImageState0_0(strImageState0_0);
    if(!ImageState0_0.isFile()) {return false;}
    QFileInfo ImageState0_1(strImageState0_1);
    if(!ImageState0_1.isFile()) {return false;}
    QFileInfo ImageState1_0(strImageState1_0);
    if(!ImageState1_0.isFile()) {return false;}
    QFileInfo ImageState1_1(strImageState1_1);
    if(!ImageState1_1.isFile()) {return false;}
    QFileInfo ImageState2_0(strImageState2_0);
    if(!ImageState2_0.isFile()) {return false;}
    QFileInfo ImageState2_1(strImageState2_1);
    if(!ImageState2_1.isFile()) {return false;}

    bGatherMimicFileStatus=true;
    return true;
}
bool mainwirieframwidget::checkGatherMimicGroupfile(KeyviaMainWireSwitchDataClass *keyviaSwitch)
{
    bGatherMimicGroupFileStatus=false;
    QString strImageState0_0;
    QString strImageState0_1;
    QString strImageState1_0;
    QString strImageState1_1;
    QString strImageState2_0;
    QString strImageState2_1;

    strImageState0_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorOff)+".0.png";
    strImageState0_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorOff)+".1.png";
    strImageState1_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorOn)+".0.png";
    strImageState1_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorOn)+".1.png";
    strImageState2_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorErr)+".0.png";
    strImageState2_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorErr)+".1.png";

    QFileInfo ImageState0_0(strImageState0_0);
    if(!ImageState0_0.isFile()) {return false;}
    QFileInfo ImageState0_1(strImageState0_1);
    if(!ImageState0_1.isFile()) {return false;}
    QFileInfo ImageState1_0(strImageState1_0);
    if(!ImageState1_0.isFile()) {return false;}
    QFileInfo ImageState1_1(strImageState1_1);
    if(!ImageState1_1.isFile()) {return false;}
    QFileInfo ImageState2_0(strImageState2_0);
    if(!ImageState2_0.isFile()) {return false;}
    QFileInfo ImageState2_1(strImageState2_1);
    if(!ImageState2_1.isFile()) {return false;}

    bGatherMimicGroupFileStatus=true;
    return true;
}

bool mainwirieframwidget::checkDispersedMimicfile(KeyviaMainWireSwitchDataClass *keyviaSwitch)
{
    QString strImageState0_0;
    QString strImageState0_1;
    QString strImageState1_0;
    QString strImageState1_1;
    QString strImageState2_0;
    QString strImageState2_1;

    strImageState0_0 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOff)+".0.png";
    strImageState0_1 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOff)+".1.png";
    strImageState1_0 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOn)+".0.png";
    strImageState1_1 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOn)+".1.png";
    strImageState2_0 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorErr)+".0.png";
    strImageState2_1 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorErr)+".1.png";


    QFileInfo ImageState0_0(strImageState0_0);
    if(!ImageState0_0.isFile()) {return false;}
    QFileInfo ImageState0_1(strImageState0_1);
    if(!ImageState0_1.isFile()) {return false;}
    QFileInfo ImageState1_0(strImageState1_0);
    if(!ImageState1_0.isFile()) {return false;}
    QFileInfo ImageState1_1(strImageState1_1);
    if(!ImageState1_1.isFile()) {return false;}
    QFileInfo ImageState2_0(strImageState2_0);
    if(!ImageState2_0.isFile()) {return false;}
    QFileInfo ImageState2_1(strImageState2_1);
    if(!ImageState2_1.isFile()) {return false;}
    return true;
}


bool mainwirieframwidget::loadAis(QList<KeyviaMainWireAIDataClass *> *ailist)
{
    int length = ailist->length();
    for(int i = 0 ; i < length  ; i ++)
    {
        if(i > 10)
        {
            //break;
            return false;
        }
        KeyviaMainWireAIDataClass *ai = ailist->at(i);
        if(!loadAi(ai ,i))
            return false;
    }
    return true;
}
void  mainwirieframwidget::loadSwitch(KeyviaMainWireSwitchDataClass *keyviaSwitch,int i)
{
    pBtnSwitch[i]->setVisible(true);
    pBtnSwitchList.append(pBtnSwitch[i]);



    QString image;
    if(bGatherMimicGroupFileStatus)
    {
        image = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+QString::number(keyviaSwitch->iBitmapGroup)+".0.0.png";
    }
    else if(bGatherMimicFileStatus)
    {
        image = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+".0.0.png";
    }
    else
    {
        image = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+".0.0.png";
    }
    QPixmap pixmap(image);

    QSize sizeBtn(pixmap.size().width()/**fScaleX*/ ,pixmap.size().height()/**fScaleY*/);

    QString strImageState0_0;
    QString strImageState0_1;
    QString strImageState1_0;
    QString strImageState1_1;
    QString strImageState2_0;
    QString strImageState2_1;


    if(bGatherMimicGroupFileStatus)
    {

        strImageState0_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorOff)+".0.png";
        strImageState0_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorOff)+".1.png";
        strImageState1_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorOn)+".0.png";
        strImageState1_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorOn)+".1.png";
        strImageState2_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorErr)+".0.png";
        strImageState2_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+ "."+ QString::number(keyviaSwitch->iBitmapGroup)+"."+QString::number(keyviaSwitch->iColorErr)+".1.png";

    }
    else if(bGatherMimicFileStatus)
    {
        strImageState0_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOff)+".0.png";
        strImageState0_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOff)+".1.png";
        strImageState1_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOn)+".0.png";
        strImageState1_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOn)+".1.png";
        strImageState2_0 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorErr)+".0.png";
        strImageState2_1 = sGatherMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorErr)+".1.png";

    }
    else
    {
        strImageState0_0 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOff)+".0.png";
        strImageState0_1 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOff)+".1.png";
        strImageState1_0 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOn)+".0.png";
        strImageState1_1 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorOn)+".1.png";
        strImageState2_0 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorErr)+".0.png";
        strImageState2_1 = sMimicPath + "/" + QString::number(keyviaSwitch->iBitmapType)+"."+QString::number(keyviaSwitch->iColorErr)+".1.png";

    }

    QPixmap pixmapState0_0;
    QPixmap pixmapState0_1;
    QPixmap pixmapState1_0;
    QPixmap pixmapState1_1;
    QPixmap pixmapState2_0;
    QPixmap pixmapState2_1;

    QImage qImageState0_0;
    QImage qImageState0_1;
    QImage qImageState1_0;
    QImage qImageState1_1;
    QImage qImageState2_0;
    QImage qImageState2_1;

    if(qImageState0_0.load(strImageState0_0))
    {
#ifdef KF_BGR_COLOR
        pixmapState0_0=QPixmap::fromImage(qImageState0_0.rgbSwapped());
#else
        pixmapState0_0=QPixmap::fromImage(qImageState0_0);
#endif
    }

    if(qImageState0_1.load(strImageState0_1))
    {
#ifdef KF_BGR_COLOR
        pixmapState0_1=QPixmap::fromImage(qImageState0_1.rgbSwapped());
#else
        pixmapState0_1=QPixmap::fromImage(qImageState0_1);
#endif
    }

    if(qImageState1_0.load(strImageState1_0))
    {
#ifdef KF_BGR_COLOR
        pixmapState1_0=QPixmap::fromImage(qImageState1_0.rgbSwapped());
#else
        pixmapState1_0=QPixmap::fromImage(qImageState1_0);
#endif
    }
    if(qImageState1_1.load(strImageState1_1))
    {
#ifdef KF_BGR_COLOR
        pixmapState1_1=QPixmap::fromImage(qImageState1_1.rgbSwapped());
#else
        pixmapState1_1=QPixmap::fromImage(qImageState1_1);
#endif
    }
    if(qImageState2_0.load(strImageState2_0))
    {
#ifdef KF_BGR_COLOR
        pixmapState2_0=QPixmap::fromImage(qImageState2_0.rgbSwapped());
#else
        pixmapState2_0=QPixmap::fromImage(qImageState2_0);
#endif
    }
    if(qImageState2_1.load(strImageState2_1))
    {
#ifdef KF_BGR_COLOR
        pixmapState2_1=QPixmap::fromImage(qImageState2_1.rgbSwapped());
#else
        pixmapState2_1=QPixmap::fromImage(qImageState2_1);
#endif
    }


    KeyviaSwitchsIcons[i].qIcon_state0.addPixmap(pixmapState0_0,QIcon::Normal);
    KeyviaSwitchsIcons[i].qIcon_state0.addPixmap(pixmapState0_1,QIcon::Active);
    KeyviaSwitchsIcons[i].qIcon_state1.addPixmap(pixmapState1_0,QIcon::Normal);
    KeyviaSwitchsIcons[i].qIcon_state1.addPixmap(pixmapState1_1,QIcon::Active);
    KeyviaSwitchsIcons[i].qIcon_state2.addPixmap(pixmapState2_0,QIcon::Normal);
    KeyviaSwitchsIcons[i].qIcon_state2.addPixmap(pixmapState2_1,QIcon::Active);

    setButtonIcon(pBtnSwitch[i],KeyviaSwitchsIcons[i].qIcon_state2);
    KeyviaSwitchsIcons[i].iCurrentState = 2;
    pBtnSwitch[i]->setHidden(true);

    pBtnSwitch[i]->setObjectName(QString::number(i));
    connect(pBtnSwitch[i],SIGNAL(clicked(bool)),this,SLOT(pBtnSwitchClicked()));

    pBtnSwitch[i]->setProperty("skipFocus",false);



    if(getDisableSet(keyviaSwitch))
    {
        //connect(pBtnSwitch[i],SIGNAL(clicked(bool)),this,SLOT(pBtnSwitchClicked()));
        pBtnSwitch[i]->setFocusPolicy(Qt::StrongFocus);
        pBtnSwitch[i]->setCheckable(true);

    }
    else
    {
        pBtnSwitch[i]->setFocusPolicy(Qt::NoFocus);
        pBtnSwitch[i]->setCheckable(false);
        disconnect(pBtnSwitch[i],SIGNAL(clicked(bool)),this,SLOT(pBtnSwitchClicked()));
        pBtnSwitch[i]->lower();
        pBtnSwitch[i]->setObjectName("NoFocus");
        pBtnSwitch[i]->setProperty("skipFocus",true);

    }
/*

    if( ( 4 == keyviaSwitch->iBitmapType)&&((0==keyviaSwitch->FocusDisable)))
    {
        connect(pBtnSwitch[i],SIGNAL(clicked(bool)),this,SLOT(pBtnSwitchClicked()));
        pBtnSwitch[i]->setFocusPolicy(Qt::StrongFocus);
        pBtnSwitch[i]->setCheckable(true);

    }

    else if (( 1 != keyviaSwitch->iBitmapType )||(0!=keyviaSwitch->FocusDisable))
    {
            pBtnSwitch[i]->setFocusPolicy(Qt::NoFocus);
            pBtnSwitch[i]->setCheckable(false);
            disconnect(pBtnSwitch[i],SIGNAL(clicked(bool)),this,SLOT(pBtnSwitchClicked()));
            pBtnSwitch[i]->lower();
            pBtnSwitch[i]->setObjectName("NoFocus");
            pBtnSwitch[i]->setProperty("skipFocus",true);
    }

*/
    QPoint pos = QPoint(((float)keyviaSwitch->x*fScaleX) ,
                        ((float)(keyviaSwitch->y*fScaleY+FIXH)) );

    pBtnSwitch[i]->setGeometry(pos.x(), pos.y(), pBtnSwitch[i]->width(), pBtnSwitch[i]->height());

    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");


    QFont ft;
    ft.setPointSize(NORMAL_TEXT_FT_SIZE);


    if(currentMPUVersionStrlist[0]!="V1")
    {
        pLabelSwitch[i]->setText("");
        pLabelSwitch[i]->setVisible(true);

        for(int ii=0;ii<moduleobject->HMIBILCConfigMapList.length();ii++)
        {
            if(keyviaSwitch->iBOType==moduleobject->HMIBILCConfigMapList.at(ii).wQn)
            {
                pLabelSwitch[i]->setText(QString(moduleobject->HMIBILCConfigMapList.at(ii).str));

               if((pLabelSwitch[i]->text().at(0)=='T')||((keyviaSwitch->iBitmapType==3)&&(keyviaSwitch->iBitmapGroup==2)))
                   pos = QPoint(((float)(keyviaSwitch->x)*fScaleX)-10,((float)(keyviaSwitch->y)*fScaleY+FIXH+4) );
               else
                   pos = QPoint(((float)(keyviaSwitch->x)*fScaleX-10),((float)(keyviaSwitch->y)*fScaleY+FIXH+5) );

            }
        }


        if((keyviaSwitch->NameX!=0)||(keyviaSwitch->NameY!=0)||(keyviaSwitch->NameFont!=0))
        {
            pos=QPoint(30+(float)(keyviaSwitch->NameX)*fScaleX,(float)(keyviaSwitch->NameY)*fScaleY+FIXH+12);
            ft.setPointSize(keyviaSwitch->NameFont-2);
        }

        pLabelSwitch[i]->setGeometry(pos.x()-30, pos.y(), 120, 40);
        pLabelSwitch[i]->setFont(ft);
        pLabelSwitch[i]->lower();

    }


    for (int ii=1;ii<pBtnMap.size();ii++)
    {
        if(pLabelSwitch[ii]->text().at(0)!='T')
            continue;


        for(int jj=pBtnMap.size();jj>ii;jj--)
        {
            if(pBtnMap[jj]==pBtnMap[ii])
            {
                if(pLabelSwitch[ii]->text().at(0)=='T')
                   pLabelSwitch[ii]->setVisible(false);
            }
        }
    }


    pBtnKeyviaSwitchIconList.append(KeyviaSwitchsIcons[i]);



}
bool mainwirieframwidget::getDisableSet(KeyviaMainWireSwitchDataClass *keyviaSwitch)
{

    if((0!=keyviaSwitch->FocusDisable))
        return false;

    if((4 == keyviaSwitch->iBitmapType))
        return true;

    if((1 == keyviaSwitch->iBitmapType))
        return true;

    return false;

}

bool mainwirieframwidget::loadAi(KeyviaMainWireAIDataClass *ai, int i)
{

    //KeyviaDebug() << "loadAi 1";
    pLabelAI[i]->setVisible(true);

    //KeyviaDebug() << "loadAi 2";
    pLabelAIList.append(pLabelAI[i]);
    //KeyviaDebug() << "loadAi 3";
    QPoint pos = QPoint(((float)ai->x*fScaleX) ,
                        ((float)(ai->y*fScaleY)+FIXH)  );
    //KeyviaDebug() << "loadAi 4";

    pLabelAI[i]->setGeometry(pos.x(), pos.y(), 200, 30);

    pLabelAI[i]->setHidden(true);
    //KeyviaDebug() << "loadAi 5";
    int start=0;
    try{
        if((ai->iAIId >= (moduleobject->KF130_RMList.length()) )&&(!bUsenIndex))
            throw start;

        QString strSymbol = moduleobject->KF130_RMList.at(ai->iAIId).strSymbol;
        QString strUnit = moduleobject->KF130_RMList.at(ai->iAIId).strUnit;
        QString text= strSymbol + QString("=%1").arg(i+1) + strUnit;
//     KeyviaDebug() << "loadAi 6"<<ai->iAIId;
        pLabelAI[i]->setText(text);


        int fontSize=ai->iFontSize;
        if(fontSize!=0)
        {
            QFont ft;
            ft.setPointSize(fontSize);
            pLabelAI[i]->setFont(ft);

            pLabelAI[i]->setGeometry(pos.x(), pos.y(), 340, 40);
        }
        else
        {
            QFont ft;
            ft.setPointSize(NORMAL_TEXT_FT_SIZE);
            pLabelAI[i]->setFont(ft);
        }


    }
    catch(int )
    {
        QMessageBox message(QMessageBox::Warning, "Warning", "RelayDisp.DAR is not match the mimic.", QMessageBox::Close,NULL);

        ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);


        if(message.exec() == QMessageBox::Close)
        {
            emit closeMimic();
            return false;
        }
    }
    return true;
}
void  mainwirieframwidget::showMimicFile(QString mimicName)      //显示主接线图
{
    //KeyviaDebug() << "showMimicFile(QString mimicName) 1";
    sMimicName = mimicName;
    sMimicPath = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH +sMimicName;

    //KeyviaDebug() << "showMimicFile(QString mimicName) 2";
    readxmlcfg(mainWireData,&sMimicName);
    //KeyviaDebug() << "showMimicFile(QString mimicName) 3";
    showScreen(mainWireData);
    //KeyviaDebug() << "showMimicFile(QString mimicName) 4";
    refreshLocalRemote();
}
void  mainwirieframwidget::setButtonBackImage(QPushButton *button,QString image,int sizeW, int sizeH)
{
    //163,163为原始分辨率，这里稍做了调整。
    QPixmap pixmap(image);
    QPixmap fitpixmap=pixmap.scaled(163,163).scaled(sizeW, sizeH, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    button->setIcon(QIcon(fitpixmap));
    button->setIconSize(QSize(sizeW,sizeH));
    button->setFlat(true);//就是这句能够实现按钮透明，用png图片时很有用
    button->setStyleSheet("border: 0px");//消除边框，取消点击效果
}
void  mainwirieframwidget::setButtonBackImage(QPushButton *button,QString image)
{

    QPixmap pixmap(image);

    button->setIcon(QIcon(pixmap));
    button->setIconSize(QSize(pixmap.width()*fScaleX,pixmap.height()*fScaleY));
    button->resize(QSize(pixmap.width()*fScaleX,pixmap.height()*fScaleY+FIXH));
    button->setFlat(true);//就是这句能够实现按钮透明，用png图片时很有用
    button->setStyleSheet("border: 0px");//消除边框，取消点击效果
}
void  mainwirieframwidget::setButtonIcon(QPushButton *button,QIcon icon)
{

    button->setIcon(icon);
    QSize l(480,640);
    QSize k = icon.actualSize(l);
    //    button->setIconSize(QSize(icon*fScaleX,pixmap.height()*fScaleY));
    //    button->resize(QSize(pixmap.width()*fScaleX,pixmap.height()*fScaleY));
    button->setIconSize(QSize(k.width()*fScaleX,k.height()*fScaleY));
    button->resize(QSize(k.width()*fScaleX,k.height()*fScaleY+FIXH));
    button->setFlat(true);//就是这句能够实现按钮透明，用png图片时很有用
    button->setStyleSheet("border: 0px");//消除边框，取消点击效果
}
void  mainwirieframwidget::timeDone()
{
    getMeasurement();
    getDI();
    getActiveGroup();
    //getHardWareInfo();
}
void  mainwirieframwidget::timeDone_Device()
{
    getHardWareInfo();
}
void  mainwirieframwidget::timeDone_Clearfocus()
{
    pInfo->setFocus();

}
void  mainwirieframwidget::getMeasurement()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETAI;

    message.data[0] = LOBYTE(0);
    message.data[1] = HIBYTE(0);
    message.data[2] = LOBYTE(wMeasurementCount);
    message.data[3] = HIBYTE(wMeasurementCount);
    emit sendMeasurementMessage(message);
}
void  mainwirieframwidget::getDI()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETBI;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wDICount);
    message.data[3] = HIBYTE(wDICount);
    emit sendDIMessage(message);
}
void  mainwirieframwidget::getActiveGroup()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETSETAREA;
    emit sendGetaActiveAreaMessage(message);
}
void  mainwirieframwidget::getHardWareInfo()
{
    //KeyviaDebug() << "wanted states";
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETHARDWAREINFO;

    emit sendGetHardWareInfoMessage(message);
}
void  mainwirieframwidget::writeMainWireBO(WORD   wBoId)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_MAINWIREINGBO;

    message.data[0] = 1;
    message.data[1] = LOBYTE((WORD)wBoId);
    message.data[2] = HIBYTE((WORD)wBoId);

    //WORD wTime = BOTable->item(i,2)->text().toUShort();
    WORD wTime = 500;
    message.data[3] = LOBYTE(wTime);
    message.data[4] = HIBYTE(wTime);

    emit sendMainWireBOMessage(message);
}
void  mainwirieframwidget::receiveMessage(TRXMessage message)
{

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;



    if(message.id == ID_GETAI)
    {
#if 1
        if(bDtailtheAIMessage)
            return;
        bDtailtheAIMessage = true;
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wMeasurementCount) || (0x20 == (data[10]&0x20)))
        {
            bDtailtheAIMessage = false;
            return;
        }


        long lRMValue;
        double dRMValue;
        QString strRMValue;
        WORD    wDec;
        int     aiId  =0;
        if(ailist == NULL )
        {
            bDtailtheAIMessage = false;
            return;
        }
        int length = ailist->length();

        for(int i = 0 ; i < length ; i ++)
        {

            if(pLabelAI[i]->isHidden())
                pLabelAI[i]->setHidden(false);
            aiId = ailist->at(i)->iAIId;
            //KeyviaDebug() << "aiId" <<QString::number(aiId);
            if((aiId >= moduleobject->KF130_RMList.length())&&(!bUsenIndex))
            {
                QMessageBox message(QMessageBox::Warning, "Warning", "RelayDisp.DAR is not match the mimic.", QMessageBox::Close,NULL);

                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);

                if(message.exec() == QMessageBox::Close)
                {
                    emit closeMimic();
                    break;
                }
            }

            wDec = moduleobject->KF130_RMList.at(aiId).wDec;

            memcpy(&lRMValue, data.data()+ 5 *aiId + 17, 4);

            dRMValue = (float)lRMValue;
            for (int j = 0; j < wDec; j++)
            {
                dRMValue = dRMValue/10;
            }

            switch(wDec)
            {
            case 0:
                strRMValue =  QString::number(dRMValue, 'f', 0);
                break;
            case 1:
                strRMValue =  QString::number(dRMValue, 'f', 1);
                break;
            case 2:
                strRMValue =  QString::number(dRMValue, 'f', 2);
                break;
            case 3:
                strRMValue =  QString::number(dRMValue, 'f', 3);
                break;
            case 4:
                strRMValue =  QString::number(dRMValue, 'f', 4);
                break;
            default:
                strRMValue =  QString::number(dRMValue, 'f', 5);
                break;
            }


            QString strSymbol = moduleobject->KF130_RMList.at(aiId).strSymbol;
            QString strUnit = moduleobject->KF130_RMList.at(aiId).strUnit;
            QString text= strSymbol + QString("=")+ strRMValue+ strUnit;
            pLabelAI[i]->setText(text);


        }
        bDtailtheAIMessage = false;
#endif
    }
    if(message.id == ID_GETBI)
    {
#if 1
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);
        if ((wStart != 0)|| (wCount != wDICount) || (0x20 == (data[10]&0x20)))
        {
            return;
        }


        BYTE  bValueOn;
        BYTE  bValueOff;
        //bool  bNegative = false;
        if(switchlist == NULL )
            return;

        int length = switchlist->length();
        for(int i = 0 ; i < length ; i ++)
        {
            if(pBtnSwitch[i]->isHidden())
                pBtnSwitch[i]->setHidden(false);
            KeyviaMainWireSwitchDataClass *keyviaswitch = switchlist->at(i);
            //            if(0 == keyviaswitch->iNegative)
            //                bNegative = false;
            //            else
            //                bNegative = true;

            //KeyviaDebug() << "keyviaswitch->iBIOnId" << QString::number(keyviaswitch->iBIOnId);
            //KeyviaDebug() << "keyviaswitch->iBIOffId" << QString::number(keyviaswitch->iBIOffId);
            if( 0 == keyviaswitch->iBIType)
            {
                setButtonIcon(pBtnSwitch[i],KeyviaSwitchsIcons[i].qIcon_state0); //red
                KeyviaSwitchsIcons[i].iCurrentState = 0;

                pBtnSwitch[i]->setProperty("iCurrentState",0);
            }
            else if( 1 == keyviaswitch->iBIType)
            {
                bValueOn = data[keyviaswitch->iBIOnId+17];

                //状态
                if(0x01 == ((bValueOn>>7)&0x01))
                {
                    setButtonIcon(pBtnSwitch[i],KeyviaSwitchsIcons[i].qIcon_state1); //green
                    KeyviaSwitchsIcons[i].iCurrentState = 1;
                    pBtnSwitch[i]->setProperty("iCurrentState",1);
                }
                else
                {
                    setButtonIcon(pBtnSwitch[i],KeyviaSwitchsIcons[i].qIcon_state0); //red
                    KeyviaSwitchsIcons[i].iCurrentState = 0;
                    pBtnSwitch[i]->setProperty("iCurrentState",0);
                }

            }
            else if( 2 == keyviaswitch->iBIType)
            {
                bValueOn = data[keyviaswitch->iBIOnId+17];
                bValueOff = data[keyviaswitch->iBIOffId+17];
                //KeyviaDebug() << "bValueOn" << QString::number(bValueOn);
                //KeyviaDebug() << "bValueOff" << QString::number(bValueOff);
                //状态
                if((0x01 == ((bValueOn>>7)&0x01) ) && (0x00 == ((bValueOff>>7)&0x01) ))
                {
                    setButtonIcon(pBtnSwitch[i],KeyviaSwitchsIcons[i].qIcon_state1); //green
                    KeyviaSwitchsIcons[i].iCurrentState = 1;
                    pBtnSwitch[i]->setProperty("iCurrentState",1);
                    //KeyviaDebug() << "KeyviaSwitchsIcons[i].iCurrentState = 1";
                    //KeyviaDebug() << "KeyviaSwitchsIcons[i].iCurrentState" << QString::number(KeyviaSwitchsIcons[i].iCurrentState);
                }
                else if((0x0 == ((bValueOn>>7)&0x01) ) && (0x01 == ((bValueOff>>7)&0x01) ))
                {
                    setButtonIcon(pBtnSwitch[i],KeyviaSwitchsIcons[i].qIcon_state0); //red
                    KeyviaSwitchsIcons[i].iCurrentState = 0;
                    pBtnSwitch[i]->setProperty("iCurrentState",0);
                    //KeyviaDebug() << "KeyviaSwitchsIcons[i].iCurrentState = 0";
                }
                else
                {

                    setButtonIcon(pBtnSwitch[i],KeyviaSwitchsIcons[i].qIcon_state2); //yellow
                    KeyviaSwitchsIcons[i].iCurrentState = 2;
                    pBtnSwitch[i]->setProperty("iCurrentState",2);

                    //KeyviaDebug() << "KeyviaSwitchsIcons[i].iCurrentState = 2";
                }

            }
        }
#endif
    }
    if(message.id == ID_GETSETAREA)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            //ui->label->setText(tr("Read group failed."));
            return;
        }

        wActiveArea = MAKEWORD(data[13], data[14]) +1;

        pActiveGroup->setText(tr("Activate group:")+QString::number(wActiveArea));

    }
    if(message.id == ID_GETHARDWAREINFO)
    {
        QByteArray data = message.data;
        //串口端口配置
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        WORD tmpWord = 0;
        float tmpFloatWord = 0;

        tmpWord = MAKEWORD(data[13],data[14]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
            tmpFloatWord = ((float)tmpWord) * 0.01;

        pTemputerl->setText(tr("Temperature: ")+QString::number(tmpFloatWord,'f',1) +"°C");

    }



}
void  mainwirieframwidget::pBtnSwitchClicked()
{
    QPushButton * switchbutton;
    int i = 0;
    foreach(switchbutton,pBtnSwitchList)
    {
        if(( QPushButton * )sender() == switchbutton)
            break;
        i++;
    }

    int currentState = KeyviaSwitchsIcons[i].iCurrentState;
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();

    if(1 == iLocal_Remote )
    {
        QMessageBox::information(this,NULL,tr("Cannot control in Remote state."),QMessageBox::Ok);

        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    QString strOpenIdName;
    QString strCloseIdName;


    if((switchlist->at(i)->iBOOpenId >= moduleobject->KF130_BIList.length())&&(WORD(switchlist->at(i)->iBOOpenId)!=65535)&&(!bUsenIndex))
    {
        QMessageBox message(QMessageBox::Warning, "Warning", "RelayDisp.DAR is not match the mimic.", QMessageBox::Close,NULL);
        ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
        if(message.exec() == QMessageBox::Close)
        {
            emit closeMimic();
            return;
        }
    }

    if(switchlist->at(i)->iBitmapType==4)
    {
        if(currentState == 2) //yellow
        {
            if(65535 == WORD(switchlist->at(i)->iBOOpenId))
            {
                //不能设置
                showInfo(tr("Can not set the Disconnector"));
                return;
            }
            if(bVisableMimicOpConfirmCheckBox)
            {
                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Set the Disconnector:OPEN now?"), QMessageBox::Yes | QMessageBox::No, NULL);
                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
                messagea->setFixedWidth(360);
                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));
                messagea->button(QMessageBox::No)->setFocus();
                messagea->button(QMessageBox::Yes)->setFixedSize(100,45);
                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setFixedSize(100,45);
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                QTimer::singleShot(30000,messagea,SLOT(close()));
                bshowMimicControlConfrim=true;
                if(messagea->exec() != QMessageBox::Yes)
                {
                    bshowMimicControlConfrim=false;
                    QTimer::singleShot(500,pInfo,SLOT(setFocus()));
                    return;
                }
                bshowMimicControlConfrim=false;
            } else
            {
                QTimer::singleShot(500,pInfo,SLOT(setFocus()));
            }


            writeMainWireBO(switchlist->at(i)->iBOOpenId);
            //设置为分闸
            showInfo(tr("Set the Disconnector:OPEN"));


            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+103,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+104,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        }
        else if(currentState == 1) //red
        {   //当前合闸.控制发送分闸
            if(65535 == WORD(switchlist->at(i)->iBOOpenId))
            {
                //不能设置
                showInfo(tr("Can not set the Disconnector"));
                return;
            }
            if(bVisableMimicOpConfirmCheckBox)
            {


                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Set the Disconnector:OPEN now?"), QMessageBox::Yes | QMessageBox::No, NULL);
                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
                messagea->setFixedWidth(360);
                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));
                messagea->button(QMessageBox::Yes)->setFixedSize(100,45);
                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setFixedSize(100,45);
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                QTimer::singleShot(30000,messagea,SLOT(close()));
                messagea->button(QMessageBox::No)->setFocus();
                bshowMimicControlConfrim=true;
                if(messagea->exec() != QMessageBox::Yes)
                {
                    bshowMimicControlConfrim=false;
                    QTimer::singleShot(500,pInfo,SLOT(setFocus()));
                    return;
                }
                bshowMimicControlConfrim=false;
            } else
            {
                QTimer::singleShot(500,pInfo,SLOT(setFocus()));
            }

            writeMainWireBO(switchlist->at(i)->iBOOpenId);
            //设置为分闸
            showInfo(tr("Set the Disconnector:OPEN"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+103,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+104,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        }
        else if(currentState == 0) //green
        {   //当前分闸,控制发送合闸
            if(65535 == WORD(switchlist->at(i)->iBOCloseId))
            {
                //不能设置
                showInfo(tr("Can not set the Disconnector"));
                return;
            }
            if(bVisableMimicOpConfirmCheckBox)
            {
                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Set the Disconnector:CLOSE now?"), QMessageBox::Yes | QMessageBox::No, NULL);
                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
                messagea->setFixedWidth(360);
                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));
                messagea->button(QMessageBox::No)->setFocus();
                messagea->button(QMessageBox::Yes)->setFixedSize(100,45);
                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setFixedSize(100,45);
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                QTimer::singleShot(30000,messagea,SLOT(close()));
                bshowMimicControlConfrim=true;
                if(messagea->exec() != QMessageBox::Yes)
                {
                    bshowMimicControlConfrim=false;
                    QTimer::singleShot(500,pInfo,SLOT(setFocus()));
                    return;
                }
                bshowMimicControlConfrim=false;
            } else
            {
                QTimer::singleShot(500,pInfo,SLOT(setFocus()));
            }

            writeMainWireBO(switchlist->at(i)->iBOCloseId);
            //设置为合闸
            showInfo(tr("Set the Disconnector:CLOSE"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+103,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+105,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        }
    }
    else
    {
        if(currentState == 2) //yellow
        {

            if(65535 == WORD(switchlist->at(i)->iBOOpenId))
            {
                //不能设置
                showInfo(tr("Can not set the Break"));
                return;
            }

            if(bVisableMimicOpConfirmCheckBox)
            {

                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Set the Break:OPEN now?"), QMessageBox::Yes | QMessageBox::No, NULL);
                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));
                messagea->button(QMessageBox::No)->setFocus();
                messagea->button(QMessageBox::Yes)->setFixedSize(100,45);
                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setFixedSize(100,45);
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                QTimer::singleShot(30000,messagea,SLOT(close()));
                bshowMimicControlConfrim=true;
                if(messagea->exec() != QMessageBox::Yes)
                {
                    bshowMimicControlConfrim=false;
                    QTimer::singleShot(500,pInfo,SLOT(setFocus()));
                    return;
                }
                bshowMimicControlConfrim=false;
            } else
            {
                QTimer::singleShot(500,pInfo,SLOT(setFocus()));
            }
            writeMainWireBO(switchlist->at(i)->iBOOpenId);
            //设置为分闸
            showInfo(tr("Set the Break:OPEN"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+103,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+106,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


        }
        else if(currentState == 1) //red
        {   //当前合闸.控制发送分闸
            if(65535 == WORD(switchlist->at(i)->iBOOpenId))
            {
                //不能设置
                showInfo(tr("Can not set the Break"));
                return;
            }
            if(bVisableMimicOpConfirmCheckBox)
            {
                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Set the Break:OPEN now?"), QMessageBox::Yes | QMessageBox::No, NULL);
                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));
                messagea->button(QMessageBox::No)->setFocus();

                messagea->button(QMessageBox::Yes)->setFixedSize(100,45);
                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setFixedSize(100,45);
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");

                QTimer::singleShot(30000,messagea,SLOT(close()));
                bshowMimicControlConfrim=true;
                if(messagea->exec() != QMessageBox::Yes)
                {
                    bshowMimicControlConfrim=false;
                    QTimer::singleShot(500,pInfo,SLOT(setFocus()));
                    return;
                }
                bshowMimicControlConfrim=false;
            } else
            {
                QTimer::singleShot(500,pInfo,SLOT(setFocus()));
            }

            writeMainWireBO(switchlist->at(i)->iBOOpenId);
            //设置为分闸
            showInfo(tr("Set the Break:OPEN"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+103,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+106,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        }
        else if(currentState == 0) //green
        {   //当前分闸,控制发送合闸
            if(65535 == WORD(switchlist->at(i)->iBOCloseId))
            {
                //不能设置
                showInfo(tr("Can not set the Break"));
                return;
            }
            if(bVisableMimicOpConfirmCheckBox)
            {


                QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("Set the Break:CLOSE now?"), QMessageBox::Yes | QMessageBox::No, NULL);
                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
                messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
                messagea->button(QMessageBox::No)->setText(tr("No"));
                messagea->button(QMessageBox::No)->setFocus();
                messagea->button(QMessageBox::Yes)->setFixedSize(100,45);
                messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                messagea->button(QMessageBox::No)->setFixedSize(100,45);
                messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
                QTimer::singleShot(30000,messagea,SLOT(close()));
                bshowMimicControlConfrim=true;
                if(messagea->exec() != QMessageBox::Yes)
                {
                    bshowMimicControlConfrim=false;
                    QTimer::singleShot(500,pInfo,SLOT(setFocus()));
                    return;
                }
                bshowMimicControlConfrim=false;
            } else
            {
                QTimer::singleShot(500,pInfo,SLOT(setFocus()));
            }

            writeMainWireBO(switchlist->at(i)->iBOCloseId);
            //设置为合闸
            showInfo(tr("Set the Break:CLOSE"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+103,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+107,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        }
    }

    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
}

void mainwirieframwidget::pressCancel()
{
    b_returnBecauseTimeout=true;
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    QKeyEvent Key2(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
    QCoreApplication::sendEvent(this, &Key2);

}
void  mainwirieframwidget::KeyIClicked()
{

    if(bshowMimicControlConfrim)
        return;


    QPushButton * switchbutton;
    int i = 0;
    foreach(switchbutton,pBtnSwitchList)
    {

        if(( QPushButton * )(this->focusWidget() ) == switchbutton)
            break;
        i++;
    }
    if(pBtnSwitchList.length() == i)
        return;
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();

    if(1 == iLocal_Remote )
    {
        QMessageBox::information(NULL,NULL,tr("Cannot control in Remote state."),QMessageBox::Ok);

        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    int currentState = KeyviaSwitchsIcons[i].iCurrentState;

    if(1==switchlist->at(i)->iBitmapType)
    {
        if(currentState == 2) //yellow
        {
            //控制发送合闸
            if(65535 == WORD(switchlist->at(i)->iBOCloseId))
            {
                showInfo(tr("Can not set the Break"));
                return;
            }
            writeMainWireBO(switchlist->at(i)->iBOCloseId);
            showInfo(tr("Set the Break:CLOSE"));
        }
        else
        {
            //控制发送合闸
            if(65535 == WORD(switchlist->at(i)->iBOCloseId))
            {

                showInfo(tr("Can not set the Break"));
                return;
            }
            writeMainWireBO(switchlist->at(i)->iBOCloseId);
            showInfo(tr("Set the Break:CLOSE"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+108,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+109,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


        }
    }
    else     if(4==switchlist->at(i)->iBitmapType)
    {
        if(currentState == 2) //yellow
        {
            //控制发送合闸
            if(65535 == WORD(switchlist->at(i)->iBOCloseId))
            {
                showInfo(tr("Can not set the Disconnector"));
                return;
            }
            writeMainWireBO(switchlist->at(i)->iBOCloseId);
            showInfo(tr("Set the Disconnector:CLOSE"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+108,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+110,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

//            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(1,tr("Key I Clicked"),tr("Set the Disconnector:CLOSE"));
        }
        else
        {
            //控制发送合闸
            if(65535 == WORD(switchlist->at(i)->iBOCloseId))
            {

                showInfo(tr("Can not set the Disconnector"));
                return;
            }
            writeMainWireBO(switchlist->at(i)->iBOCloseId);
            showInfo(tr("Set the Disconnector:CLOSE"));
//            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(1,tr("Key I Clicked"),tr("Set the Disconnector:CLOSE"));
            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+108,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+110,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
        }
    }
}
void  mainwirieframwidget::KeyOClicked()
{

    if(bshowMimicControlConfrim)
        return;

    QPushButton * switchbutton;
    int i = 0;
    foreach(switchbutton,pBtnSwitchList)
    {

        if(( QPushButton * )(this->focusWidget())  == switchbutton)
            break;
        i++;
    }
    if(pBtnSwitchList.length() == i)
        return;
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();

    if(1 == iLocal_Remote )
    {
        QMessageBox::information(this,NULL,tr("Cannot control in Remote state."),QMessageBox::Ok);
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
        return;
    }

    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    int currentState = KeyviaSwitchsIcons[i].iCurrentState;

    if(1==switchlist->at(i)->iBitmapType)
    {
        if(currentState == 2) //yellow
        {
            if(65535 == WORD(switchlist->at(i)->iBOOpenId))
            {
                showInfo(tr("Can not set the Break"));
                return;
            }
            writeMainWireBO(switchlist->at(i)->iBOOpenId);
            showInfo(tr("Set the Break:OPEN"));
//            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(1,tr("Key O Clicked"),tr("Set the Break:OPEN"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+111,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+106,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

        }
        else
        {   //控制发送分闸
            if(65535 == WORD(switchlist->at(i)->iBOOpenId))
            {
                showInfo(tr("Can not set the Break"));
                return;
            }
            writeMainWireBO(switchlist->at(i)->iBOOpenId);
            showInfo(tr("Set the Break:OPEN"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+111,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+106,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

//            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(1,tr("Key O Clicked"),tr("Set the Break:OPEN"));
        }
    }
    else     if(4==switchlist->at(i)->iBitmapType)
    {
        if(currentState == 2) //yellow
        {
            if(65535 == WORD(switchlist->at(i)->iBOOpenId))
            {
                showInfo(tr("Can not set the Disconnector"));
                return;
            }
            writeMainWireBO(switchlist->at(i)->iBOOpenId);
            showInfo(tr("Set the Disconnector :OPEN"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+111,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+110,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


//            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(1,tr("Key O Clicked"),tr("Set the Disconnector :OPEN"));

        }
        else
        {   //控制发送分闸
            if(65535 == WORD(switchlist->at(i)->iBOOpenId))
            {
                showInfo(tr("Can not set the Disconnector"));
                return;
            }
            writeMainWireBO(switchlist->at(i)->iBOOpenId);
            showInfo(tr("Set the Disconnector:OPEN"));

            QByteArray title;
            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+111,0,"",0));

            QByteArray log;
            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+110,0,"",0));

            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

//            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(1,tr("Key O Clicked"),tr("Set the Disconnector:OPEN"));
        }
    }

}
void  mainwirieframwidget::receiveKeyEvent( input_event ev)
{
    //捕获释放态
    if(ev.value != 0) return ;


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
        emit KeyIClickedSignal();
        break;
    case KEY_OPEN:
        emit KeyOClickedSignal();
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

        if(!pInfo->hasFocus())
            break;

        if(pInfo == ((QLabel *)focusWidget())  )
            emit closeMimic();
        break;
    case KEY_FRAMEBACK:
        break;
    case KEY_TAB:
        emit TabPressed();
        break;
    default:
        return;
    }

}
void  mainwirieframwidget::receiveKeyEvent2()
{
    KeyviaDebug() << "ev.type:";
}

void  mainwirieframwidget::showInfo(QString info)
{
    this->pInfo->setText(info);
    QTimer::singleShot(1000,this,SLOT(showNoInfo()));
}
void  mainwirieframwidget::showNoInfo()
{
    this->pInfo->setText("");
    pInfo->setFocus();
}
void  mainwirieframwidget::setSwitchLocalRemoteState(int state)
{
    QPalette pal_green(this->palette());
    QPalette pal_gray(this->palette());
    pal_green.setBrush(QPalette::Background,QBrush(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteGreen));
    pal_gray.setBrush(QPalette::Background,QBrush(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteGray));

#ifdef Q_OS_WIN
    pLightLocal->setVisible(false);
    pLightRemote->setVisible(false);
    pBtnLocal_Remote->setVisible(false);
    pLightRemoteText->setVisible(false);
    pLightLocalText->setVisible(false);
    return;
#endif

    switch (state)
    {
    case 0:
        pBtnLocal_Remote->setIcon(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteL);
        pLightLocal->setPalette(pal_green);
        pLightRemote->setPalette(pal_gray);
        pBtnLocal_Remote->setEnabled(true);
        break;
    case 1:
        pBtnLocal_Remote->setIcon(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteR);
        pLightLocal->setPalette(pal_gray);
        pLightRemote->setPalette(pal_green);
        pBtnLocal_Remote->setEnabled(true);
        break;
    case 2:
        pBtnLocal_Remote->setIcon(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteL);
        pBtnLocal_Remote->setEnabled(false);
        break;
    case 3:
        pBtnLocal_Remote->setIcon(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteR);
        pBtnLocal_Remote->setEnabled(false);
        break;
    case 4:

        pLightLocal->setPalette(pal_gray);
        pLightRemote->setPalette(pal_gray);
        pBtnLocal_Remote->setIcon(((MainWindow *)(pKeyviaMainWindow))->PixmapLocalRemoteR);
        pBtnLocal_Remote->setEnabled(false);
        break;
    default:
        pBtnLocal_Remote->setEnabled(false);
    }
}
void  mainwirieframwidget::OnPbtnSwitchLocalRemoteClicked()
{
    if(pBtnLocal_Remote != ((QPushButton *)focusWidget())  )
        return;

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    QMessageBox *messagea = new QMessageBox(QMessageBox::NoIcon, "Warning", tr("switch Local/Remote now?"), QMessageBox::Yes | QMessageBox::No, NULL);
    ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(messagea);
    messagea->button(QMessageBox::Yes)->setText(tr("Yes"));
    messagea->button(QMessageBox::No)->setText(tr("No"));

    messagea->button(QMessageBox::Yes)->setFixedSize(100,45);
    messagea->button(QMessageBox::Yes)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    messagea->button(QMessageBox::No)->setFixedSize(100,45);
    messagea->button(QMessageBox::No)->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");

    QTimer::singleShot(30000,messagea,SLOT(close()));
    messagea->button(QMessageBox::No)->setFocus();
    if(messagea->exec() != QMessageBox::Yes)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
        //pInfo->setFocus();

        QTimer::singleShot(500,pInfo,SLOT(setFocus()));


        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    QTimer::singleShot(500,pInfo,SLOT(setFocus()));
    //pInfo->setFocus();

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETREMOTELOCAL;
    message.data[0] = 0x09;
    if(true == bHaveGetLocalRemote && 1 == iLocal_Remote)
    {
        setSwitchLocalRemoteState(0);
        message.data[1] = 0x0;

        QByteArray title;
        QByteArray log;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+116,0,"",0));
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+117,0,"",0));
        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
    }
    else
    {
        setSwitchLocalRemoteState(1);
        message.data[1] = 0x01;

        QByteArray title;
        QByteArray log;
        title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+116,0,"",0));
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+118,0,"",0));
        emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
    }
    emit sendSetRemoteLocalMessage(message);
}
void  mainwirieframwidget::refreshLocalRemote()
{
    if(true == bHaveGetLocalRemote)
    {
        if(0 == iLocal_Remote)
        {
            setSwitchLocalRemoteState(0);   
        }
        else if(1 == iLocal_Remote)
        {

            setSwitchLocalRemoteState(1);
        }
        else
        {
            setSwitchLocalRemoteState(4);
        }
    }
    else
    {
        setSwitchLocalRemoteState(4);
    }

//    if(bHaveGetControlModeLocalRemote)
//    {
//        if(1 != iControlModeLocalRemote)
//            pBtnLocal_Remote->setEnabled(false);
//        else
//            pBtnLocal_Remote->setEnabled(true);
//    }

}
void  mainwirieframwidget::refreshLocalRemoteControlMode()
{

#ifdef Q_OS_WIN
    return;
#endif
    if(true == bHaveGetControlModeLocalRemote)
    {
        pBtnLocal_Remote->setVisible(bVisableLocalRemoteSwitch);
        pLightRemote->setVisible(bVisableLocalRemoteLed);
        pLightLocal->setVisible(bVisableLocalRemoteLed);
        pLightRemoteText->setVisible(bVisableLocalRemoteLed);
        pLightLocalText->setVisible(bVisableLocalRemoteLed);

        if(1 != iControlModeLocalRemote)
            pBtnLocal_Remote->setEnabled(false);
    }
    else
    {
        pBtnLocal_Remote->setVisible(false);
        pLightRemote->setVisible(false);
        pLightLocal->setVisible(false);
        pLightRemoteText->setVisible(false);
        pLightLocalText->setVisible(false);
    }
}
void  mainwirieframwidget::test(TFileTransmitMessage l)
{
    (void)l;
    KeyviaDebug() <<"test";
}

bool  mainwirieframwidget::eventFilter(QObject *watched, QEvent *event)
{
    if(watched->objectName()=="pBtnLocal_Remote")
    {
        if(event->type() == QEvent::FocusIn)
        {
            emit FocusInEvent();
        }

        if(event->type() == QEvent::FocusOut)
        {
            emit FocusOutEvent();
        }
    }
    else
    {
        if((event->type() == QEvent::FocusIn)||(event->type() == QEvent::FocusOut))
        {
            getMeasurement();
            getDI();
            getActiveGroup();
        }
    }

    return QWidget::eventFilter(watched,event);
}

void mainwirieframwidget::showUrgentMessage(QString messagestr)
{
    QString setStyleSheetstr;

#ifdef Q_OS_LINUX
    setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200);}";
#else
    setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80);}";
#endif

    urgentMessageFromReport->setText(messagestr);
    urgentMessageFromReport->show();

    if(urgentMessageList.isEmpty())
    {
        emit urgentMessageListisEmptySignal();
    }

}
void mainwirieframwidget::refreshUrgentMessageByQueuen()
{
    if(urgentMessageList.isEmpty())
    {
        return;
    }

    QString temp=urgentMessageList.at(0);
    urgentMessageList.removeAt(0);
    showUrgentMessage(temp);

}
void mainwirieframwidget::closeUrgentMessage()
{
    urgentMessageFromReport->hide();

}
void mainwirieframwidget::repaintThis()
{
    this->repaint();
}
