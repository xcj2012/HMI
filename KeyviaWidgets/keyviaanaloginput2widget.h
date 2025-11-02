#ifndef KEYVIAANALOGINPUT2WIDGET_H
#define KEYVIAANALOGINPUT2WIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyviacombobox2.h"

class KeyviaComboBox2;

class KeyviaItemComboboxPositive_Nagative :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemComboboxPositive_Nagative(QObject *parent = 0);
    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;
    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};
class KeyviaItemComboboxAIType :public QItemDelegate
{


    Q_OBJECT
public:
    explicit KeyviaItemComboboxAIType(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

    void creatEditorType(int type);


};
class KeyviaItemSpinBoxForAIRangerValue :public QItemDelegate
{

    Q_OBJECT


public:

    int iMaxValue;
    int iMinValue;

public:
    explicit KeyviaItemSpinBoxForAIRangerValue(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;
public:

    void  setMaxValue(int iMax);
    void  setMinValue(int iMin);

    void  setRangeValue(int iMin,int iMax);

signals:
    void  sendSpinBox(KeyviaSpinBox *);


};
class KeyviaItemManualCalibrationValue :public QItemDelegate
{

    Q_OBJECT


public:

    int iMaxValue;
    int iMinValue;

public:
    explicit KeyviaItemManualCalibrationValue(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;
public:

    void  setMaxValue(int iMax);
    void  setMinValue(int iMin);

    void  setRangeValue(int iMin,int iMax);

signals:
    void  sendSpinBox(KeyviaSpinBox *);


};
class KeyviaItemComboboxAIMapAI :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemComboboxAIMapAI(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};

class KeyviaAnalogInput2Widget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaAnalogInput2Widget(QWidget *parent = 0);


    QTabWidget *inputTabWidget;

    QWidget *AIRangeWidget;
    QWidget *measureSourceWidget;
    QWidget *manualCalobrationWidget;
    QWidget *autoCalobrationWidget;
    QWidget *AIMapWidget;

    KeyviaTableView *AIRTable;
    KeyviaCenterModel *m_ModelAIR;

    KeyviaItemComboboxPositive_Nagative *polarity_combobox;
    KeyviaItemComboboxAIType  *aoType_combobox;
    KeyviaItemSpinBoxForAIRangerValue *channelRange_spinbox;
    QPushButton *pBtnAIRRefresh;
    QPushButton *pBtnAIRSave;

    WORD   wAIRRowCount;
    WORD   wAIRColCount;
    WORD   wAIRColumnCount;
    QList<WORD> wRangeMinlist;
    QList<WORD> wRangeMaxlist;

    QPushButton *pBtnMSRefresh;
    QPushButton *pBtnMSSave;
    QComboBox *source1Com;
    QComboBox *source2Com;
    QComboBox *source3Com;

    KeyviaTableView *MCTable;
    KeyviaCenterModel *m_ModelMC;
    class KeyviaItemManualCalibrationValue *mcZerodrift_spinbox;
    class KeyviaItemIntSpanBoxValueWithLimit *mcMaxrange_spinbox;
    class KeyviaItemManualCalibrationValue *AIZerodrift_spinbox;



    QPushButton *pBtnMCRefresh;
    QPushButton *pBtnMCSave;

    WORD   wMCRowCount;
    WORD   wMCColCount;
    WORD   wMCCurrentRow;

    QComboBox *pComACType;
    QComboBox *pComACObject;
    QComboBox *pComACChannel;
    QLabel *resoultLabel;
    QSpinBox *pLineEditFullSource;
    QPushButton *pBtnACRefresh;
    QPushButton *pBtnACSave;
    QLabel *labelNote;

    WORD   wACRowCount;
    WORD   wACColCount;
    WORD   wACCurrentRow;
    WORD   wACCfgItemCount;
    bool   isACOnCfg;                 //保护配置是否有投入的  应该全部退出后再进行校正
    WORD   wACSourceState[3];
    bool   initACComboxCurrent;       //是否第一次初始化校正对象. 由于提示语提示为:"请先全部配置再进行校正"  为解决该问题才加入该变量

    KeyviaTableView *AIMapTable;
    KeyviaCenterModel *m_ModelAIMap;
    KeyviaItemComboboxAIMapAI  *aiMapAI_combobox;

    QLabel      *aiMapinfo;
    QPushButton *pBtnAIMapRefresh;
    QPushButton *pBtnAIMapSave;

    WORD   wAIMapRowCount;
    WORD   wAIMapColCount;
    WORD   wAIMapCurrentRow;

    bool bFinishLoadWidget;
    QTimer *pTimerGetDataFromMpu;
    bool bFocusInTable;
protected:
    //事件过滤器，控件焦点改变时发送消息
    bool eventFilter(QObject *obj, QEvent *event);
    virtual void  keyReleaseEvent(QKeyEvent *event);

public:
public slots:
    void  setupWidget();
    void  setupWidgetStep1();
    void  setupWidgetStep2();

    void  setupAIAIRangeWidget();
    void  setupAIAIRangeDataWidget();

    void  setupAIMeasureSourceWidget();

    void  setupAIMeasureCalobrationWidget();
    void  setupAIMeasureCalobrationDataWidget();

    void  setupAIAutoCalobrationWidget();
    void  setupAIAutoCalobrationDataWidget();

    void  setupAIAIMapWidget();
    void  setupAIAIMapDataWidget();

    void  getConfigWord();
    void  getInChannelSource();

    void  currentTabChanger(int tab);
signals:
    void  sendInMessage(TRXMessage);
public slots:
    void  setupDataWidget();

    void  receiveInMessage(TRXMessage );
    void  hotRset();


    void  on_pBtnAIRRefresh_clicked();
    void  on_pBtnAIRSave_clicked();

    void  on_pBtnMSRefresh_clicked();
    void  on_pBtnMSSave_clicked();

    void  on_pBtnMCRefresh_clicked();
    void  on_pBtnMCSave_clicked();

    void  on_pBtnACRefresh_clicked();
    void  on_pBtnACSave_clicked();
    void  on_ComACType_currentIndexChanged(int index);
    void  on_ComACObject_currentIndexChanged(int index);

    void  on_pBtnAIMapRefresh_clicked();
    void  on_pBtnAIMapSave_clicked();
    void  cellAIMapwidgetCurrentChanged(QModelIndex current,QModelIndex previous);

    void  on_EnterKeyPressed();


private:
    bool b_tabFoucsChange;
    QString s_tabFoucsChangeName;
    int  activeArea;
    QByteArray cacheSETData;
    float  cfgStatusNew[128];
private slots:
    void GetDataFromMpuTimerSlot();
    void initThis();
    void getActiveSETArea();
    void getCurrentSETValue();

};

#endif // KEYVIAANALOGINPUT2WIDGET_H
