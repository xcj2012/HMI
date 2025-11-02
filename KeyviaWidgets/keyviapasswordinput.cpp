/*************************************************************************
*
*   文件名称：keyviapasswordinput
*
*
*   软件模块：密码输入页面（弃用）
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
#include "keyviapasswordinput.h"
/*********************************************************************************************
*函数名 : KeyviaPassWordInput
*函数功能描述 : 创建密码输入页面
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
KeyviaPassWordInput::KeyviaPassWordInput(QWidget *parent) :
    QFrame(parent)
{
    this->showNormal();


    this->setFrameShape(QFrame::Panel);
    this->setFrameShadow(QFrame::Raised);
    this->setLineWidth(5);

    QPalette paMain(this->palette());
    paMain.setColor(QPalette::Background,QColor(80,120,200));
    setAutoFillBackground(true);
    setPalette(paMain);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);


    QHBoxLayout *textLayout = new QHBoxLayout(this);
    text = new QLabel(this);
    text->setText(tr("Input password"));
    text->setFixedWidth(125);

    passWord = new QLineEdit(this);
    passWord->setEchoMode(QLineEdit::Password);
    passWord->setMaxLength(8);
    passWord->installEventFilter((MainWindow *)pKeyviaMainWindow);
    passWord->setFixedWidth(140);

    textLayout->addWidget(text);
    textLayout->addWidget(passWord);

    QHBoxLayout *pBtnsHLayout = new QHBoxLayout();
    pBtnSave = new QPushButton(this);

    pBtnSave->setText(tr("OK"));
    pBtnCancle = new QPushButton(this);

    pBtnCancle->setText(tr("CANCLE"));
#ifdef Q_OS_LINUX
    pBtnCancle->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);border-style:dashed;}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);border-style:dashed;}");
#else
    pBtnCancle->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);border-style:dashed;}");
    pBtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);border-style:dashed;}");
#endif
    info = new QLabel(this);
    info->setWordWrap(true);
    info->setAlignment(Qt::AlignCenter);
    info->adjustSize();


    pBtnsHLayout->addStretch();
    pBtnsHLayout->addWidget(pBtnSave);
    pBtnsHLayout->addWidget(pBtnCancle);
    pBtnsHLayout->addStretch();

    mainLayout->setSpacing(0);
    mainLayout->addStretch();
    mainLayout->addLayout(textLayout);
    mainLayout->addWidget(info);
    mainLayout->addLayout(pBtnsHLayout);
    mainLayout->addStretch();

    connect(pBtnSave,SIGNAL(clicked()),this,SLOT(on_pBtnSave_clicked()));
    connect(pBtnCancle,SIGNAL(clicked()),this,SLOT(on_pBtnCancle_clicked()));

    connect(passWord,SIGNAL(textChanged(QString)),this,SLOT(on_clear_info()));


}
/*********************************************************************************************
*函数名 : on_pBtnSave_clicked
*函数功能描述 : 保存当前设置的密码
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
void  KeyviaPassWordInput::on_pBtnSave_clicked()
{

    QByteArray password = passWord->text().toLatin1();

    QByteArray normalPassword(normalUserPassword, 8);
    QByteArray advancedPassword(advancedUserPassword, 8);
    QByteArray adminitPassword(admintUserPassword, 8);

    int len = password.size();
    password.resize(8);
    memset(password.data() + len, 0, 8 - len);

    if (password == normalPassword)
    {
        emit passwordAccepted(GucessUser);
        emit dialogClosed();
        this->close();
    }
    else if (password == advancedPassword)
    {
        emit passwordAccepted(AdvancedUser);
        emit dialogClosed();
        this->close();
    }
    else if (password == adminitPassword)
    {
        emit passwordAccepted(AdministratorUser);
        emit dialogClosed();
        this->close();
    }else
    {
        NoteBox2(tr("Password is not right."),pKeyviaMainWindow);
        info->setText(tr("Password is not right."));
    }
}
/*********************************************************************************************
*函数名 : on_pBtnCancle_clicked
*函数功能描述 : 关闭此页面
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
void  KeyviaPassWordInput::on_pBtnCancle_clicked()
{
    emit dialogClosed();
    this->close();
}
/*********************************************************************************************
*函数名 : setText
*函数功能描述 : 设定文字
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
void  KeyviaPassWordInput::setText(QString str)
{
    text->setText(str);
    text->adjustSize();
}
void  KeyviaPassWordInput::on_clear_info()
{
    if(info->text() != NULL)
        info->clear();
}
