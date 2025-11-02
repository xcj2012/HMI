#ifndef KEYVIATABLEWIDGET_H
#define KEYVIATABLEWIDGET_H

#include <QTableWidget>
#include <QtWidgets>
#define ADDTAILLIMITLESS 0
#define ADDTAILLIMIT 1

class KeyviaTableWidget : public QTableWidget
{
    Q_OBJECT

public:
    explicit KeyviaTableWidget(QWidget *parent = 0);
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

#endif // KEYVIATABLEWIDGET_H
