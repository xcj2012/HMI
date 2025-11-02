#ifndef KEYVIALED_H
#define KEYVIALED_H

#include <QObject>
#include "global/global.h"
#include"QDebug"
#define  BIT_GREEN_OFF 0x1
#define  BIT_GREEN_HZ  (0x3 << 1)

#define  BIT_RED_OFF (0x1 << 4)
#define  BIT_RED_HZ  (0x3 << 5)

#define  BIT_NOFLASH 0x0
#define  BIT_1HZ 0x1
#define  BIT_2HZ 0x2
#define  BIT_4HZ 0x3

#define  TIME_OUT  15


struct ledStatus{
    bool bLedIsLightOnNow;
    BYTE bColorNow;
    bool bLightOn;
    BYTE bColor;
    BYTE bFreq;
    BYTE bTimeOutCount;
};

class KeyviaLed:public QObject
{
    Q_OBJECT
public:
    explicit KeyviaLed(QObject *parent = 0);

    bool bLedsTest;
    bool bLedsTestNotStop;
    //bool bUartTest;
    int fd;

    QTimer *pTimer_1Hz;
    QTimer *pTimer_2Hz;
    QTimer *pTimer_4Hz;
    QTimer* timer_R;
    QTimer* timer_G;

    QList<QTimer*> Timers_G;
    QList<QTimer*> Timers_R;
    //QTimer *pTimer_OFF;
    void  Led_On();
    void  Led_Off();
    void  Power_On();
    QTimer * timer_Com;
    QList<bool> States;

    QList<ledStatus> ledParaList;

    QMutex spi_mutex;

    bool bLed0State;


    QTimer *pTimer_test;
    int     ledsColTmp;
    int     ledsColMaxTmp;

    bool bstartLedTest;

    bool bReceiveLedsMessage;

    bool bRefreshLedStatus;

    void  transfer(uint8_t const *tx, uint8_t const *rx, size_t len);
    void  initLedsState();

    bool btest;
private:
    QMutex refreshMutx;
    QMutex messagedataMutx;
    uint32_t u32_LinkStatusCount;
    TRXMessage lastMessageData;
public:
    void  initSpiDev();
    TRXMessage messagedata;
private slots:

    void refreshLeds();
    void timeOutSetLeds(BYTE Index,BYTE Color,bool lighton);

signals:
    void  startTimerComSignal();
    void  receiveLedsMessage(TRXMessage);
public slots:
    void  receiveLeds(TRXMessage message);

    void  sendMessageToRecovery(bool ok);
    void  receiveHeatBeat();
    void  timeOut_1HzDone();
    void  timeOut_2HzDone();
    void  timeOut_4HzDone();
    void  timer_com_out();
    void  turnOff();
    void  turnOn();
    void  timer_Out();

    void  keyviaLedTest();
    void  keyviaLedTest2();
    void  keyviaLedTest3();
    void  keyviaLedTestStop();
    void  timeOut_test();


    void  getupReadyHMI();
    //getversions
    void  getHmiHardwareVers();
    void  getHmiBootVers();
    void  getHmiFPGAVers();

    void  enableUartTest();
    void  disableUartTest();
    void  setPenPinInDirection();
    void  setPenPinOutDirection();



};

#endif // KEYVIALED_H
