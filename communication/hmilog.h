#ifndef HMILOG_H
#define HMILOG_H


#include <QObject>
#include "global/global.h"

class CHmiLogObject : public QObject
{
   Q_OBJECT


public:

    CHmiLogObject(QObject *parent = 0);
public slots:
    void apendHMIlog(int level,QString logStr,QString details);
    void apendHMIlog(int level,int count,QByteArray logStr,QByteArray details);
    void intLogTranslateList();
private slots:
    void HMIlogReturn(QByteArray str);

    void readHMIlog(int index);
    void creatApendHMILogMessage(int level,QString logStr,QString details);
    void creatApendHMILogMessage(int level,int count,QByteArray logStr,QByteArray details);
    void creatReadHMILogMessage(int index);
    void sendMessageToRecovery();
    void sendMessageByList();
    void sendCurrentIndex(int type,int index);
    void readLogList();
    void SwitchToRecovery();
    void SendSkipFileMessageToRecovery();
    void SendSkipFileMessageToRecovery(bool reset);
    void GetSkipFileMessageToRecovery();
    QString getLogTranslate(int type,int index);
    void insertLogTranslateList(int index,QString str);
private:
    QList<HMILogMessage>  MessageList;
    BYTE iSendId;
    QByteArray HMILogFileInfoListRaw;
    QByteArray HMILogFileInfoListRefresh;

    QByteArray HMILogFileInfoBodyRaw;


    int  iSendTimeOut;
    int  test;

    int listlength;
    bool readLogWhenStart;

    bool bSendToRecovery;
    uint u32TimerCount;

    bool bOnTimerTask;

};

#endif // HMILOG_H
