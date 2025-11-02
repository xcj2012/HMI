#include "mainwiriefram.h"
#include "xml/xml.h"
//#include "global/global.h"
#ifdef Q_OS_LINUX
#define KF_BGR_COLOR
#else
#ifdef KF_BGR_COLOR
#undef KF_BGR_COLOR
#endif
#endif


/*******************************************
 * showed on the page 'configuration->mimic' selections
 *
 *
 *
 *
 *******************************************/
MainWirieFram::MainWirieFram(QWidget *parent) :
    QWidget(parent)
{
    bshownDetails=false;
    bEnterBoxByTouchIneventFilter=false;
    QVBoxLayout *mainVLayout = new QVBoxLayout(this);
    setContentsMargins(0,0,0,0);
    mainVLayout->setContentsMargins(0,0,0,0);
    bshowNoteBox=false;
    bmpHeight = 540 ;
    bmpWidth = 480;
    fScaleX = 1;
    fScaleY = 540.0/640.0;

    setLayout(mainVLayout);
    backPic = new QLabel(this);

    QHBoxLayout *mimicHlayout = new QHBoxLayout();
    mimicHlayout->setSpacing(0);
    mimicHlayout->addStretch();
    mimicHlayout->addWidget(backPic);
    mimicHlayout->addStretch();

    mainVLayout->setSpacing(0);
    mainVLayout->addLayout(mimicHlayout);
    mainVLayout->addStretch();

    pBtnsHLayout = new QHBoxLayout();
    pBtnsHLayoutdetails = new QHBoxLayout();
    pBtnLeft = new QPushButton(this);
    pBtnRight = new QPushButton(this);
    pBtnSave = new QPushButton(this);
    pBtnDel = new QPushButton(this);
    pBtnCancle = new QPushButton(this);
    pBtnsHLayout->addWidget(pBtnLeft);
    pBtnsHLayout->addSpacing(40);
    pBtnsHLayout->addWidget(pBtnSave);
    pBtnsHLayout->addWidget(pBtnDel);
    pBtnsHLayout->addWidget(pBtnCancle);
    pBtnsHLayout->addSpacing(40);
    pBtnsHLayout->addWidget(pBtnRight);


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

/*the limit of elements number is 'MAXSHOWN'*/
    for(int i=0;i<MAXSHOWN;i++)
    {
        strType[i]="";
        strBIBO[i]="";

        pBITypeInfoStr[i] ="";
        pTypeNumber[i]=0;
        pBtnBIBO[i]=new QPushButton(this);
        pBtnInfo[i]=new QLabel(this);
        pBtnInfo[i]->setFixedWidth(120);
        pBtnInfo[i]->setFocusPolicy(Qt::NoFocus);
#ifdef Q_OS_LINUX
    pBtnBIBO[i]->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnBIBO[i]->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
        pBtnBIBO[i]->setHidden(true);
        pBtnInfo[i]->setHidden(true);
        pBtnInfo[i]->setPalette(pa);
        pBtnInfo[i]->setFixedHeight(40);
        pBtnBIBO[i]->setObjectName(QString::number(i));
        pBtnBIBO[i]->installEventFilter(this);

        QStringList currentMPUVersionStrlist;
        currentMPUVersionStrlist=iMPUVersionStr.split(".");

        pBtnBIBO[i]->setFlat(true);


        connect(pBtnBIBO[i],SIGNAL(clicked(bool)),this,SLOT(showNoteBox()));
    }

    for(int i = 0 ; i < 10 ;i ++)
    {
        pLabelAI[i] = new QLabel(this);
        pLabelAI[i]->setVisible(false);

        pLabelAI[i]->setFont(ft);
        pLabelAI[i]->setPalette(pa);
    }


    pBtndetail=new QPushButton(this);

    pBtnBack=new QPushButton(this);


    pBtnsHLayoutdetails->addSpacing(395);
    pBtnsHLayoutdetails->addWidget(pBtndetail);
    pBtnsHLayoutdetails->addWidget(pBtnBack);

    pBtndetail->setFixedHeight(40);
    pBtndetail->setText(tr("Details"));
    pBtndetail->setObjectName("Details");
    pBtndetail->setHidden(true);

    pBtnBack->setFixedHeight(40);
    pBtnBack->setText(tr("Back"));
    pBtnBack->setObjectName("Back");
    pBtnBack->setHidden(true);

    mainVLayout->addStretch();
    mainVLayout->addLayout(pBtnsHLayoutdetails);
    mainVLayout->addStretch();
    mainVLayout->addLayout(pBtnsHLayout);
    backPic->resize(bmpWidth,bmpHeight);
    backPic->setScaledContents(true); //设置属性为自动调节label大小

    pBtnLeft->setFixedHeight(40);
    pBtnRight->setFixedHeight(40);
    pBtnSave->setFixedHeight(40);
    pBtnDel->setFixedHeight(40);
    pBtnCancle->setFixedHeight(40);
    pBtnLeft->setText("<<");
    pBtnRight->setText(">>");
    pBtnSave->setText(tr("OK"));
    pBtnDel->setText(tr("DELETE"));
    pBtnCancle->setText(tr("RETURN"));


    setTabOrder(pBtnLeft,pBtnSave);
    setTabOrder(pBtnSave,pBtnDel);
    setTabOrder(pBtnDel,pBtnCancle);
    setTabOrder(pBtnCancle,pBtnRight);

    notebox = new KeyviaNoteBox2(this);
    if(MPUVersion==2)
     notebox->setGeometry(250,0,230,340);
    else
     notebox->setGeometry(250,0,230,300);
    notebox->hide();
    notebox->pBtnCancle->installEventFilter(this);


    info = new QLabel(this);
    info->setText("");
    mainVLayout->addWidget(info);
    info->setAlignment(Qt::AlignHCenter);
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    info->setPalette(paWhite);

    currentOfPbtn=0;
    countOfPbtn=0;
#ifdef Q_OS_LINUX
    pBtnLeft->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnRight->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnDel->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnCancle->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtndetail->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnBack->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnLeft->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnRight->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnDel->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnCancle->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtndetail->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnBack->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

}
/*************************************************
 * load BackGround image by fixed width and heigth
 *
 *
 *
 *
 *
 *
 *************************************************/
