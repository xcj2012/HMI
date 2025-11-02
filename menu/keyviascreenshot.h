#ifndef KEYVIASCREENSHOT_H
#define KEYVIASCREENSHOT_H


#include <QWidget>
#include <QTimer>
#include <QThread>
#include <sys/file.h>
#ifdef Q_OS_WIN
#include <input/input.h>
#else
#include <linux/input.h>
#endif
#include <unistd.h>
#include <QDebug>
#include "global/global.h"
#include "communication/qaesencryption.h"

#define i_Width 480
#define i_Height 640


struct cloneParaStatus
{
    bool bNeedComSET;           //1
    bool bNeedActiveSETArea;    //2
    bool bNeedCurrentSET;       //3
    bool bNeedALLSET;           //4
    bool bNeedEnergy;           //5
    bool bNeedAIRange;          //6
    bool bNeedAIMap;            //7
    bool bNeedAIManual;         //8
    bool bNeedAOChannelRange;   //9
    bool bNeedAOCalibration;    //10
    bool bNeedDigitalInput;     //11
    bool bNeedRemoteControl;    //12
    bool bNeedLRControl;        //13
    bool bNeedMimic;            //14
    bool bNeedETHCFG;           //15
    bool bNeedSerial;           //16
    bool bNeedSNTP;             //17
    bool bNeedFLoc;             //18
    bool bNeedModbusMap;        //19
    bool bNeedDeviceAddress;    //20

    bool bSendComSETMessage;        //1
    bool bSendActiveSETAreaMessage; //2
    bool bSendCurrentSETMessage;    //3
    bool bSendEnergyMessage;        //4
    bool bSendAIMessage;            //5
    bool bSendAIMapMessage;         //6
    bool bSendAIManualMessage;      //7
    bool bSendAOChannelRange;       //8
    bool bSendAOCalibration;        //9
    bool bSendDigitalInput;         //10
    bool bSendRemoteControl;        //11
    bool bSendLRControl;            //12
    bool bSendETHCFG;               //13
    bool bSendSerial;               //14
    bool bSendSNTP;                 //15
    bool bSendFLoc;                 //16
    bool bSendModbusMap;            //17
    bool bSendDeviceAddress;        //18

    bool bFaultComSETMessage;       //1
    bool bFaultActiveSETAreaMessage;//2
    bool bFaultCurrentSETMessage;   //3
    bool bFaultAllSETMessage;       //4
    bool bFaultEnergyMessage;       //5
    bool bFaultAIMessage;           //6
    bool bFaultAIMapMessage;        //7
    bool bFaultAIManualMessage;     //8
    bool bFaultAOChannelRange;      //9
    bool bFaultAOCalibration;       //10
    bool bFaultDigitalInput;        //11
    bool bFaultRemoteControl;       //12
    bool bFaultLRControl;           //13
    bool bFaultETHCFG;              //14
    bool bFaultSerial;              //15
    bool bFaultSNTP;                //16
    bool bFaultMIMIC;               //17
    bool bFaultFLoc;                //18
    bool bFaultModbusMap;           //19
    bool bFaultDeviceAddress;       //20


    bool bFinishComSETMessage;          //1
    bool bFinishActiveSETAreaMessage;   //2
    bool bFinishCurrentSETMessage;      //3
    bool bFinishAllSETMessage;          //4
    bool bFinishEnergyMessage;          //5
    bool bFinishAIMessage;              //6
    bool bFinishAIMapMessage;           //7
    bool bFinishAIManualMessage;        //8
    bool bFinishAOChannelRange;         //9
    bool bFinishAOCalibration;          //10
    bool bFinishDigitalInput;           //11
    bool bFinishRemoteControl;          //12
    bool bFinishLRControl;              //13
    bool bFinishETHCFG;                 //14
    bool bFinishSerial;                 //15
    bool bFinishSNTP;                   //16
    bool bFinishMIMIC;                  //17
    bool bFinishFLoc;                   //18
    bool bFinishModbusMap;              //19
    bool bFinishDeviceAddress;          //20


    int  timeout;
    WORD  wComSETRowCount;
    WORD  activeArea;
    bool  bGetSettingGroup[8];

    bool  bCompressFile;
};

class KeyviaScreenShot : public QThread
{
    Q_OBJECT
protected:
    void  run();
public:
   KeyviaScreenShot();
   QByteArray buffer;

   void    LZWCode(int i,int j);
   WORD    getCurrentColor(int x,int y);

   bool    bStart;
   void    PrePareScreen();
   void    refreshDataSlice(TRXMessage message);
   bool    bSkipCompress;
   BYTE    bScreenShotDataSliceShouldBeSend[6][8];
   BYTE    ScreenShotDataSlice[6][8];

private:
    uchar *fpr;
    char    ScreenShotData[6][8][12800];
    char    TempBmp[1600];


    int    iStartCount;

    quint64 lastUpdateScreen;


private slots:
    void saveScreenToLocalSlot(QByteArray bufferTemp);
    void Screenshot();

};

class KeyviaBackupHMIFiles : public QThread
{
    Q_OBJECT

   typedef void (KeyviaBackupHMIFiles::*pFunc)();
   typedef void (KeyviaBackupHMIFiles::*pHandFunc)(TRXMessage message);

