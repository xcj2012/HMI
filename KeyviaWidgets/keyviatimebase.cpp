#include "keyviatimebase.h"


KeyviaTimeBase::KeyviaTimeBase(QWidget *parent) :
    QWidget(parent)
{
    //定时发送当前日期时钟
    dateTime = QDateTime::currentDateTime();
    runningflag=0;
    netTimePara.timezone = 80;
    netTimePara.timezone |= 0x80000000;
    netTimePara.sntptimemode = 0;

    netTimePara.sntptimeserver[2]= MAKEDWORD(MAKEWORD(192,168),MAKEWORD(0,3));
    netTimePara.sntptimeserver[0]= MAKEDWORD(MAKEWORD(192,168),MAKEWORD(0,1));
    netTimePara.sntptimeserver[1]= MAKEDWORD(MAKEWORD(192,168),MAKEWORD(0,2));

    timewhenEmit=0;
    timewhenRecive=0;
    timeOffSetToDevice=0;
    timewhenSetSystem=0;
    iProfinetTimeout=0;

    mCpuTotal=0;
    mCpuUse=0;
    cpuRate=0;
    memTotal=0;
    memFree=0;
    retryGetVersion=0;
    retryGetDeviceType=0;
    iTimeOutShowMimic=0;

    iTimeOutBackLightOffc=0;
    onTimeBaseTimerTask=false;

    timeWhenDisableWDog=0;
    hasDisableWDOG=false;

    //以下代码为获取时钟参数
    bNetTimeParaReady = false;
    iReadyRedundancenetNet=65535;

    bRedundancenetNetReady = false;


    bHaveGetLicense = false;


    bHaveGetDeviceType = false;


    bHaveGetVersion = false;


    bGetAcessInfoFirstTime=false;


    if(iTimeShowMimic != -1 )
        iTimeOutShowMimic=iTimeShowMimic/1000;



    pRebootDeviceColdTimer = new QTimer(this);
    connect(pRebootDeviceColdTimer, SIGNAL(timeout()), this, SLOT(timeDoneRebootDeviceCold()));


    pRebootDeviceHotTimer = new QTimer(this);
    connect(pRebootDeviceHotTimer, SIGNAL(timeout()), this, SLOT(timeDoneRebootDeviceHot()));



    bRefreshLCDBackLightOffTimer = true;


    bHaveGetaActiveArea = false;


    bHaveGetUsersPassword = false;


    bHaveGetLocalRemote = false;


    bHaveGetControlModeLocalRemote = false;


    if(SupperCapacitorListPre.length()!=6)
    {
        SupperCapacitorListPre.clear();
        SupperCapacitorListPre<<"NULL"<<"NULL"<<"NULL"<<"NULL"<<"NULL"<<"NULL";
    }

    if(SupperCapacitorList.length()!=6)
    {
        SupperCapacitorList.clear();
        SupperCapacitorList<<"NULL"<<"NULL"<<"NULL"<<"NULL"<<"NULL"<<"NULL";
    }


    timeDoneWatchDog();

    QString gt9xxPath="/proc/gt9xx";
    QFileInfo fileInfo(gt9xxPath);

    if(fileInfo.exists())
        Screentype=true;
    else
        Screentype=false;

    QTimer *pKeyviaTimeBaseTaskTimer = new QTimer(this);
    connect(pKeyviaTimeBaseTaskTimer, SIGNAL(timeout()), this, SLOT(KeyviaTimeBaseTask()));
    pKeyviaTimeBaseTaskTimer->start(500);

}

void  KeyviaTimeBase::KeyviaTimeBaseTask()
{

    if(onTimeBaseTimerTask)
        return;

    onTimeBaseTimerTask=true;



    //if(u32_KeyviaTimeBaseTaskCount%2==1)   //200ms
    {
        timeDoneLCDBackLightOffMonitor();
        timeDoneBroadcastTime();
    }

    if(u32_KeyviaTimeBaseTaskCount%2==1)   //1s
    {
        timeDoneLCDBackLightOff();//100ms
        timeDoneShowMimic();
        timeDoneGetVersion();
        timeDoneSetNetConfig();
        timeDoneGetLocalRemote();
        timeDoneGetLocalRemoteControlMode();
        timeDoneUsersPassword();
        timeDoneGetActiveArea();
        timeDoneGetDeviceType();
        timeDoneGetLicense();
        timeDoneGetRedundancenetNetPara();
        timeDoneGetNetTimePara();
    }
    if(u32_KeyviaTimeBaseTaskCount%4==1)   //2s
    {
        timeDoneWatchDog();

        //qDebug() << "W Dog"<<dateTime.time().toString(" hh:mm:ss")<<iTimeShowMimic;

    }
    if(u32_KeyviaTimeBaseTaskCount%5==1)   //2s
    {

    }
    if(u32_KeyviaTimeBaseTaskCount%20==1)   //10s
    {
        timeDoneGetSysTime();
        timeDoneRefreshAccess();
    }
    if(u32_KeyviaTimeBaseTaskCount%120==1)   //60s
    {
        GetSupperCapatitorSlot();
    }

    u32_KeyviaTimeBaseTaskCount++;

    onTimeBaseTimerTask=false;
}

