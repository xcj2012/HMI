#ifndef KEYVIAPARAMWIDGET_H
#define KEYVIAPARAMWIDGET_H

#include <QWidget>
#include "QtWidgets"
#include "global/global.h"
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyviacombobox.h"
class KeyviaTableWidget;
class KeyviaParamWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaParamWidget(QWidget *parent = 0);


    QVBoxLayout  *otherLayout;
    QTabWidget   *otherTabWidget;
    QWidget *BIWidget;
    QWidget *RCWidget;
    QWidget *EnergyWidget;
    QWidget *LCDWidget;

    KeyviaTableWidget *BITable;
    QPushButton  *pBtnBIRefresh;
    QPushButton  *pBtnBISave;


    WORD   wBIRowCount;
    WORD   wBIColCount;
    bool    isBIParamMultiFrame;
    QByteArray cacheBIParamData;
    QTimer *pBITimer;
    DWORD dwBIFrameCount;

    KeyviaTableWidget *RCTable;
    QPushButton  *pBtnRCRefresh;
    QPushButton  *pBtnRCSave;

    WORD   wRCRowCount;
    WORD   wRCColCount;
    bool    isRCParamMultiFrame;
    QByteArray cacheRCParamData;
    QTimer *pRCTimer;
    DWORD dwRCFrameCount;

    KeyviaTableWidget *EnergyTable;
    QPushButton  *pBtnEnergyRefresh;
    QPushButton  *pBtnEnergySave;
    QPushButton *pBtnEnergyStop;

    WORD   wEnergyRowCount;
    WORD   wEnergyColCount;
    WORD   wEnergyCurrentRow;
    DWORD   wEnergyReadCICount;
    QTimer *pEnergyTimer;

    KeyviaTableWidget *LCDTable;
    QComboBox *backlightDurationCom;
    QPushButton *pBtnLCDSave;


public:
    void setupOtherWidget();
    void setupOtherDataWidget();

    void setupOtherBIWidget();
    void setupOtherBIDataWidget();

    //Remote Control
    void setupOtherRCWidget();
    void setupOtherRCDataWidget();

    void setupOtherEnergyWidget();
    void setupOtherEnergyDataWidget();

    void setupOtherLCDWidget();
    void setupOtherLCDDataWidget();

    void setOtherBIParamValue(WORD start, WORD count);

signals:
    void sendOtherMessage(TRXMessage);
public slots:
    void receiveOtherMessage(TRXMessage );

    void timeOutEnergy();

    void on_pBtnBIRefresh_clicked();
    void on_pBtnBISave_clicked();
    void on_pBtnRCRefresh_clicked();
    void on_pBtnRCSave_clicked();
    void on_pBtnEnergyRefresh_clicked();
    void on_pBtnEnergyStop_clicked();
    void on_pBtnEnergySave_clicked();




};

#endif // KEYVIAPARAMWIDGET_H
