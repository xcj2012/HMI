#ifndef KEYVIASETTINGS3WIDGET_H
#define KEYVIASETTINGS3WIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"
#include "QItemDelegate"
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyvialabel.h"
#include "KeyviaWidgets/keyviacombobox2.h"
#include "KeyviaWidgets/keyvialineedit.h"
#include "KeyviaWidgets/keyviaspinbox.h"
#include "settings/switchdialog.h"
#include "settings/switchkdialog.h"
#include "settings/keyviasettingcopydialog.h"
#include "settings/keyviasettingcopyframe.h"
#include "settings/keyviasettingswitchframe.h"
#include "KeyviaWidgets/keyviatableview.h"

#include <QtXml/qdom.h>
#include <QtXml/QDomDocument>


#include "settings/saveform.h"
//每帧的定值个数
#define PREFRAME_MAX_SETCOUNT      40

#define TYPE_NEW_CFG_VERSION      1

//CommomSET列表的列类型
class KeyviaSettingCopyFrame;
class KeyviaCenterModel;
class KeyviaItemComboboxOFF_ON;
class KeyviaSettingZoneWidget;
class KeyviaSettingActionModeLineWidget;

class MyTabItem3Widget: public QWidget
{
    Q_OBJECT

public:
    explicit MyTabItem3Widget(QWidget *basicparent ,QWidget *parent = 0);
private:
    QWidget* mybasicparent;
    WORD     skipNumber;
    bool     bhidenZones1;
    bool     bhidenZones2;
    bool     bhidenZones3;
    bool     bFocusInGroupTable;
    bool     bFocusInprotectionAttributeTable;
    bool     bFocusInprotectionAttributeTable2;
    QList<VLDSettingRedefine> VLDSettingRedefineList;




protected:
    bool eventFilter(QObject *obj, QEvent *event);

public:
    QTableView                  *protectionGroupTableWidget;
    KeyviaCenterModel           *m_ModelprotectionGroup;
    QTableView                  *protectionAttributeTableWidget;
    KeyviaCenterModel           *m_ModelAttributeT;
    class KeyviaItemCustomForGroupSetting *edit_text_AttributeT_value;
    QTableView                  *protectionAttributeTable2FixedWidget;
    class KeyviaCenterModel     *m_ModelAttributeT2Fixed;


    QList<VLDSettingRedefineDelete>  VLDSettingDeleteValueList;
    QList<VLDSettingRedefine>        VLDSettingDeleteList;
    QList<int>  setsshowlist;      //显示在界面上的定值列表
    QList<int>  setsshowFramelist; //框架显示的定值列表

    QGroupBox                   *protectionGroupBox;
    QGroupBox                   *protectionAttributeGroupBox;

    QPushButton                 *pbtnProAttrReturn;
    QPushButton                 *zonesUp;
    QPushButton                 *zonesDown;

    QPushButton                 *pbtnProAttrCustomizedNumber;
    QCheckBox                   *pCheckBoxAttrCustomizeEnable;
    QLabel                      *pLabelAttrCustomizeNumber;
    class KeyviaSpinBox         *pLineEditAttrCustomizeNumer;
    KeyviaItemComboboxOFF_ON    *status_combobox;

    KeyviaSettingZoneWidget     *zoneSet;
    KeyviaSettingActionModeLineWidget *ActionMode;


    bool        bUseCustomize;
    BYTE        cfgData[12];

    //设置初始值
    WORD        wGroupRowCount;
    WORD        wConfigWordCount;
    WORD        wCfgCount;
    QByteArray  *pSETDatas;



    WORD        wFunctionNumber;          //记录点击的Function的位置