void  KeyviaTimeBase::GetSupperCapatitorSlot()
{
    if((SupperCapacitorListPre[0]=="NULL")||(SupperCapatitorNextTime==59))
    {
       getHardWareInfo();
    }

    SupperCapatitorNextTime=(SupperCapatitorNextTime+60-1)%60;
}

void  KeyviaTimeBase::getHardWareInfo()
{
    //KeyviaDebug() << "wanted states";
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETHARDWAREINFO;
    emit sendTimeBaseMessage(message);
}


void  KeyviaTimeBase::getLocalTime()
{
    dateTime = QDateTime::currentDateTime();

    if(bTimeBeyond2037)
       dateTime=dateTime.addYears(65);

}
void  KeyviaTimeBase::setLocalTime()
{

}

void  KeyviaTimeBase::getSysTime()
{

}
void  KeyviaTimeBase::setSysTime(QDateTime *time)
{

    QDateTime currentTime=QDateTime::currentDateTime();


    if((currentTime.date().year()!=time->date().year())||
            (currentTime.date().month()!=time->date().month())||
            (currentTime.date().day()!=time->date().day())||
            (currentTime.time().hour()!=time->time().hour())||
            (currentTime.time().minute()!=time->time().minute())||
            (currentTime.time().second()!=time->time().second())
            )
    {


            QString strdate;

            if(time->date().year()>2037)
            {
                bTimeBeyond2037=true;

                strdate =  QString("date -s ") + '"'
                        +QString::number(time->date().year()-65)+"-"
                        +QString::number(time->date().month())+"-"
                        +QString::number(time->date().day())+" "
                        +QString::number(time->time().hour()) + ":"
                        +QString::number(time->time().minute())+ ":"
                        +QString::number(time->time().second())+"."
                        +QString::number(time->time().msec())+'"';


            }
            else
            {
                bTimeBeyond2037=false;

                strdate =  QString("date -s ") + '"'
                        +QString::number(time->date().year())+"-"
                        +QString::number(time->date().month())+"-"
                        +QString::number(time->date().day())+" "
                        +QString::number(time->time().hour()) + ":"
                        +QString::number(time->time().minute())+ ":"
                        +QString::number(time->time().second())+"."
                        +QString::number(time->time().msec())+'"';
            }

            QProcess::execute(strdate);

//                        QProcess ps;
//                        ps.start(strdate);
//                        ps.waitForFinished();

    }
}
void  KeyviaTimeBase::timeDoneBroadcastTime()
{
    //获取时间并转换，发送信号
    QString QSTime;
    getLocalTime();
    dateTime.addMSecs(800);

 #ifdef Q_OS_WIN
    dateTimeTemp.setMSecsSinceEpoch(QDateTime::currentDateTime().toMSecsSinceEpoch()-timeOffSetToDevice-1000*dateTime.offsetFromUtc());
    QSTime = dateTimeTemp.date().toString("yyyy-MM-dd") + dateTimeTemp.time().toString(" hh:mm:ss");

        if(bDebugMode)
        {
            getMemUsage();
            getCpuUsage();
            QSTime="CPU: "+QString::number(cpuRate,'f',0)
                  +"% MEM: "+QString::number(memFree,'f',0)+"/"+QString::number(memTotal,'f',0)+" MB\n   "
                  +QSTime;

            emit currentTimeString(QSTime);
        }
        else
        {
           emit currentTimeString(QSTime);
        }

 #else


    QSTime = dateTime.date().toString("yyyy-MM-dd") + dateTime.time().toString(" hh:mm:ss");

    if(dateTime.time().hour() == 0 && dateTime.time().minute() == 0 && dateTime.time().second() == 0 )
        return;
    if (dateTime.time().second()!=timeOffset)
    {

        emit currentTime(dateTime);
        if(bDebugMode)
        {
            getMemUsage();
            getCpuUsage();
            QSTime="CPU: "+QString::number(cpuRate,'f',0)
                  +"% MEM: "+QString::number(memFree,'f',0)+"/"+QString::number(memTotal,'f',0)+" MB\n   "
                  +QSTime;

            emit currentTimeString(QSTime);
        }
        else
        {
           emit currentTimeString(QSTime);
        }
        timeOffset=dateTime.time().second();
    }
#endif
}



bool KeyviaTimeBase::getMemUsage()
{
    QProcess process;
    process.start("free -m"); //使用free完成获取
    process.waitForFinished();
    process.readLine();
    QString str = process.readLine();
    str.replace("\n","");
    str.replace(QRegExp("( ){1,}")," ");//将连续空格替换为单个空格 用于分割
    QStringList lst = str.split(" ");
    if(lst.size() > 6)
    {

        memTotal=lst[1].toDouble();
        memFree=lst[6].toDouble();
        memCache=lst[5].toDouble();
        return true;
    }
    return false;
}

