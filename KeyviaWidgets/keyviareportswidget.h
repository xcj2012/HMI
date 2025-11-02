#ifndef KEYVIAREPORTSWIDGET_H
#define KEYVIAREPORTSWIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"
#include "KeyviaWidgets/tripcountdialog.h"
#include "KeyviaWidgets/keyviatablewithfilterwidget.h"
#include "KeyviaWidgets/keyviatablewidget.h"

#define TAB_WIDGET_NUMBER 10

#define TRIP_COUNT_ROW_COUNT   24
#define TRIP_COUNT_HEIGHT 22
class KeyviaLineEdit;
typedef struct
{
    WORD  wInf;             //inf号
    WORD  wStatus;          //状态。1：动作产生；0：动作复归
    WORD  wFDCount;         //故障电量个数
    WORD  wFDIndex;		//故障电量索引
    float fFDdata;          //故障电量数值
}TripReportData;
class MyTabReortWidget: public QWidget
{
    Q_OBJECT

public:
    explicit MyTabReortWidget(QWidget *parent = 0);

public:
    //KeyviaTableWidget *reports;
    KeyviaTableWidget *reports;
    QPlainTextEdit *information;
    QPushButton *pBtnReturnNormal;

    QPushButton *pBtnClean;
    QPushButton *pBtnRefresh;
    QPushButton *pBtnRun;
    QPushButton *pBtnStop;
    QPushButton *pBtnFreshStop;//运行停止按钮

    QLabel          *pLabelGo;
    KeyviaLineEdit  *pLineEditGo;
    QLabel          *pLabelItemCount;
    QPushButton     *pBtnGo;


    QGroupBox *reportsGBox;
    QGroupBox *informationGBox;
    KeyviaLabel *detailLabel;

    int reportsRows;

public slots:
    void on_pBtnClean_clicked();
    void on_pBtnRefresh_clicked();
    void on_pBtnFreshStop_clicked();
    void on_pBtnRun_clicked();
    void on_pBtnStop_clicked();
    void on_detail_clicked();  //详细报告（倒三角正三角）被点击
    void show_detail_full_page();//在页面上仅显示详细报告
    void on_pBtnReturnNoram_clicked();//返回到主报告界面

    void show_currentRowCount(int);
    void on_pBtnGo_clicked();
signals:
    void MyDobleClicked();
    void FreshDate();
    void StopDate();
private:
    virtual void mouseDoubleClickEvent(QMouseEvent *e);


};
class TripCountWidget: public QWidget
{
    Q_OBJECT

public:
    explicit TripCountWidget(QWidget *parent = 0);

public:
    QLabel *pRelayTripDataLabel;
    QLabel *pCBTripDataLabel;
    QLabel *pHighCurrentTripDataLabel;

    QPushButton *pBtnHighCurrentTrip;
    QPushButton *pBtnCBTrip;
    QPushButton *pBtnRelayTrip;

public:
    QString calcValue(int nValue,int nTotal);
};
class KeyviaReportsWidget : public QWidget
{
    Q_OBJECT
public:

    explicit KeyviaReportsWidget(QWidget *parent = 0);
        QVBoxLayout *ReportLayout;
        QWidget *mainLayout;
        QTabWidget *reportsTabWidget;
        MyTabReortWidget *tripReport;
        MyTabReortWidget *alarmReport;
        MyTabReortWidget *ProtectionEvent;
        MyTabReortWidget *operation;
        MyTabReortWidget *soe;
        MyTabReortWidget * tripcount;
        MyTabReortWidget *hmievent;
        MyTabReortWidget *disturbance;

        bool bShowed[TAB_WIDGET_NUMBER];
        //CModuleObj *pModuleObject;
        //tripreport
        WORD wTripReportMaxCount;       //一次读取的个数
        //WORD wTripReportRowCount;       //当前的报告数
        WORD wTripReportCurrentNo;       //当前的报告号
        QVector<TRelayEventStruct>    RelayEventList;//数据缓存列表
        QTimer *pTripTimer;
        bool isTripStartFlush;

        WORD wAlarmReportMaxCount;       //一次读取的个数
        //WORD wAlarmReportRowCount;       //当前的报告数
        WORD wAlarmReportCurrentNo;       //当前的报告号
        QVector<TAlarmEventStruct>	AlarmEventList;//数据缓存列表
        QTimer *pAlarmTimer;
        bool isAlarmStartFlush;

        WORD wProtectionReportMaxCount;       //一次读取的个数
        //WORD wProtectionReportRowCount;       //当前的报告数
        WORD wProtectionReportCurrentNo;       //当前的报告号
        QVector<TAlarmEventStruct>	ProtectionEventList;//数据缓存列表
        QTimer *pProtectionTimer;
        bool isProtectionStartFlush;

