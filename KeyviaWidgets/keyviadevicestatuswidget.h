#ifndef KEYVIADEVICESTATUSWIDGET_H
#define KEYVIADEVICESTATUSWIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"


class KeyviaDeviceStatusWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaDeviceStatusWidget(QWidget *parent = 0);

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
    QHBoxLayout *pSerialHBox ;

    QGroupBox *pGeneralGBox;
    QGroupBox *pCommunFunctionGBox;
    QGroupBox *pEth1GBox;
    QGroupBox *pEth2GBox;
    QGroupBox *pEth3GBox;
    QGroupBox *pSerialGBox;


    QVBoxLayout *VFunctionBox;
    QVBoxLayout *VGeneralBox ;
    QVBoxLayout *VEth1Box;
    QVBoxLayout *VEth2Box;
    QVBoxLayout *VEth3Box;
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
    bool bGetEth1[5];
    bool bGetEth2[5];
    bool bGetEth3[5];
    bool bGetSerial1;
    bool bGetSerial2;

    bool bGetStatues;

    bool bEth1Pro[5];
    bool bEth2Pro[5];
    bool bEth3Pro[5];
    bool bSerial1Pro;
    bool bSerial2Pro;


    void  setupWidget();
    void  setupDataWidget();

    void  upDateInfo();



signals:
    void  sendDevicesStatusMessage(TRXMessage);
public slots:
    void  receiveDevicesStatusMessage(TRXMessage message);
    void  timeDone();

};

#endif // KEYVIADEVICESTATUSWIDGET_H
