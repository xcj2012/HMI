#include "keyviarestoredialog.h"
#include "ui_keyviarestoredialog.h"
#include "input/frmnum.h"
KeyviaRestoreDialog::KeyviaRestoreDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::KeyviaRestoreDialog)
{

    ui->setupUi(this);
    frmNum *l = new frmNum(this);
    l->setRot(screenrot);
    connect(this,SIGNAL(focusChanged(QWidget*,QWidget*)),l,SLOT(focusChanged(QWidget*,QWidget*)));
#ifdef Q_OS_LINUX
    connect(((MainWindow *)(pKeyviaMainWindow))->keys,SIGNAL(sentKeyEvent(input_event)),l,SLOT(receiveKeyEvent(input_event)),Qt::DirectConnection);
#endif
    this->ui->lineEditCode->installEventFilter(this);
    this->ui->lineEditCode->setEchoMode(QLineEdit::Password);
    this->ui->lineEditCode->setMaxLength(8);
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

    this->ui->QLabelDynammicCode->setText(tr("Dynamic Code:")+QString::number(dwDynamicCode,16));
//    this->ui->lineEditCode->installEventFilter((MainWindow *)pKeyviaMainWindow);
    //pDynamicCodeTextLabel->setPalette(paWhite);


//    this->ui->lineEditCode->setText("");
//    this->ui->lineEditCode->setEnabled(true);
//    this->ui->lineEditCode->setFixedWidth(150);


}

KeyviaRestoreDialog::~KeyviaRestoreDialog()
{
    delete ui;
}

void  KeyviaRestoreDialog::on_pushButton_OK_clicked()
{
    WORD dynamicPW = this->ui->lineEditCode->text().toInt();
    if(dynamicPW == wPassword)
    {
        accept();
    }
    else
    {
        NoteBox(tr(""),tr("Wrong password. Provide customer service the dynameic code to get password."),this->parentWidget(),QMessageBox::Information);
        // NoteBox2(tr("Wrong password,please input again."),this);
    }
}

void  KeyviaRestoreDialog::on_pushButton_CANCLE_clicked()
{
    reject();
}
WORD KeyviaRestoreDialog::getDynamicPassword(DWORD dwInput)
{
    BYTE * pBuf = (BYTE *)(&dwInput);
    for(int i = 0 ; i< 4 ; i++)
        KeyviaDebug() << "pBuf[i]" <<QString::number(pBuf[i] , 16);
    WORD    wRes = kCalCheckSum(pBuf,4);
    KeyviaDebug() << "kCalCheckSum:" << QString::number(wRes,16);
    return  (wRes%PASSWORD_MAX);
    KeyviaDebug() << "wRes%PASSWORD_MAX:" << QString::number(wRes%PASSWORD_MAX,16);
}
WORD KeyviaRestoreDialog::kCalCheckSum(const BYTE *pBuf,DWORD nLen)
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

    KeyviaDebug() << "nIndex" << QString::number(nIndex);
    wTmp = wBaseArray[nIndex];
    KeyviaDebug() << "wTmp" << QString::number(wTmp);
    for(i = 0 ; i < nLen ;i++)
    {
        wTmp += pBuf[i];
    }
    return ~wTmp;
}


bool KeyviaRestoreDialog::eventFilter(QObject *obj, QEvent *event)
{
#if 0
    //KeyviaDebug() << " MainWindow::eventFilter(QObject *obj, QEvent *event3)";
    static QObject* oldobj = NULL;
    static QObject* oldoldobj = NULL;
    if(oldobj == oldoldobj)
    {
        oldobj = NULL;
    }
    int i = 0;
    KeyviaDebug() << " RestoreDialog::eventFilter(QObject *obj, QEvent *event2)";
    if(obj->inherits("QLineEdit")||obj->inherits("QTimeEdit")/*||obj->inherits("KeyviaTableWidget")*/)
    {
        if(event->type() == QEvent::FocusIn)
        {
            i = 1;
            emit focusChanged((QWidget*)oldobj,(QWidget*)obj);
            oldoldobj = oldobj;
            oldobj = obj;
            KeyviaDebug() << "foucs in";
        }
        if(event->type() == QEvent::Hide)
        {
            i = 1;
            emit focusChanged(NULL,NULL);
        }
        if(event->type() == QEvent::MouseButtonPress)
        {
            emit focusChanged(NULL,(QWidget*)obj);
        }

        //KeyviaDebug() << " MainWindow::eventFilter(QObject *obj, QEvent *event)";

    }
    //return QWidget::eventFilter(obj, event);
#endif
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
        if(event->type() == QEvent::FocusIn)
        {
            //i = 1;
            emit focusChanged((QWidget*)oldobj,(QWidget*)obj);
            oldoldobj = oldobj;
            oldobj = obj;
            KeyviaDebug() << "foucs in";
        }else  if(event->type() == QEvent::FocusOut)
        {
            //i = 1;
            emit focusChanged(NULL,NULL);
        }
        if(event->type() == QEvent::Hide)
        {
            //i = 1;
            emit focusChanged(NULL,NULL);
        }

        if(event->type() == QEvent::MouseButtonPress)
        {
            emit focusChanged(NULL,(QWidget*)obj);
        }

        //KeyviaDebug() << " MainWindow::eventFilter(QObject *obj, QEvent *event)";

    }
    return QWidget::eventFilter(obj, event);
}
