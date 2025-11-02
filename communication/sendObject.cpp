#include "sendObject.h"
#include "global/global.h"

#if defined(Q_OS_WIN)
CSendObject::CSendObject(TCommunicationType type, keyviaTcpSocket  *pNet, Win_QextSerialPort *pSerial)
#endif
#ifdef Q_OS_LINUX
CSendObject::CSendObject(TCommunicationType type, keyviaTcpSocket  *pNet, Posix_QextSerialPort *pSerial)
#endif


{
#ifdef Q_OS_LINUX
    if(communicationType == NetConnect)
        moveToThread(pNet->thread());
    else
        moveToThread(pSerial->thread());

 //       moveToThread(pNet);
//        pNet->moveToThread(this);
#endif

#ifdef Q_OS_WIN
    //pNet->moveToThread(this);

#endif

    comType = type;
    pSerialPort = pSerial;
    pNetPort = pNet;
    txSequenceId = 0;

    CRC_All_Count=0;
    CRC_0x68_Count=0;
//    bAddMessageList=false;



}
void CSendObject::run()
{
    TRXMessage message;
    bool bRemoveFrist=false;

    while(1)
    {

        if(!isConnectedToService)//断开连接时
        {
            //qDebug()<<"2"<<this->thread()<<pKeyviaMainWindow->thread();
            msleep(500);

            continue;
        }

        Mutex.lock();
        if(TXMessageList.length()==0)//TXMessageList队列为空
        {
#ifdef Q_OS_LINUX
            msleep(3);
#endif
#ifdef Q_OS_WIN
            QTime delayTime = QTime::currentTime().addMSecs(10);
            while( QTime::currentTime() < delayTime)
            {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
            }
#endif
           Mutex.unlock();
            continue;
        }
        if((!bAddMessageList)&&(bRemoveFrist))//下一步要删除TXMessageList，所以判断下TXMessageList有没有在操作
        {
            TXMessageList.removeFirst();
            bRemoveFrist=false;
            Mutex.unlock();
            continue;
        }
        else if(bRemoveFrist)
        {
           Mutex.unlock();
              continue;
        }


        bsendMessageToSerial=true;//保护串口和网口

        while(TXMessageList.length()>100)//最大队列100条
        {
            TXMessageList.removeFirst();
        }



        if((breadMessageFromSerial)&&(communicationType == SerialConnect))//是否正在读取串口
        {
            bsendMessageToSerial=false;
            msleep(15);

           Mutex.unlock();
            continue;
        }

        if((!bRemoveFrist)&&(!bAddMessageList)&&(TXMessageList.length()>0))
        {
            message=TXMessageList.first();//取TXMessageList第一个节点

            if(sendMessageToServiceByList(message)==0)
            {
                u64_SendMessageFrames++;
                bRemoveFrist=true;//下一个循环再删除TXMessageList
            }
            else
            {
                u64_SendMessageErrorCount+=message.data.length();
                u64_SendMessageErrorFrames++;
            }
        }

       Mutex.unlock();

        bsendMessageToSerial=false;
#ifdef Q_OS_LINUX
        if(TXMessageList.length()==0)
           msleep(30);
        else
           msleep(5);
#else
        QTime delayTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 2);
        }
#endif

    }
}

CSendObject::~CSendObject()
{
}
/***********************************************************************************************
*函数名 : sendMessageToService
*函数功能描述 : 发送帧到网口或者串口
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
QByteArray CSendObject::Message_Check_CRC_16(TRXMessage message)
{
   BYTE   bIndex;
   BYTE   bCrcLo;
   BYTE   bCrcHi;

   bCrcLo = 0xFF;
   bCrcHi = 0xFF;

   bIndex = bCrcLo ^ message.type;
   bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
   bCrcHi = abCrc16Lo[ bIndex ];

   bIndex = bCrcLo ^ message.id;
   bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
   bCrcHi = abCrc16Lo[ bIndex ];

   bIndex = bCrcLo ^ message.reserve1;
   bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
   bCrcHi = abCrc16Lo[ bIndex ];

   bIndex = bCrcLo ^ message.reserve2;
   bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
   bCrcHi = abCrc16Lo[ bIndex ];

   /*
   ** Init crc to 0xFFFF
   */


   /*
   ** Do the crc calculation
   */

   WORD iLength=message.data.length();
   BYTE *pbBufferStart=(BYTE *)message.data.data();

   while( iLength > 0 )
   {
      bIndex = bCrcLo ^ *pbBufferStart++;
      bCrcLo = bCrcHi ^ abCrc16Hi[ bIndex ];
      bCrcHi = abCrc16Lo[ bIndex ];
      iLength--;
   }

   QByteArray tmp;
   tmp.resize(2);
   tmp[0]=bCrcHi;
   tmp[1]=bCrcLo;

  // qDebug()<<"CSendObject"<<message.data.length()<<tmp.toHex();


   return tmp;

}


