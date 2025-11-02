#include "keyviaspinbox.h"


KeyviaSpinBox::KeyviaSpinBox(QWidget *parent) :
    QSpinBox(parent)
{
    connect(this->lineEdit(),SIGNAL(cursorPositionChanged(int,int)),this,SLOT(cursorPositionChanged_slot(int,int)) ,Qt::DirectConnection);
    connect(this->lineEdit(),SIGNAL(textChanged(QString)),this,SLOT(cursorValueChanged()) ,Qt::DirectConnection);

    connect(pNumWidget,SIGNAL(CursortBackSignal()),this,SLOT(CursortBack()));
    connect(pNumWidget,SIGNAL(CursortForwardSignal()),this,SLOT(CursortForward()));
    connect(pNumWidget,SIGNAL(InsertValueSignal(QString)),this,SLOT(cursorValueChangedWhenInsertValue(QString)));
    connect(pNumWidget,SIGNAL(BackspaceSignal()),this,SLOT(BackspaceSlot()));

    this->lineEdit()->setCursorPosition(text().size());
    this->setStyleSheet("QSpinBox::up-button,QSpinBox::down-button{width:0px;}");

    currentCursorPosition=text().size()-lineEdit()->cursorPosition();
}

void  KeyviaSpinBox::cursorValueChanged()
{
    if(!this->hasFocus())
        return;
    double dstep = 1;



    int temp = text().size() - lineEdit()->cursorPosition();

    for(int i = 0 ; i < temp ; i++)
    {
        dstep*=10 ;
    }
    //KeyviaDebug() << "::::::::::::::::::::::::::::::::::::::::::::::::::::dstep :" << QString::number(dstep) << ":::::::::::::"<<QString::number(decimals());
    setSingleStep(dstep);

    currentCursorPosition=text().size()-lineEdit()->cursorPosition();

}
void  KeyviaSpinBox::cursorPositionChanged_slot(int pre, int current)
{
    if(!this->hasFocus())
        return;
    (void)pre;
    if(current < 0 || current > text().size())
        return;
    double dstep = 1;
    int temp = text().size() - lineEdit()->cursorPosition();

    for(int i = 0 ; i < temp ; i++)
    {
        dstep*=10 ;
    }

    //KeyviaDebug() << "::::::::::::::::::::::::::::::::::::::::::::::::::::dstep :" << QString::number(dstep);
    setSingleStep(dstep);
    currentCursorPosition=text().size()-lineEdit()->cursorPosition();

}

void  KeyviaSpinBox::cursorValueChangedWhenInsertValue(QString value)
{

    if(!this->hasFocus())
        return;
    if((1==text().size())&&(text().toDouble()==0))
    {
        lineEdit()->setText(value);
    }
    else
    {
        QKeyEvent keyPress(QEvent::KeyPress, 0, Qt::NoModifier, QString(value));
        QApplication::sendEvent(this, &keyPress);
    }
}

void  KeyviaSpinBox::BackspaceSlot()
{
    if(!this->hasFocus())
        return;
    if(text().toInt()<10)
    {
      setValue(0);
    }
}

void  KeyviaSpinBox::CursortBack()
{
    if(!this->hasFocus())
        return;
     lineEdit()->setCursorPosition((1+lineEdit()->cursorPosition())%(1+text().size()));
}

void  KeyviaSpinBox::CursortForward()
{
    if(!this->hasFocus())
        return;

     lineEdit()->setCursorPosition((lineEdit()->cursorPosition()+(1+text().size())-1)%(1+text().size()));
}


bool KeyviaSpinBox::event(QEvent *e)
{
//    QString sel;
//    int pos ;
//    int value;

    if(  e->type() == QEvent::FocusIn)
    {
        lineEdit()->selectAll();
        ((MainWindow*)(pKeyviaMainWindow))->spinBoxTempCurrentValue=lineEdit()->text();
    }
    if(  e->type() == QEvent::KeyPress)
    {
        ((MainWindow*)(pKeyviaMainWindow))->spinBoxTempCurrentValue=lineEdit()->text();
        //return true;
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
        switch(ke->key())
        {
        case Qt::Key_ChannelUp:
            return true;
            break;
        case Qt::Key_ChannelDown:
            return true;
            break;
        case Qt::Key_Tab://数字键盘的Tab键
//            if(0 == lineEdit()->cursorPosition())
//                this->lineEdit()->setCursorPosition(text().size());
//            else
//            {
//                if(text().size() - lineEdit()->cursorPosition()+1 == decimals())
//                    this->lineEdit()->cursorBackward(false,2);
//                else
//                    this->lineEdit()->cursorBackward(false,1);
//            }
            //return true;
            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
            return true;
            break;
        case Qt::Key_Left:
            if(pNumWidget->isVisible())
                return true;
            //return true;
            break;
        case Qt::Key_Right:
            if(pNumWidget->isVisible())
                return true;
            //return true;
            break;
        case Qt::Key_Up:
            return true;
            break;
        case Qt::Key_Down:
            return true;
            break;
        case Qt::Key_Stop:
            return true;
            break;
        case Qt::Key_Open:
            //Never do here
            break;
        case Qt::Key_Backspace:
            //this->lineEdit()->backspace();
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

            if(this->value()>0)
            {
                this->setValue(this->value() + singleStep());
            }
            else
            {

                int uper=(int)(this->value()/(singleStep()/10));
                if(lineEdit()->cursorPosition()>1)
                {
                    this->setValue(this->value() + singleStep());
                }
                else
                {
                    if(uper==-1)
                    {
                        this->setValue(this->value()*-1);


                    }
                    else
                    {
                        if(abs(this->value())<singleStep())
                        {
                            this->setValue(this->value()*-1 + singleStep());


                        }
                        else
                        {
                            this->setValue(this->value() + singleStep());
                        }
                    }



                }

            }

            lineEdit()->setCursorPosition(text().size()-currentCursorPosition);

            break;
        case Qt::Key_ChannelDown:


            if(this->value()>0)
            {


                int uper=(int)(this->value()/(singleStep()/10));
                // int temp=(int)(singleStep()/10);
                //int lower=(int)(this->value())%temp;

                if(uper!=1)
                {
                    if(abs(this->value())<singleStep())
                    {
                        this->setValue(this->value()*-1 - singleStep());

                    }
                    else
                    {
                        this->setValue(this->value() - singleStep());
                    }
                }
                else
                {
                    this->setValue(this->value()*-1);

                }


            }
            else
            {
                this->setValue(this->value() - singleStep());
            }

            lineEdit()->setCursorPosition(text().size()-currentCursorPosition);

            break;
        case Qt::Key_Tab://数字键盘的Tab键

            //return true;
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
            return true;
            break;
        case Qt::Key_Down:
            return true;
            break;
        case Qt::Key_Stop:
            if(0 == lineEdit()->cursorPosition())
                this->lineEdit()->setCursorPosition(text().size());
            else
            {
                this->lineEdit()->cursorBackward(false,1);
            }
            return true;
            break;
        case Qt::Key_Open:
            //Never do here
            break;

        default:
            break;
        }
    }
    else if(e->type() == QEvent::FocusIn)
    {
        //this->lineEdit()->setCursorPosition(text().size());
        this->lineEdit()->cursorForward(false,text().size());
        //this->lineEdit()->selectAll();

        return true;
    }
//    else if(e->type() == QEvent::Paint)
//    {
//        if(this->objectName()=="spinboxSettingGroup")
//        {
//          if(!this->lineEdit()->hasSelectedText())
//            this->lineEdit()->selectAll();
//        }
//    }
    return QSpinBox::event(e);
}
