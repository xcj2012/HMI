#ifndef KEYVIATESTWIDGET_H
#define KEYVIATESTWIDGET_H


#include <QWidget>
#include <QtWidgets>
#include "KeyviaWidgets/keyviacombobox.h"
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/qcustomplot.h"

#include "unix_widgets/keyviakeytest.h"
//#include "test/ledstest.h"
//#include "test/reporttaigger.h"
//#include "test/distrurbancedata.h"
//#include "test/restart.h"
//#include "KeyviaWidgets/restoredialog.h"

class KeyviaPlotTestWidget: public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaPlotTestWidget(QWidget *parent = 0);
    bool     loading;
    QPixmap     *Pix ;
    bool        bfirstenter;
public slots:
    void draw_point(int const x, int const y, int const w);
    void clean_pix();
    void receiveKeyEvent(input_event ev);
private:

     QPushButton *exitButton;

     bool        bfirstsetenter;
     void paintEvent(QPaintEvent *);
private slots:
     void hidePlotDotPage();
     void show_point_slot(int const x, int const y);
     void setfirstenterSlot();
     void firstEnterTimer();
signals:
     void show_point_signal(int const x, int const y);
     void setfirstenterSignal();
     void hidePlotDotPageSingnal();

};

class KeyviaTestWidget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaTestWidget(QWidget *parent = 0);
    ~KeyviaTestWidget();
protected:
    //事件过滤器，控件焦点改变时发送消息
    bool eventFilter(QObject *obj, QEvent *event);
    virtual void  keyReleaseEvent(QKeyEvent *event);
public:

    QTabWidget *testTabWidget;
    QLabel      *info;
    QWidget *BOWidget;
    QWidget *FrontPanelWidget;
    QWidget *LedsWidget;
    QWidget *UartWidget;
    QWidget *TouchPadWidget;
    KeyviaKeyTest *pKeyTest;
    QWidget *ReportTriggerWidget;
    QWidget *DisturbanceWidget;
    QWidget *AISourceWidget;
    QWidget *RestartWidget ;
    QWidget *LiveScreenWidget;

    bool bFinishLoadWidget;

    KeyviaTableView *BOTable;
    class KeyviaCenterModel *m_Model_BO;
    class KeyviaItemIntSpanBoxValue    *edit_text_pulseTime;
    WORD   wBORowCount;
    WORD   wBOColCount;


    KeyviaTableView *ReportTriggerTable;
    class KeyviaCenterModel *m_Model_ReportTrigger;
    class KeyviaItemComboboxAction_Alarm *status_combobox_action_alarm;

    WORD   wReportTriggerRowCount;
    WORD   wReportTriggerColCount;

    QPushButton *pBtnDisturbance;
    QLabel  *infoDisturbance;
    QLabel *DisturbanceLabel;

    QPushButton *pBtnLeds;
    QPushButton *pBtnLeds2;
    QPushButton *pBtnReport;
    //QLabel  *infoLeds;
    QLabel *LedsLabel;

    QPushButton *pBtnUartStart;
    QLabel  *infoUart;
    QLabel *UartStartLabel;
    QPushButton *pBtnUartStop;
    QLabel *UartStopLabel;

    QPushButton *pBtnBoostMessage;

    QPushButton *pBtnTouchPad;
    //QLabel  *infoTouchPad;
    QLabel *TouchPadLabel;

    QPushButton *pBtnTouchPad2;
    QLabel *TouchPadLabel2;

    //KeyviaTableWidget *ChannelSourceTable;
    KeyviaTableView *AISourceTable;
    class KeyviaCenterModel *m_Model_AISource;
    class KeyviaItemText2    *edit_text_AIsourceValue;
    QPushButton *pBtnChannelSourceRefresh;
    QPushButton *pBtnChannelSourceStop;

    DWORD  AISourceframeCount;
    WORD   wAISourceStartId;
    WORD   wAISourceRowCount;
    WORD   wAISourceColCount;
    WORD   wAISourceCurrentRow;
    WORD   wAISourceDec[128];
    QTimer *pAISourceTimer;

    QStringList strlist_Test_AISource_Unit;

    QPushButton *pBtnRestartHot;
    QPushButton *pBtnRestartCold;
    QPushButton *pBtnRecoveryFactory;
    QPushButton *pBtnRecoverySystermPara;
    QPushButton *pBtnRecoveryDeviceCoe;
    QPushButton *pBtnRestartHMI;
    QPushButton *pBtnProgramRestartHMI;


    QLabel *pSendMessageCount;
    QLabel *pSendMessageErrorCount;
    QLabel *pReceivedMessageCount;
    QLabel *pReceivedMessageErrorCount;


    //QList<QPushButton * >pBtnList;