bool KeyviaTimeBase::getCpuUsage()
{
    QProcess process;
        process.start("cat /proc/stat");
        process.waitForFinished();
        QString str = process.readLine();
        str.replace("\n","");
        str.replace(QRegExp("( ){1,}")," ");
        QStringList lst = str.split(" ");
        if(lst.size() > 3)
        {
            double use = lst[1].toDouble() + lst[2].toDouble() + lst[3].toDouble();
            double total = 0;
            for(int i = 1;i < lst.size();++i)
                total += lst[i].toDouble();

            if(total - mCpuTotal > 0)
            {

                cpuRate=(use - mCpuUse) / (total - mCpuTotal) * 100.0;
                mCpuTotal = total;
                mCpuUse = use;
                return true;
            }
        }
        return false;
}

//重新打开获取时钟参数的定时器，重置时钟参数标志
void  KeyviaTimeBase::freshNetTimePara()
{
    bNetTimeParaReady = false;
    if (!pGetNetTimeParaTimer->isActive())
        pGetNetTimeParaTimer->start(10000+qrand()%500);
}
void  KeyviaTimeBase::timeDoneGetSafeMesg()
{

    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETSAFEMESG;
        //发送获取时钟参数的消息
        emit sendTimeBaseMessage(message);
    }


}

void  KeyviaTimeBase::timeDoneGetNetTimePara()
{
    //如已获取时钟参数，则关闭获取时钟参数的定时器
    if (bNetTimeParaReady)
    {
//        if(pGetNetTimeParaTimer->isActive())
//            pGetNetTimeParaTimer->stop();
        return;
    }
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 0x10;
        //发送获取时钟参数的消息
        emit sendTimeBaseMessage(message);
    }
}
void  KeyviaTimeBase::timeDoneGetRedundancenetNetPara()
{

    if(iReadyRedundancenetNet==65535)
    {
        bRedundancenetNetReady=false;
    }
    //如已获取时钟参数，则关闭获取时钟参数的定时器
    if (bRedundancenetNetReady)
    {
        return;
    }
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 0x12;
        //发送获取时钟参数的消息
        emit sendTimeBaseMessage(message);
    }
}
void  KeyviaTimeBase::timeDoneGetSysTime()
{
    if(bShowTime)
        return;

//    if(bSysTimeFirstReady)
//    {
//        if(pSysFirstTimer->isActive())
//            pSysFirstTimer->stop();
//        if(!pSysTimer->isActive())
//            pSysTimer->start(10000+qrand()%500);
//    }
    if(!bGethmistatus)
        return;


    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCLOCK;
        //发送获取时钟参数的消息
        emit sendTimeBaseMessage(message);

        QDateTime current_time =QDateTime::currentDateTime();
        timewhenEmit=current_time.toMSecsSinceEpoch();


    }
}
void  KeyviaTimeBase::timeDoneGetLicense()
{
    if(bHaveGetLicense)
    {
//        if(pGetLicenseTimer->isActive())
//            pGetLicenseTimer->stop();
        return;
    }
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETLICENSE;
        //发送获取License的消息
        emit sendGetLicenseMessage(message);
    }
}

void  KeyviaTimeBase::timeDoneGetDeviceType()
{
    if(bHaveGetDeviceType)
    {
//        if(pGetDeviceTypeTimer->isActive())
//            pGetDeviceTypeTimer->stop();
        return;
    }
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_DEVICETYPE;
        //发送获取License的消息
        emit sendGetLicenseMessage(message);

    }
}


void  KeyviaTimeBase::timeDoneGetVersion()
{

    if(bHaveGetVersion)
    {
        return;
    }
    if (isConnectedToService ==true)
    {
        iTryTimesGetVersion ++;
        TRXMessage message;
        message.type = 0;
        message.id = ID_MODULEVERSION;
        //发送获取Versin的消息
        emit sendTimeBaseMessage(message);
    }
}

