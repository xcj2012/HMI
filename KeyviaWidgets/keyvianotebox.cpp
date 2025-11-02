#include "keyvianotebox.h"
#include "global/global.h"

KeyviaNoteBox::KeyviaNoteBox(QWidget *parent) :
    QFrame(parent)
{
    this->showNormal();

    this->setFrameShape(QFrame::Panel);
    this->setFrameShadow(QFrame::Sunken);
    this->setLineWidth(2);
    QPalette paMain(this->palette());

#ifdef Q_OS_LINUX
    paMain.setColor(QPalette::Background,QColor(80,120,200));
#else
    paMain.setColor(QPalette::Background,QColor(200,120,80));
#endif
    setAutoFillBackground(true);
    setPalette(paMain);
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);


    QHBoxLayout *textLayout = new QHBoxLayout();
    text = new QLabel(this);

    text->setText(tr(""));
    text->setWordWrap(true);
    text->setAlignment(Qt::AlignCenter);
    text->adjustSize();
    textLayout->addWidget(text);

    QHBoxLayout *pBtnsHLayout = new QHBoxLayout();
    pBtnSave = new QPushButton(this);
    pBtnSave->setText(tr("Hide"));
    pBtnCancle = new QPushButton(this);

    pBtnCancle->setText(tr("CANCLE"));
#ifdef Q_OS_LINUX
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);color:black;border-style:inset;}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);color:black;border-style:inset;}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pBtnsHLayout->addStretch();
    pBtnsHLayout->addWidget(pBtnSave);
    pBtnsHLayout->addWidget(pBtnCancle);
    pBtnsHLayout->addStretch();

    QHBoxLayout *pProcessBarHLayout = new QHBoxLayout();
    m_pProcessBar=new QProgressBar(this);
#ifdef Q_OS_LINUX
    m_pProcessBar->setStyleSheet("QProgressBar::chunk { background-color: rgb(204,124,98) }"
                                 "QProgressBar {text-align: center}");
#else
    m_pProcessBar->setStyleSheet("QProgressBar::chunk { background-color: rgb(98,124,204) }"
                                 "QProgressBar {text-align: center}");
#endif
    m_pProcessBar->setAutoFillBackground(true);
    m_pProcessBar->setPalette(paMain);

    pProcessBarHLayout->setAlignment(Qt::AlignCenter);
    pProcessBarHLayout->addWidget(m_pProcessBar);

    QHBoxLayout *pProcessBaLabelrHLayout = new QHBoxLayout();
    m_pProcessBarLabel = new QLabel(this);
    m_pProcessBarLabel->setGeometry(30,5,260,30);

    m_pProcessBarLabelPre = new QLabel(this);
    m_pProcessBarLabelPre->setText(tr("Updata "));
    pProcessBaLabelrHLayout->setAlignment(Qt::AlignCenter);
    pProcessBaLabelrHLayout->addWidget(m_pProcessBarLabelPre);
    pProcessBaLabelrHLayout->addWidget(m_pProcessBarLabel);

    m_pProcessBar->setHidden(true);
    m_pProcessBarLabel->setHidden(true);
    m_pProcessBarLabelPre->setHidden(true);


    mainLayout->addLayout(textLayout);
    mainLayout->addLayout(pProcessBaLabelrHLayout);
    mainLayout->addLayout(pProcessBarHLayout);
    mainLayout->addLayout(pBtnsHLayout);

    connect(pBtnSave,SIGNAL(pressed()),this,SLOT(on_pBtnSave_clicked()));
    connect(pBtnCancle,SIGNAL(pressed()),this,SLOT(on_pBtnCancle_clicked()));

    pBtnCancle->setVisible(false);
    pBtnSave->setVisible(false);
    this->installEventFilter(this);

}
bool  KeyviaNoteBox::eventFilter(QObject *obj, QEvent *event)
{
    if(event->type() == QEvent::HideToParent)
    {
       emit dialogClosed();
    }
    return QWidget::eventFilter(obj, event);
}


void  KeyviaNoteBox::on_pBtnSave_clicked()
{
    emit dialogClosed();
    this->close();
}

void  KeyviaNoteBox::on_pBtnCancle_clicked()
{
    emit dialogClosed();
    this->close();
}
void  KeyviaNoteBox::setText(QString str)
{
    text->setText(str);
    text->adjustSize();
}

void  KeyviaNoteBox::setProcessBarShow(bool show)
{
    m_pProcessBar->setHidden(!show);
    m_pProcessBarLabel->setHidden(!show);
    m_pProcessBarLabelPre->setHidden(!show);
}

void  KeyviaNoteBox::setProcessBarRange(int range)
{
    m_pProcessBar->setRange(0,range);
    m_pProcessBar->setMinimum(0);
    m_pProcessBar->setMaximum(range);
}

void  KeyviaNoteBox::setProcessBarValue(int value)
{
    m_pProcessBar->setValue(value);
}

void  KeyviaNoteBox::setProcessBarName(QString name)
{
    m_pProcessBarLabel->setText(name);
}
void  KeyviaNoteBox::setProcessBarPreName(QString name)
{
    m_pProcessBarLabelPre->setText(name);
}
void  KeyviaNoteBox::setProcessBarBtnshow(bool show)
{
    pBtnSave->setHidden(!show);
    m_pProcessBar->setHidden(show);
}

