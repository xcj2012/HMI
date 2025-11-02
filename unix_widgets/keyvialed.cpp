#include "keyvialed.h"

//#include <stdint.h>
//#include <unistd.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include <getopt.h>
//#include <fcntl.h>
//#include <sys/ioctl.h>
//#include <linux/types.h>
#include <linux/spi/spidev.h>


//static const char *device = "/dev/spidev2.0";
static uint32_t mode;
static uint8_t bits = 16;
static uint32_t speed = 10000000;
//static uint16_t delay;
//static int verbose;

void  KeyviaLed::transfer( uint8_t const *tx, uint8_t const *rx, size_t len)
{
       spi_mutex.lock();
        int ret;

        struct spi_ioc_transfer tr = {
                //.tx_buf = (unsigned long)tx,
                //.rx_buf = (unsigned long)rx,
                //.len = 1,
                //.delay_usecs = delay,
                //.speed_hz = 500000,
                //.bits_per_word = 8,
        };
        tr.len = len;
        tr.speed_hz = 10000000;
        tr.bits_per_word = 16;
        tr.tx_buf = (unsigned long)tx;
        tr.rx_buf = (unsigned long)rx;

        if (mode & SPI_TX_QUAD)
                tr.tx_nbits = 4;
        else if (mode & SPI_TX_DUAL)
                tr.tx_nbits = 2;
        if (mode & SPI_RX_QUAD)
                tr.rx_nbits = 4;
        else if (mode & SPI_RX_DUAL)
                tr.rx_nbits = 2;
        if (!(mode & SPI_LOOP)) {
                if (mode & (SPI_TX_QUAD | SPI_TX_DUAL))
                        tr.rx_buf = 0;
                else if (mode & (SPI_RX_QUAD | SPI_RX_DUAL))
                        tr.tx_buf = 0;
        }


        ret = ioctl(fd, SPI_IOC_MESSAGE(1), &tr);
        if (ret < 1)
                KeyviaDebug()<<"can't send spi message";
        spi_mutex.unlock();

}

KeyviaLed::KeyviaLed(QObject *parent) :
    QObject(parent)
{
    initSpiDev();
    bLedsTest = false;
    bUartTest = false;
    //keyviaLedTest();
    initLedsState();
    getupReadyHMI();
    disableUartTest();
    bLed0State = false ;
    bLedsTestNotStop=false;

    ledsColTmp = 2;
    ledsColMaxTmp = 16;
    bstartLedTest=false;

    u32_LinkStatusCount=0;
    pTimer_test = new QTimer(this);
    connect(pTimer_test ,SIGNAL(timeout()),this,SLOT(timeOut_test()));
    pTimer_test->start(500);

    QTimer *pTimerRefreshLeds = new QTimer(this);
    connect(pTimerRefreshLeds ,SIGNAL(timeout()),this,SLOT(refreshLeds()));
    pTimerRefreshLeds->start(500);


//    pTimer_test->stop();

    QTimer::singleShot(100,this,SLOT(getHmiHardwareVers()));
    QTimer::singleShot(500,this,SLOT(getHmiBootVers()));
    QTimer::singleShot(300,this,SLOT(getHmiFPGAVers()));

    timer_Com=new QTimer(this);
    connect(timer_Com,SIGNAL(timeout()),this,SLOT(timer_com_out()));
    timer_Com->start(1000);

    bLed0State=true;
    for(int i=0;i<16;i++)
    {
//        timer_R =new QTimer(this);
//        connect(timer_R, SIGNAL(timeout()), this, SLOT(timer_Out()));
//        timer_R->setProperty("Index",i);
//        timer_R->setProperty("Coloer",7);
//        timer_R->setProperty("on",0);

//        timer_R->setProperty("Coloer_R",1);
//        timer_R->setProperty("Coloer_G",1);
//        timer_R->setProperty("State",0);
//        Timers_R.append(timer_R);

        bool state =false;
        States.append(state);


        ledStatus ledPara;
        ledPara.bColor=7;
        ledPara.bFreq=0;
        ledPara.bLedIsLightOnNow=false;
        ledPara.bLightOn=false;
        ledPara.bColorNow=7;
        ledParaList.append(ledPara);
    }

//    Timers_R.at(0)->setProperty("Color_R",0);
//    Timers_R.at(0)->setProperty("Color_G",1);
//    Timers_R.at(0)->setProperty("Coloer",0);
//    Timers_R.at(0)->setProperty("on",0);
//    Timers_R.at(0)->start(500);
//    bLed0State=false;


    ledParaList[0].bFreq=1;
    ledParaList[0].bColor=0;
    ledParaList[0].bLightOn=true;
    ledParaList[0].bTimeOutCount=1;
    ledParaList[0].bColorNow=0;


    btest=false;


    QTimer *timer_LEDs =new QTimer(this);
    connect(timer_LEDs, SIGNAL(timeout()), this, SLOT(timeOut_4HzDone()));
    timer_LEDs->start(125);


    QTimer *timer_accessTimeRemain =new QTimer(this);
    connect(timer_accessTimeRemain, SIGNAL(timeout()), this, SLOT(timeOut_1HzDone()));
    timer_accessTimeRemain->start(1000);

}

