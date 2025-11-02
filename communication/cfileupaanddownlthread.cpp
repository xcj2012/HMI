#include "cfileupaanddownlthread.h"

//��������
#define OPE_STARTREAD       1       //操作码开始读
#define OPE_FINISHREAD      2       //操作码结束读
#define OPE_STARTWRITE      3       //操作码开始写
#define OPE_FINISHWRITE     4       //操作码结束写


//��������
#define STARTFRAME      0    //开始帧
#define STOPFRAME       1    //停止帧
#define NORMALFRAME     2    //一般帧

#define ORIGINAL    0
#define HASTRANSFER 1
#define HASRECIVED  3

#if defined(Q_OS_WIN)
#define MAXLISTLENGTH 10         //分片深度
#define MAXLISTLENGTH2 100         //分片深度
#define TIMESLICE  001          //调度时间
#define TIMESLICE2     1        //调度时间
#else
#define MAXLISTLENGTH 10         //分片深度
#define MAXLISTLENGTH2 10         //分片深度
#define TIMESLICE     40        //调度时间
#define TIMESLICE2     40        //调度时间
#endif
#define USEFASTTRANSMISSION

CTransimitFile::CTransimitFile()
{ 


//    moveToThread(this->thread());


    bOnTimerTask=false;

    bSkipUploadDBlang=false;
    isReadyTransmit = false;           //是否就绪
    isDownloadFilefromUSB=false;       //是否从USB传文件
    isGetHmibinFileBody=false;         //是否获取HMIBIN文件的数据体
    isGetHmibinFileInfo=false;         //是否获取HMIBIN文件的索引数据      HMIBIN文件的结构为:16个字节的索引区长度（字节数）
    //                                                   16个字节的数据体区长度（字节数）
    //                                                   索引区
    //                                                   数据体区
    mainTimerCount=0;
    isFirstGetHmibinFileBody=false;    //是否是第一次获取HMIBIN文件的数据体 如果是，且是第一帧数据，则初始化划窗标志位内存区
    isfirstframe=false;                //是否是第一帧数据，配合isFirstGetHmibinFileBody初始化标志位内存区
    isConnectToMpu=false;              //是否已经连接MPU
    PacketRecivedTimeout=0;            //计数，作用是判断是否超时
    isTransimiteFrameByMpu=false;      //是否是透传数据（经过MPU连接到维护软件）
    retrystartTransimitFile=0;         //计数，作用是记录重传次数（连接到MainWindows.CPP，是它的槽函数）
    bComIsBusy=false;                  //串口忙
    TransmitTimeoutCount=0;            //计数，作用是记录总超时时间，超过20秒则判定为传输失败
    iTimeOutTransNextFile=0;

    pReadData = uploadFileData;        //指定读缓存指针
    pWriteData = DownloadFileData;     //指定写缓存指针

    memset(uploadFileDataFlag,0,0x5FFFFF);  //初始化HMIBIN文件的标志位内存区

    reTransimitCount = 0;              //计数，单帧数据重传次数
    transimiteFrameType = 0;           //帧类型，STARTFRAME：起始帧  STOPFRAME：结束帧   NORMALFRAME：一般帧
    bstopTransimitFile=true;
    bWriteFileToEMMC=false;
    itransimitFrameByListCount=0;


    bStartTransimitFileFromMPU=false;

    iTimeOutCount=0;
    iTimeOutRfreshListCount=0;

    bpreStartTransimitFileToPC=false;






    //划窗调度定时器
//    ptransimitFrameByListTimer = new QTimer(this);
//    connect(ptransimitFrameByListTimer, SIGNAL(timeout()), this, SLOT(transimitFrameByListTimeOut()));
//    ptransimitFrameByListTimer->start(10);



    //MPU连接状态定时器（根据PacketRecivedTimeout判断是否和MPU断开连接）
//    QTimer *pcheckConnectTimeOutTimer = new QTimer(this);
//    connect(pcheckConnectTimeOutTimer, SIGNAL(timeout()), this, SLOT(checkConnectTimeOut()));
//    pcheckConnectTimeOutTimer->start(1000);

    //MPU状态定时器（定时PacketRecivedTimeout+1，如果有数据，置零）
//    QTimer *pPacketRecivedTimeOutTimer = new QTimer(this);
//    connect(pPacketRecivedTimeOutTimer, SIGNAL(timeout()), this, SLOT(checkPacketRecivedTimeOut()));
//    pPacketRecivedTimeOutTimer->start(1000);

    //传输文件超时定时器（20秒无数据则判定传输文件失败）
//    QTimer *pTimeOutTimer = new QTimer(this);
//    connect(pTimeOutTimer, SIGNAL(timeout()), this, SLOT(checkTransmitTimeOut()));
//    pTimeOutTimer->start(1000);


    //单帧超时定时器（50秒无数据重传）
    QTimer *pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeOutDone()));
    pTimer->start(500);