void  KeyviaTimeBase::timeDoneGetActiveArea()
{
    if(bHaveGetaActiveArea)
    {
//        if(pGetActiveAreaTimer->isActive())
//            pGetActiveAreaTimer->stop();
        return;
    }
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETSETAREA;
        emit sendGetaActiveAreaMessage(message);
    }
}
void  KeyviaTimeBase::timeDoneShowMimic()
{

    if(iTimeShowMimic == -1)
        return;

    if(bShowMimic)
        return;

    if(bDownloadDisturbance)
        return;

   // qDebug() << "time Mimic"<<dateTime.time().toString(" hh:mm:ss")<<iTimeOutShowMimic;

    if(iTimeOutShowMimic>1)
    {
        iTimeOutShowMimic--;
        return;
    }

    if(iTimeOutShowMimic==1)
    {
        iTimeOutShowMimic=0;

        emit sendShowMimic();

        return;
    }

    if(iTimeOutShowMimic<0)
    {
        iTimeOutShowMimic=0;
        return;
      //  iTimeOutShowMimic=iTimeShowMimic/1000;
    }

    emit sendShowMimic();
}
void  KeyviaTimeBase::timeDoneLCDBackLightOffMonitor()
{

    if(false == bRefreshLCDBackLightOffTimer )
        return;




    if(bSKipRefreshLCDBackLightOffOnce)
    {
        bRefreshLCDBackLightOffTimer = false;

        return;
    }

    if(iTimeBackLightOff != -1 )
    {
        iTimeOutBackLightOffc=iTimeBackLightOff/1000+2;
    }

    if(bBackLightOff == true)
    {
        bBackLightOff = false;
#ifdef Q_OS_LINUX
        QString strSH = QString("echo 0 > /sys/class/graphics/fb0/blank");
        system(strSH.toLocal8Bit());
#endif
    }

    bRefreshLCDBackLightOffTimer = false;
}
void  KeyviaTimeBase::timeDoneLCDBackLightOff()
{

    if(bOpenUpdatePage)
        return;

    if(iTimeOutBackLightOffc>1)
    {
        iTimeOutBackLightOffc--;
        return;
    }

    if(iTimeOutBackLightOffc==0)
        return;

    if(iTimeOutBackLightOffc<0)
        iTimeOutBackLightOffc=0;

    if(iTimeOutBackLightOffc==1)
       iTimeOutBackLightOffc=0;



    if(false == bBackLightOff)
    {
        bBackLightOff = true;
#ifdef Q_OS_LINUX
        QString strSH = QString("echo 1 > /sys/class/graphics/fb0/blank");
        system(strSH.toLocal8Bit());
        emit BackLightOffSignal();
#endif

    }

}
void  KeyviaTimeBase::refreshMimicTime()
{
    if(iTimeShowMimic == -1 )
        return;

    iTimeOutShowMimic=iTimeShowMimic/1000;


//    qDebug()<<"refreshMimicTime";

}
void  KeyviaTimeBase::startMimicTime()
{
    if(iTimeShowMimic == -1 )
        return;

    iTimeOutShowMimic=iTimeShowMimic/1000;

}
void  KeyviaTimeBase::stopMimicTime()
{

}
void  KeyviaTimeBase::refreshLcdLightOffTime()
{
    bRefreshLCDBackLightOffTimer = true;
    bStopLCDBackLightOffTimer = false;
}
void  KeyviaTimeBase::startLcdLightOffTime()
{
    bRefreshLCDBackLightOffTimer = true;

}
void  KeyviaTimeBase::stopLcdLightOffTime()
{
}

