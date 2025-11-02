#ifndef KEYVIATABLEAIWIDGET_H
#define KEYVIATABLEAIWIDGET_H

#include <global/global.h>
#include <QTableWidget>

class KeyviaTableAIRowDataClass;

class KeyviaTableAiWidget : public QTableWidget
{
    Q_OBJECT

public:

    explicit KeyviaTableAiWidget(QWidget *parent = 0);
private:
    bool vScrollBarAtEndFixedFlag; //记录补偿值
    int fixrow;
    QList<int > FixedRows;

    QList <KeyviaTableAIRowDataClass *> rowslist; //以行 为最小单元记录
    QList<TableAIColumnType> aiColumnTypeList;    //记录类类型列表

    QTimer *pTimer;
    bool    m_bStartFlush;          //启动接收

    WORD    wAIStart;
    WORD    wAICount;
signals:
    void  sendAIMessage(TRXMessage);
public:
    void  initAiCount(int aicount);
    void  initAiStart(int aistart);
    //从columntypelist中读到aiColumnTypeList
    void  initColumnsType(QList<TableAIColumnType> *columntypelist);
    //从aiColumnTypeList中读到columntypelist
    bool getColumnTypeList(QList<TableAIColumnType>& columntypelist);
    bool getColumnType(int column,TableAIColumnType &type);

    //从rowsdatalist中读到aiColumnTypeList
    void  initRowsDataList(QList <KeyviaTableAIRowDataClass *> *rowsdatalist );

    void  setupAiTable();
    void  addAiRow(KeyviaTableAIRowDataClass *rowdata);
    void  getAI();
public slots:

    void  refreshItemCell();

    void  timeDone();
    void  receiveAIMessage(TRXMessage message);

    void  startFlush();
    void  stopFlush();
    void  myselectRow(); //选中行
};

#endif // KEYVIATABLEAIWIDGET_H