//    pTimer->moveToThread(this->thread());

    pScreenshot=new KeyviaScreenShot;//投屏
    pScreenshot->start();

    QThread *pScreenShotThread = new QThread();
    pScreenshot->moveToThread(pScreenShotThread);
    pScreenShotThread->start();


    bsendMessageToPC=false;

    pBackupHMIFiles=new KeyviaBackupHMIFiles;//备份
    pBackupHMIFiles->start();

    QThread *pBackupHMIFilesThread = new QThread();
    pBackupHMIFiles->moveToThread(pBackupHMIFilesThread);
    pBackupHMIFilesThread->start();

    connect(pBackupHMIFiles,SIGNAL(setMakeBackUpFilemessageText(QString)),this,SIGNAL(setMakeBackUpFilemessageText(QString)));
    connect(pBackupHMIFiles,SIGNAL(setMakeBackUpFilemessageVisible(bool)),this,SIGNAL(setMakeBackUpFilemessageVisible(bool)));
    connect(pBackupHMIFiles,SIGNAL(preScreenShotDoneSignal(QString)),this,SLOT(sendFileToWindows(QString)));
    connect(this, SIGNAL(FinishUploadTransimitFile(bool)), this, SLOT(stopTimerAfterFinishtransimit()));
    connect(this, SIGNAL(FinishDownloadTransimitFile(bool,int)), this, SLOT(stopTimerAfterFinishtransimit(bool,int)));
    connect(this,SIGNAL(KeyviaSendFileToMPUValue(int,int)),((MainWindow*)(pKeyviaMainWindow)),SIGNAL(relayProgressBarValue(int,int)));
}
/*********************************************************************************************
*函数名 : ~CTransimitFile
*函数功能描述 : 析构时删除定时器
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
CTransimitFile::~CTransimitFile()
{

}
/*********************************************************************************************
*函数名 : receiveHeatBeat
*函数功能描述 : 当接收到帧时复位标志字
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransimitFile::receiveHeatBeat()
{
    PacketRecivedTimeout=0;
    isConnectToMpu=true;
}
/*********************************************************************************************
*函数名 : checkPacketRecivedTimeOut
*函数功能描述 : 定时累加MPU连接标志字
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransimitFile::checkPacketRecivedTimeOut()
{
    PacketRecivedTimeout++;
}
/*********************************************************************************************
*函数名 : checkTransmitTimeOut
*函数功能描述 : 当超时时间大于20时，判定传输失败，然后执行结束传输函数
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void CTransimitFile::checkTransmitTimeOut()
{
    if(!bComIsBusy)
        return;

    if(TransmitTimeoutCount<20)
        TransmitTimeoutCount++;
    else
    {
        TransmitTimeoutCount=0;
        FinishUploadTransimitFile(false);
    }

    if(bsendMessageToPC)
    {
        if(isendMessageToPCTimeOut>5)
        {
            bsendMessageToPC=false;
            isendMessageToPCTimeOut=0;
        }
        else
            isendMessageToPCTimeOut++;
    }
}
/***********************************************************************************************
*函数名 : checkConnectTimeOut
*函数功能描述 : 当超时次数大于5秒时，判定和MPU的通讯中断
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
void CTransimitFile::checkConnectTimeOut()
{
    if(PacketRecivedTimeout>5)
        isConnectToMpu=false;
}
/***********************************************************************************************
*函数名 : startTransimitFile
*函数功能描述 : 启动文件传输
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

void  CTransimitFile::startTransimitFile(TFileTransmitMessage fileParam)
{

    mutex.lock();
    fileListFromMPU.clear();
    fileListFromMPU.append(fileParam);
    mutex.unlock();
}

void  CTransimitFile::startTransimitFileByList()
{
    if(iTimeOutTransNextFile!=0)
    {
        iTimeOutTransNextFile--;
        return;
    }


    if(fileListFromMPU.length()==0)
        return;

    if((!isConnectToMpu))
    {
        return ;
    }

    if(bStartTransimitFileFromMPU)
    {
        return;
    }

    bStartTransimitFileFromMPU=true;


   // qDebug()<<"startTransimitFile 0";

    //总线忙
    if(communicationType == SerialConnect)
       bComIsBusy=true;


    TFileTransmitMessage fileParam;

    fileParam=fileListFromMPU.first();
    fileListFromMPU.removeFirst();

    currentfileParam = fileParam;


    isGetHmibinFileBody=false;         //是否获取HMIBIN文件的数据体

    if(currentfileParam.res2==GETHMIBINFILEINFO)
        isGetHmibinFileInfo=true;         //是否获取HMIBIN文件的索引数据      HMIBIN文件的结构为:16个字节的索引区长度（字节数）
    else
        isGetHmibinFileInfo=false;


    //复位重传标志字
    breStartTransimitFile=false;
    //重置帧序号为1
    wFrameNum=1;
#if defined(Q_OS_WIN)
    timedalay=10;
#else
    timedalay=100;
#endif
    isfirstframe=true;

    //如果第一次获取HMIBIN文件的数据体，重置划窗标志位区域
    if(!isFirstGetHmibinFileBody)
        memset(uploadFileDataFlag,0,sizeof(uploadFileDataFlag));


    TRXMessage message;
    message.type = 0;
    message.id = ID_READFILE;
    message.data.resize(45);

    //指定帧类型
    transimiteFrameType = STARTFRAME;
    if(fileParam.isDownload == false)
    {
        message.data[0] = FUN_READFILE;
        message.data[1] = OBJ_FILEDISP;
        message.data[2] = 0x09;			//�޶���
        message.data[3] = OPE_STARTREAD;		//��������
        message.data[4] = 0;		//��������
        memcpy(message.data.data() + 5, fileParam.fileName, 32);
        message.data[37] = 0;
        message.data[38] = 0;
        message.data[39] = 0;
        message.data[40] = 0;
        message.data[41] = LOBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[42] = HIBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[43] = LOBYTE(0);       //У����
        message.data[44] = HIBYTE(0);       //У����
        bGetStartFrame=false;
    }
    else
    {
        dwWritFileLength = fileParam.fileLength;

        wWriteLastFrameLength = dwWritFileLength%PRE_FILEFRAME_MAXLENGTH;
        if (0 == wWriteLastFrameLength)
            wWriteFrameNum = dwWritFileLength/PRE_FILEFRAME_MAXLENGTH;
        else
            wWriteFrameNum = dwWritFileLength/PRE_FILEFRAME_MAXLENGTH + 1;
        wWriteCrc = fileParam.CRC;

        message.data[0] = FUN_WRITEFILE;
        message.data[1] = OBJ_FILEDISP;
        message.data[2] = 0x09;			//�޶���
        message.data[3] = OPE_STARTWRITE;		//��������
        message.data[4] = 0;		//��������
        memcpy(message.data.data() + 5, fileParam.fileName, 32);
        message.data[37] = (BYTE)(dwWritFileLength);
        message.data[38] = (BYTE)(dwWritFileLength >> 8);
        message.data[39] = (BYTE)(dwWritFileLength >> 16);
        message.data[40] = (BYTE)(dwWritFileLength >> 24);
        message.data[41] = LOBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[42] = HIBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[43] = LOBYTE(wWriteCrc);       //У����
        message.data[44] = HIBYTE(wWriteCrc);       //У����
    }
    emit sendTransimitMessage(message);

    //qDebug()<<"startTransimitFile 1"<<isReadyTransmit<<fileParam.fileLength<<QString::fromUtf8(fileParam.fileName);



    iTimeOutCount=10;//2s
}



void  CTransimitFile::startTransimitFileToWindows(TFileTransmitMessage fileParam)
{
     fileListToWindows.append(fileParam);
}

void  CTransimitFile::startTransimitFileToWindowsByList()
{

    if(iTimeOutTransNextFile!=0)
    {
        iTimeOutTransNextFile--;
        return;
    }

    if(fileListToWindows.length()==0)
        return;

    if((isReadyTransmit == false)||(!isConnectToMpu))
    {
        return ;
    }

    //总线忙
    if(communicationType == SerialConnect)
       bComIsBusy=true;

    TFileTransmitMessage fileParam;

    fileParam=fileListToWindows.first();
    fileListToWindows.removeFirst();

    currentfileParam = fileParam;
    //复位重传标志字
    breStartTransimitFile=false;
    //重置帧序号为1
    wFrameNum=1;
#if defined(Q_OS_WIN)
    timedalay=10;
#else
    timedalay=100;
#endif
    isfirstframe=true;


    //如果第一次获取HMIBIN文件的数据体，重置划窗标志位区域
//    if(!isFirstGetHmibinFileBody)
    memset(uploadFileDataFlag,0,0x5FFFFF);

    memset(pReadData, 0, 0x5FFFFF);


    TRXMessage message;
    message.type = 0;
    message.id = ID_HMIWRITEFILE;
    message.data.resize(45);


    //指定帧类型
    transimiteFrameType = STARTFRAME;
    if(fileParam.isDownload == false)
    {
        message.data[0] = FUN_READFILE;
        message.data[1] = OBJ_FILEDISP;
        message.data[2] = 0x09;			//�޶���
        message.data[3] = OPE_STARTREAD;		//��������
        message.data[4] = 0;		//��������
        memcpy(message.data.data() + 5, fileParam.fileName, 32);
        message.data[37] = 0;
        message.data[38] = 0;
        message.data[39] = 0;
        message.data[40] = 0;
        message.data[41] = LOBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[42] = HIBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[43] = LOBYTE(0);       //У����
        message.data[44] = HIBYTE(0);       //У����
        bGetStartFrame=false;
    }
    else
    {
        dwWritFileLength = fileParam.fileLength;

        wWriteLastFrameLength = dwWritFileLength%PRE_FILEFRAME_MAXLENGTH;
        if (0 == wWriteLastFrameLength)
            wWriteFrameNum = dwWritFileLength/PRE_FILEFRAME_MAXLENGTH;
        else
            wWriteFrameNum = dwWritFileLength/PRE_FILEFRAME_MAXLENGTH + 1;
        wWriteCrc = fileParam.CRC;


        message.data[0] = 0x00;
        message.data[1] = 0x02;

        message.data[2] = LOBYTE(m_wDesPort);
        message.data[3] = HIBYTE(m_wDesPort);
        message.data[4] = LOBYTE(m_wSrcPort);
        message.data[5] = HIBYTE(m_wSrcPort);


        message.data[0] = FUN_WRITEFILE;
        message.data[1] = OBJ_FILEDISP;
        message.data[2] = 0x09;			//�޶���
        message.data[3] = OPE_STARTWRITE;		//��������
        message.data[4] = 0;		//��������
        memcpy(message.data.data() + 5, fileParam.fileName, 32);
        message.data[37] = (BYTE)(dwWritFileLength);
        message.data[38] = (BYTE)(dwWritFileLength >> 8);
        message.data[39] = (BYTE)(dwWritFileLength >> 16);
        message.data[40] = (BYTE)(dwWritFileLength >> 24);
        message.data[41] = LOBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[42] = HIBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[43] = LOBYTE(wWriteCrc);       //У����
        message.data[44] = HIBYTE(wWriteCrc);       //У����
    }
    emit sendTransimitMessage(message);

    //qDebug()<<"startTransimitFileToWindows"<<isReadyTransmit;

   iTimeOutCount=100;
}


/***********************************************************************************************
*函数名 : reStartTransimitFile
*函数功能描述 : 重新启动文件传输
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
void  CTransimitFile::reStartTransimitFile(TFileTransmitMessage fileParam)
{

    startTransimitFile(currentfileParam);

    return;



    if(!isConnectToMpu)
    {
        return ;
    }

    if(communicationType == SerialConnect)
       bComIsBusy=true;

    busewindow=false;
    currentfileParam = fileParam;
    wFrameNum=1;


    transimiteFrameType = STARTFRAME;
    breStartTransimitFile=true;
    wCurrentFrameId=0;


    TRXMessage message;
    message.type = 0;
    message.id = ID_READFILE;
    message.data.resize(45);
    if(fileParam.isDownload == false)
    {
        message.data[0] = FUN_READFILE;
        message.data[1] = OBJ_FILEDISP;
        message.data[2] = 0x09;
        message.data[3] = OPE_STARTREAD;
        message.data[4] = 0;
        memcpy(message.data.data() + 5, fileParam.fileName, 32);
        message.data[37] = 0;
        message.data[38] = 0;
        message.data[39] = 0;
        message.data[40] = 0;
        message.data[41] = LOBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[42] = HIBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[43] = LOBYTE(0);       //У����
        message.data[44] = HIBYTE(0);       //У����
    }
    else
    {
        dwWritFileLength = fileParam.fileLength;

        wWriteLastFrameLength = dwWritFileLength%PRE_FILEFRAME_MAXLENGTH;
        if (0 == wWriteLastFrameLength)
            wWriteFrameNum = dwWritFileLength/PRE_FILEFRAME_MAXLENGTH;
        else
            wWriteFrameNum = dwWritFileLength/PRE_FILEFRAME_MAXLENGTH + 1;
        wWriteCrc = fileParam.CRC;

        message.data[0] = FUN_WRITEFILE;
        message.data[1] = OBJ_FILEDISP;
        message.data[2] = 0x09;			//�޶���
        message.data[3] = OPE_STARTWRITE;		//��������
        message.data[4] = 0;		//��������
        memcpy(message.data.data() + 5, fileParam.fileName, 32);
        message.data[37] = (BYTE)(dwWritFileLength);
        message.data[38] = (BYTE)(dwWritFileLength >> 8);
        message.data[39] = (BYTE)(dwWritFileLength >> 16);
        message.data[40] = (BYTE)(dwWritFileLength >> 24);
        message.data[41] = LOBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[42] = HIBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[43] = LOBYTE(wWriteCrc);       //У����
        message.data[44] = HIBYTE(wWriteCrc);       //У����
    }
    emit sendTransimitMessage(message);
//    pTimer->start(10000);
    iTimeOutCount=100;
}
/***********************************************************************************************
*函数名 : reStartTransimitFile
*函数功能描述 : 终止文件传输槽函数（连接到备份升级页面）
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
void  CTransimitFile::stopTransimitFileSlot()
{

//    qDebug()<<"stopTransimitFileSlot";

    stopTransimitFile(currentfileParam);
}
/***********************************************************************************************
*函数名 : stopTransimitFile
*函数功能描述 : 终止文件传输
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
void  CTransimitFile::stopTransimitFile(TFileTransmitMessage fileParam)
{



//    if((isReadyTransmit == true)||(!isConnectToMpu))
    if((!isConnectToMpu))
    {
        return ;
    }

    //    qDebug()<<"stopTransimitFile";

    emit stopTransimitFileSignalFromCfileUpAndDwonThread();
    itransimitFrameByListCount=0;
    TRXMessage message;
    message.type = 0;
    message.id = ID_READFILE;
    message.data.resize(45);
    transimiteFrameType = STOPFRAME;
    if(fileParam.isDownload == false)
    {
        message.data[0] = FUN_READFILE;
        message.data[1] = OBJ_FILEDISP;
        message.data[2] = 0x09;			//�޶���
        message.data[3] = OPE_FINISHREAD;	//��������
        message.data[4] = 0;		//��������
        memcpy(message.data.data() + 5, fileParam.fileName, 32);
        message.data[37] = (BYTE)(dwFileLength);
        message.data[38] = (BYTE)(dwFileLength >> 8);
        message.data[39] = (BYTE)(dwFileLength >> 16);
        message.data[40] = (BYTE)(dwFileLength >> 24);
        message.data[41] = LOBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[42] = HIBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[43] = LOBYTE(crc);       //У����
        message.data[44] = HIBYTE(crc);       //У����
        iTimeOutCount=100;
    }
    else
    {
        message.data[0] = FUN_WRITEFILE;
        message.data[1] = OBJ_FILEDISP;
        message.data[2] = 0x09;			//�޶���
        message.data[3] = OPE_FINISHWRITE;		//��������
        message.data[4] = 0;		//��������
        memcpy(message.data.data() + 5, fileParam.fileName, 32);
        message.data[37] = (BYTE)(dwWritFileLength);
        message.data[38] = (BYTE)(dwWritFileLength >> 8);
        message.data[39] = (BYTE)(dwWritFileLength >> 16);
        message.data[40] = (BYTE)(dwWritFileLength >> 24);
        message.data[41] = LOBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[42] = HIBYTE(PRE_FILEFRAME_MAXLENGTH);
        message.data[43] = LOBYTE(wWriteCrc);       //У����
        message.data[44] = HIBYTE(wWriteCrc);       //У����
        iTimeOutCount=100;
    }
    emit sendTransimitMessage(message);
    emit lastTransimitFrameData();          //����һ֡����  ��֡��Ϊ������vxworks��������ʵ"�̻�����"��־������

    isGetHmibinFileBody=false;
    isGetHmibinFileInfo=false;



    //qDebug()<<"stopTransimitFile"<<isReadyTransmit<<isConnectToMpu;

}
/***********************************************************************************************
*函数名 : skipUploadWaveFile
*函数功能描述 : 跳过录波文件传输（连接到录波页面）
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
void  CTransimitFile::skipUploadWaveFile()
{
    emit FinishUploadTransimitFile(false);

}
/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*refreh flag and send message after setting flag by Timer **************/
/************************************************************************/
void  CTransimitFile::transimitNextFrameByQueues()
{
    transimiteFrameType = NORMALFRAME;


    if((!isConnectToMpu))
        return ;

    if(bstopTransimitFile)
        return;

    //start: refresh the time dalay of slide-windows
    //seek the start position of not recived
    int currentNotTransimit;
    for(currentNotTransimit=0;currentNotTransimit<wFrameNum;currentNotTransimit++)
    {
        bool hasRecived=((int)((uploadFileDataFlag[currentNotTransimit]&0x2)>>1)&&0x1);
        if(!hasRecived)
            break;
    }
    //get the count of unrecived in slide-windows
    int waitingForGet=0;
    for(int start=currentNotTransimit;start<wFrameNum;start++)
    {

        if(start-currentNotTransimit>MAXLISTLENGTH)
            break;

        bool hasTransimit=((int)((uploadFileDataFlag[start]&0x1))&&0x1);
        bool hasRecived=((int)((uploadFileDataFlag[start]&0x2)>>1)&&0x1);

        if(hasTransimit&&(!hasRecived))
            waitingForGet++;
    }

    //end: refresh the time dalay of slide-windows

    //send the message of getting file to mpu and refresh the flag
    QByteArray datashow;

    for(int count=0,j=currentNotTransimit;j<wFrameNum;j++)
    {
        if (count>MAXLISTLENGTH)
            break;


        if(isReadyTransmit == false)
            return ;

        //analysis flag:BYTE:  7 6 5 4 3 2        1             0
        //                    [timoutcount] [hasRecived] [hasTransimit]

        bool hasTransimit=((int)((uploadFileDataFlag[j]&0x1))&&0x1);
        //      bool hasRecived=((int)((uploadFileDataFlag[j]&0x2)>>1)&&0x1);
        int  timoutcount=(int)((uploadFileDataFlag[j]&0xFC)>>2);

        if(!hasTransimit||timoutcount>5)
        {
            //seek the unrecived frame and send message to mpu
            WORD wFrameId=j;
            int finishedTransimitCount=0;
            for(int ii=0;ii<wFrameNum;ii++)
            {
                if(((int)((uploadFileDataFlag[ii]&0x2)>>1)&&0x1))
                {
                    wLastFrameId=ii;
                    finishedTransimitCount++;
                }
            }

            for(int ii=0;ii<wFrameNum;ii++)
            {
                if(((int)((uploadFileDataFlag[ii]&0x1)>>1)&&0x0))
                {
                    wLastFrameId=ii;
                    break;
                }
            }

            if(wFrameId>wFrameNum-1)
                break;

            if((wFrameId==wFrameNum-1)&&(finishedTransimitCount<wFrameNum-1))
            {
                //skip if recived
                break;
            }

            //send message if unrecived
            uploadFileDataFlag[j]=uploadFileDataFlag[j]|0x1;
            uploadFileDataFlag[j]=uploadFileDataFlag[j]&0x3;
            sendTransimitMessageSlot(wFrameId,finishedTransimitCount);


            iTimeOutCount=100;
        }
        count++;
    }
}
/***********************************************************************************************
*函数名 : sendTransimitMessageSlot
*函数功能描述 : 划窗模式发送帧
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
void  CTransimitFile::sendTransimitMessageSlot(int wFrameId,int finishedTransimitCount)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_READFILE;
    message.data[0] = FUN_READFILE;
    message.data[1] = OBJ_FILEDATA;
    message.data[2] = 0x09;				//�޶���wFrameSeq
    message.data[3] = LOBYTE(wFrameId);
    message.data[4] = HIBYTE(wFrameId);
    message.data[5] = 0;
    emit sendTransimitMessage(message);
    emit KeyviaNoteBoxSetValue((int)finishedTransimitCount);
    emit KeyviaUpdataFileSetValue((int)finishedTransimitCount,(int)wFrameNum);


//    qDebug()<<"sendTransimitMessageSlot"<<wFrameId<<finishedTransimitCount;
}
/***********************************************************************************************
*函数名 : sendTransimitMessageByMPUSlot
*函数功能描述 : 透传模式发送帧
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
void  CTransimitFile::sendTransimitMessageByMPUSlot(int wFrameId)
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_UPDATAFILE;
    message.data[0] = FUN_WRITEFILE+0x80;
    message.data[1] = 0;
    message.data[2] = OBJ_FILEDATA;
    message.data[3] = 0x09;				//�޶���wFrameSeq
    message.data[4] = LOBYTE(wFrameId);
    message.data[5] = HIBYTE(wFrameId);
    message.data[6] = 0;
    emit sendTransimitMessage(message);
}
/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*set flag by Timer******************************************************/
/************************************************************************/
void  CTransimitFile::transimitFrameByListTimeOut()
{

    if(!busewindow)
        return;


    if(itransimitFrameByListCount==0)
        return;

    if(itransimitFrameByListCount>1)
    {

         itransimitFrameByListCount--;
         return;
    }

    if(itransimitFrameByListCount==1)
    {
        if(communicationType == SerialConnect)
            itransimitFrameByListCount=TIMESLICE/20;
        else
            itransimitFrameByListCount=TIMESLICE2/20;
    }


    if(!bGetStartFrame)
        return;

    if(bstopTransimitFile)
        return;


    transimiteFrameType = NORMALFRAME;
    if((isReadyTransmit == false)||(!isConnectToMpu))
    {
        return ;
    }

    for(int jj=0;jj<wFrameNum;jj++)
    {
        bool hasTransimit=((int)((uploadFileDataFlag[jj]&0x1))&&0x1);
        bool hasRecived=((int)((uploadFileDataFlag[jj]&0x2)>>1)&&0x1);

        if((hasTransimit)&&(!hasRecived))
        {
            uploadFileDataFlag[jj]+=0x4;//plus the count of timeout of current frame
        }
    }


    transimitNextFrameByQueues();
}
/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*stop timer after finish upload    *************************************/
/************************************************************************/
void  CTransimitFile::stopTimerAfterFinishtransimit()
{


//    stopTransimitFileSlot();

    //    qDebug()<<"stopTimerAfterFinishtransimit";
//    itransimitFrameByListCount=0;
//    isReadyTransmit=false;
//    bComIsBusy=false;
//    TransmitTimeoutCount=0;
}

/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*stop timer after finish download  *************************************/
/************************************************************************/
void  CTransimitFile::stopTimerAfterFinishtransimit(bool status,int value)
{
    (void)status;
    (void)value;




//    stopTransimitFileSlot();

    //    qDebug()<<"stopTimerAfterFinishtransimit 2";

//    itransimitFrameByListCount=0;
//    isReadyTransmit=false;
//    bComIsBusy=false;
//    TransmitTimeoutCount=0;
}

