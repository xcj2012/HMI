#include "keyvialineedit.h"

KeyviaLineEdit::KeyviaLineEdit(QWidget *parent) :
    QLineEdit(parent)
{

    connect(pNumWidget,SIGNAL(CursortBackSignal()),this,SLOT(CursortBack()));
    connect(pNumWidget,SIGNAL(CursortForwardSignal()),this,SLOT(CursortForward()));

    connect(pNumWidget,SIGNAL(PlusMinusSignal()),this,SLOT(PlusMinusSlot()));
}

void  KeyviaLineEdit::mousePressEvent(QMouseEvent *e)
{
    QLineEdit::mousePressEvent(e);
    emit clicked();
}
void  KeyviaLineEdit::PlusMinusSlot()
{
    setText(QString::number(text().toInt()*-1));
}

void  KeyviaLineEdit::CursortBack()
{
    if(!this->hasFocus())
        return;
     this->setCursorPosition((1+this->cursorPosition())%(1+text().size()));
}

void  KeyviaLineEdit::CursortForward()
{
    if(!this->hasFocus())
        return;
     this->setCursorPosition((this->cursorPosition()+(1+text().size())-1)%(1+text().size()));
}


bool KeyviaLineEdit::event(QEvent *e)
{
    if(  e->type() == QEvent::KeyPress)
    {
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
                 return true;
            break;
        case Qt::Key_Left:
                return true;
            break;
        case Qt::Key_Right:
                return true;
            break;
        case Qt::Key_Up:

            break;
        case Qt::Key_Down:

            break;
        case Qt::Key_Stop:

            break;
        case Qt::Key_Open:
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
            break;

        default:
            break;
        }
    }

    return QLineEdit::event(e);
}


