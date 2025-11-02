#ifndef KEYVIACONFIGURATIONWIDGET_H
#define KEYVIACONFIGURATIONWIDGET_H


#include <QWidget>
#include "QtWidgets"
#include "global/global.h"
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyviacombobox.h"
#include "KeyviaWidgets/keyviamainwiringwidget.h"

#include "password/keyviapassworddialog.h"
#include "password/keyviarestoredialog.h"
class KeyviaTableWidget;
class KeyviaItemComboboxOFF_ON;
class KeyviaItemComboboxYes_No;
class KeyviaItemComboboxEnable_Disable;
class KeyviaMainWiringWidget;




class KeyviaConfigurationWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaConfigurationWidget(QWidget *parent = 0);
    bool bFinishLoadWidget;
    QLabel  *info;
    KeyviaItemComboboxOFF_ON *status_combobox;
    KeyviaItemComboboxYes_No            *status_combobox_yes_no;
    KeyviaItemComboboxEnable_Disable    *status_combobox_enable_disable;
    QVBoxLayout  *otherLayout;
    QTabWidget   *otherTabWidget;

    QWidget *BIWidget;
    QWidget *RCWidget;
    QWidget *EnergyWidget;
    QWidget *DisplayWidget;
    QWidget *LCDWidget;
    QWidget *TouchPadWidget;
    QWidget *MimicWidget;
    QWidget *LocalRemoteControlModeWidget;
    KeyviaMainWiringWidget *MainWiringtarget;
    KeyviaTableView *BITable;
    class KeyviaCenterModel *m_Model_BI;
    class KeyviaItemIntSpanBoxValueWithLimit   *edit_text_DI_FilterTime;
    QPushButton  *pBtnBIRefresh;
    QPushButton  *pBtnBISave;
    WORD   wBIRowCount;
    WORD   wBIColCount;
    bool    isBIParamMultiFrame;
    QByteArray cacheBIParamData;
    QTimer *pBITimer;
    DWORD dwBIFrameCount;
    KeyviaTableView *RCTable;
    class KeyviaCenterModel *m_Model_RC;
    class KeyviaItemIntSpanBoxValueWithLimit *edit_text_RC_PulseTime;
    class KeyviaItemComboboxConfigRemoteControlAttribute *status_combobox_attribute;
    QPushButton  *pBtnRCRefresh;
    QPushButton  *pBtnRCSave;
    WORD   wRCRowCount;
    WORD   wRCColCount;
    bool    isRCParamMultiFrame;
    QByteArray cacheRCParamData;
    QTimer *pRCTimer;
    DWORD dwRCFrameCount;
    QList<DWORD> wAttritus;
    KeyviaTableView *EnergyTable;
    class KeyviaCenterModel *m_Model_Engergy;
    class KeyviaItemText_EngergyValue *edit_text_Engergy_Value;
    QPushButton  *pBtnEnergyRefresh;
    QPushButton  *pBtnEnergySave;
    QPushButton *pBtnEnergyStop;
    WORD   wEnergyRowCount;
    WORD   wEnergyColCount;
    WORD   wEnergyCurrentRow;
    DWORD   wEnergyReadCICount;
    QTimer *pEnergyTimer;
    QComboBox *backLightLeaveCom;
    QComboBox *backmainwireCom;
    QComboBox *backlightDurationCom;
    QComboBox *coloStyleCom;
    QComboBox *SaveBMPtoUSBCom;
    QComboBox *ShowUpdatePageOnMainCom;
    QComboBox *LEDTestCom;
    QPushButton *pBtnLCDSave;
    QMap<int,QString> QMapbacklightTime;
    QMap<int,QString>  QMapmainwireTime;
    QMap<int,QString>  QMapcoloStyle;
    QMap<int,QString>  QMapSaveBMPtoUSB;
    QMap<int,QString>  QMapLEDTest;
    QMap<int,QString>  pShowUpdatePageOnMainMap;
    QPushButton *pBtnTouchPad;
    QPushButton *pBtnTouchRestore;
    QLabel *TouchPadLabel;
    QComboBox *mimicKeyCom;
    QCheckBox *showTempCheckBox;
    QCheckBox *showActiveGroupCheckBox;
    QCheckBox *showLocalRemoteCheckBox;
    QCheckBox *showLocalRemoteSwitchCheckBox;
    QCheckBox *showMimicOpConfirmCheckBox;
    QPushButton *pBtnMimicSave;
    QComboBox *localremoteControlModeCom;
    QPushButton *pBtnLocalRemoteConrolModeSave;
    bool  bFocusInTable;
    bool  bEditTable;
private:
    bool b_tabFoucsChange;
    QString s_tabFoucsChangeName;
    bool bRestartByChangeStyle;
    QTimer *pTimerGetDataFromMpu;
private slots:
    void GetDataFromMpuTimerSlot();
    void initThis();
protected:
    virtual bool event(QEvent *e);
    bool eventFilter(QObject *obj, QEvent *event);
    virtual void  keyReleaseEvent(QKeyEvent *event);
public slots:

    void  setupWidget();
    void  setupWidgetSTEP1();
    void  setupWidgetSTEP2();
    void  setupDataWidget();
    void  setupOtherBIWidget();
    void  setupOtherBIDataWidget();
    void  setupOtherRCWidget();
    void  setupOtherRCDataWidget();
    void  setupOtherEnergyWidget();
    void  setupOtherEnergyDataWidget();
    void  setupOtherDisplayWidget();
    void  setupOtherDisplayDataWidget();
    void  setupOtherLCDWidget();
    void  setupOtherLCDDataWidget();
    void  setupOtherTouchPadWidget();
    void  setupOtherTouchPadDataWidget();
    void  setupOtherMimicWidget();
    void  setupOtherMimicDataWidget();
    void  setupOtherMainWiringWidget();
    void  setupOtherLocalRemoteControlModeWidget();
    void  setupOtherLocalRemoteContrilModeDataWidget();
    void  refreshLocalRemoteContrilModeDataWidget();
    void  setOtherBIParamValue(WORD start, WORD count);
signals:
    void  sendOtherMessage(TRXMessage);
    void  refreshMimicTime();
    void  stopMimicTime();
    void  reloadimage();
public slots:
    void  receiveOtherMessage(TRXMessage );
    void  timeOutEnergy();
    void  on_pBtnBIRefresh_clicked();
    void  on_pBtnBISave_clicked();
    void  on_pBtnRCRefresh_clicked();
    void  on_pBtnRCSave_clicked();
    void  on_pBtnEnergyRefresh_clicked();
    void  on_pBtnEnergyStop_clicked();
    void  on_pBtnEnergySave_clicked();
    void  on_pBtnTouchPad_clicked();
    void  on_pBtnTouchRestore_clicked();
    void  on_pBtnMimicSave_clicked();
    void  on_pBtnLocalRemoteControlMode_clicked();
    void  on_pBtnLCDSave_clicked();
    void  LocalRemoteCheckBoxstateChanged();
    void  cellBIwidgetClicked(QModelIndex item);
    void  cellRCwidgetClicked(QModelIndex item);
    void  cellEngergywidgetClicked(QModelIndex item);
    void  currentTabChanger(int tab);
    void  on_pTempCheckBox_enter();
    void  on_pActiveGroupCheckBox_enter();
    void  on_pLocalRemoteCheckBox_enter();
    void  on_pLocalRemoteSwitchCheckBox_enter();
    void  on_EnterKeyPressed();
    void  setupMIMIC();
    void  finishCalibrate();
};

#endif // KEYVIACONFIGURATIONWIDGET_H
