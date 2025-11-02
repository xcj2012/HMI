#ifndef KEYVIASETTINGS2WIDGET_H
#define KEYVIASETTINGS2WIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"
#include "QItemDelegate"
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyvialabel.h"
#include "KeyviaWidgets/keyviacombobox2.h"
#include "KeyviaWidgets/keyvialineedit.h"
#include "settings/switchdialog.h"
#include "settings/switchkdialog.h"
#include "settings/keyviasettingcopydialog.h"
#include "settings/keyviasettingcopyframe.h"
#include "settings/keyviasettingswitchframe.h"


#include "settings/saveform.h"
//每帧的定值个数
#define PREFRAME_MAX_SETCOUNT      40
//CommomSET列表的列类型
class KeyviaSettingCopyFrame;
class KeyviaCenterModel;
class KeyviaItemComboboxOFF_ON;
class MyTabItem2Widget: public QWidget
{
    Q_OBJECT

public:
    explicit MyTabItem2Widget(QWidget *basicparent ,QWidget *parent = 0);
private:
    QWidget* mybasicparent;

public:
    //KeyviaTableWidget *protectionGroupTableWidget;
    QTableView *protectionGroupTableWidget;
    KeyviaCenterModel *m_ModelprotectionGroup;
    //KeyviaTableWidget *protectionAttributeTableWidget;
    QTableView *protectionAttributeTableWidget;
    KeyviaCenterModel *m_ModelAttributeT;
    //KeyviaTableWidget *protectionAttributeTableFixedWidget;
    QTableView *protectionAttributeTable2FixedWidget;
    class KeyviaCenterModel *m_ModelAttributeT2Fixed;

    QGroupBox *protectionGroupBox;
    QGroupBox *protectionAttributeGroupBox;


    QPushButton     *pbtnProAttrCustomizedNumber;
    QCheckBox       *pCheckBoxAttrCustomizeEnable;
    QLabel          *pLabelAttrCustomizeNumber;
    KeyviaLineEdit  *pLineEditAttrCustomizeNumer;
    KeyviaItemComboboxOFF_ON *status_combobox;


    bool bUseCustomize;
    BYTE cfgData[12];
    //设置初始值
    //void setInitCfg(BYTE *data, int count);
    WORD wGroupRowCount;
    WORD wConfigWordCount;
    WORD wCfgCount;
    QByteArray *pSETDatas;
    QList<int> setsshowlist;      //显示在界面上的定值列表
    QList<int> setsshowFramelist; //框架显示的定值列表

    WORD    wFunctionNumber;          //记录点击的Function的位置

    WORD    wCustomizeNumber;         //定制数目
    WORD   wFunctionFrameOvercurrent1;       //框架结构1
    WORD   wFunctionFrameOvercurrent2;       //框架结构2
    bool    bFunctionFrameOvercurrent1;     //是否使用框架结构
    bool    bFunctionFrameOvercurrent2;
    WORD    wFFOCustomEnableLocation;       //记录在使能定制定值在定值列表中的位置，
    WORD    wFFOCustomNumber;               //记录定制定值数目定值在定值列表中的位置。
public:
    void loadCfg(BYTE *data,int count);
    void loadSettingDatas(QByteArray *data);
    void initProtectGroupTableData();
public slots:
    //void receiveSETMessage(TRXMessage );
    void initDatas();
    void cellWidgetLabelClicked();
    void showAttributeTableWidgetData(bool bOnLine = true);
    //void showAttributeTableFixedWidgetData(int statge);
    void showAttributeTableFixed2WidgetData(int statge);
    void return2ProtectGroup();

    void CheckBoxAttrCustomizeChanged();
    void customizeChange();
};
class KeyviaSettings2Widget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaSettings2Widget(QWidget *parent = 0);

private:

    //公共定值数据
    //KeyviaTableWidget *comsetwidget;

    QTableView *comsetwidget;
    class KeyviaCenterModel *m_Model;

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
    bool   isMultiFrame;
    QByteArray cacheSETData;


    WORD activeArea; //当前定值区
    WORD targetArea; //目标定值区

    QLabel *currentSettinglabel;  //显示当前定值区
    QComboBox *setsCombBox; //定值选择

public:


    QVBoxLayout *settingLayout;//覆盖整个区域的布局

    QHBoxLayout *settingNameLayout; //定值区group选择的布局
    QTabWidget *QTabWorkArea;       //工作区
    QHBoxLayout *buttonsLayout;     //按钮区域的布局

    //按钮区数据类型
    QPushButton *pBtnCopy;
    QPushButton *pBtnSwitch;
    QPushButton *pBtnSave;
    QPushButton *pBtnRefresh;




    MyTabItem2Widget *groupwidget2;


signals:
    void sendComSETMessage(TRXMessage);
    void sendSETMessage(TRXMessage);

public slots:

    void setupWidget();
    void setupDateWidget();
    void savePBtnClicked();
    void refreshPBtnClicked();
    void receiveComSETMessage(TRXMessage );
    void receiveSETMessage(TRXMessage );

    void checkedBtnCopy();
    void checkedBtnSwitch();
private slots:
    void targetAreaChanged(int area);
    void SettingSlotcopySignal(BYTE from,BYTE start,BYTE end);
    void SettingSlotsetSiganl(WORD area);
    void childWidgetClosed();



private:
    void testdata();

//    void setupSettingsNameWidget();
//    void setupTabWidgetWdget();
//    void setupButtonsWidget();

    void setupTabWidgets();

    void setupSettingsName();
    void setupTabWidget();
    void setupButtons();

    //获得公共定值
    void getComSETValue();
    //设置公共定值
    void setComSETValue();
    void setComSETValue(WORD start, WORD count);
    void DisplayComLocalSetting();

    //保护定值
    void getActiveSETArea();  //获取当前定值区
    void getCurrentConfigWord();     //获取配置字
    void getCurrentSETValue();//获取下拉列表框对应的定值区的定值
    void setCurrentSETArea(WORD area);
    void setSETValue();
    void setCurrentSETValue(WORD start, WORD count);
    void copySETAreas(BYTE source,BYTE targe_start,BYTE target_end);

public:
    void initWidgetData();          //下拉列表框的初始化需要在父窗口初始化完成，父窗口的位置大小完成后进行

};

#endif // KEYVIASETTINGSWIDGET_H
