#ifndef PROTOCOLANDTRANSLATION_H
#define PROTOCOLANDTRANSLATION_H

#include "protocolandtranslation_global.h"
#include "qextserialbase.h"
#include "qextserialport.h"
#include "qtcpsocket.h"
#include "qtcpserver.h"
#include <QObject>

typedef unsigned char   BYTE;
typedef unsigned long   DWORD;
typedef unsigned short  WORD;
typedef signed char     SBYTE;
typedef signed long     SDWORD;
typedef signed short    SWORD;
typedef long            LONG;
typedef void  *         PTR;

enum TCommunicationType {
      NetConnect,
      SerialConnect,
      empty
};

struct SerialPortSetting
{
    BYTE comId;
    BaudRateType BaudRate;
    DataBitsType DataBits;
    ParityType Parity;
    StopBitsType StopBits;
    FlowType FlowControl;
    QString  SerialName;
};
struct NetPortSetting
{
    BYTE ipaddr_1;
    BYTE ipaddr_2;
    BYTE ipaddr_3;
    BYTE ipaddr_4;
    WORD wPort;
};


class PROTOCOLANDTRANSLATIONSHARED_EXPORT Protocolandtranslation:public QObject
{
    Q_OBJECT
public:
    Protocolandtranslation();
    bool setSerialPara(SerialPortSetting *para);
    bool startToLinkMPUBySerialCom();
    bool setNetPara(NetPortSetting *para);

private:
    QString SerialName;


    QList<Posix_QextSerialPort*> pSerialComList;

    bool initThisFinish;
    bool runningStatus;
    QTcpSocket *pTcpSocket;
    TCommunicationType communicationType;

    QString     netPara;

    SerialPortSetting pSerialPara;
    NetPortSetting  netPortParam;
private slots:
    void deleteSerialCom(QObject *pSerialCom);
    void openSerial(Posix_QextSerialPort *pSerialCom);
    bool initSerialConfig(BaudRateType type);
    void testLink(Posix_QextSerialPort *pSerialCom);
};

#endif // PROTOCOLANDTRANSLATION_H
