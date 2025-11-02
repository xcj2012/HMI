#include "keyviatablewidget.h"
#include "keyvialabel.h"
#include <QScrollBar>
#include <QDebug>
KeyviaTableWidget::KeyviaTableWidget(QWidget *parent) :
    QTableWidget(parent)
{
    setStyleSheet("QTableWidget::item:selected { background-color: rgb(51,153,255) }");
    vScrollBarAtEndFixedFlag = false;
    FixedRows.clear();

}
void  KeyviaTableWidget::refreshItemCell()
{
    //this->resizeRowsToContents();

#if ADDTAILLIMITLESS
    QScrollBar *verticalbar = verticalScrollBar();
    KeyviaDebug() << "row" << QString::number(QTableWidget::rowCount());
    if(verticalbar->maximum() == verticalbar->value())
    {
        int addfixedrow = QTableWidget::rowCount();
        insertRow(addfixedrow);
        FixedRows.append(addfixedrow);
    }
    else if(verticalbar->maximum() >  verticalbar->value())
    {
        insertRow(0);
         QTableWidget::removeRow(0);
        if(!FixedRows.isEmpty())
        {
            int row = FixedRows.last()/*.at(FixedRows.count()-1)*/;
             QTableWidget::removeRow(row);
            FixedRows.removeLast();
        }
    }
    else

    {
        insertRow(0);
         QTableWidget::removeRow(0);
    }
#elif ADDTAILLIMIT
    QScrollBar *verticalbar = verticalScrollBar();

    //if 1处在最底端，且没有修正控件位置
    //elseif 2未处在最底端，但修正过控件位置
    //else   3处在底端，修正过控件位置4未处于低端，为修正过位置
    if(vScrollBarAtEndFixedFlag)
    {
        if(!verticalbar->isVisible()||verticalbar->isHidden()
                ||verticalbar->isMaximized() ||verticalbar==NULL)
        {
            QTableWidget::removeRow(QTableWidget::rowCount()-1);
            fixrow = -1;
            vScrollBarAtEndFixedFlag = false;
        }
        else if(verticalbar->maximum() > verticalbar->value()+2)
        {
            //未处于底端
            QTableWidget::removeRow(QTableWidget::rowCount()-1);
            fixrow = -1;
            vScrollBarAtEndFixedFlag = false;
        }
        else if(verticalbar->maximum() == verticalbar->value())
        {
            //处于底端
            verticalbar->setValue(verticalbar->maximum()-1);
            refreshItemCell();
        }
        insertRow(0);
        QTableWidget::removeRow(0);
    }
    else
    {
        if(verticalbar->maximum() == verticalbar->value())
        {
            fixrow = QTableWidget::rowCount();
            insertRow(fixrow);
            QTableWidgetItem *item = new QTableWidgetItem();
            item->setText("");
            this->setVerticalHeaderItem(fixrow ,item);
            vScrollBarAtEndFixedFlag =true;
            verticalbar->setValue(verticalbar->maximum()-1);
            insertRow(0);
            QTableWidget::removeRow(0);
        }
        else
        {
            insertRow(0);
             QTableWidget::removeRow(0);
        }
    }
#else
    {
        insertRow(0);
         QTableWidget::removeRow(0);
    }
#endif
}
void  KeyviaTableWidget::timeDone()
{
    pTimer->stop();
    if(verticalScrollBar()->maximum()!= 0 &&
            verticalScrollBar()->maximum() == verticalScrollBar()->value())
        refreshItemCell();
    emit currentRowCount(rowCount());
    pTimer->start(500);
}
void  KeyviaTableWidget::myselectRow()
{
    for(int i = 0 ; i < QTableWidget::rowCount(); i++)
    {
        for(int j = 0;j < columnCount(); j++)
        {
            if(( KeyviaLabel * )sender() == ( KeyviaLabel * )(cellWidget(i,j)))
            {
                selectRow(i);
            }
        }
    }
}
int KeyviaTableWidget::cellwidgetRowCount(QWidget *pCellWidget)
{
    for(int i = 0 ; i < QTableWidget::rowCount(); i++)
    {
        for(int j = 0;j < columnCount(); j++)
            if(pCellWidget == (cellWidget(i,j)))
            {
                return i;
            }
    }
    return -1;
}
int KeyviaTableWidget::cellwidgetColumnCount(QWidget *pCellWidget)
{
    for(int i = 0 ; i < QTableWidget::rowCount(); i++)
    {
        for(int j = 0;j < columnCount(); j++)
            if(pCellWidget == (cellWidget(i,j)))
            {
                return j;
            }
    }
    return -1;
}
int KeyviaTableWidget::rowCount()
{
    //判断是否修过
    if(vScrollBarAtEndFixedFlag)
        return QTableWidget::rowCount()-1;
    else
        return QTableWidget::rowCount();

}
void KeyviaTableWidget::setRowCount(int rows)
{
    //判断是否修过,如果修正过，则先翻到第一项,并恢复到未修正状态
    if(vScrollBarAtEndFixedFlag)
    {
        this->selectRow(0);
        QTableWidget::removeRow(QTableWidget::rowCount()-1);
        fixrow = -1;
        vScrollBarAtEndFixedFlag = false;
    }

    QTableWidget::setRowCount(rows);

}
void  KeyviaTableWidget::removeRow(int row)
{
    //删除前先恢复到未修正状态原状
    if(vScrollBarAtEndFixedFlag)
    {
        this->selectRow(0);
        QTableWidget::removeRow(QTableWidget::rowCount()-1);
        fixrow = -1;
        vScrollBarAtEndFixedFlag = false;
    }
    QTableWidget::removeRow(row);
}
