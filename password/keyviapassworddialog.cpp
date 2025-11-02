#include "keyviapassworddialog.h"
#include "ui_keyviapassworddialog.h"

KeyviaPasswordDialog::KeyviaPasswordDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::KeyviaPasswordDialog)
{

    ui->setupUi(this);
    frmNum *l = new frmNum(this);
    pNumPass = l;
    l->setRot(screenrot);
    connect(this,SIGNAL(focusChanged(QWidget*,QWidget*)),l,SLOT(focusChanged(QWidget*,QWidget*)));
#ifdef Q_OS_LINUX
    connect(((MainWindow *)(pKeyviaMainWindow))->keys,SIGNAL(sentKeyEvent(input_event)),l,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif
    //    connect(((MainWindow *)(pKeyviaMainWindow))->keys,SIGNAL(signalBackspace()),this,SLOT(on_pBtn_Backspace_clicked()),Qt::DirectConnection);
//    connect(l,SIGNAL(frmNumIsClosed()),this,SLOT(on_frmNumIsClosed_clicked()));

    this->ui->lineEdit_password->installEventFilter(this);
    this->ui->lineEdit_password->setEchoMode(QLineEdit::Password);
    this->ui->lineEdit_password->setMaxLength(8);

    myusertype = AdministratorUser;
    this->ui->groupBox_title->setTitle(tr("Administrator Password"));


    connect(((MainWindow *)(pKeyviaMainWindow)),SIGNAL(CloseAuthWindowSignal()),this,SLOT(on_pBtn_CANCLE_clicked()));





    if(bReadyRemoteAccess)
    {

        this->ui->lineEdit_password->setEnabled(false);
        disconnect(this,SIGNAL(focusChanged(QWidget*,QWidget*)),l,SLOT(focusChanged(QWidget*,QWidget*)));

        if(accessTimeRemain>0)
        {
            this->ui->groupBox_title->setTitle(tr("Remote Auth."));
//            accept();
        }
        else
        {
          ui->pBtn_OK->setEnabled(false);
          this->ui->groupBox_title->setTitle(tr("Please Log In on The Password Window"));

          this->ui->lineEdit_password->setText(currentLogInPassWord);

          QTimer::singleShot(5000,ui->pBtn_CANCLE,SLOT(click()));
        }
    }



}
KeyviaPasswordDialog::KeyviaPasswordDialog(QWidget *parent,TUserClass usertype) :
    QDialog(parent),
    ui(new Ui::KeyviaPasswordDialog)
{
    ui->setupUi(this);
    frmNum *l = new frmNum(this);
    pNumPass = l;
    l->setRot(screenrot);
    connect(this,SIGNAL(focusChanged(QWidget*,QWidget*)),l,SLOT(focusChanged(QWidget*,QWidget*)));
#ifdef Q_OS_LINUX
    connect(((MainWindow *)(pKeyviaMainWindow))->keys,SIGNAL(sentKeyEvent(input_event)),l,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif
    //    connect(((MainWindow *)(pKeyviaMainWindow))->keys,SIGNAL(signalBackspace()),this,SLOT(on_pBtn_Backspace_clicked()),Qt::DirectConnection);
//    connect(l,SIGNAL(frmNumIsClosed()),this,SLOT(on_frmNumIsClosed_clicked()));


#ifdef Q_OS_LINUX
    ui->pBtn_OK->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    ui->pBtn_CANCLE->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    ui->pBtn_OK->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    ui->pBtn_CANCLE->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif


    setTabOrder(ui->lineEdit_password,ui->pBtn_CANCLE);
    setTabOrder(ui->pBtn_CANCLE,ui->pBtn_OK);
    setTabOrder(ui->pBtn_OK,ui->lineEdit_password);


    frmNumfocusStatus=false;
    fristBackspace=true;
    this->ui->lineEdit_password->installEventFilter(this);
    this->ui->lineEdit_password->setEchoMode(QLineEdit::Password);
    this->ui->lineEdit_password->setMaxLength(8);
    myusertype = usertype;
    if(myusertype == AdvancedUser)
        this->ui->groupBox_title->setTitle(tr("Password: User/Administrator"));
    else
    {
        myusertype = AdministratorUser;
        this->ui->groupBox_title->setTitle(tr("Administrator Password"));
    }

    connect(((MainWindow *)(pKeyviaMainWindow)),SIGNAL(CloseAuthWindowSignal()),this,SLOT(on_pBtn_CANCLE_clicked()));

    if(bReadyRemoteAccess)
    {

        this->ui->lineEdit_password->setEnabled(false);
        disconnect(this,SIGNAL(focusChanged(QWidget*,QWidget*)),l,SLOT(focusChanged(QWidget*,QWidget*)));

        if(accessTimeRemain>0)
        {
            this->ui->groupBox_title->setTitle(tr("Remote Auth."));
//            accept();
        }
        else
        {
          ui->pBtn_OK->setEnabled(false);
          this->ui->groupBox_title->setTitle(tr("Please Log In on The Password Window"));


          this->ui->lineEdit_password->setText(currentLogInPassWord);



          QTimer::singleShot(5000,ui->pBtn_CANCLE,SLOT(click()));
        }
    }
}

KeyviaPasswordDialog::~KeyviaPasswordDialog()
{
    pNumPass=NULL;
    delete ui;
}

void  KeyviaPasswordDialog::on_pBtn_OK_clicked()
{

    QString inputText= "";
    if(this->ui->lineEdit_password->text() == NULL)
    {

        inputText = "";
    }
    else
        inputText = this->ui->lineEdit_password->text();


    QByteArray inputPassword = this->ui->lineEdit_password->text().toLatin1();

    QByteArray advancedPassword(advancedUserPassword, 8);
    QByteArray adminitPassword(admintUserPassword, 8);

    int len = inputPassword.size();
    inputPassword.resize(8);
    memset(inputPassword.data() + len, 0, 8 - len);


    if(bReadyRemoteAccess)
    {
        accept();
        return;
    }


    if (myusertype == AdministratorUser && inputPassword == adminitPassword)
    {
        accept();
    }
    else if(myusertype == AdvancedUser &&  (inputPassword == adminitPassword ||inputPassword== advancedPassword))
    {
        accept();
    }
    else
    {
        NoteBox(tr(""),tr("Wrong password. please input again."),this->parentWidget(),QMessageBox::Information);
        // NoteBox2(tr("Wrong password,please input again."),this);
    }

}

void  KeyviaPasswordDialog::on_pBtn_CANCLE_clicked()
{
    reject();
}
bool KeyviaPasswordDialog::eventFilter(QObject *obj, QEvent *event)
{
    //KeyviaDebug() << " MainWindow::eventFilter(QObject *obj, QEvent *event3)";
    static QObject* oldobj = NULL;
    static QObject* oldoldobj = NULL;
    if(oldobj == oldoldobj)
    {
        oldobj = NULL;
    }
    //int i = 0;

    //KeyviaDebug() << " MainWindow::eventFilter(QObject *obj, QEvent *event2)";
    if(obj->inherits("QLineEdit")||obj->inherits("QTimeEdit")/*||obj->inherits("KeyviaTableWidget")*/)
    {
        //KeyviaDebug()<<event->type();


        if(event->type() == QEvent::FocusIn)
        {
            //i = 1;
            emit focusChanged((QWidget*)oldobj,(QWidget*)obj);
            oldoldobj = oldobj;
            oldobj = obj;
            frmNumfocusStatus = true;
            //KeyviaDebug() << "foucs in";
        }else  if(event->type() == QEvent::FocusOut)
        {
            //i = 1;
            //KeyviaDebug()<<"foucs out";
            frmNumfocusStatus = false;
            emit focusChanged(NULL,NULL);
        }
        if(event->type() == QEvent::Hide)
        {
           //i = 1;
            //KeyviaDebug()<<"Hide";
            emit focusChanged(NULL,NULL);

        }

        if(event->type() == QEvent::MouseButtonPress)
        {
            //KeyviaDebug()<<"MouseButtonPress";
            emit focusChanged(NULL,(QWidget*)obj);
        }



        //KeyviaDebug() << " MainWindow::eventFilter(QObject *obj, QEvent *event)";

    }
    return QWidget::eventFilter(obj, event);
}
#if 0
bool KeyviaPasswordDialog::eventFilter(QObject *obj, QEvent *event)
{

    //KeyviaDebug() << " MainWindow::eventFilter(QObject *obj, QEvent *event3)";
    static QObject* oldobj = NULL;
    static QObject* oldoldobj = NULL;
    static bool flag = false;
    if(oldobj == oldoldobj)
    {
        oldobj = NULL;
    }
    int i = 0;
    //KeyviaDebug() << " MainWindow::eventFilter(QObject *obj, QEvent *event2)";

    if(obj->inherits("QLineEdit")||obj->inherits("QTimeEdit")/*||obj->inherits("KeyviaTableWidget")*/)
        {
        if(event->type() == QEvent::Enter)
        {
            flag = true;

        }
        if(event->type() == QEvent::FocusIn && flag == true)
        {
            i = 1;
            emit focusChanged((QWidget*)oldobj,(QWidget*)obj);
            oldoldobj = oldobj;
            oldobj = obj;
            KeyviaDebug() << "foucs in";
        }
        if(event->type() == QEvent::FocusOut)
        {
            flag = false;
            i = 1;
            emit focusChanged(NULL,NULL);
        }
        else if(event->type() == QEvent::Hide)
        {
            i = 1;
            emit focusChanged(NULL,NULL);
        }
        else if(event->type() == QEvent::MouseButtonPress)
        {
            emit focusChanged(NULL,(QWidget*)obj);
        }

        //KeyviaDebug() << " MainWindow::eventFilter(QObject *obj, QEvent *event)";

    }
    else
    {
        emit focusChanged(NULL,NULL);
    }
    return QWidget::eventFilter(obj, event);
}
#endif




KeyviaPasswordDialogFull::KeyviaPasswordDialogFull(QWidget *parent) :
    QDialog(parent)
{

    finishLoadThis=false;
    setContentsMargins(0,0,0,0);
    QVBoxLayout *KeyviaAccessInputVLayout = new QVBoxLayout();
    KeyviaAccessInputVLayout->setContentsMargins(0,0,0,0);
    setLayout(KeyviaAccessInputVLayout);
    setFixedSize(440,160);

    setGeometry(20,140,440,160);

    this->setWindowFlags(Qt::Tool | Qt::WindowStaysOnTopHint | Qt::FramelessWindowHint);

//    QPalette palette = this->palette();
//    palette.setBrush(QPalette::Background,QColor(50,50,50,150));
//    this->setPalette(palette);



    QPalette pal_title(this->palette());
#ifdef Q_OS_LINUX
    if (iColorStyle==1)
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_R,TITLE_BACK_COLOR_G,TITLE_BACK_COLOR_B));
    else
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_R_2,TITLE_BACK_COLOR_G_2,TITLE_BACK_COLOR_B_2));
#else
    if (iColorStyle==1)
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_B,TITLE_BACK_COLOR_G,TITLE_BACK_COLOR_R));
    else
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_B_2,TITLE_BACK_COLOR_G_2,TITLE_BACK_COLOR_R_2));

