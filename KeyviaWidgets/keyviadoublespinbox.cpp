#include "keyviadoublespinbox.h"

KeyviaDoubleSpinBox::KeyviaDoubleSpinBox(QWidget *parent) :
    QDoubleSpinBox(parent)
{

    connect(this->lineEdit(),SIGNAL(cursorPositionChanged(int,int)),this,SLOT(cursorPositionChanged_slot(int,int)) ,Qt::DirectConnection);
    connect(this->lineEdit(),SIGNAL(textChanged(QString)),this,SLOT(cursorValueChanged()) ,Qt::DirectConnection);

    connect(pNumWidget,SIGNAL(CursortBackSignal()),this,SLOT(CursortBack()));
    connect(pNumWidget,SIGNAL(CursortForwardSignal()),this,SLOT(CursortForward()));
    connect(pNumWidget,SIGNAL(InsertValueSignal(QString)),this,SLOT(cursorValueChangedWhenInsertValue(QString)));
    connect(pNumWidget,SIGNAL(InsertDotSignal()),this,SLOT(cursorValueChangedWhenDotInput()));



    this->lineEdit()->setCursorPosition(text().size());
    this->setStyleSheet("QDoubleSpinBox::up-button,QDoubleSpinBox::down-button{width:0px;}");

    lineEdit()->installEventFilter(this);

    currentCursorPosition=text().size()-lineEdit()->cursorPosition();

}


bool KeyviaDoubleSpinBox::eventFilter(QObject *obj, QEvent *event)
{
   return  QWidget::eventFilter(obj, event);
}

void  KeyviaDoubleSpinBox::cursorValueChanged()
{

    if(!this->hasFocus())
        return;
    double dstep = 1;
    int temp = text().size() - lineEdit()->cursorPosition();

    for(int i = 0 ; i < temp ; i++)
    {
        dstep*=10 ;
    }
    setSingleStep(dstep);

    currentCursorPosition=text().size()-lineEdit()->cursorPosition();
}
void  KeyviaDoubleSpinBox::cursorPositionChanged_slot(int pre, int current)
{
    if(!this->hasFocus())
        return;
    (void)pre;
    if(current < 0 || current > text().size())
        return;
    double dstep = 1;
    int temp = text().size() - lineEdit()->cursorPosition();

    if(temp > decimals() && decimals() != 0)
        temp--;
    for(int i = 0 ; i < temp ; i++)
    {
        dstep*=10 ;
    }
    for(int i = 0 ; i < decimals() ; i++)
    {
        dstep/=10 ;
    }
    setSingleStep(dstep);

    currentCursorPosition=text().size()-lineEdit()->cursorPosition();
}

void  KeyviaDoubleSpinBox::cursorValueChangedWhenDotInput()
{
    if(!this->hasFocus())
        return;
    int temp = text().size() - lineEdit()->cursorPosition();

    if(temp==decimals())
      lineEdit()->setCursorPosition(1+lineEdit()->cursorPosition());

}