void  KeyviaNoteBox::setProcessBarCloseBtnshow(bool show)
{
    pBtnSave->setHidden(!show);
}

















KeyviaNoteBox2::KeyviaNoteBox2(QWidget *parent) :
    QFrame(parent)
{
    this->showNormal();

    this->setFrameShape(QFrame::Panel);
    this->setFrameShadow(QFrame::Raised);
    this->setLineWidth(5);


    QPalette paMain(this->palette());
#ifdef Q_OS_LINUX
    if(iColorStyle==1)
     paMain.setColor(QPalette::Background,Qt::white);
    else
     paMain.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_B_2));

#else
    if(iColorStyle==1)
     paMain.setColor(QPalette::Background,Qt::white);
    else
     paMain.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_R_2));

#endif
    setAutoFillBackground(true);
    setPalette(paMain);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);

    QPalette paText(this->palette());
    if(iColorStyle==1)
     paText.setColor(QPalette::WindowText,Qt::black);
    else
     paText.setColor(QPalette::WindowText,Qt::white);

    QHBoxLayout *textLayout = new QHBoxLayout();
    text = new QLabel(this);

    text->setPalette(paText);
    text->setText(tr(""));
    text->setWordWrap(true);
    text->setAlignment(Qt::AlignCenter);
    text->adjustSize();

    textLayout->addStretch();
    textLayout->addWidget(text);
    textLayout->addStretch();

    QHBoxLayout *pBtnsHLayout = new QHBoxLayout();
    pBtnSave = new QPushButton(this);

    pBtnSave->setText(tr("Save"));
    pBtnCancle = new QPushButton(this);

    pBtnCancle->setText(tr("Cancle"));

