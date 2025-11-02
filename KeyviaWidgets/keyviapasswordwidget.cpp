/*************************************************************************
*
*   文件名称：KeyviaPasswordWidget
*
*
*   软件模块：密码设置页面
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
#include "keyviapasswordwidget.h"
KeyviaPasswordWidget::KeyviaPasswordWidget(QWidget *parent) :
    QWidget(parent)
{
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    setGeometry(0,0,480,570);
}
/*********************************************************************************************
*函数名 : setupWidget
*函数功能描述 : 构建密码设置页面 step1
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
void  KeyviaPasswordWidget::setupWidget()
{
    QVBoxLayout *mainVLayout = new QVBoxLayout(this);
    setLayout(mainVLayout);
    setContentsMargins(0,0,0,0);
    mainVLayout->setContentsMargins(0,0,0,0);
    passWordWidget = new QWidget(this);
    mainVLayout->addWidget(passWordWidget);
    setuppassWordWidget();

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;

}
/*********************************************************************************************
*函数名 : setuppassWordWidget
*函数功能描述 : 构建密码设置页面 step2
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

void  KeyviaPasswordWidget::showPasswdLogin()
{


    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_ACCESS;

        message.data.resize(1+32+32);
        memset(message.data.data(),0,1+32+32);

        message.data[0]=0x01;

        QByteArray userName=plogInUserNameLineEdit->text().toLatin1();

        memcpy(message.data.data()+1,userName.data(),strlen(userName.data()));

        QByteArray passWD=plogInPasswordLineEdit->text().toLatin1();

        memcpy(message.data.data()+1+32,passWD.data(),strlen(passWD.data()));


        currentLogInPassWord=QString::fromUtf8(passWD);
        currentLogInName=QString::fromUtf8(userName);

        qDebug()<<userName<<strlen(userName.data());


        emit sendSetUsersPasswordMessage(message);


        plogOnNotLabel->setText(tr("Logging In, Please Wait."));
    }




}
void  KeyviaPasswordWidget::showPasswdLogOut()
{

    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_ACCESS;

        message.data.resize(1+32+32);
        memset(message.data.data(),0,1+32+32);

        message.data[0]=0x02;

        QByteArray userName=plogInUserNameLineEdit->text().toLatin1();

        memcpy(message.data.data()+1,userName.data(),strlen(userName.data()));


        emit sendSetUsersPasswordMessage(message);


        plogOnNotLabel->setText(tr("Logging Out, Please Wait."));

    }


}
void  KeyviaPasswordWidget::ValidAuthenticationSlot()
{


    if(!bReadyRemoteAccess)
        return;

    if((accessTimeRemain==1)||(accessTimeRemain==2))
    {
        typeCom->show();
        plogInUserNameLineEdit->hide();

        typeCom->setEnabled(true);
        plogInPasswordLineEdit->setEnabled(true);


        pBbtnLogOut->setEnabled(false);
        pBbtnLogin->setEnabled(true);

        plogOnNotLabel->setText("");
    }
    else if(accessTimeRemain>2)
    {
        if(!typeCom->isHidden())
           typeCom->hide();

        if(plogInUserNameLineEdit->isHidden())
           plogInUserNameLineEdit->show();

        if(typeCom->isEnabled())
           typeCom->setEnabled(false);

        if(plogInPasswordLineEdit->isEnabled())
        {
           plogInPasswordLineEdit->setEnabled(false);
        }

        if(!pBbtnLogOut->isEnabled())
           pBbtnLogOut->setEnabled(true);

        if(pBbtnLogin->isEnabled())
           pBbtnLogin->setEnabled(false);

        plogOnNotLabel->setText(tr("Authentication Period")+":"+QString::number(accessTimeRemain)+"s");
    }
}

void  KeyviaPasswordWidget::setuppassWordWidget()
{

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    QGroupBox *pLogOnGBox=new QGroupBox(this);


    pLogOnGBox->setPalette(paWhite);
    pLogOnGBox->setTitle(tr("Log In"));
    pLogOnGBox->setFixedHeight(200);



    QVBoxLayout* pLogOnVBox = new QVBoxLayout();
    pLogOnGBox->setLayout(pLogOnVBox);

    QHBoxLayout* pLogInUserNameHBox = new QHBoxLayout();
    QLabel *plogInUserNamePreLabel = new QLabel(this);
    plogInUserNamePreLabel->setFixedSize(170,40);
    plogInUserNamePreLabel->setPalette(paWhite);
    plogInUserNamePreLabel->setText(tr("Username")+":");
    plogInUserNamePreLabel->setWordWrap(true);
    plogInUserNamePreLabel->setFixedWidth(150);
    plogInUserNamePreLabel->setAlignment(Qt::AlignVCenter|Qt::AlignRight);

    QPixmap imap(1,40);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    typeCom = new QComboBox(this);
    typeCom->setIconSize(QSize(1,40));
    typeCom->setFixedSize(170,40);
    typeCom->addItem(icon,"Advanced User");
    typeCom->addItem(icon,"Administrator");
    typeCom->addItem(icon,tr("Custom"));
    typeCom->setCurrentIndex(0);

    plogInUserNameLineEdit=new QLineEdit(this);
    plogInUserNameLineEdit->setFixedSize(170,40);
    plogInUserNameLineEdit->hide();

    plogInUserNameLineEdit->setMaxLength(32);

    pLogInUserNameHBox->addStretch();
    pLogInUserNameHBox->addWidget(plogInUserNamePreLabel);
    pLogInUserNameHBox->addWidget(typeCom);
    pLogInUserNameHBox->addWidget(plogInUserNameLineEdit);
    pLogInUserNameHBox->addStretch();

    connect(typeCom,SIGNAL(activated(QString)),this,SLOT(switchToCustomInput()));


    switchToCustomInput();


    QHBoxLayout* pLogInPasswordHBox = new QHBoxLayout();
    QLabel *plogInPasswordPreLabel = new QLabel(this);
    plogInPasswordPreLabel->setFixedSize(170,40);
    plogInPasswordPreLabel->setPalette(paWhite);
    plogInPasswordPreLabel->setText(tr("Password")+":");
    plogInPasswordPreLabel->setWordWrap(true);
    plogInPasswordPreLabel->setFixedWidth(150);
    plogInPasswordPreLabel->setAlignment(Qt::AlignVCenter|Qt::AlignRight);


    plogInPasswordLineEdit=new QLineEdit(this);
    plogInPasswordLineEdit->setFixedSize(170,40);

    plogInPasswordLineEdit->setEchoMode(QLineEdit::Password);

    pLogInPasswordHBox->addStretch();
    pLogInPasswordHBox->addWidget(plogInPasswordPreLabel);
    pLogInPasswordHBox->addWidget(plogInPasswordLineEdit);
    pLogInPasswordHBox->addStretch();



    QHBoxLayout* pLogInPushButtonHBox = new QHBoxLayout();

    pBbtnLogin  = new QPushButton(this);
    pBbtnLogin->setFixedWidth(90);
    pBbtnLogin->setText(tr("Log In"));
    pBbtnLogin->setFixedHeight(40);

    pBbtnLogOut  = new QPushButton(this);
    pBbtnLogOut->setFixedWidth(90);
    pBbtnLogOut->setText(tr("Log Out"));
    pBbtnLogOut->setFixedHeight(40);


    pLogInPushButtonHBox->addStretch();
    pLogInPushButtonHBox->addWidget(pBbtnLogin);
    pLogInPushButtonHBox->addSpacing(10);
    pLogInPushButtonHBox->addWidget(pBbtnLogOut);
    pLogInPushButtonHBox->addStretch();



    QHBoxLayout* pLogOnNoteHBox = new QHBoxLayout();

    plogOnNotLabel = new QLabel(this);
    plogOnNotLabel->setPalette(paWhite);

    pLogOnNoteHBox->addSpacing(60);
    pLogOnNoteHBox->addWidget(plogOnNotLabel);
    pLogOnNoteHBox->addStretch();


    if(accessTimeRemain>0)
    {
       plogInPasswordLineEdit->setEnabled(false);
//       plogInUserNameLineEdit->setEnabled(false);
       typeCom->setEnabled(false);
       pBbtnLogin->setEnabled(false);

//       plogInPasswordLineEdit->setText(currentLogInPassWord);
//       plogInUserNameLineEdit->setText(currentLogInName);

       typeCom->hide();
       plogInUserNameLineEdit->show();


    }
    else
    {
       typeCom->show();
       plogInUserNameLineEdit->hide();

       typeCom->setEnabled(true);
       plogInPasswordLineEdit->setEnabled(true);
//       plogInUserNameLineEdit->setEnabled(true);


       pBbtnLogOut->setEnabled(false);
       pBbtnLogin->setEnabled(true);
    }


    plogOnNotLabel->setFixedWidth(400);


    pLogOnVBox->addLayout(pLogInUserNameHBox);
    pLogOnVBox->addLayout(pLogInPasswordHBox);
    pLogOnVBox->addStretch();
    pLogOnVBox->addLayout(pLogInPushButtonHBox);
    pLogOnVBox->addLayout(pLogOnNoteHBox);


    if(qByteArrayCurrentLanguage.toUpper()=="DE-DE")
      keyBoardFull= new  KeyviaAccessInputWidget(this,0);
    else
      keyBoardFull= new  KeyviaAccessInputWidget(this,1);


    plogInUserNameLineEdit->installEventFilter(keyBoardFull);
    plogInPasswordLineEdit->installEventFilter(keyBoardFull);

    connect(keyBoardFull,SIGNAL(finishInputText()),this,SLOT(saveCustomUserName()));


    QTimer *pTimer=new QTimer(this);

    connect(pTimer,SIGNAL(timeout()),this,SLOT(ValidAuthenticationSlot()));

    pTimer->start(1000);


    connect(pBbtnLogin,SIGNAL(clicked(bool)),this,SLOT(showPasswdLogin()));
    connect(pBbtnLogOut,SIGNAL(clicked(bool)),this,SLOT(showPasswdLogOut()));

/********************************/

    QGroupBox *pChangePasswordGBox=new QGroupBox(this);
    pChangePasswordGBox->setPalette(paWhite);
    pChangePasswordGBox->setTitle(tr("Change Password"));



    QVBoxLayout *passWordAllVLayout = new QVBoxLayout();

    passWordAllVLayout->addWidget(pLogOnGBox);
    passWordAllVLayout->addWidget(pChangePasswordGBox);


    passWordWidget->setLayout(passWordAllVLayout);


    passWordVLayout = new QVBoxLayout();

    pChangePasswordGBox->setLayout(passWordVLayout);


    pTypeHBox = new QHBoxLayout();
    pOldHBox = new QHBoxLayout();
    pNewHBox = new QHBoxLayout();
    pConfirmHBox = new QHBoxLayout();
    pDynamicHBox = new QHBoxLayout();
    pPbtnHBox = new QHBoxLayout();


    pTypeLabel = new QLabel(this);
    pTypeLabel->setPalette(paWhite);
    pTypeLabel->setFixedSize(170,40);
    pTypeLabel->setAlignment(Qt::AlignVCenter|Qt::AlignRight);
    pTypeComboBox = new QComboBox(this->parentWidget());
    pTypeLabel->setText(tr("Password Type")+":");
    pTypeComboBox->addItem(icon,tr("Advanced user"));
    pTypeComboBox->addItem(icon,tr("Administrator"));

    pTypeComboBox->setIconSize(QSize(1,40));

    pTypeComboBox->setFixedSize(170,40);
    pTypeHBox->addStretch();
    pTypeHBox->addWidget(pTypeLabel);
    pTypeHBox->addWidget(pTypeComboBox);
    pTypeHBox->addStretch();

    pOldLabel  = new QLabel(this);
    pOldLabel->setFixedSize(170,40);
    pOldLabel->setAlignment(Qt::AlignVCenter|Qt::AlignRight);
    pOldLabel->setPalette(paWhite);
    pOldLineEdit = new KeyviaLineEdit(this);
    pOldLineEdit->setEchoMode(KeyviaLineEdit::Password);
    pOldLineEdit->setMaxLength(8);
    pOldLineEdit->installEventFilter(this->parent()->parent());
    pOldLabel->setText(tr("Old Password")+":");
    pOldLineEdit->setFixedSize(170,40);
    pOldHBox->addStretch();
    pOldHBox->addWidget(pOldLabel);

    pOldHBox->addWidget(pOldLineEdit);
    pOldHBox->addStretch();

    pNewLabel  = new QLabel(this);
    pNewLabel->setPalette(paWhite);
    pNewLabel->setFixedSize(170,40);
    pNewLabel->setAlignment(Qt::AlignVCenter|Qt::AlignRight);
    pNewLineEdit = new KeyviaLineEdit(this);
    pNewLineEdit->setEchoMode(KeyviaLineEdit::Password);
    pNewLineEdit->setMaxLength(8);
    pNewLineEdit->installEventFilter(this->parent()->parent());
    pNewLabel->setText(tr("New Password")+":");
    pNewLineEdit->setFixedSize(170,40);
    pNewHBox->addStretch();
    pNewHBox->addWidget(pNewLabel);

    pNewHBox->addWidget(pNewLineEdit);
    pNewHBox->addStretch();

    pConfirmLabel  = new QLabel(this);
    pConfirmLabel->setPalette(paWhite);
    pConfirmLabel->setFixedSize(170,40);
    pConfirmLabel->setAlignment(Qt::AlignVCenter|Qt::AlignRight);
    pConfirmLineEdit = new KeyviaLineEdit(this);
    pConfirmLineEdit->setEchoMode(KeyviaLineEdit::Password);
    pConfirmLineEdit->setMaxLength(8);
    pConfirmLineEdit->installEventFilter(this->parent()->parent());
    pConfirmLabel->setText(tr("Confirm Password")+":");
    pConfirmLineEdit->setFixedSize(170,40);
    pConfirmHBox->addStretch();
    pConfirmHBox->addWidget(pConfirmLabel);

    pConfirmHBox->addWidget(pConfirmLineEdit);
    pConfirmHBox->addStretch();

    wBaseArray[0] = 0X1245;
    wBaseArray[1] = 0X4590;
    wBaseArray[2] = 0X890;
    wBaseArray[3] = 0Xfe89;
    wBaseArray[4] = 0X55aa;
    wBaseArray[5] = 0Xeb90;
    wBaseArray[6] = 0X9034;
    wBaseArray[7] = 0Xeb90;
    wBaseArray[8] = 0X5fe3;
    wBaseArray[9] = 0X93e3;

    int seed = QDateTime::currentDateTime().time().second();
    srand(seed);
    int randNUM = rand()%0xFFFF;
    dwDynamicCode = randNUM;

    wPassword = getDynamicPassword(dwDynamicCode);

    pDynamicCodeTextLabel  = new QLabel(this);
    pDynamicCodeTextLabel->setFixedSize(170,40);
    pDynamicCodeTextLabel->setAlignment(Qt::AlignVCenter|Qt::AlignRight);
    pDynamicCodeTextLabel->setPalette(paWhite);
    pDynamicCodeLineEdit = new KeyviaLineEdit(this);
    pDynamicCodeTextLabel->setText(tr("Dynamic Code:")+QString::number(dwDynamicCode,16));
    pDynamicCodeLineEdit->installEventFilter((MainWindow *)pKeyviaMainWindow);

    pDynamicCodeLineEdit->setText("");
    pDynamicCodeLineEdit->setEnabled(true);
    pDynamicCodeLineEdit->setFixedSize(170,40);


    pDynamicHBox->addStretch();
    pDynamicHBox->addWidget(pDynamicCodeTextLabel);

    pDynamicHBox->addWidget(pDynamicCodeLineEdit);
    pDynamicHBox->addStretch();



    QPushButton *pBbtnSave  = new QPushButton(this);
    pBbtnSave->setText(tr("SAVE"));
    pBbtnSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
      pBbtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
      pBbtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBbtnSave);
    pPbtnHBox->addStretch();

    pInfoHBox  = new QHBoxLayout();
    pInfoLabel = new QLabel(this);
    pInfoLabel->setFixedHeight(70);
    pInfoHBox->addStretch();
    pInfoHBox->addWidget(pInfoLabel);
    pInfoHBox->addStretch();

    if(iColorStyle==2)
       pInfoLabel->setPalette(paWhite);

    passWordVLayout->addSpacing(30);

    passWordVLayout->addLayout(pTypeHBox);
    passWordVLayout->addLayout(pOldHBox);
    passWordVLayout->addLayout(pNewHBox);
    passWordVLayout->addLayout(pConfirmHBox);
    passWordVLayout->addLayout(pDynamicHBox);
    passWordVLayout->addSpacing(15);
    passWordVLayout->addLayout(pPbtnHBox);
    passWordVLayout->addLayout(pInfoHBox);

    connect(pBbtnSave,SIGNAL(clicked()),this,SLOT(pBtnSaveclicked()));
    connect(pTypeComboBox,SIGNAL(currentIndexChanged(int)),this,SLOT(passwdclear()));


    connect(this,SIGNAL(sendSetUsersPasswordMessage(TRXMessage)),
           ((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_SystemCfgMessage(TRXMessage)),
           this,SLOT(receiveMessage(TRXMessage)));

    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_getAccessMessage(TRXMessage)),
           this,SLOT(receiveMessage(TRXMessage)));



    if(!bReadyRemoteAccess)
    {
        pLogOnGBox->hide();
    }
    else
    {

        pChangePasswordGBox->hide();
        passWordAllVLayout->addSpacing(150);
    }



}

