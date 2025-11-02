#include "hmilog.h"


CHmiLogObject::CHmiLogObject(QObject *parent)
{
    (void) parent;
    iSendTimeOut=0;
    test=0;
    HMILogFileInfoListRefresh.resize(0);
    listlength=0;
    refreshHMILog=true;
    bSendToRecovery=false;
    u32TimerCount=0;

    bOnTimerTask=false;

    QDBusConnection::sessionBus().connect(QString(), QString("/hmilog"), "com.hmilog.run", "HMIlogReturn", this, SLOT(HMIlogReturn(QByteArray)));

    connect(((MainWindow*)(pKeyviaMainWindow)),SIGNAL(skipDownLoadFile()),this, SLOT(SendSkipFileMessageToRecovery()));

    connect(((MainWindow*)(pKeyviaMainWindow)),SIGNAL(skipDownLoadFile(bool)),this, SLOT(SendSkipFileMessageToRecovery(bool)));


    GetSkipFileMessageToRecovery();

    QTimer *sendMessageByListTimer=new QTimer(this);
    connect(sendMessageByListTimer,SIGNAL(timeout()),this,SLOT(sendMessageByList()));
    sendMessageByListTimer->start(2000);

}

void CHmiLogObject::HMIlogReturn(QByteArray str)
{

    if(str.length()<sizeof(HMILogMessage))
    {
        qDebug()<<"HMI Message length error A";
        return;
    }

    HMILogMessage Message;
    memset(&Message,0,sizeof(HMILogMessage));
    memcpy(&Message,str.data(),sizeof(HMILogMessage));

    listlength = MAKEDWORD(MAKEWORD(Message.title[0],Message.title[1]), MAKEWORD(Message.title[2],Message.title[3]));


    //qDebug()<<"HMI Message length error c"<<Message.type<<Message.result<<listlength*sizeof(HMILogFileInfo)+listlength*sizeof(HMILogMessage)+sizeof(HMILogMessage)<<str.length();

    if(str.length()!=(listlength*sizeof(HMILogFileInfo)+listlength*sizeof(HMILogMessage)+sizeof(HMILogMessage)))
    {
        qDebug()<<"HMI Message length error B";
        return;
    }

    if(Message.type==HMILOG_ACK)
    {
//        qDebug()<<"0";
    }
    else if(Message.type==HMILOG_READLOG)
    {
//        qDebug()<<"1";
    }
    else if(Message.type==HMILOG_APENDLOG)
    {
//        qDebug()<<"2";
    }
    else if(Message.type==HMILOG_READLOGLIST)
    {

        if(Message.result==HMILOG_LOGOK)
        {
            listlength = MAKEDWORD(MAKEWORD(Message.title[0],Message.title[1]), MAKEWORD(Message.title[2],Message.title[3]));

            HMILogFileInfoListRaw.resize(listlength*sizeof(HMILogFileInfo));
            if(str.size()>=(int)(sizeof(HMILogMessage)+HMILogFileInfoListRaw.size()))
               memcpy(HMILogFileInfoListRaw.data(),str.data()+sizeof(HMILogMessage),HMILogFileInfoListRaw.size());

            HMILogFileInfoBodyRaw.resize(listlength*sizeof(HMILogMessage));
            if(str.size()>=(int)(sizeof(HMILogMessage)+HMILogFileInfoListRaw.size()+HMILogFileInfoBodyRaw.size()))
               memcpy(HMILogFileInfoBodyRaw.data(),str.data()+sizeof(HMILogMessage)+HMILogFileInfoListRaw.size(),HMILogFileInfoBodyRaw.size());

            //qDebug()<<"listlength"<<listlength;

            HMILogMutex.lock();

            HMILogFileInfoList.clear();
            HMILogFileMessageList.clear();

            for(int i=0;i<listlength;i++)
            {
                HMILogFileInfo info;
                memcpy(&info,HMILogFileInfoListRaw.data()+i*sizeof(HMILogFileInfo),sizeof(HMILogFileInfo));
                HMILogFileInfoList.append(info);


                HMILogMessage body;
                memset(&body,0,sizeof(HMILogMessage));

                memcpy(&body,HMILogFileInfoBodyRaw.data()+i*sizeof(HMILogMessage),sizeof(HMILogMessage));

                int count=((2240/sizeof(HMILogStruct)<body.count)?(2240/sizeof(HMILogStruct)):body.count);

                if(count>0)
                {

                    HMILogStruct pHMILog;
                    memset(&pHMILog,0,sizeof(HMILogStruct));
                    memcpy(&pHMILog,body.title,sizeof(HMILogStruct));

                    sendCurrentIndex(pHMILog.objType,pHMILog.index);
                    QString tmp=getLogTranslate(pHMILog.objType,pHMILog.index);
                    sendCurrentIndex(0,0);

                    memcpy(body.title,tmp.toUtf8().data(),tmp.toUtf8().size());

                    QString log;


                    sendCurrentIndex(LOG_TYPE_LOCAL,3);
                    log.append(getLogTranslate(LOG_TYPE_LOCAL,3));   //time
                    sendCurrentIndex(0,0);
                    log.append(":");

                    QDateTime dateTime;
                    dateTime.setMSecsSinceEpoch(body.Time);

                    if(body.Time!=0)
                     log.append(dateTime.date().toString("yyyy-MM-dd") + dateTime.time().toString(" hh:mm:ss"));
                    else
                    {
                     sendCurrentIndex(LOG_TYPE_LOCAL,17);
                     log.append(getLogTranslate(LOG_TYPE_LOCAL,17));
                     sendCurrentIndex(0,0);
                    }

                    log.append("\n");


                    for(int i=0;i<count;i++)
                    {
                        log.append("("+QString::number(i+1)+") ");
                        memset(&pHMILog,0,sizeof(HMILogStruct));
                        memcpy(&pHMILog,body.details+i*sizeof(HMILogStruct),sizeof(HMILogStruct));


                        sendCurrentIndex(pHMILog.objType,pHMILog.index);
                        log.append(getLogTranslate(pHMILog.objType,pHMILog.index));
                        sendCurrentIndex(0,0);

                        if(pHMILog.value1>0)
                        {
                            log.append(" ");
                            sendCurrentIndex(LOG_TYPE_LOCAL,pHMILog.value1);
                            log.append(getLogTranslate(LOG_TYPE_LOCAL,pHMILog.value1));
                            sendCurrentIndex(0,0);
                        }
                        QByteArray str(pHMILog.value2);

                        if(str!="")
                        {
                            log.append(" ");
                            log.append(str);
                        }
                        if(pHMILog.value3>0)
                        {
                            log.append("");
                            sendCurrentIndex(LOG_TYPE_LOCAL,pHMILog.value3);
                            log.append(getLogTranslate(LOG_TYPE_LOCAL,pHMILog.value3));
                            sendCurrentIndex(0,0);
                        }

                        log.append("\n");
                    }

                    memset(body.details,0,2240);
                    memcpy(body.details,log.toUtf8().data(),log.toUtf8().size());
                }
                HMILogFileMessageList.append(body);
            }

            HMILogMutex.unlock();

            bHMILogFileInfoListRefresh=true;


            refreshHMILog=false;

        }
        else if(Message.result==HMILOG_LOGLISTNOCHANGE)
        {

            //qDebug()<<"HMILOG_LOGLISTNOCHANGE"<<listlength;
        }
        else
        {

        }
    }
    else if(Message.type==HMILOG_SEQ)
    {

    }
    else if(Message.type==HMILOG_GETSKIPFILE)
    {
       // qDebug()<<"HMILOG_GETSKIPFILE"<<Message.result;

        bGetStatusFromRecovery=true;

        if(Message.result==2)
        {
           ((MainWindow *)pKeyviaMainWindow)->SynchronizingMessage->hide();

            bStartGetNamedefine=true;
            moduleobject->DeviceNameList.loadlocal=true;

            bStartGetParaConf=true;

            bStartGetRelayDisp=true;

            bStartGetDBLang=true;

            bHaveDownLoadDar=true;
        }
    }



    bSendToRecovery=false;

    if(MessageList.length()>0)
    {

        if(MessageList.at(0).id==iSendId)
        {
            MessageList.removeFirst();
        }
    }

    if(MessageList.length()!=0)
        sendMessageToRecovery();


}

