#ifndef KEYVIAKEY_H
#define KEYVIAKEY_H

#include <QWidget>
#include <QTimer>
#include <QThread>
#include <sys/file.h>
#ifdef Q_OS_WIN
#include <input/input.h>
#else
#include <linux/input.h>
#endif
#include <unistd.h>
#include <QDebug>
#include "global/global.h"
#define   DEBOUNCETIME 10
class KeyviaKey : public QThread
{
    Q_OBJECT

public:
    KeyviaKey();

    TRXMessage message;
private:
    bool    bKeyAdd_down;
    bool    bKeyStop_down;
    bool    bKeyUp_down;
    bool    bKeyTab_down;
    int     preNumber;
    bool    bDebounce;
    QTimer* timer_reboot;
    QTimer* timer_debounce;
    QThread *thread;

    int     iRefreshTime;
protected:
    void  run();
public:
    int fd;
    struct input_event ev;

public:
    bool initDevice(QString device);
public:
    void  waitForKey();

public:
signals:
    void  sentKeyEvent( input_event );
    void  sentKeyTestEvent( input_event );
    void  sendMessage(TRXMessage);
    void  signalBackspace();
    void  sendMessageSignal(int);

public:
signals:
    void  signalRefreshKeyTab_ADDState();
    void  signalRefreshKeyTab_STOPState();
    void  signalRefreshKeyTab_RETRUNState();

    void  signalStopRebootDeviceCold();
    void  signalStartRebootDeviceCold();
    void  signalRefreshRebootDeviceCold();

    void  signalStopRebootDeviceHot();
    void  signalStartRebootDeviceHot();
    void  signalRefreshRebootDeviceHot();
    void  saveScreenToUsbSignal(int);
    void  LedTestSignal(int);

public slots:
    void  slotRefreshKeyTab_ADDState();
    void  slotRefreshKeyTab_STOPState();
    void  slotRefreshKeyTab_RETURNState();
    void  timeDoneReboot();
    void  timerDebounceSlot();
    void  sendMessageSlot(int);


};

#endif // KEYVIAKEY_H
