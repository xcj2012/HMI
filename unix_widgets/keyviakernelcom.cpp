#include "keyviakernelcom.h"

#include <pty.h>
//触摸屏的驱动经过了修改，通过/proc/gt9xx可获取触摸屏的状态
void Keyviakernelcom::run()
{
    while(1)
    {
        readversionSlot();//每隔10秒读一次/proc/gt9xx mod by du 2025/8/22
        sleep(10);
    }
}
void  Keyviakernelcom::waitForMessage()
{
    printf( "Process_pid=%d\n", getpid() );

    QFile sendToKernelPath("/proc/gt9xx");
    sendToKernelPath.open(QIODevice::ReadWrite);

    //QString signalstr="reset"+QString("%1").arg(getpid(),6,10,QLatin1Char('0'));

    //emit setPinDirectionInput();
    //emit setPinDirectionOutput();

    QString signalstr="reset";
    sendToKernelPath.write(signalstr.toLatin1());
    sendToKernelPath.close();
}

void  Keyviakernelcom::readversionSlot()
{

    QFile sendToKernelPath("/proc/gt9xx");

    if(!sendToKernelPath.exists())
        return;

    //向/proc/gt9xx发送读版本号指令
    sendToKernelPath.open(QIODevice::ReadWrite);
    QString signalstr="readversion";
    sendToKernelPath.write(signalstr.toLatin1());
    sendToKernelPath.close();

    //proc/gt9xx文件会返回是否正常，如果读不到触摸屏的版本号，返回值将不是alive
    char version[16];
    memset(version,0,16);
    sendToKernelPath.open(QIODevice::ReadOnly);
    sendToKernelPath.read(version,16) ;
    sendToKernelPath.close();
    if(QString(version)!="alive")
    {
//        qDebug()<<"reset touchpad";

        emit resetTouchpadSignal();//这句话没啥用
        resetSlot();//重启触摸屏
    }
    else
    {
       // qDebug()<<version;
    }
}
void  Keyviakernelcom::resetSlot()
{
    QFile sendToKernelPath("/proc/gt9xx");
    sendToKernelPath.open(QIODevice::ReadWrite);
    QString signalstr="reset";//重启触摸屏的指令是reset
    sendToKernelPath.write(signalstr.toLatin1());
    sendToKernelPath.close();
}

//为了省电开放了关闭触摸屏功能，未使用
void  Keyviakernelcom::poweroffSlot()
{
    QFile sendToKernelPath("/proc/gt9xx");
    sendToKernelPath.open(QIODevice::ReadWrite);
    QString signalstr="poweroff";
    sendToKernelPath.write(signalstr.toLatin1());
    sendToKernelPath.close();
}
//为了省电开放了开启触摸屏功能，未使用
void  Keyviakernelcom::poweronSlot()
{
    QFile sendToKernelPath("/proc/gt9xx");
    sendToKernelPath.open(QIODevice::ReadWrite);
    QString signalstr="poweron";
    sendToKernelPath.write(signalstr.toLatin1());
    sendToKernelPath.close();
}


KeyviaScanTouchPad::KeyviaScanTouchPad()
{
   bOpenFile=false;

   int n=0;
//模拟触摸代码
   code[n++]=0x14a;
   code[n++]=0x39;
   code[n++]=0x35;
   code[n++]=0x36;
   code[n++]=0x3a;
   code[n++]=0x145;
   code[n++]=0x0;
   code[n++]=0x3a;
   code[n++]=0x0;
   code[n++]=0x3a;
   code[n++]=0x0;
   code[n++]=0x3a;
   code[n++]=0x0;
   code[n++]=0x3a;
   code[n++]=0x0;
   code[n++]=0x3a;
   code[n++]=0x0;
   code[n++]=0x14a;
   code[n++]=0x39;
   code[n++]=0x145;
   code[n++]=0x0;

   n=0;
//模拟触摸类型
   type[n++]=0x1;
   type[n++]=0x3;
   type[n++]=0x3;
   type[n++]=0x3;
   type[n++]=0x3;
   type[n++]=0x1;
   type[n++]=0x0;
   type[n++]=0x3;
   type[n++]=0x0;
   type[n++]=0x3;
   type[n++]=0x0;
   type[n++]=0x3;
   type[n++]=0x0;
   type[n++]=0x3;
   type[n++]=0x0;
   type[n++]=0x3;
   type[n++]=0x0;
   type[n++]=0x1;
   type[n++]=0x3;
   type[n++]=0x1;
   type[n++]=0x0;

   n=0;
//模拟按压值，注意相邻的点不能有相同值
   value[n++]=0x1;
   value[n++]=0;
   value[n++]=0;
   value[n++]=0;
   value[n++]=0x4;
   value[n++]=0x1;
   value[n++]=0x0;
   value[n++]=0x6;
   value[n++]=0x0;
   value[n++]=0x8;
   value[n++]=0x0;
   value[n++]=0x7;
   value[n++]=0x0;
   value[n++]=0x5;
   value[n++]=0x0;
   value[n++]=0x4;
   value[n++]=0x0;
   value[n++]=0x0;
   value[n++]=0xffffffff;
   value[n++]=0x0;
   value[n++]=0x0;

/*一次完整的触摸值，详细描述：https://blog.csdn.net/wkd_007/article/details/126729030
1502207319 1502207319 1 "14a" "1"
1502207319 1502207319 3 "39" "174"
1502207319 1502207319 3 "35" "1ed"
1502207319 1502207319 3 "36" "523"
1502207319 1502207319 1 "145" "1"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "7"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "6"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "7"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "6"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "7"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "8"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "9"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "8"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "9"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "8"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "7"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "8"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "7"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "6"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "7"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "6"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "7"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "6"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "4"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "5"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 3 "3a" "4"
1502207319 1502207319 0 "0" "0"
1502207319 1502207319 1 "14a" "0"
1502207319 1502207319 3 "39" "ffffffff"
1502207319 1502207319 1 "145" "0"
1502207319 1502207319 0 "0" "0"
*/


}

