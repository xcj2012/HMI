#ifndef KEYVIAREPORTS2WIDGET_H
#define KEYVIAREPORTS2WIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"
#include "KeyviaWidgets/keyviatablewithfilterwidget.h"
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyvialineedit.h"
#include "KeyviaWidgets/keyviadisturbanceanalysiswidget.h"
#define TAB_WIDGET_NUMBER 10
#define TRIP_COUNT_ROW_COUNT   38
#define TRIP_COUNT_HEIGHT 22


class MyTabReort2Widget: public QWidget
{
    Q_OBJECT


public:
    explicit MyTabReort2Widget(QWidget *parent = 0);

public:
    class KeyviaTableView *reports;
    class KeyviaCenterModel *m_Model;

    QPlainTextEdit *information;
    QPushButton *pBtnReturnNormal;
    QPushButton *pBtnSaveFileToUSB;


    QPushButton *pBtnClean;
    QPushButton *pBtnRefresh;
    QPushButton *pBtnRun;
    QPushButton *pBtnStop;
    QPushButton *pBtnFreshStop;//运行停止按钮
    QPushButton *pBtnShowCrashLog;
    QLabel          *pLabelGo;
    KeyviaSpinBox  *pLineEditGo;
    QLabel          *pLabelItemCount;
    QPushButton     *pBtnGo;

    QGroupBox *reportsGBox;
    QGroupBox *informationGBox;
    QLabel *infoLabel;
    QHBoxLayout *detailHBoxLayout;
    QPushButton *detailLabel;
    QHBoxLayout *pHBoxGo;
    QHBoxLayout *pPbtnHBox;
    QVBoxLayout *tabRepotrVLayout ;



    int reportsRows;
    bool bFocusInTable;
    bool returnToTableFirstTime;
    int currentRowOfReport;
    bool bFinishLoadTabWidget;
protected:
    bool eventFilter(QObject *obj, QEvent *event);
public slots:
    void  setupWidget();
    void  setupDataWidget();
    void  disconnectFreshStop();
    void  on_pBtnClean_clicked();
    void  on_pBtnRefresh_clicked();
    void  on_pBtnFreshStop_clicked();
    void  on_pBtnRun_clicked();
    void  on_pBtnStop_clicked();
    void  on_detail_clicked();  //详细报告（倒三角正三角）被点击
    void  show_detail_full_page();//在页面上仅显示详细报告
    void  on_pBtnReturnNoram_clicked();//返回到主报告界面

    void  show_currentRowCount(int);
    void  show_currentRowCount();
    void  on_pBtnGo_clicked();
    void  refresh_currentRowCount();
    void  showInfoLabel();
    void  hideInfoLabel();
    void  showInfoLabelStr(QString str);
signals:
    void  MyDobleClicked();
    void  MySelectRow(int row);
    void  FreshDate();
    void  StopDate();
    void  setReturnNormal();
private:
    virtual void  mouseDoubleClickEvent(QMouseEvent *e);

private slots:

};

class KeyviaReports2Widget : public QWidget
{
    Q_OBJECT
public:

    explicit KeyviaReports2Widget(QWidget *parent = 0);
        QVBoxLayout *ReportLayout;
        QWidget *mainLayout;
        QTabWidget *reportsTabWidget;
        MyTabReort2Widget *tripReport;
        MyTabReort2Widget *alarmReport;
        MyTabReort2Widget *ProtectionEvent;
        MyTabReort2Widget *operation;
        MyTabReort2Widget *soe;
        MyTabReort2Widget *dsoe;
        MyTabReort2Widget *tripcount;
        MyTabReort2Widget *hmievent;
        MyTabReort2Widget *history;
        MyTabReort2Widget *disturbance;
        bool bShowed[TAB_WIDGET_NUMBER];
        bool bFinishLoadWidget;
        WORD wTripReportMaxCount;       //一次读取的个数
        WORD wTripReportCurrentNo;       //当前的报告号
        QVector<TRelayEventStruct>    RelayEventList;//数据缓存列表
        QTimer *pTripTimer;
        bool isTripStartFlush;