void  KeyviaTimeBase::refreshRebootDeviceColdTime()
{
    if(!pRebootDeviceColdTimer->isActive())
        pRebootDeviceColdTimer->start(500);
}
void  KeyviaTimeBase::stopRebootDeviceColdTime()
{
    pRebootDeviceColdTimer->stop();
}
void  KeyviaTimeBase::refreshRebootDeviceHotTime()
{
    if(!pRebootDeviceHotTimer->isActive())
        pRebootDeviceHotTimer->start(500);
}
void  KeyviaTimeBase::stopRebootDeviceHotTime()
{
    pRebootDeviceHotTimer->stop();
}
void  KeyviaTimeBase::receiveTimeBaseMessage(TRXMessage message)
{

    if(message.id == ID_GETCOMMADDRESS)
    {
        QByteArray data = message.data;
        BYTE parameter = data[13];
        if (0x20 == (data[10]&0x20))
        {
            return;
        }

        if(0x12 == parameter)
        {
            if(0==data[14])
                iReadyRedundancenetNet=0;
            else  if(1==data[14])
                iReadyRedundancenetNet=1;
            else  if(2==data[14])
                iReadyRedundancenetNet=2;

            if((moduleobject->GetVersion())<=MIN_ETH4_RUND_CFG_VERSION)
            iReadyRedundancenetNet=0;


            bRedundancenetNetReady=true;
        }

        if(4 == parameter)
        {
            for(int i = 0 ; i < 8 ; i++)
            {
                admintUserPassword[i] = data[i +22];
            }
            for(int i = 0 ; i < 8 ; i++)
            {
                advancedUserPassword[i] = data[i +14];
            }
            bHaveGetUsersPassword = true;

        }
        else if((16 == parameter))
        {
            //保存数据到全局变量网络时钟参数中


            netTimePara.timezone           = MAKEDWORD(MAKEWORD(data[14],data[15]),MAKEWORD(data[16],data[17]));
            netTimePara.sntptimemode       = MAKEDWORD(MAKEWORD(data[18],data[19]),MAKEWORD(data[20],data[21]));
            netTimePara.sntptimeserver[0]  = MAKEDWORD(MAKEWORD(data[22],data[23]),MAKEWORD(data[24],data[25]));
            netTimePara.sntptimeserver[1]  = MAKEDWORD(MAKEWORD(data[26],data[27]),MAKEWORD(data[28],data[29]));
            netTimePara.sntptimeserver[2]  = MAKEDWORD(MAKEWORD(data[30],data[31]),MAKEWORD(data[32],data[33]));

            DWORD tmp = netTimePara.timezone;
            timeZone = tmp & 0xFF;
            if((tmp >> 31 &1) == 1)
            {
                if(bUseSummerTime != true)
                    bUseSummerTime = true;
            }
            else if((tmp >> 31 &1) == 0)
            {
                if(bUseSummerTime != false)
                    bUseSummerTime = false;
            }
            bSntpMode[0] = data[18];
            bSntpMode[1] = data[19];
            bSntpMode[2] = data[20];
            bSntpMode[3] = data[21];


            bSntpIP1[0] = data[22];
            bSntpIP1[1] = data[23];
            bSntpIP1[2] = data[24];
            bSntpIP1[3] = data[25];

            bSntpIP2[0] = data[26];
            bSntpIP2[1] = data[27];
            bSntpIP2[2] = data[28];
            bSntpIP2[3] = data[29];

            //保存完成后，设置保存完成标志
            bNetTimeParaReady = true;
        }
    }
    else if(message.id == ID_GETABSCLOCK)
    {


        KeyviaDebug() << "receiv ABS timeDate";

        quint64 allTime;
        QByteArray data = message.data;
        QDateTime sysdateTime;
        if ( (0x20 == (data[10]&0x20)))
        {
            return;
        }
        WORD highTime = MAKEWORD(data[17],data[18]);
        DWORD lowTime = MAKEDWORD(MAKEWORD(data[13],data[14]),MAKEWORD(data[15],data[16]));
        allTime = highTime;
        allTime <<= 32;
        allTime += lowTime;

        sysdateTime.setMSecsSinceEpoch(allTime);

        setSysTime(&sysdateTime);



        bSysTimeFirstReady = true;



    }
    else if(message.id == ID_GETCLOCK)
    {
        //timeZone;//时区
        //bUseSummerTime;//夏令时

        //KeyviaDebug() << "receiv  timeDate";



        quint64 allTime;
        QByteArray data = message.data;
        QDateTime sysdateTime;
        if ( (0x20 == (data[10]&0x20)))
        {
            return;
        }
        WORD highTime = MAKEWORD(data[17],data[18]);
        DWORD lowTime = MAKEDWORD(MAKEWORD(data[13],data[14]),MAKEWORD(data[15],data[16]));
        BYTE   bZoneSummer = data[19];
        allTime = highTime;
        allTime <<= 32;
        allTime += lowTime;

        if(timeZone != (bZoneSummer & 0x7F))
            timeZone = bZoneSummer & 0x7F;
        if((bZoneSummer >> 7 &1) == 1)
        {
            if(bUseSummerTime != true)
                bUseSummerTime = true;
        }
        else if((bZoneSummer >> 7 &1) == 0)
        {
            if(bUseSummerTime != false)
                bUseSummerTime = false;
        }




        QDateTime current_time =QDateTime::currentDateTime();
        timewhenRecive=current_time.toMSecsSinceEpoch();

#ifdef Q_OS_WIN
        timeOffSetToDevice=QDateTime::currentDateTime().toMSecsSinceEpoch()-allTime;
#endif

        sysdateTime.setMSecsSinceEpoch(allTime+45);


        if((bReadyProfnet)&&(bSysTimeFirstReady))
        {
            if(abs(timewhenRecive-allTime)>500)
            {
                if(abs(timewhenRecive-timewhenEmit)<500)
                {

                    if(iProfinetTimeout>3)
                    {
                        //qDebug()<<1<<abs(timewhenRecive-allTime)<<timewhenRecive-timewhenEmit;
                        iProfinetTimeout=0;
                        setSysTime(&sysdateTime);
                    }
                    else
                        iProfinetTimeout++;

                }

            }
            else
            {

                iProfinetTimeout=0;
            }

            return;
        }


        if(bOpenUpdatePage)
        {
            if(abs(timewhenRecive-allTime)>1000)
            {
               if(abs(timewhenRecive-timewhenEmit)<1000)
                  setSysTime(&sysdateTime);
            }
        }
        else
        {
            if(abs(timewhenRecive-allTime)>500)
            {
                if(abs(timewhenRecive-timewhenEmit)<500)
                {
                    //qDebug()<<current_time.toString()<<sysdateTime.toString();
                   setSysTime(&sysdateTime);
                }
            }
        }

        if(!bSysTimeFirstReady) (((MainWindow*)(pKeyviaMainWindow))->service_set_time_status(sysdateTime));

        bSysTimeFirstReady = true;
    }
    else if(message.id == ID_DEVICETYPE)
    {
        memcpy(moduleobject->DeviceNameList.DeviceNameFromMPU,message.data.data()+13,16);


        if(QString(moduleobject->DeviceNameList.DeviceNameFromMPU)=="")
        {
            qDebug()<<QString(moduleobject->DeviceNameList.DeviceNameFromMPU);
            if(retryGetDeviceType<5)
            {
                timeDoneGetVersion();
                retryGetDeviceType++;
                QTimer::singleShot(5000,this,SLOT(timeDoneGetDeviceType()));
                return;
            }

        }
        else
        {
            moduleobject->DeviceNameList.bGetDeviceNameFromMPU=true;
            bHaveGetDeviceType=true;
            retryGetDeviceType=0;
        }

        if(iMPUVersionStr=="")
        {
            qDebug()<<iMPUVersionStr;
            if(retryGetVersion<5)
            {
                timeDoneGetVersion();
                retryGetVersion++;
                QTimer::singleShot(5000,this,SLOT(timeDoneGetDeviceType()));
                return;
            }
        }

        retryGetVersion=0;

        ((MainWindow *)(pKeyviaMainWindow))->refreshMPULanguageFile();

//        qDebug()<<iMPUVersionStr<<moduleobject->DeviceNameList.DeviceNameFromMPU;

        if((QString(moduleobject->DeviceNameList.DeviceNameFromMPU)=="DCP3-VLD")||(QString(moduleobject->DeviceNameList.DeviceNameFromMPU)=="DCP3V2-VLD"))
            isdcp3vld=true;
        if(QString(moduleobject->DeviceNameList.DeviceNameFromMPU)=="DCP3-RCM")
            isdcp3rcm=true;

        QStringList currentMPUVersionStrlist;
        currentMPUVersionStrlist=iMPUVersionStr.split(".");
        if(currentMPUVersionStrlist[0]!="V1")
            isdcp3v2=true;


        QStringList currentMPUVersionStrlistVLD;
        currentMPUVersionStrlistVLD=iMPUVersionStr.split("_");

        if((currentMPUVersionStrlistVLD.length()>1)
                &&(isdcp3v2)
                &&(QString(currentMPUVersionStrlistVLD[1]).mid(0,3)=="VLD"))
           isdcp3vld=true;

    }
    else if(message.id == ID_GETLICENSE)
    {
        QByteArray data = message.data;

        WORD rightLicense = 0;
        WORD ready61850 = 0;
        WORD ready104 = 0;
        WORD readyProfnet = 0;
        WORD readyWeb = 0;
        WORD readyUsb = 0;
        WORD readyAO = 0;
        WORD readySSD=0;

        if ( (0x20 == (data[10]&0x20)))
        {
            return;
        }
        rightLicense = MAKEWORD(data[13],data[14]);
        if(rightLicense == 0)
        {
            bLicenseRight = false;
        }
        else
        {
            bLicenseRight = true;
        }

        for(int i = 0 ; i< 8 ;i ++)
        {
            bLicense[i] = data[15+i];
        }
        ready61850 = MAKEWORD(data[23],data[24]);
        ready104 = MAKEWORD(data[25],data[26]);
        readyAO = MAKEWORD(data[29],data[30]);
        readyWeb = MAKEWORD(data[31],data[32]);
        wReportActionMax=MAKEWORD(data[33],data[34]);
        wReportAlarmMax=MAKEWORD(data[35],data[36]);
        wReportProtectionMax=MAKEWORD(data[37],data[38]);
        readyProfnet = MAKEWORD(data[39],data[40]);
        readySSD = MAKEWORD(data[41],data[42]);
        wLicenseProFunCount = MAKEWORD(data[45],data[46]);
        llredaysetting=MAKELONGLONG(MAKELONG(MAKEWORD(data[47],data[48]),MAKEWORD(data[49],data[50])),MAKELONG(MAKEWORD(data[51],data[52]),0));
        for(int i = 0 ; i < 6 ; i++)
        {
            bProFunStatues[i] = data[47+i];
        }

        if(0 == ready61850)
            bReady61850 = false;
        else
            bReady61850 = true;
        if(0 == ready104)
            bReady104 = false;
        else
            bReady104 = true;
        if(0 == readyProfnet)
            bReadyProfnet = false;
        else
            bReadyProfnet = true;
        if(0 == readyWeb)
            bReadyWeb = false;
        else
            bReadyWeb = true;
        if(0 == readyUsb)
            bReadyUsb = false;
        else
            bReadyUsb = true;
        if(0 == readyAO)
            bReadyAO = false;
        else
            bReadyAO = true;

        if(0 == readySSD)
            bReadySSD = false;
        else
            bReadySSD = true;


        bReadyRemoteAccess=false;


        bHaveGetLicense = true;
#ifdef Q_OS_WIN
        QTimer::singleShot(1,((MainWindow *)(pKeyviaMainWindow)),SLOT(startUploadFiles()));
#else
        QTimer::singleShot(555,((MainWindow *)(pKeyviaMainWindow)),SLOT(startUploadFiles()));
#endif
    }
    else if(message.id == ID_GETSETAREA)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            //ui->label->setText(tr("Read group failed."));
            return;
        }

        bHaveGetaActiveArea = true;
        wActiveArea = MAKEWORD(data[13], data[14]) +1;

    }
    else if(message.id == ID_NETCONFIG)
    {
        QByteArray data = message.data;


        if (0x20 == (data[10]&0x20))
        {
           return;
        }
        bHaveSetNetConfig = true;

//       qDebug()<<"ID_NETCONFIG";


    }
    else if(message.id == ID_GETREMOTELOCAL)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        bHaveGetLocalRemote = true;

        iLocal_Remote = data[13];  // 0 local ,1 remote

        emit getNewLocalRemote();


        if(communicationType == NetConnect)
            bHaveSetNetConfig=true;

