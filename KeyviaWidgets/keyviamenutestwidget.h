#ifndef KEYVIAMENUTESTWIDGET_H
#define KEYVIAMENUTESTWIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "KeyviaWidgets/keyviacombobox.h"
#include "KeyviaWidgets/keyviatablewidget.h"

class KeyviaLineEdit;
class KeyviaMenuTestWidget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaMenuTestWidget(QWidget *parent = 0);
public:

    QTabWidget *testTabWidget;
    QWidget *BOWidget;
    QWidget *LedsWidget;
    QWidget *ReportTriggerWidget;
    QWidget *DisturbanceWidget;
    QWidget *ChannelSourceWidget;
    QWidget *RestartWidget ;

    KeyviaTableWidget *BOTable;
    WORD   wBORowCount;
    WORD   wBOColCount;

    KeyviaTableWidget *ReportTriggerTable;

    WORD   wReportTriggerRowCount;
    WORD   wReportTriggerColCount;

    QPushButton *pBtnDisturbance;
    QLabel  *infoDisturbance;
    QLabel *DisturbanceLabel;

    KeyviaTableWidget *ChannelSourceTable;
    QPushButton *pBtnChannelSourceRefresh;
    QPushButton *pBtnChannelSourceStop;

    DWORD  ChannelSourceframeCount;
    WORD   wChannelSourceStartId;
    WORD   wChannelSourceRowCount;
    WORD   wChannelSourceColCount;
    WORD   wChannelSourceCurrentRow;
    WORD   wChannelSourceDec[128];
    QTimer *pChannelSourceTimer;

    QPushButton *pBtnRestartHot;
    QPushButton *pBtnRestartCold;
    QPushButton *pBtnRecoveryFactory;
    QPushButton *pBtnRecoverySystermPara;
    QPushButton *pBtnRecoveryDeviceCoe;
    QPushButton *pBtnRestartHMI;
    QPushButton *pBtnProgramRestartHMI;

public:
    void  setupMenuTestWidget();


    void  setupBOWidget();
    void  setupBODataWidget();

    void  setupLedsWidget();
    void  setupLedsDataWidget();

    void  setupReportTriggerWidget();
    void  setupReportTriggerDataWidget();

    void  setupDisturbanceWidget();
    void  setupDisturbanceDataWidget();

    void  setupChannelSourceWidget();
    void  setupChannelSourceDataWidget();

    void  setupRestartWidget();
    void  setupRestartDataWidget();

    void  startTimer(QTimer *timer,int state);
    void  stopTimer(QTimer *timer);
signals:
    void  sendMenusTestMessage(TRXMessage);
public slots:

    void  setupMenuTestDataWidget();
    void  receiveMenusTestMessage(TRXMessage );
    void  pBtnBOsTestClicked();
    void  pBtnReportTriggerClicked();

    void  on_pBtnChannelSourceRefresh_clicked();
    void  on_pBtnChannelSourceStop_clicked();

    void  on_pBtnDisturbance_clicked();

    void  on_pBtnRestartHot_clicked();
    void  on_pBtnRestartCold_clicked();
    void  on_pBtnRecoveryFactory_clicked();
    void  on_pBtnRecoverySystermPara_clicked();
    void  on_pBtnRecoveryDeviceCoe_clicked(); //装置系数
    void  on_pBtnRestartHMI_clicked();

    void  timeOutChannelSource();
    void  timeOutDisturbance();

};

#endif // KEYVIAMENUTESTWIDGET_H