        WORD wAlarmReportMaxCount;       //一次读取的个数
        WORD wAlarmReportCurrentNo;       //当前的报告号
        QVector<TAlarmEventStruct>	AlarmEventList;//数据缓存列表
        QTimer *pAlarmTimer;
        QTimer *pHistoryTimer;
        bool isAlarmStartFlush;

        WORD wProtectionReportMaxCount;       //一次读取的个数
        WORD wProtectionReportCurrentNo;       //当前的报告号
        QVector<TAlarmEventStruct>	ProtectionEventList;//数据缓存列表
        QTimer *pProtectionTimer;
        bool isProtectionStartFlush;


        WORD wOperationMaxCount;       //一次读取的个数
        WORD wOperationCurrentNo;       //当前的报告数
        QVector<OperateRecord>		OperateRecList;//数据缓存列表
        QTimer *pOperationTimer;
        bool isOperationStartFlush;


        WORD wSOEMaxCount;       //一次读取的个数
        WORD wSOERowCount;       //当前的报告数
        WORD wSOECurrentNo;      //当前的报告号

        QVector<SOE_Cache_Struct>	SOECacheList;

        QTimer *pSOETimer;
        bool isSOEStartFlush;

        WORD wDSOEMaxCount;       //一次读取的个数
        WORD wDSOERowCount;       //当前的报告数
        WORD wDSOECurrentNo;      //当前的报告号
        QVector<SOE_Cache_Struct>	   DSOECacheList;//soe不需要数据缓存
        QVector<DSOE_Struct>			DSOEList;//soe不需要数据缓存
        QTimer *pDSOETimer;
        bool isDSOEStartFlush;

        WORD wHMIRowCount;       //当前的报告数
        QVector<QString>		HMIlist;//数据缓存列表

        WORD wTCRelayTripData;
        WORD wTCCBTripData;
        WORD wTCHighCurrentTripData;
        WORD wTCCurrentClearID;       //当前正在归零的ID: 如果为0 则是什么都不清

        WORD wCurrentTab;
        WORD wTripCounts[TRIP_COUNT_ROW_COUNT];

        QString fileName;

        QString wavefileName;

        QString l0,l1,l2,l3;
        int unusedRowsLeft;
        WORD SOE_filter1;
        WORD SOE_filter2;

        WORD DSOE_filter1;
        WORD DSOE_filter2;


protected:
    virtual void  keyReleaseEvent(QKeyEvent *event);
private:
        bool  bOnTimerTask;

        void  stopTimer(QTimer *timer);
        QString GetTimeFormData(TAbsTime stTime);
        bool  b_fristgettrip;
        void  setupTableWidget();
        QString GetBINameFormIndex(WORD index);
        QString GetRENameFormInf(WORD Inf);
        T130_RM_Disp GetFDFormIndex(WORD index);

        QString OperationEventName(WORD wClass);
        QString OperateOperator(DWORD dwOperator, WORD wClass = 0);
        QString OperateValue(int dwValue, WORD wClass ,int dwAttr );

        QString OperateAttr(int dwAttr, WORD wClass);

        WORD    *wDecHistory;
        bool    getCount;
        bool    recivemessage;
        bool    isOK;
        int     Bus_is_busy;
        int     getDeviceNameCount;



        int     countNumber;
        int     wTripReportSearchA;
        int     wTripReportSearchB;

        int     iHMIlogLength;

        QTimer *refreshtripcountTimer;


        void  initTripData();
        void  initAlarmData();
        void  initProtectionData();
        void  initOperationData();
        void  initSOEData();
        void  initDSOEData();
        void  initHMIData();
        void  initWaveData();
        void  initTripCountData();
        void  initHistoryData();
        void  setHistoryRowCount();

        void  loadWaveList();




signals:
        void  sendReportMessage(TRXMessage);


        void  sendTripReportMessage(TRXMessage);
        void  sendAlarmReportMessage(TRXMessage);
        void  sendProtectionReportMessage(TRXMessage);

