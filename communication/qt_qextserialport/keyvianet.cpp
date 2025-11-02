

#include "keyvianet.h"


keyviaTcpSocket::keyviaTcpSocket(QObject *parent){


    (void)parent;

    pNetSocket=new QTcpSocket();
    pNetSocket->moveToThread(this);
    pNetSocket->setSocketOption(QAbstractSocket::KeepAliveOption,"1");
    pNetSocket->setSocketOption(QAbstractSocket::LowDelayOption,"1");



    QHostName="";
    QPort=0;

    socketConnected=false;
    bAddData=false;
    bOutData=false;
    bRemoveFirstData=false;
    isGetHostPort=false;
    bSetDisconnectFromHost=false;
    onConnectToHost=false;
    onConnectToHostTimerCount=0;


//    bsend=false;
//    hasSendCount=0;

    connect(pNetSocket,SIGNAL(connected()),this,SIGNAL(connected()));
    connect(pNetSocket,SIGNAL(readyRead()),this,SLOT(readDataSlot()));


    connect(pNetSocket,SIGNAL(connected()),this,SLOT(hasConnected()));
    connect(pNetSocket,SIGNAL(disconnected()),this,SLOT(hasDisConnected()));
}


keyviaTcpSocket::~keyviaTcpSocket(){


    pNetSocket->disconnectFromHost();
    pNetSocket->close();

}


void  keyviaTcpSocket::hasConnected()
{

    qDebug()<<"connected";

    socketConnected=true;
    onConnectToHost=false;

    isConnectedToService = true; //连接到主机
    isConnectToMpu=true;


}

void  keyviaTcpSocket::hasDisConnected()
{

    qDebug()<<"DisConnected";

    socketConnected=false;
    onConnectToHost=false;
    isConnectedToService=false;
    isConnectToMpu=false;

}


void keyviaTcpSocket::run(){

    while(1)
    {
        //串口，此线程Exit
        if(communicationType == SerialConnect)
        {
            return;
        }

        //断开连接标志字被true后，断开连接，并且清理发送缓冲区
        if(bSetDisconnectFromHost)
        {
            tcp_mutex.lock();
            pNetSocket->disconnectFromHost();
            tcp_mutex.unlock();

            isGetHostPort=false;

            isConnectedToService=false;
            isConnectToMpu=false;
            socketConnected=false;

            mutexSend.lock();
                sendCacheList.clear();
            mutexSend.unlock();

            bSetDisconnectFromHost=false;
        }


        //重连需要重新配置isGetHostPort，作用是连接阻止未配置的socket
        if(!isGetHostPort)
        {
            msleep(500);
            continue;
        }




        //socketConnected来自pNetSocket的信号，当断开后开始连接socket
        if(!socketConnected)
        {
            //正在连接时continue，3秒后超时，重新连接
            if(onConnectToHost)
            {
                msleep(100);

                if(onConnectToHostTimerCount>30)
                {
                    onConnectToHostTimerCount=0;
                    onConnectToHost=false;
                }
                else
                    onConnectToHostTimerCount++;

                continue;
            }

            tcp_mutex.lock();
            pNetSocket->abort();

            pNetSocket->disconnectFromHost();

            pNetSocket->connectToHost(QHostName, QPort);

            pNetSocket->waitForConnected(2000);
            tcp_mutex.unlock();

            onConnectToHost=true;

        }

        if(!isConnectedToService)
        {
            msleep(500);
            continue;
        }

//#ifdef Q_OS_LINUX
         //看读缓冲区可用字节数，如果非空读出全部，并且发出可读信号
         //if(pNetSocket->bytesAvailable()>0)

        //qDebug()<<"waitForReadyRead 1"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();

        if(pNetSocket->waitForReadyRead(60))
         {
             {
                 //qDebug()<<"bytesfrom 1"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();

                 mutexread.lock();
                 receiveCache+= pNetSocket->readAll();
                 mutexread.unlock();

                 //qDebug()<<"bytesfrom 2"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();

                 emit sendHeatBeat();
                 emit readyRead();
             }
         }

        //qDebug()<<"waitForReadyRead 2"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();
//#endif
         //写缓冲区空时，continue
         mutexSend.lock();
         if(sendCacheList.length()==0)
         {
             //这句话是降低CPU占用率的，测试对性能影响不大，CPU可以降低50%

#ifdef Q_OS_LINUX
             msleep(5);
#endif

#ifdef Q_OS_WIN
             QTime delayTime = QTime::currentTime().addMSecs(10);
             while( QTime::currentTime() < delayTime)
             {
                 QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
             }
#endif
             mutexSend.unlock();
             continue;
         }
         mutexSend.unlock();

        //写缓冲区非空时，向pNetSocket的写缓冲区写入数据，并且触发pNetSocket的发送数据任务

        // qDebug()<<"waitForReadyWrite 1"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();

          {

                mutexSend.lock();

                tcp_mutex.lock();
                while(sendCacheList.length()!=0)
                {
                   pNetSocket->write(sendCacheList.first());
                   sendCacheList.removeFirst();
                }
                tcp_mutex.unlock();

                mutexSend.unlock();

                //qDebug()<<"bytesToWrite 1"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();

                tcp_mutex.lock();
                while(0!=pNetSocket->bytesToWrite())
                     pNetSocket->waitForBytesWritten(50);
                tcp_mutex.unlock();

                //qDebug()<<"bytesToWrite 2"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();

            }

         //qDebug()<<"waitForReadyWrite 2"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();


        //这句话是降低CPU占用率的，测试对性能影响不大，CPU可以降低50%
        msleep(5);
    }
}


void keyviaTcpSocket::readDataSlot()
{
}


QByteArray keyviaTcpSocket::readAll()
{

    mutexread.lock();
    bOutData=true;
    QByteArray tmp=receiveCache;
    receiveCache.resize(0);
    bOutData=false;
    mutexread.unlock();
    return tmp;
}



void keyviaTcpSocket::disconnectFromHost()
{
    bSetDisconnectFromHost=true;
}

void keyviaTcpSocket::addData(QByteArray frameData)
{

    if(!isConnectedToService)
        return;


    mutexread.lock();
    mutexSend.lock();
    sendCacheList.append(frameData);
    mutexSend.unlock();
    mutexread.unlock();


}


void keyviaTcpSocket::connectToPeer(const QString &hostName, quint16 port)
{
    QHostName=hostName;
    QPort=port;

    isGetHostPort=true;
}
