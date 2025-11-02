#ifndef KEYVIASTATERSWIDGET_H
#define KEYVIASTATERSWIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"
//#define NO_SUPPER
#define NO_POWER
#define ABOUT_WIDTH_PRESPACE_TITLE1      40
#define ABOUT_WIDTH_PRESPACE_TITLE2      60
#define ABOUT_WIDTH_PRESPACE_ITEM        80
#define ABOUT_WIDTH_NAME                 115
#define ABOUT_WIDTH_INFO                 80
#define ABOUT_WIDTH_SPACE                3

#define HARDWARE_WIDTH_PRESPACE_TITLE1      0
#define HARDWARE_WIDTH_PRESPACE_TITLE2      0
#define HARDWARE_WIDTH_PRESPACE_ITEM        20
#define HARDWARE_WIDTH_NAME                 310
#define HARDWARE_WIDTH_INFO                 80
#define HARDWARE_WIDTH_SPACE                3


class KeyviaGooseStatus : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaGooseStatus(QWidget *parent = 0);
    QLabel *numberLabel;
    QLabel *nameLabel;
    QLabel *onOffLabel;
    QLabel *portLabel;
    QLabel *netLabel;
public slots:
    void loadStatus(GooseStatus *status);

};


class KeyviaStatersWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaStatersWidget(QWidget *parent = 0);

    QTabWidget *statersTabWidget;
    QWidget *communicationCfgWidget;
    QWidget *hardwareStateWidget;
    QWidget *aboutWidget;


    QStringList databitList;
    QStringList oddList;
    QStringList stopList;
    QStringList baudList;
    QStringList protocolList;


    QHBoxLayout *pGeneralHBox;
    QHBoxLayout *pCommunFunctionHBox;
    QHBoxLayout *pEthHBox;
    QHBoxLayout *pEth2HBox;
    QHBoxLayout *pEth3HBox ;
    QHBoxLayout *pEth4HBox ;
    QHBoxLayout *pSerialHBox ;
    QHBoxLayout *pGooseStatusHBox;

    QGroupBox *pGeneralGBox;
    QGroupBox *pCommunFunctionGBox;
    QGroupBox *pEth1GBox;
    QGroupBox *pEth2GBox;
    QGroupBox *pEth3GBox;
    QGroupBox *pEth4GBox;
    QGroupBox *pSerialGBox;

    QGroupBox *GooseStatusGBox;


    QVBoxLayout *VFunctionBox;
    QVBoxLayout *VGeneralBox ;
    QVBoxLayout *VEth1Box;
    QVBoxLayout *VEth2Box;
    QVBoxLayout *VEth3Box;
    QVBoxLayout *VEth4Box;
    QVBoxLayout *VSerialBox;



    QLabel * pETH1_1;
    QLabel *pETH1_1Info;
    QLabel *pETH1_1Pro;
    QLabel *pETH1_1Data;

    QLabel * pETH1_2;
    QLabel *pETH1_2Info;
    QLabel *pETH1_2Pro;
    QLabel *pETH1_2Data;

    QLabel * pETH1_3;
    QLabel *pETH1_3Info;
    QLabel *pETH1_3Pro;
    QLabel *pETH1_3Data;

    QLabel * pETH1_4;
    QLabel *pETH1_4Info;
    QLabel *pETH1_4Pro;
    QLabel *pETH1_4Data;

    QLabel * pETH1_5;
    QLabel *pETH1_5Info;
    QLabel *pETH1_5Pro;
    QLabel *pETH1_5Data;

    QLabel * pETH2_1;
    QLabel *pETH2_1Info;
    QLabel *pETH2_1Pro;
    QLabel *pETH2_1Data;

    QLabel * pETH2_2;
    QLabel *pETH2_2Info;
    QLabel *pETH2_2Pro;
    QLabel *pETH2_2Data;

    QLabel * pETH2_3;
    QLabel *pETH2_3Info;
    QLabel *pETH2_3Pro;
    QLabel *pETH2_3Data;

    QLabel * pETH2_4;
    QLabel *pETH2_4Info;
    QLabel *pETH2_4Pro;
    QLabel *pETH2_4Data;

    QLabel * pETH2_5;
    QLabel *pETH2_5Info;
    QLabel *pETH2_5Pro;
    QLabel *pETH2_5Data;


    QLabel * pETH3_1;
    QLabel *pETH3_1Info;
    QLabel *pETH3_1Pro;
    QLabel *pETH3_1Data;

    QLabel * pETH3_2;
    QLabel *pETH3_2Info;
    QLabel *pETH3_2Pro;
    QLabel *pETH3_2Data;

    QLabel * pETH3_3;
    QLabel *pETH3_3Info;
    QLabel *pETH3_3Pro;
    QLabel *pETH3_3Data;

    QLabel * pETH3_4;
    QLabel *pETH3_4Info;
    QLabel *pETH3_4Pro;
    QLabel *pETH3_4Data;

    QLabel * pETH3_5;
    QLabel *pETH3_5Info;
    QLabel *pETH3_5Pro;
    QLabel *pETH3_5Data;


    QLabel *pETH4_1;
    QLabel *pETH4_1Info;
    QLabel *pETH4_1Pro;
    QLabel *pETH4_1Data;

    QLabel *pETH4_2;
    QLabel *pETH4_2Info;
    QLabel *pETH4_2Pro;
    QLabel *pETH4_2Data;

    QLabel *pETH4_3;
    QLabel *pETH4_3Info;
    QLabel *pETH4_3Pro;
    QLabel *pETH4_3Data;

    QLabel *pETH4_4;
    QLabel *pETH4_4Info;
    QLabel *pETH4_4Pro;
    QLabel *pETH4_4Data;

    QLabel *pETH4_5;
    QLabel *pETH4_5Info;
    QLabel *pETH4_5Pro;
    QLabel *pETH4_5Data;


    QLabel *pSerial1;
    QLabel *pSerial1Info;
    QLabel *pSerial1Pro;
    QLabel *pSerial1Data;

    QLabel *pSerial2;
    QLabel *pSerial2Info;
    QLabel *pSerial2Pro;
    QLabel *pSerial2Data;

    QString  strEthInfo[3][5];
    QString  strSerialInfo[2];

    QTimer *pTimer;
    QTimer *pTimerGetHardWareStater;
    bool bGetEth1[5];
    bool bGetEth2[5];
    bool bGetEth3[5];
    bool bGetEth4[5];
    bool bGetSerial1;
    bool bGetSerial2;

    bool bGetStatues;

    bool bEth1Pro[5];
    bool bEth2Pro[5];
    bool bEth3Pro[5];
    bool bSerial1Pro;
    bool bSerial2Pro;

    bool bWrongItem;
    int  timeWhenDisableWDog;




    //Hardware


    QHBoxLayout *pHBoxCPUT;
    QHBoxLayout *pHBoxAnalogT;
    QHBoxLayout *pHBoxAnalogH;
    QHBoxLayout *pHBoxPowerT;
    QHBoxLayout *pHBoxPowerH;
    QHBoxLayout *pHBoxSupperCapatitorT;
    QHBoxLayout *pHBoxHMIT;
    QHBoxLayout *pHBoxSupperCapatitorLabel;


    QLabel *pLabelCPUT;
    QLabel *pLabelAnalogT;
    QLabel *pLabelAnalogH;
    QLabel *pLabelPowerT;
    QLabel *pLabelPowerH;
    QLabel *pLabelSupperCapatitorT;
    QLabel *pLabelHMIT;
    QLabel *pLabelSupperCapatitorTime;


    QLabel *pLabelCPUTName;
    QLabel *pLabelAnalogTName;
    QLabel *pLabelAnalogHName;
    QLabel *pLabelPowerTName;
    QLabel *pLabelPowerHName;
    QLabel *pLabelSupperCapatitorTName;
    QLabel *pLabelHMITName;



    QHBoxLayout *pHBoxSupperCapatitorESR;
    QHBoxLayout *pHBoxSupperCapatitorCap;
    QHBoxLayout *pHBoxSupperCapatitorLife;
    QHBoxLayout *pHBoxSupperCapatitorLifeESR;
    QHBoxLayout *pHBoxSupperCapatitorLifeCap;

    QLabel *pLabelSupperCapatitorLife;
    QLabel *pLabelSupperCapatitorESR;
    QLabel *pLabelSupperCapatitorCap;
    QLabel *pLabelSupperCapatitorLifeESR;
    QLabel *pLabelSupperCapatitorLifeCap;

    QLabel *pLabelSupperCapatitorLifeName;
    QLabel *pLabelSupperCapatitorESRName;
    QLabel *pLabelSupperCapatitorCapName;
    QLabel *pLabelSupperCapatitorLifeESRName;
    QLabel *pLabelSupperCapatitorLifeCapName;

    QProgressBar *processBarLife;



    QHBoxLayout *pHBoxCpuCoreV;
    QHBoxLayout *pHBoxCpuCoreI;
    QHBoxLayout *pHBoxCpuCoreP;
    QHBoxLayout *pHBoxBackPlantV;

    QLabel *pLabelCpuCoreV;
    QLabel *pLabelCpuCoreI;
    QLabel *pLabelCpuCoreP;
    QLabel *pLabelBackPlantV;

    QLabel *pLabelCpuCoreVName;
    QLabel *pLabelCpuCoreIName;
    QLabel *pLabelCpuCorePName;
    QLabel *pLabelBackPlantVName;

    bool bGetHardWareStaters;


    //ABOUT
    QLabel *pLabelHMIVer;
    QLabel *pLabelHMIHardWareVer;
    QLabel *pLabelHMIFPGAVer;
    QLabel *pLabelHMIBOOTVer;

    QLabel *pLabelMPUVer;
    QLabel *pLabelMPUHardWareVer;
    QLabel *pLabelMPUBOOTVer;
    QLabel *pLabelMPUFPGAVer;

    QLabel *pLabelDataBaseVer;
    QLabel *pLabelLogicVer;
    QLabel *pLabelID;


    QLabel *pLabelMAC1;
    QLabel *pLabelMAC2;
    QLabel *pLabelMAC3;
    QLabel *pLabelMAC4;


    QLabel *pLabelDbbhsTypeAndVersionName;
    QLabel *pLabelNamedefineTypeAndVersionName;

    QLabel *pLabelDbbhsTypeAndVersion;
    QLabel *pLabelNamedefineTypeAndVersion;

    QLabel *pLabelIEC104;
    QLabel *pLabelIEC61850;
    QLabel *pLabelProfnet;
    QLabel *pLabelUSB;
    QLabel *pLabelWeb;
    QLabel *pLabelIRIG_B;

    QLabel *pLabelAO;

    bool bGetVersions;
    bool bGetLicense;

    QLabel  *pLabelSSDInfo;
    QLabel  *pLabelProfinetInfo;

    QList<QString> SupperCapacitorListPre;

    QLabel *CurrentPartionName;
    QPushButton *CurrentPartion;

    QLabel *CurrentKernelVersionName;
    QLabel *CurrentKernelVersion;

    QVBoxLayout *GooseStatusVLayout;

    KeyviaGooseStatus *GooseTemp[256];
    int    GooseMaxCount;

    QLabel    *pLabelLisenseInfo_2;

public:
    void  setupWidget();
    void  setupCommunicationcfgWidget();

    void  setupHardwareStateWidget();
    void  setupAboutWidget();
    ~KeyviaStatersWidget();


signals:
    void  sendMessage(TRXMessage);
public slots:
    void  setupDataWidget();
    void  setupCommunicationcfgDataWidget();

    void  setupHardwareStateDataWidget();
    void  setupAboutDataWidget();
signals:

public slots:
    void  receiveMessage(TRXMessage message);
    void  timeDone();
    void  timeDoneGetHardWareStaters();
private:
    QString setStyleSheetstr;
    QLabel  *pLabelSettingChangedTimeName;
    int     iPushVersionTimes;
    int     iPushDisableWDOGTimes;
    int     iClearDisableWDOGTimes;
    QTimer  *clearPushVersionTimer;
    QTimer  *getGooseStatusTimer;
    QGroupBox *pEMMCGBox;

private slots:
    void  refreshLabelSettingChangedTime();
    void  enterDebugMode();
    void  disableWdog();
    void  clearPushVersionByTimer();
    void  getGooseStatusSlot();
};

#endif // KEYVIASTATERSWIDGET_H