//        qDebug()<<"ID_GETREMOTELOCAL"<<iLocal_Remote;


    }
    else if(message.id == ID_SETREMOTELOCAL)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            //ui->label->setText(tr("Read group failed."));
            return;
        }
        bHaveGetLocalRemote = true;
        iLocal_Remote = data[13];  // 0 local ,1 remote
        emit getNewLocalRemote();

//        qDebug()<<"ID_SETREMOTELOCAL"<<iLocal_Remote;
    }
    else if(message.id == ID_GETREMOTELOCALCONTROLMODE)
    {

        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        bHaveGetControlModeLocalRemote = true;
        iControlModeLocalRemote = data[13];  // 0 yaoxin ,1 HMI
        emit getLocalRemoteControlMode();
    }
    else if(message.id == ID_MODULEVERSION)
    {
        QByteArray data = message.data;
       //串口端口配置
       if (0x20 == (data[10]&0x20))
       {
           return;
       }

       wMPUParaConfCheck = MAKEWORD(data[41],data[42]);
       wMPURelayDispCheck = MAKEWORD(data[43],data[44]);

       if((((int)data[18]-48)<=9)&&(((int)data[18]-48)>=0))
       {
           if(((int)data[20]-48)>=0)
           {
             iMPUVersion=10000*((int)data[14]-48)+1000*((int)data[16]-48)+100*((int)data[18]-48)+10*((int)data[19]-48)+((int)data[20]-48);
           }
           else
             iMPUVersion=10000*((int)data[14]-48)+1000*((int)data[16]-48)+10*((int)data[18]-48)+((int)data[19]-48);
       }
       else
       {
             if(((int)data[21]-48)>=0)
              iMPUVersion=10000*((int)data[14]-48)+1000*((int)data[16]-48)+100*((int)data[19]-48)+10*((int)data[20]-48)+((int)data[21]-48);
             else
              iMPUVersion=10000*((int)data[14]-48)+1000*((int)data[16]-48)+10*((int)data[19]-48)+((int)data[20]-48);
       }

       iMPUVersionStr = QString(("%1%2%3%4%5%6%7%8%9%10%11%12%13%14%15%16"))
               .arg(data[13]).toUpper().arg(data[14]).toUpper().arg(data[15]).toUpper().arg(data[16]).toUpper()
               .arg(data[17]).toUpper().arg(data[18]).toUpper().arg(data[19]).toUpper().arg(data[20]).toUpper()
               .arg(data[21]).toUpper().arg(data[22]).toUpper().arg(data[23]).toUpper().arg(data[24]).toUpper()
               .arg(data[25]).toUpper().arg(data[26]).toUpper().arg(data[27]).toUpper().arg(data[28]).toUpper();

       strMPUVersion= iMPUVersionStr.simplified();


       QStringList currentMPUVersionStrlist;
       currentMPUVersionStrlist=iMPUVersionStr.split(".");
       if(currentMPUVersionStrlist[0]!="V1")
       {
           MPUVersion=2;
       }
       else if(currentMPUVersionStrlist[0]=="V1")
           MPUVersion=1;


       if(!bHaveGetVersion)
       {
           bHaveGetVersion = true;
       }

    }
    else if(message.id == ID_ACCESS)
    {

       QByteArray data = message.data;

       BYTE Type=data[13];

       if(Type==3)
       {
           WORD iTimeOut=MAKEWORD(data[13+1],data[13+2]);

//           qDebug()<<"ID_ACCESS  Time Base BACK"<<QString::number(iTimeOut);

           accessTimeRemain=iTimeOut;

           if(!bGetAcessInfoFirstTime)
               bGetAcessInfoFirstTime=true;

           return;
       }

    }
    else if(message.id == ID_GETHARDWAREINFO)
    {
        QByteArray data = message.data;
        //串口端口配置
        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        WORD tmpWord = 0;
        float tmpFloatWord = 0;
        bool ok=false;


        tmpWord = MAKEWORD(data[23],data[24]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord);

            tmpFloatWord = tmpshortWord * 0.01;
        }

