#ifndef KEYVIAMEASUREMENT2WIDGET_H
#define KEYVIAMEASUREMENT2WIDGET_H


#include <QWidget>
#include <QtWidgets>
#include <global/global.h>
#include "KeyviaWidgets/keyviatablewidget.h"

class KeyviaMeasurement2Widget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaMeasurement2Widget(QWidget *parent = 0);


    QWidget *MeasurementWidget;
    QWidget *AISourceWidget;
    QWidget *EnergyWidget;
    QWidget *FaultLocationWidget;
    class KeyviaTableView *AISourceTable;
    class KeyviaCenterModel *m_Model_AISource;
    class KeyviaItemText2    *edit_text_AIsourceValue;

    class KeyviaTableView *EnergyTable;
    class KeyviaCenterModel *m_Model_Engergy;
    class KeyviaItemText_EngergyValue *edit_text_Engergy_Value;



    QPushButton  *pBtnEnergyRefresh;
    QPushButton  *pBtnEnergySave;
    QPushButton *pBtnEnergyStop;

    WORD   wEnergyRowCount;
    WORD   wEnergyColCount;
    WORD   wEnergyCurrentRow;
    DWORD   wEnergyReadCICount;

    QPushButton *pBtnChannelSourceRefresh;
    QPushButton *pBtnChannelSourceStop;

    DWORD  AISourceframeCount;
    WORD   wAISourceStartId;
    WORD   wAISourceRowCount;
    WORD   wAISourceColCount;
    WORD   wAISourceCurrentRow;
    WORD   wAISourceDec[128];
    QTimer *pAISourceTimer;


    QTabWidget *MeasurementTabWidget;

    QLabel  *info;



    WORD wMeasurementRowCount;
    WORD wMeasurementColCount;

    QList<WORD> wMeasurementDecslist;
    QList<WORD> wFaultLocationDecslist;
    QStringList strlist_Test_AISource_Unit;

    QTimer *pTimer;
    bool    m_bStartFlush;          //启动接收

    WORD    wMeasurementStart;
    WORD    wMeasurementCount;


    WORD    wFaultLocationStartId;
    WORD    wFaultLocationCount;
    WORD    wFaultLocationColCount;

    bool    bFocusInTable;
    bool    bRefreshEnergyTable;

public:
    void  setupWidget();
    void  setupMeasurementWidget();
    void  setupFaultLocationWidget();
    void  setupMeasurementDataWidget();
    void  setupFaultLocationDataWidget();
    void  getMeasurement();

private:
    int   iSkipShow[256];
    int   iShow[256];
    int   iSkipedCount;
    int   iShowCount;
    bool  bSendMeasurement;
    bool  bSendAISource;
    bool  bSendAIPara;
    bool  bGetAIPara;
    int   reTryTimes;
    int   reTryGetAIparaTimes;
    QTableView *MeasurementTable;
    QTableView *FaultLocationTable;
    class KeyviaCenterModel *m_Model;
    class KeyviaCenterModel *m_Model_FaultLocation;
    int   CBkeepONTimerow;


    QList<int> pListFalutShow;
    QList<int> pListFalutDec;

    QList<int> pListAISource;



signals:
    void  sendMeasurementMessage(TRXMessage);

public slots:
    void  setupDataWidget();

    void  receiveMeasurementMessage(TRXMessage message);

    void  cellMeasurementTableClicked(QModelIndex item);
    void  cellMeasurementcurrentChanged(QModelIndex current,QModelIndex previous);
    void  startFlush();
    void  stopFlush();
private slots:
    void  timeDone();
    void  setupAISourceWidget();
    void  setupAISourceDataWidget();
    void  on_pBtnAISourceRefresh_clicked();
    void  startTimer(QTimer *timer,int state);
    void  stopTimer(QTimer *timer);
    void  timeOutChannelSource();
    void  cellAISourcewidgetCurrentChanged(QModelIndex current,QModelIndex previous);
    void  cellFaultLocationwidgetCurrentChanged(QModelIndex current,QModelIndex previous);
    void  cellEngergywidgetClicked(QModelIndex item);
    void  setupOtherEnergyWidget();
    void  setupOtherEnergyDataWidget();
    void  timeOutEnergy();
    void  on_pBtnEnergySave_clicked();
    void  on_pBtnEnergyRefresh_clicked();
    void  TabChanged();
    void  on_EnterKeyPressed();
    void  cleanKeepOntimeSlot();
    void  getMeasurementPara();
protected:
    bool eventFilter(QObject *obj, QEvent *event);
};

#endif // KEYVIAMEASUREMENTWIDGET_H