#ifdef Q_OS_LINUX
    pBtnCancle->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnCancle->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pBtnsHLayout->addStretch();
    pBtnsHLayout->addWidget(pBtnSave);
    pBtnsHLayout->addWidget(pBtnCancle);
    pBtnsHLayout->addStretch();

    QLabel *pLabelNote = new QLabel(this);
    pLabelNote->setText(tr("Note:Set\"0\"for\"NULL\""));
    pLabelNote->setPalette(paText);

    QHBoxLayout *pNoteHLayout = new QHBoxLayout();
    pNoteHLayout->addWidget(pLabelNote);

    QHBoxLayout *pBIHLayout = new QHBoxLayout();
    QLabel *pLabelBI = new QLabel(this);
    pLabelBI->setText(tr("DI ON/OFF:"));
    pLabelBI->setPalette(paText);
    pLineEditBION = new KeyviaSpinBox();
    pLineEditBION->setStyleSheet("color:black;background-color:white;border-width:1;border-style:outset");
    if(pLineEditBION)
      pLineEditBION->setButtonSymbols(QAbstractSpinBox::NoButtons);

    pLineEditBION->setFixedWidth(40);
    pLineEditBION->setFixedHeight(30);
    pLineEditBION->setMinimum(0);
    pLineEditBION->setMaximum(999999);

    QLabel *pLabelA = new QLabel(this);
    pLabelA->setText("/");
    pLabelA->setPalette(paText);

    pLineEditBIOFF = new KeyviaSpinBox();
    pLineEditBIOFF->setStyleSheet("color:black;background-color:white;border-width:1;border-style:outset");
    if(pLineEditBIOFF)
      pLineEditBIOFF->setButtonSymbols(QAbstractSpinBox::NoButtons);

    pLineEditBIOFF->setFixedWidth(40);
    pLineEditBIOFF->setFixedHeight(30);
    pLineEditBIOFF->setMinimum(0);
    pLineEditBIOFF->setMaximum(999999);


    pBIHLayout->addWidget(pLabelBI);
    pBIHLayout->addWidget(pLineEditBION);
    pBIHLayout->addWidget(pLabelA);
    pBIHLayout->addWidget(pLineEditBIOFF);


    QHBoxLayout *pBOHLayout = new QHBoxLayout();
    QLabel *pLabelBO = new QLabel(this);
    pLabelBO->setText(tr("DO ON/OFF:"));
    pLabelBO->setPalette(paText);
    pLineEditBOClose = new KeyviaSpinBox();
    pLineEditBOClose->setStyleSheet("color:black;background-color:white;border-width:1;border-style:outset");
    if(pLineEditBOClose)
      pLineEditBOClose->setButtonSymbols(QAbstractSpinBox::NoButtons);

    pLineEditBOClose->setFixedWidth(40);
    pLineEditBOClose->setFixedHeight(30);
    pLineEditBOClose->setMinimum(0);
    pLineEditBOClose->setMaximum(999999);

    QLabel *pLabelB = new QLabel(this);
    pLabelB->setText("/");
    pLabelB->setPalette(paText);

    pLineEditBOOpen = new KeyviaSpinBox();
    pLineEditBOOpen->setStyleSheet("color:black;background-color:white;border-width:1;border-style:outset");
    if(pLineEditBOOpen)
      pLineEditBOOpen->setButtonSymbols(QAbstractSpinBox::NoButtons);

    pLineEditBOOpen->setFixedWidth(40);
    pLineEditBOOpen->setFixedHeight(30);
    pLineEditBOOpen->setMinimum(0);
    pLineEditBOOpen->setMaximum(999999);

    pBOHLayout->addWidget(pLabelBO);
    pBOHLayout->addWidget(pLineEditBOClose);
    pBOHLayout->addWidget(pLabelB);
    pBOHLayout->addWidget(pLineEditBOOpen);


    pComBoxName = new QComboBox(this);
    pComBoxOn = new QComboBox(this);
    pComBoxOff = new QComboBox(this);
    pComBoxErr = new QComboBox(this);

    pComBoxName->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                           "QScrollBar:vertical {"
                           "margin: 0px 0px 0px 0px;"
                           "width: 30px;"
                           "}");

    pComBoxName->setIconSize(QSize(1,30));
    pComBoxOn->setIconSize(QSize(30,30));
    pComBoxOff->setIconSize(QSize(30,30));
    pComBoxErr->setIconSize(QSize(30,30));


    QHBoxLayout *pcomBoxNameHLayout = new QHBoxLayout();
    QHBoxLayout *pcomBoxOnHLayout = new QHBoxLayout();
    QHBoxLayout *pcomBoxOffHLayout = new QHBoxLayout();
    QHBoxLayout *pcomBoxErrHLayout = new QHBoxLayout();


    QLabel      *pcomBoxLabelName=new QLabel;
    QString Namestr=tr("Name:");
    pcomBoxLabelName->setText(Namestr);
    pcomBoxLabelName->setPalette(paText);

    QLabel      *pcomBoxLabelOn=new QLabel;
    QString colorstr=tr("Color:");
    pcomBoxLabelOn->setText(colorstr+"On");
    pcomBoxLabelOn->setPalette(paText);
    QLabel      *pcomBoxLabelOff=new QLabel;
    pcomBoxLabelOff->setText(colorstr+"Off");
    pcomBoxLabelOff->setPalette(paText);
    QLabel      *pcomBoxLabelErr=new QLabel;
    pcomBoxLabelErr->setText(colorstr+"Err");
    pcomBoxLabelErr->setPalette(paText);

    pcomBoxNameHLayout->addWidget(pcomBoxLabelName);
    pcomBoxNameHLayout->addWidget(pComBoxName);

    pcomBoxOnHLayout->addWidget(pcomBoxLabelOn);
    pcomBoxOnHLayout->addWidget(pComBoxOn);

    pcomBoxOffHLayout->addWidget(pcomBoxLabelOff);
    pcomBoxOffHLayout->addWidget(pComBoxOff);

    pcomBoxErrHLayout->addWidget(pcomBoxLabelErr);
    pcomBoxErrHLayout->addWidget(pComBoxErr);


    mainLayout->addLayout(textLayout);
    mainLayout->addLayout(pNoteHLayout);
    mainLayout->addLayout(pBIHLayout);
    mainLayout->addLayout(pBOHLayout);
    mainLayout->addLayout(pcomBoxNameHLayout);
    mainLayout->addLayout(pcomBoxOnHLayout);
    mainLayout->addLayout(pcomBoxOffHLayout);
    mainLayout->addLayout(pcomBoxErrHLayout);
    mainLayout->addLayout(pBtnsHLayout);



    if(MPUVersion==2)
    {
        pcomBoxLabelName->setVisible(true);
        pComBoxName->setVisible(true);
    }
    else
    {
        pcomBoxLabelName->setVisible(false);
        pComBoxName->setVisible(false);
    }

    connect(pBtnSave,SIGNAL(clicked()),this,SLOT(savePtnClick()));
    connect(pBtnCancle,SIGNAL(clicked()),this,SLOT(on_pBtnCancle_clicked()));

    setTabOrder(pLineEditBION,pLineEditBIOFF);
    setTabOrder(pLineEditBIOFF,pLineEditBOClose);
    setTabOrder(pLineEditBOClose,pLineEditBOOpen);
    setTabOrder(pLineEditBOOpen,pComBoxName);
    setTabOrder(pComBoxName,pComBoxOn);
    setTabOrder(pComBoxOn,pComBoxOff);
    setTabOrder(pComBoxOff,pComBoxErr);
    setTabOrder(pComBoxErr,pBtnSave);
    setTabOrder(pBtnSave,pBtnCancle);


    connect(pComBoxName,SIGNAL(currentIndexChanged(int)),this,SLOT(ComBoxNameIndexChanged()));


}
void  KeyviaNoteBox2::ComBoxNameIndexChanged()
{
    for(int i=0;i<moduleobject->HMIBILCConfigMapList.length();i++)
    {
        if(pComBoxName->currentText()==QString(moduleobject->HMIBILCConfigMapList.at(i).str))
        {

            int n=65535;

            for(int ii=0;ii<moduleobject-> HMILCConfigParaList.length();ii++)
            {
                if(moduleobject-> HMILCConfigParaList.at(ii).wQn==moduleobject->HMIBILCConfigMapList.at(i).wQn)
                {
                    n=ii;
                    break;
                }
            }

            if(n!=65535)
            {
                if(moduleobject-> HMILCConfigParaList.at(n).wQnClose==1)
                    pLineEditBOClose->setValue(moduleobject->HMIBILCConfigMapList.at(i).wQn*2+2);
                else
                    pLineEditBOClose->setValue(0);

                if(moduleobject-> HMILCConfigParaList.at(n).wQnTrip==1)
                    pLineEditBOOpen->setValue(moduleobject->HMIBILCConfigMapList.at(i).wQn*2+1);
                else
                    pLineEditBOOpen->setValue(0);
            }
            else
            {
                pLineEditBOOpen->setValue(0);
                pLineEditBOClose->setValue(0);
            }


            bool getit=false;
            for(int ii=0;ii<moduleobject-> HMIBIConfigParaList.length();ii++)
            {
                if(moduleobject-> HMIBIConfigParaList.at(ii).wQn==moduleobject->HMIBILCConfigMapList.at(i).wQn)
                {

                    getit=true;
                    if(65535==moduleobject->HMIBIConfigParaList.at(ii).wQnNO)
                        pLineEditBION->setValue(0);
                    else
                        pLineEditBION->setValue(moduleobject->HMIBIConfigParaList.at(ii).wQnNO+1);

                    if(65535==moduleobject->HMIBIConfigParaList.at(ii).wQnOFF)
                        pLineEditBIOFF->setValue(0);
                    else
                        pLineEditBIOFF->setValue(moduleobject->HMIBIConfigParaList.at(ii).wQnOFF+1);

                    break;
                }
            }
            if(!getit)
            {
                pLineEditBION->setValue(0);
                pLineEditBIOFF->setValue(0);
            }

        }

    }


}