void  KeyviaPasswordWidget::saveCustomUserName()
{

//    qDebug()<<"Save Custom User Name 0";


    if(typeCom->currentIndex()!=(typeCom->count()-1))
        return;

    if(!plogInUserNameLineEdit->hasFocus())
        return;

    QFile CustomUsrFile(QDir::currentPath()+"/customusr.txt");


//    qDebug()<<"Save Custom User Name";

    if(true == CustomUsrFile.open(QIODevice::WriteOnly))
    {


//        qDebug()<<"Save Custom User Name 2";

        QByteArray CustomUsrFileALL;

        CustomUsrFileALL=plogInUserNameLineEdit->text().toLatin1();

        CustomUsrFile.write(CustomUsrFileALL);

        CustomUsrFile.close();
    }

}

void  KeyviaPasswordWidget::switchToCustomInput()
{

    if(typeCom->currentIndex()<(typeCom->count()-1))
    {
        plogInUserNameLineEdit->setText(typeCom->currentText());
        return;
    }
    else
    {
        QFile CustomUsrFile(QDir::currentPath()+"/customusr.txt");

        if(true == CustomUsrFile.open(QIODevice::ReadOnly))
        {
            QByteArray CustomUsrFileALL;
            CustomUsrFileALL=CustomUsrFile.readAll();
            CustomUsrFile.close();

            plogInUserNameLineEdit->setText(CustomUsrFileALL);
        }
        else
        {
            plogInUserNameLineEdit->setText("");
        }

        plogInUserNameLineEdit->show();
        typeCom->hide();
    }

}


