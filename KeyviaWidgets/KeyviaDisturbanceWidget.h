#ifndef KeyviaDisturbanceWidget_H
#define KeyviaDisturbanceWidget_H
#include <QWidget>
#include <QtWidgets>
#include "global/global.h"
#include "keyviareports2widget.h"


#define TYPE_NOMAL  0
#define TYPE_LOGIC  1
#define TYPE_RELAY  2

class KeyviaDisturbanceWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaDisturbanceWidget(QWidget *parent = 0);
    virtual void keyReleaseEvent(QKeyEvent *event);
    ~KeyviaDisturbanceWidget();
protected:
    bool eventFilter(QObject *obj, QEvent *event);
signals:
    void  getWaveCfgFileFromMpuSignal();
    void  setTransmitThreadStatus(bool);
    void  setTransmitThreadStatus(bool,bool);
    void  startUploadFile(TFileTransmitMessage);
    void  startTransmateDat();
    void  loadcfg();
    void  hideWavedataProcessBar();
    void  stopTransmateDat();
    void  loaddat();
    void  getWaveDatFileFromMpuSignal();
    void  sendUPDTBCUPMessage(TRXMessage);
    void  keyTabPresssignal();
    void  stopTransimitFileSignal();
    void  readFileError();

public:
    bool  bHaveCreatKeyviaDisturbanceAnalysis;

public slots:

private:



    class MyTabReort2Widget *disturbance;
    class KeyviaDisturbanceAnalysis *DisturbanceAnalysis;
    QString            fileName;
    QString            wavefileName;
    bool               b_FinishedTransmit;

    int                Bus_is_busy;
    int                timeoutCount;
    int                preProcessBarValue;
    bool               bshowNoteBox;
    bool               bpBtnGoHasFocus;
    bool               bTabPressed;
    bool               bloadWaveList;
    bool               bloadWaveListRelay;
    long long          datepri;
    QProgressBar       *m_pProcessBar;
    QProgressBar       *m_pProcessSaveToUsbBar;
    QLabel             *ProcessBarLabel;

    bool  bOnTimerTask;

    QComboBox *yearCom;
    QComboBox *monthCom;
    QComboBox *dayCom;

    QComboBox *yearCom2;
    QComboBox *monthCom2;
    QComboBox *dayCom2;

    QLabel *yearLabel;
    QLabel *monthLabel;
    QLabel *dayLabel;

    QLabel *yearLabel2;
    QLabel *monthLabel2;
    QLabel *dayLabel2;

    QList<long long> waveLogNameList;
    QList<QString> waveLogNameListFull;
    bool bFocusInTable;
    bool bFinishLoadWidget;

private slots:
    void initWaveData();
    void hideWaveAnalysisPage();
    void showWaveAnalysisPage();
    void analysisWavedata(QModelIndex Waveitem);
    void getWavedataFromMpu();
    void getWaveCfgFileFromMpu();
    int  getFileType(QString wavefileName);
    void getWaveDatFileFromMpu();
    void refreshWavedata();
    void refreshRelayRecordWavedata();
    void finishUploadFile(bool ok);
    void reloadWaveDatFile();
    bool loadWaveList();
    bool appendWaveList();
    void waitingForTransmitFinished();
    void TransmitFinished(bool ok);
    void saveWaveLogToUSBMessage();
    void receiveUPDTBCUPMessage(TRXMessage message);
    void receiveKeyEvent(input_event ev);
    void TabPressed();
    void setReportFocus();
    void setProcessBarRange(int range);
    void setProcessBarValue(int value);
    void checkTimeout();
    void selectTimeAndShowSlot();
    void setTableFocusSelection();

protected:


};


#endif // KeyviaDisturbanceWidgetWIDGET_H