        WORD wOperationMaxCount;       //一次读取的个数
        //WORD wOperationRowCount;       //当前的报告数
        WORD wOperationCurrentNo;       //当前的报告数
        QVector<OperateRecord>		OperateRecList;//数据缓存列表
        QTimer *pOperationTimer;
        bool isOperationStartFlush;


        WORD wSOEMaxCount;       //一次读取的个数
        WORD wSOERowCount;       //当前的报告数
        WORD wSOECurrentNo;      //当前的报告号
        QVector<SOE_Struct>			SOEList;//soe不需要数据缓存
        QTimer *pSOETimer;
        bool isSOEStartFlush;

        //WORD wHMIMaxCount;       //一次读取的个数
        WORD wHMIRowCount;       //当前的报告数
        QVector<QString>		HMIlist;//数据缓存列表
        //QTimer *pHMITimer;
        //bool isHMIStartFlush;

        WORD wTCRelayTripData;
        WORD wTCCBTripData;
        WORD wTCHighCurrentTripData;
        WORD wTCCurrentClearID;       //当前正在归零的ID: 如果为0 则是什么都不清

        WORD wCurrentTab;
        WORD wTripCounts[TRIP_COUNT_ROW_COUNT];

        QString fileName;

        QString l0,l1,l2,l3;
        int unusedRowsLeft;
        WORD SOE_filter1;
        WORD SOE_filter2;

private:
        void startTimer(QTimer *timer,int state);
        void stopTimer(QTimer *timer);
        QString GetTimeFormData(TAbsTime stTime);


        void setupTableWidget();
        //void on_pushButtonStop_clicked();
        QString GetBINameFormIndex(WORD index);
        QString GetRENameFormInf(WORD Inf);
        T130_RM_Disp GetFDFormIndex(WORD index);

        QString OperationEventName(WORD wClass);
        QString OperateOperator(DWORD dwOperator, WORD wClass = 0);
        QString OperateValue(int dwValue, WORD wClass);
        QString OperateAttr(int dwAttr, WORD wClass);


        void initTripData();
        void initAlarmData();
        void initProtectionData();
        void initOperationData();
        void initSOEData();
        void initHMIData();
        void initWaveData();
        void initTripCountData();

        void loadWaveList();


signals:
        void sendReportMessage(TRXMessage);


        void sendTripReportMessage(TRXMessage);
        void sendAlarmReportMessage(TRXMessage);
        void sendProtectionReportMessage(TRXMessage);

        void startUploadFile(TFileTransmitMessage);
        void setTransmitThreadStatus(bool);

        void test(int row);
private slots:

        void currentTabChanger(int);
        void receiveReportMessage(TRXMessage );

        void refreshtripdata();
        void runtripdata();
        void stoptripdata();
        void cleantripdata();
        void showTripFDreport();
        void timeOutTrip();


        void refreshalarmdata();
        void runalarmdata();
        void stopalarmdata();
        void cleanalarmdata();
        void showAlarmFDreport();
        void timeOutAlarm();


        void refreshprotectiondata();
        void runprotectiondata();
        void stopprotectiondata();
        void cleanprotectiondata();
        void showProtectionFDreport();
        void timeOutProtection();

        void refreshoperatedata();
        void runoperatedata();
        void stopoperatedata();
        void cleanoperatedata();
        void showOperateFDreport();
        void timeOutOperate();

        /*soe不使用信息栏*/
        void refreshSOEdata();
        void runSOEdata();
        void stopSOEdata();
        void cleanSOEdata();
        void timeOutSOE();


        /*HMI*/
        void refreshHMIdata();
        void runHMIdata();
        void stopHMIdata();
        void cleanHMIdata();
        void showHMIFDreport();
        void timeOutHMI();


        void pbtnClearTripCountClickd();
        void TCRelayTripClear();
        void TCCBTripClear();
        void TCHCTripClear();
        void timeOutTC();

        /*录波不使用信息栏*/
        void refreshWavedata();
        //void stopWavedata();
        void cleanWavedata();
        void pBtnsWaveCheckClicked();
        void finishUploadFile(bool ok);
        //void timeOutWave();

        void test();



        //使用预分配50行以期待解决数据越多，时间越长问题
        bool mallocRows(KeyviaTableWidget *table);
        int  showRow(KeyviaTableWidget *table);
        QString rowText(KeyviaTableWidget *table,int row ,int col);
public slots:
        void setupDateWidget();


        void hideHMItab();
        void showHMItab();

public:
        void ShowSOELine(int iNo);
        void ShowSOENewLine();

};

#endif // KEYVIAREPORTSWIDGET_H