int  CSendObject::sendMessageToServiceByList(TRXMessage message)
{

    if(message.data.length()<2)
    {
        u64_SendMessageErrorFrames++;
        //qDebug()<<"LENGTH ERROR";
        return 1;
    }

    customData.clear();
    frameData.clear();


    QByteArray CRC=message.data.mid(message.data.length()-2,2);
    message.data.resize(message.data.length()-2);


    customData = message.data;

    int ret= combinationFrame(message.id, message.reserve1);

    if(-1 == ret)
    {
        u64_SendMessageErrorFrames++;
        //qDebug()<<"Combination Frame ERROR";
        return 1;
    }

    while(-2 == ret)
    {
       // qDebug()<<"Combination CRC = 0X68";

        txSequenceId++;
        if(16 == txSequenceId)
            txSequenceId = 0;

        ret= combinationFrame(message.id, message.reserve1);
    }


    if(CRC!=Message_Check_CRC_16(message))
    {
        u64_SendMessageErrorFrames++;
        //qDebug()<<"CRC ERROR"<<CRC.toHex();
        return 1;
    }


//    if(message.id==ID_SETINCHNNELMANUAL)
//    {
//        QByteArray datashow =  frameData.toHex();
//        for (int i = frameData.size()*2; i > 0; i--)
//        {
//            datashow.insert(i, " ");
//            i--;
//        }

//        qDebug() << "\ntx:" <<datashow;

//        return 0;

//    }



#if KeyviaTestShowRXData
            QByteArray datashow =  message.data.toHex();
            for (int i = message.data.size()*2; i > 0; i--)
            {
                datashow.insert(i, " ");
                i--;
            }

            qDebug() << "\ntx:" <<datashow;
#endif

    if (communicationType == NetConnect)
    {
       // qDebug() << "tx:"<<QDateTime::currentDateTime().time().second()<<QDateTime::currentDateTime().time().msec();;
        pNetPort->addData(frameData);
    }
    else
    {
        u64_SendMessageCount+=frameData.size();


        //qDebug()<<frameData.toHex();

        //Mutex.lock();
        if ((pSerialPort->write(frameData) != frameData.size()))
        {
            pSerialPort->flush();
            //Mutex.unlock();
            return 3;
        }

//qDebug()<<"sendMessageToServiceByList";
        pSerialPort->waitForBytesWritten(1000);

        //Mutex.unlock();
    }

    return 0;
}