void CHmiLogObject::sendMessageByList()
{

    if(bOnTimerTask)
        return;

    bOnTimerTask=true;


    readLogList();


    SwitchToRecovery();

    u32TimerCount++;


    if(MessageList.length()==0)
    {
        bOnTimerTask=false;
        return;
    }



    if(bSendToRecovery)
    {
        if(iSendTimeOut>2)
        {
            iSendTimeOut=0;
            bSendToRecovery=false;
        }
        else
        {
            if(iSendId==MessageList.at(0).id)
            {
                   iSendTimeOut++;
            }
            else
            {
                iSendTimeOut=0;
            }
        }
    }
    else
    {
        sendMessageToRecovery();
    }

    bOnTimerTask=false;

}

void CHmiLogObject::readHMIlog(int index)
{
    creatReadHMILogMessage(index);
}

void CHmiLogObject::apendHMIlog(int level,QString logStr,QString details)
{
    creatApendHMILogMessage(level,logStr,details);
}

void CHmiLogObject::apendHMIlog(int level,int count,QByteArray logStr,QByteArray details)
{
    creatApendHMILogMessage(level,count,logStr,details);
}


void CHmiLogObject::creatApendHMILogMessage(int level,QString logStr,QString details)
{
    HMILogMessage Message;
    memset(&Message,0,sizeof(HMILogMessage));
    Message.level=level;
    Message.id=0;
    Message.type=HMILOG_APENDLOG;

    if(bSysTimeFirstReady)
    {
        if(bTimeBeyond2037)
           Message.Time=QDateTime::currentDateTime().addYears(65).toMSecsSinceEpoch();
        else
           Message.Time=QDateTime::currentDateTime().toMSecsSinceEpoch();
    }
    else
      Message.Time=0;


    memcpy(Message.title,logStr.toUtf8().data(),logStr.toUtf8().size());
    memcpy(Message.details,details.toUtf8().data(),details.toUtf8().size());
    Message.id=(rand()%253+2);
    MessageList.append(Message);
    sendMessageToRecovery();
}