/************************************************************************/
/*frist add this note by Du 2021 04 28***********************************/
/*Confirm that there are no more than one "0x68" in the current frame ***/
/************************************************************************/
bool  CTransimitFile::checkCurrentFrameIfNoError(WORD FrameId,QByteArray data)
{

    (void)FrameId;

    if(data.length()!=16+PRE_FILEFRAME_MAXLENGTH+1)
    {
        //qDebug()<<"Check if Current Frame length is not 512+16+1"<<data.length();
        return true;
    }


    if(int(data[PRE_FILEFRAME_MAXLENGTH+16])==0x68)
    {
        //qDebug()<<"Current Frame CRC = 0x68 skip Frame"<<FrameId;
        return false;
    }

    char datafromMPU[8];
    char datafromMPU2[8];
    memcpy(datafromMPU,data.data(),8);


    for(int i=1;i<PRE_FILEFRAME_MAXLENGTH+16+1-8;i++)
    {
        memcpy(datafromMPU2,data.data()+i,8);

        if(0==memcmp(datafromMPU,datafromMPU2,8))
        {
            //            qDebug()<<"Current Frame Error Type:B"<<FrameId;
            return false;
        }
    }

    return true;

}
/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*transimit next frame of "get file" from mpu ***************************/
/************************************************************************/
void  CTransimitFile::transimitNextFrame()
{
   //qDebug()<<"get transimitNextFrame"<<wCurrentFrameId<<wFrameNum<<busewindow<<isReadyTransmit<< QDateTime::currentDateTime().time().toString(" hh:mm:ss.ms");


    if(bstopTransimitFile)
        return;


    TransmitTimeoutCount=0;

    if(busewindow)                                                //slide-window
    {

        if(checkWhenGetErrframe)
        {
            checkWhenGetErrframe=false;
            if(communicationType == SerialConnect)
                itransimitFrameByListCount=TIMESLICE/20;                 //this frame is error
            else
                itransimitFrameByListCount=TIMESLICE2/20;

            iTimeOutCount=20;
            return;
        }

        if((!isfirstframe)&&(wCurrentFrameId>0))
        {

            wCurrentFrameId--;                                      //seek the position of current frame id
        }

        for(int i=0;i<wFrameNum;i++)
        {

            if(i==wCurrentFrameId)
            {

                uploadFileDataFlag[i]=uploadFileDataFlag[i]|0x2;    //set flag of getting frame done, the "wCurrentFrameId" will refresh by other funtion
            }
        }

        if((isfirstframe)&&(!isFirstGetHmibinFileBody))
        {

            isfirstframe=false;
            memset(uploadFileDataFlag,0,sizeof(uploadFileDataFlag)); //set flag to "0" when get frist frame
        }

        if(isFirstGetHmibinFileBody)                                 //set flag to false when get frist frame
        {

            isfirstframe=false;
            isFirstGetHmibinFileBody=false;
        }

        if(communicationType == SerialConnect)
            itransimitFrameByListCount=TIMESLICE/20;                     //start time out timer
        else
            itransimitFrameByListCount=TIMESLICE2/20;

        iTimeOutCount=20;

    }
    else                                                            //no slide-window ,get next frame
    {
        transimiteFrameType = NORMALFRAME;


        TRXMessage message;
        message.type = 0;
        message.id = ID_READFILE;

        message.data[0] = FUN_READFILE;
        message.data[1] = OBJ_FILEDATA;
        message.data[2] = 0x09;
        message.data[3] = LOBYTE(wCurrentFrameId);
        message.data[4] = HIBYTE(wCurrentFrameId);
        message.data[5] = 0;
        emit sendTransimitMessage(message);
        emit KeyviaNoteBoxSetValue((int)wCurrentFrameId);
        emit KeyviaUpdataFileSetValue((int)wCurrentFrameId,(int)wFrameNum);


        if(isFirstGetHmibinFileBody)
        {
            isFirstGetHmibinFileBody=false;
        }

        iTimeOutCount=20;

       // qDebug()<<"transimitNextFrame"<<isFirstGetHmibinFileBody<<wCurrentFrameId<<wFrameNum;
    }


//    mutexTransimitNextFrame.unlock();


}
/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*transimit next frame of "send file" to mpu ****************************/
/************************************************************************/
void  CTransimitFile::transimitNextWriteFrame()
{
//  qDebug()<<"get transimitNextWriteFrame"<<wWriteCurrentFrameId<<wWriteFrameNum;
    transimiteFrameType = NORMALFRAME;
//    if((isReadyTransmit == false)||(!isConnectToMpu))
    if((!isConnectToMpu))
    {
        return ;
    }

    TransmitTimeoutCount=0;

    TRXMessage message;
    message.type = 0;
    message.id = ID_WRITEFILE;

    message.data[0] = FUN_WRITEFILE;
    message.data[1] = OBJ_FILEDATA;
    message.data[2] = 0x09;				//�޶���wFrameSeq
    message.data[3] = LOBYTE(wWriteCurrentFrameId);
    message.data[4] = HIBYTE(wWriteCurrentFrameId);
    message.data[5] = 0;
    if(wWriteCurrentFrameId < (wWriteFrameNum - 1))   //��������֡��Χ�ڴ���   ֡�Ŵ�0��ʼ
    {
        writeFileData.resize(PRE_FILEFRAME_MAXLENGTH);
        memcpy(writeFileData.data(), pWriteData + wWriteCurrentFrameId*PRE_FILEFRAME_MAXLENGTH, PRE_FILEFRAME_MAXLENGTH);
    }
    else if(wWriteCurrentFrameId == (wWriteFrameNum -1))   //����һ֡  ֡�Ŵ�0��ʼ
    {
        if (0 == wWriteLastFrameLength)
        {
            writeFileData.resize(PRE_FILEFRAME_MAXLENGTH);
            memcpy(writeFileData.data(), pWriteData + wWriteCurrentFrameId*PRE_FILEFRAME_MAXLENGTH, PRE_FILEFRAME_MAXLENGTH);
        }
        else
        {
            writeFileData.resize(wWriteLastFrameLength);
            memcpy(writeFileData.data(), pWriteData + wWriteCurrentFrameId*PRE_FILEFRAME_MAXLENGTH, wWriteLastFrameLength);
        }
    }
    emit KeyviaNoteBoxSetRange((int)wWriteFrameNum);

    emit KeyviaSendFileToMPUValue(wWriteCurrentFrameId,wWriteFrameNum);

    message.data.append(writeFileData);
    emit sendTransimitMessage(message);
//    pTimer->start(10000);
    iTimeOutCount=100;
}
/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*transimit next frame of "get file" from pc by MPU **********************/
/************************************************************************/
void  CTransimitFile::transimitNextFrameByMPU()
{
    //qDebug()<<"transimitNextFrameByMPU";
    transimiteFrameType = NORMALFRAME;

    if((isReadyTransmit == false)||(!isConnectToMpu))
    {
        return ;
    }

    TransmitTimeoutCount=0;

    TRXMessage message;
    message.type = 0;
    message.id = ID_UPDATAFILE;

    message.data[0] = FUN_WRITEFILE+0x80;
    message.data[1] = 0;
    message.data[2] = OBJ_FILEDATA;
    message.data[3] = 0x09;				//�޶���wFrameSeq
    message.data[4] = LOBYTE(wCurrentFrameId);
    message.data[5] = HIBYTE(wCurrentFrameId);
    message.data[6] = 0;
    emit sendTransimitMessage(message);
//    pTimer->start(1000);
    iTimeOutCount=20;
}
/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*transimit next frame of "send file" to pc by MPU **********************/
/************************************************************************/
void  CTransimitFile::transimitNextWriteFrameByMPU()
{
    //qDebug()<<"transimitNextWriteFrameByMPU";
    transimiteFrameType = NORMALFRAME;

    if((isReadyTransmit == false)||(!isConnectToMpu))
    {
        return ;
    }

    TransmitTimeoutCount=0;

    TRXMessage message;
    message.type = 0;
    message.id = ID_UPDATAFILE;

    message.data[0] = FUN_WRITEFILE + 0x80;
    message.data[1] = 0;
    message.data[2] = OBJ_FILEDATA;
    message.data[3] = 0x09;				//�޶���wFrameSeq
    message.data[4] = LOBYTE(wWriteCurrentFrameId);
    message.data[5] = HIBYTE(wWriteCurrentFrameId);
    message.data[6] = 0;

    if(wWriteCurrentFrameId < (wWriteFrameNum - 1))   //��������֡��Χ�ڴ���   ֡�Ŵ�0��ʼ
    {
        writeFileData.resize(PRE_FILEFRAME_MAXLENGTH);
        memcpy(writeFileData.data(), pWriteData + wWriteCurrentFrameId*PRE_FILEFRAME_MAXLENGTH, PRE_FILEFRAME_MAXLENGTH);
    }
    else if(wWriteCurrentFrameId == (wWriteFrameNum -1))   //����һ֡  ֡�Ŵ�0��ʼ
    {
        if (0 == wWriteLastFrameLength)
        {
            writeFileData.resize(PRE_FILEFRAME_MAXLENGTH);
            memcpy(writeFileData.data(), pWriteData + wWriteCurrentFrameId*PRE_FILEFRAME_MAXLENGTH, PRE_FILEFRAME_MAXLENGTH);
        }
        else
        {
            writeFileData.resize(wWriteLastFrameLength);
            memcpy(writeFileData.data(), pWriteData + wWriteCurrentFrameId*PRE_FILEFRAME_MAXLENGTH, wWriteLastFrameLength);
        }
    }
    message.data.append(writeFileData);
    emit sendTransimitMessage(message);
//    pTimer->start(10000);
    iTimeOutCount=100;
}
/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*Identify message and call next funtion ********************************/
/************************************************************************/
void  CTransimitFile::ReceveMessage(TRXMessage message)
{

    QByteArray data=message.data;


    WORD wFrameLength= MAKEWORD(data[1], data[2]);

    if(data.length()!=(wFrameLength+4))
    {
        qDebug()<<"wFrameLength error";
        return;
    }

//读MPU文件的返回报文，判断状态
    if(message.id == ID_READFILE)
    {

        iTimeOutCount=0;

        WORD wFrameLen;
//        pTimer->stop();
        iTimeOutCount=0;
        if ((0x20 == (data[10]&0x20)))//文件（MPU）读取失败
        {
            FinishUploadTransimitFile(false);
            qDebug()<<"FinishUploadTransimitFile false 1";
            return;
        }
//清零，获得报文长度
        reTransimitCount = 0;
        wFrameLen = MAKEWORD(data[1], data[2]);

//获得传输的文件名
        char tempchar[32];


        if(data.size()>46)
          memcpy(&tempchar, data.data() + 15, 32);

        QString tempcharstr(tempchar);
        //qDebug()<<tempcharstr;

        if(tempcharstr!="")
        {
            CurrentFileName=tempcharstr;
        }
//根据文件名，计算MD5值

        if((tempcharstr=="namedefine.dar")&&(!((MainWindow *)pKeyviaMainWindow)->bfristTimeGetNamedefine))
        {
            ((MainWindow *)pKeyviaMainWindow)->bfristTimeGetNamedefine=true;//标记第一次从MPU获取文件
            bSkipUploadNamedefine=false;
            BYTE CheckCrcA;
            BYTE CheckCrcB;
            memcpy(&CheckCrcA, data.data() + 53, 1);
            memcpy(&CheckCrcB, data.data() + 54, 1);
            CheckCrc=MAKEWORD(CheckCrcB,CheckCrcA);
          //qDebug()<<"namedefine.dar"<<QString::number(CheckCrc,16)<<QString::number(CheckNameDefineCrc,16);
        }
        else if((tempcharstr=="paraconf.dar")&&(!((MainWindow *)pKeyviaMainWindow)->bfristTimeGetParaConfig))
        {

            ((MainWindow *)pKeyviaMainWindow)->bfristTimeGetParaConfig=true;
            bSkipUploadParaconf=false;
            BYTE CheckCrcA;
            BYTE CheckCrcB;
            memcpy(&CheckCrcA, data.data() + 53, 1);
            memcpy(&CheckCrcB, data.data() + 54, 1);
            CheckCrc=MAKEWORD(CheckCrcB,CheckCrcA);
            //qDebug()<<"paraconf.dar"<<QString::number(wLocalParaConfCheck,16)<<QString::number(wMPUParaConfCheck,16);
        }
        else if((tempcharstr=="relaydisp.dar")&&(!((MainWindow *)pKeyviaMainWindow)->bfristTimeGetRelayDsip))
        {

            ((MainWindow *)pKeyviaMainWindow)->bfristTimeGetRelayDsip=true;
            bSkipUploadRelayDsip=false;
            BYTE CheckCrcA;
            BYTE CheckCrcB;
            memcpy(&CheckCrcA, data.data() + 53, 1);
            memcpy(&CheckCrcB, data.data() + 54, 1);
            CheckCrc=MAKEWORD(CheckCrcB,CheckCrcA);
            //qDebug()<<"relaydisp.dar"<<QString::number(wLocalRelayDispCheck,16)<<QString::number(wMPURelayDispCheck,16);
        }

        if((tempcharstr==QString::fromLatin1(ReadWaveDataName))&&(""!=QString::fromLatin1(ReadWaveDataName)))
        {


            BYTE CheckCrcA;
            BYTE CheckCrcB;
            memcpy(&CheckCrcA, data.data() + 53, 1);
            memcpy(&CheckCrcB, data.data() + 54, 1);
            CheckCrc=MAKEWORD(CheckCrcB,CheckCrcA);
            //WORD CheckCrc=MAKEWORD(CheckCrcB,CheckCrcA);
            //qDebug()<<"!!!!!!!!!!"<<QString::number(CheckwavedatafileCrc,16)<<QString::number(CheckCrc,16)<<tempcharstr<<QString::fromLatin1(ReadWaveDataName);
        }
//开始读文件
        if((0x34 == wFrameLen) && (OPE_STARTREAD == data[13]) && (0X3F == data[11]))
        {



//            qDebug()<<"start down file"<< QDateTime::currentDateTime().time().toString(" hh:mm:ss.ms");
            bGetStartFrame=true;

            bstopTransimitFile=false;


            //这句话没意义，本来想做文件传输时禁止更新数据库翻译文件的功能
            if(CurrentFileName=="db_lang_"+ qByteArrayCurrentLanguage.toLower()+".dar")
                bSkipDBlang=true;
            //hmiqn.dar文件在传输，禁止再次读hmiqn.dar
            if(CurrentFileName=="hmiqn.dar")
                bSkipHMIQN=true;


            BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
            BYTE code =(BYTE)message.data.at(message.data.length()-1);
            //计算帧校验,一般不会出问题，因为报文接收时已经交验过一次报文
            if(chackCode!=code)
            {
                qDebug()<<"check frame err!!!!!!!!";
                checkWhenGetErrframe=true;
                transimitNextFrame();
                return;
            }



            //计算分段数量和最后一段的长度
            memcpy(&dwFileLength, data.data() + 47, 4);
            wLastFrameLength = dwFileLength%PRE_FILEFRAME_MAXLENGTH;
            if (0 == wLastFrameLength)
                wFrameNum = dwFileLength/PRE_FILEFRAME_MAXLENGTH;
            else
                wFrameNum = dwFileLength/PRE_FILEFRAME_MAXLENGTH + 1;

            wTmpHMIBINFrameNum=wFrameNum;


            //重置当前帧=0
            wCurrentFrameId = 0;

            //如果不是重传，刷新一下读缓冲区
            if(!breStartTransimitFile)
            {
                memcpy(pReadData, data.data() + 15, 36);
            }

//qDebug()<<"wFrameNum start"<<breStartTransimitFile<<wCurrentFrameId<<CurrentHmiTargaName<<CurrentFileName;

            //获取文件的MD5值
            if(data.size()>54)
               crc = MAKEWORD(data[53],data[54]);
            //增量文件时，为了保证数据完整，将报文序号向前多要了2帧，并且向后多要了1帧
//            if(isFirstGetHmibinFileBody&&((CurrentFileName=="updata.hmibin")||(CurrentFileName=="updata.hmibin1")))
//            {
//                //set the range of frames from hmibin

//                wCurrentFrameId=(HmiBinFileStart+36)/PRE_FILEFRAME_MAXLENGTH;
//                if(wCurrentFrameId>0)
//                {
//                    wCurrentFrameId--;
//                }
//                if(wCurrentFrameId>0)
//                {
//                    wCurrentFrameId--;
//                }
//                int wFrameNumtemp=(HmiBinFileEnd+36+PRE_FILEFRAME_MAXLENGTH-1)/PRE_FILEFRAME_MAXLENGTH;

//                if(wFrameNumtemp<wFrameNum)
//                {
//                    wFrameNumtemp++;
//                }
//                if(wFrameNumtemp<wFrameNum)
//                {
//                    wFrameNum=wFrameNumtemp+1;
//                }
//                else
//                {
//                    wFrameNum=wFrameNumtemp;
//                }

//                                qDebug()<<"HmiBinFileEnd"<<HmiBinFileEnd<<wFrameNum;

//                //设置进度条的范围
//                emit KeyviaUpdataFileSetRange((int)wCurrentFrameId,(int)wFrameNum);

//                //升级树和映射表禁止使用划窗
//                if(CurrentHmiTargaName=="md5")
//                {
//                    busewindow=false;
//                }
//            }
            emit KeyviaNoteBoxSetRange((int)wFrameNum);
            transimitNextFrame();

           // qDebug()<<"start frame";

        }
//结束读文件
        else if((0x34 == wFrameLen) && (OPE_FINISHREAD == data[13]) && (0x3F == data[11]))
        {

           //qDebug()<<"stop down file"<<bStartTransimitFileFromMPU<<isDownloadFilefromUSB<< QDateTime::currentDateTime().time().toString(" hh:mm:ss.ms");

            itransimitFrameByListCount=0;

            iTimeOutTransNextFile=3;

            isReadyTransmit=true;
            bstopTransimitFile=true;
            bComIsBusy=false;
            TransmitTimeoutCount=0;
            wCurrentFrameId = 0;

            bStartTransimitFileFromMPU=false;


            if(data.length()<55)
                return;


            char name[32];
            memcpy(name, data.data() + 15, 32);
            DWORD newLength = MAKEDWORD(MAKEWORD(data[47],data[48]), MAKEWORD(data[49],data[50]));
            DWORD oddLength = MAKEDWORD(MAKEWORD(pReadData[32],pReadData[33]), MAKEWORD(pReadData[34], pReadData[35]));
            WORD crcTemp = MAKEWORD(data[53],data[54]);

            if ((newLength != oddLength)
                    || (crcTemp != CheckSum(pReadData + 36, oddLength))          //У��CRCУ����
                    || (0 != memcmp(name, pReadData, 32)))              //�����ļ�����
            {

               // qDebug()<<"OPE_FINISHREAD"<<isGetHmibinFileBody<<isGetHmibinFileInfo;


                if(OPE_FINISHREAD == data[13])
                {
                    FinishUploadTransimitFile(false);
                                        // qDebug()<<"OPE_FINISHREAD"<<isGetHmibinFileBody<<isGetHmibinFileInfo;
                }

                //读取增量文件的数据
                if(isGetHmibinFileBody)
                {

                    //                    qDebug()<<"finished file isGetHmibinFileBody";

                    //重置标志字
                    isGetHmibinFileBody=false;

                    //将数据放在一个数组中

                }


            }
            else
            {


                //从USB中读取文件，目前只有updata.tar.gz文件
                if(isDownloadFilefromUSB)
                {
                    qDebug()<<"Transimit File Finished From USB";

                    FinishUploadTransimitFile(true);

                    QByteArray log;
                    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+7,0,QString(name).toLatin1(),0));

                    QByteArray title;
                    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+6,0,"",0));

                    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

                    retrystartTransimitFile=0;
                    emit FinishDownloadfileFromUSB();
                    isDownloadFilefromUSB=false;
                    DownloadFileFromUSB(QString(name));
                }
                else//从MPU读取文件
                {

                     //qDebug()<<"Transimit File Finished From MPU"<<currentfileParam.fileName;

                    isDownloadFilefromUSB=false;
                    retrystartTransimitFile=0;


                    //文件名
                    if(QString(name)!="hmiqn.dar")//根据文件名添加HMI日志
                    {

                        if(((QString(name)=="paraconf.dar")&&(bStartGetParaConf))
                                ||((QString(name)=="relaydisp.dar")&&(bStartGetRelayDisp))
                                ||((QString(name)=="namedefine.dar")&&(bStartGetNamedefine))
                                ||((QString(name)!="")&&((bStartGetDBLang)||(bStartGetDisturbance))))
                        {


                            QByteArray log;
                            log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+8,0,QString(name).toLatin1(),0));

                            QByteArray title;
                            title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+6,0,"",0));

                            emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);
                        }
                    }

                    FinishUploadTransimitFile(true);


                    //如果是hmiqn.dar，写入该文件到制定路径
                    if (QString(name) == "hmiqn.dar")
                    {

                        QFile file(QDir::currentPath() + "/" +strCurrentDeviceDir + "/" +strCurrentDeviceName + "/"+strCurrentModuleName+"/" + "HMIQn.dar");

                        //这句话防止异常报文污染
                        if(bGetHMIQn)
                            return;



                        //先读取本地文件，然后对比文件，如果不一致则更新文件
                        if(true == file.open(QIODevice::ReadOnly))
                        {
                            QByteArray fileTemp;
                            fileTemp=file.readAll();

                            DWORD oddLength = MAKEDWORD(MAKEWORD(pReadData[32],pReadData[33]), MAKEWORD(pReadData[34], pReadData[35]));

                            if(oddLength>0x5FFFFE)
                            {
                                qDebug()<<"Get File Length Error";
                                return;
                            }

                            char HMIFileData[oddLength];
                            memcpy(HMIFileData,pReadData+36,oddLength);


                            bool ok=false;

                            if(fileTemp.length()!=int(oddLength))
                                ok=true;
                            else
                            {
                                if(memcmp(HMIFileData,fileTemp.data(),oddLength)!=0)
                                    ok=true;
                            }

                            if(ok)
                            {
                                file.close();
                                if(true == file.open(QIODevice::ReadWrite))
                                {
                                    file.resize(0);
                                    file.write(HMIFileData,oddLength);
                                    file.close();
                                }

                                bGetHMIQn=true;
                                bStartGetHMIQn=false;

                                QProcess::startDetached("sync");

                                usleep(100000);
                                moduleobject->updateHMIDILCConfigObejct();
                            }
                            else
                            {
                                file.close();
                            }
                        }
                        else//本地没有该文件，直接文件到制定路径
                        {
                            file.close();

                            DWORD oddLength = MAKEDWORD(MAKEWORD(pReadData[32],pReadData[33]), MAKEWORD(pReadData[34], pReadData[35]));

                            if(oddLength>0x5FFFFE)
                            {
                                qDebug()<<"Get File Length Error";
                                return;
                            }

                            char HMIFileData[oddLength];
                            memcpy(HMIFileData,pReadData+36,oddLength);

                            if(true == file.open(QIODevice::ReadWrite))
                            {
                                file.resize(0);
                                file.write(HMIFileData,oddLength);
                                file.close();
                            }
                            QProcess::startDetached("sync");

                            moduleobject->updateHMIDILCConfigObejct();
                        }
                    }