    WORD        wCustomizeNumber;         //定制数目
    WORD        wFunctionFrameOvercurrent1;       //框架结构1
    WORD        wFunctionFrameOvercurrent2;       //框架结构2
    WORD        wFunctionFrameOvercurrent3;       //框架结构3 DCP3-VLD
    bool        bFunctionFrameOvercurrent1;     //是否使用框架结构
    bool        bFunctionFrameOvercurrent2;
    bool        bFunctionFrameOvercurrent3;
    WORD        wFFOCustomEnableLocation;       //记录在使能定制定值在定值列表中的位置，
    WORD        wFFOCustomNumber;               //记录定制定值数目定值在定值列表中的位置。
    bool        bzonesChenged;
    WORD        wCustomizeNumberFromMPU;
    WORD        wCustomizeNumberFromEnable;
    QHBoxLayout *protectionAttributeCustomizedHBox;
    int         zoneEnableLine;
    int         ActionModeLine;

    QDomDocument doc;

    int         iShowZoneForVLDxml;
    int         iDisplayTypeForVLDxml;

    int         iLastRowHasBeenChanged;
    int         iLastColumnHasBeenChanged;
    bool        bSkipRfreshEditableRows;
    bool        bDisplaySettingByDefine;
    bool        bShouldBeRestartForVLD;
    QList<QString> bCfgDataFromList;
    bool        bFinishLoadWidget;
    long long   zoneDataRefresh;

public:
    void  loadCfg(BYTE *data,int count);
    void  loadCfg(float *data,int count,int type);
    void  loadSettingDatas(QByteArray *data,int type);
    void  loadSettingDatas(QByteArray *data);
    void  initProtectGroupTableData();
    bool  DisplaySettingByDefine(int UCureTypeValue);
    bool  readDomXmlFile(const QString &fileName);

signals:
    void  showInfo(QString);
    void  on_pBtnReturn_signal_clicked();
    void  zoneEnableSignal();
    void  ActionModeSignal();
    void  hideProtectionGroupTableSignal();
public slots:
    void  initDatas();
    void  cellWidgetLabelClicked(QModelIndex item);
    void  cellWidgetLabelCurrentChanged(QModelIndex current,QModelIndex previous);
    void  cellAttributeTableRowClicked(QModelIndex item);
    void  cellAttributeTableCurrentChanged(QModelIndex current,QModelIndex previous);
    void  cellAttributeTable2FixedRowClicked(QModelIndex item);
    void  cellAttributeTable2FixedCurrentChanged(QModelIndex current,QModelIndex previous);
    void  showAttributeTableWidgetData(bool bOnLine = true);
    void  showAttributeTableFixed2WidgetData(int statge);
    void  refreshAttributePageForVld();
    void  deleteAttributePageForVld();
    void  patchAttributePageForVld();
    void  return2ProtectGroup();
    void  markChangedLine();
    void  zoneEnableRefreshSlot();
    void  CheckBoxAttrCustomizeChanged();
    void  customizeChange();
    void  zonesUpClicked();
    void  zonesDownClicked();

private slots:
    void  setpRotectionAttributeTableFocus();
    void  zoneEnableSlot();
    void  zoneEnableSaveSlot(long long zoneData);
    void  ActionModeSlot();
    void  ActionModeSaveSlot(long long zoneData);
    void  itemChanged(int row,int column);
    void  exitFromFrmNum();
    void  exitFromKeyviaItemComboboxOFF_ONSlot(int row,int column);
};
class KeyviaSettings3Widget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaSettings3Widget(QWidget *parent = 0);

    class QTableView *comsetwidget;
    class KeyviaCenterModel *m_Model;
    bool  bFinishLoadWidget;
