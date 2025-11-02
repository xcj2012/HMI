#ifndef KEYVIAANALOGOUTPUT2WIDGET_H
#define KEYVIAANALOGOUTPUT2WIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "KeyviaWidgets/keyviabutton.h"
#include "global/global.h"


class KeyviaItemComboboxMapping :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemComboboxMapping(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

    int  mapcount;
};



class KeyviaItemComboboxPolarity :public QItemDelegate
{
    Q_OBJECT
public:
    explicit KeyviaItemComboboxPolarity(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};
class KeyviaItemComboboxAOType :public QItemDelegate
{

    Q_OBJECT
public:
    explicit KeyviaItemComboboxAOType(QObject *parent = 0);

    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;

    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;

};
class KeyviaItemSpinBoxForChannelRangerValue :public QItemDelegate
{

    Q_OBJECT
public:
    int iMaxValue;
    int iMinValue;
public:
    explicit KeyviaItemSpinBoxForChannelRangerValue(QObject *parent = 0);
    QWidget *createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                          const QModelIndex &index) const;
    void  setEditorData(QWidget *editor, const QModelIndex &index) const;
    void  setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const;
    void  updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const;
public:
    void  setMaxValue(int iMax);
    void  setMinValue(int iMin);
    void  setRangeValue(int iMin,int iMax);
};
class KeyviaAnalogOutput2Widget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaAnalogOutput2Widget(QWidget *parent = 0);
    QTabWidget *outputTabWidget;
    QWidget *configWidget;
    QWidget *calibrationWidget;
    KeyviaTableView *configTable;
    KeyviaCenterModel *m_Modelconfig;
    KeyviaItemComboboxMapping *mapping_combobox;
    KeyviaItemComboboxPolarity *polarity_combobox;
    KeyviaItemComboboxAOType  *aoType_combobox;
    KeyviaItemSpinBoxForChannelRangerValue *channelRange_spinbox;

    QPushButton *pBtnCfgSave;
    QPushButton *pBtnCfgRefresh;
    WORD   wCfgRowCount;
    WORD   wCfgColCount;
    WORD   wCfgCurrentRow;
    WORD   wCfgInChannelCount;     //关联的输入通道个数

    QComboBox *pComCaliObject;
    QComboBox *pComCaliChannel;
    QComboBox *pComCaliType;
    QSpinBox   *pSpinInitValue;
    QSpinBox   *pSpinSourceValue;
    QLabel *labelNote2;
    QLabel *objectLabel;
    QLabel *channelLabel;
    QLabel *typeLabel;
    QLabel *initvalueLabel;
    QLabel *resoultLabel;

    QPushButton *pBtnLU;
    QPushButton *pBtnLD;
    QPushButton *pBtnNU;
    QPushButton *pBtnND;
    QPushButton *pBtnSU;
    QPushButton *pBtnSD;
    QPushButton *pBtnCaliSave;
    QPushButton *pBtnCaliReadBase;
    QPushButton *pBtnCaliStart;
    QPushButton *pBtnCaliStop;

    QTimer *pCaliTimer;

    WORD g_wCaliInitValue[128];
    DWORD wCaliFrameCount;

    bool bFinishLoadWidget;
    QTimer *pTimerGetDataFromMpu;
    bool bFocusInTable;
protected:
    bool eventFilter(QObject *obj, QEvent *event);
    virtual void  keyReleaseEvent(QKeyEvent *event);
public:

    void  setupAOWidget();
    void  setupConfigWidget();
    void  setupConfigDataWidget();
    void  setupCalibrationWidget();
    void  setupCalibrationDataWidget();
    void  UpdateInitAndSourceValue();
signals:
    void  sendOutMessage(TRXMessage);
public slots:
    void  setupAODataWidget();
    void  receiveOutMessage(TRXMessage );
    void  on_pBtnCFGRefresh_clicked();
    void  on_pBtnCFGSave_clicked();
    void  timeOutDone();
    void  on_comboBoxChannel_currentIndexChanged(int index);
    void  on_comboBoxObject_currentIndexChanged(int index);
    void  on_comboBoxType_currentIndexChanged(int index);
    void  on_pBtnCaliRefresh_clicked();
    void  on_pBtnCaliStop_clicked();
    void  on_pBtnCaliSave_clicked();
    void  on_pBtnCaliReadBase_clicked();

    void  on_pBtnLU_clicked();
    void  on_pBtnLD_clicked();
    void  on_pBtnNU_clicked();
    void  on_pBtnND_clicked();
    void  on_pBtnSU_clicked();
    void  on_pBtnSD_clicked();
    void  on_EnterKeyPressed();
private:
    bool b_tabFoucsChange;
    QString s_tabFoucsChangeName;
private slots:
    void GetDataFromMpuTimerSlot();
    void initThis();
};

#endif // KEYVIAANALOGOUTPUT2WIDGET_H
