#include "keyviatableaiwidget.h"
#include "KeyviaWidgets/keyvialabel.h"
#include <QScrollBar>
#include <QDebug>
KeyviaTableAiWidget::KeyviaTableAiWidget(QWidget *parent) :
    QTableWidget(parent)
{
    setStyleSheet("QTableWidget::item:selected { background-color: rgb(51,153,255) }");
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    vScrollBarAtEndFixedFlag = false;
    FixedRows.clear();
}
void  KeyviaTableAiWidget::refreshItemCell()
{

#if ADDTAILLIMITLESS
    QScrollBar *verticalbar = verticalScrollBar();

    KeyviaDebug() << "row" << QString::number(this->rowCount());

    if(verticalbar->maximum() == verticalbar->value())
    {
        int addfixedrow = rowCount();
        insertRow(addfixedrow);
        FixedRows.append(addfixedrow);
    }
    else if(verticalbar->maximum() >  verticalbar->value())
    {
        insertRow(0);
        removeRow(0);
        if(!FixedRows.isEmpty())
        {
            int row = FixedRows.last()/*.at(FixedRows.count()-1)*/;
            removeRow(row);
            FixedRows.removeLast();
        }
    }
    else

    {
        insertRow(0);
        removeRow(0);
    }
#elif ADDTAILLIMIT
    QScrollBar *verticalbar = verticalScrollBar();

    //if 1处在最底端，且没有修正控件位置
    //elseif 2未处在最底端，但修正过控件位置
    //else   3处在底端，修正过控件位置4未处于低端，为修正过位置
    if(vScrollBarAtEndFixedFlag)
    {
        if(verticalbar->maximum() > verticalbar->value()+2)
        {
            removeRow(fixrow);
            fixrow = -1;
            vScrollBarAtEndFixedFlag = false;
        }
        else if(verticalbar->maximum() == verticalbar->value())
        {
            verticalbar->setValue(verticalbar->maximum()-1);
        }
        insertRow(0);
        removeRow(0);
    }
    else
    {
        if(verticalbar->maximum() == verticalbar->value())
        {
            fixrow = rowCount();
            insertRow(fixrow);
            QTableWidgetItem *item = new QTableWidgetItem;
            item->setText("");
            this->setVerticalHeaderItem(fixrow ,item);
            vScrollBarAtEndFixedFlag =true;
            verticalbar->setValue(verticalbar->maximum()-1);
        }
        else
        {
            insertRow(0);
            removeRow(0);
        }
    }
#else
    {
        insertRow(0);
        removeRow(0);
    }
#endif
}