//                    qDebug()<<"Transimit File Finished From Mpu"<<QString(name);

                    //防止异常情况不能读取录波文件
                    if(bleaveDisturbance)
                    {
                        bleaveDisturbance=false;
                        return;
                    }
                }
            }
        }
        else if((0x3E == data[11]))//正常帧报文
        {

            if (0 != data[15])
            {


                FinishUploadTransimitFile(false);


                qDebug()<<"Transimit File False:Not Open"<<currentfileParam.fileName;

                stopTransimitFile(currentfileParam);


                return;
            }
            wCurrentFrameId = MAKEWORD(data[13],data[14]);


// qDebug()<<"normal down file"<<busewindow<<isGetHmibinFileInfo<<isGetHmibinFileBody<<wCurrentFrameId<< QDateTime::currentDateTime().time().toString(" hh:mm:ss.ms");

//            if(wCurrentFrameId==0)
//                bstopTransimitFile=false;


            if(wCurrentFrameId < (wFrameNum -1))
            {
                //对比校验码

                BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
                BYTE code =(BYTE)message.data.at(message.data.length()-1);

                //校验码一致，写数据到缓冲区
                if(chackCode==code)
                {
                    memcpy(pReadData + 36 + wCurrentFrameId*PRE_FILEFRAME_MAXLENGTH, data.data()+16, PRE_FILEFRAME_MAXLENGTH);


                    if(!checkCurrentFrameIfNoError(wCurrentFrameId,data))
                    {
                        checkWhenGetErrframe=true;
                        //qDebug()<<"check Frame Error";
                        transimitNextFrame();
                        return;
                    }

                    wCurrentFrameId++;
                }
                else
                {
                    //校验不通过重读此帧
                    qDebug()<<"check frame err!!!!!!!!"<<wCurrentFrameId;
                    checkWhenGetErrframe=true;
                    transimitNextFrame();
                    return;
                }


                //报文第一帧，用来获取增量升级包中记载的文件长度
                if(isGetHmibinFileInfo&&(wCurrentFrameId==1))
                {
                    char md5fileLengthChar[16];
                    memcpy(md5fileLengthChar,pReadData+36,16);
                    md5fileLength=0;
                    for (int i=0;i<15;i++)
                    {
                        if((md5fileLengthChar[i]>47)&&(md5fileLengthChar[i]<58))
                        {
                            md5fileLength+=pow(10,14-i)*(md5fileLengthChar[i]-48);
                        }
                    }
                    char UpdataTreelengthChar[16];
                    memcpy(UpdataTreelengthChar,pReadData+52,16);
                    UpdataTreelength=0;
                    for (int i=0;i<15;i++)
                    {
                        if((UpdataTreelengthChar[i]>47)&&(UpdataTreelengthChar[i]<58))
                        {
                            UpdataTreelength+=pow(10,14-i)*(UpdataTreelengthChar[i]-48);
                        }
                    }

                                 //   qDebug()<<"emit GetHmibinFileInfo OK";
                    emit haveGetHmibinFileInfoSignal(md5fileLength,UpdataTreelength);

                    isGetHmibinFileInfo=false;
                    //                    isGetHmibinFileBody=false;


                    return;
                }
                checkWhenGetErrframe=false;

                //报文第一帧，用来判断是否可以跳过读文件，加快开机速度
                if((wCurrentFrameId==1)&&(CurrentFileName=="namedefine.dar"))
                {
                    TFileHead head;
                    char temp[sizeof(TFileHead)];
                    memcpy(&temp,data.data()+16,sizeof(TFileHead));
                    head=moduleobject->ReversFileHead(temp);

//                                       qDebug()<<"bSkipUploadNamedefine"<<QString::number(CheckCrc,16)<<QString::number(CheckNameDefineCrc,16)<<QString::number(CheckNameDefineCrcNew,16)<<QString::number(head.wrsv,16);

                    //CheckNameDefineCrc来自开机时读取的文件的校验码
                    if(CheckCrc==CheckNameDefineCrc)
                    {
                        //V1不能跳过
                        bool skip=true;
                        QStringList currentMPUVersionStrlist;
                        currentMPUVersionStrlist=iMPUVersionStr.split(".");
                        if((currentMPUVersionStrlist[0]!="V1")&&(CheckNameDefineCrcNew!=head.wrsv))
                            skip=false;


                        if(skip)
                        {
                            if(CheckNameDefineHeadMPUandLocal(head,CheckNameDefineHead))
                            {
                                if(!bSkipUploadNamedefine)
                                {
                                    emit KeyviaNoteBoxSetValue((int)wFrameNum);
//                                    emit FinishUploadTransimitFile(false);

                                    stopTransimitFileSlot();

                                    emit skipUploadNamedefine();
                                }
                                bSkipUploadNamedefine=true;
                                return;
                            }
                        }
#if KeyviaTestSkipFile
                        emit KeyviaNoteBoxSetValue((int)wFrameNum);
                        emit FinishUploadTransimitFile(false);
                        emit skipUploadNamedefine();
#endif
                    }
                }
                else if((wCurrentFrameId==1)&&(CurrentFileName=="paraconf.dar"))
                {
                    TFileHead head;
                    char temp[sizeof(TFileHead)];
                    memcpy(&temp,data.data()+16,sizeof(TFileHead));
                    head=moduleobject->ReversFileHead(temp);

                   // qDebug()<<QString::number(wLocalParaConfCheck,16)<<QString::number(wMPUParaConfCheck,16);


                    if(wLocalParaConfCheck == wMPUParaConfCheck)
                    {

                        bool skip=true;
                        QStringList currentMPUVersionStrlist;
                        currentMPUVersionStrlist=iMPUVersionStr.split(".");
                        if((currentMPUVersionStrlist[0]!="V1")&&(CheckParaConfCrcNew!=head.wrsv))
                            skip=false;

                                               // qDebug()<<QString::number(CheckParaConfCrcNew,16)<<QString::number(head.wrsv,16);

                        if(skip)
                        {
                            if(CheckNameDefineHeadMPUandLocal(head,parahead))
                            {
                                ((MainWindow *)pKeyviaMainWindow)->bfristTimeGetParaConfig=true;

                                if(!bSkipUploadParaconf)
                                {
                                    stopTransimitFileSlot();


                                    emit KeyviaNoteBoxSetValue((int)wFrameNum);
//                                    emit FinishUploadTransimitFile(false);
                                    emit skipUploadpara();

                                }
                                bSkipUploadParaconf=true;
                                return;
                            }
                        }

#if KeyviaTestSkipFile
                        emit KeyviaNoteBoxSetValue((int)wFrameNum);
                        emit FinishUploadTransimitFile(false);
                        emit skipUploadpara();
#endif
                    }

                }
                else if((wCurrentFrameId==1)&&(CurrentFileName=="relaydisp.dar"))
                {
                    TFileHead head;
                    char temp[sizeof(TFileHead)];
                    memcpy(&temp,data.data()+16,sizeof(TFileHead));
                    head=moduleobject->ReversFileHead(temp);


                    if(wLocalRelayDispCheck == wMPURelayDispCheck)
                    {

                        bool skip=true;
                        QStringList currentMPUVersionStrlist;
                        currentMPUVersionStrlist=iMPUVersionStr.split(".");
                        if((currentMPUVersionStrlist[0]!="V1")&&(CheckRelayDispCrcNew!=head.wrsv))
                            skip=false;


                        //                        qDebug()<<QString::number(CheckRelayDispCrcNew,16)<<QString::number(head.wrsv,16);

                        if(skip)
                        {
                            if(CheckNameDefineHeadMPUandLocal(head,relayhead))
                            {
                                ((MainWindow *)pKeyviaMainWindow)->bfristTimeGetRelayDsip=true;
                                if(!bSkipUploadRelayDsip)
                                {

                                    stopTransimitFileSlot();

                                    //                                qDebug()<<"bSkipUploadRelayDsip";
//                                    emit FinishUploadTransimitFile(false);
                                    emit KeyviaNoteBoxSetValue((int)wFrameNum);
                                    emit skipUploadrelay();

                                }
                                bSkipUploadRelayDsip=true;
                                return;
                            }
                        }
#if KeyviaTestSkipFile
                        emit FinishUploadTransimitFile(false);
                        emit KeyviaNoteBoxSetValue((int)wFrameNum);
                        emit skipUploadrelay();
#endif
                    }

                }
                //数据库翻译文件比较小，每次开机都读一下
                else if((wCurrentFrameId==1)&&(CurrentFileName==dbLangFileName))
                {

//                    QByteArray tmpdata=data.mid(16,data.length()-1);

//                    if(data.length()>16+PRE_FILEFRAME_MAXLENGTH)
//                    {
//                      WORD CheckDBlangCrc=((MainWindow*)(pKeyviaMainWindow))->DAE_CheckCRC16((BYTE*)tmpdata.data(),PRE_FILEFRAME_MAXLENGTH,true);
//                      if(CheckDBlangCrc==CheckDBlangCrcNew)
//                      {
//                          ((MainWindow *)pKeyviaMainWindow)->bfristTimeGetDBlang=true;
//                          if(!bSkipUploadDBlang)
//                          {
//                              emit FinishUploadTransimitFile(false);
//                              emit KeyviaNoteBoxSetValue((int)wFrameNum);
//                              emit skipUploadBDlang();
//                          }
//                          bSkipUploadDBlang=true;
//                          return;

//                      }

//                    }
                }
// qDebug()<<3;
                //重读文件时，处理当前帧数
                if(breStartTransimitFile&&(wCurrentFrameId==1))
                {
                    breStartTransimitFile=false;
                    wCurrentFrameId=wLastFrameId;

                    if(busewindow)
                    {
                        busewindow=false;

                        if(wCurrentFrameId>wFrameNum-MAXLISTLENGTH)
                        {
                            wCurrentFrameId=wFrameNum-MAXLISTLENGTH;
                        }
                        else if(wCurrentFrameId< MAXLISTLENGTH)
                        {
                            wCurrentFrameId=0;
                        }
                        else
                        {
                            wCurrentFrameId-=MAXLISTLENGTH;
                        }
                    }
                }
//qDebug()<<"transimitNextFrame";

//              if(!busewindow)

                //qDebug()<<"transimitNextFrame OK";
                  transimitNextFrame();
            }
            //收到最后一帧，结束读操作
            else if(wCurrentFrameId == (wFrameNum - 1 ))
            {
                if (0 == wLastFrameLength)
                    memcpy(pReadData + 36 + wCurrentFrameId*PRE_FILEFRAME_MAXLENGTH, data.data()+16, PRE_FILEFRAME_MAXLENGTH);
                else
                    memcpy(pReadData + 36 + wCurrentFrameId*PRE_FILEFRAME_MAXLENGTH,data.data()+16,wLastFrameLength);

//qDebug()<<"the end frame"<<wLastFrameLength<<wCurrentFrameId;




               if((!isGetHmibinFileBody)&&(!isGetHmibinFileInfo))
                   stopTransimitFile(currentfileParam);
               else
               {
                   if(busewindow)
                       busewindow=false;

                      saveUpdateTempFiles();
               }
            }
        }
    }
    else if(message.id == ID_WRITEFILE)
    {
        WORD wFrameLen;
        //pTimer->stop();

        iTimeOutCount=0;

        if ((0x20 == (data[10]&0x20)))
        {
            FinishDownloadTransimitFile(false,ID_WRITEERR);
            return;
        }
        wFrameLen = MAKEWORD(data[1], data[2]);
        reTransimitCount = 0;


        if((0x3F == data[11]) && (0x34 == wFrameLen) && (OPE_STARTWRITE == data[13]))
        {
            wWriteCurrentFrameId = 0;
            if (0 == data[14])
            {
                transimitNextWriteFrame();
            }
            else
            {
                int value;
                value = (int)(data[14] & 0xFF);
                FinishDownloadTransimitFile(false,value);
            }
        }
        else if((0x3F == data[11]) && (0x34 == (BYTE)wFrameLen) && (OPE_FINISHWRITE == data[13]))
        {

            bStartTransimitFileFromMPU=false;


            wWriteCurrentFrameId = 0;
            if (0 == data[14])
            {
                FinishDownloadTransimitFile(true,0);

                KeyviaSendFileToMPUValue(0,0);
                emit HideKeyviaNoteBox();
            }
            else
            {
                int value;
                value = (int)(data[14] & 0xFF);
                emit FailedSaveImageToUsb();
                bStartTransimitFileFromMPU=false;
                FinishDownloadTransimitFile(false,value);
            }

            //            qDebug()<<"OPE_FINISHWRITE";

        }
        else if((0x3E == data[11]))//�յ�����֡
        {
            wWriteCurrentFrameId = MAKEWORD(data[13],data[14]);
            BYTE statue = data[15];
            if ((statue == 1) || (wWriteCurrentFrameId > wWriteFrameNum))       //����ʧ��
            {
                FinishDownloadTransimitFile(false,ID_UNKWONFILE);
                bStartTransimitFileFromMPU=false;
                emit FailedSaveImageToUsb();
                return;
            }

            if (wWriteCurrentFrameId < wWriteFrameNum)
            {
                emit KeyviaNoteBoxSetValue((int)wWriteCurrentFrameId);
                transimitNextWriteFrame();
            }
            else if(wWriteCurrentFrameId == wWriteFrameNum)
            {
//                qDebug()<<"wWriteCurrentFrameId == wWriteFrameNum";
                stopTransimitFile(currentfileParam);
            }

        }

    }
    else if(message.id == ID_UPDATAFILE)
    {
        WORD wFrameLen;
        //pTimer->stop();
        iTimeOutCount=0;

        if ((0x20 == (data[10]&0x20)))
        {
            FinishDownloadTransimitFile(false,ID_WRITEERR);
            return;
        }
        wFrameLen = MAKEWORD(data[1], data[2]);
        reTransimitCount = 0;


        if((0x3F == data[10]) && (0x33 == wFrameLen) && (OPE_STARTWRITE == data[12]))
        {
            TRXMessage message2;
            message2.type = 0;
            message2.id = ID_UPDATAFILE;
            message2.data[0] = 0x80+32;
            message2.data[1] = 0;
            message2.data[2] = 63;			//�޶���
            message2.data[3] = 0x09;		//��������
            message2.data[4] = 3;		//��������
            message2.data[5] = 0;		//��������
            memcpy(message2.data.data() + 6, message.data.data()+5, 32+8);

            wWriteCurrentFrameId = 0;
            if (0 == data[13])
            {
                emit sendTransimitMessage(message2);
            }
            else if(0 != data[13])
            {
                int value;
                value = (int)(data[13] & 0xFF);
                FinishDownloadTransimitFile(false,value);

            }
        }
        else if((0x3F == data[11]) && (0x33 == (BYTE)wFrameLen) && (OPE_FINISHWRITE == data[12]))
        {
            TRXMessage message2;
            message2.type = 0;
            message2.id = ID_UPDATAFILE;
            message2.data[0] = 0x80+32;
            message2.data[1] = 0;
            message2.data[2] = 63;			//�޶���
            message2.data[3] = 0x09;		//��������
            message2.data[4] = 4;		//��������
            message2.data[5] = 0;		//��������
            memcpy(message2.data.data() + 6, message.data.data()+5, 32+8);
            wWriteCurrentFrameId = 0;
            if (0 == data[13])
            {
                emit sendTransimitMessage(message2);
                emit FinishDownloadTransimitFile(true,0);
            }
            else
            {
                int value;
                value = (int)(data[13] & 0xFF);
                FinishDownloadTransimitFile(false,value);
            }
        }
        else if((0x3E == data[11]))//�յ�����֡
        {
            wWriteCurrentFrameId = MAKEWORD(data[12],data[13]);
            BYTE statue = data[14];

            if ((statue == 1) || (wWriteCurrentFrameId > wWriteFrameNum))       //����ʧ��
            {
                FinishDownloadTransimitFile(false,ID_UNKWONFILE);
                return;
            }

            if (wWriteCurrentFrameId < wWriteFrameNum)
            {
                transimitNextWriteFrameByMPU();
            }
            else if(wWriteCurrentFrameId == wWriteFrameNum)
            {

                qDebug()<<"wWriteCurrentFrameId == wWriteFrameNum";
                stopTransimitFile(currentfileParam);
            }
        }
    }
    else if(message.id==ID_HMIWRITEFILE)
    {
        //透明传输

#ifdef Q_OS_WIN
        return;
#endif
        WORD wOperaType=MAKEWORD(message.data[13],message.data[14]);

        // qDebug()<<"ID_HMIWRITEFILE"<<wOperaType;

        if (wOperaType == Fun1)//发送确认报文
        {
            TRXMessage message2;
            message2.id=ID_HMIWRITEFILE;
            message2.data[0] = 1;
            message2.data[1] = 0;			//
            message2.data[2] = 0x00;		//�޶���
            message2.data[3] = 0x00;		//��������
            message2.data[4] = 0x00;		//��������
            message2.data[5] = 0x00;		//��������
            message2.data[6] = 0x00;		//��������
            message2.data[7] = 0x00;		//��������
            sendTransimitMessage(message2);
        }
        else if (wOperaType == Fun2)//发送确认报文后，会收到目的端口号和源端口号，用来透明传输
        {

            m_wDesPort=MAKEWORD(message.data[15],message.data[16]);
            m_wSrcPort=MAKEWORD(message.data[17],message.data[18]);
//                        KeyviaDebug()<<"m_wDesPort"+QString::number(m_wDesPort);;
//                        KeyviaDebug()<<"m_wSrcPort"+QString::number(m_wSrcPort);;
        }
        else if (wOperaType == Fun3)//下边两种Fun均进入透明传输函数
        {
            DownloadFile(message);
        }

        else if (wOperaType == 0x2020)
        {
            DownloadFile(message);
        }

    }
    else if(message.id==ID_HMIREADFILE)
    {

        WORD wOperaType=MAKEWORD(message.data[13],message.data[14]);

        qDebug()<<"ID_HMIREADFILE"<<wOperaType;
    }
}
/***********************************************************************************************
*函数名 : CheckNameDefineHeadMPUandLocal
*函数功能描述 : 检查NameDefine的头文件是否一致（MPU第一帧和本地文件对比）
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
bool  CTransimitFile::CheckNameDefineHeadMPUandLocal(TFileHead mpu,TFileHead local)
{
    //   qDebug()<<"Check Head"<<QString::number(mpu.wrsv,16)<<QString::number(local.wrsv,16);

    if(mpu.wCheck!=local.wCheck)
        return false;
    if(mpu.wrsv!=local.wrsv)
        return false;
    if(mpu.bFlagNew2!=local.bFlagNew2)
        return false;
    if(mpu.bFlagNew1!=local.bFlagNew1)
        return false;
    if(mpu.sysTime.Day!=local.sysTime.Day)
        return false;
    if(mpu.sysTime.Hour!=local.sysTime.Hour)
        return false;
    if(mpu.sysTime.Minute!=local.sysTime.Minute)
        return false;
    if(mpu.sysTime.Month!=local.sysTime.Month)
        return false;
    if(mpu.sysTime.MSecond!=local.sysTime.MSecond)
        return false;
    if(mpu.sysTime.Second!=local.sysTime.Second)
        return false;
    if(mpu.sysTime.Week!=local.sysTime.Week)
        return false;
    if(mpu.sysTime.Year!=local.sysTime.Year)
        return false;
    if(mpu.dwMagic!=local.dwMagic)
        return false;
    if(mpu.wVersion!=local.wVersion)
        return false;

    return true;
}

/******************************************************/
/*frist add this note by Du 2020 01 09*****************/
/*call next funtion after transmited(from usb)*********/
/******************************************************/
void  CTransimitFile::DownloadFileFromUSB(QString strName)
{
    int dotcut;
    dotcut=strName.indexOf(".");

    DWORD oddLength = MAKEDWORD(MAKEWORD(pReadData[32],pReadData[33]), MAKEWORD(pReadData[34], pReadData[35]));

    if(oddLength>0x5FFFFE)
    {
        qDebug()<<"Get File Length Error";
        return;
    }

    char HMIFileData[oddLength];
    memcpy(HMIFileData,pReadData+36,oddLength);

    if ((strName.right(strName.length()-dotcut) == ".tar.gz")||(strName.right(strName.length()-dotcut) == ".tar.gz1"))
    {
        QFile file(QString("/usr")+"/updata/" + "updata.tar.gz");
        if(true == file.open(QIODevice::ReadWrite))
        {
            file.resize(0);
            file.write(HMIFileData,oddLength);
            file.close();
            QProcess::startDetached("sync");
            QString runUpdata = QString("sh /usr/updata/upgrade.sh");
            QProcess::startDetached(runUpdata);
        }
        QProcess::startDetached("sync");
        return;
    }
}
/************************************************************************/
/*frist add this note by Du 2020 01 09***********************************/
/*Identify type and call next funtion after transmited(not from usb)*****/
/************************************************************************/
void  CTransimitFile::DownloadFile(TRXMessage message)
{
    WORD	wDataLen;
    BYTE	byFileOptType;
    //BYTE	byFileClass;
    //BYTE	*pRxData = message.data.data();
    //WORD m_wPreFrameLen;
    //���ݳ���
    wDataLen = MAKEWORD(message.data[19], message.data[20]);

    // qDebug()<<"***********"<<QString::number(message.data[19])<<QString::number(message.data[20])<<QString::number(message.data[21])<<QString::number(message.data[22]);

    // qDebug()<<message.data.toHex();

    if (wDataLen <= 0)
    {
        return;
    }

    //�ļ�����
    //byFileClass = message.data[21];

    //�����ļ�����
    byFileOptType = message.data[22];
#ifdef Q_OS_LINUX
    //用来驱动首页左上角的 “PC ON LINE”
    emit receivedMessageFromPC();
#endif

 // KeyviaDebug()<<"Tset "+QString::number(byFileOptType);
    switch(byFileOptType)//操作码
    {


    case OPT_UPDATE_SCREEN_TRANS:
    {

        if(bsendMessageToPC)
            return;

        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);
        if(code!=chackCode)
            return;

        //接收到OPT_UPDATE_SCREEN_TRANS报文后，刷新截屏线程控制字
        pScreenshot->PrePareScreen();



        if(0x1==message.data[23])//点击事件
        {
#ifdef Q_OS_LINUX



            if(message.data.size()<29)
                return;


            WORD X= MAKEWORD(message.data[24],message.data[25]);
            WORD Y= MAKEWORD(message.data[26],message.data[27]);


            //一开始在QT内部模拟事件给控件，后来发现容易崩溃，所以改用模拟驱动的触摸事件
            emit getRemotePoint(X,Y);

            //处理完点击事件后，返回报文，维护软件收到报文后会将坐标清理，防止误发报文

            TRXMessage message2;
            message2.id=ID_HMIWRITEFILE;

            message2.data.resize(12);

            message2.data[0] = 0x00;
            message2.data[1] = DIRECT_HMI_TO_WINDOWS;

            //源端口号
            message2.data[2] = LOBYTE(m_wDesPort);
            message2.data[3] = HIBYTE(m_wDesPort);

            //目的端口号
            message2.data[4] = LOBYTE(m_wSrcPort);
            message2.data[5] = HIBYTE(m_wSrcPort);

            //数据长度
            message2.data[6] = LOBYTE(4);
            message2.data[7] = HIBYTE(4);

            //文件类型
            message2.data[8] = SCREEN_SHOT;

            //操作类型
            message2.data[9] = OPT_FILE_SCREEN_TRANS;

            message2.data[9] = 0x01;

            message2.data[10] = X;
            message2.data[11] = Y;
            emit sendTransimitMessage(message2);
#endif

        }
        else if(0x2==message.data[23])//收到屏幕投屏请求
        {
#ifdef Q_OS_LINUX

            bsendMessageToPC=true;
            isendMessageToPCTimeOut=0;
            pScreenshot->refreshDataSlice(message);//首先根据本地序号矩阵和远程序号矩阵获得需要传输的块号

            m_wDesPort=MAKEWORD(message.data[17],message.data[18]);
            m_wSrcPort=MAKEWORD(message.data[19],message.data[20]);


            int currentSize=11;

            TRXMessage messageDataToPC;
            messageDataToPC.id=ID_HMIWRITEFILE;

            messageDataToPC.data.resize(11);
            messageDataToPC.data[0] = 0x00;
            messageDataToPC.data[1] = DIRECT_HMI_TO_WINDOWS;

            //源端口号
            messageDataToPC.data[2] = LOBYTE(m_wDesPort);
            messageDataToPC.data[3] = HIBYTE(m_wDesPort);

            //目的端口号
            messageDataToPC.data[4] = LOBYTE(m_wSrcPort);
            messageDataToPC.data[5] = HIBYTE(m_wSrcPort);

            //数据长度
            messageDataToPC.data[6] = LOBYTE(0);
            messageDataToPC.data[7] = HIBYTE(0);

            //文件类型
            messageDataToPC.data[8] = SCREEN_SHOT;

            //操作类型
            messageDataToPC.data[9] = OPT_FILE_SCREEN_TRANS;

            messageDataToPC.data[10] = 0x02;


            for(int i=0;i<6;i++)
                for(int j=0;j<8;j++)
                    if(pScreenshot->bScreenShotDataSliceShouldBeSend[i][j]!=0)//根据需要传输的块号组织报文
                    {

                        BYTE x=i;
                        BYTE y=j;

                        if(x>=6)
                        {
                            bsendMessageToPC=false;
                            return;
                        }
                        if(y>=8)
                        {
                            bsendMessageToPC=false;
                            return;
                        }
                        pScreenshot->LZWCode(x,y);//压缩对应的块

                        int bufSize=pScreenshot->buffer.length();

                        if((currentSize+bufSize)<900)//数据长度小于900时，累加报文
                        {

                            messageDataToPC.data.resize(currentSize+4);

                            messageDataToPC.data[currentSize++]=x;
                            messageDataToPC.data[currentSize++]=y;
                            messageDataToPC.data[currentSize++]=pScreenshot->ScreenShotDataSlice[x][y];

                            messageDataToPC.data[currentSize++]=LOBYTE(bufSize);
                            messageDataToPC.data[currentSize++]=HIBYTE(bufSize);

                            messageDataToPC.data.resize(currentSize+bufSize);

                            memcpy(messageDataToPC.data.data()+currentSize,pScreenshot->buffer.data(),bufSize);

                            currentSize+=bufSize;


                        }
                        else
                        {

                            //如果数据长度大于900，先发送当前报文，然后组织下一帧报文
                            messageDataToPC.data[6] = LOBYTE(messageDataToPC.data.size()-8);
                            messageDataToPC.data[7] = HIBYTE(messageDataToPC.data.size()-8);

                            emit sendTransimitMessage(messageDataToPC);


                            QTime delayTime = QTime::currentTime().addMSecs(5);
                            while( QTime::currentTime() < delayTime)
                            {
                                QCoreApplication::processEvents(QEventLoop::AllEvents, 4);
                            }

                            messageDataToPC.data.resize(11);

                            currentSize=11;

                            messageDataToPC.data.resize(currentSize+4);

                            messageDataToPC.data[currentSize++]=x;
                            messageDataToPC.data[currentSize++]=y;
                            messageDataToPC.data[currentSize++]=pScreenshot->ScreenShotDataSlice[x][y];

                            messageDataToPC.data[currentSize++]=LOBYTE(bufSize);
                            messageDataToPC.data[currentSize++]=HIBYTE(bufSize);

                            messageDataToPC.data.resize(currentSize+bufSize);

                            memcpy(messageDataToPC.data.data()+currentSize,pScreenshot->buffer.data(),bufSize);

                            currentSize+=bufSize;
                        }

                    }

            //如果有数据，将当前报文发出去
            if(currentSize!=11)
            {
                messageDataToPC.data[6] = LOBYTE(messageDataToPC.data.size()-8);
                messageDataToPC.data[7] = HIBYTE(messageDataToPC.data.size()-8);

                emit sendTransimitMessage(messageDataToPC);
            }


            QTime delayTime = QTime::currentTime().addMSecs(20);
            while( QTime::currentTime() < delayTime)
            {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 19);
            }

            //透传LED数据 屏幕亮灭 彩色矩形数据
            updataLEDstatusToPC(((MainWindow*)(pKeyviaMainWindow))->leds->messagedata);
#endif
        }
        else if(0x3==message.data[23])
        {


        }

        else if(0x6==message.data[23])
        {


        }

        bsendMessageToPC=false;
    }
        break;
    case OPT_HEATBEAT_HMITOPC://心跳报文
    {

        TRXMessage message2;
        message2.id=ID_HMIWRITEFILE;

        message2.data.resize(18);

        message2.data[0] = 0x00;
        message2.data[1] = DIRECT_HMI_TO_WINDOWS;

        //源端口号
        message2.data[2] = LOBYTE(m_wDesPort);
        message2.data[3] = HIBYTE(m_wDesPort);

        //目的端口号
        message2.data[4] = LOBYTE(m_wSrcPort);
        message2.data[5] = HIBYTE(m_wSrcPort);

        //数据长度
        message2.data[6] = LOBYTE(10);//数据体长度
        message2.data[7] = HIBYTE(10);//数据体长度

        //文件类型
        message2.data[8] = FT_FILE_CLASS;

        //操作类型
        message2.data[9] = OPT_HEATBEAT_HMITOPC;

        quint64 time=QDateTime::currentDateTime().toMSecsSinceEpoch();

        memcpy(message2.data.data()+10,(BYTE*)&time,8);

        emit sendTransimitMessage(message2);

    }
       break;
    case OPT_FILE_PREPARE://打包文件报文
    {
        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);
        if(code!=chackCode)
            return;


        //初始化备份参数
        memset(&TransparentBackupFiles,0,sizeof(KeyviaTransparentBackupStruct));

        //获取备份类型
        TransparentBackupFiles.bBackupFileListA= message.data[23];
        TransparentBackupFiles.bBackupFileListB= message.data[24];
        TransparentBackupFiles.bBackupFileListC= message.data[25];
        TransparentBackupFiles.bBackupTargetA= message.data[26];
        TransparentBackupFiles.bBackupTargetB= message.data[27];
        TransparentBackupFiles.wMAXLENGTH=MAKEWORD(message.data[28], message.data[29]);

        TRXMessage message2;
        message2.id=ID_HMIWRITEFILE;

        message2.data.resize(10+sizeof(KeyviaTransparentBackupStruct));

        message2.data[0] = 0x00;
        message2.data[1] = DIRECT_HMI_TO_WINDOWS;

        //源端口号
        message2.data[2] = LOBYTE(m_wDesPort);
        message2.data[3] = HIBYTE(m_wDesPort);

        //目的端口号
        message2.data[4] = LOBYTE(m_wSrcPort);
        message2.data[5] = HIBYTE(m_wSrcPort);

        //数据长度
        message2.data[6] = LOBYTE(2+sizeof(KeyviaTransparentBackupStruct));//数据体长度
        message2.data[7] = HIBYTE(2+sizeof(KeyviaTransparentBackupStruct));//数据体长度

        //文件类型
        message2.data[8] = FT_FILE_CLASS;

        //操作类型
        message2.data[9] = OPT_FILE_PREPARE;

        //返回备份参数
        memcpy(message2.data.data()+10,&TransparentBackupFiles,sizeof(KeyviaTransparentBackupStruct));

        emit sendTransimitMessage(message2);

        //qDebug()<<"OPT_FILE_PREPARE";

        pBackupHMIFiles->startMakeBackupFile();//KeyviaBackupHMIFiles写状态字，制作备份包

    }
        break;
    case OPT_FILE_HMI_SCREEN_SHOT://截图
    {
        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);
        if(code!=chackCode)
            return;

        memset(&TransparentBackupFiles,0,sizeof(KeyviaTransparentBackupStruct));

        TransparentBackupFiles.wMAXLENGTH=MAKEWORD(message.data[23], message.data[24]);

        TRXMessage message2;
        message2.id=ID_HMIWRITEFILE;

        message2.data.resize(10);

        message2.data[0] = 0x00;
        message2.data[1] = DIRECT_HMI_TO_WINDOWS;

        //源端口号
        message2.data[2] = LOBYTE(m_wDesPort);
        message2.data[3] = HIBYTE(m_wDesPort);

        //目的端口号
        message2.data[4] = LOBYTE(m_wSrcPort);
        message2.data[5] = HIBYTE(m_wSrcPort);

        //数据长度
        message2.data[6] = LOBYTE(2);//数据体长度
        message2.data[7] = HIBYTE(2);//数据体长度

        //文件类型
        message2.data[8] = FT_FILE_CLASS;

        //操作类型
        message2.data[9] = OPT_FILE_HMI_SCREEN_SHOT;

        emit sendTransimitMessage(message2);

        pBackupHMIFiles->startMakeScreenShotFile();//KeyviaBackupHMIFiles写状态字，创建截图

    }
    break;
    case OPT_FILE_PREPARE_ECHO://准备文件时，定时询问是否准备好文件
    {

        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);
        if(code==chackCode)
        {
            TRXMessage message2;
            message2.id=ID_HMIWRITEFILE;

            message2.data.resize(11);

            message2.data[0] = 0x00;
            message2.data[1] = DIRECT_HMI_TO_WINDOWS;

            //源端口号
            message2.data[2] = LOBYTE(m_wDesPort);
            message2.data[3] = HIBYTE(m_wDesPort);

            //目的端口号
            message2.data[4] = LOBYTE(m_wSrcPort);
            message2.data[5] = HIBYTE(m_wSrcPort);

            //数据长度
            message2.data[6] = 3;
            message2.data[7] = 0;

            //文件类型
            message2.data[8] = FT_FILE_CLASS;

            //操作类型
            message2.data[9] = OPT_FILE_PREPARE_ECHO;

            message2.data[10] = TransparentBackupFiles.bPrepared;

            emit sendTransimitMessage(message2);

            return;
        }
    }
    break;
    case OPT_FILE_HMI_LOG://制作hmi日志
    {

        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);
        if(code==chackCode)
        {

            memset(&TransparentBackupFiles,0,sizeof(KeyviaTransparentBackupStruct));

            TransparentBackupFiles.wMAXLENGTH=MAKEWORD(message.data[23], message.data[24]);

            TRXMessage message2;
            message2.id=ID_HMIWRITEFILE;

            message2.data.resize(11);

            message2.data[0] = 0x00;
            message2.data[1] = DIRECT_HMI_TO_WINDOWS;

            //源端口号
            message2.data[2] = LOBYTE(m_wDesPort);
            message2.data[3] = HIBYTE(m_wDesPort);

            //目的端口号
            message2.data[4] = LOBYTE(m_wSrcPort);
            message2.data[5] = HIBYTE(m_wSrcPort);

            //数据长度
            message2.data[6] = 3;
            message2.data[7] = 0;

            //文件类型
            message2.data[8] = FT_FILE_CLASS;

            //操作类型
            message2.data[9] = OPT_FILE_HMI_LOG;

            emit sendTransimitMessage(message2);


            pBackupHMIFiles->startMakeHMILogFile();//KeyviaBackupHMIFiles写状态字，制作HMI日志压缩包

            return;
        }

    }
    break;
    case OPT_FILE_READ_TRANSPORT:
    {

        if(!bpreStartTransimitFileToPC)
            return;

        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);


        if(code!=chackCode)
            return;

        WORD	wCurrentFrameid;
        wCurrentFrameid = MAKEWORD(message.data[23], message.data[24]);


        TRXMessage message;
        message.type = 0;
        message.id = ID_HMIWRITEFILE;

        message.data[0] = 0x00;
        message.data[1] = DIRECT_HMI_TO_WINDOWS;
        //源端口号
        message.data[2] = LOBYTE(m_wDesPort);
        message.data[3] = HIBYTE(m_wDesPort);

        //目的端口号
        message.data[4] = LOBYTE(m_wSrcPort);
        message.data[5] = HIBYTE(m_wSrcPort);

        //数据长度
        WORD wLen = 4+TransparentBackupFiles.wMAXLENGTH;
        message.data[6] = LOBYTE(wLen);
        message.data[7] = HIBYTE(wLen);

        message.data[8] = FT_FILE_CLASS;				//文件类型
        message.data[9] = OPT_FILE_READ_TRANSPORT;		//

        message.data[10] = LOBYTE(wCurrentFrameid);
        message.data[11] = HIBYTE(wCurrentFrameid);

        QByteArray tranData;

        if(wCurrentFrameid < (wFT_FrameNum))   //整数定长帧范围内处理   帧号从0开始
        {
            tranData.resize(TransparentBackupFiles.wMAXLENGTH);
            memcpy(tranData.data(), pWriteData + wCurrentFrameid*TransparentBackupFiles.wMAXLENGTH, TransparentBackupFiles.wMAXLENGTH);
        }
        else if(wCurrentFrameid == (wFT_FrameNum))   //最后一帧  帧号从0开始
        {
            if (0 == wFT_LastFrameLength)
            {
                tranData.resize(TransparentBackupFiles.wMAXLENGTH);
                memcpy(tranData.data(), pWriteData + wCurrentFrameid*TransparentBackupFiles.wMAXLENGTH, TransparentBackupFiles.wMAXLENGTH);
            }
            else
            {
                tranData.resize(wFT_LastFrameLength);
                memcpy(tranData.data(), pWriteData + wCurrentFrameid*TransparentBackupFiles.wMAXLENGTH, wFT_LastFrameLength);
            }
        }

        message.data.append(tranData);


        emit sendTransimitMessage(message);

        emit setMakeBackUpFilemessageVisible(true);

        if(TransparentBackupFiles.wMAXLENGTH!=0)
            emit setMakeBackUpFilemessageText(tr("File Transport:")+QString::number((wCurrentFrameid)*TransparentBackupFiles.wMAXLENGTH/1024)+"KB/"+QString::number((wFT_FrameNum)*TransparentBackupFiles.wMAXLENGTH/1024)+"KB");

    }
        break;
    case OPT_FILE_TEST_LINK_FRAME:
    {

        WORD error=0;

        TRXMessage message2;
        message2.type = 0;
        message2.id = ID_HMIWRITEFILE;

        message2.data.resize(942);
        message2.data[0] = 0x00;
        message2.data[1] = DIRECT_HMI_TO_WINDOWS;
        //源端口号
        message2.data[2] = LOBYTE(m_wDesPort);
        message2.data[3] = HIBYTE(m_wDesPort);

        //目的端口号
        message2.data[4] = LOBYTE(m_wSrcPort);
        message2.data[5] = HIBYTE(m_wSrcPort);

        //数据长度
        WORD wLen = 932;
        message2.data[6] = LOBYTE(wLen);
        message2.data[7] = HIBYTE(wLen);

        message2.data[8] = FT_FILE_CLASS;				//文件类型
        message2.data[9] = OPT_FILE_TEST_LINK_FRAME;		//

        int error2=memcmp(message.data.mid(23,928).data(),&CommunicationQuality,928);

        if((error2>0)&&(error2<928))
        error=error2;

        message2.data[10]=LOBYTE(error);
        message2.data[11]=HIBYTE(error);



        memcpy(message2.data.data()+12,&CommunicationQuality,928);

        emit sendTransimitMessage(message2);




        break;
    }
    case OPT_FILE_READ_TRANSPORT_MULTIPLE_FRAME:
    {

        if(!bpreStartTransimitFileToPC)
            return;


        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);


        if(code!=chackCode)
            return;

        BYTE multiple_length=message.data[23];
        if(multiple_length>50)
        {
            emit setMakeBackUpFilemessageText(tr("File Transport:")+tr("Message Exceeding Length"));
            return;
        }

        if(message.data.length()<(24+multiple_length*2))
        {
            emit setMakeBackUpFilemessageText(tr("File Transport:")+tr("Message Length Less"));
            return;
        }

        QList<WORD> wFrameIdList;
        for(int i=0;i<multiple_length;i++)
        {
            WORD wFrameid=MAKEWORD(message.data[24+2*i], message.data[25+2*i]);

            if(wFrameid>wFT_FrameNum)
            {
                emit setMakeBackUpFilemessageText(tr("File Transport:")+tr("Frameid Exceeding Length"));
                return;
            }

            wFrameIdList.append(wFrameid);
        }

        WORD	wCurrentFrameid=0;

        for(int i=0;i<multiple_length;i++)
        {
            wCurrentFrameid = wFrameIdList.at(i);
            TRXMessage message2;
            message2.type = 0;
            message2.id = ID_HMIWRITEFILE;

            message2.data[0] = 0x00;
            message2.data[1] = DIRECT_HMI_TO_WINDOWS;
            //源端口号
            message2.data[2] = LOBYTE(m_wDesPort);
            message2.data[3] = HIBYTE(m_wDesPort);

            //目的端口号
            message2.data[4] = LOBYTE(m_wSrcPort);
            message2.data[5] = HIBYTE(m_wSrcPort);

            //数据长度
            WORD wLen = 4+TransparentBackupFiles.wMAXLENGTH;
            message2.data[6] = LOBYTE(wLen);
            message2.data[7] = HIBYTE(wLen);

            message2.data[8] = FT_FILE_CLASS;				//文件类型
            message2.data[9] = OPT_FILE_READ_TRANSPORT;		//

            message2.data[10] = LOBYTE(wCurrentFrameid);
            message2.data[11] = HIBYTE(wCurrentFrameid);

            QByteArray tranData;

            if(wCurrentFrameid < (wFT_FrameNum))   //整数定长帧范围内处理   帧号从0开始
            {
                tranData.resize(TransparentBackupFiles.wMAXLENGTH);
                memcpy(tranData.data(), pWriteData + wCurrentFrameid*TransparentBackupFiles.wMAXLENGTH, TransparentBackupFiles.wMAXLENGTH);
            }
            else if(wCurrentFrameid == (wFT_FrameNum))   //最后一帧  帧号从0开始
            {
                if (0 == wFT_LastFrameLength)
                {
                    tranData.resize(TransparentBackupFiles.wMAXLENGTH);
                    memcpy(tranData.data(), pWriteData + wCurrentFrameid*TransparentBackupFiles.wMAXLENGTH, TransparentBackupFiles.wMAXLENGTH);
                }
                else
                {
                    tranData.resize(wFT_LastFrameLength);
                    memcpy(tranData.data(), pWriteData + wCurrentFrameid*TransparentBackupFiles.wMAXLENGTH, wFT_LastFrameLength);
                }
            }
            else
            {
                return;
            }
            message2.data.append(tranData);
            QTime delayTime = QTime::currentTime().addMSecs(5);
            while( QTime::currentTime() < delayTime)
            {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 4);
            }

            emit sendTransimitMessage(message2);
        }

        QTime delayTime = QTime::currentTime().addMSecs(5);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 4);
        }

        TRXMessage message2;
        message2.type = 0;
        message2.id = ID_HMIWRITEFILE;

        message2.data.resize(11);

        message2.data[0] = 0x00;
        message2.data[1] = DIRECT_HMI_TO_WINDOWS;
        //源端口号
        message2.data[2] = LOBYTE(m_wDesPort);
        message2.data[3] = HIBYTE(m_wDesPort);

        //目的端口号
        message2.data[4] = LOBYTE(m_wSrcPort);
        message2.data[5] = HIBYTE(m_wSrcPort);

        //数据长度
        message2.data[6] = 3;
        message2.data[7] = 0;

        message2.data[8] = FT_FILE_CLASS;
        message2.data[9] = OPT_FILE_READ_TRANSPORT_MULTIPLE_FRAME;
        message2.data[10] = 0xff;

        emit sendTransimitMessage(message2);

        emit setMakeBackUpFilemessageVisible(true);

        if(wLastFrameId<wCurrentFrameid) wLastFrameId=wCurrentFrameid;



        if(TransparentBackupFiles.wMAXLENGTH!=0)
            emit setMakeBackUpFilemessageText(tr("File Transport:")+QString::number((wLastFrameId)*TransparentBackupFiles.wMAXLENGTH/1024)+"KB/"+QString::number((wFT_FrameNum)*TransparentBackupFiles.wMAXLENGTH/1024)+"KB");



    }
        break;
    case OPT_FILE_READ_END:
    {

        emit setMakeBackUpFilemessageVisible(true);
        emit setMakeBackUpFilemessageText(tr("File Transport end"));

        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);


        if(code!=chackCode)
            return;

        bpreStartTransimitFileToPC=false;

        char HMIFileData[32];
        memcpy(HMIFileData,message.data.data()+23,32);


        TRXMessage message;
        message.type = 0;
        message.id = ID_HMIWRITEFILE;
        message.data.resize(50);

        message.data[0] = 0x00;
        message.data[1] = DIRECT_HMI_TO_WINDOWS;
        //目的端口号
        message.data[2] = LOBYTE(m_wDesPort);
        message.data[3] = HIBYTE(m_wDesPort);

        //源端口号
        message.data[4] = LOBYTE(m_wSrcPort);
        message.data[5] = HIBYTE(m_wSrcPort);

        //数据长度
        message.data[6] = 0x2a;
        message.data[7] = 0;

        message.data[8] = FT_FILE_CLASS;
        message.data[9] = OPT_FILE_READ_END;
        message.data[10] = 0;

        memcpy(message.data.data() + 11, HMIFileData, 32);

        message.data[43] = 0;
        message.data[44] = 0;
        message.data[45] = 0;
        message.data[46] = 0;
        message.data[47] = LOBYTE(TransparentBackupFiles.wMAXLENGTH);
        message.data[48] = HIBYTE(TransparentBackupFiles.wMAXLENGTH);
        message.data[49] = 0;
        message.data[50] = 0;

        emit sendTransimitMessage(message);

        emit setMakeBackUpFilemessageVisible(false);

    }
        break;

    case OPT_FILE_READ_START:
    {


        emit setMakeBackUpFilemessageVisible(true);
        emit setMakeBackUpFilemessageText(tr("File Transport start"));


        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);


        if(code!=chackCode)
            return;


        char HMIFileData[32];
        memcpy(HMIFileData,message.data.data()+23,32);


        TransparentBackupFiles.wMAXLENGTH=MAKEWORD(message.data[59],message.data[60]);

        wLastFrameId=0;


        TRXMessage message2;
        message2.id=ID_HMIWRITEFILE;

        message2.data.resize(51);

        message2.data[0] = 0x00;
        message2.data[1] = DIRECT_HMI_TO_WINDOWS;

        //源端口号
        message2.data[2] = LOBYTE(m_wDesPort);
        message2.data[3] = HIBYTE(m_wDesPort);

        //目的端口号
        message2.data[4] = LOBYTE(m_wSrcPort);
        message2.data[5] = HIBYTE(m_wSrcPort);

        //数据长度
        message2.data[6] = 43;
        message2.data[7] = 0;

        //文件类型
        message2.data[8] = FT_FILE_CLASS;

        //操作类型
        message2.data[9] = OPT_FILE_READ_START;

        if(QString::fromUtf8(HMIFileData)=="updata.tar.gz")
        {
            QFile file("/usr/updata/updata.tar.gz");
            if(!file.exists())
            {

                message2.data[10] = 3;

                message2.data[43] = 0;
                message2.data[44] = 0;
                message2.data[45] = 0;
                message2.data[46] = 0;
                message2.data[47] = 0;
                message2.data[48] = 0;
                message2.data[49] = 0;
                message2.data[50] = 0;

                emit sendTransimitMessage(message2);

                emit setMakeBackUpFilemessageText(tr("File Transport error 3"));
                return;

                /* 0，操作正常；
                1，文件长度异常
                2，内存分配异常
                3，文件读取异常
                4，文件写入异常
                5，文件传输超时中断；
                6，文件校验错误；
                7，强制中断
                */

            }

            if(!file.open(QIODevice::ReadOnly))
            {


                message2.data[10] = 3;

                message2.data[43] = 0;
                message2.data[44] = 0;
                message2.data[45] = 0;
                message2.data[46] = 0;
                message2.data[47] = 0;
                message2.data[48] = 0;
                message2.data[49] = 0;
                message2.data[50] = 0;

                emit sendTransimitMessage(message2);
                emit setMakeBackUpFilemessageText(tr("File Transport error 4"));
                return;

                /* 0，操作正常；
                1，文件长度异常
                2，内存分配异常
                3，文件读取异常
                4，文件写入异常
                5，文件传输超时中断；
                6，文件校验错误；
                7，强制中断
                */
            }


            QByteArray all=file.readAll();
            file.close();

            memcpy(pWriteData,all.data(),file.size());

            wFT_FrameNum=all.size()/TransparentBackupFiles.wMAXLENGTH;
            wFT_LastFrameLength=all.size()%TransparentBackupFiles.wMAXLENGTH;


            message2.data[10] = 0;			//启动写操作

            char name[32];
            memset(name, 0, 32);
            QByteArray array = "updata.tar.gz";

            memcpy(name, array.data(), array.size());

            memcpy(message2.data.data() + 11, name, 32);

            dwFileLength=all.size();

            WORD wFileCrc=CheckSum(pWriteData, dwFileLength);

            message2.data[43] = (BYTE)(dwFileLength);
            message2.data[44] = (BYTE)(dwFileLength >> 8);
            message2.data[45] = (BYTE)(dwFileLength >> 16);
            message2.data[46] = (BYTE)(dwFileLength >> 24);
            message2.data[47] = LOBYTE(TransparentBackupFiles.wMAXLENGTH);
            message2.data[48] = HIBYTE(TransparentBackupFiles.wMAXLENGTH);
            message2.data[49] = LOBYTE(wFileCrc);
            message2.data[50] = HIBYTE(wFileCrc);

            bpreStartTransimitFileToPC=true;

            emit sendTransimitMessage(message2);

            return;
        }

    }
        break;
    case OPT_FILE_WRITE_TRANSPORT:
    {

        WORD	wFrameID;
        wFrameID = MAKEWORD(message.data[23], message.data[24]);

        BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
        //KeyviaDebug()<<"chackCode"<<QString::number(chackCode);
        BYTE code =(BYTE)message.data.at(message.data.length()-1);
        //KeyviaDebug()<<"code"<<QString::number(code);
        //KeyviaDebug()<<"wFrameID"<<QString::number(wFrameID);
        //KeyviaDebug()<<"inDirectFileID+1"<<QString::number(inDirectFileID+1);
        //KeyviaDebug() <<QString("rx:") <<"wFrameID"<<QString::number(wFrameID)<< "time"<< QString::number(QDateTime::currentDateTime().toMSecsSinceEpoch());
        //
        if(code==chackCode)
        {
            if(wFrameID > 0 && inDirectFileID+1 == wFrameID)
            {

                HMIwriteFileData.append(message.data.mid(25, wDataLen-4));
                wFrameID = MAKEWORD(message.data[23], message.data[24]);
                inDirectFileID ++;
            }
            else if(wFrameID == 0)
            {
                inDirectFileID = 0;
                HMIwriteFileData.append(message.data.mid(25, wDataLen-4));
            }

        }

        NextFrame(message);
    }
        break;
    case OPT_FILE_WRITE_START:
    {
        inDirectFileID = -1;
        HMIwriteFileData.clear();
        HMIwriteFileData.append(message.data.mid(23,40));
        NextFrame(message);
    }
        break;
    case OPT_FILE_WRITE_END:
    {
        //save
        char name[32];
        memcpy(name, HMIwriteFileData, 32);
        QString strName =  QString(QLatin1String(name));

        int dotcut;
        dotcut=strName.indexOf(".");
        if (strName.right(strName.length()-dotcut) == ".tar.gz")
        {
            QFile file(QString("/usr")+"/updata/" + "updata.tar.gz");
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write(HMIwriteFileData.mid(40,HMIwriteFileData.length()-40));
                file.close();
                QProcess::startDetached("sync");
                QString runUpdata = QString("sh /usr/updata/upgrade.sh");
                QProcess::startDetached(runUpdata);
            }
            QProcess::startDetached("sync");
            NextFrame(message);
            return;
        }

        if (strName == "dcp3")
        {
            //QFile file(QDir::currentPath()+"/" + "kf1300v2hmi_tiny");
            QFile file(QString("/usr/local")+"/" + "dcp_1");
            QFile file2(QString("/usr/local")+"/" + "dcp_2");
            if(true == file.open(QIODevice::ReadWrite))
            {
                QString flagfile = QString("touch /usr/local/dcp_1_n");
                QProcess::startDetached(flagfile);

                //delete file_good_file
                QString flag_good_flag_remove = QString("rm /usr/local/dcp_1_g");
                QProcess::startDetached(flag_good_flag_remove);
                flag_good_flag_remove = QString("rm /usr/local/dcp_2_g");
                QProcess::startDetached(flag_good_flag_remove);

                file.resize(0);
                file.write(HMIwriteFileData.mid(40,HMIwriteFileData.length()-40));
                file.close();
                QString chmod = QString("chmod 777 /usr/local/dcp_1");
                QProcess::startDetached(chmod);
                //NoteBox2(QObject::tr("Download success!"),pKeyviaMainWindow);
            }
            else if(true == file2.open(QIODevice::ReadWrite))
            {
                QString flagfile = QString("touch /usr/local/dcp_2_n");
                QProcess::startDetached(flagfile);

                QString flag_good_flag_remove = QString("rm /usr/local/dcp_1_g");
                QProcess::startDetached(flag_good_flag_remove);
                flag_good_flag_remove = QString("rm /usr/local/dcp_2_g");
                QProcess::startDetached(flag_good_flag_remove);
                file2.resize(0);
                file2.write(HMIwriteFileData.mid(40,HMIwriteFileData.length()-40));
                file2.close();
                QString chmod = QString("chmod 777 /usr/local/dcp_2");
                QProcess::startDetached(chmod);
            }
            QProcess::startDetached("sync");
            NextFrame(message);
            return;
        }
        else if (strName == "updata.tar.bz2")
        {
            QFile file(QString("/usr/local")+"/updata/" + "updata.tar.bz2");
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write(HMIwriteFileData.mid(40,HMIwriteFileData.length()-40));
                file.close();
                QString runUpdata = QString("sh /usr/local/updata/updata.sh");
                QProcess::startDetached(runUpdata);
            }
            QProcess::startDetached("sync");
            NextFrame(message);
            return;
        }

        if (strName.right(strName.length()-dotcut) == ".tar.gz")
        {
            QFile file(QString("/usr")+"/updata/" + "updata.tar.gz");
            if(true == file.open(QIODevice::ReadWrite))
            {
                file.resize(0);
                file.write(HMIwriteFileData.mid(40,HMIwriteFileData.length()-40));
                file.close();
                QProcess::startDetached("sync");
                QString runUpdata = QString("sh /usr/updata/upgrade.sh");
                QProcess::startDetached(runUpdata);
            }
            QProcess::startDetached("sync");
            NextFrame(message);
            return;
        }
    }
        break;
    default:
        break;
    }
}