void  KeyviaNoteBox2::loadItemImage(int group,int type,int max)
{
    QImage Image;
    QPixmap qPixmap;
    QString path;
    pComBoxOn->clear();
    pComBoxOff->clear();
    pComBoxErr->clear();

    for(int i=0;i<max;i++)
    {
        path=QDir::currentPath()+"/mimic/public/"+QString::number(type)+"."+QString::number(group)+"."+QString::number(i)+".0.png";

        if(Image.load(path))
        {
            double x=double(Image.height())/double(Image.width());
            QImage Image_;
            if(x>1)
                Image_=Image.copy(0,0,Image.width(),Image.width());
            else
                Image_=Image.copy(0,0,Image.height(),Image.height());

#ifdef KF_BGR_COLOR
            qPixmap=QPixmap::fromImage(Image_.rgbSwapped());
#else
            qPixmap=QPixmap::fromImage(Image_);
#endif
        }



    pComBoxOn->addItem(qPixmap,"");
    pComBoxOff->addItem(qPixmap,"");
    pComBoxErr->addItem(qPixmap,"");

    }

    QPixmap imap(1,30);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    pComBoxName->clear();

    for(int i=0;i<moduleobject->HMIBILCConfigMapList.length();i++)
    {
        pComBoxName->addItem(icon,QString(moduleobject->HMIBILCConfigMapList.at(i).str));
    }

}

KeyviaNoteBox2::~KeyviaNoteBox2()
{
    emit closethis();

}

int  KeyviaNoteBox2::checkGroupImage(int group,int type)
{

    for(int i=0;i<128;i++)
    {
        QString path=QDir::currentPath()+"/mimic/public/"+QString::number(type)+"."+QString::number(group)+"."+QString::number(i)+".0.png";
        QFile Image(path);
        if(!Image.exists())
        {
            return i;
        }
    }
    return 65535;
}

void  KeyviaNoteBox2::writeXML(QString cfgname)
{
    xml *myxml = new xml();

    if(!myxml->writeKeyviaMainWireFrameDataClassXML(cfgname,(int)pdataclass))
    {
        NoteBox("",tr("Write XML fail"),this,QMessageBox::Information);
    }

    NoteBox("",tr("Save Successfuly"),this,QMessageBox::Information);
    emit dialogClosed();
    this->close();


}


bool KeyviaNoteBox2::checkDataclass()
{
    bool check=false;

    for(int i=0;i<pdataclass->switchdatalist.size();i++)
    {
        check=(pdataclass->switchdatalist.at(i)->iBIType!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iNegative!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBIOnId!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBIOnId!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBOType!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBOOpenId!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBOCloseId!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBitmapType!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBitmapGroup!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iColorOn!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iColorOff!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iColorErr!=0);
        check=check||(pdataclass->switchdatalist.at(i)->x!=0);
        check=check||(pdataclass->switchdatalist.at(i)->y!=0);

        if(!check)
        {
            QString str=tr("Check Switchdatalist fail");
            QMessageBox message(QMessageBox::Warning, "Warning", str , QMessageBox::Close, NULL);
            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
            message.setButtonText(QMessageBox::Close,tr("Close"));
            if(message.exec() == QMessageBox::Close)
            {
                return false;
            }
        }

    }

    for(int i=0;i<pdataclass->aidatalist.size();i++)
    {
       check=check||(pdataclass->aidatalist.at(i)->iAIType!=0);
       check=check||(pdataclass->aidatalist.at(i)->iAIId!=0);
       check=check||(pdataclass->aidatalist.at(i)->iDisType!=0);
       check=check||(pdataclass->aidatalist.at(i)->iFont!=0);
       check=check||(pdataclass->aidatalist.at(i)->x!=0);
       check=check||(pdataclass->aidatalist.at(i)->x!=0);
       if(!check)
       {
           QString str=tr("Check Ai data list fail");
           QMessageBox message(QMessageBox::Warning, "Warning", str , QMessageBox::Close, NULL);
           ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
           message.setButtonText(QMessageBox::Close,tr("Close"));
           if(message.exec() == QMessageBox::Close)
           {
               return false;
           }
       }

    }
    return true;
}