void KeyviaLed::sendMessageToRecovery(bool ok)
{

        QDBusMessage mess =QDBusMessage::createSignal("/hmilog","com.hmilog.run","HMILEDs");

        if(ok)
            mess<<"online";
        else
            mess<<"offline";


        QDBusConnection::sessionBus().send(mess);

}

void  KeyviaLed::refreshLeds()
{

    if(!bReceiveLedsMessage)
        return;

    if(bReceiveLedsMessage)
        bReceiveLedsMessage=false;


    emit receiveLedsMessage(messagedata);


    messagedataMutx.lock();
    QByteArray data = messagedata.data;
    messagedataMutx.unlock();

    if(data.length()<31)
        return;

    if ( (0x20 == (data[10]&0x20)))
    {
        return;
    }



    BYTE bCount = data[13];
    BYTE ledTmp = 0;


    ledTmp = data[14];

    if((ledTmp & (BYTE)0x01) == 0x1)
        bGetProtectionErrorMessage=(ledTmp >>4 & 0xF)+1;
    else
        bGetProtectionErrorMessage=0;


    for(int i=1;i<bCount;i++)
    {

        ledTmp = data[ i + 14 ];

        if((ledTmp & (BYTE)0x01) == 0x0)
        {
            ledParaList[i].bLightOn=false;
            ledParaList[i].bTimeOutCount=1;

        }
        else
        {

            BYTE ledTmpHz = (ledTmp>>1) &0x7;
            BYTE ledTmpColor = (ledTmp >>4) & 0xF;

            ledParaList[i].bLightOn=true;
            ledParaList[i].bColor=ledTmpColor;
            ledParaList[i].bFreq=ledTmpHz;
            ledParaList[i].bTimeOutCount=4-ledParaList[i].bFreq;

        }
    }

}

void  KeyviaLed::receiveLeds(TRXMessage message)
{
    messagedataMutx.lock();
    messagedata=message;
    messagedataMutx.unlock();
    bReceiveLedsMessage=true;
}


void  KeyviaLed::receiveHeatBeat()
{

    refreshMutx.lock();
    u32_LinkStatusCount=TIME_OUT;
    ledParaList[0].bColor=3;
    refreshMutx.unlock();


}
void  KeyviaLed::timeOut_1HzDone()
{

    if(accessTimeRemain<0)
    {
        accessTimeRemain=0;
        return;
    }

    if(accessTimeRemain>0)
        accessTimeRemain--;

}
void  KeyviaLed::timeOut_2HzDone()
{

}
void  KeyviaLed::timeOut_4HzDone()
{

    if(bstartLedTest)
        return;

    for(int i=0;i<16;i++)
    {

        if(ledParaList[i].bColorNow!=ledParaList[i].bColor)
        {
           timeOutSetLeds(i,ledParaList[i].bColor,ledParaList[i].bLightOn);
           ledParaList[i].bColorNow=ledParaList[i].bColor;
           continue;
        }


        if((!ledParaList[i].bLightOn)||(ledParaList[i].bFreq==0))
        {
            if(ledParaList[i].bLedIsLightOnNow!=ledParaList[i].bLightOn)
            {
               ledParaList[i].bLedIsLightOnNow=ledParaList[i].bLightOn;
               timeOutSetLeds(i,ledParaList[i].bColor,ledParaList[i].bLightOn);
            }
            continue;
        }



        if(ledParaList[i].bTimeOutCount==1)
            ledParaList[i].bTimeOutCount=0;
        else
        {
            if(ledParaList[i].bTimeOutCount==0)
                continue;
            else
               ledParaList[i].bTimeOutCount--;
               continue;
        }

        if(ledParaList[i].bLedIsLightOnNow)
        {
            timeOutSetLeds(i,ledParaList[i].bColor,false);
            ledParaList[i].bLedIsLightOnNow=false;
        }
        else
        {
            timeOutSetLeds(i,ledParaList[i].bColor,true);
            ledParaList[i].bLedIsLightOnNow=true;
        }

        if(i!=0)
           ledParaList[i].bTimeOutCount=4-ledParaList[i].bFreq;
        else
           ledParaList[i].bTimeOutCount=5-ledParaList[i].bFreq;
    }
}