void  KeyviaTableAiWidget::initColumnsType(QList<TableAIColumnType> *columntypelist)
{
    TableAIColumnType typetemp;
    int length = columntypelist->length();
    for(int i = 0 ; i < length ; i++)
    {
        typetemp = columntypelist->at(i);
        aiColumnTypeList.append(typetemp);
    }
}
bool KeyviaTableAiWidget::getColumnTypeList(QList<TableAIColumnType>& columntypelist)
{
    columntypelist=aiColumnTypeList;
    return true;
}
bool KeyviaTableAiWidget::getColumnType(int column,TableAIColumnType &type)
{
    if(column >= this->columnCount())
        return false;
    if(column > aiColumnTypeList.length())
        return false;
    type = aiColumnTypeList.at(column);
    return true;
}
void  KeyviaTableAiWidget::initRowsDataList(QList <KeyviaTableAIRowDataClass *> *rowsdatalist )
{
    KeyviaTableAIRowDataClass *datatemp =  new KeyviaTableAIRowDataClass();
    int length = rowsdatalist->length();
    for(int i = 0 ; i < length ; i++)
    {
        datatemp = rowsdatalist->at(i);
        rowslist.append(datatemp);
    }
}
void  KeyviaTableAiWidget::initAiCount(int aicount)
{
    wAICount = aicount;
}
void  KeyviaTableAiWidget::initAiStart(int aistrat)
{
    wAIStart = aistrat;
}
void  KeyviaTableAiWidget::addAiRow(KeyviaTableAIRowDataClass *rowdata)
{
    TableAIColumnType typetemp;
    int length = aiColumnTypeList.length();
    for(int column = 0 ; column < length ; column++)
    {
        typetemp = aiColumnTypeList.at(column);

        switch(typetemp)
        {
        case AI_TABLE_INDEX:
        {
            QTableWidgetItem * item = new QTableWidgetItem();
            item->setTextAlignment(Qt::AlignCenter);
            setItem(rowdata->rowNumber,column,item);
            item->setText(QString::number(rowdata->rowNumber+1));
            break;
        }
        case AI_TABLE_Name:
        {
            KeyviaLabel *name = new KeyviaLabel(this);
            name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
            name->setText(rowdata->name);
            setFocusPolicy(Qt::ClickFocus);

            setCellWidget(rowdata->rowNumber,column,name);
            connect(name,SIGNAL(clicked()),this,SLOT(myselectRow()));

            break;
        }
        case AI_TABLE_Abbr:
        {
            QTableWidgetItem * item = new QTableWidgetItem();
            item->setTextAlignment(Qt::AlignCenter);
            setItem(rowdata->rowNumber,column,item);
            item->setText(rowdata->abbr);
            break;
        }
        case AI_TABLE_Unit:
        {
            QTableWidgetItem * item = new QTableWidgetItem();
            item->setTextAlignment(Qt::AlignCenter);
            setItem(rowdata->rowNumber,column,item);
            item->setText(rowdata->unit);
            break;
        }
        case AI_TABLE_Value:
        {
        }
        default:
            QTableWidgetItem * item = new QTableWidgetItem();
            item->setTextAlignment(Qt::AlignCenter);
            setItem(rowdata->rowNumber,column,item);
            item->setText("");
        }

    }
}
void  KeyviaTableAiWidget::receiveAIMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if (false == m_bStartFlush)
        return;

        if(message.id == ID_GETAI)
        {

            QByteArray data = message.data;
            WORD wStart = MAKEWORD(data[13], data[14]);//起始序号
            WORD wCount = MAKEWORD(data[15], data[16]);//个数

            if ((wStart != wAIStart)|| (wCount != wAICount) || (0x20 == (data[10]&0x20)))
            {
                return;
            }

            long lRMValue;
            double dRMValue;
            QString strRMValue;
            for(int i= 0; i < rowslist.length(); i++)
            {
                //按照KeyviaTableAIRowDataClass中AINumber位置拷贝数据到dRMValue
                memcpy(&lRMValue, data.data()+ 5 *(rowslist.at(i)->AINumber-wAIStart) + 17, 4);

                dRMValue = (float)lRMValue;

                //从配置文件中读取小数点位数
                for (int j = 0; j < rowslist.at(i)->dec; j++)
                {
                    dRMValue = dRMValue/10;
                }
                //将小数转为字符串
                switch(rowslist.at(i)->dec)
                {
                case 0:
                    strRMValue =  QString::number(dRMValue, 'f', 0);
                    break;
                case 1:
                    strRMValue =  QString::number(dRMValue, 'f', 1);
                    break;
                case 2:
                    strRMValue =  QString::number(dRMValue, 'f', 2);
                    break;
                case 3:
                    strRMValue =  QString::number(dRMValue, 'f', 3);
                    break;
                case 4:
                    strRMValue =  QString::number(dRMValue, 'f', 4);
                    break;
                default:
                    strRMValue =  QString::number(dRMValue, 'f', 5);
                    break;
                }

                //在value列显示移动小数点后的数据
                for(int j = 0; j < aiColumnTypeList.length() ; j++)
                {
                    if(AI_TABLE_Value == aiColumnTypeList.at(j) )
                        item(rowslist.at(i)->rowNumber, j)->setText(strRMValue);
                }
            }

        }
}

void  KeyviaTableAiWidget::setupAiTable()
{
    KeyviaTableAIRowDataClass *datatemp = new KeyviaTableAIRowDataClass();
    int length = rowslist.length();
    for(int i = 0 ; i < length ; i++)
    {
        datatemp = rowslist.at(i);
        addAiRow(datatemp);
    }
}
void  KeyviaTableAiWidget::startFlush()
{
    m_bStartFlush = true;
    if(!pTimer->isActive())
    {
         pTimer->start(1000);
    }
}
void  KeyviaTableAiWidget::stopFlush()
{
    m_bStartFlush = false;
    if(pTimer->isActive())
    {
         pTimer->stop();
    }
}
void  KeyviaTableAiWidget::timeDone()
{
    getAI();
}
void  KeyviaTableAiWidget::getAI()
{

        TRXMessage message;
        message.type = 0;
        message.id = ID_GETAI;

        message.data[0] = LOBYTE(wAIStart);
        message.data[1] = HIBYTE(wAIStart);
        message.data[2] = LOBYTE(wAICount);
        message.data[3] = HIBYTE(wAICount);
        emit sendAIMessage(message);

}
void  KeyviaTableAiWidget::myselectRow()
{
    for(int i = 0 ; i < rowCount(); i++)
    {
        for(int j = 0;j < columnCount(); j++)
            if(( KeyviaLabel * )sender() == ( KeyviaLabel * )(cellWidget(i,j)))
            {
                selectRow(i);
            }
    }
}
