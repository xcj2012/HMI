#include "keyviakey.h"

KeyviaKey::KeyviaKey()
{
    fd = -1;

    message.type = 0;
    message.id = ID_FUNKEY_PRESSDE;
    message.data[0] = 0x4;//拷贝定值区的操作码为3


    bKeyAdd_down = false;
    bKeyTab_down = false;
    bKeyStop_down = false;
    bKeyUp_down = false;
    preNumber=0;
    bDebounce=false;
    iRefreshTime=1000;

    timer_reboot = new QTimer(this);
    connect(timer_reboot, SIGNAL(timeout()), this, SLOT(timeDoneReboot()),Qt::DirectConnection);


/*
    timer_debounce=new QTimer;
    connect(timer_debounce, SIGNAL(timeout()), this, SLOT(timerDebounceSlot()));
    timer_debounce->start(100);
*/
    timer_reboot->start(1000);
    timer_reboot->stop();

    connect(this,SIGNAL(signalRefreshKeyTab_ADDState()),this,SLOT(slotRefreshKeyTab_ADDState()),Qt::DirectConnection);
    connect(this,SIGNAL(signalRefreshKeyTab_STOPState()),this,SLOT(slotRefreshKeyTab_STOPState()),Qt::DirectConnection);
    connect(this,SIGNAL(signalRefreshKeyTab_RETRUNState()),this,SLOT(slotRefreshKeyTab_RETURNState()),Qt::DirectConnection);

    connect(this,SIGNAL(sendMessageSignal(int)),this,SLOT(sendMessageSlot(int)),Qt::DirectConnection);

}
bool KeyviaKey::initDevice(QString device)
{
    if ((fd = open ("/dev/input/event0", O_RDONLY)) == -1)
    {
        KeyviaDebug() <<"open " << device << "faile!";

        return false;
    }

    return true;
}
void  KeyviaKey::waitForKey()
{

    QByteArray title;
    QByteArray log;

    while(1)
    {

        int rd = read(fd , &ev ,sizeof(ev));

        if(rd != sizeof(ev))
        {
            usleep(1);
            //continue;
        }

//        KeyviaDebug() << "ev.type:"<<QString::number(ev.type)
//                      << " ev->code"<<QString::number(ev.code)
//                      << "ev->value"<<QString::number(ev.value);


        if(bKeysTest == true)
        {
           emit sentKeyTestEvent(ev);
           continue;
        }

       if(ev.type == 1 && (ev.value == 0 || ev.value == 1))
//        if(ev.type == 1)
        {
            //emit sentKeyEvent(&ev);

            if(!bBackLightOff)
            {
                emit sentKeyEvent(ev);



            }

            switch(ev.code)
            {

            case KEY_OPEN:
            {
                //点亮屏幕
//                if(!bSKipRefreshLCDBackLightOffOnce)
                   bRefreshLCDBackLightOffTimer = true;
//                else
//                    bSKipRefreshLCDBackLightOffOnce=false;

            }

            case KEY_UP:
            {
                if(ev.value == 1 || ev.value == 2)
                    bKeyUp_down = true;
                else if(ev.value == 0)
                    bKeyUp_down = false;
                else
                    bKeyUp_down = false;

                emit signalRefreshKeyTab_RETRUNState();

            }
                break;
            case KEY_FRAMEBACK:
            {
                //点亮屏幕

//                if(!bSKipRefreshLCDBackLightOffOnce)
                   bRefreshLCDBackLightOffTimer = true;
//                else
//                    bSKipRefreshLCDBackLightOffOnce=false;


                emit signalBackspace();
            }
                break;

            case KEY_F1:
            {
                if((ev.value==1)&&(!bKeysTest))
                {
                    emit sendMessageSignal(0);
                    title.resize(0);
                    log.resize(0);
                    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+112,0,"",0));
                    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+112,0,"",0));
                    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
                }
            }
                break;

            case KEY_F2:
            {

                if((ev.value==1)&&(!bKeysTest))
                {
                    emit sendMessageSignal(1);
                    title.resize(0);
                    log.resize(0);
                    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+113,0,"",0));
                    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+113,0,"",0));
                    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
                }
            }
                break;
            case KEY_F3:
            {
                if((ev.value==1)&&(!bKeysTest))
                {
                    emit sendMessageSignal(2);
                    title.resize(0);
                    log.resize(0);
                    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+114,0,"",0));
                    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+114,0,"",0));
                    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
                }
            }
                break;
            case KEY_F4:
            {
                if((ev.value==1)&&(!bKeysTest))
                {
                    emit sendMessageSignal(3);
                    title.resize(0);
                    log.resize(0);
                    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+115,0,"",0));
                    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+115,0,"",0));
                    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
                }

            }
                break;

            case KEY_CHANNELUP:
                if(ev.value == 1 || ev.value == 2)
                    bKeyAdd_down = true;
                else if(ev.value == 0)
                    bKeyAdd_down = false;
                else
                    bKeyAdd_down = false;
                emit signalRefreshKeyTab_ADDState();

                break;


            case KEY_STOP:
                if(ev.value == 1 || ev.value == 2)
                    bKeyStop_down = true;
                else if(ev.value == 0)
                    bKeyStop_down = false;
                else
                    bKeyStop_down = false;
                emit signalRefreshKeyTab_STOPState();

                break;


            case KEY_TAB:

                if(ev.value == 1 || ev.value == 2)
                    bKeyTab_down = true;
                else if(ev.value == 0)
                    bKeyTab_down = false;
                else
                    bKeyTab_down = false;
                emit signalRefreshKeyTab_ADDState();
                emit signalRefreshKeyTab_STOPState();
                emit signalRefreshKeyTab_RETRUNState();

                break;
            default:
            {

            }

            }

        }
        //msleep(1);

        usleep(1);

    }
}
void  KeyviaKey::run()
{
    waitForKey();
}
void  KeyviaKey::slotRefreshKeyTab_ADDState()
{
        //KeyviaDebug() << "reboot reboot reboot reboot reboot reboot";
    if(bKeyAdd_down == true && bKeyTab_down == true)
    {
       // KeyviaDebug() << "bKeyAdd_down == true bKeyTab_down == true";
        emit signalRefreshRebootDeviceCold();
    }
    else if(bKeyAdd_down == false && bKeyTab_down == true)
    {
        //KeyviaDebug() << "bKeyAdd_down == false bKeyTab_down == true";
        emit signalStopRebootDeviceCold();
    }
    else if(bKeyAdd_down == true && bKeyTab_down == false)
    {
        //KeyviaDebug() << "bKeyAdd_down == true bKeyTab_down == false";
        emit signalStopRebootDeviceCold();
    }
    else if(bKeyAdd_down == false && bKeyTab_down == false)
    {
        //KeyviaDebug() << "bKeyAdd_down == false bKeyTab_down == false";
        emit signalStopRebootDeviceCold();
    }

}
void  KeyviaKey::slotRefreshKeyTab_STOPState()
{
        //KeyviaDebug() << "reboot reboot reboot reboot reboot reboot";
    if(bKeyStop_down == true && bKeyTab_down == true)
    {
       // KeyviaDebug() << "bKeyStop_down == true bKeyTab_down == true";
        emit signalRefreshRebootDeviceHot();
    }
    else if(bKeyStop_down == false && bKeyTab_down == true)
    {
        //KeyviaDebug() << "bKeyStop_down == false bKeyTab_down == true";
        emit signalStopRebootDeviceHot();
    }
    else if(bKeyStop_down == true && bKeyTab_down == false)
    {
        //KeyviaDebug() << "bKeyStop_down == true bKeyTab_down == false";
        emit signalStopRebootDeviceHot();
    }
    else if(bKeyStop_down == false && bKeyTab_down == false)
    {
        //KeyviaDebug() << "bKeyStop_down == false bKeyTab_down == false";
        emit signalStopRebootDeviceHot();
    }

}

