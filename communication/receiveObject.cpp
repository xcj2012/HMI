#include "receiveObject.h"
#include "global/global.h"


//帧状态监测
#define FM_SHIELD			0xFFFF0000	//屏蔽字
#define FM_OK				0x00010000	//检测到一个完整的帧
#define FM_ERR				0x00020000	//检测到一个错误的帧
#define FM_LESS				0x00030000	//检测到一个不完整的帧(还未收齐)
#define FM_INGORE			0x00040000	//检测到一个不需要处理的帧，该帧将被忽略
#define FM_LONG				0x00050000	//检测到一个不完整的帧(还未收齐)

#define DATA_EMPTY          0x10000000  //缓冲数据区为空




#if defined(Q_OS_WIN)
    CTcpReceiveThread::CTcpReceiveThread(TCommunicationType type, keyviaTcpSocket  *pNet, Win_QextSerialPort *pSerial)
#endif
#ifdef Q_OS_LINUX
    CTcpReceiveThread::CTcpReceiveThread(TCommunicationType type, keyviaTcpSocket  *pNet, Posix_QextSerialPort *pSerial)
#endif

{

#ifdef Q_OS_LINUX

        if(communicationType == NetConnect)
            moveToThread(pNet->thread());
        else
            moveToThread(pSerial->thread());

//        moveToThread(this);
//        pNet->moveToThread(this);
#endif
    comType = type;
    pSerialPort = pSerial;
    pNetPort = pNet;

//#ifdef Q_OS_WIN
    connect(pNetPort,SIGNAL(readyRead()),this,SLOT(readDataSlot()),Qt::DirectConnection);
//#endif

    runningFlag = true;
    quitFlag=false;
}
/***********************************************************************************************
*函数名 : readDataSlot
*函数功能描述 : Windows下读网口数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  CTcpReceiveThread::readDataSlot()
{
   // qDebug()<<"RX"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();;

    pNetMutex.lock();

    protocolData += pNetPort->readAll();

    pNetMutex.unlock();

    //qDebug()<<"RXD";


//    qDebug()<<"readDataSlot";

}
/***********************************************************************************************
*函数名 : stop
*函数功能描述 : 终止此线程
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  CTcpReceiveThread::stop()
{
    runningFlag = false;
    exit(0);
    wait();
}
/***********************************************************************************************
*函数名 : stopRead
*函数功能描述 : 终止读串口或者网口
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  CTcpReceiveThread::stopRead()
{
    runningFlag = false;
}
/***********************************************************************************************
*函数名 : startRead
*函数功能描述 : 开始读串口或者网口
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  CTcpReceiveThread::startRead()
{
    runningFlag = true;
}
/***********************************************************************************************
*函数名 : lpc
*函数功能描述 : lpc校验帧数据
*函数参数 :
*函数返回值 : char
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
char CTcpReceiveThread::lpc(QByteArray data,int size)
{
    char Result=0x0;
    for(int i=0;i<size;i++)
       Result ^= data[i];
    return Result;
}
/***********************************************************************************************
*函数名 : run
*函数功能描述 : 主函数
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/

void  CTcpReceiveThread::run()
{

    while(1)
    {
        if(communicationType == NetConnect)
        {
            pNetMutex.lock();
            while(!protocolData.isEmpty() && (protocolData.size()>=10))
            {
                DWORD   result;
                result = FM_OK;

                frameData = SearchOneFrame(protocolData, &result);

                if(FM_OK == result)
                {
                    handFrame(frameData);
                    emit sendHeatBeat();

                    protocolData.remove(0,len);
                }
                else if(FM_LESS == result)
                {
                    break;
                }
                else  if(FM_ERR == result)
                {
                    protocolData.remove(0, 1);
                }
            }
            pNetMutex.unlock();
#ifdef Q_OS_LINUX
           msleep(10);
#endif
#ifdef Q_OS_WIN
            QTime delayTime = QTime::currentTime().addMSecs(10);
            while( QTime::currentTime() < delayTime)
            {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
            }
#endif
            continue;
        }


//qDebug()<<0;
        if(!isConnectedToService)//是否连接到MPU
        {
            //qDebug()<<"1"<<this->thread()<<pKeyviaMainWindow->thread();

            msleep(500);



            continue;
        }
//qDebug()<<1;
        if(bsendMessageToSerial)//是否正在操作串口
       {
            msleep(30);

            continue;
        }
//qDebug()<<1;
        if(pSerialPort->bytesAvailable()<1)//是否有需要读取的数据
        {

            msleep(30);

            continue;
        }
//qDebug()<<3;
        if(bsendMessageToSerial)//是否正在操作串口
        {
            msleep(30);

            continue;
        }
//qDebug()<<4;
        breadMessageFromSerial=true;
        protocolData += pSerialPort->readAll();
        pSerialPort->waitForReadyRead(1000);
        breadMessageFromSerial=false;

        while(!protocolData.isEmpty() && (protocolData.size()>=10))
        {
            DWORD   result = FM_OK;
            frameData = SearchOneFrame(protocolData, &result);

            if(FM_OK == result)
            {
                handFrame(frameData);
                emit sendHeatBeat();
                protocolData.remove(0,len);
            }
            else if(FM_LESS == result)
            {
                break;
            }
            else  if(FM_ERR == result)
            {
                protocolData.remove(0, 1);
                u64_ReceivedMessageErrorFrames++;
            }

        }

        msleep(30);

    }


//#ifdef Q_OS_WIN
//    return;
//#endif

//    DWORD   result;
//    while(1)
//    {
//        if (!runningFlag)
//        {
//            msleep(100);
//            if(quitFlag==true)
//            {
//                return;
//            }
//            continue;
//        }

//#ifdef Q_OS_WIN
//        QTime delayTime = QTime::currentTime().addMSecs(10);
//        while( QTime::currentTime() < delayTime)
//        {
//            QCoreApplication::processEvents();
//        }
//#else
//            usleep(1000);

//#endif

//#ifdef Q_OS_WIN
//            if(pNetPort->bytesAvailable()<1)
//                continue;
//            protocolData += pNetPort->readAll();
//#else
//            if(pSerialPort->bytesAvailable()<1)
//                continue;

//            protocolData += pSerialPort->readAll();
//#endif

//        while(!protocolData.isEmpty() && (protocolData.size()>=10))
//        {

//#ifdef Q_OS_WIN
//            QTime delayTime = QTime::currentTime().addMSecs(10);
//            while( QTime::currentTime() < delayTime)
//            {
//                QCoreApplication::processEvents();
//            }
//#else
////            usleep(100);
//#endif
//            result = FM_OK;
//            //while(/*result!=FM_LESS &&*/ datasize > 4)
//            {
//                frameData = SearchOneFrame(protocolData, &result);

