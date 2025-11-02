#include "keyviatableview.h"

KeyviaTableView::KeyviaTableView(QWidget *parent):
    QTableView(parent)
{
#if defined(Q_OS_WIN)
   this->setStyleSheet("selection-background-color:rgb(255,170,85)");
#endif

}

bool KeyviaTableView::event(QEvent *e)
{
    if(  e->type() == QEvent::KeyPress)
    {
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
        switch(ke->key())
        {
        case Qt::Key_ChannelUp:
            break;
        case Qt::Key_ChannelDown:
            break;
        case Qt::Key_Tab://数字键盘的Tab键
            return true;
            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
            emit enterKeyPressed();
            return true;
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
        case Qt::Key_Backspace:
            break;

        default:
            break;
        }
    }
    else if(e->type() == QEvent::KeyRelease)
    {
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
       if(ke->key() == Qt::Key_Tab)
            return true;

    }
    else if(e->type() == QEvent::FocusIn)
    {
    }
    return QTableView::event(e);
}