void  KeyviaNoteBox2::savePtnClick()
{
    if(!checkDataclass())
    {
        NoteBox("",tr("Check Dataclass err"),this,QMessageBox::Information);
        return;
    }

    if(cfgnameStr=="")
    {
        NoteBox("",tr("Lost CfgName"),this,QMessageBox::Information);
        return;
    }

    int biontemp=pLineEditBION->value();
    int biofftemp=pLineEditBIOFF->value();
    int boclosetemp=pLineEditBOClose->value();
    int boopentemp=pLineEditBOOpen->value();
    int wBIRowCount = moduleobject->KF130_BIList.length();

    if(MPUVersion!=2)
    {
    if((biontemp>wBIRowCount)||(biofftemp>wBIRowCount))
    {
        NoteBox(QString(""),tr("Invalid DI Configuration \nDI Range:1-")+QString::number(wBIRowCount),this,QMessageBox::Information);
        return;
    }
    }

    int DInum=0;
    int DIoffnum=0;

    if((biontemp==0)||(biofftemp==0))
    {
        DInum=0;
        DIoffnum=0;
    }
    else
    {
        DInum=moduleobject->KF130_BIList.at(biontemp-1).wMaptoDiNo;
        DIoffnum=moduleobject->KF130_BIList.at(biofftemp-1).wMaptoDiNo;
    }

    if(MPUVersion!=2)
    {
    if((DInum>30)
            ||(DIoffnum>30)
            ||(boclosetemp>24)||(boclosetemp==1)||(boclosetemp<0)
            ||(boopentemp>24)||(boopentemp==1)||(boopentemp<0))
    {
        NoteBox(QString(""),tr("Invalid Configuration \nDI Range:1-31\nDO Range:2-24"),this,QMessageBox::Information);
        return;
    }


    if(((biontemp==biofftemp)&&(biontemp!=0))||((boclosetemp==boopentemp)&&(boclosetemp!=0)))
    {
        NoteBox(QString(""),tr("Configuration Conflict"),this,QMessageBox::Information);
        return;
    }
   }

    if(MPUVersion==2)
    {
        for(int i=0;i<moduleobject->HMIBILCConfigMapList.length();i++)
        {
            if(QString(moduleobject->HMIBILCConfigMapList.at(i).str)==pComBoxName->currentText())
            {
                pdataclass->switchdatalist.at(typeIner)->iBOType=moduleobject->HMIBILCConfigMapList.at(i).wQn;
                break;
            }
        }
    }


    if(MPUVersion==2)
    {

                    pdataclass->switchdatalist.at(typeIner)->iColorOn=pComBoxOn->currentIndex();
                    pdataclass->switchdatalist.at(typeIner)->iColorOff=pComBoxOff->currentIndex();
                    pdataclass->switchdatalist.at(typeIner)->iColorErr=pComBoxErr->currentIndex();

                    if(biontemp!=0)
                        pdataclass->switchdatalist.at(typeIner)->iBIOnId=biontemp-1;
                    else
                        pdataclass->switchdatalist.at(typeIner)->iBIOnId=65535;

                    if(biofftemp!=0)
                        pdataclass->switchdatalist.at(typeIner)->iBIOffId=biofftemp-1;
                    else
                        pdataclass->switchdatalist.at(typeIner)->iBIOffId=65535;

                    if(boclosetemp!=0)
                        pdataclass->switchdatalist.at(typeIner)->iBOCloseId=boclosetemp-1;
                    else
                        pdataclass->switchdatalist.at(typeIner)->iBOCloseId=65535;

                    if(boopentemp!=0)
                        pdataclass->switchdatalist.at(typeIner)->iBOOpenId=boopentemp-1;
                    else
                        pdataclass->switchdatalist.at(typeIner)->iBOOpenId=65535;

    }
    else
    {
        for(int j=0;j<pdataclass->switchdatalist.size();j++)
        {
            if( (pdataclass->switchdatalist.at(j)->iBIOffId    == pdataclass->switchdatalist.at(typeIner)->iBIOffId)&&
                    (pdataclass->switchdatalist.at(j)->iBIOnId     == pdataclass->switchdatalist.at(typeIner)->iBIOnId)&&
                    (pdataclass->switchdatalist.at(j)->iBitmapType == pdataclass->switchdatalist.at(typeIner)->iBitmapType)&&
                    (pdataclass->switchdatalist.at(j)->iBIType     == pdataclass->switchdatalist.at(typeIner)->iBIType)&&
                    (pdataclass->switchdatalist.at(j)->iBOCloseId  == pdataclass->switchdatalist.at(typeIner)->iBOCloseId)&&
                    (pdataclass->switchdatalist.at(j)->iBOOpenId   == pdataclass->switchdatalist.at(typeIner)->iBOOpenId)&&
                    (pdataclass->switchdatalist.at(j)->iBOType     == pdataclass->switchdatalist.at(typeIner)->iBOType)&&
                    (pdataclass->switchdatalist.at(j)->iNegative   == pdataclass->switchdatalist.at(typeIner)->iNegative)
                    )

            {
                if(j!=typeIner)
                {
                    pdataclass->switchdatalist.at(j)->iColorOn=pComBoxOn->currentIndex();
                    pdataclass->switchdatalist.at(j)->iColorOff=pComBoxOff->currentIndex();
                    pdataclass->switchdatalist.at(j)->iColorErr=pComBoxErr->currentIndex();

                    if(biontemp!=0)
                        pdataclass->switchdatalist.at(j)->iBIOnId=biontemp-1;
                    else
                        pdataclass->switchdatalist.at(j)->iBIOnId=65535;

                    if(biofftemp!=0)
                        pdataclass->switchdatalist.at(j)->iBIOffId=biofftemp-1;
                    else
                        pdataclass->switchdatalist.at(j)->iBIOffId=65535;

                    if(boclosetemp!=0)
                        pdataclass->switchdatalist.at(j)->iBOCloseId=boclosetemp-1;
                    else
                        pdataclass->switchdatalist.at(j)->iBOCloseId=65535;

                    if(boopentemp!=0)
                        pdataclass->switchdatalist.at(j)->iBOOpenId=boopentemp-1;
                    else
                        pdataclass->switchdatalist.at(j)->iBOOpenId=65535;

                }
            }
        }
    }

    pdataclass->switchdatalist.at(typeIner)->iColorOn=pComBoxOn->currentIndex();
    pdataclass->switchdatalist.at(typeIner)->iColorOff=pComBoxOff->currentIndex();
    pdataclass->switchdatalist.at(typeIner)->iColorErr=pComBoxErr->currentIndex();

    if(biontemp!=0)
        pdataclass->switchdatalist.at(typeIner)->iBIOnId=biontemp-1;
    else
        pdataclass->switchdatalist.at(typeIner)->iBIOnId=65535;

    if(biofftemp!=0)
        pdataclass->switchdatalist.at(typeIner)->iBIOffId=biofftemp-1;
    else
        pdataclass->switchdatalist.at(typeIner)->iBIOffId=65535;

    if(boclosetemp!=0)
        pdataclass->switchdatalist.at(typeIner)->iBOCloseId=boclosetemp-1;
    else
        pdataclass->switchdatalist.at(typeIner)->iBOCloseId=65535;

    if(boopentemp!=0)
        pdataclass->switchdatalist.at(typeIner)->iBOOpenId=boopentemp-1;
    else
        pdataclass->switchdatalist.at(typeIner)->iBOOpenId=65535;

     writeXML(cfgnameStr);


     QByteArray log;


     log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,cfgnameStr.toUtf8(),0));

     if((typetemp<7)&&(typetemp>0))
       log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+0,LOG_INDEX_BASE+118+typetemp,"",0));
     else
       log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+0,LOG_INDEX_BASE+125,"",0));

     log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+91,0,(QString::number(pLineEditBION->value())+"/"+QString::number(pLineEditBIOFF->value())).toUtf8(),0));
     log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+92,0,(QString::number(pLineEditBOClose->value())+"/"+QString::number(pLineEditBOOpen->value())).toUtf8(),0));
     log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+93,0,(pComBoxName->currentText()).toUtf8(),0));
     log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+94,0,(QString::number(pComBoxOn->currentIndex()+1)).toUtf8(),0));
     log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+95,0,(QString::number(pComBoxOff->currentIndex()+1)).toUtf8(),0));
     log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+96,0,(QString::number(pComBoxErr->currentIndex()+1)).toUtf8(),0));



     QByteArray title;
     title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+90,0,"",0));

     emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

}


