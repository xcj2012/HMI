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

static const char *device = "/dev/spidev2.0";
static uint32_t mode;
static uint8_t bits = 8;
static uint32_t speed = 500000;
static uint16_t delay;
static int verbose;

void KeyviaLed::transfer( uint8_t const *tx, uint8_t const *rx, size_t len)
{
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
        tr.speed_hz = 500000;
        tr.bits_per_word = 8;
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
                qDebug()<<"can't send spi message";

}

KeyviaLed::KeyviaLed(QObject *parent) :
    QObject(parent)
{
    initSpiDev();
    bLed0State = false ;
    led_on_r.clear();
    led_1Hz_r.clear();
    led_2Hz_r.clear();
    led_4Hz_r.clear();
    led_on_g.clear();
    led_1Hz_g.clear();
    led_2Hz_g.clear();
    led_4Hz_g.clear();
    led_OFF.clear();
    timer_Com=new QTimer();
    timer_Com->setInterval(60000);
    //timer_Com->start();
    //led_OFF.clear();
    bLed0State=true;
    for(int i=0;i<20;i++)
    {
        timer_R =new QTimer();
        connect(timer_R, SIGNAL(timeout()), this, SLOT(timer_Out()));
        timer_R->setProperty("Index",i);
        timer_R->setProperty("Coloer_R",1);
        timer_R->setProperty("Coloer_G",1);
        timer_R->setProperty("State",0);
        Timers_R.append(timer_R);
//        timer_G =new QTimer();
//        connect(timer_G, SIGNAL(timeout()), this, SLOT(timer_Out()));
//        timer_G->setProperty("Index",i);
//        timer_G->setProperty("Coloer_R",2);
//        timer_G->setProperty("State",0);
//        Timers_G.append(timer_G);
        bool state =false;
        States.append(state);
    }
    Timers_R.at(0)->setProperty("Color_R",0);
    Timers_R.at(0)->setProperty("Color_G",1);
    Timers_R.at(0)->start(500);
    bLed0State=false;
    pTimer_1Hz = new QTimer(this);
    connect(pTimer_1Hz, SIGNAL(timeout()), this, SLOT(timeOut_1HzDone()));
    pTimer_2Hz = new QTimer(this);
    connect(pTimer_2Hz, SIGNAL(timeout()), this, SLOT(timeOut_2HzDone()));
    pTimer_4Hz = new QTimer(this);
    connect(pTimer_4Hz, SIGNAL(timeout()), this, SLOT(timeOut_4HzDone()));
    //    pTimer_1Hz->start(500);
    //    pTimer_2Hz->start(250);
    //    pTimer_4Hz->start(125);

}
void KeyviaLed::receiveLeds(TRXMessage message)
{
    QByteArray data = message.data;

    pTimer_1Hz->stop();
    pTimer_2Hz->stop();
    pTimer_4Hz->stop();
    led_on_r.clear();
    led_1Hz_r.clear();
    led_2Hz_r.clear();
    led_4Hz_r.clear();
    led_on_g.clear();
    led_1Hz_g.clear();
    led_2Hz_g.clear();
    led_4Hz_g.clear();
    led_OFF.clear();
    bLed0State=true;
    //qDebug() << "I am in Leds";
    if ( (0x20 == (data[10]&0x20)))
    {
        return;
    }
    for(int i=0;i<20;i++)
    {
        //Timers_G.at(i)->stop();
        Timers_R.at(i)->stop();
    }
    timer_Com->stop();
    bLed0State=true;
    timer_Com->start();
    BYTE bCount = data[13];
    BYTE ledTmp = 0;
//    Timers_R.at(0)->setProperty("Color_R",1);
//    Timers_R.at(0)->setInterval(500);
//    Timers_R.at(0)->setProperty("Color_G",0);
    //qDebug()<<"bCount init"<<QString::number(bCount);
    for(int i=1;i<bCount;i++)
    {
        ledTmp = data[ i + 14 ];

        Timers_R.at(i)->setProperty("Color_R",1);
        Timers_R.at(i)->setProperty("Color_G",1);
        //qDebug()<<"ledTmp"<<QString::number(ledTmp);
        if((ledTmp & BIT_GREEN_OFF) == BIT_GREEN_OFF)
        {
            //qDebug()<<"Green init 0x"<<QString::number(i,16);
            Timers_R.at(i)->setProperty("Color_G",0);
            if(BIT_1HZ ==(ledTmp &BIT_GREEN_HZ) >>1  )
            {
                //qDebug()<<"Green init BIT_1Hz"<<QString::number(i);
                Timers_R.at(i)->setInterval(500);
            }
            else if(BIT_2HZ ==(ledTmp &BIT_GREEN_HZ) >>1  )
            {
                //qDebug()<<"Green init BIT_2Hz"<<QString::number(i);
                Timers_R.at(i)->setInterval(250);
            }
            else if(BIT_4HZ ==(ledTmp &BIT_GREEN_HZ) >>1  )
            {
                //qDebug()<<"Green init BIT_3Hz"<<QString::number(i);
                Timers_R.at(i)->setInterval(125);
            }
            else if(BIT_NOFLASH ==(ledTmp &BIT_GREEN_HZ) >>1  )
            {
                //qDebug()<<"Green init BIT_NoFlash"<<QString::number(i);
                Timers_R.at(i)->setInterval(0);
            }
        }
        if((ledTmp & BIT_RED_OFF) == BIT_RED_OFF)
        {
            Timers_R.at(i)->setProperty("Color_R",0);
            //qDebug()<<"Red init"<<QString::number(i);
            if(BIT_1HZ ==(ledTmp &BIT_RED_HZ) >>5  )
            {
                //qDebug()<<"Red init BIT_1Hz"<<QString::number(i);
                Timers_R.at(i)->setInterval(500);
            }
            else if(BIT_2HZ ==(ledTmp &BIT_RED_HZ) >>5  )
            {
                //qDebug()<<"Red init BIT_2Hz"<<QString::number(i);
                Timers_R.at(i)->setInterval(250);
            }
            else if(BIT_4HZ ==(ledTmp &BIT_RED_HZ) >>5  )
            {
                //qDebug()<<"Red init BIT_4Hz"<<QString::number(i);
                Timers_R.at(i)->setInterval(125);
            }
            else if(BIT_NOFLASH ==(ledTmp &BIT_RED_HZ) >>5  )
            {
                //qDebug()<<"Red init BIT_NOFLash"<<QString::number(i);
                Timers_R.at(i)->setInterval(0);
            }

        }
    }
    Power_On();
    for(int i=0;i<bCount;i++)
    {
        //qDebug() << Timers_R.at(i)->interval();
        if(Timers_R.at(i)->interval()!=0)
            Timers_R.at(i)->start(Timers_R.at(i)->interval());
//        if(Timers_G.at(i)->interval()!=0)
//            Timers_G.at(i)->start();
    }
    /*for(int i =0 ; i < bCount ; i++)
    {
        ledTmp = data[ i + 14 ];
        if((ledTmp & BIT_GREEN_OFF) != BIT_GREEN_OFF)
        {
            if(BIT_1HZ ==(ledTmp &BIT_GREEN_HZ) >>1  )
                led_1Hz_g.append(i);
            else if(BIT_2HZ ==(ledTmp &BIT_GREEN_HZ) >>1  )
                led_2Hz_g.append(i);
            else if(BIT_4HZ ==(ledTmp &BIT_GREEN_HZ) >>1  )
                led_1Hz_g.append(i);
            else if(BIT_NOFLASH ==(ledTmp &BIT_GREEN_HZ) >>1  )
                led_on_g.append(i);
        }
        else if((ledTmp & BIT_RED_OFF) != BIT_RED_OFF)
        {
            if(BIT_1HZ ==(ledTmp &BIT_RED_HZ) >>5  )
                led_1Hz_r.append(i);
            else if(BIT_2HZ ==(ledTmp &BIT_RED_HZ) >>5  )
                led_2Hz_r.append(i);
            else if(BIT_4HZ ==(ledTmp &BIT_RED_HZ) >>5  )
                led_1Hz_r.append(i);
            else if(BIT_NOFLASH ==(ledTmp &BIT_RED_HZ) >>5  )
                led_on_r.append(i);

        }
        else
        {
            led_OFF.append(i);
        }

    }*/
    //    led_1Hz_g.append(0);
    //    led_1Hz_g.append(1);
    //    led_1Hz_g.append(2);
    //    led_2Hz_g.append(3);
    //    led_2Hz_g.append(4);
    //    led_2Hz_g.append(5);
    //    led_4Hz_g.append(6);
    //    led_4Hz_g.append(7);
    //    led_4Hz_g.append(8);
    //    led_1Hz_g.append(9);
    //    led_1Hz_r.append(10);
    //    led_1Hz_r.append(11);
    //    led_2Hz_r.append(12);
    //    led_4Hz_r.append(13);
    //    led_on_g.append(14);

    //    pTimer_1Hz->start(500);
    //    pTimer_2Hz->start(250);
    //    pTimer_4Hz->start(125);

    //    turnOff();
    //    turnOn();



}
void KeyviaLed::timeOut_1HzDone()
{
    static bool flagOn = false;

    char buffer[200] = {0,};
    char buffer2[100] = {0,};
    char s[]="/usr/local/spidev_test.out -p";
    unsigned char tmp = 0;

    if(flagOn == true)
    {
        flagOn = false  ;

        int length = led_1Hz_r.length();
        for(int i = 0 ; i < length ; i++)
        {
            tmp = ((unsigned char)(led_1Hz_r.at(i)<<3)|0x1);
            sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
        }
        length = led_1Hz_g.length();
        for(int i = 0 ; i < length ; i++)
        {
            tmp = ((unsigned char)(led_1Hz_r.at(i)<<3)|0x4);
            sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
        }
    }
    else
    {
        flagOn = true  ;

        int length = led_1Hz_r.length();
        for(int i = 0 ; i < length ; i++)
        {
            tmp = ((unsigned char)(led_1Hz_r.at(i)<<3)|0x0);
            sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
        }
        length = led_1Hz_g.length();
        for(int i = 0 ; i < length ; i++)
        {
            tmp = ((unsigned char)(led_1Hz_r.at(i)<<3)|0x0);
            sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
        }
    }
    if(buffer2 == NULL)
        return;
    sprintf(buffer,"%s \"%s\"",s,buffer2);

    printf("%s\n",buffer);
    system(buffer);
}
void KeyviaLed::timeOut_2HzDone()
{
    char buffer[200] = {0,};
    char buffer2[100] = {0,};
    char s[]="/usr/local/spidev_test.out -p";
    unsigned char tmp = 0;

    int length = led_2Hz_r.length();
    for(int i = 0 ; i < length ; i++)
    {
        tmp = ((unsigned char)(led_2Hz_r.at(i)<<3)|0x1);
        sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
    }
    length = led_2Hz_g.length();
    for(int i = 0 ; i < length ; i++)
    {
        tmp = ((unsigned char)(led_2Hz_r.at(i)<<3)|0x4);
        sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
    }
    if(buffer2 == NULL)
        return;
    sprintf(buffer,"%s \"%s\"",s,buffer2);

    printf("%s\n",buffer);
    system(buffer);
}
void KeyviaLed::timeOut_4HzDone()
{
    char buffer[200] = {0,};
    char buffer2[100] = {0,};
    char s[]="/usr/local/spidev_test.out -p";
    unsigned char tmp = 0;

    int length = led_4Hz_r.length();
    for(int i = 0 ; i < length ; i++)
    {
        tmp = ((unsigned char)(led_4Hz_r.at(i)<<3)|0x1);
        sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
    }
    length = led_4Hz_g.length();
    for(int i = 0 ; i < length ; i++)
    {
        tmp = ((unsigned char)(led_4Hz_r.at(i)<<3)|0x4);
        sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
    }
    if(buffer2 == NULL)
        return;
    sprintf(buffer,"%s \"%s\"",s,buffer2);

    printf("%s\n",buffer);
    system(buffer);

}
void KeyviaLed::turnOff()
{
    char buffer[200] = {0,};
    char buffer2[100] = {0,};
    char s[]="/usr/local/spidev_test.out -p";
    unsigned char tmp = 0;

    int length = led_OFF.length();
    for(int i = 0 ; i < length ; i++)
    {
        tmp = ((unsigned char)(led_OFF.at(i)<<3)|0x1);
        sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
    }

    if(buffer2 == NULL)
        return;
    sprintf(buffer,"%s \"%s\"",s,buffer2);

    printf("%s\n",buffer);
    printf("%s\n",buffer);
    system(buffer);
}
void KeyviaLed::timer_Out()
{
    int index =sender()->property("Index").toInt();
    //qDebug()<<"Time out";
    if(States.at(index)==false)
    {
        Led_Off();
        States[index]=true;
    }else
    {
        Led_On();
        States[index]=false;
    }
}
void KeyviaLed::Power_On()
{


        for(int i=0;i<16;i++)
        {
            if((i==0))
            {
                if(bLed0State==false)
                {
                    Timers_R.at(0)->setProperty("Color_R",0);
                    //Timers_R.at(0)->setInterval(500);
                    Timers_R.at(0)->setProperty("Color_G",1);
                    //break;
                }
                else
                {
                    Timers_R.at(0)->setProperty("Color_R",1);
                    //Timers_R.at(0)->setInterval(500);
                    Timers_R.at(0)->setProperty("Color_G",0);
                    //break;
                }
            }
            if(Timers_R.at(i)->interval()==0)
            {
                //qDebug()<<"Green Index"<<QString::number(i)<<Timers_R.at(i)->property("Color_G").toString()<<"Power On";
                //qDebug()<<"Red Index"<<QString::number(i)<<Timers_R.at(i)->property("Color_R").toString()<<"Power On";
                int color_r =Timers_R.at(i)->property("Color_R").toInt();
                int color_g = Timers_R.at(i)->property("Color_G").toInt();
                uint8_t tx,rx;
                if(color_r == 1&&color_g ==1)
                {
                    tx = ((uint8_t)(i&0xf)) << 3 | (0x0 & 0x7);
                }
                else if(color_r == 1&&color_g ==0)
                {
                    tx = ((uint8_t)(i&0xf)) << 3 | (0x4 & 0x7);
                }
                else if(color_r == 0&&color_g ==0)
                {
                    tx = ((uint8_t)(i&0xf)) << 3 | (0x3 & 0x7);
                }
                else if(color_r == 0&&color_g ==1)
                {
                    tx = ((uint8_t)(i&0xf)) << 3 | (0x1 & 0x7);
                }
                transfer(&tx,&rx,sizeof(tx));
            }
        }

//    for(int i=0;i<16;i++)
//    {
//        if(Timers_G.at(i)->property("State").toInt()==1)
//        {
//            //qDebug()<<"Green Index"<<QString::number(i)<<"Power On";
//        }
//        if(Timers_G.at(i)->property("State").toInt()==1)
//        {
//            //qDebug()<<"Red Index"<<QString::number(i)<<"Power On";

//        }
//    }
}
void KeyviaLed::Led_On()
{
    int index =sender()->property("Index").toInt();
    int color_r =sender()->property("Color_R").toInt();
    int color_g = sender()->property("Color_G").toInt();
    //qDebug()<<"Index"<<QString::number(index);
    //qDebug()<<"color"<<QString::number(color_r);
    //qDebug()<<"On";
    uint8_t tx,rx;
    if(color_r == 1&&color_g ==1)
    {
        tx = ((uint8_t)(index&0xf)) << 3 | (0x0 & 0x7);
    }
    else if(color_r == 1&&color_g ==0)
    {
        tx = ((uint8_t)(index&0xf)) << 3 | (0x4 & 0x7);
    }
    else if(color_r == 0&&color_g ==0)
    {
        tx = ((uint8_t)(index&0xf)) << 3 | (0x3 & 0x7);
    }
    else if(color_r == 0&&color_g ==1)
    {
        tx = ((uint8_t)(index&0xf)) << 3 | (0x1 & 0x7);
    }
    transfer(&tx,&rx,sizeof(tx));
}
void KeyviaLed::Led_Off()
{
    int index =sender()->property("Index").toInt();
    int color =sender()->property("Coloer").toInt();
    //qDebug()<<"Index"<<QString::number(index);
    //qDebug()<<"color"<<QString::number(color);
    //qDebug()<<"Off";
    //    if(Timers_G.at(index)->interval()==0)
    //        Timers_G.at(index)->stop();
    //    if(Timers_R.at(index)->interval()==0)
    //        Timers_R.at(index)->stop();
    uint8_t tx,rx;

    tx = ((uint8_t)(index&0xf)) << 3 | (0x0 & 0x7);
    transfer(&tx,&rx,sizeof(tx));

}
void KeyviaLed::timer_com_out()
{
    bLed0State=false;
    qDebug() << QString("timer_com_out");
}
void KeyviaLed::turnOn()
{
    char buffer[200] = {0,};
    char buffer2[100] = {0,};
    char s[]="/usr/local/spidev_test.out -p";
    unsigned char tmp = 0;

    int length = led_on_r.length();
    for(int i = 0 ; i < length ; i++)
    {
        tmp = ((unsigned char)(led_on_r.at(i)<<3)|0x1);
        sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
    }
    length = led_on_g.length();
    for(int i = 0 ; i < length ; i++)
    {
        tmp = ((unsigned char)(led_on_g.at(i)<<3)|0x4);
        sprintf(buffer2,"%s\\x%.2x",buffer2,tmp);
    }
    if(buffer2 == NULL)
        return;
    sprintf(buffer,"%s \"%s\"",s,buffer2);

    printf("%s\n",buffer);
    system(buffer);
}
void KeyviaLed::initSpiDev()
{
    static const char *device = "/dev/spidev2.0";
//    static uint32_t mode;
//    static uint8_t bits = 8;
//    static uint32_t speed = 500000;
//    static uint16_t delay;
//    static int verbose;


    fd = open(device, O_RDWR);
    if (fd < 0)
            qDebug() <<"can't open device";

    /*
     * spi mode
     */
    int ret = ioctl(fd, SPI_IOC_WR_MODE32, &mode);
    if (ret == -1)
            qDebug() <<"can't set spi mode";

    ret = ioctl(fd, SPI_IOC_RD_MODE32, &mode);
    if (ret == -1)
            qDebug() <<"can't get spi mode";

    /*
     * bits per word
     */
    ret = ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits);
    if (ret == -1)
            qDebug() <<"can't set bits per word";

    ret = ioctl(fd, SPI_IOC_RD_BITS_PER_WORD, &bits);
    if (ret == -1)
            qDebug() <<"can't get bits per word";

    /*
     * max speed hz
     */
    ret = ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed);
    if (ret == -1)
            qDebug() <<"can't set max speed hz";

    ret = ioctl(fd, SPI_IOC_RD_MAX_SPEED_HZ, &speed);
    if (ret == -1)
            qDebug() <<"can't get max speed hz";

}