void CHmiLogObject::creatApendHMILogMessage(int level,int count,QByteArray logStr,QByteArray details)
{

    if(count==0)
        return;

    if(details.size()<2240)
    {

        HMILogMessage Message;
        memset(&Message,0,sizeof(HMILogMessage));
        Message.level=level;
        Message.id=0;
        Message.type=HMILOG_APENDLOG;
        Message.count=count;

        if(bSysTimeFirstReady)
        {
            if(bTimeBeyond2037)
               Message.Time=QDateTime::currentDateTime().addYears(65).toMSecsSinceEpoch();
            else
               Message.Time=QDateTime::currentDateTime().toMSecsSinceEpoch();
        }
        else
            Message.Time=0;

        memcpy(Message.title,logStr.data(),logStr.size());
        memcpy(Message.details,details.data(),details.size());
        Message.id=(rand()%253+2);
        MessageList.append(Message);
        sendMessageToRecovery();
    }
    else if(details.size()<4480)
    {
        HMILogMessage Message;
        memset(&Message,0,sizeof(HMILogMessage));
        Message.level=level;
        Message.id=0;
        Message.type=HMILOG_APENDLOG;

        Message.count=sizeof(HMILogMessage)/sizeof(HMILogStruct);

        if(bSysTimeFirstReady)
        {
            if(bTimeBeyond2037)
               Message.Time=QDateTime::currentDateTime().addYears(65).toMSecsSinceEpoch();
            else
               Message.Time=QDateTime::currentDateTime().toMSecsSinceEpoch();
        }
        else
            Message.Time=0;

        memcpy(Message.title,logStr.data(),logStr.size());

        memcpy(Message.details,details.data(),Message.count*sizeof(HMILogStruct));
        Message.id=(rand()%253+2);
        MessageList.append(Message);
        sendMessageToRecovery();


        memset(&Message,0,sizeof(HMILogMessage));
        Message.level=level;
        Message.id=0;
        Message.type=HMILOG_APENDLOG;
        Message.count=count-sizeof(HMILogMessage)/sizeof(HMILogStruct);

        if(bSysTimeFirstReady)
        {
            if(bTimeBeyond2037)
               Message.Time=QDateTime::currentDateTime().addYears(65).toMSecsSinceEpoch();
            else
               Message.Time=QDateTime::currentDateTime().toMSecsSinceEpoch();
        }
        else
            Message.Time=0;

        memcpy(Message.title,logStr.data(),logStr.size());
        memcpy(Message.details,details.data()+(sizeof(HMILogMessage)/sizeof(HMILogStruct))*sizeof(HMILogStruct),details.size()-(sizeof(HMILogMessage)/sizeof(HMILogStruct))*sizeof(HMILogStruct));
        Message.id=(rand()%253+2);
        MessageList.append(Message);
        sendMessageToRecovery();
    }
    else
    {
        NoteBox(QString(""),tr("HMI Log is Over Limit"),(MainWindow *)pKeyviaMainWindow,QMessageBox::Information);
    }
}

void CHmiLogObject::creatReadHMILogMessage(int index)
{
    HMILogMessage Message;
    memset(&Message,0,sizeof(HMILogMessage));
    Message.type=HMILOG_READLOG;


    WORD A=LOWORD(index);
    WORD B=HIWORD(index);

    Message.title[0]=LOBYTE(A);
    Message.title[1]=HIBYTE(A);
    Message.title[2]=LOBYTE(B);
    Message.title[3]=HIBYTE(B);

    Message.id=(rand()%253+2);
    MessageList.append(Message);
    sendMessageToRecovery();

}

void CHmiLogObject::SwitchToRecovery()
{

    if(bSwitchToRecovery)
    {
        bSwitchToRecovery=false;
        HMILogMessage Message;
        memset(&Message,0,sizeof(HMILogMessage));
        Message.type=HMILOG_RECOVERY;
        Message.id=(rand()%253+2);
        MessageList.append(Message);
        sendMessageToRecovery();
    }

}