void  KeyviaKey::slotRefreshKeyTab_RETURNState()
{
    if(bsavefiletousb)
        return;

    if(bKeyUp_down == true && bKeyTab_down == true)
    {
        //KeyviaDebug() << "bKeyStop_down == true bKeyTab_down == true";
       // emit signalRefreshRebootDeviceHot();
        emit saveScreenToUsbSignal(1);
    }
    else if(bKeyUp_down == false && bKeyTab_down == true)
    {
      //  KeyviaDebug() << "bKeyStop_down == false bKeyTab_down == true";
        //emit signalStopRebootDeviceHot();
    }
    else if(bKeyUp_down == true && bKeyTab_down == false)
    {
       // KeyviaDebug() << "bKeyStop_down == true bKeyTab_down == false";
       // emit signalStopRebootDeviceHot();
    }
    else if(bKeyUp_down == false && bKeyTab_down == false)
    {
       // KeyviaDebug() << "bKeyStop_down == false bKeyTab_down == false";
       // emit signalStopRebootDeviceHot();
    }

}
void  KeyviaKey::timeDoneReboot()
{
    KeyviaDebug() << "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<";
}
void  KeyviaKey::timerDebounceSlot()
{

}
void  KeyviaKey::sendMessageSlot(int number)
{

//    qDebug()<<"sendMessageSlot";
        preNumber=number;
        bDebounce=true;

        iRefreshTime=DEBOUNCETIME;

        message.data[1] = number;
        emit sendMessage(message);
}
