#ifndef KEYVIACOMMUNICATIONWIDGET_H
#define KEYVIACOMMUNICATIONWIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyviacombobox.h"
#include "myipaddredit/myipaddredit.h"

class KeyviaTableWidget;

//端口信息表
struct TEthPortInfo
{
    WORD        wPortID;        //端口标识,对应的端口ID号,类型+编号
    QString     name;           //端口名称
};
class KeyviaCommunicationWidget : public QWidget
{


    Q_OBJECT
public:
    explicit KeyviaCommunicationWidget(QWidget *parent = 0);
public:
    bool bFinishLoadWidget;
    QTabWidget *comTabWidget;
    QWidget *EaddrWidget ;
    QWidget *EcfgWidget;
    QWidget *DeviceaddrWidget;
    QWidget *SerialcfgWidget ;
    QWidget *ComModeWidget;
    QWidget *ComLinkerWidget ;
    QWidget *SNTPWidget;
    QWidget *OAMWidget;
    QWidget *ComStatusWidget;
    QWidget *FaultLocationWidget;

    KeyviaTableWidget *EaddrTable;
    QPushButton  *pBtnEaddrRefresh;
    QPushButton  *pBtnEaddrSave;
    class MyIpAddrEdit *eladdr;
    WORD wEaddrRowCount;
    WORD wEaddrColCount;

    QComboBox *EcfgLinkNumberCom;
    QComboBox *EcfgProtocolCom;
    QComboBox *EcfgLinkModeCom;
    QComboBox *EcfgServiceModeCom;
    KeyviaLineEdit      *EcfgPortNumber;
    QLineEdit      *pLineEditEcfgPeerIPAddr1;
    class MyIpAddrEdit   *pEcfgPeerIPAddr1;
    QPushButton *pBtnEcfgSave;
    QPushButton *pBtnEcfgRefresh;

    QList<TEthCFGDat> EcfgDatalist;
    QMap<WORD, QString> EcfgCodemap;

    KeyviaSpinBox      *pLineEditAddress;
    QPushButton    *pBtnAddSave;
    QPushButton    *pBtnAddRefresh;

    QComboBox *SerialLinkNumberCom;
    QComboBox *SerialProtocolCom;
    QComboBox *SerialDataBitsCom;
    QComboBox *SerialParityCom;
    QComboBox *SerialStopBitsCom;
    QComboBox *SerialBaudRateCom;
    QPushButton *pBtnSerialSave;
    QPushButton *pBtnSerialRefresh;

    QList<TSerialPara> SerialDatalist;
    QMap<WORD, QString> SerialCodemap;

    QComboBox *SNTPModeCom;
    QLineEdit      *pSNTPTimeZone;
    QLineEdit      *pLineEditSNTPIPIPAddr1;
    class MyIpAddrEdit   *pSNTPIPAddr1;
    QLineEdit      *pLineEditSNTPIPIPAddr2;
    class MyIpAddrEdit   *pSNTPIPAddr2;
    QLineEdit      *pLineEditSNTPIPIPAddr3;
    class MyIpAddrEdit   *pSNTPIPAddr3;
    QCheckBox      *timeZoneEnable;
    QPushButton *pBtnSNTPSave;
    QPushButton *pBtnSNTPRefresh;

    QLineEdit      *pLineEditOAPPIPIPAddr;
    class MyIpAddrEdit   *pOAMPIPAddr;
    QLineEdit      *pLineEditOAPSIPIPAddr;
    class MyIpAddrEdit   *pOAMSIPAddr;

    QPushButton *pBtnOAMSave;
    QPushButton *pBtnOAMRefresh;



    KeyviaTableWidget *StateTable;
    QPushButton  *pBtnStateRefresh;

    DWORD  dzone;
    DWORD  portNumber;
    DWORD  TimeInterval;
    WORD   ethcomlength;
    WORD   serialcomlength;
    WORD   wStateColCount;


    QComboBox *FaultLocationModeCom;
    QComboBox *FaultLocationDeviceCom;

    KeyviaLineEdit *pLineEditFaultLocationLocalPort;
    KeyviaLineEdit *pLineEditFaultLocationRemotePort;

    class MyIpAddrEdit   *pMasterIPAddr;
    QLineEdit      *pLineEditMasterIPAddr;

    class MyIpAddrEdit   *pMasterMaskAddr;
    QLineEdit      *pLineEditMasterMaskAddr;

    class MyIpAddrEdit   *pLocalAddr;
    QLineEdit      *pLineEditLocalIPAddr;

    class MyIpAddrEdit   *pRemoteAddr;
    QLineEdit      *pLineEdiRemoteIPAddr;


    QComboBox * FaultLocationRouteCom;
    QComboBox * FaultLocationNetCom;
    QPushButton *pBtnFaultLocationSave;
    bool bGetFaultLocationInCurrentPage;

    TFaultLocationPara FaultLocationData;


private:
    virtual bool event(QEvent *e);