/*****************************************/
/*frist add this note by Du 2020 01 09****/
/*slot of transmit Next Frame*************/
/*****************************************/

void  CTransimitFile::NextFrame(TRXMessage message)
{
    //qDebug()<<"Next Frame";
    TransmitTimeoutCount=0;

    TRXMessage message2;
    message2.id=ID_HMIWRITEFILE;
    //������
    message2.data[0] = 0x00;
    message2.data[1] = 0x02;

    //Ŀ�Ķ˿�
    message2.data[2] = LOBYTE(m_wDesPort);
    message2.data[3] = HIBYTE(m_wDesPort);

    //Դ�˿�
    message2.data[4] = LOBYTE(m_wSrcPort);		// ����
    message2.data[5] = HIBYTE(m_wSrcPort);		//	�˿� 01 ���� 02 CAN 03 ��̫��A 04 ��̫��B

    BYTE byType = message.data[22];
    WORD wTxDataLen = 0;
    BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
    BYTE code =(BYTE)message.data.at(message.data.length()-1);
    //KeyviaDebug()<<"byType"+QString::number(byType);
    if (byType == 0x04 || byType == 0x05)
    {
        //        qDebug()<<"(byType == 0x04 || byType == 0x05";
        wTxDataLen = 40;
        message2.data[6] = LOBYTE(wTxDataLen);		// ����
        message2.data[7] = HIBYTE(wTxDataLen);
        message2.data.append(message.data.data()+ 21,(wTxDataLen * sizeof(BYTE)));
    }
    else if (byType == 0x03)
    {
        wTxDataLen = 4;
        message2.data[6] = LOBYTE(wTxDataLen);		// ����
        message2.data[7] = HIBYTE(wTxDataLen);
        if(code==chackCode)
        {
            message2.data.append(message.data.data()+ 21,(wTxDataLen * sizeof(BYTE)));
            message2.data[10]=LOBYTE(inDirectFileID);
            message2.data[11]=HIBYTE(inDirectFileID);
        }else
        {
            message2.data.append(message.data.data()+ 21,(wTxDataLen * sizeof(BYTE)));
            message2.data[10]=LOBYTE(inDirectFileID);
            message2.data[11]=HIBYTE(inDirectFileID);
            //code add
        }

    }
    emit sendTransimitMessage(message2);
}