   struct unionPara{
       bool  bNeedThisFun;
       QString sShowName;
       pFunc pFunToGetData;
       pHandFunc pHandFun;
       int   MessageID;
       bool  bSendMessage;
       bool  bFinished;
       BYTE  bFaultType;
       int   iTimeout;
   };

protected:
    void  run();
public:
   KeyviaBackupHMIFiles();
public slots:
   void startMakeBackupFile();
   void startMakeScreenShotFile();
   void startMakeHMILogFile();
   void startMakeCloneData();

signals:
   void setMakeBackUpFilemessageVisible(bool);
   void setMakeBackUpFilemessageText(QString);
   void preScreenShotDoneSignal(QString);
   void setMakeCloneDatamessageText(QString);
   void sendCloneMessage(TRXMessage);
   void sendCloneProgressBarValue(int,int,bool);
   void sendCloneNoteString(QString);
   void startUploadFile(TFileTransmitMessage);
   void getProgressBarValue(int,int);

private:
   QList<QString> backupList;
   bool bStartBackup;
   bool bStartMakeScreenShotFile;

   bool bBackupFinish;
   bool bMakeScreenShotFinish;

   bool bStartMakeHMILog;
   bool bMakeHMILogFinish;

   bool bMakeCloneDataFinish;


   struct cloneParaStatus pcloneParaStatus;

   QByteArray cacheComSETData;
   QByteArray cacheSETData;
   QByteArray cacheBIParamData;
   QList<QString>      fileNameList;

   QList<TRXMessage>  frameList;


   QList<unionPara>    ParaList;

   bool  bNeedSettingData[8];
   bool  bSendRestoreMessage;


private slots:
   void ReadBackupFileList();//hmi备份  step1
   void ClearUpdataFolder();//hmi备份  step2
   void CopyBackupFiles();//hmi备份  step3
   void MakeUpdataTree();//hmi备份  step4
   void MakeUpdataTarGz();//hmi备份  step5

   void MakeMIMICfileList(QString path);
   void MakeScreenShotFile();
   bool MakeHMILogXlsxFile();
   void MakeCloneData();

   void regFunc();

   void initPara(unionPara *tmpPara);
   bool makeCompressFile();

   bool creatHMIBackupFiles();
   bool copyDir(const QString &source, const QString &destination, bool override);


   void getDeviceAddress();
   void getModbusMap();
   void getFLoc();
   void getSNTP();
   void getSerial();
   void getETHCFG();
   void creatSetCommMessage(QByteArray cache,BYTE parameter);
   void handSetCommValue(TRXMessage message);
   void handETHCFG(TRXMessage message);
 /**************/
   void getLRControl();
   void handLRControl(TRXMessage message);
   void creatLRControlMessage(QByteArray cacheLRControl);
   void handSetLRControlValue(TRXMessage message);
 /**************/
   void getRemoteControl();
   void handRemoteControl(TRXMessage message);
   void creatRemoteControlMessage(QByteArray cacheRemoteControl);
   void handSetRemoteControlValue(TRXMessage message);
/**************/
   void getDigitalInput();
   void handDigitalInput(TRXMessage message);
   void creatDigitalInputMessage();
   void handSetDigitalInputValue(TRXMessage message);
   void setDigitalInputMessage(WORD start, WORD count,bool isBIParamMultiFrame);
/**************/
   void getAOCalibration();
   void handAOCalibration(TRXMessage message);
   void creatAOCalibrationMessage(QByteArray cacheAOChannelAuto);
   void handSetAOCalibrationValue(TRXMessage message);
/**************/
   void getAOChannelRange();
   void handAOChannelRangel(TRXMessage message);
   void creatAOChannelRangeMessage(QByteArray cacheEnergyData);
   void handSetAOChannelRangeValue(TRXMessage message);
/**************/
   void getAIManual();
   void handAIManual(TRXMessage message);
   void creatAIManualMessage(QByteArray cacheAIRManual);
   void handSetAIManualValue(TRXMessage message);
/**************/
   void getAIMap();
   void handAIMap(TRXMessage message);
   void creatAIMapMessage(QByteArray cacheAIRMap);
   void handSetAIMapValue(TRXMessage message);
/**************/
   void getAIRange();
   void handAIRange(TRXMessage message);
   void creatAIRangeMessage(QByteArray cacheAIRange);
   void handSetAIRangeValue(TRXMessage message);
/**************/
   void getEnergy();
   void handEnergy(TRXMessage message);
   void creatEnergyMessage(QByteArray cacheEnergyData);
   void handSetEnergyValue(TRXMessage message);
/**************/
   void getComSETValue();
   void handComSETValue(TRXMessage message);
   void handSetComSETValue(TRXMessage message);
   void creatComSETMessage();
   void setComSETValue(WORD start, WORD count,bool isComSETMultiFrame);
/**************/
   void getActiveSETArea();
   void creatActiveSETAreaMessage();
   void handSetActiveSETArea(TRXMessage message);
   void handActiveSETArea(TRXMessage message);
/**************/
   void getCurrentSETValue(int activeArea);
   void creatCurrentSETMessage();
   void handSetCurrentSETA(TRXMessage message);
   void handCurrentSETValue(TRXMessage message);
   void setCurrentSETValue(WORD start, WORD count,bool isMultiFrame);


   void cloneTast();
   bool readFileAndSendMessages();
   void receiveCloneMessage(TRXMessage message);

   void sendMessage(QByteArray str);
   void sendFiletoUSB();
   void sendCloneProgressBarValueSignaltoMainwindow(int number,int value,bool color);
   void sendCloneNoteStrSignaltoMainwindow(QString str);
};


#endif // KEYVIASCREENSHOT_H