    QLineEdit *pLineEditIPAddr1;
    QLineEdit *pLineEditIPAddr2;
    QLineEdit *pLineEditIPAddr3;
    QLineEdit *pLineEditIPAddr4;
    QLineEdit *pLineEditMASKAddr1;
    QLineEdit *pLineEditMASKAddr2;
    QLineEdit *pLineEditMASKAddr3;
    QLineEdit *pLineEditMASKAddr4;
    QLineEdit *pLineEditGateWayAddr1;
    QLineEdit *pLineEditGateWayAddr2;
    QLineEdit *pLineEditGateWayAddr3;
    QLineEdit *pLineEditGateWayAddr4;

    class MyIpAddrEdit *pIPAddr1;
    class MyIpAddrEdit *pIPAddr2;
    class MyIpAddrEdit *pIPAddr3;
    class MyIpAddrEdit *pIPAddr4;
    class MyIpAddrEdit *pMASKAddr1;
    class MyIpAddrEdit *pMASKAddr2;
    class MyIpAddrEdit *pMASKAddr3;
    class MyIpAddrEdit *pMASKAddr4;
    class MyIpAddrEdit *pGateWayAddr1;
    class MyIpAddrEdit *pGateWayAddr2;
    class MyIpAddrEdit *pGateWayAddr3;
    class MyIpAddrEdit *pGateWayAddr4;
    QLabel *pName1;
    QLabel *pName2;
    QLabel *pName3;
    QLabel *pName4;
    QLabel *pName5;

    QComboBox *pRedundanceCom;

    KeyviaLineEdit *pLineEditSNTPIPPort;
    KeyviaLineEdit *pLineEditSNTPTimeinterval;

    QTimer *pTimerGetDataFromMpu;
    QTimer *pTimerGetModbusDataFromMpu;

    QCheckBox *ModbusMapSetChecbox;
    QPushButton *ModbusMapSaveButton;
    QComboBox *ModbusMapSetCom;
    int ModbusMapSetComTimes;

    bool bGetRedundancenetNetInCurrentPage;

    bool bPreFaultLocationReset;
    int  iFaultLocationDeviceComSelection;




    QLabel *pLinkTypeLabel;
    QComboBox *pLinkTypeSetCom;

    QLabel *remoteSystemIPLabel;
    QLabel *pRemotePortLabel;
    QLabel *localSystemIPLabel;
    KeyviaSpinBox *pLineEdiRemotePort;

    QPushButton *pBtnLinkTypeSave;
    QPushButton *pBtnLocalIPSave;
    QPushButton *pBtnRemoteIPSave;
    QPushButton *pBtnRemotePortSave;

    QCheckBox *  OAMenableCheckBox;

    bool bGetOAMinCurrentPage;


public:
    void  setupEaddrWidget();
    void  setupEaddrDataWidget();
    void  setupEcfgWidget();
    void  setupEcfgDataWidget();
    void  refreshEcfgComs();//刷新数据到界面
    void  setupDeviceaddWidget();
    void  setupDeviceaddDataWidget();
    void  setupSerialcfgWidget();
    void  setupSerialcfgDataWidget();

    void  setupSNTPWidget();
    void  setupSNTPDataWidget();

    void  setupOAMWidget();

    void  setupStatusWidget();
    void  setupStatusDataWidget();

    void  setupFaultLocationWidget();
    void  setupFaultLocationDataWidget();
signals:
    void  sendCommunicationMessage(TRXMessage);
    void  restartNetworkSignal();
public slots:

    void  setupCommunicationDataWidget();
    void  receiveCommunicationMessage(TRXMessage);
    void  on_pBtnEaddrRefresh_clicked();
    void  on_pBtnEaddrSave_clicked();
    void  on_pBtnEcfgRefresh_clicked();
    void  on_pBtnEcfgSave_clicked();
    void  on_EcfgLinkNumberCom_changed(QString);

    void  on_pBtnDeveiceAddRefresh_clicked();
    void  on_pBtnDeveiceAddSave_clicked();
    void  on_pBtnModbusMapSave_clicked();
    void  on_pBtnModbusMapRefresh_clicked();

    void  on_pBtnSerialRefresh_clicked();
    void  on_pBtnSerialSave_clicked();
    void  on_SerialLinkNumberCom_changed(QString);

    void  on_pBtnSNTPRefresh_clicked();
    void  on_pBtnSNTPSave_clicked();
    void  on_pBtnRedundancenetNetRefresh_clicked();
    void  on_pBtnFaultLocationRefresh_clicked();
    void  on_pBtnFaultLocationSave_clicked();

    void  on_pBtnStateRefresh_clicked();

    void  on_pBtnOAMRefresh_clicked();
    void  on_pBtnOAMSave_clicked();
private slots:

    void  setupCommunicationWidget();
    void  getCommunicationDatat();
    void  getCommunicationTimerSlot();
    void  redundanceComChanged();
    void  FaultLocationCommRefresh();
    void  pBtnLinkTypeSaveClicked();
    void  saveLCDini();
    void  on_pOAMenableCheckBox_clicked();
    void LinkTypeSetComChanged(int index);
};

#endif // KEYVIACOMMUNICATIONWIDGET_H