//        qDebug()<<tmpFloatWord;

        if("0"!=QString::number(tmpFloatWord))
        {
            SupperCapacitorList[0]=QString::number(tmpFloatWord);
            if(SupperCapacitorList[0]!=SupperCapacitorListPre[0])
            {
                ok=true;
            }
        }

        SupperCapacitorListPre[0]=SupperCapacitorList[0];

        tmpWord = MAKEWORD(data[25],data[26]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord) ;

            tmpFloatWord = tmpshortWord* 0.01;
        }
        if("0"!=QString::number(tmpFloatWord))
        {
            SupperCapacitorList[1]=QString::number(tmpFloatWord);

            if(SupperCapacitorList[1]!=SupperCapacitorListPre[1])
            {
                ok=true;
            }
        }


//        qDebug()<<tmpFloatWord;


        SupperCapacitorListPre[1]=SupperCapacitorList[1];

        tmpWord = MAKEWORD(data[27],data[28]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord);

            tmpFloatWord = tmpshortWord * 0.01;
        }
        if("0"!=QString::number(tmpFloatWord))
        {
            SupperCapacitorList[2]=QString::number(tmpFloatWord);

            if(SupperCapacitorList[2]!=SupperCapacitorListPre[2])
            {
                ok=true;
            }
        }

