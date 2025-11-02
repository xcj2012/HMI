#ifndef KEYVIAANALOGINPUTWIDGET_H
#define KEYVIAANALOGINPUTWIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyviacombobox2.h"

class KeyviaComboBox2;
class KeyviaAnalogInputWidget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaAnalogInputWidget(QWidget *parent = 0);

    QVBoxLayout *inputLayout;

    QTabWidget *inputTabWidget;

    QWidget *measureRangeWidget;
    QWidget *measureSourceWidget;
    QWidget *manualCalobrationWidget;
    QWidget *autoCalobrationWidget;
    QWidget *channelChoseWidget;

    KeyviaTableWidget *MRTable;
    QPushButton *pBtnMRRefresh;
    QPushButton *pBtnMRSave;

    WORD   wMRRowCount;
    WORD   wMRColCount;
    WORD   wMRCurrentRow;
    QList<WORD> wRangeMinlist;
    QList<WORD> wRangeMaxlist;

    QPushButton *pBtnMSRefresh;
    QPushButton *pBtnMSSave;
    QComboBox *source1Com;
    QComboBox *source2Com;
    QComboBox *source3Com;


    KeyviaTableWidget *MCTable;
    QPushButton *pBtnMCRefresh;
    QPushButton *pBtnMCSave;

    WORD   wMCRowCount;
    WORD   wMCColCount;
    WORD   wMCCurrentRow;

    QComboBox *pComACType;
    QComboBox *pComACObject;
    QComboBox *pComACChannel;
    QLabel *resoultLabel;
    QLineEdit *pLineEditFullSource;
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


    KeyviaTableWidget *CCTable;
    QPushButton *pBtnCCRefresh;
    QPushButton *pBtnCCSave;

    WORD   wCCRowCount;
    WORD   wCCColCount;
    WORD   wCCCurrentRow;


public:
    void setupAIWidget();

    void setupAIMeasureRangeWidget();
    void setupAIMeasureRangeDataWidget();

    void setupAIMeasureSourceWidget();

    void setupAIMeasureCalobrationWidget();
    void setupAIMeasureCalobrationDataWidget();

    void setupAIAutoCalobrationWidget();
    void setupAIAutoCalobrationDataWidget();

    void setupAIChannelChoseWidget();
    void setupAIChannelChoseDataWidget();

    void getConfigWord();
    void getInChannelSource();
signals:
    void sendInMessage(TRXMessage);
public slots:
    void setupAIDataWidget();

    void receiveInMessage(TRXMessage );
    void hotRset();


    void on_pBtnMRRefresh_clicked();
    void on_pBtnMRSave_clicked();

    void on_pBtnMSRefresh_clicked();
    void on_pBtnMSSave_clicked();

    void on_pBtnMCRefresh_clicked();
    void on_pBtnMCSave_clicked();

    void on_pBtnACRefresh_clicked();
    void on_pBtnACSave_clicked();
    void on_ComACType_currentIndexChanged(int index);
    void on_ComACObject_currentIndexChanged(int index);

    void on_pBtnCCRefresh_clicked();
    void on_pBtnCCSave_clicked();
};

#endif // KEYVIAANALOGINPUTWIDGET_H
