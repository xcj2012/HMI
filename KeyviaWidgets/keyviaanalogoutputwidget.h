#ifndef KEYVIAANALOGOUTPUTWIDGET_H
#define KEYVIAANALOGOUTPUTWIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "KeyviaWidgets/keyviabutton.h"
//#include "KeyviaWidgets/keyvialineedit.h"
#include "global/global.h"
class KeyviaAnalogOutputWidget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaAnalogOutputWidget(QWidget *parent = 0);
    QTabWidget *outputTabWidget;
    QWidget *configWidget;
    QWidget *calibrationWidget;

    KeyviaTableWidget *configTable;
    QPushButton *pBtnCfgSave;
    QPushButton *pBtnCfgRefresh;
    WORD   wCfgRowCount;
    WORD   wCfgColCount;
    WORD   wCfgCurrentRow;
    WORD   wCfgInChannelCount;     //关联的输入通道个数

    QComboBox *pComCaliObject;
    QComboBox *pComCaliChannel;
    QComboBox *pComCaliType;
    QLineEdit   *pLineEditInitValue;
    QLineEdit   *pLineEditSourceValue;
    QLabel *labelNote2;
    QLabel *objectLabel;
    QLabel *channelLabel;
    QLabel *typeLabel;
    QLabel *initvalueLabel;
    QLabel *resoultLabel;
    QPushButton *pBtnCaliSave;
    QPushButton *pBtnCaliReadBase;
    QPushButton *pBtnCaliStart;
    QPushButton *pBtnCaliStop;


    QTimer *pCaliTimer;

    WORD g_wCaliInitValue[128];
    DWORD wCaliFrameCount;



public:

    void setupAOWidget();
    //void setupAODataWidget();

    void setupConfigWidget();
    void setupConfigDataWidget();

    void setupCalibrationWidget();
    void setupCalibrationDataWidget();


    void UpdateInitAndSourceValue();
signals:
    void sendOutMessage(TRXMessage);
public slots:
    void setupAODataWidget();

    void receiveOutMessage(TRXMessage );
    void on_pBtnCFGRefresh_clicked();
    void on_pBtnCFGSave_clicked();

    void timeOutDone();
    void on_comboBoxChannel_currentIndexChanged(int index);
    void on_comboBoxObject_currentIndexChanged(int index);
    void on_comboBoxType_currentIndexChanged(int index);
    void on_pBtnCaliRefresh_clicked();
    void on_pBtnCaliStop_clicked();
    void on_pBtnCaliSave_clicked();
    void on_pBtnCaliReadBase_clicked();


    void on_pBtnLU_clicked();
    void on_pBtnLD_clicked();
    void on_pBtnNU_clicked();
    void on_pBtnND_clicked();
    void on_pBtnSU_clicked();
    void on_pBtnSD_clicked();
};

#endif // KEYVIAANALOGOUTPUTWIDGET_H