void  MainWirieFram::loadMainBmp(QString *bmpPath)
{

    QString bmpfileMD5 ;

    QString bmpfile =*bmpPath;
    int dotcut=bmpfile.indexOf("/mimic/");
    QString fileName=bmpfile.right(bmpfile.length()-dotcut-7).mid(0,bmpfile.length()-dotcut-7-4);

    KeyviaMainWireFrameDataClass *pdataclassTmp = new KeyviaMainWireFrameDataClass();
    xml *myxml = new xml();
    if(false == myxml->readWidgetCfg(fileName,MAINWIREFRAMETTYPE,pdataclassTmp))
        qWarning() << "load config File:" + fileName + " fail.Use default cfg.";
    else
        bmpfileMD5 = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH +"public/"+pdataclassTmp->sImgMD5;

    delete myxml;

    bmpfile.insert(dotcut+6,"/"+fileName);

    QFile fileTemp(bmpfile);
    if(!fileTemp.exists())
    {
        if(bmpfile.mid(bmpfile.length()-3,3)=="PNG")
            bmpfile=bmpfile.mid(0,bmpfile.length()-3)+"png";
         else
            bmpfile=bmpfile.mid(0,bmpfile.length()-3)+"PNG";
    }

    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");

    if(currentMPUVersionStrlist[0]!="V1")
    {
        if(pdataclassTmp->sImgMD5!="")
        {
            QFile md5File(bmpfileMD5);

            if(md5File.exists())
               bmpfile=bmpfileMD5;
        }
    }

    QPixmap PixmapBackGroudMimic;
    QImage  ImageBackGround;
    if(ImageBackGround.load(bmpfile))
    {
        float fixedwidth;
        float fixedheight;
        //以横向x满屏缩放，若y有超出范围，则对y满屏缩放。
        if(bmpHeight >= (float)bmpWidth*ImageBackGround.height()/ImageBackGround.width())
        {
            fixedwidth = bmpWidth;
            fixedheight = (float)bmpWidth*ImageBackGround.height()/ImageBackGround.width();
        }
        else
        {
            fixedheight = bmpHeight;
            fixedwidth = (float)bmpHeight*ImageBackGround.width()/ImageBackGround.height();
        }
        backPic->setFixedSize(fixedwidth,fixedheight);

        fixedx=fixedwidth;
        fixedy=fixedheight;


        fScaleX = (float)(bmpWidth)/(float)(ImageBackGround.width());
        fScaleY = (float)(bmpHeight)/(float)(ImageBackGround.height());

#ifdef KF_BGR_COLOR

        PixmapBackGroudMimic=QPixmap::fromImage(ImageBackGround.rgbSwapped().scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(fixedwidth,fixedheight,Qt::KeepAspectRatio,Qt::SmoothTransformation));
#else
        PixmapBackGroudMimic=QPixmap::fromImage(ImageBackGround.scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(fixedwidth,fixedheight,Qt::KeepAspectRatio,Qt::SmoothTransformation));

#endif

    }



    QPalette pal_back(this->palette());

    pal_back.setBrush(QPalette::Background,QBrush(PixmapBackGroudMimic));
    backPic->setAutoFillBackground(true);
    backPic->setPalette(pal_back);

    if(currentMPUVersionStrlist[0]!="V1")
    {
      loadAis(&(pdataclassTmp->aidatalist));
    }
    delete pdataclassTmp;

}
bool MainWirieFram::loadAi(KeyviaMainWireAIDataClass *ai, int i)
{

    pLabelAI[i]->setVisible(true);
    QPoint pos = QPoint(((float)ai->x*fScaleX)+10 ,
                        ((float)ai->y*fScaleY)  );
    pLabelAI[i]->setGeometry(pos.x(), pos.y(), 200, 30);

    pLabelAI[i]->setHidden(false);
    if(ai->iAIId >= (moduleobject->KF130_RMList.length()) )
        return false;

    QString strSymbol = moduleobject->KF130_RMList.at(ai->iAIId).strSymbol;
    QString strUnit = moduleobject->KF130_RMList.at(ai->iAIId).strUnit;
    QString text= strSymbol + QString("=%1").arg(0) + strUnit;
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

    return true;
}
bool MainWirieFram::loadAis(QList<KeyviaMainWireAIDataClass *> *ailist)
{
    for(int i = 0 ; i < 10  ; i ++)
    {
        pLabelAI[i]->setHidden(true);
    }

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
void  MainWirieFram::showMainName(QString pStrName)
{
    info->setText(pStrName);
    pStrNameStr=pStrName;

    xml *myxml = new xml();
    QString cfgname(pStrName);

    pdataclass = new KeyviaMainWireFrameDataClass();
    pdataclass->switchdatalist.clear();
    for(int i=0;i<MAXSHOWN;i++)
    {
        bshown[i]=false;
    }

    if(false == myxml->readWidgetCfg(cfgname,MAINWIREFRAMETTYPE,pdataclass))
    {
        delete myxml;
        qWarning() << "load config File:" + cfgname + " fail.Use default cfg.";
        return;
    }
    delete myxml;

    bool bHasImageType3=false;
    int  iImageNumber=0;


    int SortList[MAXSHOWN]={0};
    for(int i=0;i<pdataclass->switchdatalist.size();i++)
    {
        int tempi=(pdataclass->switchdatalist.at(i)->y)*480+pdataclass->switchdatalist.at(i)->x;
        bool continuetemp=true;

        QStringList currentMPUVersionStrlist;
        currentMPUVersionStrlist=iMPUVersionStr.split(".");

        if((pdataclass->switchdatalist.at(i)->iBitmapType==3)&&((currentMPUVersionStrlist[0]!="V1")))
        {
           bHasImageType3=true;
           iImageNumber=i;
        }

        for(int j=0;(j<i)&&continuetemp;j++)
        {
            int tempj=(pdataclass->switchdatalist.at(j)->y)*480+pdataclass->switchdatalist.at(j)->x;
            if(tempi<tempj)
            {
                for(int k=MAXSHOWN-1;k>j;k--)
                {
                    SortList[k]=SortList[k-1];
                }
                SortList[j]=i;
                continuetemp=false;
            }
        }
        if(continuetemp)
        {
            SortList[i]=i;
        }
    }


    for(int i=0;i<pdataclass->switchdatalist.size();i++)
    {

        bshown[i]=true;
        for(int j=0;j<i;j++)
        {


            if( (pdataclass->switchdatalist.at(SortList[i])->iBIOffId == pdataclass->switchdatalist.at(SortList[j])->iBIOffId)&&
                    (pdataclass->switchdatalist.at(SortList[i])->iBIOnId == pdataclass->switchdatalist.at(SortList[j])->iBIOnId)&&
                    (pdataclass->switchdatalist.at(SortList[i])->iBitmapType == pdataclass->switchdatalist.at(SortList[j])->iBitmapType)&&
                    (pdataclass->switchdatalist.at(SortList[i])->iBIType == pdataclass->switchdatalist.at(SortList[j])->iBIType)&&
                    (pdataclass->switchdatalist.at(SortList[i])->iBOCloseId == pdataclass->switchdatalist.at(SortList[j])->iBOCloseId)&&
                    (pdataclass->switchdatalist.at(SortList[i])->iBOOpenId == pdataclass->switchdatalist.at(SortList[j])->iBOOpenId)&&
                    (pdataclass->switchdatalist.at(SortList[i])->iBOType == pdataclass->switchdatalist.at(SortList[j])->iBOType)&&
                    (pdataclass->switchdatalist.at(SortList[i])->iNegative == pdataclass->switchdatalist.at(SortList[j])->iNegative)
                    )
            {

                bshown[i]=false;
                break;
            }

        }
        if(!bshown[i])
        {

            if(MPUVersion==1)
                continue;
            else
                bshown[i]=true;
        }

            pBtnBIBO[i]->move(21+(fixedx/480)*pdataclass->switchdatalist.at(SortList[i])->x,10+(fixedy/640)*pdataclass->switchdatalist.at(SortList[i])->y);
            pBtnBIBO[i]->setHidden(false);



            QStringList currentMPUVersionStrlist;
            currentMPUVersionStrlist=iMPUVersionStr.split(".");
            if(currentMPUVersionStrlist[0]!="V1")
            {
                pBtnInfo[i]->move(21+(fixedx/480)*pdataclass->switchdatalist.at(SortList[i])->x-40,4+(fixedy/640)*(pdataclass->switchdatalist.at(SortList[i])->y+pBtnBIBO[i]->height()/3));
                pBtnInfo[i]->setText("");


                QFont ft;
                ft.setPointSize(NORMAL_TEXT_FT_SIZE);


                for(int ii=0;ii<moduleobject->HMIBILCConfigMapList.length();ii++)
                {
                    if(pdataclass->switchdatalist.at(SortList[i])->iBOType==moduleobject->HMIBILCConfigMapList.at(ii).wQn)
                    {
                        pBtnInfo[i]->setText(QString(moduleobject->HMIBILCConfigMapList.at(ii).str));
                           if(moduleobject->HMIBILCConfigMapList.at(ii).str[0]=='T')
                               pBtnInfo[i]->move(21+(fixedx/480)*pdataclass->switchdatalist.at(SortList[i])->x-40,(fixedy/640)*(pdataclass->switchdatalist.at(SortList[i])->y+pBtnBIBO[i]->height()/3));

                           if(pdataclass->switchdatalist.at(SortList[i])->xfix!=0&&pdataclass->switchdatalist.at(SortList[i])->yfix!=0)
                               pBtnInfo[i]->move(18+(fixedx/480)*pdataclass->switchdatalist.at(SortList[i])->xfix-40,(fixedy/640)*(pdataclass->switchdatalist.at(SortList[i])->yfix+pBtnBIBO[i]->height()/2+2));


                           if((pdataclass->switchdatalist.at(SortList[i])->NameX!=0)||(pdataclass->switchdatalist.at(SortList[i])->NameY!=0)||(pdataclass->switchdatalist.at(SortList[i])->NameFont!=0))
                           {
                               QPoint pos;

                               pos=QPoint(18+pdataclass->switchdatalist.at(SortList[i])->NameX,18+pdataclass->switchdatalist.at(SortList[i])->NameY);
                               ft.setPointSize(pdataclass->switchdatalist.at(SortList[i])->NameFont-2);



                               pBtnInfo[i]->move(pos.x()*fixedx/480,pos.y()*fixedy/640);
                               pBtnInfo[i]->setFont(ft);

                           }
                           else
                               pBtnInfo[i]->setFont(ft);


                    }
                }
            }


            pTypeNumber[i]=SortList[i];

            switch (pdataclass->switchdatalist.at(SortList[i])->iBitmapType)
            {
            case 1:
                strType[i]=tr("Type:CB");
                pBtnBIBO[i]->setFixedWidth(41*fixedx/480);
                pBtnBIBO[i]->setFixedHeight(62*1.2*fixedy/640);
                pBITypeInfoStr[i]=tr("CB");
                break;
            case 2:
                strType[i]=tr("Type:CB");
                pBtnBIBO[i]->setFixedWidth(62*fixedx/480);
                pBtnBIBO[i]->setFixedHeight(41*1.2*fixedy/640);
                pBITypeInfoStr[i]=tr("CB");
                break;
            case 3:
                strType[i]=tr("Type:CB-Truck");
                pBtnBIBO[i]->setFixedWidth(23*fixedx/480);
                pBtnBIBO[i]->setFixedHeight(24*1.2*fixedy/640);
                pBITypeInfoStr[i]=tr("CB-Truck");
                break;
            case 4:
                strType[i]=tr("Type:Disconnector");
                pBtnBIBO[i]->setFixedWidth(40*fixedx/480);
                pBtnBIBO[i]->setFixedHeight(40*1.2*fixedy/640);
                pBITypeInfoStr[i]=tr("Disconnector");
                break;
            case 5:
                strType[i]=tr("Type:HVL");
                pBtnBIBO[i]->setFixedWidth(66*fixedx/480);
                pBtnBIBO[i]->setFixedHeight(44*1.2*fixedy/640);
                pBITypeInfoStr[i]=tr("HVL");
                break;
            case 6:
                strType[i]=tr("Type:Rectifier");
                pBtnBIBO[i]->setFixedWidth(33*fixedx/480);
                pBtnBIBO[i]->setFixedHeight(65*1.2*fixedy/640);
                pBITypeInfoStr[i]=tr("Rectifier");
                break;
            default:
                strType[i]=tr("Type:Custom");
                pBITypeInfoStr[i]=tr("Custom");
                break;
            }

            if(currentMPUVersionStrlist[0]!="V1")
               loadItemImage(pdataclass->switchdatalist.at(SortList[i])->iBitmapType,pdataclass->switchdatalist.at(SortList[i])->iBitmapGroup,i);


            if((65535==pdataclass->switchdatalist.at(SortList[i])->iBOOpenId)||(-1==pdataclass->switchdatalist.at(SortList[i])->iBOOpenId))
            {
                strBIBO[i]=tr("DI ON/OFF: ")
                        +QString("%1/%2").arg(1+pdataclass->switchdatalist.at(SortList[i])->iBIOnId,2,10,QChar('0'))
                                         .arg(1+pdataclass->switchdatalist.at(SortList[i])->iBIOffId,2,10,QChar('0'))
                        +tr("\nDO ON/OFF: NULL/NULL");
            }
            else
            {
                strBIBO[i]=tr("DI ON/OFF: ")
                        +QString("%1/%2").arg(1+pdataclass->switchdatalist.at(SortList[i])->iBIOnId,2,10,QChar('0'))
                                         .arg(1+pdataclass->switchdatalist.at(SortList[i])->iBIOffId,2,10,QChar('0'))
                        +tr("\nDO ON/OFF: ")
                        +QString("%1/%2").arg(1+pdataclass->switchdatalist.at(SortList[i])->iBOCloseId,2,10,QChar('0'))
                                         .arg(1+pdataclass->switchdatalist.at(SortList[i])->iBOOpenId,2,10,QChar('0'));
            }
    }

    countOfPbtn=0;
    for(int i=0;i<MAXSHOWN;i++)
    {
        if(true==bshown[i])
        {
            QStringList currentMPUVersionStrlist;
            currentMPUVersionStrlist=iMPUVersionStr.split(".");

            if(currentMPUVersionStrlist[0]=="V1")
               pBtnBIBO[i]->setText(QString::number(countOfPbtn+1));

            if(bshownDetails)
            {
              pBtnBIBO[i]->setHidden(true);
              pBtnInfo[i]->setHidden(true);
              pBtnBIBO[i]->setFocusPolicy(Qt::NoFocus);
            }
            else
            {
              pBtnBIBO[i]->setHidden(false);
              pBtnInfo[i]->setHidden(false);
              pBtnBIBO[i]->raise();
              pBtnBIBO[i]->setFocusPolicy(Qt::StrongFocus);
            }
            countOfPbtn++;
        }
        else
        {
            pBtnBIBO[i]->setHidden(true);
            pBtnInfo[i]->setHidden(true);
        }
    }

    if(bHasImageType3)
    {
        pBtnBIBO[countOfPbtn+1]->move(22+(fixedx/480)*pdataclass->switchdatalist.at(iImageNumber)->x,33+(fixedy/640)*(pdataclass->switchdatalist.at(iImageNumber)->y+110));
        pBtnBIBO[countOfPbtn+1]->setText("");
        pBtnBIBO[countOfPbtn+1]->setHidden(false);
        pBtnBIBO[countOfPbtn+1]->setFocusPolicy(Qt::NoFocus);

        pBtnBIBO[countOfPbtn+1]->setFixedWidth(23*fixedx/480);
        pBtnBIBO[countOfPbtn+1]->setFixedHeight(24*1.2*fixedy/640);

        loadItemImage(pdataclass->switchdatalist.at(iImageNumber)->iBitmapType,pdataclass->switchdatalist.at(iImageNumber)->iBitmapGroup,countOfPbtn+1);
    }

    delete pdataclass;
}
void MainWirieFram::loadItemImage(int type,int group,int number)
{
    QImage Image;
    QString path;
    QString path2;
    if(type==3)
       group=1;

    path=QDir::currentPath()+"/mimic/public/"+QString::number(type)+"."+QString::number(group)+".1.0.png";
    path2=QDir::currentPath()+"/mimic/public/"+QString::number(type)+"."+QString::number(group)+".1.1.png";

    QIcon Icon;


    if(Image.load(path))
    {
#ifdef KF_BGR_COLOR
        Icon.addPixmap(QPixmap::fromImage(Image.rgbSwapped().scaled(Image.width(),Image.height()).scaled(pBtnBIBO[number]->width(),pBtnBIBO[number]->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation)),QIcon::Normal);
#else
        Icon.addPixmap(QPixmap::fromImage(Image.scaled(Image.width(),Image.height()).scaled(pBtnBIBO[number]->width(),pBtnBIBO[number]->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation)),QIcon::Normal);
#endif
    }

    if(Image.load(path2))
    {
#ifdef KF_BGR_COLOR
        Icon.addPixmap(QPixmap::fromImage(Image.rgbSwapped().scaled(Image.width(),Image.height()).scaled(pBtnBIBO[number]->width(),pBtnBIBO[number]->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation)),QIcon::Active);
        Icon.addPixmap(QPixmap::fromImage(Image.rgbSwapped().scaled(Image.width(),Image.height()).scaled(pBtnBIBO[number]->width(),pBtnBIBO[number]->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation)),QIcon::Selected);
#else
        Icon.addPixmap(QPixmap::fromImage(Image.scaled(Image.width(),Image.height()).scaled(pBtnBIBO[number]->width(),pBtnBIBO[number]->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation)),QIcon::Active);
        Icon.addPixmap(QPixmap::fromImage(Image.scaled(Image.width(),Image.height()).scaled(pBtnBIBO[number]->width(),pBtnBIBO[number]->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation)),QIcon::Selected);
#endif

    }

    pBtnBIBO[number]->setIconSize(QSize(pBtnBIBO[number]->width(),pBtnBIBO[number]->height()));
    pBtnBIBO[number]->setIcon(Icon);
}

void MainWirieFram::destroyedNote()
{
    bshowNoteBox=false;
}
void MainWirieFram::showNoteBox()
{

    if(focusWidget()->objectName()=="")
        return;
    int temp=(focusWidget()->objectName()).toInt();
    if((temp<0)||(temp>MAXSHOWN))
        return;

    currentOfPbtn=temp;

    notebox->initImages(pStrNameStr,pTypeNumber[temp]);
    notebox->setText(strType[temp]);
    notebox->show();
    notebox->raise();
    connect(notebox,SIGNAL(dialogClosed()),this,SLOT(destroyedNote()));
}


bool MainWirieFram::eventFilter(QObject *obj, QEvent *event)
{

    return QWidget::eventFilter(obj,event);
}