void  KeyviaDoubleSpinBox::cursorValueChangedWhenInsertValue(QString value)
{

    if(!this->hasFocus())
        return;

    if(decimals()==text().size()-lineEdit()->cursorPosition())
    {

        lineEdit()->setCursorPosition(text().size()-decimals()+1);
    }

    if(0==decimals())
    {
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
    else
    {

     int temp = text().size() - lineEdit()->cursorPosition();
     if((temp>=0)&&(temp<decimals()))
     {

//         int currentPosition=lineEdit()->cursorPosition();

//         long long tempLongLong=text().toDouble()*qPow(10,decimals()+1);
//         long long decentTempUp=qPow(10,temp+2);
//         long long decentTempDo=qPow(10,temp+1);

//         qDebug()<<tempLongLong<<decentTempUp<<decentTempDo;

//         tempLongLong=tempLongLong-(tempLongLong%decentTempUp-tempLongLong%decentTempDo);

//         qDebug()<<tempLongLong<<decentTempUp<<decentTempDo;


//         double tempDouble=(double)(tempLongLong)/(double)qPow(10,decimals()+1);

//         qDebug()<<tempDouble<<temp<<decimals()<<value.toInt();

//         tempDouble+=value.toInt()*(double)qPow(0.1,decimals()-temp);
//         lineEdit()->setText(QString::number(tempDouble));

//         if(1+currentPosition<=text().size())
//            lineEdit()->setCursorPosition(1+currentPosition);

         int currentPosition=lineEdit()->cursorPosition();

         long long tempLongLong=text().toDouble()*qPow(10,decimals()+1);
         long long decentTempUp=qPow(10,temp+2);
         long long decentTempDo=qPow(10,temp+1);

         tempLongLong++;
         tempLongLong=tempLongLong-(tempLongLong%decentTempUp-tempLongLong%decentTempDo);
         tempLongLong+=value.toInt()*qPow(10,temp+1);
         tempLongLong--;

         double tempDouble=(double)(tempLongLong)/(double)qPow(10,decimals()+1);

         lineEdit()->setText(QString::number(tempDouble,'f',decimals()));

         if((1+currentPosition<=text().size())&&(temp!=0))
             lineEdit()->setCursorPosition(1+currentPosition);

     }
     else if(lineEdit()->cursorPosition()<text().size()-decimals())
     {

         int currentPosition=lineEdit()->cursorPosition();

         if(text().toDouble()==0)
         {
             lineEdit()->setText(value);

             if(1+currentPosition<=text().size())

             lineEdit()->setCursorPosition(1+currentPosition);
             return;
         }
         else
         {
          QKeyEvent keyPress(QEvent::KeyPress, 0, Qt::NoModifier, QString(value));
          QApplication::sendEvent(this, &keyPress);
         }

     }

    }

}
void  KeyviaDoubleSpinBox::cursorValueChangedWhenBackspace()
{

}
void  KeyviaDoubleSpinBox::CursortBack()
{
    if(!this->hasFocus())
        return;
     lineEdit()->setCursorPosition((1+lineEdit()->cursorPosition())%(1+text().size()));
}

void  KeyviaDoubleSpinBox::CursortForward()
{
    if(!this->hasFocus())
        return;

     lineEdit()->setCursorPosition((lineEdit()->cursorPosition()+(1+text().size())-1)%(1+text().size()));
}



bool KeyviaDoubleSpinBox::event(QEvent *e)
{
    int value;

    if(  e->type() == QEvent::KeyPress)
    {
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);

        switch(ke->key())
        {
        case 0:
            value = ke->text().toInt();
            if(text().size() - lineEdit()->cursorPosition() < decimals())
            {
                lineEdit()->backspace();
                lineEdit()->cursorForward(false,1);

                this->setValue(this->value() +value * singleStep());
                return true;
            }

            break;
        case Qt::Key_ChannelUp:
            if(decimals()==lineEdit()->cursorPosition())
            {
                lineEdit()->setCursorPosition(decimals()+1);
            }

            this->setValue(this->value() +this->singleStep());
            lineEdit()->setCursorPosition(text().size()-currentCursorPosition);

            return true;
            break;
        case Qt::Key_ChannelDown:
            if(decimals()==lineEdit()->cursorPosition())
            {
                lineEdit()->setCursorPosition(decimals()+1);
            }
             this->setValue(this->value() -this->singleStep());
            lineEdit()->setCursorPosition(text().size()-currentCursorPosition);
            return true;
            break;
        case Qt::Key_Tab://数字键盘的Tab键
            return true;
            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
            if(pNumWidget->isVisible())
                 return true;
            break;
        case Qt::Key_Left:
            if(pNumWidget->isVisible())
                return true;
            break;
        case Qt::Key_Right:
            if(pNumWidget->isVisible())
                return true;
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
            break;
        case Qt::Key_Backspace:

            if((text().size() - lineEdit()->cursorPosition() == decimals())&&(text().size() - lineEdit()->cursorPosition()!=0))
            {
                this->lineEdit()->cursorBackward(false,1);
                this->lineEdit()->backspace();
                this->lineEdit()->setCursorPosition(text().size()-decimals()-1);

            }
            else
            {
                if(text().size() - lineEdit()->cursorPosition()==0)
                {
                    if(( text().size()==1)&&(text().toDouble()<10))
                    {
                        setValue(0);
                        this->lineEdit()->setCursorPosition(0);
                    }
                    else
                        this->lineEdit()->backspace();
                    return true;
                }

                this->lineEdit()->backspace();
            }
            return true;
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
            if(pNumWidget->isVisible())
                 return true;
            break;
        case Qt::Key_ChannelDown:
            if(pNumWidget->isVisible())
                 return true;
            break;
        case Qt::Key_Tab://数字键盘的Tab键
            if(pNumWidget->isVisible())
                 return true;
            if(0 == lineEdit()->cursorPosition())
                this->lineEdit()->setCursorPosition(text().size());
            else
            {
                if(text().size() - lineEdit()->cursorPosition()+1 == decimals())
                    this->lineEdit()->cursorBackward(false,2);
                else
                    this->lineEdit()->cursorBackward(false,1);
            }
            return true;
            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
            KeyviaDebug() << "___________2_______________________Key_Enter";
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
            if(pNumWidget->isVisible())
                 return true;
            if(0 == lineEdit()->cursorPosition())
                this->lineEdit()->setCursorPosition(text().size());
            else
            {
                if(text().size() - lineEdit()->cursorPosition()+1 == decimals())
                    this->lineEdit()->cursorBackward(false,2);
                else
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
        this->lineEdit()->cursorForward(false,text().size());
        return true;
    }

    return QDoubleSpinBox::event(e);
}