void  CTransimitFile::NextFrameSendToWindows(TRXMessage message)
{
    //qDebug()<<"Next Frame";
    TransmitTimeoutCount=0;

    TRXMessage message2;
    message2.id=ID_HMIWRITEFILE;
    //������
    message2.data[0] = 0x00;
    message2.data[1] = 0x02;

    //Ŀ�Ķ˿�
    message2.data[2] = LOBYTE(m_wDesPort);
    message2.data[3] = HIBYTE(m_wDesPort);

    //Դ�˿�
    message2.data[4] = LOBYTE(m_wSrcPort);		// ����
    message2.data[5] = HIBYTE(m_wSrcPort);		//	�˿� 01 ���� 02 CAN 03 ��̫��A 04 ��̫��B

    BYTE byType = message.data[22];
    WORD wTxDataLen = 0;
    BYTE chackCode =LPC((quint8*)message.data.data(), message.data.length()-1);
    BYTE code =(BYTE)message.data.at(message.data.length()-1);


    //KeyviaDebug()<<"byType"+QString::number(byType);
    if (byType == 0x04 || byType == 0x05)
    {
        //        qDebug()<<"(byType == 0x04 || byType == 0x05";
        wTxDataLen = 40;
        message2.data[6] = LOBYTE(wTxDataLen);		// ����
        message2.data[7] = HIBYTE(wTxDataLen);
        message2.data.append(message.data.data()+ 21,(wTxDataLen * sizeof(BYTE)));
    }
    else if (byType == 0x03)
    {
        wTxDataLen = 4;
        message2.data[6] = LOBYTE(wTxDataLen);		// ����
        message2.data[7] = HIBYTE(wTxDataLen);
        if(code==chackCode)
        {
            message2.data.append(message.data.data()+ 21,(wTxDataLen * sizeof(BYTE)));
            message2.data[10]=LOBYTE(inDirectFileID);
            message2.data[11]=HIBYTE(inDirectFileID);
        }else
        {
            message2.data.append(message.data.data()+ 21,(wTxDataLen * sizeof(BYTE)));
            message2.data[10]=LOBYTE(inDirectFileID);
            message2.data[11]=HIBYTE(inDirectFileID);
            //code add
        }

    }
    emit sendTransimitMessage(message2);
}

