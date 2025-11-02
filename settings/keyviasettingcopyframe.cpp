#include "keyviasettingcopyframe.h"

KeyviaSettingCopyFrame::KeyviaSettingCopyFrame(QWidget *parent) :
    QFrame(parent)
{
    this->showNormal();

    this->setFrameShape(QFrame::Panel);
    this->setFrameShadow(QFrame::Raised);
    this->setLineWidth(5);


    QPalette paMain(this->palette());
    if(iColorStyle==1)
         paMain.setColor(QPalette::Background,QColor(200,120,80));
    else
#ifdef Q_OS_LINUX
        paMain.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_B_2));

#else
        paMain.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_R_2));

#endif
 setAutoFillBackground(true);
    setPalette(paMain);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);

    QHBoxLayout *totalGroupLayout = new QHBoxLayout(this);
    QLabel *totalGroupLabel = new QLabel(this);
    QLabel *totalGroup = new QLabel(this);
    totalGroupLabel->setText(tr("Total Group"));
    totalGroupLabel->setFixedWidth(180);

    if(bDebugMode)
        totalGroup->setText(QString::number(KF13_MAX_GROUP_NUM));
    else if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        totalGroup->setText("8");
    else
        totalGroup->setText(tr("4"));


    totalGroup->setFixedWidth(80);
    totalGroupLayout->addStretch();
    totalGroupLayout->addWidget(totalGroupLabel);
    totalGroupLayout->addWidget(totalGroup);
    totalGroupLayout->addStretch();

    QHBoxLayout *copyFromLayout = new QHBoxLayout(this);
    QLabel *copyFromLabel = new QLabel(this);
    copyFromLineEdit = new KeyviaSpinBox(this);
    copyFromLineEdit->setObjectName("spinboxSettingGroup");

    copyFromLabel->setText(tr("Copy From"));
    copyFromLabel->setFixedWidth(180);
    copyFromLabel->setWordWrap(true);
    copyFromLineEdit->installEventFilter(((MainWindow *)pKeyviaMainWindow));
    copyFromLineEdit->setFixedWidth(50);
    if(bDebugMode)
    copyFromLineEdit->setRange(1,KF13_MAX_GROUP_NUM);
    else
    copyFromLineEdit->setRange(0,999);

    copyFromLineEdit->setStyleSheet("QSpinBox::up-button,QSpinBox::down-button{width:0px;}");

    zonesUp=new QPushButton;
    zonesDown=new QPushButton;

    zonesUp->setFocusPolicy(Qt::ClickFocus);
    zonesDown->setFocusPolicy(Qt::ClickFocus);

    zonesUp->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconUp);
    zonesUp->setStyleSheet("border:none");
    zonesUp->setFixedSize(32,32);
    zonesUp->setIconSize(zonesUp->size());

    zonesDown->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconDown);
    zonesDown->setStyleSheet("border:none");
    zonesDown->setFixedSize(32,32);
    zonesDown->setIconSize(zonesDown->size());

    QVBoxLayout *zonesVlayout=new QVBoxLayout;
    zonesVlayout->addWidget(zonesUp);
    zonesVlayout->addWidget(zonesDown);


    copyFromLayout->addStretch();
    copyFromLayout->addWidget(copyFromLabel);
    copyFromLayout->addWidget(copyFromLineEdit);
    copyFromLayout->addLayout(zonesVlayout);
    copyFromLayout->addStretch();

    QHBoxLayout *copyToLayout = new QHBoxLayout(this);
    QLabel *copyToLabel = new QLabel(this);
    copyToLineEdit = new KeyviaSpinBox(this);
    copyToLineEdit->setObjectName("spinboxSettingGroup");
    copyToLabel->setText(tr("Copy To"));
    copyToLabel->setFixedWidth(180);
    copyToLabel->setWordWrap(true);
    copyToLineEdit->installEventFilter(((MainWindow *)pKeyviaMainWindow));
    copyToLineEdit->setFixedWidth(50);
    if(bDebugMode)
    copyToLineEdit->setRange(1,KF13_MAX_GROUP_NUM);
    else
    copyToLineEdit->setRange(0,999);
    copyToLineEdit->setStyleSheet("QSpinBox::up-button,QSpinBox::down-button{width:0px;}");

    zonesUpTo=new QPushButton;
    zonesDownTo=new QPushButton;

    zonesUpTo->setFocusPolicy(Qt::ClickFocus);
    zonesDownTo->setFocusPolicy(Qt::ClickFocus);

    zonesUpTo->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconUp);
    zonesUpTo->setStyleSheet("border:none");
    zonesUpTo->setFixedSize(32,32);
    zonesUpTo->setIconSize(zonesUp->size());

    zonesDownTo->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconDown);
    zonesDownTo->setStyleSheet("border:none");
    zonesDownTo->setFixedSize(32,32);
    zonesDownTo->setIconSize(zonesDown->size());

    QVBoxLayout *zonesVlayoutTo=new QVBoxLayout;
    zonesVlayoutTo->addWidget(zonesUpTo);
    zonesVlayoutTo->addWidget(zonesDownTo);

    copyToLayout->addStretch();
    copyToLayout->addWidget(copyToLabel);
    copyToLayout->addWidget(copyToLineEdit);
    copyToLayout->addLayout(zonesVlayoutTo);
    copyToLayout->addStretch();


    QHBoxLayout *pBtnsHLayout = new QHBoxLayout();
    pBtnSave = new QPushButton(this);
    //pBtnSave->setFixedWidth(70);
    pBtnSave->setText(tr("OK"));
    pBtnCancle = new QPushButton(this);   
    //pBtnCancle->setFixedWidth(70);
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
    mainLayout->addLayout(totalGroupLayout);
    mainLayout->addLayout(copyFromLayout);
    mainLayout->addStretch();
    mainLayout->addLayout(copyToLayout);
    mainLayout->addStretch();
    mainLayout->addLayout(pBtnsHLayout);

    if(iColorStyle==2)
    {
        QPalette paText(this->palette());
        paText.setColor(QPalette::WindowText,Qt::white);

        totalGroupLabel->setPalette(paText);
        totalGroup->setPalette(paText);
        copyFromLabel->setPalette(paText);
        copyToLabel->setPalette(paText);
    }


    connect(pBtnSave,SIGNAL(clicked()),this,SLOT(on_pBtnSave_clicked()));
    connect(pBtnCancle,SIGNAL(clicked()),this,SLOT(on_pBtnCancle_clicked()));

    connect(zonesUp,SIGNAL(clicked()),this,SLOT(zonesUpClicked()));
    connect(zonesDown,SIGNAL(clicked()),this,SLOT(zonesDownClicked()));

    connect(zonesUpTo,SIGNAL(clicked()),this,SLOT(zonesUpToClicked()));
    connect(zonesDownTo,SIGNAL(clicked()),this,SLOT(zonesDownToClicked()));

    connect(pNumWidget,SIGNAL(keyvia_enter()),this,SLOT(valueChanged()));

}
void  KeyviaSettingCopyFrame::zonesUpClicked()
{
    if(bDebugMode)
        copyFromLineEdit->setValue( (copyFromLineEdit->value() + KF13_MAX_GROUP_NUM)%KF13_MAX_GROUP_NUM+1);
    else if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        copyFromLineEdit->setValue( (copyFromLineEdit->value() + 8)%8+1);
    else
        copyFromLineEdit->setValue( (copyFromLineEdit->value() + 4)%4+1);

}
void  KeyviaSettingCopyFrame::zonesDownClicked()
{
    if(bDebugMode)
        copyFromLineEdit->setValue( (copyFromLineEdit->value()+ KF13_MAX_GROUP_NUM- 2)%KF13_MAX_GROUP_NUM +1);
    else if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        copyFromLineEdit->setValue( (copyFromLineEdit->value()+ 8- 2)%8 +1);
    else
        copyFromLineEdit->setValue( (copyFromLineEdit->value()+ 4- 2)%4 +1);
}
void  KeyviaSettingCopyFrame::zonesUpToClicked()
{
    if(bDebugMode)
        copyToLineEdit->setValue( (copyToLineEdit->value() + KF13_MAX_GROUP_NUM)%KF13_MAX_GROUP_NUM+1);
    else if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        copyToLineEdit->setValue( (copyToLineEdit->value() + 8)%8+1);
    else
        copyToLineEdit->setValue( (copyToLineEdit->value() + 4)%4+1);
}
void  KeyviaSettingCopyFrame::zonesDownToClicked()
{
    if(bDebugMode)
        copyToLineEdit->setValue( (copyToLineEdit->value()+ KF13_MAX_GROUP_NUM- 2)%KF13_MAX_GROUP_NUM +1);
    else if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        copyToLineEdit->setValue( (copyToLineEdit->value()+ 8- 2)%8 +1);
    else
        copyToLineEdit->setValue( (copyToLineEdit->value()+ 4- 2)%4 +1);
}
void  KeyviaSettingCopyFrame::on_pBtnSave_clicked()
{
    ((KeyviaFrameBase*)this->parentWidget()->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        //((KeyviaFrameBase*)this->parentWidget()->parentWidget())->enableReturnKey();

        return;
    }
    //((KeyviaFrameBase*)this->parentWidget()->parentWidget())->enableReturnKey();

//    BYTE wfrom = copyFromLineEdit->text().toInt()-1;
//    BYTE start = copyToLineEdit->text().toInt()-1;
    BYTE wfrom = copyFromLineEdit->value()-1;
    BYTE start = copyToLineEdit->value()-1;
    //BYTE end = this->ui->lineEdit_end->text().toInt()+1;
    BYTE end = start;
    emit copySignalSettingSlot(wfrom,start,end);


    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,(QString::number(wfrom+1)+" "+tr("->")+QString::number(start+1)).toUtf8(),0));


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+100,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


    this->close();
}

void  KeyviaSettingCopyFrame::on_pBtnCancle_clicked()
{
    this->close();
}
void  KeyviaSettingCopyFrame::closeEvent(QCloseEvent *event)
{
    //this->destroy();
    emit dialogClosed();
    QFrame::closeEvent(event);
}

void  KeyviaSettingCopyFrame::setupCurrentAreaLineEdit(int currentarea)
{
    //2018.4.3 zjm 修改界面显示为1-4
    //this->ui->lineEdit_from->setText(QString::number(currentarea));
    //copyFromLineEdit->setText(QString::number(currentarea+1));
    copyFromLineEdit->setValue(currentarea+1);
    copyToLineEdit->setValue(currentarea+1);
}

void  KeyviaSettingCopyFrame::valueChanged()
{

    int max;

    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        max=8;
    else
        max=4;

    if(copyFromLineEdit->value()>max)
        copyFromLineEdit->setValue(max);
    else if(copyFromLineEdit->value()==0)
        copyFromLineEdit->setValue(1);

    if(copyToLineEdit->value()>max)
        copyToLineEdit->setValue(max);
    else if(copyToLineEdit->value()==0)
        copyToLineEdit->setValue(1);
}
