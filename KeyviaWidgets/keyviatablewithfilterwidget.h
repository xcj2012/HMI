#ifndef KEYVIATABLEWITHFILTERWIDGET_H
#define KEYVIATABLEWITHFILTERWIDGET_H

#include <QTableWidget>
#include <QtWidgets>
#define ADDTAILLIMITLESS 0
#define ADDTAILLIMIT 1

class KeyviaTableWithFilterWidget : public QTableWidget
{
    Q_OBJECT

public:
    explicit KeyviaTableWithFilterWidget(QWidget *parent = 0);
private:
    bool vScrollBarAtEndFixedFlag; //记录补偿值
    int fixrow;
    QList<int > FixedRows;

    QTimer *pTimer;
public:
    virtual int  rowCount();
    virtual void  setRowCount(int rows);
    virtual void  removeRow(int row);

    int cellwidgetRowCount(QWidget *pCellWidget);
    int cellwidgetColumnCount(QWidget *pCellWidget);
signals:
    int currentRowCount(int);

public slots:

    void  refreshItemCell();
    void  timeDone();
    void  myselectRow(); //选中行
};

#endif // KEYVIATABLEWITHFILTERWIDGET_H