void  KeyviaLed::timeOutSetLeds(BYTE Index,BYTE Color,bool lighton)
{

//    if((Index!=0)&&(Index!=1))
//       qDebug()<<"timeOutSetLeds"<<Index<<Color<<lighton;

    uint8_t tx[] ={
        0x11,0x50};
    uint8_t rx[2];


     if(lighton)
       tx[0] = ((uint8_t)(Index&0xf)) << 4 | ((Color+1) & 0x7);
     else
       tx[0] = ((uint8_t)(Index&0xf)) << 4 | (0x0 & 0x7);

     if(true == bLedsTest)
         return;
     if(true == bUartTest)
     {
         if(13 == Index || 14 == Index)
             return;
     }

    transfer(tx,rx,sizeof(tx));
}



void  KeyviaLed::turnOff()
{

}
void  KeyviaLed::timer_Out()
{

}
void  KeyviaLed::initLedsState()
{

    uint8_t tx[] ={
        0x11,0x50};
    uint8_t rx[2];

    for(int index = 0 ; index <16 ;index++)
    {
        //tx[0] = 0x50;
        tx[0] = ((uint8_t)(index&0xf)) << 4 | (0x0 & 0x7);
        transfer(tx,rx,sizeof(tx));
        //KeyviaDebug() << "sizeof(tx)" << QString::number(sizeof(tx));
    }

}
void  KeyviaLed::Power_On()
{

}
void  KeyviaLed::Led_On()
{

}
void  KeyviaLed::Led_Off()
{

}


void  KeyviaLed::timer_com_out()
{

    if(u32_LinkStatusCount==0)
        return;

    if(u32_LinkStatusCount>1)
    {
        u32_LinkStatusCount--;
        return;
    }

    if(u32_LinkStatusCount==1)
    {
       u32_LinkStatusCount=TIME_OUT;

       ledParaList[0].bColor=0;
//       bLed0State=false;
    }
//    sendMessageToRecovery(bLed0State);
    //KeyviaDebug() << QString("timer_com_out");
}
void  KeyviaLed::turnOn()
{

}
void  KeyviaLed::initSpiDev()
{
    static const char *device = "/dev/spidev2.0";

    fd = open(device, O_RDWR);
    if (fd < 0)
            KeyviaDebug() <<"can't open device";

    /*
     * spi mode
     */
    int ret = ioctl(fd, SPI_IOC_WR_MODE32, &mode);
    if (ret == -1)
            KeyviaDebug() <<"can't set spi mode";

    ret = ioctl(fd, SPI_IOC_RD_MODE32, &mode);
    if (ret == -1)
            KeyviaDebug() <<"can't get spi mode";

    /*
     * bits per word
     */
    ret = ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits);
    if (ret == -1)
            KeyviaDebug() <<"can't set bits per word";

    ret = ioctl(fd, SPI_IOC_RD_BITS_PER_WORD, &bits);
    if (ret == -1)
            KeyviaDebug() <<"can't get bits per word";

    /*
     * max speed hz
     */
    ret = ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);
    if (ret == -1)
            KeyviaDebug() <<"can't set max speed hz";

    ret = ioctl(fd, SPI_IOC_RD_MAX_SPEED_HZ, &speed);
    if (ret == -1)
            KeyviaDebug() <<"can't get max speed hz";

}


