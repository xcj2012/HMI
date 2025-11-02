#include "keyviasettingswitchframe.h"
#include "global/global.h"
KeyviaSettingSwitchFrame::KeyviaSettingSwitchFrame(QWidget *parent) :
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

    QHBoxLayout *switchFromLayout = new QHBoxLayout(this);
    QLabel *switchFromLabel = new QLabel(this);
    switchFromLineEdit = new QLabel(this);
    switchFromLabel->setText(tr("Active Group"));
    switchFromLabel->setFixedWidth(180);
    switchFromLabel->setWordWrap(true); 
    switchFromLineEdit->setFixedWidth(50);
    switchFromLayout->addStretch();
    switchFromLayout->addWidget(switchFromLabel);
    switchFromLayout->addWidget(switchFromLineEdit);
    switchFromLayout->addStretch();

    QHBoxLayout *switchToLayout = new QHBoxLayout(this);
    QLabel *switchToLabel = new QLabel(this);
    switchToLineEdit = new KeyviaSpinBox(this);
    switchToLineEdit->setObjectName("spinboxSettingGroup");
    switchToLabel->setText(tr("To Activate Group"));
    switchToLabel->setFixedWidth(180);
    switchToLabel->setWordWrap(true);

    QHBoxLayout *totalGroupLayout = new QHBoxLayout(this);
    QLabel *totalGroupLabel = new QLabel(this);
    QLabel *totalGroup = new QLabel(this);
    totalGroupLabel->setText(tr("Total Group"));
    totalGroupLabel->setFixedWidth(180);

    if(bDebugMode)
        totalGroup->setText(QString::number(KF13_MAX_GROUP_NUM));
    else  if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        totalGroup->setText("8");
    else
        totalGroup->setText(tr("4"));



    totalGroup->setFixedWidth(50);

    totalGroupLayout->addStretch();
    totalGroupLayout->addWidget(totalGroupLabel);
    totalGroupLayout->addWidget(totalGroup);
    totalGroupLayout->addStretch();

    if(iColorStyle==2)
    {
        QPalette paText(this->palette());
        paText.setColor(QPalette::WindowText,Qt::white);
        switchFromLabel->setPalette(paText);
        switchFromLineEdit->setPalette(paText);
        switchToLabel->setPalette(paText);
        totalGroupLabel->setPalette(paText);
        totalGroup->setPalette(paText);
    }

    switchToLineEdit->installEventFilter(((MainWindow *)pKeyviaMainWindow));
    switchToLineEdit->setFixedWidth(50);

    if(bDebugMode)
        switchToLineEdit->setRange(1,KF13_MAX_GROUP_NUM);
    else
        switchToLineEdit->setRange(0,999);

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

    switchToLayout->addStretch();
    switchToLayout->addWidget(switchToLabel);
    switchToLayout->addWidget(switchToLineEdit);
    switchToLayout->addLayout(zonesVlayout);
    switchToLayout->addStretch();

    QHBoxLayout *pBtnsHLayout = new QHBoxLayout();
    pBtnSave = new QPushButton(this);

    pBtnSave->setText(tr("OK"));
    pBtnCancle = new QPushButton(this);

    pBtnCancle->setText(tr("CANCLE"));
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

    mainLayout->addLayout(switchFromLayout);
    mainLayout->addLayout(totalGroupLayout);
    mainLayout->addLayout(switchToLayout);
    mainLayout->addLayout(pBtnsHLayout);

    connect(pBtnSave,SIGNAL(clicked()),this,SLOT(on_pBtnSave_clicked()));
    connect(pBtnCancle,SIGNAL(clicked()),this,SLOT(on_pBtnCancle_clicked()));

    connect(zonesUp,SIGNAL(clicked()),this,SLOT(zonesUpClicked()));
    connect(zonesDown,SIGNAL(clicked()),this,SLOT(zonesDownClicked()));

    connect(pNumWidget,SIGNAL(keyvia_enter()),this,SLOT(valueChanged()));
}
void  KeyviaSettingSwitchFrame::zonesUpClicked()
{
    if(bDebugMode)
        switchToLineEdit->setValue( (switchToLineEdit->value() + KF13_MAX_GROUP_NUM)%KF13_MAX_GROUP_NUM+1);
    else if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        switchToLineEdit->setValue( (switchToLineEdit->value() + 8)%8+1);
    else
        switchToLineEdit->setValue( (switchToLineEdit->value() + 4)%4+1);
}
void  KeyviaSettingSwitchFrame::zonesDownClicked()
{
    if(bDebugMode)
        switchToLineEdit->setValue( (switchToLineEdit->value()+ KF13_MAX_GROUP_NUM- 2)%KF13_MAX_GROUP_NUM +1);
    else if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        switchToLineEdit->setValue( (switchToLineEdit->value()+ 8- 2)%8 +1);
    else
        switchToLineEdit->setValue( (switchToLineEdit->value()+ 4- 2)%4 +1);

}
void  KeyviaSettingSwitchFrame::setupCurrentAreaLineEdit(int currentarea)
{
    switchFromLineEdit->setText(QString::number(currentarea+1));
    switchToLineEdit->setValue(currentarea+1);
}
void  KeyviaSettingSwitchFrame::valueChanged()
{
    int max;

    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        max=8;
    else
        max=4;

    if(switchToLineEdit->value()>max)
        switchToLineEdit->setValue(max);
    else if(switchToLineEdit->value()==0)
        switchToLineEdit->setValue(1);
}
void  KeyviaSettingSwitchFrame::on_pBtnSave_clicked()
{
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget()->parentWidget())->enableReturnKey();
        return;
    }
    //2018.4.3 zjm 修改界面显示为1-4,原0-15
    WORD target = switchToLineEdit->value()-1;
    emit switchSignalSettingSlot(target);
    emit dialogClosed();


    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+102,0,QString::number(target+1).toUtf8(),0));


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+101,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    this->close();
}

void  KeyviaSettingSwitchFrame::on_pBtnCancle_clicked()
{
    emit dialogClosed();
    this->close();
}
