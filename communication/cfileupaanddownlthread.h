#ifndef CFILEUPAANDDOWNLTHREAD_H
#define CFILEUPAANDDOWNLTHREAD_H
#include <QObject>
#include "global/global.h"

#include "menu/keyviascreenshot.h"

#define Fun1  0x0000
#define Fun2  0x0010
#define Fun3  0x0200

class KeyviaScreenShot;
class KeyviaBackupHMIFiles;
 
class CTransimitFile : public QObject
{
    Q_OBJECT

public:
    CTransimitFile();
    ~CTransimitFile();
public:
    bool  isReadyTransmit;      //�1�7�0�9�1�7�0�6�1�7�1�7�1�7�0�0�1�7�1�7�1�7
    bool  isDownloadFilefromUSB;
    bool  bstopTransimitFile;
    BYTE *pReadData;
    BYTE *pWriteData;

    bool isDownloadFile;   //�1�7�0�9�1�7�1�7�1�7�1�7�1�7�1�7�1�7�1�7�1�7�1�7�0�2�1�7�1�7�0�4�1�7�1�7�1�7�1�7�1�7�1�7�1�7�1�7�1�7�1�7�0�4�1�7
    BYTE transimiteFrameType;     //  STARTFRAME 0 �1�7�1�7�0�3�0�5  STOPFRAME 1 �1�7�1�7�1�7�1�7�0�5  NORMAL 2 �1�7�1�7�1�7�1�7�0�5;
    BYTE  reTransimitCount;     //�1�7�1�2�1�7�1�7�1�7�1�7�1�7
    DWORD dwFileLength;
    WORD wFrameNum;
    WORD wFT_FrameNum;
    WORD wLastFrameLength;
    WORD wFT_LastFrameLength;
    WORD wCurrentFrameId;



    WORD wTmpHMIBINFrameNum;


    WORD crc;
    TFileTransmitMessage currentfileParam;
    bool busy;
    DWORD dwWritFileLength;
    WORD wWriteFrameNum;
    WORD wWriteLastFrameLength;
    WORD wWriteCurrentFrameId;
    WORD wWriteCrc;
    QByteArray writeFileData;
    QByteArray HMIwriteFileData;
    WORD m_wDesPort;
    WORD m_wSrcPort;
    WORD inDirectFileID;
    bool bWriteFileToEMMC;
    double time_Start;
    double time_End;

    bool breStartTransimitFile;

    void transimitNextWriteFrame();
    void transimitNextFrameByMPU();
    void transimitNextWriteFrameByMPU();
    void stopTransimitFile(TFileTransmitMessage fileParam);
    void DownloadFile(TRXMessage);
    void DownloadFileFromUSB(QString strName);
    void NextFrame(TRXMessage);
    void NextFrameSendToWindows(TRXMessage);
signals:
    void sendTransimitMessage(TRXMessage);
    void FinishDownloadTransimitFile(bool,int);
    void FinishDownloadfileFromUSB();
    void HideKeyviaNoteBox();
    void FailedSaveImageToUsb();
    //void ERRORDownloadTransimitFile(bool,int);
    void FinishUploadTransimitFile(bool);
    void setProgressBarRange(WORD, WORD);
    void setProgressBarValue(WORD);
    void lastTransimitFrameData();
    void KeyviaNoteBoxSetRange(int);
    void KeyviaNoteBoxSetValue(int);
    void KeyviaUpdataFileSetValue(int,int);
    void KeyviaSendFileToMPUValue(int,int);
    void KeyviaUpdataFileSetRange(int,int);
    void skipUploadNamedefine();
    void skipUploadpara();
    void skipUploadrelay();
    void skipUploadBDlang();
    void transimitNextFrameMessageToShowWave(int);
    void haveGetHmibinFileInfoSignal(int,int);
    void getHmiBinfileBodyDone(bool,QString);
    void stopTransimitFileSignalFromCfileUpAndDwonThread();
    void retrystartTransimitFileSignal();
    void fileCheckerrorSignal();
    void setMakeBackUpFilemessageVisible(bool);
    void setMakeBackUpFilemessageText(QString);
    void startMakeBackUpFile();
    void receivedMessageFromPC();
    void getRemotePoint(WORD,WORD);
private slots:
    void startTransimitFile(TFileTransmitMessage);
    void startTransimitFileByList();
    void startTransimitFileToWindows(TFileTransmitMessage);
    void startTransimitFileToWindowsByList();
    void reStartTransimitFile(TFileTransmitMessage);
    void ReceveMessage(TRXMessage);
    void timeOutDone();
    void timeOutRfreshList();
    void setTransmitStatus(bool);
    void setTransmitStatus(bool status,bool usbwindow);
    void retrystartTransimitFileSlot();
    void setUpdataDownloadFilefromUSBStatus(bool);
    void getHmiBinfileBodyDoneSlot();
    void transimitNextFrame();
    void transimitFrameByListTimeOut();
    void transimitNextFrameByQueues();
    void stopTimerAfterFinishtransimit();
    void stopTimerAfterFinishtransimit(bool,int);
    void checkPacketRecivedTimeOut();
    void checkConnectTimeOut();
    void checkTransmitTimeOut();
    void sendTransimitMessageSlot(int,int);
    void sendTransimitMessageByMPUSlot(int);
    bool CheckNameDefineHeadMPUandLocal(TFileHead mpu,TFileHead local);
    bool checkCurrentFrameIfNoError(WORD FrameId,QByteArray data);
    void updataLEDstatusToPC(TRXMessage message);
    void sendFileToWindows(QString fileName);
    void saveUpdateTempFiles();
public slots:
    void skipUploadWaveFile();
    void GettingHmibinFileInfoSlot(int,QString,QString);
    void getHmiBinfileBodySlot(int,int);
    void receiveHeatBeat();
    void stopTransimitFileSlot();
private:
    int  HmiBinFileStart;
    int  HmiBinFileEnd;
    int  md5fileLength;        //usb updata only file md5 length
    int  UpdataTreelength;     //usb updata only file Updatatree length
    int  timedalay;            //send message dalay between to times
    int  PacketRecivedTimeout;
    int  TransmitTimeoutCount;
    bool isGetHmibinFileBody;
    bool isGetHmibinFileInfo;
    bool isFirstGetHmibinFileBody;
    bool isfirstframe;
    bool isTransimiteFrameByMpu; //by mpu or not
    bool checkWhenGetErrframe;
    int  retrystartTransimitFile;
    bool busewindow;
    WORD CheckCrc;

    QString HmibinfileName;
    QString CurrentHmiTargaName;
    QString tmpCurrentHmiTargaName;

    bool bOnTimerTask;


    QString CurrentFileName;


    bool  bSkipUploadDBlang;
    int   wLastFrameId;
    QTimer *ptransimitFrameByListTimer;
    QByteArray temptargzdata;
    bool  bGetStartFrame;


    int   itransimitFrameByListCount;

    QMutex mutex;
    QMutex mutexTransimitNextFrame;

    KeyviaScreenShot *pScreenshot;
    KeyviaBackupHMIFiles *pBackupHMIFiles;
    bool  bpreStartTransimitFileToPC;
    bool  bsendMessageToPC;
    int   isendMessageToPCTimeOut;

    QList<WORD> showColorList;
    QList<TFileTransmitMessage> fileListToWindows;
    QList<TFileTransmitMessage> fileListFromMPU;


    int  iTimeOutCount;

    int  iTimeOutRfreshListCount;

    int  iTimeOutTransNextFile;


    bool bStartTransimitFileFromMPU;


    uint mainTimerCount;

};

#endif // CFILEUPAANDDOWNLTHREAD_H