/*********************************************************************************************
*函数名 : setuppassWordWidget
*函数功能描述 : 构建密码设置页面 step2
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
void  KeyviaPasswordWidget::setupLoginWidget()
{
    QVBoxLayout *loginVLayout = new QVBoxLayout();
    loginWidget->setLayout(loginVLayout);

    QHBoxLayout *LoginPassWordHLay = new QHBoxLayout();
    QLabel *LoginPassWordLabel = new QLabel();
    LoginPassWordLabel->setFixedWidth(100);

    pLoginPassWordLineEdit = new KeyviaLineEdit(this);
    pLoginPassWordLineEdit->setEchoMode(KeyviaLineEdit::Password);
    pLoginPassWordLineEdit->setMaxLength(8);
    pLoginPassWordLineEdit->installEventFilter(this->parent()->parent());

    LoginPassWordLabel->setText(tr("PassWord"));

    LoginPassWordHLay->addSpacing(100);
    LoginPassWordHLay->addWidget(LoginPassWordLabel);
    LoginPassWordHLay->addWidget(pLoginPassWordLineEdit);
    LoginPassWordHLay->addSpacing(100);


    QHBoxLayout *UserHLay = new QHBoxLayout();
    QLabel *UserLabel = new QLabel();
    UserLabel->setFixedWidth(100);
    pUserCom = new QComboBox(this->parentWidget());

    UserLabel->setText(tr("Account"));
    pUserCom->addItem(tr("Guest"));
    pUserCom->addItem(tr("User"));
    pUserCom->addItem(tr("Administerors"));
    UserHLay->addSpacing(100);
    UserHLay->addWidget(UserLabel);
    UserHLay->addWidget(pUserCom);
    UserHLay->addSpacing(100);


    QHBoxLayout *pPbtnHBox = new QHBoxLayout();

    pBbtnLogin  = new QPushButton(this);
    pBbtnLogin->setText(tr("Login"));

#ifdef Q_OS_LINUX
    pBbtnLogin->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBbtnLogin->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBbtnLogin);
    pPbtnHBox->addStretch();

    QHBoxLayout *pLoginInfoHBox  = new QHBoxLayout();
    pLoginInfoLabel = new QLabel(this);

    pLoginInfoLabel->setFixedHeight(70);
    pLoginInfoHBox->addStretch();
    pLoginInfoHBox->addWidget(pLoginInfoLabel);
    pLoginInfoHBox->addStretch();

    loginVLayout->addSpacing(60);
    loginVLayout->addStretch();
    loginVLayout->addLayout(pLoginInfoHBox);
    loginVLayout->addSpacing(40);
    loginVLayout->addLayout(UserHLay);
    loginVLayout->addSpacing(40);
    loginVLayout->addLayout(LoginPassWordHLay);
    loginVLayout->addSpacing(40);
    loginVLayout->addLayout(pPbtnHBox);
    loginVLayout->addStretch();

}
void  KeyviaPasswordWidget::pBtnSaveclicked()
{
    QByteArray oddPassword = pOldLineEdit->text().toLatin1();
    QByteArray newPassword = pNewLineEdit->text().toLatin1();
    QByteArray new2Password = pConfirmLineEdit->text().toLatin1();

    QByteArray normalPassword(normalUserPassword, 8);
    QByteArray advancedPassword(advancedUserPassword, 8);
    QByteArray adminitPassword(admintUserPassword, 8);

    int len = oddPassword.size();
    oddPassword.resize(8);
    memset(oddPassword.data() + len, 0, 8 - len);

    char newPW[8];
    memset(newPW, 0, 8);
    memcpy(newPW, newPassword.data(), newPassword.size());

    WORD dynamicPW = pDynamicCodeLineEdit->text().toInt();

    if (new2Password == newPassword)
    {
        int index = pTypeComboBox->currentIndex();
        if ((index == 0))
        {
            if(dynamicPW == wPassword)
            {
                modifyPassword2(AdvancedUser, newPW);
                pInfoLabel->setText(tr("Dynamic Code right,Password setting ..."));

                QByteArray title;
                title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+69,0,"",0));

                QByteArray log;
                log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+71+pTypeComboBox->currentIndex(),LOG_INDEX_BASE+73,"",0));

                emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

            }
            else
                {
                if (oddPassword == advancedPassword)
                {
                    modifyPassword2(AdvancedUser, newPW);
                    pInfoLabel->setText(tr("Password setting ..."));

                    QByteArray title;
                    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+69,0,"",0));

                    QByteArray log;
                    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+71+pTypeComboBox->currentIndex(),LOG_INDEX_BASE+73,"",0));


                    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


                }
                else
                {
                    pInfoLabel->setText(tr("Old Password wrong"));

                    QByteArray title;
                    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+69,0,"",0));

                    QByteArray log;
                    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+71+pTypeComboBox->currentIndex(),LOG_INDEX_BASE+74,"",0));

                    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
                }
            }
        }
        else if(index == 1)
        {
            if(dynamicPW == wPassword)
            {
                modifyPassword2(AdministratorUser, newPW);
                pInfoLabel->setText(tr("Dynamic Code right,Password setting ..."));

                QByteArray title;
                title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+69,0,"",0));

                QByteArray log;
                log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+71+pTypeComboBox->currentIndex(),LOG_INDEX_BASE+73,"",0));


                emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

            }
            else
            {
                if (oddPassword == adminitPassword)
                {
                    modifyPassword2(AdministratorUser, newPW);
                    pInfoLabel->setText(tr("Password setting ..."));

                    QByteArray title;
                    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+69,0,"",0));

                    QByteArray log;
                    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+71+pTypeComboBox->currentIndex(),LOG_INDEX_BASE+73,"",0));
                    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
                }
                else
                {
                    pInfoLabel->setText(tr("Old Password wrong"));

                    QByteArray title;
                    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+69,0,"",0));

                    QByteArray log;
                    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+71+pTypeComboBox->currentIndex(),LOG_INDEX_BASE+74,"",0));

                    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

                }
            }
        }

    }
    else
    {
        pInfoLabel->setText(tr("Confirm Password different"));
    }
    passwdclear();
}
bool KeyviaPasswordWidget::modifyPassword(int UserClass, char * password)
{
    QString filePath =  QDir::currentPath() + "/config/keyvia.ind";

    char PWCode[9];
    memset(PWCode, 0, 9);
    encodePassword(password, PWCode, 8);

    QFile file(filePath);
    if(true == file.open(QIODevice::ReadWrite))
    {
        switch(UserClass)
        {
        case 0:
            {
                file.seek(1);
                file.write(PWCode, 8);
                break;
            }
        case 1:
            {
                file.seek(9);
                file.write(PWCode, 8);
                break;
            }
        case 2:
            {
                file.seek(17);
                file.write(PWCode, 8);
                break;
            }
        default:
            {
                return false;
            }
        }
        file.close();
        return true;
    }
    else
    {
        return false;
    }
}
void   KeyviaPasswordWidget::modifyPassword2(TUserClass userType, char * password)
{
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_SETCOMMADDRESS;
        message.data[0] = 4;
        if(userType == AdvancedUser)
        {

            for(int i = 0 ; i < 8 ; i++)
            {
                message.data[1+i] =  password[i];
            }

            for(int i = 0 ; i < 8 ; i++)
            {
                message.data[9+i] =  admintUserPassword[i];
            }
        }
        else if(userType == AdministratorUser)
        {
            for(int i = 0 ; i < 8 ; i++)
            {
                message.data[1+i] =  advancedUserPassword[i];
            }

            for(int i = 0 ; i < 8 ; i++)
            {
                message.data[9+i] =  password[i];
            }
        }
        emit sendSetUsersPasswordMessage(message);
    }
}
void  KeyviaPasswordWidget::receiveMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(message.id == ID_SETCOMMADDRESS)
    {
        QByteArray data = message.data;
        BYTE parameter = data[13];
        if (0x20 == (data[10]&0x20))
        {
            pInfoLabel->setText(tr("Password setting failed."));
            return;
        }
        if(4 == parameter)
        {
//            KeyviaDebug() << "set UserPassword";
            for(int i = 0 ; i < 8 ; i++)
            {
                advancedUserPassword[i] = data[i +14];
//                KeyviaDebug() << QString::number(data[i +14],16);
            }
//            KeyviaDebug() << "admintUserPassword";
            for(int i = 0 ; i < 8 ; i++)
            {
                admintUserPassword[i] = data[i +22];
//                KeyviaDebug() << QString::number(data[i +22],16);
            }
            bHaveGetUsersPassword = true;

        }
        pInfoLabel->setText(tr("Password setting successfully."));

    }


    if(message.id == ID_ACCESS)
    {
        QByteArray data = message.data;

       BYTE Type=data[13];

//       qDebug()<<"ID_ACCESS BACK"<<Type;

       if(Type==0)
       {
           plogOnNotLabel->setText(tr("Invalid Data Returned"));
           qDebug()<<"Invalid Data Returned";
           return;
       }

       if(Type==1)
       {
           QByteArray UserName;
           UserName.resize(32);
           memcpy(UserName.data(),data.data()+1,32);

           BYTE Res=data[13+32+1];

           if(Res==0)
           {
               plogOnNotLabel->setText(tr("Invalid Log In Data Returned"));
               qDebug()<<"Invalid Data Returned";
               return;
           }

           if(Res==1)//success
           {
               TRXMessage message;
               message.type = 0;
               message.id = ID_ACCESS;
               message.data[0]=0x03;

               emit sendSetUsersPasswordMessage(message);

               plogOnNotLabel->setText(tr("Log In Success"));

               qDebug()<<"Log In Success";

               return;
           }

           if(Res==2)
           {
               plogOnNotLabel->setText(tr("Auth. Failed‌. Username"));

               qDebug()<<"Auth. Failed‌. Username";

               return;
           }

           if(Res==3)
           {
               plogOnNotLabel->setText(tr("Auth. Failed‌. Password"));

               qDebug()<<"Auth. Failed‌. Password";
               return;
           }

           return;
       }


       if(Type==2)
       {

           QByteArray UserName;
           UserName.resize(32);
           memcpy(UserName.data(),data.data()+1,32);

           BYTE Res=data[13+32+1];

           if(Res==4)
           {
               plogOnNotLabel->setText(tr("Log Out Success"));
               accessTimeRemain=0;

               typeCom->show();
               plogInUserNameLineEdit->hide();

               typeCom->setEnabled(true);
               plogInPasswordLineEdit->setEnabled(true);
               plogInUserNameLineEdit->setEnabled(true);

               pBbtnLogOut->setEnabled(false);
               pBbtnLogin->setEnabled(true);

               plogOnNotLabel->setText("");
               return;
           }

           if(Res==5)
           {
               plogOnNotLabel->setText(tr("Invalid Username"));
               return;
           }

           return;
       }


//       if(Type==3)
//       {
//           QByteArray UserName;
//           UserName.resize(32);
//           memcpy(UserName.data(),data.data()+1,32);

//           BYTE Res=data[13+32];

//           if(Res==6)
//           {
//               WORD iTimeOut=MAKEWORD(data[13+32+2],data[13+32+1]);

//               accessTimeRemain=iTimeOut;

//               return;
//           }

//           return;
//       }

    }


}

void  KeyviaPasswordWidget::passwdclear()
{
    pOldLineEdit->clear();
    pNewLineEdit->clear();
    pConfirmLineEdit->clear();
}
WORD KeyviaPasswordWidget::getDynamicPassword(DWORD dwInput)
{
    BYTE * pBuf = (BYTE *)(&dwInput);
    WORD    wRes = kCalCheckSum(pBuf,4);
    return  (wRes%PASSWORD_MAX);
}
WORD KeyviaPasswordWidget::kCalCheckSum(const BYTE *pBuf,DWORD nLen)
{
    WORD    wTmp = 0;
    DWORD   i;
    if(pBuf == NULL)
    {
        KeyviaDebug() << "pBuf == NULL";
        return 0;
    }
    for(i = 0; i < nLen;i++)
    {
        wTmp += pBuf[i];
    }
    int nIndex = wTmp%9;
    wTmp = wBaseArray[nIndex];
    for(i = 0 ; i < nLen ;i++)
    {
        wTmp += pBuf[i];
    }
    return ~wTmp;
}