        void  startUploadFile(TFileTransmitMessage);
        void  setTransmitThreadStatus(bool);
        void  setTransmitThreadStatus(bool,bool);

        void  trip_report_count(int);
        void  alarm_report_count(int);
        void  protection_report_count(int);
        void  soe_report_count(int);
        void  disturbance_report_count(int);
        void  operation_report_count(int);

        void  test(int row);
        void  reflashWhenHidden();
        void  SettingBeingChanged();


        void  getWaveCfgFileFromMpuSignal();
        void  getWaveDatFileFromMpuSignal();
        void  startTransmateDat();
        void  stopTransmateDat();

        void  loadcfg();
        void  loaddat();

        void  showWavedataProcessBar();
        void  hideWavedataProcessBar();


private slots:

        void  setupTableWidgetSTEP1();
        void  setupTableWidgetSTEP2();
        void  receiveReportMessage(TRXMessage );

        void  refreshtripdata();
        void  runtripdata();
        void  stoptripdata();
        void  cleantripdata();
        void  showTripFDreport();
        void  showTripFDreport(QModelIndex item);
        void  showTripFDreportCurrentChanged(QModelIndex current,QModelIndex previous);
        void  timeOutTrip();

        void  refreshalarmdata();
        void  runalarmdata();
        void  stopalarmdata();
        void  runHistorydata();
        void  timeOutHistory();
        void  cleanalarmdata();
        void  showAlarmFDreport();
        void  showAlarmFDreport(QModelIndex item);
        void  showAlarmFDreportCurrentChanged(QModelIndex current,QModelIndex previous);
        void  timeOutAlarm();


        void  refreshprotectiondata();
        void  runprotectiondata();
        void  stopprotectiondata();
        void  cleanprotectiondata();
        void  showProtectionFDreport();
        void  showProtectionFDreport(QModelIndex item);
        void  showProtectionFDreportCurrentChanged(QModelIndex current,QModelIndex previous);
        void  timeOutProtection();

        void  refreshoperatedata();
        void  runoperatedata();
        void  stopoperatedata();
        void  cleanoperatedata();
        void  showOperateFDreport();
        void  showOperateFDreport(QModelIndex item);
        void  showOperateFDreportCurrentChanged(QModelIndex current,QModelIndex previous);
        void  timeOutOperate();

        /*soe不使用信息栏*/
        void  refreshSOEdata();
        void  refreshDSOEdata();
        void  runSOEdata();
        void  runDSOEdata();
        void  stopSOEdata();
        void  stopDSOEdata();
        void  cleanSOEdata();
        void  cleanDSOEdata();
        void  showSOEInfo(QModelIndex item);
        void  showDSOEInfo(QModelIndex item);
        void  showhistoryEInfo(QModelIndex item);
        void  showhistoryEInfo2(QModelIndex item,QModelIndex item2);
        void  showSOEFDreportCurrentChanged(QModelIndex current,QModelIndex previous);
        void  showDSOEFDreportCurrentChanged(QModelIndex current,QModelIndex previous);
        void  timeOutSOE();
        void  refreshSOEtableSlot();
        void  refreshDSOEtableSlot();
        void  refreshTripReporttableSlot();
        void  refreshAlarmReportTableSlot();
        void  refreshOperateReportTableSlot();
        void  timeOutDSOE();


        void refreshData();
        void refreshPage();


        /*HMI*/
        void  refreshHMIdata();
        void  cleanHMIdata();
        void  showHMIFDreport(QModelIndex item);
        void  timeOutHMI();


        void  TCTripCountTableViewClick(QModelIndex item);
        void  TCTripCountTableViewCurrentChanged(QModelIndex current,QModelIndex previous);
        void  TCTripClearN(int row);
        void  pbtnClearTripCountClickd();
        void  TCRelayTripClear();
        void  TCCBTripClear();
        void  TCHCTripClear();
        void  timeOutTC();
        void  refreshtripcount();
        int   convertTCTripRow(int row,bool direction);