//app getup ready successful
void  KeyviaLed::getupReadyHMI()
{

    QString flagfile = QString("touch /usr/local/iamalive");
    QProcess::startDetached(flagfile);

    if(disableWatchDog)
        return;

    uint8_t tx[] ={
        0xaa,0x62};
//    uint8_t tx[] ={
//        0xaa,0x67};
    uint8_t rx[2];
    transfer(tx,rx,sizeof(tx));
    usleep(100);
    transfer(tx,rx,sizeof(tx));
//qDebug()<<QString::number(rx[0],16)<<QString::number(rx[1],16);

//    bHMI_PCB_VER = rx[0];

}
void  KeyviaLed::setPenPinInDirection()
{

//    uint8_t tx[] ={
//        0xaa,0x67};

    uint8_t tx[] ={
        0x67,0xaa};

    uint8_t rx[2];
    transfer(tx,rx,sizeof(tx));

}
void  KeyviaLed::setPenPinOutDirection()
{

//    uint8_t tx[] ={
//        0x55,0x67};

    uint8_t tx[] ={
        0x67,0x55};
    uint8_t rx[2];
    transfer(tx,rx,sizeof(tx));

}
//getversions
void  KeyviaLed::getHmiHardwareVers()
{
    uint8_t tx[] ={
        0x00,0x52};
    uint8_t rx[2];


    transfer(tx,rx,sizeof(tx));
    bHMI_PCB_VER = rx[0];

}
void  KeyviaLed::getHmiBootVers()
{
    uint8_t tx[] ={
        0x00,0x53};
    uint8_t rx[2];


    transfer(tx,rx,sizeof(tx));
    bHMI_UBOOT_VER = rx[0];
    //KeyviaDebug() << "bHMI_UBOOT_VER" << QString::number(rx[0]);
}
void  KeyviaLed::getHmiFPGAVers()
{
    uint8_t tx[] ={
        0x00,0x51};
    uint8_t rx[2];


    transfer(tx,rx,sizeof(tx));
    bHMI_FPGA_VER = rx[0];
}
void  KeyviaLed::keyviaLedTest()
{

    bLedsTest = true;
    uint8_t tx[] ={
        0x00,0x50};
    uint8_t rx[2];
    for(BYTE color= 0 ; color < 0x8 ;color ++ )
    {
        for(BYTE i = 0 ; i < 0x10; i ++)
        {
            tx[0] = ((uint8_t)(i&0xf)) << 4 | ((color) & 0x7);
            transfer(tx,rx,sizeof(tx));
            //KeyviaDebug() << "tx[0] "<< QString::number(tx[0],16) <<"tx[1]" << QString::number(tx[1],16)
                    //<<QTime::currentTime().toString() <<QString::number(QTime::currentTime().msec());
        }
        sleep(500);
        for(BYTE i = 0 ; i < 0x10; i ++)
        {
            tx[0] = ((uint8_t)(i&0xf)) << 4 | ((0) & 0x7);
            transfer(tx,rx,sizeof(tx));
            //KeyviaDebug() << "tx[0] "<< QString::number(tx[0],16) <<"tx[1]" << QString::number(tx[1],16)
                    //<<QTime::currentTime().toString()<<QString::number(QTime::currentTime().msec());;
        }
        sleep(500);
    }
    bLedsTest = false;
}

void  KeyviaLed::keyviaLedTest2()
{
    bLedsTestNotStop=false;
    bLedsTest = true;
    ledsColTmp = 2;
    ledsColMaxTmp = 16;
    bstartLedTest=true;

//    pTimer_test->start(500);
}
void  KeyviaLed::keyviaLedTestStop()
{
    bLedsTestNotStop=false;
    ledsColTmp = 16;
    bLedsTest = false;

    QFile file("/usr/local/config/enableledtest");

    if(file.exists())
    {
        QString flagfile = QString("rm -f /usr/local/config/enableledtest");
        QProcess::startDetached(flagfile);
    }


}

void  KeyviaLed::keyviaLedTest3()
{
    bLedsTestNotStop=true;
    bLedsTest = true;
    ledsColTmp = 2;
    ledsColMaxTmp = 16;
    bstartLedTest=true;

    QFile file("/usr/local/config/enableledtest");
    if(!file.exists())
    {
        QString flagfile = QString("touch /usr/local/config/enableledtest");
        QProcess::startDetached(flagfile);
    }


//    pTimer_test->start(500);

}
void  KeyviaLed::timeOut_test()
{

    if(!bstartLedTest)
        return;

    uint8_t tx[] ={
        0x00,0x50};
    uint8_t rx[2];
    BYTE color= (BYTE) (ledsColTmp >> 1) ;
    ledsColTmp ++;
    if((ledsColTmp & 0x1) == 0x1)
    {
        for(BYTE i = 0 ; i < 0x10; i ++)
        {
            tx[0] = ((uint8_t)(i&0xf)) << 4 | ((color) & 0x7);
            transfer(tx,rx,sizeof(tx));
        }
    }else
    {

        for(BYTE i = 0 ; i < 0x10; i ++)
        {
            tx[0] = ((uint8_t)(i&0xf)) << 4 | ((0) & 0x7);
            transfer(tx,rx,sizeof(tx));
        }
    }

    if(!bLedsTestNotStop)
    {
        if(ledsColTmp > ledsColMaxTmp)
        {
            bstartLedTest=false;

            ledsColTmp = 2;
            bLedsTest = false;

            lastMessageData.data.clear();

            for(int i=1;i<16;i++)
                ledParaList[i].bLedIsLightOnNow=false;

            receiveLeds(messagedata);
        }
    }

}
void  KeyviaLed::enableUartTest()
{

    uint8_t tx[] ={
        0xaa,0x65};
    uint8_t rx[2];


    tx[0] = 0xd0;
    tx[1] = 0x50;
    transfer(tx,rx,sizeof(tx));

    tx[0] = 0xe0;
    tx[1] = 0x50;
    transfer(tx,rx,sizeof(tx));

    tx[0] = 0xaa;
    tx[1] = 0x65;
    transfer(tx,rx,sizeof(tx));
    bUartTest = true;


}
void  KeyviaLed::disableUartTest()
{
    uint8_t tx[] ={
        0x55,0x65};
    uint8_t rx[2];


    transfer(tx,rx,sizeof(tx));
    bUartTest = false;
}