private:
    virtual bool event(QEvent *e);
    //公共定值数据

    class KeyviaItemCustomForGeneralSetting *edit_text_comSet_value;


    WORD wComSETRowCount;
    WORD wComSETColCount;
    bool isComSETMultiFrame;
    QList<WORD> wComSETDecslist;
    QByteArray cacheComSETData;

    //保护定值数据
    WORD   wSettingCount;       //定值个数
    WORD   wCfgCount;           //配置字个数
    WORD   wCfgItemCount;       //配置字项站的个数     32个配置字站一项
    WORD   wAllItemCount;       //定值个数  和 配置项个数的和
    WORD   wRowCount;
    WORD   wColCount;
    bool   isGetArea;
    BYTE   cfgStatus[12];
    float  cfgStatusNew[128];
    bool   isMultiFrame;
    QByteArray cacheSETData;


    WORD activeArea; //当前定值区
    WORD targetArea; //目标定值区

    QLabel *currentSettinglabel;  //显示当前定值区
    QComboBox *setsCombBox; //定值选择

    bool    bGetDataFromComSet;
    bool    bGetDataFromPubSet;

protected:
    //事件过滤器，控件焦点改变时发送消息
    bool eventFilter(QObject *obj, QEvent *event);
    virtual void  keyPressEvent(QKeyEvent *event);
    virtual void  keyReleaseEvent(QKeyEvent *event);
public:


    QVBoxLayout *settingLayout;//覆盖整个区域的布局

    QHBoxLayout *settingNameLayout; //定值区group选择的布局
    QTabWidget *QTabWorkArea;       //工作区
    QHBoxLayout *buttonsLayout;     //按钮区域的布局

    QLabel  *info;

    //按钮区数据类型
    QPushButton *pBtnCopy;
    QPushButton *pBtnSwitch;
    QPushButton *pBtnSave;
    QPushButton *pBtnRefresh;
    MyTabItem3Widget *groupwidget2;

    QTimer *pTimerGetDataFromMpu;
    QList<QString> comsetDataFromList;

signals:
    void  sendComSETMessage(TRXMessage);
    void  sendSETMessage(TRXMessage);

public slots:

    void  setupWidget();
    void  setupDateWidget();
    void  tabChanged();
    void  savePBtnClicked();
    void  refreshPBtnClicked();
    void  receiveComSETMessage(TRXMessage );
    void  receiveSETMessage(TRXMessage );

    void  cellComsetTableClicked(QModelIndex item);
    void  cellComsetTableCurrentChanged(QModelIndex current,QModelIndex previous);

    void  checkedBtnCopy();
    void  checkedBtnSwitch();

    void  showInfo(QString str);
private slots:
    void  targetAreaChanged(int area);
    void  SettingSlotcopySignal(BYTE from,BYTE start,BYTE end);
    void  SettingSlotsetSiganl(WORD area);
    void  childWidgetClosed();
    void  getDataFromMpuTimer();
    void  fixVerticalScrollBar();
    void  exitFromGeneralSettingSlot(int row,int column);
    void  rebootTheDevice();
    void  getCurrentSETValue();//获取下拉列表框对应的定值区的定值
    void  timerRefreshSlot();

private:
    void  testdata();

    void  setupSettingsName();
    void  setupTabWidget();
    void  setupButtons();

    void  setupSettingsNameData();
    void  setupTabWidgetData();
    void  setupButtonsData();

    //获得公共定值
    void  getComSETValue();
    //设置公共定值
    void  setComSETValue();
    void  setComSETValue(WORD start, WORD count);

    //保护定值
    void  getActiveSETArea();  //获取当前定值区
    void  getCurrentConfigWord();     //获取配置字

    void  setCurrentSETArea(WORD area);
    void  setSETValue();
    void  setCurrentSETValue(WORD start, WORD count);
    void  copySETAreas(BYTE source,BYTE targe_start,BYTE target_end);


public:
    void  initWidgetData();          //下拉列表框的初始化需要在父窗口初始化完成，父窗口的位置大小完成后进行
private:
    bool  b_tabFoucsChangeNextTime;
    bool  b_protectionGroupTable;
    bool  b_protectionAttributeTable;
    bool  b_comsetwidgetTable;
    bool  bFocusInComsetTable;
    uint8_t   timeoutWhenPressPBtnSave;


};

#endif // KEYVIASETTINGSWIDGET_H