        /*录波不使用信息栏*/
        void  refreshWavedata();
        void  getWavedataFromMpu();
        void  getWaveCfgFileFromMpu();
        void  getWaveDatFileFromMpu();
        void  cleanWavedata();
        void  pBtnsWaveCheckClicked();
        void  finishUploadFile(bool ok);
        void  test();

        void  on_EnterKeyPressed();
        void  reflashWhenHiddenTimerSet();

        void  analysisWavedata(QModelIndex Waveitem);
        void  showWaveAnalysisPage();
        void  hideWaveAnalysisPage();

        void  reloadWaveDatFile();

        void  waitingForTransmitFinished();
        void  TransmitFinished();

        void  refreshhistorydata();


        //使用预分配50行以期待解决数据越多，时间越长问题
        bool mallocRows(KeyviaTableWidget *table);
        int  showRow(KeyviaTableWidget *table);
        QString rowText(KeyviaTableWidget *table,int row ,int col);
        void showHMICrashInfo();
        void pBtnSaveFileToUSBClicked();

private:
    bool    b_tabFoucsChange;
    bool    b_startflag;
    bool    b_FinishedTransmit;
    QString s_tabFoucsChangeName;
    WORD    wHistoryRowCount;

    bool    b_refreshTRIPtable;
    bool    b_reciveTRIPREMessage;
    bool    b_sendTRIPREMessage;
    int     i_CountofDelayTRIPREMessage;
    int     i_CountofDelayTRIPREMessageWhenHidden;


    bool    b_refreshAlarmtable;
    bool    b_reciveAlarmMessage;
    bool    b_sendAlarmMessage;
    int     i_CountofDelayAlarmMessage;
    int     i_CountofDelayAlarmMessageWhenHidden;

    bool    b_reciveProtectionMessage;
    bool    b_sendProtectionMessage;
    int     i_CountofDelayProtectionMessage;
    int     i_CountofDelayProtectionMessageWhenHidden;

    bool    b_refreshSOEtable;
    bool    b_reciveSOEMessage;
    bool    b_sendSOEMessage;
    int     i_CountofDelaySOEMessage;
    int     i_CountofDelaySOEMessageWhenHidden;

    bool    b_refreshDSOEtable;
    bool    b_reciveDSOEMessage;
    bool    b_sendDSOEMessage;
    int     i_CountofDelayDSOEMessage;
    int     i_CountofDelayDSOEMessageWhenHidden;

    bool    b_refreshOperatetable;
    bool    b_reciveOperateMessage;
    bool    b_sendOperateMessage;
    int     i_CountofDelayOperateMessage;
    int     i_CountofDelayOperateMessageWhenHidden;


    bool    b_reciveTtripcountMessage;
    bool    b_sendTtripcountMessage;
    int     i_CountofDelaytripcountMessage;
    int     i_CountofDelaytripcountMessageWhenHidden;

    bool    b_refreshHMItable;


    bool    b_canCheckTRIPREMList;
    bool    b_canCheckAlarmList;
    bool    b_canCheckProtectionList;
    bool    b_canCheckOperateList;
    bool    b_canCheckSOEList;
    bool    b_canCheckDSOEList;



    bool    b_refreshHistorytable;
    bool    b_reciveHistoryMessage;
    bool    b_sendHistoryMessage;
    int     i_CountofDelayHistoryMessage;
    int     i_CountofDelayHistoryMessageWhenHidden;


    QTimer  *pReflashDataTimer;


    QMutex SOEListMutex;
    QMutex DSOEListMutex;
    QMutex RelayEventListMutex;
    QMutex AlarmEventListMutex;

    QMutex ProtectionEventListMutex;
    QMutex OperateRecListMutex;


public slots:
        void  setupDateWidget();


        void  hideHMItab();
        void  showHMItab();

public:
        void  ShowSOELine(int iNo);
        void  ShowSOENewLine();

private slots:
    void  setHideThisPage();
    void  setshowThisPage();
    void  setStartingFlag();
    void  waiteGettingDeviceName();


};

#endif // KEYVIAREPORTSWIDGET_H