//                if(FM_OK == result)
//                {
//                    handFrame(frameData);
//                    emit sendHeatBeat();
//                    protocolData.remove(0,len);
//                }
//                else if(FM_LESS == result)
//                {
//                    break;
//                }
//                else  if(FM_ERR == result)
//                {
//                    protocolData.remove(0, 1);
//                }
//            }
//        }
//    }
}
/***********************************************************************************************
*函数名 : SearchOneFrame
*函数功能描述 : 寻找一个完整的帧   如果返回值为0则没有寻找到,反之则寻找到了
*函数参数 :
*函数返回值 : QByteArray
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
QByteArray CTcpReceiveThread::SearchOneFrame(QByteArray inData, DWORD *pResout)
{
    QByteArray data;
    TRXMessage rxMessage;
    if(FRAMESTARTCODE == inData[0])
    {
        if(inData.length()<4)
        {
            *pResout  = FM_ERR;
            return data;
        }

        length = MAKEWORD(inData[1],inData[2]);

        if(length >= 1024)
        {
             u64_ReceivedMessageErrorFrames++;

            *pResout  = FM_ERR;
        }
        else if(inData.size() >= length + 4)
        {
            if(inData[length+3] == lpc(inData,length+3))
            {
                if((inData.size() >= length + 5)&&(int(inData[length+4]))!=0x68)
                {

                   u64_ReceivedMessageErrorFrames++;

                    *pResout  = FM_ERR;
                }
                else
                {
                    rxMessage.type = 1;
                    rxMessage.data.resize(length + 4);
                    memcpy(rxMessage.data.data(), inData.data(), length + 4);
                    emit showReceiveMessageToProtocolWidget(rxMessage);
                    len = length+4;
                    *pResout  = FM_OK;
                    data = rxMessage.data;

#if KeyviaTestShowRXData
                    QByteArray datashow =  rxMessage.data.toHex();
                    for (int i = rxMessage.data.size()*2; i > 0; i--)
                    {
                        datashow.insert(i, " ");
                        i--;
                    }

                    QFile file(QString("/usr")+"/updata/" + "log.txt");
                    if(true == file.open(QIODevice::Append))
                    {
                        file.write(datashow);
                        file.write("\n");
                        file.close();
                    }

                    //              qDebug() << "rx:" <<datashow;
#endif


                }
            }
            else
            {
                u64_ReceivedMessageErrorFrames++;

                *pResout  = FM_ERR;
            }
        }
        else
        {
            *pResout  = FM_LESS;
        }
    }
    else
    {
        u64_ReceivedMessageMissBytes++;
        *pResout  = FM_ERR;
    }

    return data;
}
/***********************************************************************************************
*函数名 : handFrame
*函数功能描述 : 分发收到的帧到各页面
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  CTcpReceiveThread::handFrame(QByteArray frameData)
{
    BYTE function;
    BYTE object;
    BYTE APPControl;
    //WORD frameLength;
    //BYTE limitWord;

    frameHead = (RxFrameHead *)frameData.data();		//接收到的帧头

    function = frameHead->functionCode;
    object = frameHead->objectType;
    APPControl = frameHead->APPControl;
    //limitWord = frameHead->limitWord;
    //frameLength = MAKEWORD(frameHead->lengthLow,frameHead->LengthHigh);


    u64_ReceivedMessageCount+=frameData.length();
    u64_ReceivedMessageFrames++;


    if((APPControl >>5 )&0x01)  //报文需要确认
    {
        TRXMessage message;

        message.type = 0;
        message.id = ID_OK;
        message.reserve1 = (APPControl & 0x3F)+0xC0;

//        qDebug()<<"sendMessage";
        emit sendMessage(message);

    }

    switch(function)
    {
    case FUN_OK + FUN_ANSWER:
        {
            switch(object)
            {
            case OBJ_NETCONFIG:

                Rxd_OK_setNetconfig();
                break;
            }
        }
        break;
    case FUN_IDLE + FUN_ANSWER:
        {



            if ((frameHead->moduleStatus&0x08)!=0)
            {
                TRXMessage message;
                message.type = 0;
                message.id = ID_NETCONFIG;
                message.reserve1 = 0;
                emit sendMessage(message);
            }

        }
        break;
    case FUN_READ + FUN_ANSWER: //读的应答
        switch(object)
        {

        case OBJ_BOSTATUS:
            Rxd_GetBOstatus();
            break;
        case OBJ_CLOCK:
            Rxd_getClock();
            break;
        case OBJ_ABSCLOCK:
            Rxd_getABSClock();
            break;
        case OBJ_AIQUA:
            Rxd_getAI();
            break;
        case OBJ_RM:
            Rxd_getRM();
            break;
        case OBJ_BIQUE:
            Rxd_getBI();
            break;
        case OBJ_BIDOUBLEQUA:
            Rxd_getDPI();
            break;
        case OBJ_CIQUA:
            Rxd_getCI();
            break;
        case OBJ_HISTORY:
            Rxd_getHistoryData();
            break;
        case OBJ_TZCOUNTER:
            Rxd_getTripCount();
            break;
        case OBJ_VERSION:
            Rxd_getModuleVersion();
            break;
        case OBJ_DEVICESTATUE:
            Rxd_getModuleStatus();
            break;
        case OBJ_PARAMCONFIG:
            Rxd_getSystemParameter();
            break;
        case OBJ_CURRENTSETAREA:
            Rxd_getSETArea();
            break;
        case OBJ_SET:
            Rxd_getSET();
            break;
        case OBJ_PUBLICSET:
            Rxd_getPublicSET();
            break;
        case OBJ_SOFTBOARD:
            Rxd_getSW();
            break;
        case OBJ_INCHANNELSOURCE:
            Rxd_getInChannelSource();
            break;
        case OBJ_INCHANNELRANGE:
            Rxd_getInChannelManual();
            break;
        case OBJ_CFGWORD:
            Rxd_getConfigWord();
            break;
        case OBJ_MODTYPE:
            Rxd_getChannelAuto();
            break;
        case OBJ_PORTFRAME:
            Rxd_portProtocol();
            break;
        case OBJ_VARIAL:
            Rxd_portBuffer();
            break;
        case OBJ_CF:
            Rxd_getCF();
            break;
        case OBJ_DEVICEINFO:
            Rxd_getModuleType();
            break;
        case OBJ_LICENSE:
            Rxd_getLicense();
            break;
        case OBJ_HARDWAREINFO:
            Rxd_getHardwareInfo();
            break;
        case OBJ_RemoteLocalControlMode:
           // KeyviaDebug() << "<><><><><><><>Rxd_GetRemoteLocalControlMode()<><><><><><><>";
            Rxd_GetRemoteLocalControlMode();
            break;
        case OBJ_FILEDISP:
            Rxd_getDirListInfo();
            break;
        case OBJ_HMICONFIGWINDOWS:
            Rxd_getConfigFromHMI();
            break;
        case OBJ_GOOSESTATUS:
            Rxd_getGooseStatus();
            break;

        }
        break;
    case FUN_READPARA + FUN_ANSWER:
        switch(object)
        {
        case OBJ_BO:
            Rxd_getBOPara();
            break;
        case OBJ_RC:
            Rxd_getRCAttribute();
            break;
        case OBJ_INCHANNELRANGE:
            Rxd_getInChannelRange();
            break;
        case OBJ_AO:
            Rxd_getOutChannelParam();
            break;
        case OBJ_BI:
            Rxd_getBIParam();
            break;
        case OBJ_MAPBIT:
            Rxd_getMapbit();
            break;
        case OBJ_FL:
            Rxd_getFL();
            break;
        case OBJ_AI:
            Rxd_getChannelChose();
            break;
        case OBJ_AIPARA:
            Rxd_getAIPara();
        }
        break;
    case FUN_WRITEVALUE + FUN_ANSWER:
        switch(object)
        {
        case OBJ_CLOCK:

            Rxd_setClock();
            break;
        case OBJ_TZCOUNTER:
            Rxd_clearTripCount();
            break;
        case OBJ_PARAMCONFIG:
            Rxd_setSystemParameter();
            break;
        case OBJ_CI:
            Rxd_setCI();
            break;
        case OBJ_INCHANNELSOURCE:
            Rxd_setInChannelSource();
            break;
        case OBJ_INCHANNELRANGE:
            Rxd_setInChannelManual();
            break;
        case OBJ_MODTYPE:
            Rxd_setChannelAuto();
            break;
        case OBJ_RemoteLocal:
            Rxd_SetRemoteLocal();
            break;
        case OBJ_RemoteLocalControlMode:
            Rxd_SetRemoteLocalControlMode();
            break;
        case OBJ_HMICONFIGWINDOWS:
            Rxd_setConfigToHMIconfig();
            break;
        case OBJ_AIQUA:
            break;
        }
        break;
    case FUN_WRITEWPARA + FUN_ANSWER:
        switch(object)
        {
        case OBJ_BO:
             Rxd_setBOPara();
             break;
        case OBJ_RC:
             Rxd_setRCAttribute();
             break;
        case OBJ_INCHANNELRANGE:
            Rxd_setInChannelRange();
            break;
        case OBJ_AO:
            Rxd_setOutChannelParam();
            break;
        case OBJ_BI:
            Rxd_setBIParam();
            break;
        case OBJ_MAPBIT:
            Rxd_setMapbit();
            break;
        case OBJ_FL:
            Rxd_setFL();
        case OBJ_AI:
            Rxd_setChannelChose();
            break;
            break;
        }
        break;
    case FUN_BUFFERREPORT + FUN_ANSWER:
    {
        switch(object)
        {
        case OBJ_BISEQ:
             Rxd_getSOE();
             break;
        case OBJ_BIDOUBLESEQ:
             Rxd_getDSOE();
             break;
        case OBJ_OPERATEEVENT:
             Rxd_getOperatorEvent();
             break;
        case OBJ_BIBRUST:
             Rxd_getBitEvent();
             break;
        case OBJ_RELAYALARM:
             Rxd_getAlarmReport();
             break;
        case OBJ_RELAYSTART:
             Rxd_getProtectEvent();
             break;
        case OBJ_RELAYACTION:
             Rxd_getTripReport();
             break;
        case OBJ_ERRORMSG:
             Rxd_getRunLog();
             break;
        }
         break;
     }
         break;
     case FUN_COMMON + FUN_ANSWER:
         {
       // KeyviaDebug() << "I am LEDtransport answer";
             switch(object)
             {
             case OBJ_COMCOMMON:
                  Rxd_commonParameter();
                  break;
             case OBJ_OUTPUT:
                  Rxd_setTC();
                  break;
             case OBJ_BOWITHLOCK:
                  Rxd_setMimicBo();
                  break;
             case OBJ_TTRANSPORT:
                  Rxd_transptTransimite();
                  break;
//             case OBJ_TTRANSPORT:
//                  Rxd_transptTransimite();
//                  break;
              }
              break;
          }
         break;
    case FUN_COMMON :
        {
       KeyviaDebug() << "I am LEDtransport";
            switch(object)
            {
            case OBJ_COMCOMMON:
                 Rxd_commonParameter();
                 break;
            case OBJ_OUTPUT:
                 Rxd_setTC();
                 break;
            case OBJ_BOWITHLOCK:
                 Rxd_setMimicBo();
                 break;
            case OBJ_TTRANSPORT:
                 Rxd_transptTransimite();
                 break;
             }
             break;
         }
        break;
     case FUN_DIROPER + FUN_ANSWER:
         {
             switch(object)
             {
             case OBJ_BO:
                  Rxd_setBO();
                  break;
             case OBJ_SET:
                  Rxd_setSET();
                  break;
             case OBJ_PUBLICSET:
                 Rxd_setPublicSET();
                 break;
             case OBJ_SOFTBOARD:
                 Rxd_setSW();
                 break;
             case  OBJ_CF:
                 Rxd_setCF();
                 break;
             case OBJ_CURRENTSETAREA:
                 Rxd_setSETArea();
                 break;
             }
              break;
          }
         break;
     case FUN_SELECTVALUE + FUN_ANSWER:
         {
             switch(object)
             {
             case OBJ_MODTYPE:
                  Rxd_calibrChannelAuto();
                  break;
             case OBJ_FUNCTIONKEY:
                  Rxd_recivedFunKey();
                  break;
             }
              break;
          }
         break;
     case FUN_READFILE + FUN_ANSWER:
         {
             Rxd_uploadFile();
         }
         break;
     case FUN_WRITEFILE + FUN_ANSWER:
         {
            Rxd_downloadFile();
         }
         break;
    case FUN_WRITEFILE :
        {
           Rxd_uploadFilebyMPU();
        }
        break;
     case FUN_SELECT + FUN_ANSWER:
         {
             switch(object)
             {
             case OBJ_BO:
                 Rxd_ControlSelect();
                 break;
             }
             break;
         }
         break;
     case FUN_OPERATE + FUN_ANSWER:
         {
             switch(object)
             {
             case OBJ_BO:
                 Rxd_SelectExecute();
                 break;
             }
             break;
         }
         break;
     case FUN_CANCELSELECT + FUN_ANSWER:
         {
             switch(object)
             {
             case OBJ_RemoteLocal:
                 Rxd_SelectCancel();
                 break;
             }
             break;
         }
         break;
     case FUN_DATAREPORT + FUN_ANSWER:
    {
        switch(object)
        {

        case OBJ_SAFEMSG:
            Rxd_GetSafemsg();
            break;

        case OBJ_RemoteLocal:
            Rxd_RemoteLocal();
            //KeyviaDebug() << "___________________________________________-Rxd_RemoteLocal";
        }
    }
     case FUN_DATAREPORT:
        {
            switch(object)
            {


            case OBJ_LEDS:
                Rxd_LedsStatus();
                break;
            }
            break;
        }

    case FUN_BCUPANDUPDTMPUTOUSB+FUN_ANSWER:
    {
        switch(object)
        {
        case OBJ_FILEDATA:
            Rxd_getOnekeybackuptoUSBInfo();
            break;
        case OBJ_FILEDISP:
            Rxd_getSaveWavelogInfo();
            break;
        }
        break;
    }
    case FUN_BCUPANDUPDTUSBTOMPU+FUN_ANSWER:
    {
        switch(object)
        {
        case OBJ_FILEDATA:
            Rxd_getUpdataFromUSBInfo();
            break;
        }
        break;
    }
    case FUN_READ:
    {
        switch(object)
        {
        case OBJ_FILEDISP:
            Rxd_getDirListInfo();
            break;
        case OBJ_HMICONFIG:
            Rxd_getHMIconfig();
            break;
        }
        break;
    }
    case FUN_WRITEVALUE:
    {
        switch(object)
        {
        case OBJ_HMICONFIG:
            Rxd_setHMIconfig();
            break;
        case OBJ_HMIUPDATABYPC:
            Rxd_updateHMIfromPC();
            break;
        }
        break;
    }

    case FUN_ACCESS+FUN_ANSWER:
    {
        switch(object)
        {
        case OBJ_ACCESS:
            Rxd_getAccess();
            break;

            break;
        }
        break;
    }





     default:
         break;
    }
}
//confim
void  CTcpReceiveThread::Rxd_OK_setNetconfig()
{
//   KeyviaDebug() << "<<<<<<<<<<<<<<<<<<<<<<<<Rxd_OK_setNetconfig>>>>>>>>>>>>>>>" ;
    TRXMessage message;
    message.id = ID_NETCONFIG;
    message.data = frameData;
    emit Rxd_OK_setNetconfigMessage(message);


}
//获得绝对时钟
void  CTcpReceiveThread::Rxd_getABSClock()
{
    KeyviaDebug() << "Rxd_getABSClock";
    TRXMessage message;
    message.id = ID_GETABSCLOCK;
    message.data = frameData;
    emit Rxd_ABSclockMessage(message);
}
//获得时钟
void  CTcpReceiveThread::Rxd_getClock()
{
//    qDebug() << "Rxd_getClock"<<frameData.toHex();
    TRXMessage message;
    message.id = ID_GETCLOCK;
    message.data = frameData;
    emit Rxd_clockMessage(message);
}

//获得测量值值
void  CTcpReceiveThread::Rxd_getAI()
{
    TRXMessage message;
    message.id = ID_GETAI;
    message.data = frameData;
    emit Rxd_AIMessage(message);
}
//获得保护测量值值
void  CTcpReceiveThread::Rxd_getRM()
{
    TRXMessage message;
    message.id = ID_GETRM;
    message.data = frameData;
    emit Rxd_RMMessage(message);
}
//获得遥信值
void  CTcpReceiveThread::Rxd_getBI()
{
    TRXMessage message;
    message.id = ID_GETBI;
    message.data = frameData;
    emit Rxd_BIMessage(message);
}
//获得遥信值
void  CTcpReceiveThread::Rxd_getDPI()
{
    TRXMessage message;
    message.id = ID_GETDPI;
    message.data = frameData;
    emit Rxd_DPIMessage(message);
}

//遥信参数
void  CTcpReceiveThread::Rxd_getBIParam()
{
    TRXMessage message;
    message.id = ID_GETBIPARAM;
    message.data = frameData;
    emit Rxd_BIParamMessage(message);
}

void  CTcpReceiveThread::Rxd_setBIParam()
{
    TRXMessage message;
    message.id = ID_SETBIPARAM;
    message.data = frameData;
    emit Rxd_BIParamMessage(message);
}

//获得电度值
void  CTcpReceiveThread::Rxd_getCI()
{
    TRXMessage message;
    message.id = ID_GETCI;
    message.data = frameData;
    emit Rxd_CIMessage(message);
}

//设置电度值
void  CTcpReceiveThread::Rxd_setCI()
{
    TRXMessage message;
    message.id = ID_SETCI;
    message.data = frameData;
    emit Rxd_CIMessage(message);
}

void  CTcpReceiveThread::Rxd_setBO()
{
    TRXMessage message;
    message.id = ID_SETBO;
    message.data = frameData;
    emit Rxd_BOMessage(message);
}

//获得遥控参数
void  CTcpReceiveThread::Rxd_getBOPara()
{
    TRXMessage message;
    message.id = ID_GETBOPara;
    message.data = frameData;
    emit Rxd_BOMessage(message);
}
void  CTcpReceiveThread::Rxd_GetBOstatus()
{
//    qDebug()<<"Rxd_GetBOstatus";
    TRXMessage message;
    message.id = ID_GETBOSTATUS;
    message.data = frameData;
    emit Rxd_BOStatusMessage(message);
}
void  CTcpReceiveThread::Rxd_GetSafemsg()
{
    // qDebug()<<"Rxd_GetSafemsg"<<frameData.toHex();
}



//设置遥控参数
void  CTcpReceiveThread::Rxd_setBOPara()
{
    TRXMessage message;
    message.id = ID_SETBOPara;
    message.data = frameData;
    emit Rxd_BOMessage(message);
}

//获得遥控参数
void  CTcpReceiveThread::Rxd_getRCAttribute()
{
    TRXMessage message;
    message.id = ID_GETRCATTRIBUTE;
    message.data = frameData;
    emit Rxd_BOMessage(message);
}

//设置遥控参数
void  CTcpReceiveThread::Rxd_setRCAttribute()
{
    TRXMessage message;
    message.id = ID_SETRCATTRIBUTE;
    message.data = frameData;
    emit Rxd_BOMessage(message);
}

//定值区
void  CTcpReceiveThread::Rxd_getSETArea()
{
    TRXMessage message;
    message.id = ID_GETSETAREA;
    message.data = frameData;
    emit Rxd_SETAreaMessage(message);
}

void  CTcpReceiveThread::Rxd_setSETArea()
{
    TRXMessage message;
    message.id = ID_SETSETAREA;
    message.data = frameData;
    emit Rxd_SETAreaMessage(message);
}

//定值
void  CTcpReceiveThread::Rxd_getSET()
{
    TRXMessage message;
    message.id = ID_GETSET;
    message.data = frameData;
    emit Rxd_SETMessage(message);
}

void  CTcpReceiveThread::Rxd_setSET()
{
    TRXMessage message;
    message.id = ID_SETSET;
    message.data = frameData;
    emit Rxd_SETMessage(message);
}

//配置字
void  CTcpReceiveThread::Rxd_getConfigWord()
{
    TRXMessage message;
    message.id = ID_GETCFG;
    message.data = frameData;
    emit Rxd_configWordMessage(message);
}

void  CTcpReceiveThread::Rxd_setConfigWord()
{
    TRXMessage message;
    message.id = ID_SETCFG;
    message.data = frameData;
    emit Rxd_configWordMessage(message);
}
//公共定值
void  CTcpReceiveThread::Rxd_getPublicSET()
{
    TRXMessage message;
    message.id = ID_GETPUBLICSET;
    message.data = frameData;
    emit Rxd_publicSETMessage(message);


//    qDebug()<<"Rxd_publicSETMessage"<<message.data.toHex();
}

void  CTcpReceiveThread::Rxd_setPublicSET()
{
    TRXMessage message;
    message.id = ID_SETPUBLICSET;
    message.data = frameData;
    emit Rxd_publicSETMessage(message);

//    qDebug()<<"Rxd_setPublicSET"<<message.data.toHex();
}

//软压板
void  CTcpReceiveThread::Rxd_getSW()
{
    TRXMessage message;
    message.id = ID_GETSW;
    message.data = frameData;
    emit Rxd_SWMessage(message);
}

void  CTcpReceiveThread::Rxd_setSW()
{
    TRXMessage message;
    message.id = ID_SETSW;
    message.data = frameData;
    emit Rxd_SWMessage(message);
}

//系数
void  CTcpReceiveThread::Rxd_getCF()
{
    TRXMessage message;
    message.id = ID_GETCF;
    message.data = frameData;
    emit Rxd_CFMessage(message);
}

void  CTcpReceiveThread::Rxd_setCF()
{
    TRXMessage message;
    message.id = ID_SETCF;
    message.data = frameData;
    emit Rxd_CFMessage(message);
}

//测距
void  CTcpReceiveThread::Rxd_getFL()
{
    TRXMessage message;
    message.id = ID_GETFL;
    message.data = frameData;
    emit Rxd_FLMessage(message);
}

void  CTcpReceiveThread::Rxd_setFL()
{
    TRXMessage message;
    message.id = ID_SETFL;
    message.data = frameData;
    emit Rxd_FLMessage(message);
}
//模拟量输入范围
void  CTcpReceiveThread::Rxd_getInChannelRange()
{
    TRXMessage message;
    message.id = ID_GETINCHNNELRANGE;
    message.data = frameData;
    emit Rxd_inChannelRangeMessage(message);
    //KeyviaDebug() << "Rxd_getInChannelRange";
}

void  CTcpReceiveThread::Rxd_setInChannelRange()
{
    TRXMessage message;
    message.id = ID_SETINCHNNELRANGE;
    message.data = frameData;
    emit Rxd_inChannelRangeMessage(message);
}

//模拟量输入源
void  CTcpReceiveThread::Rxd_getInChannelSource()
{
    TRXMessage message;
    message.id = ID_GETINCHNNELSOURCE;
    message.data = frameData;
    emit Rxd_inChannelSourceMessage(message);
}

void  CTcpReceiveThread::Rxd_setInChannelSource()
{
    TRXMessage message;
    message.id = ID_SETINCHNNELSOURCE;
    message.data = frameData;
    emit Rxd_inChannelSourceMessage(message);
}

//模拟量输入通道手动校正
void  CTcpReceiveThread::Rxd_getInChannelManual()
{
    TRXMessage message;
    message.id = ID_GETINCHNNELMANUAL;
    message.data = frameData;
    emit Rxd_inChannelManualMessage(message);
}

void  CTcpReceiveThread::Rxd_setInChannelManual()
{
    TRXMessage message;
    message.id = ID_SETINCHNNELMANUAL;
    message.data = frameData;
    emit Rxd_inChannelManualMessage(message);
}

//模拟量输出参数设置
void  CTcpReceiveThread::Rxd_getOutChannelParam()
{
    TRXMessage message;
    message.id = ID_GETOUTCHNNELPARAM;
    message.data = frameData;
    emit Rxd_outchannelParamMessage(message);
}

void  CTcpReceiveThread::Rxd_setOutChannelParam()
{
    TRXMessage message;
    message.id = ID_SETOUTCHNNELPARAM;
    message.data = frameData;
    emit Rxd_outchannelParamMessage(message);
}

//模拟量通道自动校正   输入\输出
void  CTcpReceiveThread::Rxd_getChannelAuto()
{
    TRXMessage message;
    message.id = ID_GETCHNNELAUTO;
    message.data = frameData;
    emit Rxd_channelAutoMessage(message);
}

void  CTcpReceiveThread::Rxd_setChannelAuto()
{
    TRXMessage message;
    message.id = ID_SETCHNNELAUTO;
    message.data = frameData;
    emit Rxd_channelAutoMessage(message);
}

void  CTcpReceiveThread::Rxd_calibrChannelAuto()
{
    TRXMessage message;
    message.id = ID_CALIBRCHNNELAUTO;
    message.data = frameData;
    emit Rxd_channelAutoMessage(message);
}

//保护动作
void  CTcpReceiveThread::Rxd_getTripReport()
{
    TRXMessage message;
    message.id = ID_TRIPREPORT;
    message.data = frameData;
    emit Rxd_tripReportMessage(message);
}

//运行日志
void  CTcpReceiveThread::Rxd_getRunLog()
{
    TRXMessage message;
    message.id = ID_RUNLOG;
    message.data = frameData;
    emit Rxd_runLogMessage(message);
}

//告警报告
void  CTcpReceiveThread::Rxd_getAlarmReport()
{
    TRXMessage message;
    message.id = ID_ALARMREPORT;
    message.data = frameData;
    emit Rxd_alarmReportMessage(message);
}

//保护事项
void  CTcpReceiveThread::Rxd_getProtectEvent()
{
    TRXMessage message;
    message.id = ID_PROTECTEVENT;
    message.data = frameData;
    emit Rxd_protectEventMessage(message);
}

//获得操作事项
void  CTcpReceiveThread::Rxd_getOperatorEvent()
{
    TRXMessage message;
    message.id = ID_OPERATOREVENT;
    message.data = frameData;
    emit Rxd_operatorEventMessage(message);
}

//获得SOE
void  CTcpReceiveThread::Rxd_getSOE()
{
    TRXMessage message;
    message.id = ID_SOE;
    message.data = frameData;
    emit Rxd_SOEMessage(message);
}
//获得SOE
void  CTcpReceiveThread::Rxd_getDSOE()
{
    TRXMessage message;
    message.id = ID_DSOE;
    message.data = frameData;
    emit Rxd_DSOEMessage(message);
}
//获得变位事项
void  CTcpReceiveThread::Rxd_getBitEvent()
{
    TRXMessage message;
    message.id = ID_BITEVENT;
    message.data = frameData;
    emit Rxd_bitEventMessage(message);
}

//获得历史数据
void  CTcpReceiveThread::Rxd_getHistoryData()
{
    TRXMessage message;
    message.id = ID_HISTORYDATA;
    message.data = frameData;
    emit Rxd_historyDataMessage(message);
}

//获得跳闸次数
void  CTcpReceiveThread::Rxd_getTripCount()
{
    TRXMessage message;
    message.id = ID_TRIPCOUNT;
    message.data = frameData;
    emit Rxd_tripCountMessage(message);
}
void  CTcpReceiveThread::Rxd_setClock()
{
    TRXMessage message;
    message.id = ID_SETCLOCK;
    message.data = frameData;
    emit Rxd_setClockMessage(message);

   // qDebug()<<"Rxd_setClock";

}
//清除跳闸次数
void  CTcpReceiveThread::Rxd_clearTripCount()
{
    TRXMessage message;
    message.id = ID_TRIPCOUNTCLEAR;
    message.data = frameData;
    emit Rxd_tripCountMessage(message);
}

//获得模块版本
void  CTcpReceiveThread::Rxd_getModuleVersion()
{
    TRXMessage message;
    message.id = ID_MODULEVERSION;
    message.data = frameData;
    emit Rxd_VersionMessage(message);
}
void  CTcpReceiveThread::Rxd_getModuleType()
{

    TRXMessage message;
    message.id = ID_DEVICETYPE;
    message.data = frameData;
    emit Rxd_DeviceTypeMessage(message);
}

//模块状态
void  CTcpReceiveThread::Rxd_getModuleStatus()
{
    TRXMessage message;
    message.id = ID_MODULESTATUS;
    message.data = frameData;
    //KeyviaDebug() << "rxd_getModuleStatus";
    emit Rxd_moduleStatusMessage(message);
}


void  CTcpReceiveThread::Rxd_getSystemParameter()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_GETCOMMADDRESS;
    emit Rxd_SystemCfgMessage(message);

}

void  CTcpReceiveThread::Rxd_setSystemParameter()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_SETCOMMADDRESS;
    emit Rxd_SystemCfgMessage(message);
}

void  CTcpReceiveThread::Rxd_commonParameter()
{
    TRXMessage message;
    message.data = frameData;
    if (0x05 == frameData[13])
    {
        message.id = ID_CLEARREPORT;
        emit Rxd_clearReportMessage(message);

//        qDebug()<<"77777777777";
    }
    else if (0x01 == frameData[13])
    {
//        KeyviaDebug() << "ID_TESTREPORT 1<<<<<<<<<";
        message.id = ID_TESTREPORT;
        emit Rxd_testReportMessage(message);
    }
    else if (0x02 == frameData[13])
    {
//        KeyviaDebug() << "ID_TESTREPORT 2<<<<<<<<<";
        message.id = ID_TESTREPORT;
        emit Rxd_testRecordMessage(message);
    }
    else if (0x03 == frameData[13])
    {
        message.id = ID_COPYSETAREA;
        emit Rxd_SETCopyMessage(message);
    }
//    else if (0x06 == frameData[13])
//    {
//        message.id = ID_GETREMOTELOCAL;
//        emit Rxd_getRemoteLocalMessaget(message);
//    }
}
void  CTcpReceiveThread::Rxd_ControlSelect()
{
    TRXMessage message;
    message.id = ID_REMOTESELECT;
    message.data = frameData;
    emit Rxd_BOMessage(message);
}
void  CTcpReceiveThread::Rxd_SelectExecute()
{
    TRXMessage message;
    message.id = ID_SELECTEXEC;
    message.data = frameData;
    emit Rxd_BOMessage(message);
}
void  CTcpReceiveThread::Rxd_SelectCancel()
{
    TRXMessage message;
    message.id = ID_SELECTCANCEL;
    message.data = frameData;
    emit Rxd_BOMessage(message);
}
void  CTcpReceiveThread::Rxd_RemoteLocal()
{
    TRXMessage message;
    message.id = ID_GETREMOTELOCAL;
    message.data = frameData;
    emit Rxd_getRemoteLocalMessaget(message);


//   qDebug()<<"Rxd_RemoteLocal";
}
void  CTcpReceiveThread::Rxd_SetRemoteLocal()
{
    TRXMessage message;
    message.id = ID_SETREMOTELOCAL;
    message.data = frameData;
    emit Rxd_setRemoteLocalMessaget(message);

//    qDebug()<<"Rxd_SetRemoteLocal";
}
void  CTcpReceiveThread::Rxd_GetRemoteLocalControlMode()
{
    TRXMessage message;
    message.id = ID_GETREMOTELOCALCONTROLMODE;
    message.data = frameData;
    emit Rxd_getRemoteLocalMessaget(message);
}
void  CTcpReceiveThread::Rxd_SetRemoteLocalControlMode()
{
    TRXMessage message;
    message.id = ID_SETREMOTELOCALCONTROLMODE;
    message.data = frameData;
    emit Rxd_setRemoteLocalControlModeMessage(message);
}
void  CTcpReceiveThread::Rxd_setTC()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_TESTTC;
    emit Rxd_testTCMessage(message);
}

void  CTcpReceiveThread::Rxd_setMimicBo()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_MAINWIREINGBO;
    emit Rxd_testTCMessage(message);
}

void  CTcpReceiveThread::Rxd_LedsStatus()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_LEDS;

    emit Rxd_LedsMessage(message);

//   qDebug()<<"Rxd_LedsStatus";

//LED状态不算到接收报文计数里面
    if(u64_ReceivedMessageFrames>0)
       u64_ReceivedMessageFrames--;
}
//镜像位
void  CTcpReceiveThread::Rxd_getMapbit()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_GETMAPBIT;
    emit Rxd_MapbitMessage(message);
}

void  CTcpReceiveThread::Rxd_setMapbit()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_SETMAPBIT;
    emit Rxd_MapbitMessage(message);
}

//文件上下装
void  CTcpReceiveThread::Rxd_uploadFile()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_READFILE;
    emit Rxd_uploadFileMessage(message);
}

void  CTcpReceiveThread::Rxd_downloadFile()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_WRITEFILE;
    emit Rxd_downloadFileMessage(message);
    emit Rxd_getUpdataAndBackupMessage(message);

//    qDebug()<<"Rxd_downloadFile()";
}
void  CTcpReceiveThread::Rxd_uploadFilebyMPU()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_UPDATAFILE;
    emit Rxd_downloadFileByMPUMessage(message);

//    qDebug()<<"Rxd_uploadFilebyMPU";
}
//透明传输
void  CTcpReceiveThread::Rxd_transptTransimite()
{
   // qDebug()<<"Rxd_transptTransimite";

    TRXMessage message;
    message.data = frameData;
    message.id = ID_HMIWRITEFILE;
    emit Rxd_transptTransimiteMessage(message);
}

//模块端口规约
void  CTcpReceiveThread::Rxd_portProtocol()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_PORTPROTOCOL;
    emit Rxd_portProtocolMessage(message);
}

//模块端口缓冲区
void  CTcpReceiveThread::Rxd_portBuffer()
{
    TRXMessage message;
    message.data = frameData;

    message.id = ID_PORTBUFFER;
    emit Rxd_portBufferMessage(message);
}
//测距
void  CTcpReceiveThread::Rxd_getChannelChose()
{
    TRXMessage message;
    message.id = ID_GETCHANNELCHOSE;
    message.data = frameData;
    emit Rxd_ChannelChoseMessage(message);
}

void  CTcpReceiveThread::Rxd_getAIPara()
{
    TRXMessage message;
    message.id = ID_GETAIPARA;
    message.data = frameData;
    emit Rxd_AIParaMessage(message);


   // qDebug()<<"rx:"<<message.data.toHex();
}

void  CTcpReceiveThread::Rxd_setChannelChose()
{
    TRXMessage message;
    message.id = ID_SETCHANNELCHOSE;
    message.data = frameData;
    emit Rxd_ChannelChoseMessage(message);
}
void  CTcpReceiveThread::Rxd_getLicense()
{
    TRXMessage message;
    message.id = ID_GETLICENSE;
    message.data = frameData;
    emit Rxd_LicenseMessage(message);
}
//void  CTcpReceiveThread::Rxd_getVersion()
//{
//    TRXMessage message;
//    message.id = ID_GETVERSIONS;
//    message.data = frameData;
//    emit Rxd_VersionMessage(message);
//}
void  CTcpReceiveThread::Rxd_getHardwareInfo()
{
    TRXMessage message;
    message.id = ID_GETHARDWAREINFO;
    message.data = frameData;
    emit Rxd_HardwareMessage(message);
}
//void  CTcpReceiveThread::Rxd_getRemoteLocal()
//{
//    TRXMessage message;
//    message.data = frameData;

//    message.id = ID_GETREMOTELOCAL;
//    message.data = frameData;
//    emit Rxd_getRemoteLocalMessaget(message);
//}

void  CTcpReceiveThread::Rxd_getOnekeybackuptoUSBInfo()
{
    TRXMessage message;
    message.id = ID_ONEKEYBACKUPTOUSB;
    message.data = frameData;
    emit Rxd_getUpdataAndBackupMessage(message);
}

void  CTcpReceiveThread::Rxd_getUpdataFromUSBInfo()
{
    TRXMessage message;
    message.id = ID_UPDATAFROMUSB;
    message.data = frameData;
    emit Rxd_getUpdataAndBackupMessage(message);
}


void  CTcpReceiveThread::Rxd_getSaveWavelogInfo()
{
    TRXMessage message;
    message.id = ID_ONEKEYBACKUPTOUSB;
    message.data = frameData;
    emit Rxd_OnekeybackuptoUSBMessage(message);
}

void CTcpReceiveThread::Rxd_getDirListInfo()
{
    TRXMessage message;
    message.id = ID_LISTDIR;
    message.data = frameData;
    emit Rxd_getUpdataAndBackupMessage(message);
}

void CTcpReceiveThread::Rxd_getConfigFromHMI()
{
    TRXMessage message;
    message.id = ID_WINDOWSREADCONFIGFROMHMI;
    message.data = frameData;
#ifdef Q_OS_WIN
    emit Rxd_getconfigFromHMIinWindowsMessage(message);

#endif

//    qDebug()<<"Rxd Rxd_getConfigFromHMI";
}
void CTcpReceiveThread::Rxd_getGooseStatus()
{
    TRXMessage message;
    message.id = ID_GOOSESTATUS;
    message.data = frameData;
    emit Rxd_getGooseStatusMessage(message);

//    qDebug()<<"Rxd ID_GOOSESTATUS";
}

void CTcpReceiveThread::Rxd_setConfigToHMIconfig()
{
    TRXMessage message;
    message.id = ID_WINDOWSWRITECONFIGTOHMI;
    message.data = frameData;
#ifdef Q_OS_WIN
    emit Rxd_setconfigToHMIinWindowsMessage(message);
#endif

//    qDebug()<<"Rxd_setconfigToHMIinWindowsMessage";
}

void CTcpReceiveThread::Rxd_getHMIconfig()
{
    TRXMessage message;
    message.id = ID_HMICONFIGFROMMPU;
    message.data = frameData;
    emit Rxd_setHMIconfigReadFromMpuMessage(message);

//qDebug()<<"Rxd_getHMIconfig";
}
void CTcpReceiveThread::Rxd_setHMIconfig()
{
    TRXMessage message;
    message.id = ID_HMICONFIGTOMPU;
    message.data = frameData;
    emit Rxd_setHMIconfigGetFromMpuMessage(message);
//qDebug()<<"Rxd_setHMIconfig";
}

void CTcpReceiveThread::Rxd_updateHMIfromPC()
{
//    qDebug()<<"Rxd_updateHMIfromPC";
    TRXMessage message;
    message.id = ID_UPDATEHMIFROMPC;
    message.data = frameData;
    emit Rxd_updateHMIfromPCMessage(message);
}
void CTcpReceiveThread::Rxd_recivedFunKey()
{
   // qDebug()<<"Rxd_recivedFunKey";
     TRXMessage message;
     message.id = ID_FUNCTIONKEY;
     message.data = frameData;
     emit Rxd_recivedFunKeyMessage(message);
}

void CTcpReceiveThread::Rxd_cleanCBKeepOnTime()
{
    TRXMessage message;
    message.id = ID_CLEANKEEPONTIME;
    message.data = frameData;
    emit Rxd_cleanCBKeepOnTimeMessage(message);
}

void CTcpReceiveThread::Rxd_getAccess()
{
    TRXMessage message;
    message.id = ID_ACCESS;
    message.data = frameData;
    emit Rxd_getAccessMessage(message);

//    qDebug()<<"Rxd_getAccess"<<frameData.toHex();
}