//        qDebug()<<tmpFloatWord;

        SupperCapacitorListPre[2]=SupperCapacitorList[2];

        tmpWord = MAKEWORD(data[29],data[30]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord);
            tmpFloatWord = tmpshortWord;
        }
        if("0"!=QString::number(tmpFloatWord))
        {
            SupperCapacitorList[3]=QString::number(tmpFloatWord);

            if(SupperCapacitorList[3]!=SupperCapacitorListPre[3])
            {
                ok=true;
            }
        }

        SupperCapacitorListPre[3]=SupperCapacitorList[3];

//        qDebug()<<tmpFloatWord;


        tmpWord = MAKEWORD(data[31],data[32]);
        if(0xffff == tmpWord)
            tmpFloatWord = -1;
        else
        {
            short tmpshortWord=((short)tmpWord);

            tmpFloatWord = tmpshortWord;
        }
        if("0"!=QString::number(tmpFloatWord))
        {
            SupperCapacitorList[4]=QString::number(tmpFloatWord);

            if(SupperCapacitorList[4]!=SupperCapacitorListPre[4])
            {
                ok=true;
            }
        }

        SupperCapacitorListPre[4]=SupperCapacitorList[4];

//qDebug()<<tmpFloatWord;


        tmpWord = MAKEWORD(data[33],data[34]);

        if("0"!=QString::number(tmpWord))
        {
            if(tmpWord>100)
                tmpWord=100;


            SupperCapacitorList[5]=QString::number(tmpWord);

            if(SupperCapacitorList[5]!=SupperCapacitorListPre[5])
            {
                ok=true;
            }
        }

//qDebug()<<tmpFloatWord;
        SupperCapacitorListPre[5]=SupperCapacitorList[5];


        if(ok)
            SupperCapatitorNextTime=60;

    }
}
void  KeyviaTimeBase::timeDoneWatchDog()
{

    if(disableWatchDog)
    {

        if(!hasDisableWDOG)
        {
            timeWhenDisableWDog=45;
            hasDisableWDOG=true;
        }


        QString str=tr("Switch Partition:")+QString::number(timeWhenDisableWDog--)+"s";

        timeWhenDisableWDog--;

        urgentMessageList.append(str);
        return;
    }

#ifdef Q_OS_LINUX
    QString chmod = QString(" sh  '/dev/watchdog'");
#ifdef USE_WATCHDOG
    system(chmod.toLocal8Bit());
#endif

#endif
}
void  KeyviaTimeBase::timeDoneUsersPassword()
{
    if(bHaveGetUsersPassword)
    {
        return;
    }
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCOMMADDRESS;
        message.data[0] = 4;
        emit sendGetUsersPasswordMessage(message);
    }
}
void  KeyviaTimeBase::timeDoneLoadDarFiles()
{
    if(bHaveGetVersion )
    {
        if(iTryTimesGetVersion <= 20)
        {
            //比较
        }
    }
    else
    {
        if(iTryTimesGetVersion > 20)
        {
            //比较
        }
    }
}
void  KeyviaTimeBase::timeDoneSetNetConfig()
{
    if(bHaveSetNetConfig)
    {
        return;
    }

    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_NETCONFIG;
        message.reserve1=0;
        emit sendSetNetConfigMessage(message);
    }



}

void  KeyviaTimeBase::timeDoneRefreshAccess()
{
    if (isConnectedToService ==true)
    {

        if(!bReadyRemoteAccess)
            return;

//        if((!bGetAcessInfoFirstTime)||(accessTimeRemain>5))
        {

        TRXMessage message;
        message.type = 0;
        message.id = ID_ACCESS;
        message.data[0]=0x03;


        emit sendSetUsersPasswordMessage(message);


        }
    }

}

void  KeyviaTimeBase::timeDoneGetLocalRemote()
{

    if(bHaveGetLocalRemote)
    {
        return;
    }
    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
//        message.id = ID_GETREMOTELOCAL;

        message.id = ID_NETCONFIG;
        message.reserve1=0;

        emit sendSetNetConfigMessage(message);
    }
}
void  KeyviaTimeBase::timeDoneGetLocalRemoteControlMode()
{

    if(bHaveGetControlModeLocalRemote)
        return;

    if(isConnectedToService)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETREMOTELOCALCONTROLMODE;
        message.data[0] = 0x09;
        emit sendGetRemoteLocalControlMode(message);
    }


}
void  KeyviaTimeBase::GetLocalRemoteControlMode()
{

    if (isConnectedToService)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETREMOTELOCALCONTROLMODE;
        message.data[0] = 0x09;
        emit sendGetRemoteLocalControlMode(message);
    }
}

void  KeyviaTimeBase::timeDoneRebootDeviceCold()
{
    KeyviaDebug() << "timeDoneRebootDeviceCold()";
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;

    message.data[0] = 1;
    emit sendTimeBaseMessage(message);
}
void  KeyviaTimeBase::timeDoneRebootDeviceHot()
{
    KeyviaDebug() << "timeDoneRebootDeviceHot()";
    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;

    message.data[0] = 0;
    emit sendTimeBaseMessage(message);
}