/*****************************************/
/*frist add this note by Du 2020 01 09****/
/*slot of transmit is ready***************/
/*        transmit by slide-window or not*/
/*****************************************/
void  CTransimitFile::setTransmitStatus(bool status)
{
//        qDebug()<<"setTransmitStatus a"<<status;

//    isReadyTransmit = status;
    busewindow=false;
//    itransimitFrameByListCount=0;
    iTimeOutCount=0;
}
/*****************************************/
/*frist add by this note Du 2020 01 09****/
/*slot of transmit is ready***************/
/*        transmit by slide-window or not*/
/*****************************************/
void  CTransimitFile::setTransmitStatus(bool status,bool usbwindow)
{

//        qDebug()<<"setTransmitStatus b"<<status;

//    isReadyTransmit = status;
    if(bReadyProfnet)
        busewindow=false;
    else
        busewindow=usbwindow;
//    itransimitFrameByListCount=0;
    iTimeOutCount=0;
}
/*****************************************/
/*frist add this note by Du 2020 01 09****/
/*slot of set flag of get file from usb **/
/*****************************************/
void  CTransimitFile::setUpdataDownloadFilefromUSBStatus(bool status)
{
    isDownloadFilefromUSB = status;

//    qDebug()<<"setUpdataDownloadFilefromUSBStatus"<<isDownloadFilefromUSB;
}