public slots:
    void  setupWidget();
    void  setupWidgetSTEP1();
    void  setupWidgetSTEP2();


    void  setupBOWidget();
    void  setupBODataWidget();

    void  setupFrontPanelWidget();
    void  setupFrontPanelWidget0();
    void  setupFrontPanelDataWidget();

    void  setupLedsWidget();
    void  setupLedsDataWidget();

    void  setupUartWidget();
    void  setupUartDataWidget();


    void  setupTouchPadWidget();
    void  setupTouchPadDataWidget();

    void  setupKeysWidget();
    void  setupKeysDataWidget();

    void  setupReportTriggerWidget();
    void  setupReportTriggerDataWidget();

    void  setupDisturbanceWidget();
    void  setupDisturbanceDataWidget();

    void  setupAISourceWidget();
    void  setupAISourceDataWidget();

    void  setupRestartWidget();
    void  setupRestartDataWidget();

    void  setupLiveScreenWidget();

    void  startTimer(QTimer *timer,int state);
    void  stopTimer(QTimer *timer);
    void  receiveKeyEvent(input_event ev);
signals:
    void  sendMenusTestMessage(TRXMessage);
    void  sendHMIconfigMessage(TRXMessage);
    void  startLedsTest();
    void  StopLedsTest();
    void  startLedsTest2();
    void  finshTouchPad();
    void  drawplotsignal(int,int,int);
public slots:

    void  currentTabChanger(int tab);
    void  setupDataWidget();
    void  receiveMenusTestMessage(TRXMessage );
    void  pBtnBOsTestClicked();
    void  pBtnReportTriggerClicked();

    void  on_pBtnAISourceRefresh_clicked();
    void  on_pBtnAISourceStop_clicked();

    void  on_pBtnDisturbance_clicked();
    void  on_pBtnTouchPad_clicked();
    void  on_pBtnTouchPad2_clicked();
    void  restoryAfterTouchTest();
    void  killTouchTest();
    void  on_pBtnUartStart_clicked();
    void  on_pBtnUartStop_clicked();
    void  on_pBtnLeds_clicked();
    void  on_pBtnLeds_clicked2();
    void  on_pBtnreports_clicked();
    void  on_keytest_start_clicked();
    void  on_keytest_stop_clicked();

    void  on_pBtnRestartHot_clicked();
    void  on_pBtnRestartCold_clicked();
    void  on_pBtnRecoveryFactory_clicked();
    void  on_pBtnRecoverySystermPara_clicked();
    void  on_pBtnRecoveryDeviceCoe_clicked(); //装置系数
    void  on_pBtnRestartHMI_clicked();
    void  on_pBtnProgramRestartHMI_clicked();

    void  timeOutChannelSource();
    void  timeOutDisturbance();
    void  timeOutLeds();

    void  cellBOwidgetClicked(QModelIndex item);
    void  cellReportTriggerwidgetClicked(QModelIndex item);
    void  cellBOwidgetCurrentChanged(QModelIndex current,QModelIndex previous);
    void  cellReportTriggerwidgetCurrentChanged(QModelIndex current,QModelIndex previous);

    void  cellAISourcewidgetCurrentChanged(QModelIndex current,QModelIndex previous);

    void  showPlotDotPage();
    void  hidePlotDotPage();

    void  PlotDotSlot();

    void  timeoutRefreshUartStatusSlot();
    void  pbtnBoostMessageSlot();
    void  timeoutBoostMessageSlot();


private:
    bool b_tabFoucsChange;
    bool bFocusInTable;
    QString s_tabFoucsChangeName;
    //QPushButton *hidePlotButton;

    KeyviaPlotTestWidget *drawplot;
    QPushButton *LiveScreenBackImage;
    QPushButton *LiveScreenSwitch;
    QTimer      *refreshDataFromHMI;
    WORD        ScreenShotDataSlice[6][8];
    bool        ScreenShotDataSliceUpdataList[6][8];
    bool        bConnectToHMI;
    WORD        m_wDesPort;
    WORD        m_wSrcPort;
private slots:
    void  on_EnterKeyPressed();
    void  pButtonSwitchToLinkPush();
    void  getLiveDateFromHMI();
    void  reciveLiveDateFromHMI(TRXMessage message);
    void  ReceveTransptTransimiteMessage(TRXMessage message);
    void  getLiveImageDateFromHMI(BYTE i,BYTE j);
    void  getLiveImageDateFromHMIByList();


};

#endif // KEYVIATESTWIDGET_H