void CHmiLogObject::SendSkipFileMessageToRecovery()
{
    //qDebug()<<"SendSkipFileMessageToRecovery 1";

    HMILogMessage Message;
    memset(&Message,0,sizeof(HMILogMessage));
    Message.type=HMILOG_SKIPFILE;
    Message.id=(rand()%253+2);
    Message.result=2;
    MessageList.append(Message);
    sendMessageToRecovery();
}

void CHmiLogObject::SendSkipFileMessageToRecovery(bool reset)
{
    //qDebug()<<"SendSkipFileMessageToRecovery 2";
    HMILogMessage Message;
    memset(&Message,0,sizeof(HMILogMessage));
    Message.type=HMILOG_SKIPFILE;
    Message.id=(rand()%253+2);
    Message.result=reset;
    MessageList.append(Message);
    sendMessageToRecovery();
}

void CHmiLogObject::GetSkipFileMessageToRecovery()
{
    HMILogMessage Message;
    memset(&Message,0,sizeof(HMILogMessage));
    Message.type=HMILOG_GETSKIPFILE;
    Message.id=(rand()%253+2);
    MessageList.append(Message);
    sendMessageToRecovery();
}



void CHmiLogObject::sendMessageToRecovery()
{


    if(bSendToRecovery)
        return;


    if(MessageList.length()>0)
    {

        bSendToRecovery=true;

        QDBusMessage mess =QDBusMessage::createSignal("/hmilog","com.hmilog.run","HMIlog");
        QByteArray tmp;
        tmp.resize(sizeof(HMILogMessage));


        iSendId=MessageList.at(0).id;

     //   qDebug()<<"sendMessageToRecovery"<<iSendId;

        memcpy(tmp.data(),&MessageList.at(0),sizeof(HMILogMessage));
        mess<<tmp;
        QDBusConnection::sessionBus().send(mess);
    }
}


void CHmiLogObject::readLogList()
{
    HMILogMessage Message;
    memset(&Message,0,sizeof(HMILogMessage));
    Message.level=1;

    if(refreshHMILog)
    {
        Message.type=HMILOG_READLOGLISTFORCE;
        refreshHMILog=false;

    }
    else
    {
        Message.type=HMILOG_READLOGLIST;
    }

    Message.id=(rand()%253+2);
    MessageList.append(Message);
    sendMessageToRecovery();
}
void CHmiLogObject::insertLogTranslateList(int index,QString str)
{
    HMILogTranslateStruct tmp;
    memset(&tmp,0,sizeof(HMILogTranslateStruct));

    tmp.index=index;
    QString translate=str;
    memcpy(tmp.translate,translate.toUtf8().data(),128<translate.toUtf8().size()?128:translate.toUtf8().size());
    sLogTranslateList.append(tmp);
}