void KeyviaScanTouchPad::run()
{
    while(1)
    {
        if(!bOpenFile)
        {
            if ((fd = open ("/dev/input/event2", O_RDWR)) == -1)//为了模拟点击事件，文件设置可读写
            {
//                KeyviaDebug() <<"open "<< "faile!";
            }
            else
            {
                bOpenFile=true;
            }
        }


        if(!bOpenFile)
        {
            sleep(1);
            continue;
        }

        int rd = read(fd , &ev ,sizeof(ev));


        if(rd != sizeof(ev))
        {
            usleep(1);
            continue;
        }

        ((MainWindow*)pKeyviaMainWindow)->restartMimicTimeByEvent();//刷新定时器标志字和亮屏触发标志字

        if(ev.code==0x39)
            currentID=ev.value;//将ID号记录下来

    }
}

void KeyviaScanTouchPad::writePointToTouchPad(WORD x,WORD y)
{

    //防止操作未打开的文件
    if(!bOpenFile)
      return;


    QDateTime data=QDateTime::currentDateTime();

    //event的时间取当前时间
    input_event_Touch ev;
    ev.time.tv_sec=data.toMSecsSinceEpoch()/1000;
    ev.time.tv_usec=data.toMSecsSinceEpoch()%1000;

    //将ID号和坐标写入数组
    value[1]=currentID++;
    //旋转90度，是一个矩阵变换
    value[3]=(480-x)*3*4/3;
    value[2]=(y)*3*9/16;


    //实测至少需要模拟5个点，再加上开始和结束，一共需要21个事件
    for(int i=0;i<21;i++)
    {
       ev.type=type[i];
       ev.code=code[i];
       ev.value=value[i];
       write(fd , &ev ,sizeof(ev));//向文件写数据，tslib和本类均可接收到模拟事件
    }
}


KeyviaShell::KeyviaShell()
{

    bmxcOpen=false;
    buffer.resize(512);
    bufferSend.resize(512);
    memset(buffer.data(),0,512);
    memset(bufferSend.data(),0,512);

}

void KeyviaShell::set_nonblocking(int fd) {

    int flags = fcntl(fd, F_GETFL, 0);

    if(flags!=0x65535)
     fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

bool KeyviaShell::initDevice()
{


    int rtnVal=0;
    int  c=0, dev=0;
    char *pName=NULL;

    char sptyname[20] = {'/0'};
    rtnVal = openpty(&master, &slave, sptyname, NULL, NULL);


    struct termios oldtty, newtty;


    if(rtnVal != -1)
    {

      pName = ptsname(master);//get slave device name, the arg is the master device

      memset(ptyBuff,0,100);

       qDebug()<<"open tty <%s>    fd = %d/n"<< pName<<slave;



       // 保存当前终端设置
       tcgetattr(STDIN_FILENO, &oldtty);
       newtty = oldtty;
       // 设置终端为非规范模式
       newtty.c_lflag &= ~(ICANON | ECHO);
       // 设置终端属性
       tcsetattr(STDIN_FILENO, TCSANOW, &newtty);

       // 设置伪终端主设备为非阻塞模式
       set_nonblocking(master);

       // 将标准输入、输出和错误重定向到伪终端从设备
//       if (dup2(slave, STDIN_FILENO) == -1) {
//           perror("dup2 stdin");
//           return false;
//       }
//       if (dup2(slave, STDOUT_FILENO) == -1) {
//           perror("dup2 stdout");
//           return false;
//       }
//       if (dup2(slave, STDERR_FILENO) == -1) {
//           perror("dup2 stderr");
//           return false;
//       }



       bmxcOpen=true;
       return true;

      //strcpy(sptyname, pName);
    }
    else
    {
        qDebug()<<"open tty failed";

        return false;

    }

//    if ((fd = open ("/dev/ttymxc0", O_RDONLY | O_NOCTTY | O_NDELAY)) == -1)
//    {
//        KeyviaDebug() <<"open " << "faile!";

//        bmxcOpen=false;

//        return false;
//    }

    return true;
}

void KeyviaShell::run()
{

    while(1)
    {

        if(bmxcOpen)
        {

          // int rd = read(fd , buffer.data() ,2);

          // if(rd>0)

            qDebug()<<"1"<<master<<slave;

           const char *command = "ls\n";


           int c = write(master,command,strlen(command));

           qDebug()<<"2"<<c;

           c = write(master,command,strlen(command));

           qDebug()<<"3"<<c;

           int rd = read(slave,ptyBuff,100);

           qDebug()<<rd<<QString::fromLatin1(ptyBuff);


        }
        else
        {

           initDevice();
           msleep(1000);
        }

        msleep(200);

    }

}