#endif

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    this->setAutoFillBackground(true);



    QHBoxLayout *RowPasswordType=new QHBoxLayout();
    QHBoxLayout *RowLineEdit=new QHBoxLayout();
    QHBoxLayout *RowButtons=new QHBoxLayout();


    KeyviaAccessInputVLayout->addSpacing(5);
    KeyviaAccessInputVLayout->addLayout(RowPasswordType);
    KeyviaAccessInputVLayout->addLayout(RowLineEdit);
    KeyviaAccessInputVLayout->addLayout(RowButtons);


    QPixmap imap(1,40);
    imap.fill(Qt::transparent);
    QIcon icon(imap);


    QLabel *ptypetpre=new QLabel(this);
//    ptypetpre->setPalette(paWhite);
    ptypetpre->setText(tr("Username:"));
    typeCom = new QComboBox(this);
    typeCom->setIconSize(QSize(1,40));
    ptypetpre->setAlignment(Qt::AlignVCenter|Qt::AlignRight);

    ptypetpre->setFixedSize(80,40);
    typeCom->setFixedSize(150,40);
    typeCom->addItem(icon,"User");
    typeCom->addItem(icon,"Administrator");
    typeCom->addItem(icon,tr("Custom"));

    ptypeEdit=new QLineEdit(this);
    ptypeEdit->hide();
    ptypeEdit->setFixedSize(150,40);


    RowPasswordType->addStretch();
    RowPasswordType->addWidget(ptypetpre);
    RowPasswordType->addWidget(typeCom);
    RowPasswordType->addWidget(ptypeEdit);
    RowPasswordType->addStretch();


    QLabel *pLineEditpre=new QLabel(this);
    pLineEditpre->setText(tr("Password:"));
    pLineEditpre->setAlignment(Qt::AlignVCenter|Qt::AlignRight);
