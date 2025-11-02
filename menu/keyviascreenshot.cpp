#include "keyviascreenshot.h"

/*********************************************************************************************
*函数名 : KeyviaScreenShot
*函数功能描述 : 远程投屏，创建一个新的线程处理投屏事务
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaScreenShot::KeyviaScreenShot()
{
    bStart=false;
    iStartCount=0;
    bSkipCompress=false;


}
/*********************************************************************************************
*函数名 : run
*函数功能描述 : 将屏幕缓冲区映射成一个文件，如果开始投屏，每过500ms截屏一次，并更新最新高度
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaScreenShot::run()
{

    memset(ScreenShotDataSlice,0xff,48);

    QFile fb0("/dev/fb0");
    fb0.open(QIODevice::ReadOnly);
    fpr=fb0.map(0,614400);


    while(1)
    {
        msleep(500);
        if(iStartCount>10)//5秒没收到刷新报文，关闭此线程
        {
            iStartCount=0;
            bStart=false;
        }
        else
        {
            iStartCount++;
        }

        if(bStart)
           Screenshot();
    }

}
/*********************************************************************************************
*函数名 : PrePareScreen
*函数功能描述 : 线程有效控制字的设置函数，线程外直接调用
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaScreenShot::PrePareScreen()
{
    iStartCount=0;
    bStart=true;
}



/*********************************************************************************************
*函数名 : Screenshot
*函数功能描述 : 将屏幕分成6*8个区域，此函数对比每个区域的数据，如果不同则高度+1
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaScreenShot::Screenshot()
{

#if defined(Q_OS_WIN)
    return;
#endif

    typedef unsigned int UINT;
    UINT i, j;

    char SliceTempFromNew[12800];
    memset(SliceTempFromNew,0,12800);

    for(i = 0; i < 6; i++)
    {
        for(j = 0; j < 8; j++)
        {
            for(int ii=0;ii<80;ii++)
            {
                memcpy(SliceTempFromNew+ii*80*2,fpr+(i*80+ii)*i_Height*2+j*80*2,80*2);//获取每小块屏幕缓冲区数据
            }

            if(memcmp(SliceTempFromNew,ScreenShotData[i][7-j],12800)!=0)//对比最新数据和上次记录的数据，如果不一致更新数据并且更新高度信息
            {
                ScreenShotDataSlice[i][7-j]++;
                memcpy(ScreenShotData[i][7-j],SliceTempFromNew,12800);
            }
        }
    }

    quint64 currentTime=QDateTime::currentDateTime().toMSecsSinceEpoch();

    if(currentTime-lastUpdateScreen >10000)//关键帧时间10s
    {

        lastUpdateScreen=currentTime;
        for(int i=0;i<6;i++)
            for(int j=0;j<8;j++)
                ScreenShotDataSlice[i][j]++;
    }

}
/*********************************************************************************************
*函数名 : getCurrentColor
*函数功能描述 : 获取屏幕中的某一点的颜色信息，主接线图上色用
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
WORD    KeyviaScreenShot::getCurrentColor(int x,int y)
{
    if((x>0)&&(x<480))
        if((y>0)&&(y<640))
        {
            unsigned short *c = (unsigned short *)fpr + (640-y)+x*640;
            return WORD(*c);
        }

    return 0;
}
/*********************************************************************************************
*函数名 : refreshDataSlice
*函数功能描述 : 对比PC图片的高度信息和本地图片的高度信息，一开始放在了上传下载线程，后来放在了这里
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void    KeyviaScreenShot::refreshDataSlice(TRXMessage message)
{
    char pDataSliceFromPC[6][8];

    memcpy(&pDataSliceFromPC,message.data.data()+24,48);
    memset(&bScreenShotDataSliceShouldBeSend,0,48);

    for(int i=0;i<6;i++)
        for(int j=0;j<8;j++)
            if(pDataSliceFromPC[i][j]!=ScreenShotDataSlice[i][j])
            {
                bScreenShotDataSliceShouldBeSend[i][j]=true;
            }

}

/*********************************************************************************************
*函数名 : LZWCode
*函数功能描述 : 16位彩色映射成4位黑白色
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaScreenShot::LZWCode(int i,int j)
{

    if(bSkipCompress)
    {
        bSkipCompress=false;
        return;
    }

    if(i>5)
        return;
    if(j>7)
        return;

    memset(TempBmp,0,1600);

    unsigned short *p =(unsigned short *)ScreenShotData[i][j];

    unsigned short *c;
    unsigned short cc=0;
    int n=0;

    for(int ii = 0; ii < 80; ii++)
    {
        for(int jj = 0; jj < 80; jj++)
        {
            c = p + ii * 80;
            memcpy(&cc,c + jj,2);
            cc=(((cc&0xf800)>>9)+((cc&0x7c0)>>3)+(((cc&0x1f)<<2)))>>7;//取RGB的均值，资源消耗小
            TempBmp[n>>2]|=((cc<<(n%4)*2));//每个字节存储两个像素
            n++;
        }
    }

    QByteArray bufferTemp;
    bufferTemp.resize(1600);
    memcpy(bufferTemp.data(),TempBmp,1600);

    buffer.resize(0);
    buffer=qCompress(bufferTemp,-1);//使用qt自带的压缩工具，实测，80*80最大不超过700个字节，最小只有几十个字节

}
/*********************************************************************************************
*函数名 : saveScreenToLocalSlot
*函数功能描述 : 存储图片到本地，黑白色。记录了从黑白色到RGB的处理过程
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :
*函数修改日期 :20230713
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaScreenShot::saveScreenToLocalSlot(QByteArray bufferTemp)
{

    typedef unsigned char UCHAR;
    BYTE sg_BHeader[] = {
        0x42, 0x4D, 0x36, 0x58, 0x02, 0x00, 0x00, 0x00,  0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x28, 0x00,
        0x00, 0x00, 0x40, 0x01, 0x00, 0x00, 0xF0, 0x00,  0x00, 0x00, 0x01, 0x00, 0x10, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,  0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    int m_Width=80;
    int m_Height=80;
    sg_BHeader[0x02] = (UCHAR)(m_Width * m_Height * 2 + 0x36) & 0xff;
    sg_BHeader[0x03] = (UCHAR)((m_Width * m_Height * 2 + 0x36) >> 8) & 0xff;
    sg_BHeader[0x04] = (UCHAR)((m_Width * m_Height * 2 + 0x36) >> 16) & 0xff;
    sg_BHeader[0x05] = (UCHAR)((m_Width * m_Height * 2 + 0x36) >> 24) & 0xff;
    sg_BHeader[0x12] = (UCHAR)m_Width & 0xff;
    sg_BHeader[0x13] = (UCHAR)(m_Width >> 8) & 0xff;
    sg_BHeader[0x14] = (UCHAR)(m_Width >> 16) & 0xff;
    sg_BHeader[0x15] = (UCHAR)(m_Width >> 24) & 0xff;
    sg_BHeader[0x16] = (UCHAR)m_Height & 0xff;
    sg_BHeader[0x17] = (UCHAR)(m_Height >> 8) & 0xff;
    sg_BHeader[0x18] = (UCHAR)(m_Height >> 16) & 0xff;
    sg_BHeader[0x19] = (UCHAR)(m_Height >> 24) & 0xff;


    short buf2[80*80];

    if(bufferTemp.size()<1600)
        return;

    int n=0;
    for(int i = 0; i < 80; i++)
    {
        for(int j = 0; j < 80; j++)
        {
            unsigned short cc=0;
            cc=((bufferTemp[n/4]&(0x3<<((n%4)*2)))>>((n%4)*2))<<3;
            buf2[(j) * (80)+i]=(cc<<10)|(cc<<5)|cc;
            n++;
        }
    }

    char *p2 = (char *)buf2;
    QByteArray imgtemp;
    imgtemp.resize(sizeof(sg_BHeader)+sizeof(buf2));
    memcpy(imgtemp.data(),sg_BHeader,sizeof(sg_BHeader));
    memcpy(imgtemp.data()+sizeof(sg_BHeader),p2,sizeof(buf2));

    QImage PixmapTempBmp;
    PixmapTempBmp.loadFromData(imgtemp,"bmp");
    PixmapTempBmp.save(QDir::currentPath()+"/savedscreen.png","png");
}






/*********************************************************************************************
*函数名 : KeyviaBackupHMIFiles
*函数功能描述 : 生成备份文件，文件名update.tar.gz。考虑到兼容性，使用shell生成压缩文件，考虑到运行速度，使用shell拷贝文件到指定目录。此功能一开始写在上传下载class里面，发现影响GUI速度
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :20230629
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaBackupHMIFiles::KeyviaBackupHMIFiles()
{
    bStartBackup=false;
    bBackupFinish=true;
    bStartMakeScreenShotFile=false;
    bMakeScreenShotFinish=true;
    bMakeHMILogFinish=true;
    bMakeCloneDataFinish=true;
    bStartMakeHMILog=false;

    bStartCloneDataTask=false;

    connect(this,SIGNAL(sendCloneMessage(TRXMessage)),((MainWindow*)(pKeyviaMainWindow)), SLOT(addTXMessageToList(TRXMessage)));
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_publicSETMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_SETMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_SETAreaMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_CIMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_inChannelRangeMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_ChannelChoseMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_inChannelManualMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_outchannelParamMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_channelAutoMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_BOMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_BIParamMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_getRemoteLocalMessaget(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_SystemCfgMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);
    connect(((MainWindow*)(pKeyviaMainWindow))->pTcpReceiveThread, SIGNAL(Rxd_setRemoteLocalControlModeMessage(TRXMessage)),this,SLOT(receiveCloneMessage(TRXMessage)),Qt::DirectConnection);

    connect(this,SIGNAL(sendCloneProgressBarValue(int,int,bool)),this,SLOT(sendCloneProgressBarValueSignaltoMainwindow(int,int,bool)));
    connect(this,SIGNAL(sendCloneNoteString(QString)),this,SLOT(sendCloneNoteStrSignaltoMainwindow(QString)));

}
/*********************************************************************************************
*函数名 : run
*函数功能描述 : 周期扫描标志bool，当发现为真时开始备份
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :20230629
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaBackupHMIFiles::run()
{

    //次线程和主线程分离，所以基本不会影响主线程运行
    while(1)
    {
        if(bStartBackup)
        {
            //qDebug()<<"start";
            bStartBackup=false;
            bBackupFinish=false;
            ReadBackupFileList();//制作备份包
            bBackupFinish=true;
            //qDebug()<<"finish";
        }

        if(bStartMakeScreenShotFile)
        {
            //qDebug()<<"start";
            bStartMakeScreenShotFile=false;
            bMakeScreenShotFinish=false;
            MakeScreenShotFile();
            bMakeScreenShotFinish=true;
            //qDebug()<<"finish";
        }

        if(bStartMakeHMILog)
        {
            //qDebug()<<"start";
            bStartMakeHMILog=false;
            bMakeHMILogFinish=false;
            MakeHMILogXlsxFile();
            bMakeHMILogFinish=true;
            //qDebug()<<"finish";
        }


        if(bStartCloneData)
        {
            //qDebug()<<"start";
            bStartCloneData=false;
            bMakeCloneDataFinish=false;
            MakeCloneData();
            bMakeCloneDataFinish=true;
            //qDebug()<<"finish";
        }

        if(bStartCloneDataTask)
            cloneTast();


        if(bStartRestorDataTask)
            readFileAndSendMessages();


        msleep(1000);//线程开启就不会关闭，所以不能对资源过度消耗
    }
}
/*********************************************************************************************
*函数名 : startMakeBackupFile
*函数功能描述 : 设置标志bool，此函数运行在上传下载线程，所以尽量减少对上传下载线程的影响
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :20230629
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaBackupHMIFiles::startMakeBackupFile()
{
    if(bBackupFinish)
       bStartBackup=true;
}
void  KeyviaBackupHMIFiles::startMakeScreenShotFile()
{
    if(bMakeScreenShotFinish)
       bStartMakeScreenShotFile=true;
}

void  KeyviaBackupHMIFiles::startMakeHMILogFile()
{
    if(bMakeHMILogFinish)
       bStartMakeHMILog=true;
}

void  KeyviaBackupHMIFiles::startMakeCloneData()
{
    if(bMakeCloneDataFinish)
       bStartCloneData=true;
}

bool KeyviaBackupHMIFiles::MakeHMILogXlsxFile()
{
    QFile file("/usr/updata/hmilog.xlsx");
    if(file.exists())
        file.remove();

    QFile file2("/usr/updata/hmilog.tar.gz");
    if(file2.exists())
        file2.remove();


    QXlsx::Document doc("/usr/updata/hmilog.xlsx");

    doc.write(1,1,"                "+tr("Time"));
    doc.write(1,2,"                      "+tr("Title"));
    doc.write(1,3,"                                                           "+tr("Details"));


    emit setMakeBackUpFilemessageText(tr("Make HMI Log"));
    emit setMakeBackUpFilemessageVisible(true);

    for(int i=0;i<HMILogFileMessageList.length();i++)
    {
        QDateTime dateTime;
        dateTime.setMSecsSinceEpoch(HMILogFileMessageList[i].Time);


        if(HMILogFileMessageList[i].Time!=0)
            doc.write(i+2,1,dateTime.date().toString("yyyy-MM-dd") + dateTime.time().toString(" hh:mm:ss"));
        else
            doc.write(i+2,1,tr("NULL"));

        QByteArray title;
        title.resize(64);
        memcpy(title.data(),&(HMILogFileMessageList[i].title),64);
        QString str(title);
        doc.write(i+2,2,str);

        QByteArray details;
        details.resize(2240);
        memcpy(details.data(),&(HMILogFileMessageList[i].details),2240);
        QString str2(details);

        doc.write(i+2,3,str2);

        doc.setColumnWidth(i+1,1,20);
        doc.setColumnWidth(i+2,2,25);
        doc.setColumnWidth(i+3,3,200);

        if(i%10==0)
            emit setMakeBackUpFilemessageText(tr("Make HMI Log")+":"+QString::number(i+1)+"/"+QString::number(HMILogFileMessageList.length()));

    }


    QDateTime dateTime = QDateTime::currentDateTime();


    QString str=tr("Keyvia HMI Log")+dateTime.date().toString("yy-MM-dd") + dateTime.time().toString(" hh-mm-ss");

    doc.renameSheet("Sheet1",str);

    if(!doc.save())
        return false;

    QFile updatafilesh("/usr/updata/tarfile.sh");
    updatafilesh.open(QIODevice::WriteOnly);
    updatafilesh.write("cd /usr/updata\n");
    updatafilesh.write("tar -zcvf hmilog.tar.gz hmilog.xlsx\n");
    updatafilesh.write("rm -f /usr/local/hmilog.rar\n");
    updatafilesh.write("cp -f /usr/updata/hmilog.tar.gz /usr/local/hmilog.tar.gz\n");
    updatafilesh.write("chmod 777 /usr/local/hmilog.tar.gz\n");
    updatafilesh.close();

    QProcess::execute("sync");

    int ok=QProcess::execute("sh /usr/updata/tarfile.sh");

    if(ok!=0)
        return false;

    QString path="hmilog.tar.gz";

    emit setMakeBackUpFilemessageText("");
    emit setMakeBackUpFilemessageVisible(false);
    emit preScreenShotDoneSignal(path);

    return true;

}
void  KeyviaBackupHMIFiles::MakeScreenShotFile()
{

    typedef unsigned int UINT;
    typedef unsigned char UCHAR;
    UINT m_Width = 480, m_Height = 640;
    UINT i, j;
    char buf[m_Width*m_Height*2];
    short buf2[m_Width*m_Height];
    QFile fb0("/dev/fb0");
    fb0.open(QIODevice::ReadOnly);
    fb0.read(buf,sizeof(buf));
    fb0.close();
    BYTE sg_BHeader[54] = {
        0x42, 0x4D, 0x36, 0x58, 0x02, 0x00, 0x00, 0x00,  0x00, 0x00, 0x36, 0x00, 0x00, 0x00, 0x28, 0x00,
        0x00, 0x00, 0x40, 0x01, 0x00, 0x00, 0xF0, 0x00,  0x00, 0x00, 0x01, 0x00, 0x10, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x00,  0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };
    sg_BHeader[0x02] = (UCHAR)(m_Width * m_Height * 2 + 0x36) & 0xff;
    sg_BHeader[0x03] = (UCHAR)((m_Width * m_Height * 2 + 0x36) >> 8) & 0xff;
    sg_BHeader[0x04] = (UCHAR)((m_Width * m_Height * 2 + 0x36) >> 16) & 0xff;
    sg_BHeader[0x05] = (UCHAR)((m_Width * m_Height * 2 + 0x36) >> 24) & 0xff;
    sg_BHeader[0x12] = (UCHAR)m_Width & 0xff;
    sg_BHeader[0x13] = (UCHAR)(m_Width >> 8) & 0xff;
    sg_BHeader[0x14] = (UCHAR)(m_Width >> 16) & 0xff;
    sg_BHeader[0x15] = (UCHAR)(m_Width >> 24) & 0xff;
    sg_BHeader[0x16] = (UCHAR)m_Height & 0xff;
    sg_BHeader[0x17] = (UCHAR)(m_Height >> 8) & 0xff;
    sg_BHeader[0x18] = (UCHAR)(m_Height >> 16) & 0xff;
    sg_BHeader[0x19] = (UCHAR)(m_Height >> 24) & 0xff;

    unsigned short *p = (unsigned short *)buf;
    for(i = 0; i < m_Width; i++)
    {
        for(j = 0; j < m_Height; j++)
        {
            unsigned short *c = p + i * m_Height;
            unsigned short cc;
            cc = RGB565TO1555(*(c + j));
            buf2[(j) * (m_Width)+i]=cc;
        }
    }

    char *p2 = (char *)buf2;
    QByteArray imgtemp;
    imgtemp.resize(sizeof(sg_BHeader)+sizeof(buf));
    memcpy(imgtemp.data(),sg_BHeader,sizeof(sg_BHeader));
    memcpy(imgtemp.data()+sizeof(sg_BHeader),p2,sizeof(buf));

    QImage PixmapTempBmp;
    PixmapTempBmp.loadFromData(imgtemp,"bmp");

    QString path="screenShot.png";

   // QString path=QDateTime::currentDateTime().toString("yyyyMMddHHmmss")+".png";

    PixmapTempBmp.save("/usr/local/"+path,"png");

    emit preScreenShotDoneSignal(path);

}
/*********************************************************************************************
*函数名 : ReadBackupFileList
*函数功能描述 : 根据全局struct  TransparentBackupFiles  生成待备份文件列表
* struct KeyviaTransparentBackupStruct
* {
*     BYTE BackupFileListA;      //参数文件
*     BYTE BackupFileListB;      //主接线图
*     BYTE BackupFileListC;      //主程序和recovery
*     BYTE BackupTargetA;        //完全备份
*     BYTE BackupTargetB;        //增量备份
*     WORD MAXLENGTH;
*     BYTE bPrepared;
*     BYTE Reserve[24];
* };
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :20230629
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaBackupHMIFiles::ReadBackupFileList()
{
//根据报文创建备份文件列表
    backupList.clear();

    emit setMakeBackUpFilemessageText(tr("Read Backup File List"));
    emit setMakeBackUpFilemessageVisible(true);

    QCoreApplication::processEvents(QEventLoop::AllEvents, 999);//这句话仅仅是为了让液晶显示"Read Backup File List"

    if(TransparentBackupFiles.bBackupFileListA==1)
    {

        QFile BackupFileListPath(QDir::currentPath()+"/config/backupfilelist_l1.txt");//参数文件，为了不影响日志，参数文件里面没有加入日志备份

        if(!BackupFileListPath.exists())
        {
            TransparentBackupFiles.bPrepared=0x03;//读取列表失败

            emit setMakeBackUpFilemessageText(tr("Read file list A Error"));
            return;
        }

        if(true == BackupFileListPath.open(QIODevice::ReadOnly))
        {

            QByteArray path;
            while(!BackupFileListPath.atEnd())
            {
                path=BackupFileListPath.readLine();
                path=path.mid(0,path.length()-1);
                backupList.append(path);
            }
        }
    }

    if(TransparentBackupFiles.bBackupFileListB==1)
    {
        MakeMIMICfileList("/usr/local/mimic");
    }

    if(TransparentBackupFiles.bBackupFileListC==1)
    {

        QFile BackupFileListPath(QDir::currentPath()+"/config/backupfilelist_l3.txt");

        //文件丢失，报错
        if(!BackupFileListPath.exists())
        {
            TransparentBackupFiles.bPrepared=0x03;//读取列表失败
            emit setMakeBackUpFilemessageText(tr("Read file list C Error"));
            return;
        }

        if(true == BackupFileListPath.open(QIODevice::ReadOnly))
        {

            QByteArray path;
            while(!BackupFileListPath.atEnd())
            {
                path=BackupFileListPath.readLine();
                path=path.mid(0,path.length()-1);
                backupList.append(path);
            }
        }
    }

    emit setMakeBackUpFilemessageText(tr("Read Backup File List Finish"));

    //下一步，清理临时目录
    ClearUpdataFolder();

}
/*********************************************************************************************
*函数名 : ClearUpdataFolder
*函数功能描述 : 清理文件夹 /usr/local/updata/
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :20230629
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaBackupHMIFiles::ClearUpdataFolder()
{

    emit setMakeBackUpFilemessageText(tr("Clear Updata Folder"));

    //调用Linux shell清理路径，比QT自带的好用
    QFile updatafilesh("/usr/updata/deleteUpdateFiles.sh");
    updatafilesh.open(QIODevice::WriteOnly);

    updatafilesh.write("cd /usr/updata/file/ \n");
    updatafilesh.write("chmod 777 -R * \n");
    updatafilesh.write("rm -rf *\n");
    updatafilesh.close();


   QString chmod = QString("chmod 777 /usr/updata/deleteUpdateFiles.sh");
   QProcess::execute(chmod);


    int ok=QProcess::execute("sh /usr/updata/deleteUpdateFiles.sh");
    if(ok!=0)
    {
        TransparentBackupFiles.bPrepared=0x04;//删除文件失败

        emit setMakeBackUpFilemessageText(tr("Clear folder Error"));

        return;
    }

    emit setMakeBackUpFilemessageText(tr("Clear Updata Folder Finish"));

    //下一步，复制文件到制定路径
    CopyBackupFiles();


}
/*********************************************************************************************
*函数名 : MakeMIMICfileList
*函数功能描述 : 便利主接线图文件夹，并且添加文件列表
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :20230629
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaBackupHMIFiles::MakeMIMICfileList(QString path)
{

    emit setMakeBackUpFilemessageText(tr("Make Mimic File List "));

    /* 创建需要遍历目录的QDir */
    QDir fileDir(path);

    /* 设置过滤配置,只匹配文件 */
    fileDir.setFilter(QDir::Files|QDir::Dirs|QDir::NoDotAndDotDot);

    /* 返回目录中所有文件和目录的QFileInfo对象列表 */
    QFileInfoList fileInfoList = fileDir.entryInfoList();

    foreach(const QFileInfo &fileInfo, fileInfoList) {

        if(fileInfo.isDir())
        {
            MakeMIMICfileList(fileInfo.filePath());
        }
        else
        {
            QString fileName = fileInfo.filePath(); /* 文件名字 */
            fileName=fileName.mid(11,fileName.length());
            backupList.append(fileName);
        }
    }
}
/*********************************************************************************************
*函数名 : CopyBackupFiles
*函数功能描述 : 根据备份列表拷贝文件到指定目录
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :20230629
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaBackupHMIFiles::CopyBackupFiles()
{

        emit setMakeBackUpFilemessageText(tr("Copy Backup Files"));

        QFile updatafilesh("/usr/updata/copyUpdateFiles.sh");
        updatafilesh.open(QIODevice::WriteOnly);
        updatafilesh.write("cd /usr/updata/file\n");
//首先创建sh文件
        for(int i=0;i<backupList.length();i++)
        {
            //下边的代码是分离路径，并创建路径
            QString cmdString;
            int first=backupList.at(i).lastIndexOf("/");
            if(first!=-1)
            {
                QString DstfloderName=backupList.at(i).left(first);
                QString folderPath="/usr/updata/file/"+DstfloderName;

                QDir folder(folderPath);
                if(!folder.exists())
                {
                    folder.mkpath(folderPath);//没有路径首先创建路径
                }

            }

            //下边的代码是生成sh文件内容
            if((backupList.at(i)=="dcp3")||((backupList.at(i)=="recoverymode")))
            {
                QDir dir("/usr/mmcblk1p6/");//从备份文件夹读取，防止崩溃，程序启动时已经同步
                if(dir.exists())
                   cmdString="cp -f /usr/mmcblk1p6/usr/local/"+backupList.at(i)+" "+"/usr/updata/file/"+backupList.at(i)+"\n";
                else
                   cmdString="cp -f /usr/mmcblk1p7/usr/local/"+backupList.at(i)+" "+"/usr/updata/file/"+backupList.at(i)+"\n";
            }
            else
              cmdString="cp -f /usr/local/"+backupList.at(i)+" "+"/usr/updata/file/"+backupList.at(i)+"\n";//其他的参数从/usr/local文件夹里面读取


            updatafilesh.write(cmdString.toLatin1());
        }
        updatafilesh.close();

        QString chmod = QString("chmod 777 /usr/updata/copyUpdateFiles.sh");
        system(chmod.toLocal8Bit());

       // QProcess::execute("sh /usr/updata/copyUpdateFiles.sh");


//下边的代码功能：调用shell
        QProcess qProcess;
        qProcess.start("sh /usr/updata/copyUpdateFiles.sh");

        bool running=true;
        int count=1;

        while(running)
        {

            if(qProcess.exitStatus()==1)
                running=false;

            if(count>200)//超时时间200秒
            {
                running=false;
                TransparentBackupFiles.bPrepared=0x05;//拷贝文件失败
                qProcess.close();

                emit setMakeBackUpFilemessageText(tr("Copy Backup Files TimeOut"));
                return;
            }

            emit setMakeBackUpFilemessageText(tr("Copy Backup Files \nCost:")+QString::number(count++)+"s");

            if(qProcess.waitForFinished(1000))//每秒钟循环一次状态，刷新GUI上的计时
            {
                qProcess.readAll();
                running=false;
            }

        }

        qProcess.close();

        QString chmodUpdate = QString("touch /usr/updata/file/updatafile");
        system(chmodUpdate.toLocal8Bit());

        emit setMakeBackUpFilemessageText(tr("Copy Backup Files Done"));

        //创建升级树
        MakeUpdataTree();
}

/*********************************************************************************************
*函数名 : MakeUpdataTree
*函数功能描述 : 生成UpdataTree文件，UpdataTree文件每一行代表一个文件，前面是MD5值，后面是路径，中间用“   ”隔开
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :20230629
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaBackupHMIFiles::MakeUpdataTree()
{

    emit setMakeBackUpFilemessageText(tr("Make Update Tree"));


    QFile updatafilesh("/usr/updata/UpdataTree");
    updatafilesh.open(QIODevice::WriteOnly);

    //int count=1;

    for(int i=0;i<backupList.length();i++)
    {
        QString cmdString;


        QString synSrcPath="/usr/updata/file/"+backupList.at(i);
        QFile synSrc(synSrcPath);

        if(!synSrc.open(QIODevice::ReadOnly))
        {
            TransparentBackupFiles.bPrepared=0x06;//打开文件失败

            emit setMakeBackUpFilemessageText(tr("Open file Error"));
            return;
        }

        QByteArray baSrc = QCryptographicHash::hash(synSrc.readAll(), QCryptographicHash::Md5);
        synSrc.close();

        cmdString=baSrc.toHex()+"	"+"/usr/updata/file/"+backupList.at(i)+"\n";
        updatafilesh.write(cmdString.toLatin1());

    }
    updatafilesh.close();

    emit setMakeBackUpFilemessageText(tr("Make Update Tree Finish"));

    //压缩文件
    MakeUpdataTarGz();
}
/*********************************************************************************************
*函数名 : MakeUpdataTarGz
*函数功能描述 : 打包updata.tar.gz文件
*函数参数 :
*函数返回值 : void
*作者 :DCL
*函数创建日期 :20230629
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaBackupHMIFiles::MakeUpdataTarGz()
{

        emit setMakeBackUpFilemessageText(tr("Make updata.tar.gz"));

        QFile updatafilesh("/usr/updata/compress.sh");
        updatafilesh.open(QIODevice::WriteOnly);

        updatafilesh.write("cd /usr/updata/\n");
        updatafilesh.write("tar -zcvf updata.tar.gz file UpdataTree\n");
        updatafilesh.write("rm -f  /usr/updata/UpdataTree\n");
        updatafilesh.close();


       QString chmod = QString("chmod 777 /usr/updata/compress.sh");
       QProcess::execute(chmod);

//       QProcess::execute("sh /usr/updata/compress.sh");


       QProcess qProcess;
       qProcess.start("sh /usr/updata/compress.sh");

       bool running=true;
       int count=1;

       while(running)
       {

           if(qProcess.exitStatus()==1)
               running=false;

           if(count>200)//超时时间200秒
           {
               running=false;
               TransparentBackupFiles.bPrepared=0x05;//拷贝文件失败
               qProcess.close();

               emit setMakeBackUpFilemessageText(tr("Make updata.tar.gz TimeOut"));
               return;
           }

           emit setMakeBackUpFilemessageText(tr("Make updata.tar.gz\nCost:")+QString::number(count++)+"s");

           if(qProcess.waitForFinished(1000))//每秒循环一次，刷新主页计时
           {
               qProcess.readAll();
               running=false;
           }
       }

       qProcess.close();

    TransparentBackupFiles.bPrepared=1;//准备好
    emit setMakeBackUpFilemessageText(tr("Make updata.tar.gz finish"));
}
void  KeyviaBackupHMIFiles::MakeCloneData()
{
    frameList.clear();

    pcloneParaStatus.bCompressFile=false;
    pcloneParaStatus.activeArea=0;
    pcloneParaStatus.wComSETRowCount=0;
    pcloneParaStatus.timeout=0;

    memset(&pcloneParaStatus,0,sizeof(cloneParaStatus));

    if(uRemoteCloneSet.bEnableSettings)
    {
        pcloneParaStatus.bNeedComSET=true;
        pcloneParaStatus.bNeedActiveSETArea=true;
        pcloneParaStatus.bNeedCurrentSET=true;
    }

    if(uRemoteCloneSet.bEnableSettingsFromAllGroup)
    {
        pcloneParaStatus.bNeedComSET=true;
        pcloneParaStatus.bNeedActiveSETArea=true;
        pcloneParaStatus.bNeedALLSET=true;
        memset(pcloneParaStatus.bGetSettingGroup,0,8);
    }

    if(uRemoteCloneSet.bEnableEnergy)
        pcloneParaStatus.bNeedEnergy=true;

    if(uRemoteCloneSet.bEnableAIRange)
        pcloneParaStatus.bNeedAIRange=true;

    if(uRemoteCloneSet.bEnableAIMap)
        pcloneParaStatus.bNeedAIMap=true;

    if(uRemoteCloneSet.bEnableAIManualCalibration)
        pcloneParaStatus.bNeedAIManual=true;

    if(uRemoteCloneSet.bEnableAOChannelRange)
        pcloneParaStatus.bNeedAOChannelRange=true;

    if(uRemoteCloneSet.bEnableAOCalibration)
        pcloneParaStatus.bNeedAOCalibration=true;

    if(uRemoteCloneSet.bEnableDigitalInput)
        pcloneParaStatus.bNeedDigitalInput=true;

    if(uRemoteCloneSet.bEnableRemoteControl)
        pcloneParaStatus.bNeedRemoteControl=true;

    if(uRemoteCloneSet.bEnableLRControl)
        pcloneParaStatus.bNeedLRControl=true;

    if(uRemoteCloneSet.bEnableMimic)
        pcloneParaStatus.bNeedMimic=true;

    if(uRemoteCloneSet.bEnableETHCFG)
        pcloneParaStatus.bNeedETHCFG=true;

    if(uRemoteCloneSet.bEnableSerial)
        pcloneParaStatus.bNeedSerial=true;

    if(uRemoteCloneSet.bEnableSNTP)
        pcloneParaStatus.bNeedSNTP=true;

    if(uRemoteCloneSet.bEnableFLoc)
        pcloneParaStatus.bNeedFLoc=true;

    if(uRemoteCloneSet.bEnableModbusMap)
        pcloneParaStatus.bNeedModbusMap=true;

    if(uRemoteCloneSet.bEnableDeviceAddress)
        pcloneParaStatus.bNeedDeviceAddress=true;

    bStartCloneDataTask=true;

}

void KeyviaBackupHMIFiles::getDeviceAddress()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCOMMADDRESS;
    message.data[0] = 3;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendModbusMap=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(17,20,false);

}





void KeyviaBackupHMIFiles::getModbusMap()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCOMMADDRESS;
    message.data[0] = 13;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendModbusMap=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(16,20,false);

}

void KeyviaBackupHMIFiles::getFLoc()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCOMMADDRESS;
    message.data[0] = 0x13;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendFLoc=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(15,20,false);

}


void KeyviaBackupHMIFiles::getSNTP()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCOMMADDRESS;
    message.data[0] = 0x10;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendSNTP=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(14,20,false);

}


void KeyviaBackupHMIFiles::getSerial()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCOMMADDRESS;
    message.data[0] = 5;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendSerial=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(13,20,false);

}

void KeyviaBackupHMIFiles::getETHCFG()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCOMMADDRESS;
    message.data[0] = 7;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendETHCFG=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(12,20,false);

}
void KeyviaBackupHMIFiles::handETHCFG(TRXMessage message)
{

    QByteArray data = message.data;
    BYTE parameter = data[13];

    //网卡端口配置
    if (0x20 == (data[10]&0x20))
    {
        if((0x07 == parameter))
        {
            pcloneParaStatus.bFaultETHCFG=true;
            pcloneParaStatus.bNeedETHCFG=false;
            sendCloneProgressBarValueSignaltoMainwindow(12,100,true);
        }
        if((0x05 == parameter))
        {
            pcloneParaStatus.bFaultSerial=true;
            pcloneParaStatus.bNeedSerial=false;
            sendCloneProgressBarValueSignaltoMainwindow(13,100,true);
        }
        if((0x10 == parameter))
        {
            pcloneParaStatus.bFaultSNTP=true;
            pcloneParaStatus.bNeedSNTP=false;
            sendCloneProgressBarValueSignaltoMainwindow(14,100,true);
        }
        if((0x13 == parameter))
        {
            pcloneParaStatus.bFaultFLoc=true;
            pcloneParaStatus.bNeedFLoc=false;
            sendCloneProgressBarValueSignaltoMainwindow(15,100,true);
        }
        if((13 == parameter))
        {
            pcloneParaStatus.bFaultModbusMap=true;
            pcloneParaStatus.bNeedModbusMap=false;
            sendCloneProgressBarValueSignaltoMainwindow(16,100,true);
        }
        if((3 == parameter))
        {
            pcloneParaStatus.bFaultDeviceAddress=true;
            pcloneParaStatus.bNeedDeviceAddress=false;
            sendCloneProgressBarValueSignaltoMainwindow(17,100,true);
        }

        return;
    }



    if((0x07 == parameter))
    {
        QByteArray cacheETHCFG = data.mid(14, data.size() - 14 -1);
        creatSetCommMessage(cacheETHCFG,0x7);
        pcloneParaStatus.timeout=0;
        pcloneParaStatus.bSendETHCFG=false;
        pcloneParaStatus.bNeedETHCFG=false;
        pcloneParaStatus.bFinishETHCFG=true;

        sendCloneProgressBarValueSignaltoMainwindow(12,100,false);
    }

    if((0x05 == parameter))
    {
        QByteArray cacheSerial = data.mid(14, data.size() - 14 -1);
        creatSetCommMessage(cacheSerial,0x5);
        pcloneParaStatus.timeout=0;
        pcloneParaStatus.bSendSerial=false;
        pcloneParaStatus.bFinishSerial=true;
        pcloneParaStatus.bNeedSerial=false;
        sendCloneProgressBarValueSignaltoMainwindow(13,100,false);
    }

    if((0x10 == parameter))
    {
        QByteArray cacheSNTP = data.mid(14, data.size() - 14 -1);
        creatSetCommMessage(cacheSNTP,0x10);
        pcloneParaStatus.timeout=0;
        pcloneParaStatus.bSendSNTP=false;
        pcloneParaStatus.bFinishSNTP=true;
        pcloneParaStatus.bNeedSNTP=false;
        sendCloneProgressBarValueSignaltoMainwindow(14,100,false);
    }

    if((0x13 == parameter))
    {
        QByteArray cacheFLOC = data.mid(14, data.size() - 14 -1);
        creatSetCommMessage(cacheFLOC,0x13);
        pcloneParaStatus.timeout=0;
        pcloneParaStatus.bSendFLoc=false;
        pcloneParaStatus.bFinishFLoc=true;
        pcloneParaStatus.bNeedFLoc=false;
        sendCloneProgressBarValueSignaltoMainwindow(15,100,false);
    }

    if((13 == parameter))
    {
        QByteArray cacheModbusMap = data.mid(14, data.size() - 14 -1);
        creatSetCommMessage(cacheModbusMap,13);
        pcloneParaStatus.timeout=0;
        pcloneParaStatus.bSendModbusMap=false;
        pcloneParaStatus.bFinishModbusMap=true;
        pcloneParaStatus.bNeedModbusMap=false;
        sendCloneProgressBarValueSignaltoMainwindow(16,100,false);
    }

    if((3 == parameter))
    {
        QByteArray cacheDeviceAddress = data.mid(14, data.size() - 14 -1);
        creatSetCommMessage(cacheDeviceAddress,3);
        pcloneParaStatus.timeout=0;
        pcloneParaStatus.bSendDeviceAddress=false;
        pcloneParaStatus.bFinishDeviceAddress=true;
        pcloneParaStatus.bNeedDeviceAddress=false;
        sendCloneProgressBarValueSignaltoMainwindow(17,100,false);
    }
}


void KeyviaBackupHMIFiles::handSetCommValue(TRXMessage message)
{
    QByteArray data = message.data;
    BYTE parameter = data[13];



    if((0x07 == parameter))
    {
        if(0x20 == (data[10]&0x20))
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save ETH CFG failed.Please check."));
        }
        else
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save ETH CFG successfully."));
        }
    }
    if((0x05 == parameter))
    {
        if(0x20 == (data[10]&0x20))
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save Serial failed.Please check."));
        }
        else
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save Serial successfully."));
        }
    }
    if((0x10 == parameter))
    {
        if(0x20 == (data[10]&0x20))
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save SNTP failed.Please check."));
        }
        else
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save SNTP successfully."));
        }
    }
    if((13 == parameter))
    {
        if(0x20 == (data[10]&0x20))
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save ModBus Mapping failed.Please check."));
        }
        else
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save ModBus Mapping successfully."));
        }
    }
    if((0x13 == parameter))
    {
        if(0x20 == (data[10]&0x20))
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save Fault Location failed.Please check."));
        }
        else
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save Fault Location successfully."));
        }
    }
    if((3 == parameter))
    {
        if(0x20 == (data[10]&0x20))
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save Device Address failed.Please check."));
        }
        else
        {
            sendCloneNoteStrSignaltoMainwindow(tr("Save Device Address successfully."));
        }
    }
}

void KeyviaBackupHMIFiles::creatSetCommMessage(QByteArray cache,BYTE parameter)
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCOMMADDRESS;
    message.data[0] = parameter;
    message.data.append(cache);

    frameList.append(message);
}



bool KeyviaBackupHMIFiles::creatHMIBackupFiles()
{


    sendCloneProgressBarValueSignaltoMainwindow(11,5,false);

    QDir updatafolder("/usr/updata/file/");
    updatafolder.removeRecursively();
    updatafolder.mkpath("/usr/updata/file/");


    fileNameList.clear();
    QTime delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }
    QDir lcdinifolder("/usr/updata/file/config/");
    if(!lcdinifolder.mkpath("/usr/updata/file/config/"))
    {
        return false;
    }

    QFile lcdini("/usr/local/config/lcd.ini");
    if(!lcdini.copy("/usr/updata/file/config/lcd.ini"))
    {
        return false;
    }
    fileNameList.append("/usr/updata/file/config/lcd.ini");

    QDir laninifolder("/usr/updata/file/config/Lan");
    if(!laninifolder.mkpath("/usr/updata/file/config/Lan/"))
    {
        return false;
    }
    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }
    QFile lanini("/usr/local/config/Lan/language.ind");
    if(!lanini.copy("/usr/updata/file/config/Lan/language.ind"))
    {
        return false;
    }
    fileNameList.append("/usr/updata/file/config/Lan/language.ind");


    QFile qmFile(QString("/usr/local/config/Lan/lang_") + qByteArrayCurrentLanguage + ".qm");
    if(qmFile.copy("/usr/updata/file/config/Lan/lang_"+ qByteArrayCurrentLanguage + ".qm"))
    {
        fileNameList.append("/usr/updata/file/config/Lan/lang_"+ qByteArrayCurrentLanguage + ".qm");
    }

    QDir mimicfolder("/usr/updata/file/mimic/");
    if(!mimicfolder.mkpath("/usr/updata/file/mimic/"))
    {
        return false;
    }

    QFile mimic("/usr/local/mimic/currentUseMimic.ind");
    if(!mimic.copy("/usr/updata/file/mimic/currentUseMimic.ind"))
    {
        return false;
    }
    fileNameList.append("/usr/updata/file/mimic/currentUseMimic.ind");
    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }
    QFile keymimic("/usr/local/mimic/KeyMimic.ind");
    if(!keymimic.copy("/usr/updata/file/mimic/KeyMimic.ind"))
    {
        return false;
    }
    fileNameList.append("/usr/updata/file/mimic/KeyMimic.ind");

    QDir tslibfolder("/usr/updata/file/tslib1.7/etc/");
    if(!tslibfolder.mkpath("/usr/updata/file/tslib1.7/etc/"))
    {
        return false;
    }
    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }

    sendCloneProgressBarValueSignaltoMainwindow(11,25,false);


    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }
    QFile updatatree("/usr/updata/UpdataTree");
    if(updatatree.exists())
    {
        updatatree.remove();
    }



    QDir updataMimicfolder("/usr/updata/file/mimic/"+strCurrentMimicName);
    updataMimicfolder.removeRecursively();
    if(!updataMimicfolder.mkpath("/usr/updata/file/mimic/"+strCurrentMimicName))
    {
        return false;
    }
    delayTime = QTime::currentTime().addMSecs(10);
    while( QTime::currentTime() < delayTime)
    {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
    }

    if(!copyDir("/usr/local/mimic/"+strCurrentMimicName,"/usr/updata/file/mimic/"+strCurrentMimicName, true))
    {
        return false;
    }

    sendCloneProgressBarValueSignaltoMainwindow(11,35,false);

    QDir updatapublicfolder("/usr/local/mimic/public/");
    if(updatapublicfolder.exists())
    {
        QDir updatapublicfolder2("/usr/updata/file/mimic/public/");
        if(!updatapublicfolder2.exists())
            updatapublicfolder2.mkpath("/usr/updata/file/mimic/public/");

        if(!copyDir("/usr/local/mimic/public/","/usr/updata/file/mimic/public/", true))
        {
            return false;
        }
    }

    QDir updataprivatefolder("/usr/local/mimic/private/");
    if(updataprivatefolder.exists())
    {
        QDir updataprivatefolder2("/usr/updata/file/mimic/private/");
        if(!updataprivatefolder2.exists())
            updataprivatefolder2.mkpath("/usr/updata/file/mimic/private/");

        if(!copyDir("/usr/local/mimic/private/","/usr/updata/file/mimic/private/", true))
        {
            return false;
        }
    }


    QFile mimicPNG1("/usr/local/mimic/"+strCurrentMimicName+".PNG");
    if(mimicPNG1.exists())
    {
        if(!mimicPNG1.copy("/usr/updata/file/mimic/"+strCurrentMimicName+".PNG"))
        {
            return false;
        }
        fileNameList.append("/usr/updata/file/mimic/"+strCurrentMimicName+".PNG");
    }
    else
    {
        QFile mimicPNG2("/usr/local/mimic/"+strCurrentMimicName+".png");
        if(!mimicPNG2.copy("/usr/updata/file/mimic/"+strCurrentMimicName+".png"))
        {
            return false;
        }
        fileNameList.append("/usr/updata/file/mimic/"+strCurrentMimicName+".png");
    }


    sendCloneProgressBarValueSignaltoMainwindow(11,45,false);

    QByteArray md5;
    updatatree.open(QIODevice::ReadWrite);

    for(int i=0;i<fileNameList.length();i++)
    {
        QFile file(fileNameList[i]);
        file.open(QIODevice::ReadOnly);
        QTime delayTime = QTime::currentTime().addMSecs(10);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
        }
        md5= QCryptographicHash::hash(file.readAll(), QCryptographicHash::Md5);
        file.close();
        updatatree.write(md5.toHex()+"\t"+fileNameList[i].toLatin1()+"\n");
    }

    updatatree.close();

    sendCloneProgressBarValueSignaltoMainwindow(11,60,false);

    QProcess::execute("sync");

    QFile updatafile("/usr/updata/file/updatafile");
    updatafile.open(QIODevice::ReadWrite);
    updatafile.close();

    QFile updatafilesh("/usr/updata/tarfile.sh");
    updatafilesh.open(QIODevice::WriteOnly);
    updatafilesh.write("cd /usr/updata\n");
    updatafilesh.write("tar -zcvf hmibackup.tar.gz file UpdataTree\n");
    updatafilesh.close();

    QProcess::execute("sync");

    int ok=QProcess::execute("sh /usr/updata/tarfile.sh");

    sendCloneProgressBarValueSignaltoMainwindow(11,70,false);

    if(ok!=0)
        return false;

    updatafilesh.remove();
    updatatree.remove();

    return true;

}


bool KeyviaBackupHMIFiles::copyDir(const QString &source, const QString &destination, bool override)
{

    QDir directory(source);
    if (!directory.exists())
    {
        return false;
    }


    QString srcPath = QDir::toNativeSeparators(source);
    if (!srcPath.endsWith(QDir::separator()))
        srcPath += QDir::separator();
    QString dstPath = QDir::toNativeSeparators(destination);
    if (!dstPath.endsWith(QDir::separator()))
        dstPath += QDir::separator();


    bool error = false;
    QStringList fileNames = directory.entryList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden);
    for (QStringList::size_type i=0; i != fileNames.size(); ++i)
    {
        QString fileName = fileNames.at(i);
        QString srcFilePath = srcPath + fileName;
        QString dstFilePath = dstPath + fileName;
        QFileInfo fileInfo(srcFilePath);

        if(fileInfo.suffix()=="back")
            continue;
        if(fileInfo.suffix()=="bak")
            continue;

        QTime delayTime = QTime::currentTime().addMSecs(10);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 9);
        }

        if (fileInfo.isFile() || fileInfo.isSymLink())
        {
            if (override)
            {
                QFile::setPermissions(dstFilePath, QFile::WriteOwner);
            }
            QFile::copy(srcFilePath, dstFilePath);
            fileNameList.append(dstFilePath);
        }
        else if (fileInfo.isDir())
        {
            QDir dstDir(dstFilePath);
            dstDir.mkpath(dstFilePath);
            if (!copyDir(srcFilePath, dstFilePath, override))
            {
                error = true;
            }
        }
    }

    return !error;
}


void KeyviaBackupHMIFiles::getLRControl()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETREMOTELOCALCONTROLMODE;
    message.data[0] = 0x09;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendLRControl=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(10,20,false);

}
void KeyviaBackupHMIFiles::handLRControl(TRXMessage message)
{

    QByteArray data = message.data;

    if (0x20 == (data[10]&0x20))
    {
        pcloneParaStatus.bFaultLRControl=true;
        pcloneParaStatus.bNeedLRControl=false;
        sendCloneProgressBarValueSignaltoMainwindow(10,100,true);
        return;
    }
    bHaveGetControlModeLocalRemote = true;

    QByteArray cacheLRControl;

    cacheLRControl.resize(1);
    cacheLRControl[0]=data[13];

    creatLRControlMessage(cacheLRControl);

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendLRControl=false;
    pcloneParaStatus.bFinishLRControl=true;
    pcloneParaStatus.bNeedLRControl=false;

    sendCloneProgressBarValueSignaltoMainwindow(10,100,false);


}

void KeyviaBackupHMIFiles::creatLRControlMessage(QByteArray cacheLRControl)
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETREMOTELOCALCONTROLMODE;

    message.data.resize(4);
    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(moduleobject->m_ParaConfigTable.wBOCount);
    message.data[3] = HIBYTE(moduleobject->m_ParaConfigTable.wBOCount);
    message.data.append(cacheLRControl);

    frameList.append(message);
}
void KeyviaBackupHMIFiles::handSetLRControlValue(TRXMessage message)
{
    QByteArray data = message.data;
    if (0x20 == (data[10]&0x20))
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save LR Control failed."));
    }
    else
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save LR Control successfully."));
    }
}


void KeyviaBackupHMIFiles::getRemoteControl()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETRCATTRIBUTE;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendRemoteControl=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(9,20,false);

}
void KeyviaBackupHMIFiles::handRemoteControl(TRXMessage message)
{

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13], data[14]);
    WORD wCount = MAKEWORD(data[15], data[16]);

    if ((wCount+ wStart > moduleobject->m_ParaConfigTable.wBOCount) || (0x20 == (data[10]&0x20)))
    {
        pcloneParaStatus.bFaultRemoteControl=true;
        pcloneParaStatus.bNeedRemoteControl=false;
        sendCloneProgressBarValueSignaltoMainwindow(9,100,true);
        return;
    }


    QByteArray cacheRemoteControl = data.mid(17, data.size() - 17 -1);

    creatRemoteControlMessage(cacheRemoteControl);

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendRemoteControl=false;
    pcloneParaStatus.bFinishRemoteControl=true;
    pcloneParaStatus.bNeedRemoteControl=false;

    sendCloneProgressBarValueSignaltoMainwindow(9,100,false);

}



void KeyviaBackupHMIFiles::creatRemoteControlMessage(QByteArray cacheRemoteControl)
{
    WORD wRCRowCount = moduleobject->m_ParaConfigTable.wBOCount;

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETRCATTRIBUTE;
    message.data.resize(4);
    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wRCRowCount);
    message.data[3] = HIBYTE(wRCRowCount);
    message.data.append(cacheRemoteControl);

    frameList.append(message);
}
void KeyviaBackupHMIFiles::handSetRemoteControlValue(TRXMessage message)
{
    QByteArray data = message.data;
    if (0x20 == (data[10]&0x20))
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save Remote Control failed."));
    }
    else
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save Remote Control successfully."));
    }
}

void KeyviaBackupHMIFiles::getDigitalInput()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETBIPARAM;


    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendDigitalInput=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(8,20,false);

}
void KeyviaBackupHMIFiles::handDigitalInput(TRXMessage message)
{

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13], data[14]);

    if ((0x20 == (data[10]&0x20)))
    {
        pcloneParaStatus.bFaultDigitalInput=true;
        pcloneParaStatus.bNeedDigitalInput=false;
        sendCloneProgressBarValueSignaltoMainwindow(8,100,true);
        return;
    }

    if (wStart == 0)
    {
        cacheBIParamData.clear();
    }

    cacheBIParamData += data.mid(17, data.size() - 17 -1);

    if (((data[8] & 0x40) == 0x40) || ((data[8] & 0xC0) == 0xC0))
    {
        pcloneParaStatus.timeout=0;
        pcloneParaStatus.bSendDigitalInput=false;
        pcloneParaStatus.bFinishDigitalInput=true;
        pcloneParaStatus.bNeedDigitalInput=false;

        sendCloneProgressBarValueSignaltoMainwindow(8,100,false);
    }

}


void KeyviaBackupHMIFiles::creatDigitalInputMessage()
{

    int wBIRowCount= moduleobject->KF130_BIList.length();

    if (wBIRowCount <= PREFRAME_MAXCOUNT)
    {
        setDigitalInputMessage(0, wBIRowCount,false);
    }
    else
    {
        for(int i=0;i<wBIRowCount;i+=PREFRAME_MAXCOUNT)
        {
            if((wBIRowCount-i)>=wBIRowCount)
              setDigitalInputMessage(i,wBIRowCount,true);
            else
              setDigitalInputMessage(i,wBIRowCount-i,true);
        }
    }


}

void KeyviaBackupHMIFiles::setDigitalInputMessage(WORD start, WORD count,bool isBIParamMultiFrame)
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETBIPARAM;
    message.data[0] = LOBYTE(start);
    message.data[1] = HIBYTE(start);
    message.data[2] = LOBYTE(count);
    message.data[3] = HIBYTE(count);

    int wBIRowCount= moduleobject->KF130_BIList.length();

    if ((true == isBIParamMultiFrame))
    {
        if ((start == 0))
            message.reserve1 = 0x80;
        else if ((start + count == wBIRowCount))
            message.reserve1 = 0x40;
        else
            message.reserve1 = 0x00;
    }
    else if ((false == isBIParamMultiFrame))
    {
        message.reserve1 = 0xC0;
    }

    message.data.append(cacheBIParamData.mid(start*4,count*4));

    frameList.append(message);
}
void KeyviaBackupHMIFiles::handSetDigitalInputValue(TRXMessage message)
{
    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13], data[14]);
    WORD wCount = MAKEWORD(data[15], data[16]);

    int wBIRowCount= moduleobject->KF130_BIList.length();

    if (0x20 == (data[10]&0x20))
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save Digital Input failed."));
        return;
    }

    if (wStart + wCount == wBIRowCount)
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save DigitalInput successfully."));
    }
}

void KeyviaBackupHMIFiles::getAOCalibration()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCHNNELAUTO;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendAOCalibration=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(7,20,false);

}
void KeyviaBackupHMIFiles::handAOCalibration(TRXMessage message)
{

    QByteArray data = message.data;

    if ((0x20 == (data[10]&0x20)))
    {
        pcloneParaStatus.bFaultAOCalibration=true;
        pcloneParaStatus.bNeedAOCalibration=false;
        sendCloneProgressBarValueSignaltoMainwindow(7,100,true);
         return;
    }

    QByteArray cacheAOChannelAuto = data.mid(17, data.size() - 17 -1);

    creatAOCalibrationMessage(cacheAOChannelAuto);

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendAOCalibration=false;
    pcloneParaStatus.bFinishAOCalibration=true;
    pcloneParaStatus.bNeedAOCalibration=false;

    sendCloneProgressBarValueSignaltoMainwindow(7,100,false);

}

void KeyviaBackupHMIFiles::creatAOCalibrationMessage(QByteArray cacheAOChannelAuto)
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCHNNELAUTO;
    message.data.append(cacheAOChannelAuto);

    frameList.append(message);
}
void KeyviaBackupHMIFiles::handSetAOCalibrationValue(TRXMessage message)
{

    QByteArray data = message.data;

    if ((0x20 == (data[10]&0x20)))
    {
         sendCloneNoteStrSignaltoMainwindow(tr("Save AO Calibration failed."));
         return;
    }
    sendCloneNoteStrSignaltoMainwindow(tr("Save AO Calibration successfully."));

}

void KeyviaBackupHMIFiles::getAOChannelRange()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETOUTCHNNELPARAM;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendAOChannelRange=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(6,20,false);

}
void KeyviaBackupHMIFiles::handAOChannelRangel(TRXMessage message)
{

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13],data[14]);
    WORD wCount = MAKEWORD(data[15],data[16]);

    if ((0x20 == (data[10]&0x20))|| (wStart + wCount > moduleobject->m_T130_RelayDispTable.wOutChannelCount))
    {
        pcloneParaStatus.bFaultAOChannelRange=true;
        pcloneParaStatus.bNeedAOChannelRange=false;
        sendCloneProgressBarValueSignaltoMainwindow(6,100,true);
         return;
    }


    QByteArray cacheAOChannelRange = data.mid(17, data.size() - 17 -1);

    creatAOChannelRangeMessage(cacheAOChannelRange);


    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendAOChannelRange=false;
    pcloneParaStatus.bFinishAOChannelRange=true;
    pcloneParaStatus.bNeedAOChannelRange=false;

    sendCloneProgressBarValueSignaltoMainwindow(6,100,false);

}

void KeyviaBackupHMIFiles::creatAOChannelRangeMessage(QByteArray cacheEnergyData)
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETOUTCHNNELPARAM;
    message.data.resize(4);
    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(moduleobject->m_T130_RelayDispTable.wOutChannelCount);
    message.data[3] = HIBYTE(moduleobject->m_T130_RelayDispTable.wOutChannelCount);
    message.data.append(cacheEnergyData);

    frameList.append(message);
}
void KeyviaBackupHMIFiles::handSetAOChannelRangeValue(TRXMessage message)
{
    QByteArray data = message.data;
//    WORD wStart = MAKEWORD(data[13],data[14]);
//    WORD wCount = MAKEWORD(data[15],data[16]);

    if (0x20 == (data[10]&0x20))
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save AO Channel Range failed."));
        return;
    }

    sendCloneNoteStrSignaltoMainwindow(tr("Save AO Channel Range successfully."));
}



void  KeyviaBackupHMIFiles::getAIManual()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETINCHNNELMANUAL;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendAIManualMessage=true;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(5,20,false);

}
void  KeyviaBackupHMIFiles::handAIManual(TRXMessage message)
{

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13], data[14]);
    WORD wCount = MAKEWORD(data[15], data[16]);

    if ((wStart != 0)|| (wCount != moduleobject->m_T130_RelayDispTable.wInChannelCount) || (0x20 == (data[10]&0x20)))
    {
        pcloneParaStatus.bFaultAIManualMessage=true;
        pcloneParaStatus.bNeedAIManual=false;
        sendCloneProgressBarValueSignaltoMainwindow(5,100,true);
        return;
    }


    QByteArray cacheAIRManual = data.mid(17, data.size() - 17 -1);

    creatAIManualMessage(cacheAIRManual);

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendAIManualMessage=false;
    pcloneParaStatus.bFinishAIManualMessage=true;
    pcloneParaStatus.bNeedAIManual=false;

    sendCloneProgressBarValueSignaltoMainwindow(5,100,false);

}

void  KeyviaBackupHMIFiles::creatAIManualMessage(QByteArray cacheAIRManual)
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETINCHNNELMANUAL;
    message.data.resize(4);
    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(moduleobject->m_T130_RelayDispTable.wInChannelCount);
    message.data[3] = HIBYTE(moduleobject->m_T130_RelayDispTable.wInChannelCount);
    message.data.append(cacheAIRManual);

    frameList.append(message);
}
void  KeyviaBackupHMIFiles::handSetAIManualValue(TRXMessage message)
{
    QByteArray data = message.data;

    WORD wStart = MAKEWORD(data[13], data[14]);
    WORD wCount = MAKEWORD(data[15], data[16]);

    if ((wStart != 0)|| (wCount != moduleobject->m_T130_RelayDispTable.wInChannelCount) || (0x20 == (data[10]&0x20)))
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save failed.Please check."));
        return;
    }

     sendCloneNoteStrSignaltoMainwindow(tr("Save successfully."));

}



void  KeyviaBackupHMIFiles::getAIMap()
{

        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCHANNELCHOSE;

        pcloneParaStatus.timeout=0;
        pcloneParaStatus.bSendAIMapMessage=true;

        emit sendCloneMessage(message);
        sendCloneProgressBarValueSignaltoMainwindow(4,20,false);

}

void  KeyviaBackupHMIFiles::handAIMap(TRXMessage message)
{

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13], data[14]);

    if ((wStart != 0)|| (0x20 == (data[10]&0x20)))
    {
        pcloneParaStatus.bFinishAIMapMessage=true;
        pcloneParaStatus.bNeedAIMap=false;
        sendCloneProgressBarValueSignaltoMainwindow(4,100,true);
        return;
    }

    QByteArray cacheAIRMap = data.mid(17, data.size() - 17 -1);

    creatAIMapMessage(cacheAIRMap);

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendAIMapMessage=false;
    pcloneParaStatus.bFinishAIMapMessage=true;
    pcloneParaStatus.bNeedAIMap=false;

    sendCloneProgressBarValueSignaltoMainwindow(4,100,false);

}

void  KeyviaBackupHMIFiles::creatAIMapMessage(QByteArray cacheAIRMap)
{

    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int count = 0;

    while(i.hasNext())
    {
        rmDisp = i.next();

        if (0x10 != (rmDisp.dwCtrlWord & 0x10))
        {
            break;
        }

        count++;
    }
    WORD wAIMapRowCount = count;


    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCHANNELCHOSE;
    message.data.resize(4);
    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wAIMapRowCount);
    message.data[3] = HIBYTE(wAIMapRowCount);

    message.data.append(cacheAIRMap);

    frameList.append(message);

}
void  KeyviaBackupHMIFiles::handSetAIMapValue(TRXMessage message)
{

    QByteArray data = message.data;
    if (0x20 == (data[10]&0x20))
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save failed.Please check."));
        return;
    }

    if(!bAnalysisDispFile)
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Disp File is Not ready"));
        return;
    }

    sendCloneNoteStrSignaltoMainwindow(tr("Save AI Map successfully"));
}





void  KeyviaBackupHMIFiles::getAIRange()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETINCHNNELRANGE;

    emit sendCloneMessage(message);
    sendCloneProgressBarValueSignaltoMainwindow(3,20,false);

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendAIMessage=true;
}

void  KeyviaBackupHMIFiles::handAIRange(TRXMessage message)
{
    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13], data[14]);

    if ((wStart != 0)|| (0x20 == (data[10]&0x20)))
    {
        pcloneParaStatus.bFaultAIMessage=true;
        pcloneParaStatus.bNeedAIRange=false;
        sendCloneProgressBarValueSignaltoMainwindow(3,100,true);
        return;
    }

    QByteArray cacheAIRange = data.mid(17, data.size() - 17 -1);

    creatAIRangeMessage(cacheAIRange);

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendAIMessage=false;
    pcloneParaStatus.bFinishAIMessage=true;
    pcloneParaStatus.bNeedAIRange=false;

    sendCloneProgressBarValueSignaltoMainwindow(3,100,false);
}

void  KeyviaBackupHMIFiles::creatAIRangeMessage(QByteArray cacheAIRange)
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETINCHNNELRANGE;

    message.data.resize(4);
    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(moduleobject->m_T130_RelayDispTable.wInChannelCount);
    message.data[3] = HIBYTE(moduleobject->m_T130_RelayDispTable.wInChannelCount);
    message.data.append(cacheAIRange);

    frameList.append(message);
}
void  KeyviaBackupHMIFiles::handSetAIRangeValue(TRXMessage message)
{

    QByteArray data = message.data;

    WORD wStart = MAKEWORD(data[13], data[14]);
    WORD wCount = MAKEWORD(data[15], data[16]);

    if ((wStart != 0)|| (wCount != moduleobject->m_T130_RelayDispTable.wInChannelCount) || (0x20 == (data[10]&0x20)))
        sendCloneNoteStrSignaltoMainwindow(tr("Save AI Range failed."));

    else
      sendCloneNoteStrSignaltoMainwindow(tr("Save AI Range successfully."));

}



void  KeyviaBackupHMIFiles::getEnergy()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCI;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(moduleobject->m_ParaConfigTable.wCICount);
    message.data[3] = HIBYTE(moduleobject->m_ParaConfigTable.wCICount);

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendEnergyMessage=true;

    emit sendCloneMessage(message);

    sendCloneProgressBarValueSignaltoMainwindow(2,20,false);

}

void  KeyviaBackupHMIFiles::handEnergy(TRXMessage message)
{

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13], data[14]);
    WORD wCount = MAKEWORD(data[15], data[16]);

    if ((wStart != 0)|| (wCount != moduleobject->m_ParaConfigTable.wCICount) || (0x20 == (data[10]&0x20)))
    {
        pcloneParaStatus.bFaultEnergyMessage=true;
        pcloneParaStatus.bNeedEnergy=false;
        sendCloneProgressBarValueSignaltoMainwindow(2,100,true);
        return;
    }

    QByteArray cacheEnergyData = data.mid(17, data.size() - 17 -1);

    creatEnergyMessage(cacheEnergyData);


    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendEnergyMessage=false;
    pcloneParaStatus.bFinishEnergyMessage=true;
    pcloneParaStatus.bNeedEnergy=false;

    sendCloneProgressBarValueSignaltoMainwindow(2,100,false);


}
void  KeyviaBackupHMIFiles::handSetEnergyValue(TRXMessage message)
{

    QByteArray data = message.data;
    if (0x20 == (data[10]& 0x20))
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save Energy failed."));
    }
    else
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save Energy successfully."));
    }

}


void  KeyviaBackupHMIFiles::creatEnergyMessage(QByteArray cacheEnergyData)
{

    WORD wEneryCount=moduleobject->m_ParaConfigTable.wCICount;

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCI;

    message.data.append(LOBYTE(wEneryCount));
    message.data.append(cacheEnergyData);

    frameList.append(message);

}

//获得公共定值
void  KeyviaBackupHMIFiles::getComSETValue()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETPUBLICSET;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendComSETMessage=true;

    emit sendCloneMessage(message);


}

void  KeyviaBackupHMIFiles::handSetComSETValue(TRXMessage message)
{

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13],data[14]);
    WORD wCount = MAKEWORD(data[15],data[16]);


    if (0x20 == (data[10]&0x20))
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save General settings failed.Please check."));
        bStartCloneDataTask=false;
        return;
    }

    if (wStart + wCount == moduleobject->m_T130_RelayDispTable.wPublicSETCount)
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save General settings successfully."));
    }
    else
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save General settings..."));
    }

}


void  KeyviaBackupHMIFiles::handComSETValue(TRXMessage message)
{

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13],data[14]);

    pcloneParaStatus.bSendComSETMessage=false;

    if ((0x20 == (data[10]&0x20)))
    {
        pcloneParaStatus.bFaultComSETMessage=true;

        if(pcloneParaStatus.bNeedCurrentSET)
        {
           pcloneParaStatus.bNeedComSET=false;
           sendCloneProgressBarValueSignaltoMainwindow(0,100,true);
        }
        else
        {
           pcloneParaStatus.bNeedComSET=false;
           sendCloneProgressBarValueSignaltoMainwindow(1,100,true);
        }
        return;
    }

    if (wStart == 0)
    {
        cacheComSETData.clear();

        pcloneParaStatus.wComSETRowCount = moduleobject->m_T130_RelayDispTable.wPublicSETCount;

    }

    cacheComSETData += data.mid(17, data.size() - 17 -1);

    pcloneParaStatus.timeout=0;

    //最后一帧
    if (((data[8] & 0x40) == 0x40)
            || ((data[8] & 0xC0) == 0xC0))
    {
        pcloneParaStatus.bNeedComSET=false;

        creatComSETMessage();

        if(pcloneParaStatus.bNeedCurrentSET)
           sendCloneProgressBarValueSignaltoMainwindow(0,20,false);
        else
           sendCloneProgressBarValueSignaltoMainwindow(1,10,false);

        pcloneParaStatus.bFinishComSETMessage=true;
    }

}


void  KeyviaBackupHMIFiles::creatComSETMessage()
{

    int wPublicSetCount=moduleobject->m_T130_RelayDispTable.wPublicSETCount;

    if ( wPublicSetCount<= PREFRAME_MAXCOUNT)
    {
        setComSETValue(0,wPublicSetCount,false);

    }
    else
    {
        for(int i=0;i<wPublicSetCount;i+=PREFRAME_MAXCOUNT)
        {
            if((wPublicSetCount-i)>=PREFRAME_MAXCOUNT)
              setComSETValue(i,PREFRAME_MAXCOUNT,true);
            else
              setComSETValue(i,wPublicSetCount-i,true);
        }
    }
}

void  KeyviaBackupHMIFiles::setComSETValue(WORD start, WORD count,bool isComSETMultiFrame)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETPUBLICSET;
    message.data[0] = LOBYTE(start);
    message.data[1] = HIBYTE(start);
    message.data[2] = LOBYTE(count);
    message.data[3] = HIBYTE(count);

    if ((true == isComSETMultiFrame))
    {
        if ((start == 0))
            message.reserve1 = 0x80;
        else if ((start + count == moduleobject->m_T130_RelayDispTable.wPublicSETCount))
            message.reserve1 = 0x40;
        else
            message.reserve1 = 0x00;
    }
    else if ((false == isComSETMultiFrame))
    {
        message.reserve1 = 0xC0;
    }

    if(cacheComSETData.length()>=(start*4+count*4))
    {
        message.data.append(cacheComSETData.mid(start*4,count*4));
        frameList.append(message);
    }

}



//申请当前定值区号
void  KeyviaBackupHMIFiles::getActiveSETArea()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETSETAREA;

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendActiveSETAreaMessage=true;

    emit sendCloneMessage(message);


}
void  KeyviaBackupHMIFiles::handActiveSETArea(TRXMessage message)
{

    QByteArray data = message.data;


    if (0x20 == (data[10]&0x20))
    {
        pcloneParaStatus.bFaultActiveSETAreaMessage=true;


        if(pcloneParaStatus.bNeedCurrentSET)
        {
          pcloneParaStatus.bNeedCurrentSET=false;
          sendCloneProgressBarValueSignaltoMainwindow(0,100,true);
        }
        else
        {
          pcloneParaStatus.bNeedALLSET=false;
          sendCloneProgressBarValueSignaltoMainwindow(1,100,true);
        }

        return;
    }
    pcloneParaStatus.activeArea = MAKEWORD(data[13], data[14]);

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bNeedActiveSETArea=false;


    if(pcloneParaStatus.activeArea>8)
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Current Group Error"));
        bStartCloneDataTask=false;
        return;
    }

    creatActiveSETAreaMessage();

    if(pcloneParaStatus.bNeedCurrentSET)
      sendCloneProgressBarValueSignaltoMainwindow(0,40,false);
    else
      sendCloneProgressBarValueSignaltoMainwindow(1,20,false);

    pcloneParaStatus.bFinishActiveSETAreaMessage=true;

}

void  KeyviaBackupHMIFiles::creatActiveSETAreaMessage()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETSETAREA;
    message.data[0] = LOBYTE(pcloneParaStatus.activeArea);
    message.data[1] = HIBYTE(pcloneParaStatus.activeArea);

    frameList.append(message);
}


void  KeyviaBackupHMIFiles::handSetActiveSETArea(TRXMessage message)
{

    QByteArray data = message.data;

    if (0x20 == (data[10]&0x20))
    {
        sendCloneNoteString(tr("Set Active Group  error."));
        return;
    }

    sendCloneNoteString(tr("Set Active Group successfully."));
}

//申请当前定值值
void  KeyviaBackupHMIFiles::getCurrentSETValue(int activeArea)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETSET;
    message.data[0] = LOBYTE(activeArea);
    message.data[1] = HIBYTE(activeArea);
    message.data[2] = 0;
    message.data[3] = 0;

    cacheSETData.clear();

    pcloneParaStatus.timeout=0;
    pcloneParaStatus.bSendCurrentSETMessage=true;

    emit sendCloneMessage(message);
}


void  KeyviaBackupHMIFiles::handSetCurrentSETA(TRXMessage message)
{

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[15],data[16]);
    WORD wCount = MAKEWORD(data[17],data[18]);

    if (0x20 == (data[10]&0x20))
    {
        sendCloneNoteStrSignaltoMainwindow(tr("Save settings failed.Please check."));

        return;
    }

    if (wStart + wCount == moduleobject->m_T130_RelayDispTable.wSETCount)
    {
        sendCloneNoteString(tr("Save settings successfully"));
    }
}


void  KeyviaBackupHMIFiles::handCurrentSETValue(TRXMessage message)
{


    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[15],data[16]);
    WORD wCount = MAKEWORD(data[17],data[18]);

    if ((0x20 == (data[10]&0x20)))
    {
        if(pcloneParaStatus.bNeedCurrentSET)
        {
            pcloneParaStatus.bFaultCurrentSETMessage=true;
            pcloneParaStatus.bNeedCurrentSET=false;
            sendCloneProgressBarValueSignaltoMainwindow(0,100,true);
        }
        else
        {
            pcloneParaStatus.bNeedALLSET=false;
            pcloneParaStatus.bFaultAllSETMessage=true;
            sendCloneProgressBarValueSignaltoMainwindow(0,100,true);
        }

        return;
    }

    if (pcloneParaStatus.activeArea != MAKEWORD(data[13], data[14]))
    {
        return;
    }

    pcloneParaStatus.timeout=0;

    if (wStart == 0)
    {
        cacheSETData.clear();
    }

    cacheSETData += data.mid(21, data.size() - 21 -1);


    //最后一个报文
    if (((data[8] & 0x40) == 0x40) || ((data[8] & 0xC0) == 0xC0))
    {
        if(wStart + wCount != moduleobject->m_T130_RelayDispTable.wSETCount)
        {
            if(pcloneParaStatus.bNeedCurrentSET)
            {
                pcloneParaStatus.bFaultCurrentSETMessage=true;
                pcloneParaStatus.bNeedCurrentSET=false;
                sendCloneProgressBarValueSignaltoMainwindow(0,100,true);
                sendCloneNoteStrSignaltoMainwindow(tr("Get Settings Message Error"));
            }
            else
            {
                pcloneParaStatus.bNeedALLSET=false;
                pcloneParaStatus.bFaultAllSETMessage=true;
                sendCloneProgressBarValueSignaltoMainwindow(0,100,true);
                sendCloneNoteStrSignaltoMainwindow(tr("Get Settings Message Error"));
            }

            return;
        }


       if(pcloneParaStatus.bNeedCurrentSET)
       {
         pcloneParaStatus.bNeedCurrentSET=false;
         sendCloneProgressBarValueSignaltoMainwindow(0,100,false);
         pcloneParaStatus.bFinishCurrentSETMessage=true;

         creatCurrentSETMessage();

       }

       if(pcloneParaStatus.bNeedALLSET)
       {
           if(pcloneParaStatus.activeArea<8)
              pcloneParaStatus.bGetSettingGroup[pcloneParaStatus.activeArea]=true;

           bool getAllSettings=false;

           int currentIndex;

           for(int i=0;i<8;i++)
               if(!pcloneParaStatus.bGetSettingGroup[i])
               {
                   currentIndex=i+1;
                   getAllSettings=true;
               }

           if(!getAllSettings)
           {
               pcloneParaStatus.bNeedALLSET=false;
               pcloneParaStatus.bFinishAllSETMessage=true;
           }

           sendCloneProgressBarValueSignaltoMainwindow(1,(20+(pcloneParaStatus.activeArea+1)*10),false);

           creatCurrentSETMessage();

           (void)currentIndex;

       }

        pcloneParaStatus.bSendCurrentSETMessage=false;
    }


}

void  KeyviaBackupHMIFiles::setCurrentSETValue(WORD start, WORD count,bool isMultiFrame)
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_SETSET;

    message.data[0] = LOBYTE(pcloneParaStatus.activeArea);
    message.data[1] = HIBYTE(pcloneParaStatus.activeArea);
    message.data[2] = LOBYTE(start);
    message.data[3] = HIBYTE(start);
    message.data[4] = LOBYTE(count);
    message.data[5] = HIBYTE(count);
    message.data[6] = 0;
    message.data[7] = 0;
    if ((true == isMultiFrame))
    {
        if ((start == 0))
            message.reserve1 = 0x80;
        else if ((start + count >= moduleobject->m_T130_RelayDispTable.wSETCount))
            message.reserve1 = 0x40;
        else
            message.reserve1 = 0x00;
    }
    else if ((false == isMultiFrame))
    {
        message.reserve1 = 0xC0;
    }


    if(cacheSETData.length()>=(start*4+count*4))
    {
        message.data.append(cacheSETData.mid(start*4,count*4));
        frameList.append(message);
    }

}

void  KeyviaBackupHMIFiles::creatCurrentSETMessage()
{

    int wSetCount=moduleobject->m_T130_RelayDispTable.wSETCount;

    if ( wSetCount<= PREFRAME_MAX_SETCOUNT)
    {
        setCurrentSETValue(0,wSetCount,false);

    }
    else
    {
        for(int i=0;i<wSetCount;i+=PREFRAME_MAX_SETCOUNT)
        {
            if((wSetCount-i)>=PREFRAME_MAX_SETCOUNT)
              setCurrentSETValue(i,PREFRAME_MAX_SETCOUNT,true);
            else
              setCurrentSETValue(i,wSetCount-i,true);
        }
    }
}


void  KeyviaBackupHMIFiles::receiveCloneMessage(TRXMessage message)
{

    if(!bStartCloneDataTask)
        return;

    qDebug()<<"receiveCloneMessage"<<message.id<<bStartCloneData;


    switch (message.id) {
    case ID_GETPUBLICSET:
        handComSETValue(message);
        break;
    case ID_GETSETAREA:
        handActiveSETArea(message);
        break;
    case ID_GETSET:
        handCurrentSETValue(message);
        break;
    case ID_GETCI:
        handEnergy(message);
        break;
    case ID_GETINCHNNELRANGE:
        handAIRange(message);
        break;
    case ID_GETCHANNELCHOSE:
        handAIMap(message);
        break;
    case ID_GETINCHNNELMANUAL:
        handAIManual(message);
        break;
    case ID_GETOUTCHNNELPARAM:
        handAOChannelRangel(message);
        break;
    case ID_GETCHNNELAUTO:
        handAOCalibration(message);
        break;
    case ID_GETBIPARAM:
        handDigitalInput(message);
        break;
    case ID_GETRCATTRIBUTE:
        handRemoteControl(message);
        break;
    case ID_GETREMOTELOCALCONTROLMODE:
        handLRControl(message);
        break;
    case ID_GETCOMMADDRESS:
        handETHCFG(message);
        break;



    case ID_SETPUBLICSET:
        handSetComSETValue(message);
        break;
    case ID_SETSETAREA:
        handSetActiveSETArea(message);
        break;
    case ID_SETSET:
        handSetCurrentSETA(message);
        break;
    case ID_SETCI:
        handSetEnergyValue(message);
        break;
    case ID_SETINCHNNELRANGE:
        handSetAIRangeValue(message);
        break;
    case ID_SETCHANNELCHOSE:
        handSetAIMapValue(message);
        break;
    case ID_SETINCHNNELMANUAL:
        handSetAIManualValue(message);
        break;
    case ID_SETOUTCHNNELPARAM:
        handSetAOChannelRangeValue(message);
        break;
    case ID_SETCHNNELAUTO:
        handSetAOCalibrationValue(message);
        break;
    case ID_SETBIPARAM:
        handSetDigitalInputValue(message);
        break;
    case ID_SETRCATTRIBUTE:
        handSetRemoteControlValue(message);
        break;
    case ID_SETREMOTELOCALCONTROLMODE:
        handSetLRControlValue(message);
        break;
    case ID_SETCOMMADDRESS:
        handSetCommValue(message);
        break;

    default:
        break;
    }

}
void KeyviaBackupHMIFiles::regFunc()
{

    for(int i=0;i<bRemoteCloneList.length();i++)
    {
        unionPara *tmpPara=new unionPara;
        initPara(tmpPara);
        tmpPara->bNeedThisFun=bRemoteCloneList.at(i);
        tmpPara->sShowName=sRemoteCloneStringList.at(i);
        tmpPara->MessageID=ID_GETPUBLICSET;
        tmpPara->pFunToGetData=&KeyviaBackupHMIFiles::getComSETValue;
        tmpPara->pHandFun=&KeyviaBackupHMIFiles::handComSETValue;
    }

}

void KeyviaBackupHMIFiles::initPara(unionPara *tmpPara)
{
    tmpPara->bFaultType=0;
    tmpPara->bSendMessage=false;
    tmpPara->bFinished=false;
    tmpPara->iTimeout=0;

}

bool KeyviaBackupHMIFiles::makeCompressFile()
{
    QFile file("/usr/updata/allparabackup.tar.gz");
    if(file.exists())
        QProcess::execute("rm -rf /usr/updata/allparabackup.tar.gz");

    if(file.open(QIODevice::WriteOnly))
    {

        for(int i=0;i<frameList.length();i++)
        {

            TRXMessage tmp=frameList.at(i);
            QByteArray tmpframe;
            tmpframe.append(tmp.type);
            tmpframe.append(tmp.id);
            tmpframe.append(tmp.reserve1);
            tmpframe.append(tmp.reserve2);
            tmpframe.append(tmp.data);

            QByteArray tmpdata=qCompress(tmpframe,-1);

            QAESEncryption encryption(QAESEncryption::AES_128, QAESEncryption::ECB,QAESEncryption::ZERO);
            QByteArray buffer=encryption.encode(tmpdata,encryptedKey);

            WORD size=buffer.size();

            QByteArray bufferHash = QCryptographicHash::hash(buffer, QCryptographicHash::Md5);

            buffer.append(bufferHash);

            QByteArray sizeBuffer;
            sizeBuffer.resize(2);
            sizeBuffer[0]=LOBYTE(size);
            sizeBuffer[1]=HIBYTE(size);

            file.write(sizeBuffer);
            file.write(buffer);
        }

        file.close();
    }
    else
        return false;

    return true;
}

bool KeyviaBackupHMIFiles::readFileAndSendMessages()
{

    if(bSendRestoreMessage)
        return false;

    QString path;

    path="allparabackup";

    QFile file("/usr/updata/"+path+".tar.gz");
    if(!file.exists())
    {
        sendCloneNoteString(tr("Miss Backup File"));
        return false;
    }


    WORD ID=65535;

    int count=0;


    if(file.open(QIODevice::ReadOnly))
    {

        while(!file.atEnd())
        {
        QByteArray sizeBuffer=file.read(2);

        WORD size=0;

        if(sizeBuffer.size()!=2)
            sendCloneNoteString(tr("Backup File Error When Get Length"));
        else
            size=MAKEWORD(sizeBuffer[0],sizeBuffer[1]);

        if(size<=2)
        {
            sendCloneNoteString(tr("Message Data Error"));
            return false;
        }

        QByteArray body=file.read(size);
        QByteArray md5=file.read(16);
        QByteArray bufferHash = QCryptographicHash::hash(body, QCryptographicHash::Md5);

        if(md5!=bufferHash)
        {
            sendCloneNoteString(tr("Hash Data Error"));
            return false;
        }


        QAESEncryption encryption(QAESEncryption::AES_128, QAESEncryption::ECB,QAESEncryption::ZERO);
        QByteArray DecryData= encryption.decode(body.data(),encryptedKey);

        if(DecryData.size()==0)
        {
            sendCloneNoteString(tr("Decry Data Error"));
            return false;
        }

        QByteArray unCompressData=qUncompress(DecryData);


        TRXMessage RecordMessage;
        RecordMessage.type=unCompressData[0];
        RecordMessage.id=unCompressData[1];
        RecordMessage.reserve1=unCompressData[2];
        RecordMessage.reserve2=unCompressData[3];

        if(ID!=RecordMessage.id)
        {
            ID=RecordMessage.id;
            count++;
        }

        if(count>1)
            return false;


        if(RecordMessage.id!=ID_GETMIMIC)
        {
            showHexData(RecordMessage.data);
            emit sendCloneMessage(RecordMessage);

            qDebug()<<"send"<<RecordMessage.id<<unCompressData.toHex()<<md5.toHex();
        }
        else
        {
            qDebug()<<"mimic"<<RecordMessage.id<<md5.toHex();
        }

        bSendRestoreMessage=true;

        msleep(200);

        }


        file.close();
    }
    else
        sendCloneNoteString(tr("Read Backup File Fault"));


    return true;
}

void KeyviaBackupHMIFiles::sendMessage(QByteArray str)
{

    TRXMessage message;
    message.type = 0;


    WORD ID=MAKEWORD(str[0],str[1]);

    message.id = ID;

    message.data=str.mid(2,str.length()-2);

    showHexData(message.data);


    emit sendCloneMessage(message);
}

void KeyviaBackupHMIFiles::cloneTast()
{

    qDebug()<<"cloneTast"<<pcloneParaStatus.bNeedComSET<<pcloneParaStatus.bSendComSETMessage<<pcloneParaStatus.timeout;



//    readFileAndSendMessages("allparabackup");
//    return;


    TASKCLONE(getComSETValue,bNeedComSET,bSendComSETMessage)
    TASKCLONE(getActiveSETArea,bNeedActiveSETArea,bSendActiveSETAreaMessage)
    TASKCLONE(getEnergy,bNeedEnergy,bSendEnergyMessage)

    if(pcloneParaStatus.bNeedALLSET)
    {
        for(int i=0;i<8;i++)
        {
            if(!pcloneParaStatus.bGetSettingGroup[i])
            {
                if(!pcloneParaStatus.bSendCurrentSETMessage)
                {
                    pcloneParaStatus.activeArea=i;
                    getCurrentSETValue(i);
                }
                else
                {
                    if(pcloneParaStatus.timeout>=2)
                    {
                        pcloneParaStatus.activeArea=i;
                        getCurrentSETValue(i);
                    }
                    else
                        pcloneParaStatus.timeout++;
                }
                return;
            }
        }
        return;
    }



    if(pcloneParaStatus.bNeedCurrentSET)
    {
        if(!pcloneParaStatus.bSendCurrentSETMessage)
        {
            getCurrentSETValue(pcloneParaStatus.activeArea);
        }
        else
        {
            if(pcloneParaStatus.timeout>=2)
            {
                getCurrentSETValue(pcloneParaStatus.activeArea);
            }
            else
                pcloneParaStatus.timeout++;
        }

        return;
    }

    TASKCLONE(getAIRange,bNeedAIRange,bSendAIMessage)
    TASKCLONE(getAIMap,bNeedAIMap,bSendAIMapMessage)
    TASKCLONE(getAIManual,bNeedAIManual,bSendAIManualMessage)
    TASKCLONE(getAOChannelRange,bNeedAOChannelRange,bSendAOChannelRange)
    TASKCLONE(getAOCalibration,bNeedAOCalibration,bSendAOCalibration)
    TASKCLONE(getDigitalInput,bNeedDigitalInput,bSendDigitalInput)
    TASKCLONE(getRemoteControl,bNeedRemoteControl,bSendRemoteControl)
    TASKCLONE(getLRControl,bNeedLRControl,bSendLRControl)


    if(pcloneParaStatus.bNeedMimic)
    {
        if(creatHMIBackupFiles())
        {

            QByteArray Data;

            WORD ID=ID_GETMIMIC;
            Data.append(LOBYTE(ID));
            Data.append(HIBYTE(ID));


            QFile file("/usr/updata/hmibackup.tar.gz");

            if(true == file.open(QIODevice::ReadOnly))
            {
                Data+=file.readAll();
                file.close();
            }


            sendCloneProgressBarValueSignaltoMainwindow(11,95,false);

            TRXMessage message;
            message.type = 0;
            message.id = ID_GETMIMIC;
            message.data.append(Data);
            frameList.append(message);

            sendCloneProgressBarValueSignaltoMainwindow(11,100,false);


            pcloneParaStatus.bNeedMimic=false;

            pcloneParaStatus.bFinishMIMIC=true;

        }
        else
        {
            pcloneParaStatus.bFaultMIMIC=true;
            pcloneParaStatus.bNeedMimic=false;
            sendCloneProgressBarValueSignaltoMainwindow(11,100,true);
        }
    }

    TASKCLONE(getETHCFG,bNeedETHCFG,bSendETHCFG)
    TASKCLONE(getSerial,bNeedSerial,bSendSerial)
    TASKCLONE(getSNTP,bNeedSNTP,bSendSNTP)
    TASKCLONE(getFLoc,bNeedFLoc,bSendFLoc)
    TASKCLONE(getModbusMap,bNeedModbusMap,bSendModbusMap)
    TASKCLONE(getDeviceAddress,bNeedDeviceAddress,bSendDeviceAddress)

    if(!pcloneParaStatus.bCompressFile)
    {
        if(!makeCompressFile())
            qDebug()<<"make file false";
    }

    sendFiletoUSB();

    bStartCloneDataTask=false;
}

void KeyviaBackupHMIFiles::sendFiletoUSB()
{

    sendCloneNoteStrSignaltoMainwindow(tr("Waiting..."));

//    QDateTime dateTime = QDateTime::currentDateTime();

//    QString str="allback"+dateTime.date().toString("yyMMdd") + dateTime.time().toString("hhmm")+".tar.gz";

    QString str="allparabackup.tar.gz";


    QString fileName(str);
    TFileTransmitMessage fileParam;
    QByteArray array = fileName.toLatin1();
    memset(fileParam.fileName, 0, 32);
    memcpy(fileParam.fileName, array.data(), array.size());

    QFile backfile("/usr/updata/allparabackup.tar.gz");
    backfile.open(QIODevice::ReadOnly);
    QByteArray backTemp;
    backTemp= backfile.readAll();
    backfile.close();
    memcpy(DownloadFileData,backTemp.data(),backfile.size());

    WORD	wTmp = 0x55AA;
    for(int i=0; i < backTemp.size(); i++)
    {
        wTmp += DownloadFileData[i];
    }
    wTmp=~wTmp;


    fileParam.isDownload = true;
    fileParam.fileLength=backfile.size();
    fileParam.CRC=wTmp;


    RelaySignals signal;

    signal.type=SIGNAL_FILE;
    signal.value.resize(sizeof(TFileTransmitMessage));
    memcpy(signal.value.data(),&fileParam,sizeof(TFileTransmitMessage));


    sendCloneNoteStrSignaltoMainwindow(tr("Send To USB")+":"+str);

    ((MainWindow*)(pKeyviaMainWindow))->relaySignalBetweenDifferentThreads(signal);


//    qDebug()<<"sendFiletoUSB"<<wTmp;
}

void KeyviaBackupHMIFiles::sendCloneProgressBarValueSignaltoMainwindow(int number,int value,bool color)
{
    RelaySignals signal;

    signal.type=SIGNAL_CLONEPROGRESSBARVALUEU;

    signal.value.resize(3);
    signal.value[0]=number;
    signal.value[1]=value;
    signal.value[2]=color;

    ((MainWindow*)(pKeyviaMainWindow))->relaySignalBetweenDifferentThreads(signal);

//    qDebug()<<"sendCloneProgressBarValueSignaltoMainwindow";
}
void KeyviaBackupHMIFiles::sendCloneNoteStrSignaltoMainwindow(QString str)
{
    RelaySignals signal;

    signal.type=SIGNAL_CLONEPRONOTESTR;

    QByteArray tmpStr=str.toUtf8();

    signal.value.resize(tmpStr.size());
    memcpy(signal.value.data(),tmpStr.data(),tmpStr.size());

    ((MainWindow*)(pKeyviaMainWindow))->relaySignalBetweenDifferentThreads(signal);

//    qDebug()<<"sendCloneNoteStrSignaltoMainwindow";
}