void  KeyviaNoteBox2::initImages(QString cfgname,int type)
{
    int max=0;
    cfgnameStr=cfgname;
    typeIner=type;
    xml *myxml = new xml();
    pdataclass = new KeyviaMainWireFrameDataClass();
    pdataclass->switchdatalist.clear();

    if(false == myxml->readWidgetCfg(cfgname,MAINWIREFRAMETTYPE,pdataclass))
    {
        delete myxml;
        qWarning() << "load config File:" + cfgname + " fail.Use default cfg.";
        return;
    }
    delete myxml;

    int grouptemp=pdataclass->switchdatalist.at(type)->iBitmapGroup;
    typetemp=pdataclass->switchdatalist.at(type)->iBitmapType;

    max=checkGroupImage(grouptemp,typetemp);

    if(max==65535)
        return;

    loadItemImage(grouptemp,typetemp,max);

    pComBoxOn->setCurrentIndex(pdataclass->switchdatalist.at(type)->iColorOn);
    pComBoxOff->setCurrentIndex(pdataclass->switchdatalist.at(type)->iColorOff);
    pComBoxErr->setCurrentIndex(pdataclass->switchdatalist.at(type)->iColorErr);

    if(65535==pdataclass->switchdatalist.at(type)->iBIOnId)
        pLineEditBION->setValue(0);
    else
        pLineEditBION->setValue(pdataclass->switchdatalist.at(type)->iBIOnId+1);

    if(65535==pdataclass->switchdatalist.at(type)->iBIOffId)
        pLineEditBIOFF->setValue(0);
    else
        pLineEditBIOFF->setValue(pdataclass->switchdatalist.at(type)->iBIOffId+1);


    if(MPUVersion==2)
    {
        pLineEditBOClose->setValue(pdataclass->switchdatalist.at(type)->iBOType*2+2);
        pLineEditBOOpen->setValue(pdataclass->switchdatalist.at(type)->iBOType*2+1);

        for(int i=0;i<moduleobject->HMIBILCConfigMapList.length();i++)
        {
            if(moduleobject->HMIBILCConfigMapList.at(i).wQn==pdataclass->switchdatalist.at(type)->iBOType)
            {
                pComBoxName->setCurrentText(QString(moduleobject->HMIBILCConfigMapList.at(i).str));
                break;
            }
        }
    }
    else
    {
        if(65535==pdataclass->switchdatalist.at(type)->iBOCloseId)
            pLineEditBOClose->setValue(0);
        else
            pLineEditBOClose->setValue(pdataclass->switchdatalist.at(type)->iBOCloseId+1);

        if(65535==pdataclass->switchdatalist.at(type)->iBOOpenId)
            pLineEditBOOpen->setValue(0);
        else
            pLineEditBOOpen->setValue(pdataclass->switchdatalist.at(type)->iBOOpenId+1);
    }





    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
    {
        pLineEditBION->setEnabled(false);
        pLineEditBIOFF->setEnabled(false);
        pLineEditBOClose->setEnabled(false);
        pLineEditBOOpen->setEnabled(false);

        pLineEditBION->setStyleSheet("color:rgb(128,128,128)");
        pLineEditBIOFF->setStyleSheet("color:rgb(128,128,128)");
        pLineEditBOClose->setStyleSheet("color:rgb(128,128,128)");
        pLineEditBOOpen->setStyleSheet("color:rgb(128,128,128)");
    }
    else
    {
        pLineEditBION->installEventFilter((MainWindow *) pKeyviaMainWindow);
        pLineEditBIOFF->installEventFilter((MainWindow *) pKeyviaMainWindow);
        pLineEditBOClose->installEventFilter((MainWindow *) pKeyviaMainWindow);
        pLineEditBOOpen->installEventFilter((MainWindow *) pKeyviaMainWindow);
    }
}

