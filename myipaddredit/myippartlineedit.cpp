// MyIpPartLineEdit.cpp
#include "myippartlineedit.h"
#include <QIntValidator>
#include <QKeyEvent>


//#include <QDebug>   //调试需要
MyIpPartLineEdit::MyIpPartLineEdit(QWidget *parent/* = 0*/)
: QLineEdit(parent)
{
    next_tab_ = NULL;

    this->setMaxLength(3);
    this->setFrame(false);
    this->setAlignment(Qt::AlignCenter);


    QValidator *validator = new QIntValidator(0, 255, this); //输入范围0-255
    this->setValidator(validator);

    connect(this, SIGNAL(textEdited(const QString&)), this, SLOT(text_edited(const QString&)));

    connect(((MainWindow*)(pKeyviaMainWindow))->lfrmNum,SIGNAL(CursortBackSignal()),this,SLOT(CursortBack()));
    connect(((MainWindow*)(pKeyviaMainWindow))->lfrmNum,SIGNAL(CursortForwardSignal()),this,SLOT(CursortForward()));
}

MyIpPartLineEdit::~MyIpPartLineEdit(void)
{
}

void  MyIpPartLineEdit::focusInEvent(QFocusEvent *e)
{
    this->selectAll();
    QLineEdit::focusInEvent(e);
}

void  MyIpPartLineEdit::CursortBack()
{
    this->setCursorPosition((1+this->cursorPosition())%(1+text().size()));
}

void  MyIpPartLineEdit::CursortForward()
{
     this->setCursorPosition((this->cursorPosition()+(1+text().size())-1)%(1+text().size()));
}


void  MyIpPartLineEdit::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Period)
    {
        if (next_tab_)
        {
            next_tab_->setFocus();
            next_tab_->selectAll();
        }
    }
    QLineEdit::keyPressEvent(event);
}

void  MyIpPartLineEdit::text_edited(const QString& text)
{
    QIntValidator v(0, 255, this);
    QString ipaddr = text;
    int pos = 0;
    QValidator::State state = v.validate(ipaddr, pos);
    if (state == QValidator::Acceptable)
    {
        if (ipaddr.size() > 1)
        {
            this->setText(QString::number(ipaddr.toInt())); //及时更新控件内容，防止出现00/000现象 zjm@20170410
            if (ipaddr.size() == 2)
            {
                int ipnum = ipaddr.toInt();

                if (ipnum > 25)
                {
                    if (next_tab_)
                    {
                        next_tab_->setFocus();
                        next_tab_->selectAll();
                    }
                }
            }
            else
            {
                if (next_tab_)
                {
                    next_tab_->setFocus();
                    next_tab_->selectAll();
                }
            }
        }
    }
}
bool MyIpPartLineEdit::event(QEvent *e)
{
//    QString sel;
//    int pos ;
//    int value;
    if(  e->type() == QEvent::KeyPress)
    {
        //return true;
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
        switch(ke->key())
        {
        case 0:
            break;
        case Qt::Key_ChannelUp:
            break;
        case Qt::Key_ChannelDown:
            break;
        case Qt::Key_Tab://数字键盘的Tab键
            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
//            if(pNumPass->isVisible())
                 return true;
            break;
        case Qt::Key_Left:
//            if(pNumPass->isVisible())
                return true;
            break;
        case Qt::Key_Right:
//            if(pNumPass->isVisible())
                return true;
            break;
        case Qt::Key_Up:

            break;
        case Qt::Key_Down:

            break;
        case Qt::Key_Stop:

            break;
        case Qt::Key_Open:
            //Never do here
            break;
        case Qt::Key_Backspace:

            break;

        default:
            break;
        }
    }
    else if(e->type() == QEvent::KeyRelease)
    {
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
        switch(ke->key())
        {
        case Qt::Key_ChannelUp:
            break;
        case Qt::Key_ChannelDown:
            break;
        case Qt::Key_Tab://数字键盘的Tab键
            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键

            break;
        case Qt::Key_Left:

            break;
        case Qt::Key_Right:

            break;
        case Qt::Key_Up:

            break;
        case Qt::Key_Down:

            break;
        case Qt::Key_Stop:

            break;
        case Qt::Key_Open:
            //Never do here
            break;

        default:
            break;
        }
    }

    return QLineEdit::event(e);
}