void CHmiLogObject::intLogTranslateList()
{
    sLogTranslateList.clear();

    HMILogTranslateStruct tmp;
    memset(&tmp,0,sizeof(HMILogTranslateStruct));


    insertLogTranslateList(0,"");  //MainWindow
    insertLogTranslateList(1,tr("APP Start"));  //MainWindow
    insertLogTranslateList(2,tr("The Main APP Start")); //MainWindow
    insertLogTranslateList(3,tr("Time"));//MainWindow
    insertLogTranslateList(4,tr("Backup File To USB"));//KeyviaDisturbanceWidget
    insertLogTranslateList(5,tr("File"));//KeyviaDisturbanceWidget
    insertLogTranslateList(6,tr("DownLoad File"));//CTransimitFile
    insertLogTranslateList(7,tr("Transimit File Finished From USB"));//KeyviaDisturbanceWidget
    insertLogTranslateList(8,tr("Transimit File Finished From MPU"));//KeyviaDisturbanceWidget
    insertLogTranslateList(9,tr("Skip DownLoad File"));//KeyviaDisturbanceWidget
    insertLogTranslateList(10,tr("Backup"));//KeyviaUpdataAndBackupWidget

    insertLogTranslateList(11,tr("Backup hmibackup.tar.gz to USB"));//KeyviaUpdataAndBackupWidget
    insertLogTranslateList(12,tr("Backup hmilog.tar.gz to USB"));//KeyviaUpdataAndBackupWidget
    insertLogTranslateList(13,tr("Update MPU"));//KeyviaUpdataAndBackupWidget
    insertLogTranslateList(14,tr("Folder"));//KeyviaDisturbanceWidget
    insertLogTranslateList(15,tr("Update HMI"));//KeyviaUpdataAndBackupWidget
    insertLogTranslateList(16,tr(" to USB"));//KeyviaUpdataAndBackupWidget
    insertLogTranslateList(17,tr("NULL"));//CHmiLogObject
    insertLogTranslateList(18,tr("AI Range Save"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(19,tr("AI Manual Calibration Save"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(20,tr("AI 1"));//KeyviaAnalogInput2Widget

    insertLogTranslateList(21,tr("AI 2"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(22,tr("AI 3"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(23,tr("AI 4"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(24,tr("AI 5"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(25,tr("AI 6"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(26,tr("AI 7"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(27,tr("AI 8"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(28,tr("AI 9"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(29,tr("AI 10"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(30,tr("AI 11"));//KeyviaAnalogInput2Widget

    insertLogTranslateList(31,tr("Object"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(32,tr("Zero Drift"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(33,tr("Max. Range"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(34,tr("Select AI"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(35,tr("AI Auto Calibration Save"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(36,tr("Source Input"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(37,tr("AI Map Save"));//KeyviaAnalogInput2Widget
    insertLogTranslateList(38,tr("AO Channel Range Save Save"));//KeyviaAnalogOutput2Widget
    insertLogTranslateList(39,tr("AO Calibration Save"));//KeyviaAnalogOutput2Widget
    insertLogTranslateList(40,tr("AO 1"));//KeyviaAnalogOutput2Widget

    insertLogTranslateList(41,tr("AO 2"));//KeyviaAnalogOutput2Widget
    insertLogTranslateList(42,tr("ETH Addr. Save"));//KeyviaCommunicationWidget
    insertLogTranslateList(43,tr("ETH CFG Save"));//KeyviaCommunicationWidget
    insertLogTranslateList(44,tr("Server"));//KeyviaCommunicationWidget
    insertLogTranslateList(45,tr("Client"));//KeyviaCommunicationWidget
    insertLogTranslateList(46,tr("Modbus Map Save"));//KeyviaCommunicationWidget
    insertLogTranslateList(47,tr("Mode 1"));//KeyviaCommunicationWidget
    insertLogTranslateList(48,tr("Mode 2"));//KeyviaCommunicationWidget
    insertLogTranslateList(49,tr("Mode 3"));//KeyviaCommunicationWidget
    insertLogTranslateList(50,tr("Device Address Save"));//KeyviaCommunicationWidget

    insertLogTranslateList(51,tr("Serial Save"));//KeyviaCommunicationWidget
    insertLogTranslateList(52,tr("None"));//KeyviaCommunicationWidget
    insertLogTranslateList(53,tr("Even"));//KeyviaCommunicationWidget
    insertLogTranslateList(54,tr("Odd"));//KeyviaCommunicationWidget
    insertLogTranslateList(55,tr("Unicast"));//KeyviaCommunicationWidget
    insertLogTranslateList(56,tr("Multicast"));//KeyviaCommunicationWidget
    insertLogTranslateList(57,tr("Broadcast"));//KeyviaCommunicationWidget
    insertLogTranslateList(58,tr("Any Mode"));//KeyviaCommunicationWidget
    insertLogTranslateList(59,tr("SNTP Save"));//KeyviaCommunicationWidget
    insertLogTranslateList(60,tr("Digital Input Save"));//KeyviaConfigurationWidget

    insertLogTranslateList(61,tr("Remote Control Save"));//KeyviaConfigurationWidget
    insertLogTranslateList(62,tr("AutoReset"));//KeyviaConfigurationWidget
    insertLogTranslateList(63,tr("Holding"));//KeyviaConfigurationWidget
    insertLogTranslateList(64,tr("L/R Control Save"));//KeyviaConfigurationWidget
    insertLogTranslateList(65,tr("Digital input"));//KeyviaConfigurationWidget
    insertLogTranslateList(66,tr("Software switch on mimic"));//KeyviaConfigurationWidget
    insertLogTranslateList(67,tr("Language Save"));//KeyviaLanguage2Widget
    insertLogTranslateList(68,tr("Language Change To"));//KeyviaLanguage2Widget
    insertLogTranslateList(69,tr("Password Save"));//KeyviaPasswordWidget

    insertLogTranslateList(70,tr("Dynamic Code right,Password setting"));//KeyviaPasswordWidget
    insertLogTranslateList(71,tr("Advanced user"));//KeyviaPasswordWidget
    insertLogTranslateList(72,tr("Administrator"));//KeyviaPasswordWidget
    insertLogTranslateList(73,tr("Send Password Message To MPU"));//KeyviaPasswordWidget
    insertLogTranslateList(74,tr("Old Password wrong"));//KeyviaPasswordWidget
    insertLogTranslateList(75,tr("Digital Output Test"));//KeyviaTestWidget
    insertLogTranslateList(76,tr("Report Trigger Test"));//KeyviaTestWidget
    insertLogTranslateList(77,tr("Action"));//KeyviaTestWidget
    insertLogTranslateList(78,tr("Alarm"));//KeyviaTestWidget
    insertLogTranslateList(79,tr("Disturbance Test"));//KeyviaTestWidget
    insertLogTranslateList(80,tr("Hot Restart"));//KeyviaTestWidget

    insertLogTranslateList(81,tr("Cold Restart"));//KeyviaTestWidget
    insertLogTranslateList(82,tr("Recovery Factory"));//KeyviaTestWidget
    insertLogTranslateList(83,tr("Reboot HMI"));//KeyviaTestWidget
    insertLogTranslateList(84,tr("Restart HMI APP"));//KeyviaTestWidget
    insertLogTranslateList(85,tr("Time Save"));//KeyviaTestWidget
    insertLogTranslateList(86,tr("Auto Active Summer Time"));//KeyviaTestWidget
    insertLogTranslateList(87,tr("Energy Save"));//KeyviaMeasurement2Widget
    insertLogTranslateList(88,tr("General Set Save"));//KeyviaSettings3Widget
    insertLogTranslateList(89,tr("Setting Save"));//KeyviaSettings3Widget
    insertLogTranslateList(90,tr("Mimic Para Save"));//KeyviaNoteBox2

    insertLogTranslateList(91,tr("DI ON/OFF"));//KeyviaNoteBox2
    insertLogTranslateList(92,tr("DO ON/OFF"));//KeyviaNoteBox2
    insertLogTranslateList(93,tr("Name"));//KeyviaNoteBox2
    insertLogTranslateList(94,tr("Color:On "));//KeyviaNoteBox2
    insertLogTranslateList(95,tr("Color:Off "));//KeyviaNoteBox2
    insertLogTranslateList(96,tr("Color:Err "));//KeyviaNoteBox2
    insertLogTranslateList(97,tr("Change Mimic Save"));//KeyviaMainWiringWidget
    insertLogTranslateList(98,tr("Make"));//KeyviaMainWiringWidget
    insertLogTranslateList(99,tr("In Use"));//KeyviaMainWiringWidget

    insertLogTranslateList(100,tr("Group Copy"));//KeyviaSettingCopyFrame
    insertLogTranslateList(101,tr("Active Group Save"));//KeyviaSettingCopyFrame
    insertLogTranslateList(102,tr("Active Group:"));//KeyviaSettingCopyFrame
    insertLogTranslateList(103,tr("Switch Be Clicked"));//mainwirieframwidget
    insertLogTranslateList(104,tr("Set the Disconnector:OPEN"));//mainwirieframwidget
    insertLogTranslateList(105,tr("Set the Disconnector:CLOSE"));//mainwirieframwidget
    insertLogTranslateList(106,tr("Set the Break:OPEN"));//mainwirieframwidget
    insertLogTranslateList(107,tr("Set the Break:CLOSE"));//mainwirieframwidget
    insertLogTranslateList(108,tr("Key I Clicked"));//mainwirieframwidget
    insertLogTranslateList(109,tr("Set the Break:CLOSE"));//mainwirieframwidget
    insertLogTranslateList(110,tr("Set the Disconnector:CLOSE"));//mainwirieframwidget

    insertLogTranslateList(111,tr("Key O Clicked"));//mainwirieframwidget
    insertLogTranslateList(112,tr("Key F1 Clicked"));//mainwirieframwidget
    insertLogTranslateList(113,tr("Key F2 Clicked"));//mainwirieframwidget
    insertLogTranslateList(114,tr("Key F3 Clicked"));//mainwirieframwidget
    insertLogTranslateList(115,tr("Key F4 Clicked"));//mainwirieframwidget

    insertLogTranslateList(116,tr("Switch Local/Remote"));//mainwirieframwidget
    insertLogTranslateList(117,tr("Switch To Local"));//mainwirieframwidget
    insertLogTranslateList(118,tr("Switch To Remote"));//mainwirieframwidget
    insertLogTranslateList(119,tr("Type:CB"));//mainwirieframwidget
    insertLogTranslateList(120,tr("Type:CB"));//mainwirieframwidget
    insertLogTranslateList(121,tr("Type:CB-Truck"));//mainwirieframwidget
    insertLogTranslateList(122,tr("Type:Disconnector"));//mainwirieframwidget
    insertLogTranslateList(123,tr("Type:HVL"));//mainwirieframwidget
    insertLogTranslateList(124,tr("Type:Rectifier"));//mainwirieframwidget
    insertLogTranslateList(125,tr("Type:Custom"));//mainwirieframwidget


    insertLogTranslateList(126,"TCP");
    insertLogTranslateList(127,"GOOSE");

    insertLogTranslateList(128,tr("Device")+"1");
    insertLogTranslateList(129,tr("Device")+"2");
    insertLogTranslateList(130,tr("Device")+"3");
    insertLogTranslateList(131,tr("Device")+"4");
    insertLogTranslateList(132,tr("Device")+"5");

    insertLogTranslateList(133,tr("Invalid"));
    insertLogTranslateList(134,tr("Valid"));

    insertLogTranslateList(135,tr("Net")+"1");
    insertLogTranslateList(136,tr("Net")+"2");
    insertLogTranslateList(137,tr("Net")+"3");

    insertLogTranslateList(138,tr("Fault Location Save"));//KeyviaCommunicationWidget



    insertLogTranslateList(138,tr("OAM Save"));//KeyviaCommunicationWidget
    insertLogTranslateList(139,tr("OAM Enable"));//KeyviaCommunicationWidget
    insertLogTranslateList(140,tr("OAM Disable"));//KeyviaCommunicationWidget


//    insertLogTranslateList(888,tr("System Error"));//System error
    insertLogTranslateList(999,tr(":"));
    insertLogTranslateList(1000,tr("NULL"));
    insertLogTranslateList(1001,tr(".cfg"));
    insertLogTranslateList(1002,tr("Disable"));
    insertLogTranslateList(1003,tr("Enable"));
    insertLogTranslateList(1004,tr("No"));
    insertLogTranslateList(1005,tr("Yes"));
    insertLogTranslateList(1006,tr("Action"));
    insertLogTranslateList(1007,tr("Alarm"));
    insertLogTranslateList(1008,tr("OFF"));
    insertLogTranslateList(1009,tr("ON"));
    insertLogTranslateList(1010,tr(".dat"));
    insertLogTranslateList(1011,tr(".hdr"));
    insertLogTranslateList(1012,tr("Test"));

    refreshHMILog=true;

}


void CHmiLogObject::sendCurrentIndex(int type,int index)
{
    return;

    HMILogMessage Message;
    memset(&Message,0,sizeof(HMILogMessage));
    Message.type=HMILOG_SEQ;

    WORD A=LOWORD(type);
    WORD B=HIWORD(type);

    WORD C=LOWORD(index);
    WORD D=HIWORD(index);

    Message.title[0]=LOBYTE(A);
    Message.title[1]=HIBYTE(A);
    Message.title[2]=LOBYTE(B);
    Message.title[3]=HIBYTE(B);
    Message.title[4]=LOBYTE(C);
    Message.title[5]=HIBYTE(C);
    Message.title[6]=LOBYTE(D);
    Message.title[7]=HIBYTE(D);

    Message.id=(rand()%253+2);
    MessageList.append(Message);
    sendMessageToRecovery();
}

QString CHmiLogObject::getLogTranslate(int type,int index)
{

    if(index<0)
        return "Inf:"+QString::number(type)+" / "+"Database:"+QString::number(index);


    if(type==LOG_TYPE_LOCAL)//本地记录的翻译
    {
        for(int i=0;i<sLogTranslateList.length();i++)
        {
            if(sLogTranslateList.at(i).index==index)
            {
                QString sTranslate= QString::fromUtf8(sLogTranslateList.at(i).translate);

                return  sTranslate;
            }
        }
    }
    else if(type==LOG_DATABASE_GETRM)
    {
        bool ok = false;
        QString str="";
        if(moduleobject->m_TNameConfTable.wRMCount!=0)
        {
            str = moduleobject->GetRMName(index,&ok);
            return  str;
        }

        if(!ok)
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                if(g_dbTranslator.GetRMCount()>index)
                  str = QString::fromUtf8(g_dbTranslator.GetRMTr(index));
                return  str;
            }
            else
            {
                if(index<moduleobject->KF130_RMList.length())
                {
                    QByteArray arry;
                    arry.append(moduleobject->KF130_RMList.at(index).strCHName,MAX_NAME_LEN);
                    str = GetCorrectUnicode(QByteArray(arry));
                    return  str;
                }
            }
        }
    }
    else  if(type==LOG_DATABASE_GETBI)
    {
        bool ok = false;
        QString str="";
        if(moduleobject->m_TNameConfTable.wBICount!=0)
        {
            str = moduleobject->GetBIName(index,&ok);
            return  str;
        }

        if(!ok)
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                if(g_dbTranslator.GetBICount()>index)
                   str = QString::fromUtf8(g_dbTranslator.GetBITr(index));
                return  str;
            }
            else
            {
                if(index<moduleobject->KF130_BIList.length())
                {
                    QByteArray arry;
                    arry.append(moduleobject->KF130_BIList.at(index).strCHName,MAX_NAME_LEN);
                    str = GetCorrectUnicode(QByteArray(arry));
                    return  str;
                }

            }
        }
    }

    else  if(type==LOG_DATABASE_GETBO)
    {
        bool ok = false;
        QString str="";
        if(moduleobject->m_TNameConfTable.wBOCount!=0)
        {
            str = moduleobject->GetBOName(index,&ok);

        }

        if(!ok)
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                if(g_dbTranslator.GetBOCount()>index)
                   str = QString::fromUtf8(g_dbTranslator.GetBOTr(index));
                return  str;
            }
            else
            {
                if(index<moduleobject->KF130_BOList.length())
                {
                    QByteArray arry;
                    arry.append(moduleobject->KF130_BOList.at(index).strCHName,MAX_NAME_LEN);
                    str = GetCorrectUnicode(QByteArray(arry));
                    return  str;
                }

            }
        }

        return  str;
    }
    else  if(type==LOG_DATABASE_GETDBI)
    {
        if(moduleobject->m_TNameConfTable.wDBICount!=0)
        {
            bool ok = true;
            QString str = moduleobject->GetDBIName(index,&ok);
            if(ok == false)
            {
                str = "DPI "+QString::number(index+1);
                return  str;
            }
        }
    }
    else  if(type==LOG_DATABASE_GETSYSTEMSET)
    {
        if ((g_dbTranslator.m_bIsDBTransOk == true)&&(g_dbTranslator.GetSetCount()==moduleobject->m_T130_RelayDispTable.wSETCount))
        {
            if(g_dbTranslator.GetCFGCount()>index)
               return QString::fromUtf8(g_dbTranslator.GetCFGTr(index)).toUtf8();
        }
        else
        {
            if(moduleobject->KF130_configWordList.length()>index)
            {
              return  QByteArray(moduleobject->KF130_configWordList.at(index).strCHName);
            }
        }
    }

    else  if(type==LOG_DATABASE_GETTC)
    {
        bool ok = false;
        QString str="";
        if(moduleobject->m_TNameConfTable.wTCCount!=0)
        {
            str = moduleobject->GetTCName(index,&ok);
            return  str;
        }

        if(!ok)
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
            {
                if(g_dbTranslator.GetTCCount()>index)
                   str = QString::fromUtf8(g_dbTranslator.GetTCTr(index));
                return  str;
            }
            else
            {
                if(index<moduleobject->KF130_TCList.length())
                {
                    QByteArray arry;
                    arry.append(moduleobject->KF130_TCList.at(index).strCHName,MAX_NAME_LEN);
                    str = GetCorrectUnicode(QByteArray(arry));
                    return  str;
                }

            }
        }
    }
    else  if(type==LOG_DATABASE_AI_AIRANGE_TYPE)
    {
        if(index<strList_AI_AIRange_Type.length())
            return strList_AI_AIRange_Type.at(index);
    }

    else  if(type==LOG_DATABASE_AI_AIRANGE_POLARITY)
    {
        if(index<strList_AI_AIRange_Polarity.length())
            return strList_AI_AIRange_Polarity.at(index);
    }

    else  if(type==LOG_DATABASE_STRLIST_AO_CHANNELRANGE_POLARITY)
    {
        if(index<strList_AO_ChannelRange_Polarity.length())
            return strList_AO_ChannelRange_Polarity.at(index);
    }
    else  if(type==LOG_DATABASE_GETRETRBYORDER)
    {

        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            if(g_dbTranslator.GetReCount()>index)
            {
                return  QString::fromUtf8(g_dbTranslator.GetReTrByOrder(index)).toUtf8();
            }
        }

        if(moduleobject->KF130_REList.length()>index)
        {
            return  QByteArray(moduleobject->KF130_REList.at(index).strCHName);
        }

    }
    else  if(type==LOG_DATABASE_GETCI)
    {

        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            if(g_dbTranslator.GetCICount()>index)
               return   QString::fromUtf8(g_dbTranslator.GetCItr(index)).toUtf8();
        }
        else
        {
            if(moduleobject->KF130_CIList.length()>index)
            {
              return  QByteArray(moduleobject->KF130_CIList.at(index).strCHName);
            }
        }
    }

    else  if(type==LOG_DATABASE_GETCOMSET)
    {

        QString  str="";
        bool ok = false;
        if(moduleobject->m_TNameConfTable.wSystemSETCount!=0)
        {
            str = moduleobject->GetSystemSETName(index,&ok);

            if(ok == false)
            {
                if(moduleobject->KF130_publicSETList.length()>index)
                {
                  QByteArray byte;
                  byte.append(moduleobject->KF130_publicSETList.at(index).strCHName,MAX_NAME_LEN);
                  str = QString::fromLocal8Bit(byte);
                }
            }

            return str.toUtf8();
        }


    }

    else  if(type==LOG_DATABASE_GETSET)
    {
        if( (g_dbTranslator.m_bIsDBTransOk == true)&&(g_dbTranslator.GetSetCount()==moduleobject->m_T130_RelayDispTable.wSETCount))
        {
           if(g_dbTranslator.GetSetCount()>index)
               return QString::fromUtf8(g_dbTranslator.GetSetTr(index)).toUtf8();
        }
        else
        {
            if(moduleobject->KF130_SETList.length()>index)
            {
                 return  QByteArray(moduleobject->KF130_SETList.at(index).strCHName);
            }
        }
    }


    return "Inf:"+QString::number(type)+" / "+"Database:"+QString::number(index);
}


