#ifndef KEYVIADI2WIDGET_H
#define KEYVIADI2WIDGET_H
#include <QWidget>
#include <QtWidgets>
#include <global/global.h>

#include <QItemDelegate>
#define MAXBO 24

class Index_Line :public QItemDelegate
{

    Q_OBJECT
public:
    explicit Index_Line(QObject *parent = 0);


};


class ModelCenter :public QStandardItemModel
{

    Q_OBJECT
public:
    explicit ModelCenter(QObject *parent = NULL);

    explicit ModelCenter(int row ,int column,QObject *parent = NULL);

    QVariant data(const QModelIndex &index,int role = Qt::DisplayPropertyRole) const;
};

class KeyviaDI2Widget : public QWidget
{

    Q_OBJECT
public:
    explicit KeyviaDI2Widget(QWidget *parent = 0);

    QWidget *DIWidget;
    QWidget *DOWidget;
    QWidget *DPIWidget;
    QLabel  *info;
    QTableView *DITable;
    QTableView *DOTable;
    QTableView *DPITable;

    class KeyviaCenterModel *m_Model;
    class KeyviaCenterModel *m_DO_Model;
    class KeyviaCenterModel *m_DPI_Model;

    WORD wDIRowCount;
    WORD wDIColCount;

    WORD wDORowCount;
    WORD wDOColCount;

    WORD wDPIRowCount;
    WORD wDPIColCount;

    QTimer *pTimer;
    QTimer *pDOTimer;
    QTimer *pDPITimer;
    bool    m_bDOStartFlush;          //启动接收
    bool    m_bStartFlush;

    WORD    wDIStart;
    WORD    wDICount;
public:
    void  setupWidget();


    void  setupDIWidget();
    void  setupDIDataWidget();

    void  setupDOWidget();
    void  setupDODataWidget();

    void  setupDPIWidget();
    void  setupDPIDataWidget();
signals:
    void  sendDIMessage(TRXMessage);
    void  sendDPIMessage(TRXMessage);
public slots:
    void  setupDataWidget();
    void  receiveDIMessage(TRXMessage message);
    void  receiveDOMessage(TRXMessage message);
    void  receiveDPIMessage(TRXMessage message);
    void  cellDITableClicked(QModelIndex item);
    void  cellDITableCurrentChanged(QModelIndex current,QModelIndex previous);
    void  cellDPITableCurrentChanged(QModelIndex current,QModelIndex previous);
    void  cellDOTableCurrentChanged(QModelIndex current,QModelIndex previous);
    void  startFlush();
    void  stopFlush();
    void  startDOFlush();
    void  stopDOFlush();
private slots:
    void  getDI();
    void  timeDone();
    void  getDO();
    void  getDPI();
    void  currentTabChanger(int tab);
};

#endif // KEYVIADI2WIDGET_H
