#ifndef MAINWIRIEFRAMWIDGET_H
#define MAINWIRIEFRAMWIDGET_H

#include <QWidget>
#include "global/global.h"

#ifdef Q_OS_WIN
#include <input/input.h>
#endif


#define FIXH 10

#define LANNOW 1
class KeyviaMainWireFrameDataClass;
class KeyviaMainWireAIDataClass;
class KeyviaMainWireSwitchDataClass;
//typedef struct switchsICONs
struct switchsICONs
{
    QIcon   qIcon_state0;
    QIcon   qIcon_state1;
    QIcon   qIcon_state2;

    int     iCurrentState;
};


class mainwirieframwidget : public QWidget
{
    Q_OBJECT
public:
    explicit mainwirieframwidget(QWidget *parent = 0);
    ~mainwirieframwidget();
private:
    QPushButton*                pBtnLocal;
    QPushButton*                pBtnRemote;
    QPushButton*                pBtnLocal_Remote;
    QLabel *                    pLightLocal;
    QLabel *                    pLightRemote;
    QLabel *                    pLightLocalText;
    QLabel *                    pLightRemoteText;
    QLabel *                    pCurrentLocalRemote;
    QLabel *                    pInfo;
    QLabel *                    pMPUVersionInfo;
    QLabel *                    pActiveGroup;
    QLabel *                    pTemputerl;
    QFrame                      *frame ;            //界面框架
    QPushButton*                 pBtnSwitch[20];
    QLabel*                      pLabelSwitch[20];
    QLabel*                      pLabelAI[20];
    struct switchsICONs          KeyviaSwitchsIcons[20];
    QList<QLabel *>             pLabelAIList;       //AI的Qlabel列表
    QList<QPushButton *>        pBtnSwitchList;     //开关的按钮列表
    QList<struct switchsICONs > pBtnKeyviaSwitchIconList;     //开关的按钮列表
    QMap<int,signed int>               pBtnMap;

    QList<int> pListAISource;
    int                          wAISourceStartId;

    int                         ibmpW;
    int                         ibmpH;
    float                       fScaleX;
    float                       fScaleY;
    QString                     sMimicName;         //主接线图的名称
    QString                     sMimicPath;         //主接线图路径
    QString                     sGatherMimicPath;   //统一图元路径
    bool                        bGatherMimicFileStatus;
    bool                        bGatherMimicGroupFileStatus;
    bool                        bLoadXmlFileSuccess;//记录导入配置文件状态 0：loaded；1：unloaded
    KeyviaMainWireFrameDataClass *mainWireData;     //主接线图的数据结构
    QList<KeyviaMainWireAIDataClass *> *ailist;
    QList<KeyviaMainWireSwitchDataClass *> *switchlist;

    QList<WORD> wMeasurementDecslist;

    QTimer *pTimer;
    QTimer *pTimer_Device;
    QTimer *pTimer_Clearfocus;

    int     iSwitchLocalRemoteState;

    WORD    wDICount;
    WORD    wMeasurementCount;

    bool   bDtailtheAIMessage;
    bool   b_returnBecauseTimeout;
    QMessageBox *urgentMessageFromReport;
    bool  bshowMimicControlConfrim;


private:
    bool readxmlcfg(KeyviaMainWireFrameDataClass *pdataclass,QString *cfgname);
    //初始化界面配置信息
    //void  initcfgdata(KeyviaMainWireFrameDataClass *pdataclass);
    //显示主接线图
    void  showScreen(KeyviaMainWireFrameDataClass *pdataclass);
    void  loadMainBmp(QString *bmpPath);
    void  loadSwitchs(QList<KeyviaMainWireSwitchDataClass *> *switchlist);
    bool  loadAis(QList<KeyviaMainWireAIDataClass *> *ailist);
    void  loadSwitch(KeyviaMainWireSwitchDataClass *keyviaSwitch,int i);
    bool  loadAi(KeyviaMainWireAIDataClass *ai,int i);
    void  setButtonBackImage(QPushButton *button,QString image,int sizeW, int sizeH);
    void  setButtonBackImage(QPushButton *button,QString image);
    void  setButtonIcon(QPushButton *button,QIcon icon);

    void  showInfo(QString info);


    void  getMeasurement();
    void  getDI();
    void  getActiveGroup();
    void  getHardWareInfo();
    void  writeMainWireBO(WORD   wBoId);

    bool  checkGatherMimicfile(KeyviaMainWireSwitchDataClass *keyviaSwitch);
    bool  checkGatherMimicGroupfile(KeyviaMainWireSwitchDataClass *keyviaSwitch);
    bool  checkDispersedMimicfile(KeyviaMainWireSwitchDataClass *keyviaSwitch);

    bool  eventFilter(QObject *watched, QEvent *event);
    bool  getDisableSet(KeyviaMainWireSwitchDataClass *keyviaSwitch);


private slots:
    void  restartFocusTimer();
    void  stopFocusTimer();
    void  pressCancel();
    void  repaintThis();
    void  getRemoteLocalSlot();
signals:
    void  refreshLcdLightOffTime();
    void  sendMeasurementMessage(TRXMessage message);
    void  sendDIMessage(TRXMessage message);
    void  sendGetaActiveAreaMessage(TRXMessage message);
    void  sendGetHardWareInfoMessage(TRXMessage message);

    void  sendSetRemoteLocalMessage(TRXMessage message);

    void  sendMainWireBOMessage(TRXMessage message);
    void  closeMimic();
    void  FocusInEvent();
    void  FocusOutEvent();
    void  TabPressed();
    void  KeyIClickedSignal();
    void  KeyOClickedSignal();
    void  urgentMessageListisEmptySignal();

public slots:
    void  showMimicFile(QString mimicName);      //载入主接线图
    void  timeDone();
    void  timeDone_Device();
    void  receiveMessage(TRXMessage message);

    void  receiveKeyEvent( input_event ev);
    void  receiveKeyEvent2( );
    void  pBtnSwitchClicked();
    void  KeyIClicked();
    void  KeyOClicked();
    void  showNoInfo();

    void  OnPbtnSwitchLocalRemoteClicked();
    void  setSwitchLocalRemoteState(int state);

    void  refreshLocalRemote();
    void  refreshLocalRemoteControlMode();

    void  test(TFileTransmitMessage l);
    void  timeDone_Clearfocus();
    void  showUrgentMessage(QString messagestr);
    void  refreshUrgentMessageByQueuen();
    void  closeUrgentMessage();
};

#endif // MAINWIRIEFRAMWIDGET_H
