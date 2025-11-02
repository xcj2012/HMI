#ifndef KEYVIANET_H
#define KEYVIANET_H

#include <QThread>
#include "QTcpSocket"
#include "qmutex.h"
#include "global/global.h"

class keyviaTcpSocket: public QThread
{
    Q_OBJECT

signals:
    void connected();
    void readyRead();
    void connectedServiceSignal();
    void disconnected();
    void sendHeatBeat();
private:
     QTcpSocket *pNetSocket;

     QString QHostName;
     quint16 QPort;

     bool bsend;
     int  hasSendCount;

     bool isGetHostPort;
     bool bSetDisconnectFromHost;


     QByteArray receiveCache;
     QByteArray sendCache;


     QMutex mutexReceive;
     QMutex mutexSend;

     QMutex mutexread;

     QMutex tcp_mutex;

     bool socketConnected;
     bool onConnectToHost;
     int onConnectToHostTimerCount;


     bool bAddData;
     bool bOutData;

     bool bRemoveFirstData;

     QList<QByteArray> sendCacheList;
private slots:
     void readDataSlot();
     void hasConnected();
     void hasDisConnected();


public:
    void connectToPeer(const QString &hostName, quint16 port);

    void addData(QByteArray frameData);

    void disconnectFromHost();
    QByteArray readAll();

    explicit keyviaTcpSocket(QObject *parent = 0);
    virtual ~keyviaTcpSocket();
    void run();

protected:



};
#endif // KEYVIANET_H