void  KeyviaNoteBox2::setText(QString str)
{
    text->setText(str);
    text->adjustSize();
}
void  KeyviaNoteBox2::on_pBtnSave_clicked()
{

    emit dialogClosed();
    this->close();
}

void  KeyviaNoteBox2::on_pBtnCancle_clicked()
{
    emit dialogClosed();
    this->close();
}














KeyviaNoteBox3::KeyviaNoteBox3(QWidget *parent) :
    QFrame(parent)
{
    this->showNormal();


    this->setFrameShape(QFrame::Panel);
    this->setFrameShadow(QFrame::Raised);
    this->setLineWidth(5);


    QPalette paMain(this->palette());
#ifdef Q_OS_LINUX
    paMain.setColor(QPalette::Background,QColor(80,120,200));
#else
    paMain.setColor(QPalette::Background,QColor(200,120,80));
#endif

    setPalette(paMain);


    setAutoFillBackground(true);
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);


    QHBoxLayout *textLayout = new QHBoxLayout();
    text = new QLabel(this);

    text->setText(tr(""));
    text->setWordWrap(true);
    text->setAlignment(Qt::AlignCenter);
    text->adjustSize();
    textLayout->addWidget(text);

    QHBoxLayout *pBtnsHLayout = new QHBoxLayout();
    pBtnSave = new QPushButton(this);

    pBtnSave->setText(tr("OK"));
    pBtnCancle = new QPushButton(this);

    pBtnCancle->setText(tr("CANCLE"));
#ifdef Q_OS_LINUX
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnCancle->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnCancle->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pBtnsHLayout->addStretch();
    pBtnsHLayout->addWidget(pBtnSave);
    pBtnsHLayout->addWidget(pBtnCancle);
    pBtnsHLayout->addStretch();

    QHBoxLayout *pProcessBarHLayout = new QHBoxLayout();
    m_pProcessBar=new QProgressBar(this);

#ifdef Q_OS_LINUX
    m_pProcessBar->setStyleSheet("QProgressBar::chunk { background-color: rgb(204,124,98) }"
                                 "QProgressBar {text-align: center}");