//    pLineEditpre->setPalette(paWhite);


    pLineEdit=new QLineEdit(this);
    RowLineEdit->addStretch();
    RowLineEdit->addWidget(pLineEditpre);
    RowLineEdit->addWidget(pLineEdit);
    RowLineEdit->addStretch();

    pLineEditpre->setFixedSize(80,40);
    pLineEdit->setFixedSize(150,40);

    pLineEdit->setEchoMode(QLineEdit::Password);





    QPushButton *buttonOK=new QPushButton(this);
    QPushButton *buttonCh=new QPushButton(this);

    buttonOK->setText(tr("OK"));
    buttonCh->setText(tr("Cancel"));

    buttonOK->setStyleSheet((QString)COL_NORMAL2);
    buttonCh->setStyleSheet((QString)COL_NORMAL2);

    RowButtons->addStretch();
    RowButtons->addWidget(buttonOK);
    RowButtons->addSpacing(10);
    RowButtons->addWidget(buttonCh) ;
    RowButtons->addStretch();


    buttonOK->setFixedSize(150,45);
    buttonCh->setFixedSize(150,45);


    connect(buttonOK,SIGNAL(pressed()),this,SLOT(on_pBtn_OK_clicked()));
    connect(buttonCh,SIGNAL(pressed()),this,SLOT(on_pBtn_OK_clicked()));


    connect(typeCom,SIGNAL(currentTextChanged(QString)),this,SLOT(switchToCustomInput()));

    finishLoadThis=true;


    if(qByteArrayCurrentLanguage.toUpper()=="DE-DE")
      keyBoardFull= new  KeyviaAccessInputWidget(this,0);
    else
      keyBoardFull= new  KeyviaAccessInputWidget(this,1);


    keyBoardFull->hide();


    pLineEdit->installEventFilter(keyBoardFull);
    ptypeEdit->installEventFilter(keyBoardFull);


}
void  KeyviaPasswordDialogFull::on_pBtn_OK_clicked()
{
    if(!finishLoadThis)
        return;

    keyBoardFull->hide();

    accept();
}

void  KeyviaPasswordDialogFull::on_pBtn_CANCLE_clicked()
{
    if(!finishLoadThis)
        return;

    keyBoardFull->hide();

    reject();
}

void  KeyviaPasswordDialogFull::switchToCustomInput()
{

    if(!finishLoadThis)
        return;

    if(typeCom->currentIndex()!=(typeCom->count()-1))
        return;

    ptypeEdit->show();
    typeCom->hide();

}

KeyviaPasswordDialogFull::~KeyviaPasswordDialogFull()
{
    keyBoardFull->close();
}
