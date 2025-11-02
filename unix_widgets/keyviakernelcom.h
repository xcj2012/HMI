#ifndef KEYVIAKERNELCOM_H
#define KEYVIAKERNELCOM_H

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
#include <signal.h>





class Keyviakernelcom:public QThread
{
    Q_OBJECT
public:
    void waitForMessage();
private slots:
    void readversionSlot();
    void resetSlot();
    void poweroffSlot();
    void poweronSlot();

signals:
    void setPinDirectionInput();
    void setPinDirectionOutput();
    void resetTouchpadSignal();
protected:
    void run();
private:

};


struct input_event_Touch {
        struct timeval time;
        quint16 type;
        quint16 code;
        quint32 value;
};

class KeyviaScanTouchPad:public QThread
{
    Q_OBJECT
protected:
    void run();
public:
    KeyviaScanTouchPad();
public slots:
    void writePointToTouchPad(WORD x,WORD y);

private:
    QFile *touchPadFile;
    struct input_event_Touch ev;
    int fd;
    int currentID;
    bool bOpenFile;

    quint16 code[21];
    quint16 type[21];
    quint32 value[21];


signals:
    void getTouchSignal(WORD,WORD);
};


class KeyviaShell : public QThread
{
    Q_OBJECT
protected:
    void run();
public:
    KeyviaShell();

private:
    int fd;
    int slave;
    int master;
    QByteArray buffer;
    QByteArray bufferSend;
    bool bmxcOpen;
    bool initDevice();

    char ptyBuff[100];
private:
    void set_nonblocking(int fd);
};

#endif // KEYVIAKERNELCOM_H