void  CSendObject::sendMessageToService(TRXMessage message)
{
#ifdef Q_OS_LINUX
    bAddMessageList=true;//保护TXMessageList
    Mutex.lock();
    TXMessageList.append(message);
    Mutex.unlock();
    bAddMessageList=false;
#else
//    sendMessageToServiceByList(message);

    bAddMessageList=true;//保护TXMessageList
    Mutex.lock();
    TXMessageList.append(message);
    Mutex.unlock();
    bAddMessageList=false;


#endif
}
/***********************************************************************************************
*函数名 : combinationFrame
*函数功能描述 : 根据帧ID添加帧头帧数据和帧尾
*函数参数 :
*函数返回值 : bool
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
int CSendObject::combinationFrame(BYTE id, BYTE reserve1)
{

    switch(id)
    {
    case ID_OK:
        OK(reserve1);
        break;
    case ID_GETABSCLOCK:
        getABSClock();
        break;
    case ID_SETABSCLOCK:
        setABSClock();
        break;
    case ID_GETCLOCK:
        getClock();
        break;
    case ID_SETCLOCK:
        setClock();
        break;
    case ID_NETCONFIG:
        netConfig(reserve1);
        break;
    case ID_GETAI:
        getAI();
        break;
    case  ID_SETAITEST:
        setAITest();
        break;
    case ID_CANCELAITEST:
        cancelAITest();
        break;
    case ID_GETBI:
        getBI();
        break;
    case ID_GETDPI:
        getDPI();
        break;
    case  ID_SETBITEST:
        setBITest();
        break;
    case ID_CANCELBITEST:
        cancelBITest();
        break;
    case  ID_GETBIPARAM:
        getBIParam();
        break;
    case ID_SETBIPARAM:
        setBIParam(reserve1);
        break;
    case ID_GETCI:
        getCI();
        break;
    case ID_SETCI:
        setCI();
        break;
    case ID_SETBO:
        setBO();
        break;
    case ID_REMOTESELECT:
        BOSelect();
        break;
    case ID_SELECTEXEC:
        BOExecutive();
        break;
    case ID_SELECTCANCEL:
        SelectCancel();
        break;
    case ID_GETBOPara:
        getBOPara();
        break;
    case ID_GETBOSTATUS:
        getBOStatus();
        break;
    case ID_SETBOPara:
        setBOPara();
        break;
    case ID_GETRCATTRIBUTE:
        getRCPara();
        break;
    case ID_SETRCATTRIBUTE:
        setRCPara();
        break;
    case ID_GETSETAREA:
        getSETArea();
        break;
    case ID_SETSETAREA:
        setSETArea();
        break;
    case ID_GETSET:
        getSET();
        break;
    case ID_SETSET:
        setSET(reserve1);
        break;
    case ID_GETCFG:
        getConfigWord();
        break;
    case ID_SETCFG:
        setConfigWord();
        break;
    case ID_GETPUBLICSET:
        getPublicSET();
        break;
    case ID_SETPUBLICSET:
        setPublicSET(reserve1);
        break;
    case ID_GETSW:
        getSW();
        break;
    case ID_SETSW:
        setSW();
        break;
    case ID_GETCF:
        getCF();
        break;
    case ID_SETCF:
        setCF(reserve1);
        break;
    case ID_GETFL:
        getFL();
        break;
    case ID_SETFL:
        setFL(reserve1);
        break;
    case ID_GETINCHNNELRANGE:
        getInChannelRange();
        break;
    case ID_SETINCHNNELRANGE:
        setInChannelRange();
        break;
    case ID_GETINCHNNELSOURCE:
        getInChannelSource();
        break;
    case ID_SETINCHNNELSOURCE:
        setInChannelSource();
        break;
    case ID_GETINCHNNELMANUAL:
        getInChannelManual();
        break;
    case ID_SETINCHNNELMANUAL:
        setInChannelManual();

        break;
        //自动校正 输入\输出
    case ID_GETCHNNELAUTO:
        getChannelAuto();
        break;
    case ID_SETCHNNELAUTO:
        setChannelAuto();
        break;
    case ID_CALIBRCHNNELAUTO:
        calibrChannelAuto();
        break;
    case ID_GETOUTCHNNELPARAM:
        getOutChannelParam();
        break;
    case ID_SETOUTCHNNELPARAM:
        setOutChannelParam();
        break;
    case ID_TRIPREPORT:
        getTripReport();
        break;
    case ID_ALARMREPORT:
        getAlarmReport();
        break;
    case ID_PROTECTEVENT:
        getProtectEvent();
        break;
    case ID_OPERATOREVENT:
        getOperatorEvent();
        break;
    case ID_SOE:
        getSOE();
        break;
    case ID_DSOE:
        getDSOE();
        break;
    case ID_BITEVENT:
        getBitEvent();
        break;
    case ID_RUNLOG:
        getRunLog();
        break;
    case ID_HISTORYDATA:
        getHistoryData();
        break;
    case ID_TRIPCOUNT:
        getTripCount();
        break;
    case ID_TRIPCOUNTCLEAR:
        clearTripCount();
        break;
    case ID_MODULERESET:           //模块状态
        setModuleReset();
        break;
    case ID_MODULEVERSION:
        getModuleVersion();
        break;
    case ID_MODULESTATUS:           //模块状态
        getModuleStatus();
        break;
    case ID_GETCOMMADDRESS:         //读取通信地址
    case ID_GETSYSTEMCTRLWORD:
        getSystemParater();
        break;
    case ID_SETCOMMADDRESS:         //设置通信地址
    case ID_SETSYSTEMCTRLWORD:
        setSystemParater();
        break;
    case ID_CLEARREPORT:     //通用参数     清除报告  模拟报告 启动录波等等
    case ID_TESTREPORT:
        //        KeyviaDebug() << "ID_TESTREPORT >>>>>>>>>>>>>>>.";
    case ID_TESTRECORD:
    case ID_COPYSETAREA:
    case ID_FUNKEY_PRESSDE:
        setCommonParater();
        break;
    case ID_TESTTC:
        setTC();        //传动
        break;
    case ID_MAINWIREINGBO:
        setMimicBo();        //传动
        break;
    case ID_GETMAPBIT:
        getMapbit();
        break;
    case ID_SETMAPBIT:
        setMapbit(reserve1);
        break;
    case ID_READFILE:
        upLoadFile();
        break;
    case ID_WRITEFILE:
    case ID_UPDATAFILE:
        downLoadFile();
        break;
    case ID_HMIWRITEFILE:
    case ID_TRANSPWRITEFILE:
        transptTransimiteFile();
        //KeyviaDebug() << QString("send file Time")<< QString::number(QDateTime::currentDateTime().toMSecsSinceEpoch());
        break;
    case ID_PORTPROTOCOL:
        getModulePortProtocol();
        break;
    case ID_PORTBUFFER:
        getModulePortBuffer();
        break;
    case ID_DEVICETYPE:
        chekDeviceType();
        break;
    case ID_GETRM:
        getRM();
        break;
    case  ID_SETRMTEST:
        setRMTest();
        break;
    case ID_CANCELRMTEST:
        cancelRMTest();
        break;
    case ID_GETCHANNELCHOSE:
        getChannelChose();
        break;
    case ID_SETCHANNELCHOSE:
        setChannelChose();
        break;
    case ID_GETTIMESETTING:
        getTimeSetting();
        break;
    case ID_SETTIMESETTING:
        setTimeSetting();
        break;
    case ID_GETLICENSE:
        getLicense();
        break;
        //    case ID_GETVERSIONS:
        //        getVersion();
        //        break;
    case ID_GETHARDWAREINFO:
        getHardwareInfo();
        break;
    case ID_GETREMOTELOCALCONTROLMODE:
        getRemoteLocalControlMode();
        break;
    case ID_GETREMOTELOCAL:
        getRemoteLocal();
        break;
    case ID_SETREMOTELOCAL:
        setRemoteLocal();
        break;
    case ID_SETREMOTELOCALCONTROLMODE:
        setRemoteLocalControlMode();
        break;

    case ID_ONEKEYBACKUPTOUSB:
        setOnekeybcuptousb();
        break;

    case ID_LISTDIR:
        getlistdir();
        break;

    case ID_UPDATAFROMUSB:
        setUpdataFromUSB();
        break;

    case ID_SAVEWAVELOGTOUSB:
        setSaveWavelogtousb();
        break;
    case ID_HMICONFIGFROMMPU:
        sendHMIconfig();
        break;
    case ID_HMICONFIGTOMPU:
        repetHMIconfig();
        break;
    case ID_WINDOWSWRITECONFIGTOHMI:
        windowsWriteConfigToHMI();
        break;
    case ID_WINDOWSREADCONFIGFROMHMI:
        windowsReadConfigFromHMI();
        break;
    case ID_UPDATEHMIFROMPC:
        repetUpdateHMIfromPC();
        break;
    case ID_READCRCOFFILES:
        readCRCWhenStartFromMPU();
        break;
    case ID_GOOSESTATUS:
        getGooseMessage();
        break;
    case ID_CLEANKEEPONTIME:
        cleanCBKeepOnTime();
        break;
    case ID_GETAIPARA:
        getAIPara();
        break;
    case ID_GETSAFEMESG:
        getSafeMesg();
        break;
    case ID_ACCESS:
        getAccessMesg();
        break;
    case ID_HMI_START:
        set_HMI_Start();
        break;
    default:
        return false;
        break;
    }
    if(!MakeTail())
        return -2;

    txSequenceId++;
    if(16 == txSequenceId)
        txSequenceId = 0;

    return 0;
}
/***********************************************************************************************
*函数名 : MakeTail
*函数功能描述 : 生成帧头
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
void  CSendObject::MakeHead(BYTE AppControlCode)
{
    frameSize = 0;

    frameData[0] = FRAMESTARTCODE;	//起始字节
    frameData[1] = 0;                                //帧长，暂定为0，组帧之后再计算
    frameData[2] = 0;
    frameData[3] = 0xAA;		//目的地址
    frameData[4] = 0xAA;		//目的地址
    frameData[5] = 0x00;		//源地址
    frameData[6] = 0x00;		//源地址
    frameData[7] = 0xC0;                 //传输层控制字
    frameData[8] = AppControlCode;           //应用层控制字
    frameSize = sizeof(TxFrameHead);
}
/***********************************************************************************************
*函数名 : MakeTail
*函数功能描述 : 生成帧尾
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
bool  CSendObject::MakeTail(void)
{
    //计算帧长 1-2字节
    frameData[1] = LOBYTE(frameSize - 3);     //长度低字节
    frameData[2] = HIBYTE(frameSize - 3);     //长度高字节

    BYTE chackCode =LPC((quint8*)frameData.data(), frameSize);

   // qDebug()<<"OK";

   // CRC_All_Count++;


    if(chackCode==0x68)
    {

       // CRC_0x68_Count++;

       // if(CRC_All_Count!=0)
           //qDebug()<<"Make Tail Frame CRC=0x68"<<double(CRC_0x68_Count)/double(CRC_All_Count);

        return false;
    }


    frameData[frameSize++] = chackCode;

    return true;
}

void  CSendObject::getABSClock()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_ABSCLOCK;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setABSClock()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_ABSCLOCK;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    //   memcpy(&frameData[frameSize], customData.data(), customData.size());
    frameSize += customData.size();
}
void  CSendObject::getClock()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_CLOCK;
    frameData[frameSize++] = 0x09;


//    qDebug()<<"clock"<<frameData.toHex();
}

void  CSendObject::setClock()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_CLOCK;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    //   memcpy(&frameData[frameSize], customData.data(), customData.size());
    frameSize += customData.size();
}

void  CSendObject::set_HMI_Start()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_HMI_START;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();


}

//确认帧
void  CSendObject::OK(BYTE reserve)
{
    MakeHead(reserve);

    frameData[frameSize++] = 00;
    frameData[frameSize++] = 0x09;
}

//网络配置帧
void  CSendObject::netConfig(BYTE reserve1)
{
    MakeHead(0xE0 + reserve1);


    frameData[frameSize++]=0x0D;
    frameData[frameSize++]=0x36;  //OBJ_NETCONFIG
    frameData[frameSize++]=0x09;


    frameData[frameSize++]=0xE8;
    frameData[frameSize++]=0x04;
    frameData[frameSize++]=0xFF;
    frameData[frameSize++]=0xFF;


    frameData[frameSize++]=0x00;//1
    frameData[frameSize++]=0x00;

    frameData[frameSize++]=0x00;
    frameData[frameSize++]=0x00;//2

    frameData[frameSize++]=0x00;
    frameData[frameSize++]=0x00;//3

    frameData[frameSize++]=0x00;
    frameData[frameSize++]=0x00;//4

    frameData[frameSize++]=0x00;
    frameData[frameSize++]=0x00;//5

    frameData[frameSize++]=0x00;
    frameData[frameSize++]=0x00;//6

    frameData[frameSize++]=0x00;
    frameData[frameSize++]=0x00;//7

    frameData[frameSize++]=0x01;
    frameData[frameSize++]=0x00;//8

    frameData[frameSize++]=0x00;
    frameData[frameSize++]=0x00;//9

    frameData[frameSize++]=0x01;
    frameData[frameSize++]=0x00;//10

    frameData[frameSize++]=0x01;
    frameData[frameSize++]=0x00;//11

    frameData[frameSize++]=0x01;
    frameData[frameSize++]=0x00;//12

    frameData[frameSize++]=0x01;
    frameData[frameSize++]=0x00;//13

    frameData[frameSize++]=0x00;
    frameData[frameSize++]=0x00;//14


//    qDebug()<<"sendNet config ******************"<<frameData.toHex();
}


//测量值
void  CSendObject::getAI()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_AIQUA;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::setAITest()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_SET;
    frameData[frameSize++] = OBJ_AI;
    frameData[frameSize++] = 0x23;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::cancelAITest()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_CANCELSET;
    frameData[frameSize++] = OBJ_AI;
    frameData[frameSize++] = 0x23;
    frameData.append(customData);
    frameSize += customData.size();
}
//65保护测量值
void  CSendObject::getRM()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_RM;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::setRMTest()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_SET;
    frameData[frameSize++] = OBJ_RM;
    frameData[frameSize++] = 0x23;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::cancelRMTest()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_CANCELSET;
    frameData[frameSize++] = OBJ_RM;
    frameData[frameSize++] = 0x23;
    frameData.append(customData);
    frameSize += customData.size();
}
//遥信
void  CSendObject::getBI()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_BIQUE;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}
//遥信
void  CSendObject::getDPI()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_BIDOUBLEQUA;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::setBITest()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_SET;
    frameData[frameSize++] = OBJ_BI;
    frameData[frameSize++] = 0x23;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::cancelBITest()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_CANCELSET;
    frameData[frameSize++] = OBJ_BI;
    frameData[frameSize++] = 0x23;
    frameData.append(customData);
    frameSize += customData.size();
}

//遥信参数
void  CSendObject::getBIParam()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_BI;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setBIParam(BYTE resver)
{
    MakeHead(resver + txSequenceId);

    frameData[frameSize++] = FUN_WRITEWPARA;
    frameData[frameSize++] = OBJ_BI;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

//电度
void  CSendObject::getCI()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_CIQUA;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}


void  CSendObject::setCI()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_CI;
    frameData[frameSize++] = 0x13;
    frameData.append(customData);
    frameSize += customData.size();
}

//遥控
void  CSendObject::getBO()
{
    //    qDebug()<<"getBO";
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_BO;
    frameData[frameSize++] = 0x03;
    frameData.append(customData);
    frameSize += customData.size();
}


void  CSendObject::setBO()
{
    //    qDebug()<<"setBO";
    MakeHead(0xE0 + txSequenceId);

    frameData[frameSize++] = FUN_DIROPER;
    frameData[frameSize++] = OBJ_BO;
    frameData[frameSize++] = 0x03;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::BOSelect()
{
    //    qDebug()<<"BOSelect";
    MakeHead(0xE0 + txSequenceId);

    frameData[frameSize++] = FUN_SELECT;
    frameData[frameSize++] = OBJ_BO;
    frameData[frameSize++] = 0x03;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::BOExecutive()
{
    //    qDebug()<<"BOExecutive";
    MakeHead(0xE0 + txSequenceId);

    frameData[frameSize++] = FUN_OPERATE;
    frameData[frameSize++] = OBJ_BO;
    frameData[frameSize++] = 0x03;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::SelectCancel()
{
    //    qDebug()<<"SelectCancel";
    MakeHead(0xE0 + txSequenceId);

    frameData[frameSize++] = FUN_CANCELSELECT;
    frameData[frameSize++] = OBJ_BO;
    frameData[frameSize++] = 0x03;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::getBOPara()
{
    //    qDebug()<<"getBOPara";
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_BO;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setBOPara()
{
    //    qDebug()<<"setBOPara";
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEWPARA;
    frameData[frameSize++] = OBJ_BO;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::getBOStatus()
{
    //    qDebug()<<"getBOStatus";
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_BOSTATUS;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getRCPara()
{
    //    qDebug()<<"getRCPara";
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_RC;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setRCPara()
{

    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEWPARA;
    frameData[frameSize++] = OBJ_RC;
    frameData[frameSize++] = 0x07;

    //    customData[2] = LOBYTE(0xFFFF);
    //    customData[3] = HIBYTE(0xFFFF);


    frameData.append(customData);
    frameSize += customData.size();


    //    qDebug()<<"setRCPara"<<frameData.toHex();
}

//定值
void  CSendObject::getSETArea()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_CURRENTSETAREA;
    frameData[frameSize++] = 0x09;
    //KeyviaDebug() << "2334444";
}

void  CSendObject::setSETArea()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_DIROPER;
    frameData[frameSize++] = OBJ_CURRENTSETAREA;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getSET()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_SET;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::setSET(BYTE reserve)
{
    MakeHead(reserve + txSequenceId);

    frameData[frameSize++] = FUN_DIROPER;
    frameData[frameSize++] = OBJ_SET;
    frameData[frameSize++] = 0x08;
    frameData.append(customData);
    frameSize += customData.size();

    //    QByteArray datashow =  frameData.toHex();
    //    for (int i = frameData.size()*2; i > 0; i--)
    //    {
    //        datashow.insert(i, " ");
    //        i--;
    //    }

    //    qDebug() << "\ntx:" <<datashow;
}

//配置字
void  CSendObject::getConfigWord()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_CFGWORD;
    frameData[frameSize++] = 0x09;
    frameData[frameSize++] = 0xFF;		//0xFFFF 代表当前区号
    frameData[frameSize++] = 0xFF;
}

void  CSendObject::setConfigWord()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_DIROPER;
    frameData[frameSize++] = OBJ_CFGWORD;
    frameData[frameSize++] = 0x08;
    frameData.append(customData);
    frameSize += customData.size();
}

//公共定值
void  CSendObject::getPublicSET()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_PUBLICSET;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();


//    qDebug()<<"getPublicSET"<<frameData.toHex();
}

void  CSendObject::setPublicSET(BYTE reserve)
{
    MakeHead(reserve + txSequenceId);

    frameData[frameSize++] = FUN_DIROPER;
    frameData[frameSize++] = OBJ_PUBLICSET;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

//软压板
void  CSendObject::getSW()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_SOFTBOARD;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::setSW()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_DIROPER;
    frameData[frameSize++] = OBJ_SOFTBOARD;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

//系数
void  CSendObject::getCF()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_CF;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setCF(BYTE reserve)
{
    MakeHead(reserve + txSequenceId);

    frameData[frameSize++] = FUN_DIROPER;
    frameData[frameSize++] = OBJ_CF;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

//测距
void  CSendObject::getFL()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_FL;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setFL(BYTE reserve)
{
    MakeHead(reserve + txSequenceId);

    frameData[frameSize++] = FUN_WRITEWPARA;
    frameData[frameSize++] = OBJ_FL;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

//输入通道测量范围
void  CSendObject::getInChannelRange()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_INCHANNELRANGE;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setInChannelRange()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEWPARA;
    //frameData[frameSize++] = FUN_WRITEVALUE;

    frameData[frameSize++] = OBJ_INCHANNELRANGE;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

//输入通道测量源
void  CSendObject::getInChannelSource()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_INCHANNELSOURCE;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setInChannelSource()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_INCHANNELSOURCE;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

//模拟量输入手动校正
void  CSendObject::getInChannelManual()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_INCHANNELRANGE;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setInChannelManual()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_INCHANNELRANGE;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();


    qDebug()<<frameData.toHex();

    WORD wStart = MAKEWORD(frameData[12], frameData[13]);
    WORD wCount = MAKEWORD(frameData[14], frameData[15]);

    if ((wStart != 0)|| (wCount != moduleobject->m_T130_RelayDispTable.wInChannelCount))
    {
        qDebug()<<wStart<<wCount;
        return;
    }


    long lLPValue;
    WORD wFullValue;

    for(int i = 0; i < wCount; i++)
    {


        memcpy(&lLPValue, frameData.data()+17+i*6, 4);
        wFullValue = MAKEWORD(frameData[21 + i*6], frameData[22 + i*6]);

        qDebug()<<lLPValue<<wFullValue;


        if((lLPValue>32767)||(lLPValue<-32768))
        {
            NoteBox(tr("Warning"), tr("Data Error"));
            return;
        }

        if((wFullValue>32767))
        {
            NoteBox(tr("Warning"), tr("Data Error"));
            return;
        }

    }






}

//输出通道
void  CSendObject::getOutChannelParam()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_AO;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setOutChannelParam()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEWPARA;
    frameData[frameSize++] = OBJ_AO;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

//自动校正
void  CSendObject::getChannelAuto()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_MODTYPE;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setChannelAuto()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_MODTYPE;
    frameData[frameSize++] = 0x03;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::calibrChannelAuto()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_SELECTVALUE;
    frameData[frameSize++] = OBJ_MODTYPE;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

//报告
void  CSendObject::getTripReport()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BUFFERREPORT;
    frameData[frameSize++] = OBJ_RELAYACTION;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getAlarmReport()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BUFFERREPORT;
    frameData[frameSize++] = OBJ_RELAYALARM;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getProtectEvent()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BUFFERREPORT;
    frameData[frameSize++] = OBJ_RELAYSTART;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getOperatorEvent()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BUFFERREPORT;
    frameData[frameSize++] = OBJ_OPERATEEVENT;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::getSOE()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BUFFERREPORT;
    frameData[frameSize++] = OBJ_BISEQ;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::getDSOE()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BUFFERREPORT;
    frameData[frameSize++] = OBJ_BIDOUBLESEQ;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getBitEvent()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BUFFERREPORT;
    frameData[frameSize++] = OBJ_BIBRUST;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getRunLog()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BUFFERREPORT;
    frameData[frameSize++] = OBJ_ERRORMSG;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getHistoryData()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_HISTORY;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::getTripCount()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_TZCOUNTER;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::clearTripCount()
{
    MakeHead(0xE0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_TZCOUNTER;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getModuleVersion()
{
    MakeHead(0xC0 + txSequenceId);
    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_VERSION;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::getModuleStatus()
{
    MakeHead(0xC0 + txSequenceId);
    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_DEVICESTATUE;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setModuleReset()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_DIROPER;
    frameData[frameSize++] = OBJ_REBOOT;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
//读取系统参数  以太网\模块地址\密码\规约等等
void  CSendObject::getSystemParater()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_PARAMCONFIG;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();

    //    QByteArray datashow =  frameData.toHex();
    //    for (int i = frameData.size()*2; i > 0; i--)
    //    {
    //        datashow.insert(i, " ");
    //        i--;
    //    }

    //    qDebug() << "tx:" <<datashow;

}

//设置系统参数  以太网\模块地址\密码\规约等等
void  CSendObject::setSystemParater()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_PARAMCONFIG;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::setCommonParater()
{
//KeyviaDebug() << "setCommonParater() " << QString::number(customData[1]);
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_COMMON;
    frameData[frameSize++] = OBJ_COMCOMMON;
    frameData[frameSize++] = 0x09;
    //frameData[frameSize++] = 0x04;
    frameData.append(customData);
    frameSize += customData.size();
}


//传动
void  CSendObject::setTC()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_COMMON;
    frameData[frameSize++] = OBJ_OUTPUT;
    frameData[frameSize++] = 0x23;
    frameData.append(customData);
    frameSize += customData.size();
}
//传动
void  CSendObject::setMimicBo()
{
    MakeHead(0xC0 + txSequenceId);
    frameData[frameSize++] = FUN_COMMON;
    frameData[frameSize++] = OBJ_BOWITHLOCK;
    frameData[frameSize++] = 0x23;
    frameData.append(customData);
    frameSize += customData.size();
}

//镜像位
void  CSendObject::getMapbit()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_MAPBIT;
    frameData[frameSize++] = 0x09;
}

void  CSendObject::setMapbit(BYTE reserve)
{
    MakeHead(reserve + txSequenceId);

    frameData[frameSize++] = FUN_WRITEWPARA;
    frameData[frameSize++] = OBJ_MAPBIT;
    frameData[frameSize++] = 0x06;
    frameData.append(customData);
    frameSize += customData.size();
}




//文件上下装
void  CSendObject::upLoadFile()
{
    MakeHead(0xc0 + txSequenceId);

    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::downLoadFile()
{
    MakeHead(0xc0 + txSequenceId);

    frameData.append(customData);
    frameSize += customData.size();

    //    qDebug()<<"downLoadFile";
}

//透明传输
void  CSendObject::transptTransimiteFile()
{

    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_COMMON;
    frameData[frameSize++] = OBJ_TTRANSPORT;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();

}

//模块端口规约
void  CSendObject::getModulePortProtocol()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_PORTFRAME;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

//模块端口缓冲区
void  CSendObject::getModulePortBuffer()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_VARIAL;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
//模块端口缓冲区
void  CSendObject::chekDeviceType()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_DEVICEINFO;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();

}
void  CSendObject::getChannelChose()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_AI;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::setChannelChose()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEWPARA;
    frameData[frameSize++] = OBJ_AI;
    frameData[frameSize++] = 0x07;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::getTimeSetting()
{
    MakeHead(0xC0 + txSequenceId);
    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_PARAMCONFIG;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::setTimeSetting()
{
    MakeHead(0xC0 + txSequenceId);
    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_PARAMCONFIG;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
//报告
void  CSendObject::getLicense()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_LICENSE;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::getHardwareInfo()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_HARDWAREINFO;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::setRemoteLocal()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_RemoteLocal;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::getRemoteLocal()
{

//    qDebug()<<"getRemoteLocal*********";


    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_RemoteLocal;
    frameData.append(customData);
    frameSize += customData.size();



}
void  CSendObject::getRemoteLocalControlMode()
{
    MakeHead(0xC0 + txSequenceId);
    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_RemoteLocalControlMode;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::setRemoteLocalControlMode()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_RemoteLocalControlMode;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::setOnekeybcuptousb()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BCUPANDUPDTMPUTOUSB;
    frameData[frameSize++] = OBJ_FILEDATA;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::getlistdir()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_FILEDISP;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();


    //qDebug()<<"getlistdir"<<frameData.toHex();
}

void  CSendObject::setSaveWavelogtousb()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BCUPANDUPDTMPUTOUSB;
    frameData[frameSize++] = OBJ_FILEDISP;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::setUpdataFromUSB()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_BCUPANDUPDTUSBTOMPU;
    frameData[frameSize++] = OBJ_FILEDATA;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::sendHMIconfig()
{
    MakeHead(0xC0 + txSequenceId);
    //qDebug()<<"sendHMIconfig";
    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_HMICONFIG;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::repetHMIconfig()
{
    MakeHead(0xC0 + txSequenceId);
    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_HMICONFIG;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::windowsReadConfigFromHMI()
{
    //qDebug()<<"windowsReadConfigFromHMI";
    MakeHead(0xC0 + txSequenceId);
    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_HMICONFIGWINDOWS;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::windowsWriteConfigToHMI()
{
   // qDebug()<<"windowsWriteConfigToHMI";
    MakeHead(0xC0 + txSequenceId);
    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_HMICONFIGWINDOWS;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}

void  CSendObject::repetUpdateHMIfromPC()
{
    MakeHead(0xC0 + txSequenceId);
   // qDebug()<<"repetUpdateHMIfromPC";
    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_HMIUPDATABYPC;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::readCRCWhenStartFromMPU()
{
    MakeHead(0xC0 + txSequenceId);
    //qDebug()<<"readCRCWhenStartFromMPU";
    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_GETFILECRC;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();
}
void  CSendObject::getGooseMessage()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READ;
    frameData[frameSize++] = OBJ_GOOSESTATUS;
    frameData[frameSize++] = 0x03;
    frameData.append(customData);
    frameSize += customData.size();

    //    qDebug()<<"ID_GOOSESTATUS";
}

void  CSendObject::cleanCBKeepOnTime()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_WRITEVALUE;
    frameData[frameSize++] = OBJ_AIQUA;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();

   // qDebug()<<"cleanCBKeepOnTime";
}

void  CSendObject::getAIPara()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_READPARA;
    frameData[frameSize++] = OBJ_AIPARA;
    frameData[frameSize++] = 0x08;
    frameData.append(customData);
    frameSize += customData.size();

  // qDebug()<<"tx:"<<frameData.toHex()<<frameSize;
}
void  CSendObject::getSafeMesg()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_OPERATE;
    frameData[frameSize++] = OBJ_SAFEMSG;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();

    qDebug()<<"getSafeMesg:"<<frameData.toHex()<<frameSize;
}

void  CSendObject::getAccessMesg()
{
    MakeHead(0xC0 + txSequenceId);

    frameData[frameSize++] = FUN_ACCESS;
    frameData[frameSize++] = OBJ_ACCESS;
    frameData[frameSize++] = 0x09;
    frameData.append(customData);
    frameSize += customData.size();

//    qDebug()<<"getAccessMesg:"<<frameData.toHex()<<frameSize;
}