void  CTransimitFile::timeOutRfreshList()
{

    if(iTimeOutCount==0)
    {
        return;
    }

    if(iTimeOutCount>1)
    {
        iTimeOutCount--;
        return;
    }

    if(iTimeOutCount<0)
        iTimeOutCount=0;

    if(iTimeOutCount==1)
        iTimeOutCount=0;


    if (reTransimitCount > 4)
    {
        //pTimer->stop();

        isReadyTransmit=true;
        bstopTransimitFile=true;
        bComIsBusy=false;
        TransmitTimeoutCount=0;
        wCurrentFrameId = 0;
        bStartTransimitFileFromMPU=false;

        qDebug()<<"Finish Upload TransimitFile false 4";


        reTransimitCount = 0;


        if(true == currentfileParam.isDownload)
        {
            FinishDownloadTransimitFile(false,ID_TiMEERR);
        }
        else
        {
            FinishUploadTransimitFile(false);
        }
    }
    else
    {
        if (transimiteFrameType == STARTFRAME)
        {
            reStartTransimitFile(currentfileParam);

            qDebug()<<"reStartTransimitFile";
        }
        else if (transimiteFrameType == STOPFRAME)
        {
            qDebug()<<"STOPFRAME";

            bStartTransimitFileFromMPU=false;
            stopTransimitFile(currentfileParam);
        }
        else
        {
            if (currentfileParam.isDownload)
            {
                transimitNextWriteFrame();
            }
            else
            {

                qDebug()<<"re transimitNextFrame"<<wCurrentFrameId;

                if(wCurrentFrameId>0)
                    transimitNextFrame();
                else
                    reStartTransimitFile(currentfileParam);
            }
        }
        reTransimitCount++;
    }

}

/********************************************/
/*frist add this note by Du 2020 01 09*******/
/*funtion of retry when time out ************/
/********************************************/
void  CTransimitFile::timeOutDone()
{
    if(bOnTimerTask)
        return;

    bOnTimerTask=true;

    //100ms
   {
     transimitFrameByListTimeOut();
     startTransimitFileToWindowsByList();
     startTransimitFileByList();
     timeOutRfreshList();
   }

   if(mainTimerCount%2==1) //1000ms
   {
      // qDebug()<<"timeOutDone";

    checkConnectTimeOut();
    checkPacketRecivedTimeOut();
    checkTransmitTimeOut();
   }

   mainTimerCount++;
   bOnTimerTask=false;
}

/****************************************/
/*frist add this note by Du 2020 01 09 **/
/*funtion of get file Info from hmibin **/
/*include size of file-md5 map         **/
/*        size of md5-position map     **/
/*        file-md5 map                 **/
/*        md5-position map             **/
/****************************************/
void  CTransimitFile::GettingHmibinFileInfoSlot(int type,QString filename,QString CurrentTargaName)
{

    if(type==GETHMIBINFILEBODY)
    {
        isGetHmibinFileInfo=false;
        isGetHmibinFileBody=true;

        if(bReadyProfnet)
            busewindow=false;
        else
           busewindow=true;
    }
    else
    {
        isGetHmibinFileInfo=true;
        isGetHmibinFileBody=false;
        busewindow=false;
    }

    HmibinfileName=filename;
    CurrentHmiTargaName=CurrentTargaName;



//    qDebug()<<"GettingHmibinFileInfoSlot"<<isGetHmibinFileBody<<isGetHmibinFileInfo<<HmibinfileName<<CurrentHmiTargaName;
}

/**************************************/
/*frist add this note by Du 2020 01 09*/
/*funtion of get file Body ************/
/**************************************/
void  CTransimitFile::getHmiBinfileBodySlot(int start,int end)
{
    HmiBinFileStart=start;                                                  //set the start position of transmition
    HmiBinFileEnd=end;                                                      //set the stop  position of transmition
    isFirstGetHmibinFileBody=true;                                          //set the flag of first getting data

    if(start>0)
    {
        memset(uploadFileDataFlag,0,sizeof(uploadFileDataFlag));             //set file flag to zero to disable transmition
        memset(uploadFileDataFlag,0x3,(start-1)/PRE_FILEFRAME_MAXLENGTH);    //set file flag of the frist frame to 0x3 to start transmition
    }
    else
    {
        memset(uploadFileDataFlag,0,sizeof(uploadFileDataFlag));             //set file flag to zero to disable transmition
    }



//    qDebug()<<"getHmiBinfileBodySlot"<<start<<end<<CurrentHmiTargaName<<busewindow;


//    if(isFirstGetHmibinFileBody&&((CurrentFileName=="updata.hmibin")||(CurrentFileName=="updata.hmibin1")))
//    {
        //set the range of frames from hmibin

        wCurrentFrameId=(HmiBinFileStart+36)/PRE_FILEFRAME_MAXLENGTH;
        if(wCurrentFrameId>1)
            wCurrentFrameId-=2;
        else
            wCurrentFrameId=0;


        int wFrameNumtemp=(HmiBinFileEnd+36+PRE_FILEFRAME_MAXLENGTH-1)/PRE_FILEFRAME_MAXLENGTH+3;

        if(wFrameNumtemp<=wTmpHMIBINFrameNum)
             wFrameNum=wFrameNumtemp;
        else
             wFrameNum=wTmpHMIBINFrameNum;


//        qDebug()<<"HmiBinFileEnd"<<busewindow<<wCurrentFrameId<<wFrameNum<<HmibinfileName<<CurrentHmiTargaName;

        //设置进度条的范围
        emit KeyviaUpdataFileSetRange((int)wCurrentFrameId,(int)wFrameNum);

//        //升级树和映射表禁止使用划窗
//        if(CurrentHmiTargaName=="md5")
//        {
//            busewindow=false;
//        }


//    }


    emit KeyviaNoteBoxSetRange((int)wFrameNum);
    transimitNextFrame();





}
/***********************************************/
/*frist add this note by Du 2020 01 09**********/
/*funtion of send message of get file success **/
/***********************************************/
void  CTransimitFile::getHmiBinfileBodyDoneSlot()
{
    emit getHmiBinfileBodyDone(true,CurrentHmiTargaName);                    //send message of get file success
}


/**************************************/
/*frist add this note by Du 2020 01 09*/
/*funtion of get file again**/
/**************************************/
void  CTransimitFile::retrystartTransimitFileSlot()
{
    emit retrystartTransimitFileSignal();

    qDebug()<<"Retry Start Transimit File ";
    if(retrystartTransimitFile<3)
    {
        retrystartTransimitFile++;

        isReadyTransmit=true;
        stopTransimitFile(currentfileParam);
#ifdef Q_OS_LINUX
        usleep(1000000);
#endif
        setTransmitStatus(true,busewindow);
        startTransimitFile(currentfileParam);
    }
    else
    {
        retrystartTransimitFile=0;
        //NoteBox2(QObject::tr("Get File")+currentfileParam.fileName+QObject::tr(" Err"),pKeyviaMainWindow);
    }

}

void  CTransimitFile::updataLEDstatusToPC(TRXMessage message)
{
    if(!pScreenshot->bStart)
        return;

    if(message.data.length()<30)
        return;

    int currentLength=11;

    TRXMessage messageDataToPC;
    messageDataToPC.id=ID_HMIWRITEFILE;

    messageDataToPC.data.resize(11);
    messageDataToPC.data[0] = 0x00;
    messageDataToPC.data[1] = DIRECT_HMI_TO_WINDOWS;

    //源端口号
    messageDataToPC.data[2] = LOBYTE(m_wDesPort);
    messageDataToPC.data[3] = HIBYTE(m_wDesPort);

    //目的端口号
    messageDataToPC.data[4] = LOBYTE(m_wSrcPort);
    messageDataToPC.data[5] = HIBYTE(m_wSrcPort);

    //数据长度
    messageDataToPC.data[6] = LOBYTE(0);
    messageDataToPC.data[7] = HIBYTE(0);

    //文件类型
    messageDataToPC.data[8] = SCREEN_SHOT;

    //操作类型
    messageDataToPC.data[9] = OPT_FILE_SCREEN_TRANS;

    messageDataToPC.data[10] = 0x03;

    currentLength+=(message.data.length()-14);

    messageDataToPC.data.resize(currentLength);

    memcpy(messageDataToPC.data.data()+11,message.data.mid(14,message.data.length()-1).data(),message.data.length()-14);


    messageDataToPC.data.resize(currentLength+1);
    messageDataToPC.data[currentLength++]=BYTE(!bBackLightOff);



    showColorList.clear();
    QList<QWidget *> pAllQWidgetList;

    pAllQWidgetList=QApplication::allWidgets();

    for(int i=0;i<pAllQWidgetList.length();i++)
    {
        if((NULL!=pAllQWidgetList.at(i))&&(pAllQWidgetList.at(i)->isActiveWindow()))
            if((NULL!=pAllQWidgetList.at(i))&&(pAllQWidgetList.at(i)->isVisible()))
                if((NULL!=pAllQWidgetList.at(i))&&(pAllQWidgetList.at(i)->inherits("QPushButton")))
                {

                    if(pAllQWidgetList.at(i)->property("skipFocus").isValid())
                        if((pAllQWidgetList.at(i)->objectName()=="NoFocus")||(!pAllQWidgetList.at(i)->property("skipFocus").toBool()))
                        {
                            WORD COLOR=pScreenshot->getCurrentColor(pAllQWidgetList.at(i)->mapToGlobal(QPoint(0,0)).x()+pAllQWidgetList.at(i)->width()/2,pAllQWidgetList.at(i)->mapToGlobal(QPoint(0,0)).y()+15);

                            showColorList.append(pAllQWidgetList.at(i)->mapToGlobal(QPoint(0,0)).x());
                            showColorList.append(pAllQWidgetList.at(i)->mapToGlobal(QPoint(0,0)).y());
                            showColorList.append(pAllQWidgetList.at(i)->width());
                            showColorList.append(pAllQWidgetList.at(i)->height());
                            showColorList.append(COLOR);


                           // qDebug()<<"get color"<<pAllQWidgetList.at(i)->pos().x()<<pAllQWidgetList.at(i)->pos().y()<<COLOR<<pAllQWidgetList.at(i)->mapToGlobal(QPoint(0,0)).x()<<pAllQWidgetList.at(i)->mapToGlobal(QPoint(0,0)).y();

                        }

                }
    }


    for(int i=0;i<showColorList.length();i++)
    {

        messageDataToPC.data.resize(currentLength+2);

        messageDataToPC.data[currentLength++]=LOBYTE(showColorList.at(i));
        messageDataToPC.data[currentLength++]=HIBYTE(showColorList.at(i));
    }

    showColorList.clear();


    messageDataToPC.data[6] = LOBYTE(currentLength-7);
    messageDataToPC.data[7] = HIBYTE(currentLength-7);

    emit sendTransimitMessage(messageDataToPC);

}


void CTransimitFile::sendFileToWindows(QString fileName)
{
    TRXMessage message2;
    message2.id=ID_HMIWRITEFILE;

    message2.data.resize(51);

    message2.data[0] = 0x00;
    message2.data[1] = DIRECT_HMI_TO_WINDOWS;

    //源端口号
    message2.data[2] = LOBYTE(m_wDesPort);
    message2.data[3] = HIBYTE(m_wDesPort);

    //目的端口号
    message2.data[4] = LOBYTE(m_wSrcPort);
    message2.data[5] = HIBYTE(m_wSrcPort);

    //数据长度
    message2.data[6] = 43;
    message2.data[7] = 0;

    //文件类型
    message2.data[8] = FT_FILE_CLASS;

    //操作类型
    message2.data[9] = OPT_FILE_READ_START;



    QFile file("/usr/local/"+fileName);
    if(!file.exists())
      return;

    file.open(QIODevice::ReadOnly);
    QByteArray all=file.readAll();
    file.close();

    memcpy(pWriteData,all.data(),all.size());

    wFT_FrameNum=all.size()/TransparentBackupFiles.wMAXLENGTH;
    wFT_LastFrameLength=all.size()%TransparentBackupFiles.wMAXLENGTH;


    message2.data[10] = 0;			//启动写操作

    char name[32];
    memset(name, 0, 32);
    QByteArray array = fileName.toLatin1();

    memcpy(name, array.data(), array.size());

    memcpy(message2.data.data() + 11, name, 32);

    dwFileLength=all.size();

    WORD wFileCrc=CheckSum(pWriteData, dwFileLength);

    message2.data[43] = (BYTE)(dwFileLength);
    message2.data[44] = (BYTE)(dwFileLength >> 8);
    message2.data[45] = (BYTE)(dwFileLength >> 16);
    message2.data[46] = (BYTE)(dwFileLength >> 24);
    message2.data[47] = LOBYTE(TransparentBackupFiles.wMAXLENGTH);
    message2.data[48] = HIBYTE(TransparentBackupFiles.wMAXLENGTH);
    message2.data[49] = LOBYTE(wFileCrc);
    message2.data[50] = HIBYTE(wFileCrc);

    bpreStartTransimitFileToPC=true;
    wLastFrameId=0;

    emit sendTransimitMessage(message2);

    emit setMakeBackUpFilemessageText(tr("File Transport start"));

}




void CTransimitFile::saveUpdateTempFiles()
{


    if(CurrentHmiTargaName==tmpCurrentHmiTargaName)
        return;


    if(HmiBinFileEnd-HmiBinFileStart<0)
        return;

    if(HmiBinFileEnd>0x5FFFFF)
        return;

    if(HmiBinFileStart>(0x5FFFFF+36))
        return;

    if(HmiBinFileEnd-HmiBinFileStart>0x5FFFFF)
        return;


    char temp[HmiBinFileEnd-HmiBinFileStart];
    memcpy(temp,pReadData + 36+HmiBinFileStart,HmiBinFileEnd-HmiBinFileStart);

    tmpCurrentHmiTargaName=CurrentHmiTargaName;

    //如果是映射表或者升级树，将文件写入制定位置
    if((CurrentHmiTargaName=="md5"))
    {
        QFile file(QString("/usr")+"/updata/" + "md5");
        if(true == file.open(QIODevice::ReadWrite))
        {
            file.resize(0);
            file.write(temp,md5fileLength);
            file.close();
        }
        QFile file2(QString("/usr")+"/updata/" + "UpdatatreeTemp");
        if(true == file2.open(QIODevice::ReadWrite))
        {
            file2.resize(0);
            file2.write(temp+md5fileLength,UpdataTreelength);
            file2.close();
        }
    }
    else//否则，接收到的是文件的压缩文件，将这个文件放置在临时文件夹中，此时的文件名是MD5数，
    {
        QFile file(QString("/usr")+"/updata/tartempfolder/" + CurrentHmiTargaName+".tar.gz");

        QDir dirtemp("/usr/updata/tartempfolder/");
        if(!dirtemp.exists())
            dirtemp.mkpath("/usr/updata/tartempfolder/");


        if(bWriteFileToEMMC)
            return;

        bWriteFileToEMMC=true;

        if(true == file.open(QIODevice::ReadWrite))
        {
            file.resize(0);
            file.write(temp,HmiBinFileEnd-HmiBinFileStart);
            file.close();

            //qDebug()<<CurrentHmiTargaName<<HmiBinFileStart<<HmiBinFileEnd;

            //解压文件
            QProcess::startDetached("sync");
            QString runUpdata = "tar -xzf /usr/updata/tartempfolder/" + CurrentHmiTargaName+".tar.gz -C /usr/updata/tartempfolder/";
            int result=QProcess::execute(runUpdata);

            //qDebug()<<result;

            //如果解压不成功，重新读文件
            if(result!=0)
            {
                emit getHmiBinfileBodyDone(false,CurrentHmiTargaName);
                bWriteFileToEMMC=false;
                return;
            }


            QProcess::execute("sync");
            QFile fileUnderCheck(QString("/usr")+"/updata/tartempfolder/" + CurrentHmiTargaName);
            fileUnderCheck.open(QIODevice::ReadWrite);
            //file.remove();
            QByteArray ba = QCryptographicHash::hash(fileUnderCheck.readAll(), QCryptographicHash::Md5);

            //如果校验值不正确，重新读该文件
            if(CurrentHmiTargaName!=ba.toHex().constData())
            {
                //                                NoteBox2(QObject::tr("MD5 check err !"),pKeyviaMainWindow);
                emit getHmiBinfileBodyDone(false,CurrentHmiTargaName);
                //retrystartTransimitFileSlot();
                fileUnderCheck.close();
                bWriteFileToEMMC=false;
                return;
            }

            retrystartTransimitFile=0;
            fileUnderCheck.close();
        }

        //释放保护字
        bWriteFileToEMMC=false;
    }
    retrystartTransimitFile=0;
    //发送文件已经收到的signal给升级页面

    emit getHmiBinfileBodyDone(true,CurrentHmiTargaName);


//    QTimer::singleShot(10,this,SLOT(getHmiBinfileBodyDoneSlot()));
    //                    qDebug()<<"Finish load file from hmibin"<<CurrentHmiTargaName;

}
