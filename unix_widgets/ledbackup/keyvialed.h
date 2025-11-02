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

class KeyviaLed:public QObject
{
    Q_OBJECT
public:
    explicit KeyviaLed(QObject *parent = 0);

    int fd;


    QList <int> led_on_r;
    QList <int> led_1Hz_r;
    QList <int> led_2Hz_r;
    QList <int> led_4Hz_r;
    QList <int> led_on_g;
    QList <int> led_1Hz_g;
    QList <int> led_2Hz_g;
    QList <int> led_4Hz_g;
    QList <int> led_OFF;

    QTimer *pTimer_1Hz;
    QTimer *pTimer_2Hz;
    QTimer *pTimer_4Hz;
    QTimer* timer_R;
    QTimer* timer_G;
    QList<QTimer*> Timers_G;
    QList<QTimer*> Timers_R;
    //QTimer *pTimer_OFF;
    void Led_On();
    void Led_Off();
    void Power_On();
    QTimer * timer_Com;
    QList<bool> States;

    bool bLed0State;

    void transfer(uint8_t const *tx, uint8_t const *rx, size_t len);
public:
    void initSpiDev();
public slots:
    void receiveLeds(TRXMessage message);
    void timeOut_1HzDone();
    void timeOut_2HzDone();
    void timeOut_4HzDone();
    void timer_com_out();
    void turnOff();
    void turnOn();
    void timer_Out();
};

#endif // KEYVIALED_H