#else
    m_pProcessBar->setStyleSheet("QProgressBar::chunk { background-color: rgb(98,124,204) }"
                                 "QProgressBar {text-align: center}");
#endif

    m_pProcessBar->setAutoFillBackground(true);
    m_pProcessBar->setPalette(paMain);

    pProcessBarHLayout->setAlignment(Qt::AlignCenter);
    pProcessBarHLayout->addWidget(m_pProcessBar);

    QHBoxLayout *pProcessBaLabelrHLayout = new QHBoxLayout();
    m_pProcessBarLabel = new QLabel(this);
    m_pProcessBarLabel->setGeometry(30,5,260,30);

    m_pProcessBarLabelPre = new QLabel(this);
    m_pProcessBarLabelPre->setText(tr(""));
    pProcessBaLabelrHLayout->setAlignment(Qt::AlignCenter);
    pProcessBaLabelrHLayout->addWidget(m_pProcessBarLabelPre);
    pProcessBaLabelrHLayout->addWidget(m_pProcessBarLabel);

    m_pProcessBar->setHidden(true);
    m_pProcessBarLabel->setHidden(true);
    m_pProcessBarLabelPre->setHidden(true);


    mainLayout->addLayout(textLayout);
    mainLayout->addLayout(pProcessBaLabelrHLayout);
    mainLayout->addLayout(pProcessBarHLayout);
    mainLayout->addLayout(pBtnsHLayout);

    connect(pBtnSave,SIGNAL(clicked()),this,SLOT(on_pBtnSave_clicked()));
    connect(pBtnCancle,SIGNAL(clicked()),this,SLOT(on_pBtnCancle_clicked()));

    pBtnCancle->setVisible(false);

}
void  KeyviaNoteBox3::on_pBtnSave_clicked()
{

    emit dialogClosed();
    this->close();
}

void  KeyviaNoteBox3::on_pBtnCancle_clicked()
{
    emit dialogClosed();
    this->close();
}
void  KeyviaNoteBox3::setText(QString str)
{
    text->setText(str);
    text->adjustSize();
}

void  KeyviaNoteBox3::setProcessBarShow(bool show)
{

    m_pProcessBar->setHidden(!show);
    m_pProcessBarLabel->setHidden(!show);
    m_pProcessBarLabelPre->setHidden(!show);
    pBtnSave->setHidden(true);
}

void  KeyviaNoteBox3::setProcessBarRange(int range)
{
    m_pProcessBar->setRange(0,range);
    m_pProcessBar->setMinimum(0);
    m_pProcessBar->setMaximum(range);
}

void  KeyviaNoteBox3::setProcessBarValue(int value)
{
    m_pProcessBar->setValue(value);
}

void  KeyviaNoteBox3::setProcessBarName(QString name)
{
    m_pProcessBarLabel->setText(name);
}
void  KeyviaNoteBox3::setProcessBarBtnshow(bool show)
{
    pBtnSave->setHidden(!show);
    m_pProcessBar->setHidden(show);
}








KeyviaNoteBox4::KeyviaNoteBox4(QString showstr,QWidget *parent) :
    QFrame(parent)
{
    this->showNormal();
    this->setFrameShape(QFrame::Panel);
    this->setFrameShadow(QFrame::Raised);
    this->setLineWidth(5);

    QPalette paMain(this->palette());
#ifdef Q_OS_LINUX
    paMain.setColor(QPalette::Background,QColor(80,120,200));
#else
    paMain.setColor(QPalette::Background,QColor(200,120,80));
#endif
    setAutoFillBackground(true);
    setPalette(paMain);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);
    QHBoxLayout *textLayout = new QHBoxLayout();
    text = new QLabel(this);

    text->setText(showstr);
    text->setWordWrap(true);
    text->setAlignment(Qt::AlignJustify);
    text->setMinimumWidth(360);
    text->setMaximumWidth(360);
    text->adjustSize();
    textLayout->addWidget(text);

    QHBoxLayout *pBtnsHLayout = new QHBoxLayout();
    pBtnOK = new QPushButton(this);
    pBtnOK->setText(tr("OK"));


    pBtnClick = new QPushButton(this);
    pBtnClick->setText(tr("Simulate a Click"));

#ifdef Q_OS_LINUX
    pBtnOK->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnClick->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnOK->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnClick->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pBtnsHLayout->addStretch();
    pBtnsHLayout->addWidget(pBtnOK);
    pBtnsHLayout->addWidget(pBtnClick);
    pBtnsHLayout->addStretch();

    mainLayout->addLayout(textLayout);
    mainLayout->addLayout(pBtnsHLayout);

    connect(pBtnOK,SIGNAL(clicked()),this,SLOT(on_pBtnSave_clicked()));
    connect(pBtnClick,SIGNAL(clicked()),this,SLOT(on_pBtnClick_clicked()));

}
void  KeyviaNoteBox4::on_pBtnSave_clicked()
{

    emit dialogClosed();
    this->close();
}
void  KeyviaNoteBox4::on_pBtnClick_clicked()
{
    emit pBtnPressedSignal(text->text());
    this->close();
}

void  KeyviaNoteBox4::setText(QString str)
{

    text->setText(str);
    text->adjustSize();
}

