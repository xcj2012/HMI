/*************************************************************************
*
*   KeyviaDeviceStatusWidget
*
*
*   软件模块：停用
*
*
*	描述
*
*
*
*   函数
*
*
*	修改历史
*
*		修改人		修改日期		修改内容
*
*
*************************************************************************/
#include "keyviadevicestatuswidget.h"

KeyviaDeviceStatusWidget::KeyviaDeviceStatusWidget(QWidget *parent) :
    QWidget(parent)
{

}
void  KeyviaDeviceStatusWidget::setupWidget()
{
    QVBoxLayout *mainVLayout = new QVBoxLayout();
    setLayout(mainVLayout);
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    pGeneralHBox = new QHBoxLayout();
    pCommunFunctionHBox = new QHBoxLayout();
    pEthHBox = new QHBoxLayout();
    pEth2HBox = new QHBoxLayout();
    pEth3HBox = new QHBoxLayout();
    pSerialHBox = new QHBoxLayout();

     pGeneralGBox = new QGroupBox(this);
     pCommunFunctionGBox = new QGroupBox(this);
     pEth1GBox = new QGroupBox(this);
     pEth2GBox = new QGroupBox(this);
     pEth3GBox = new QGroupBox(this);
     pSerialGBox = new QGroupBox(this);


     VFunctionBox = new QVBoxLayout();
     VGeneralBox = new QVBoxLayout();
     VEth1Box = new QVBoxLayout();
     VEth2Box = new QVBoxLayout();
     VEth3Box = new QVBoxLayout();
     VSerialBox = new QVBoxLayout();

    pGeneralGBox->setLayout(VGeneralBox);
    pCommunFunctionGBox->setLayout(VFunctionBox);
    pEth1GBox->setLayout(VEth1Box);
    pEth2GBox->setLayout(VEth2Box);
    pEth3GBox->setLayout(VEth3Box);
    pSerialGBox->setLayout(VSerialBox);

    pGeneralGBox->setTitle(tr("General Status"));
    pGeneralGBox->setFixedWidth(430);
    pGeneralGBox->setFlat(true);
    pGeneralGBox->setAlignment(Qt::AlignCenter);
    pGeneralGBox->setStyleSheet("QGroupBox:title{color:white;}");

    pGeneralHBox->addSpacing(20);
    pGeneralHBox->addWidget(pGeneralGBox);
    pGeneralHBox->addStretch();
    pCommunFunctionGBox->setTitle(tr("Devices Status"));
    pCommunFunctionGBox->setFixedWidth(430);
    pCommunFunctionGBox->setFlat(true);
    pCommunFunctionGBox->setAlignment(Qt::AlignCenter);
    pCommunFunctionGBox->setStyleSheet("QGroupBox:title{color:white;}");

    pCommunFunctionHBox->addSpacing(20);
    pCommunFunctionHBox->addWidget(pCommunFunctionGBox);
    pCommunFunctionHBox->addStretch();

    pEth1GBox->setTitle(tr("ETH1 Status"));
    pEth1GBox->setFixedWidth(430);
    pEth1GBox->setFlat(true);
    pEth1GBox->setAlignment(Qt::AlignCenter);
    pEth1GBox->setStyleSheet("QGroupBox:title{color:white;}");
    pEth2GBox->setTitle(tr("ETH2 Status"));
    pEth2GBox->setFixedWidth(430);
    pEth2GBox->setFlat(true);
    pEth2GBox->setAlignment(Qt::AlignCenter);
    pEth2GBox->setStyleSheet("QGroupBox:title{color:white;}");

    pEth3GBox->setTitle(tr("ETH3 Status"));
    pEth3GBox->setFixedWidth(430);
    pEth3GBox->setFlat(true);
    pEth3GBox->setAlignment(Qt::AlignCenter);
    pEth3GBox->setStyleSheet("QGroupBox:title{color:white;}");

    pEthHBox->addSpacing(20);
    pEthHBox->addWidget(pEth1GBox);
    pEthHBox->addStretch();
    pEth2HBox->addSpacing(20);
    pEth2HBox->addWidget(pEth2GBox);
    pEth2HBox->addStretch();

    pEth3HBox->addSpacing(20);
    pEth3HBox->addWidget(pEth3GBox);
    pEth3HBox->addStretch();
    pSerialGBox->setTitle(tr("Serial Status"));
    pSerialGBox->setFixedWidth(430);
    pSerialGBox->setFlat(true);
    pSerialGBox->setAlignment(Qt::AlignCenter);
    pSerialGBox->setStyleSheet("QGroupBox:title{color:white;}");

    pSerialHBox->addSpacing(20);
    pSerialHBox->addWidget(pSerialGBox);
    pSerialHBox->addStretch();

    QHBoxLayout *pETH1_1HBox = new QHBoxLayout();
    pETH1_1Data = new QLabel(this);
    pETH1_1Data->setText("");
    pETH1_1Data->setPalette(paWhite);
    pETH1_1 = new QLabel(this);
    pETH1_1->setText("1");
    pETH1_1->setPalette(paWhite);
    pETH1_1Info = new QLabel(this);
    pETH1_1Info->setText(tr(""));
    pETH1_1Info->setPalette(paWhite);
    pETH1_1Pro = new QLabel(this);
    pETH1_1Pro->setPalette(paWhite);
    pETH1_1->setFixedWidth(7);
    pETH1_1Info->setFixedWidth(235);
    pETH1_1Pro->setFixedWidth(90);
    pETH1_1Data->setFixedWidth(52);
    pETH1_1->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_1Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_1Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_1Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_1HBox->addWidget(pETH1_1);
    pETH1_1HBox->addStretch();
    pETH1_1HBox->addWidget(pETH1_1Info);
    pETH1_1HBox->addStretch();
    pETH1_1HBox->addWidget(pETH1_1Pro);
    pETH1_1HBox->addStretch();
    pETH1_1HBox->addWidget(pETH1_1Data);

    QHBoxLayout *pETH1_2HBox = new QHBoxLayout();
    pETH1_2Data = new QLabel(this);
    pETH1_2Data->setText("");
    pETH1_2Data->setPalette(paWhite);
    pETH1_2 = new QLabel(this);
    pETH1_2->setText(tr(""));
    pETH1_2->setPalette(paWhite);
    pETH1_2Info = new QLabel(this);
    pETH1_2Info->setText(tr(""));
    pETH1_2Info->setPalette(paWhite);
    pETH1_2Pro = new QLabel(this);
    pETH1_2Pro->setText(tr(""));
    pETH1_2Pro->setPalette(paWhite);

    pETH1_2->setFixedWidth(7);
    pETH1_2Info->setFixedWidth(235);
    pETH1_2Pro->setFixedWidth(90);
    pETH1_2Data->setFixedWidth(62);

    pETH1_2->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_2Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_2Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_2Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_2HBox->addWidget(pETH1_2);
    pETH1_2HBox->addStretch();
    pETH1_2HBox->addWidget(pETH1_2Info);
    pETH1_2HBox->addStretch();
    pETH1_2HBox->addWidget(pETH1_2Pro);
    pETH1_2HBox->addStretch();
    pETH1_2HBox->addWidget(pETH1_2Data);

    QHBoxLayout *pETH1_3HBox = new QHBoxLayout();
    pETH1_3Data = new QLabel(this);
    pETH1_3Data->setText("");
    pETH1_3Data->setPalette(paWhite);
    pETH1_3 = new QLabel(this);
    pETH1_3->setText(tr(""));
    pETH1_3->setPalette(paWhite);
    pETH1_3Info = new QLabel(this);
    pETH1_3Info->setText(tr(""));
    pETH1_3Info->setPalette(paWhite);
    pETH1_3Pro = new QLabel(this);
    pETH1_3Pro->setText(tr(""));
    pETH1_3Pro->setPalette(paWhite);

    pETH1_3->setFixedWidth(7);
    pETH1_3Info->setFixedWidth(235);
    pETH1_3Pro->setFixedWidth(90);
    pETH1_3Data->setFixedWidth(62);

    pETH1_3->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_3Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_3Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_3Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_3HBox->addWidget(pETH1_3);
    pETH1_3HBox->addStretch();
    pETH1_3HBox->addWidget(pETH1_3Info);
    pETH1_3HBox->addStretch();
    pETH1_3HBox->addWidget(pETH1_3Pro);
    pETH1_3HBox->addStretch();
    pETH1_3HBox->addWidget(pETH1_3Data);

    QHBoxLayout *pETH1_4HBox = new QHBoxLayout();
    pETH1_4Data = new QLabel(this);
    pETH1_4Data->setText("");
    pETH1_4Data->setPalette(paWhite);
    pETH1_4 = new QLabel(this);
    pETH1_4->setText(tr(""));
    pETH1_4->setPalette(paWhite);
    pETH1_4Info = new QLabel(this);
    pETH1_4Info->setText(tr(""));
    pETH1_4Info->setPalette(paWhite);
    pETH1_4Pro = new QLabel(this);
    pETH1_4Pro->setText(tr(""));
    pETH1_4Pro->setPalette(paWhite);

    pETH1_4->setFixedWidth(7);
    pETH1_4Info->setFixedWidth(235);
    pETH1_4Pro->setFixedWidth(90);
    pETH1_4Data->setFixedWidth(62);

    pETH1_4->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_4Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_4Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_4Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_4HBox->addWidget(pETH1_4);
    pETH1_4HBox->addStretch();
    pETH1_4HBox->addWidget(pETH1_4Info);
    pETH1_4HBox->addStretch();
    pETH1_4HBox->addWidget(pETH1_4Pro);
    pETH1_4HBox->addStretch();
    pETH1_4HBox->addWidget(pETH1_4Data);

    QHBoxLayout *pETH1_5HBox = new QHBoxLayout();
    pETH1_5Data = new QLabel(this);
    pETH1_5Data->setText("");
    pETH1_5Data->setPalette(paWhite);
    pETH1_5 = new QLabel(this);
    pETH1_5->setText(tr(""));
    pETH1_5->setPalette(paWhite);
    pETH1_5Info = new QLabel(this);
    pETH1_5Info->setText(tr(""));
    pETH1_5Info->setPalette(paWhite);
    pETH1_5Pro = new QLabel(this);
    pETH1_5Pro->setText(tr(""));
    pETH1_5Pro->setPalette(paWhite);

    pETH1_5->setFixedWidth(7);
    pETH1_5Info->setFixedWidth(235);
    pETH1_5Pro->setFixedWidth(90);
    pETH1_5Data->setFixedWidth(62);

    pETH1_5->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_5Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_5Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH1_5Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH1_5HBox->addWidget(pETH1_5);
    pETH1_5HBox->addStretch();
    pETH1_5HBox->addWidget(pETH1_5Info);
    pETH1_5HBox->addStretch();
    pETH1_5HBox->addWidget(pETH1_5Pro);
    pETH1_5HBox->addStretch();
    pETH1_5HBox->addWidget(pETH1_5Data);

    VEth1Box->addLayout(pETH1_1HBox);
    VEth1Box->addLayout(pETH1_2HBox);
    VEth1Box->addLayout(pETH1_3HBox);
    VEth1Box->addLayout(pETH1_4HBox);
    VEth1Box->addLayout(pETH1_5HBox);


    QHBoxLayout *pETH2_1HBox = new QHBoxLayout();
    pETH2_1Data = new QLabel(this);
    pETH2_1Data->setText("");
    pETH2_1Data->setPalette(paWhite);
    pETH2_1 = new QLabel(this);
    pETH2_1->setText(tr(""));
    pETH2_1->setPalette(paWhite);
    pETH2_1Info = new QLabel(this);
    pETH2_1Info->setText(tr(""));
    pETH2_1Info->setPalette(paWhite);
    pETH2_1Pro = new QLabel(this);
    pETH2_1Pro->setText(tr(""));
    pETH2_1Pro->setPalette(paWhite);

    pETH2_1->setFixedWidth(7);
    pETH2_1Info->setFixedWidth(235);
    pETH2_1Pro->setFixedWidth(90);
    pETH2_1Data->setFixedWidth(62);

    pETH2_1->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_1Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_1Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_1Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_1HBox->addWidget(pETH2_1);
    pETH2_1HBox->addStretch();
    pETH2_1HBox->addWidget(pETH2_1Info);
    pETH2_1HBox->addStretch();
    pETH2_1HBox->addWidget(pETH2_1Pro);
    pETH2_1HBox->addStretch();
    pETH2_1HBox->addWidget(pETH2_1Data);

    QHBoxLayout *pETH2_2HBox = new QHBoxLayout();
    pETH2_2Data = new QLabel(this);
    pETH2_2Data->setText("");
    pETH2_2Data->setPalette(paWhite);
    pETH2_2 = new QLabel(this);
    pETH2_2->setText(tr(""));
    pETH2_2->setPalette(paWhite);
    pETH2_2Info = new QLabel(this);
    pETH2_2Info->setText(tr(""));
    pETH2_2Info->setPalette(paWhite);
    pETH2_2Pro = new QLabel(this);
    pETH2_2Pro->setText(tr(""));
    pETH2_2Pro->setPalette(paWhite);

    pETH2_2->setFixedWidth(7);
    pETH2_2Info->setFixedWidth(235);
    pETH2_2Pro->setFixedWidth(90);
    pETH2_2Data->setFixedWidth(62);

    pETH2_2->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_2Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_2Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_2Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_2HBox->addWidget(pETH2_2);
    pETH2_2HBox->addStretch();
    pETH2_2HBox->addWidget(pETH2_2Info);
    pETH2_2HBox->addStretch();
    pETH2_2HBox->addWidget(pETH2_2Pro);
    pETH2_2HBox->addStretch();
    pETH2_2HBox->addWidget(pETH2_2Data);

    QHBoxLayout *pETH2_3HBox = new QHBoxLayout();
    pETH2_3Data = new QLabel(this);
    pETH2_3Data->setText("");
    pETH2_3Data->setPalette(paWhite);
    pETH2_3 = new QLabel(this);
    pETH2_3->setText(tr(""));
    pETH2_3->setPalette(paWhite);
    pETH2_3Info = new QLabel(this);
    pETH2_3Info->setText(tr(""));
    pETH2_3Info->setPalette(paWhite);
    pETH2_3Pro = new QLabel(this);
    pETH2_3Pro->setText(tr(""));
    pETH2_3Pro->setPalette(paWhite);

    pETH2_3->setFixedWidth(7);
    pETH2_3Info->setFixedWidth(235);
    pETH2_3Pro->setFixedWidth(90);
    pETH2_3Data->setFixedWidth(62);

    pETH2_3->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_3Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_3Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_3Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_3HBox->addWidget(pETH2_3);
    pETH2_3HBox->addStretch();
    pETH2_3HBox->addWidget(pETH2_3Info);
    pETH2_3HBox->addStretch();
    pETH2_3HBox->addWidget(pETH2_3Pro);
    pETH2_3HBox->addStretch();
    pETH2_3HBox->addWidget(pETH2_3Data);

    QHBoxLayout *pETH2_4HBox = new QHBoxLayout();
    pETH2_4Data = new QLabel(this);
    pETH2_4Data->setText("");
    pETH2_4Data->setPalette(paWhite);
    pETH2_4 = new QLabel(this);
    pETH2_4->setText(tr(""));
    pETH2_4->setPalette(paWhite);
    pETH2_4Info = new QLabel(this);
    pETH2_4Info->setText(tr(""));
    pETH2_4Info->setPalette(paWhite);
    pETH2_4Pro = new QLabel(this);
    pETH2_4Pro->setText(tr(""));
    pETH2_4Pro->setPalette(paWhite);

    pETH2_4->setFixedWidth(7);
    pETH2_4Info->setFixedWidth(235);
    pETH2_4Pro->setFixedWidth(90);
    pETH2_4Data->setFixedWidth(62);

    pETH2_4->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_4Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_4Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_4Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_4HBox->addWidget(pETH2_4);
    pETH2_4HBox->addStretch();
    pETH2_4HBox->addWidget(pETH2_4Info);
    pETH2_4HBox->addStretch();
    pETH2_4HBox->addWidget(pETH2_4Pro);
    pETH2_4HBox->addStretch();
    pETH2_4HBox->addWidget(pETH2_4Data);

    QHBoxLayout *pETH2_5HBox = new QHBoxLayout();
    pETH2_5Data = new QLabel(this);
    pETH2_5Data->setText("");
    pETH2_5Data->setPalette(paWhite);
    pETH2_5 = new QLabel(this);
    pETH2_5->setText(tr(""));
    pETH2_5->setPalette(paWhite);
    pETH2_5Info = new QLabel(this);
    pETH2_5Info->setText(tr(""));
    pETH2_5Info->setPalette(paWhite);
    pETH2_5Pro = new QLabel(this);
    pETH2_5Pro->setText(tr(""));
    pETH2_5Pro->setPalette(paWhite);

    pETH2_5->setFixedWidth(7);
    pETH2_5Info->setFixedWidth(235);
    pETH2_5Pro->setFixedWidth(90);
    pETH2_5Data->setFixedWidth(62);

    pETH2_5->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_5Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_5Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH2_5Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pETH2_5HBox->addWidget(pETH2_5);
    pETH2_5HBox->addStretch();
    pETH2_5HBox->addWidget(pETH2_5Info);
    pETH2_5HBox->addStretch();
    pETH2_5HBox->addWidget(pETH2_5Pro);
    pETH2_5HBox->addStretch();
    pETH2_5HBox->addWidget(pETH2_5Data);

    VEth2Box->addLayout(pETH2_1HBox);
    VEth2Box->addLayout(pETH2_2HBox);
    VEth2Box->addLayout(pETH2_3HBox);
    VEth2Box->addLayout(pETH2_4HBox);
    VEth2Box->addLayout(pETH2_5HBox);

    QHBoxLayout *pEth3_1HBox = new QHBoxLayout();
    pETH3_1Data = new QLabel(this);
    pETH3_1Data->setText("");
    pETH3_1Data->setPalette(paWhite);
    pETH3_1 = new QLabel(this);
    pETH3_1->setText(tr(""));
    pETH3_1->setPalette(paWhite);
    pETH3_1Info = new QLabel(this);
    pETH3_1Info->setText(tr(""));
    pETH3_1Info->setPalette(paWhite);
    pETH3_1Pro = new QLabel(this);
    pETH3_1Pro->setText(tr(""));
    pETH3_1Pro->setPalette(paWhite);

    pETH3_1->setFixedWidth(7);
    pETH3_1Info->setFixedWidth(235);
    pETH3_1Pro->setFixedWidth(90);
    pETH3_1Data->setFixedWidth(62);

    pETH3_1->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_1Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_1Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_1Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_1HBox->addWidget(pETH3_1);
    pEth3_1HBox->addStretch();
    pEth3_1HBox->addWidget(pETH3_1Info);
    pEth3_1HBox->addStretch();
    pEth3_1HBox->addWidget(pETH3_1Pro);
    pEth3_1HBox->addStretch();
    pEth3_1HBox->addWidget(pETH3_1Data);

    QHBoxLayout *pEth3_2HBox = new QHBoxLayout();
    pETH3_2Data = new QLabel(this);
    pETH3_2Data->setText("");
    pETH3_2Data->setPalette(paWhite);
    pETH3_2 = new QLabel(this);
    pETH3_2->setText(tr(""));
    pETH3_2->setPalette(paWhite);
    pETH3_2Info = new QLabel(this);
    pETH3_2Info->setText(tr(""));
    pETH3_2Info->setPalette(paWhite);
    pETH3_2Pro = new QLabel(this);
    pETH3_2Pro->setText(tr(""));
    pETH3_2Pro->setPalette(paWhite);

    pETH3_2->setFixedWidth(7);
    pETH3_2Info->setFixedWidth(235);
    pETH3_2Pro->setFixedWidth(90);
    pETH3_2Data->setFixedWidth(62);

    pETH3_2->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_2Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_2Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_2Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_2HBox->addWidget(pETH3_2);
    pEth3_2HBox->addStretch();
    pEth3_2HBox->addWidget(pETH3_2Info);
    pEth3_2HBox->addStretch();
    pEth3_2HBox->addWidget(pETH3_2Pro);
    pEth3_2HBox->addStretch();
    pEth3_2HBox->addWidget(pETH3_2Data);

    QHBoxLayout *pEth3_3HBox = new QHBoxLayout();
    pETH3_3Data = new QLabel(this);
    pETH3_3Data->setText("");
    pETH3_3Data->setPalette(paWhite);
    pETH3_3 = new QLabel(this);
    pETH3_3->setText(tr(""));
    pETH3_3->setPalette(paWhite);
    pETH3_3Info = new QLabel(this);
    pETH3_3Info->setText(tr(""));
    pETH3_3Info->setPalette(paWhite);
    pETH3_3Pro = new QLabel(this);
    pETH3_3Pro->setText(tr(""));
    pETH3_3Pro->setPalette(paWhite);

    pETH3_3->setFixedWidth(7);
    pETH3_3Info->setFixedWidth(235);
    pETH3_3Pro->setFixedWidth(90);
    pETH3_3Data->setFixedWidth(62);

    pETH3_3->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_3Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_3Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_3Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_3HBox->addWidget(pETH3_3);
    pEth3_3HBox->addStretch();
    pEth3_3HBox->addWidget(pETH3_3Info);
    pEth3_3HBox->addStretch();
    pEth3_3HBox->addWidget(pETH3_3Pro);
    pEth3_3HBox->addStretch();
    pEth3_3HBox->addWidget(pETH3_3Data);

    QHBoxLayout *pEth3_4HBox = new QHBoxLayout();
    pETH3_4Data = new QLabel(this);
    pETH3_4Data->setText("");
    pETH3_4Data->setPalette(paWhite);
    pETH3_4 = new QLabel(this);
    pETH3_4->setText(tr(""));
    pETH3_4->setPalette(paWhite);
    pETH3_4Info = new QLabel(this);
    pETH3_4Info->setText(tr(""));
    pETH3_4Info->setPalette(paWhite);
    pETH3_4Pro = new QLabel(this);
    pETH3_4Pro->setText(tr(""));
    pETH3_4Pro->setPalette(paWhite);

    pETH3_4->setFixedWidth(7);
    pETH3_4Info->setFixedWidth(235);
    pETH3_4Pro->setFixedWidth(90);
    pETH3_4Data->setFixedWidth(62);

    pETH3_4->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_4Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_4Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_4Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_4HBox->addWidget(pETH3_4);
    pEth3_4HBox->addStretch();
    pEth3_4HBox->addWidget(pETH3_4Info);
    pEth3_4HBox->addStretch();
    pEth3_4HBox->addWidget(pETH3_4Pro);
    pEth3_4HBox->addStretch();
    pEth3_4HBox->addWidget(pETH3_4Data);

    QHBoxLayout *pEth3_5HBox = new QHBoxLayout();
    pETH3_5Data = new QLabel(this);
    pETH3_5Data->setText("");
    pETH3_5Data->setPalette(paWhite);
    pETH3_5 = new QLabel(this);
    pETH3_5->setText(tr(""));
    pETH3_5->setPalette(paWhite);
    pETH3_5Info = new QLabel(this);
    pETH3_5Info->setText(tr(""));
    pETH3_5Info->setPalette(paWhite);
    pETH3_5Pro = new QLabel(this);
    pETH3_5Pro->setText(tr(""));
    pETH3_5Pro->setPalette(paWhite);

    pETH3_5->setFixedWidth(7);
    pETH3_5Info->setFixedWidth(235);
    pETH3_5Pro->setFixedWidth(90);
    pETH3_5Data->setFixedWidth(62);

    pETH3_5->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_5Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_5Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pETH3_5Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pEth3_5HBox->addWidget(pETH3_5);
    pEth3_5HBox->addStretch();
    pEth3_5HBox->addWidget(pETH3_5Info);
    pEth3_5HBox->addStretch();
    pEth3_5HBox->addWidget(pETH3_5Pro);
    pEth3_5HBox->addStretch();
    pEth3_5HBox->addWidget(pETH3_5Data);

    VEth3Box->addLayout(pEth3_1HBox);
    VEth3Box->addLayout(pEth3_2HBox);
    VEth3Box->addLayout(pEth3_3HBox);
    VEth3Box->addLayout(pEth3_4HBox);
    VEth3Box->addLayout(pEth3_5HBox);

    QHBoxLayout *pSerial1HBox = new QHBoxLayout();
    pSerial1Data = new QLabel(this);
    pSerial1Data->setText("");
    pSerial1Data->setPalette(paWhite);
    pSerial1 = new QLabel(this);
    pSerial1->setText(tr(""));
    pSerial1->setPalette(paWhite);
    pSerial1Info = new QLabel(this);
    pSerial1Info->setText(tr(""));
    pSerial1Info->setPalette(paWhite);
    pSerial1Pro = new QLabel(this);
    pSerial1Pro->setText(tr(""));
    pSerial1Pro->setPalette(paWhite);

    pSerial1->setFixedWidth(7);
    pSerial1Info->setFixedWidth(235);
    pSerial1Pro->setFixedWidth(90);
    pSerial1Data->setFixedWidth(62);

    pSerial1->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial1Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial1Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial1Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pSerial1HBox->addWidget(pSerial1);
    pSerial1HBox->addStretch();
    pSerial1HBox->addWidget(pSerial1Info);
    pSerial1HBox->addStretch();
    pSerial1HBox->addWidget(pSerial1Pro);
    pSerial1HBox->addStretch();
    pSerial1HBox->addWidget(pSerial1Data);

    QHBoxLayout *pSerial2HBox = new QHBoxLayout();
    pSerial2Data = new QLabel(this);
    pSerial2Data->setText("");
    pSerial2Data->setPalette(paWhite);
    pSerial2 = new QLabel(this);
    pSerial2->setText(tr(""));
    pSerial2->setPalette(paWhite);
    pSerial2Info = new QLabel(this);
    pSerial2Info->setText(tr(""));
    pSerial2Info->setPalette(paWhite);
    pSerial2Pro = new QLabel(this);
    pSerial2Pro->setText(tr(""));
    pSerial2Pro->setPalette(paWhite);

    pSerial2->setFixedWidth(7);
    pSerial2Info->setFixedWidth(235);
    pSerial2Pro->setFixedWidth(90);
    pSerial2Data->setFixedWidth(62);

    pSerial2->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial2Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial2Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial2Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pSerial2HBox->addWidget(pSerial2);
    pSerial2HBox->addStretch();
    pSerial2HBox->addWidget(pSerial2Info);
    pSerial2HBox->addStretch();
    pSerial2HBox->addWidget(pSerial2Pro);
    pSerial2HBox->addStretch();
    pSerial2HBox->addWidget(pSerial2Data);

    QHBoxLayout *pSerial3HBox = new QHBoxLayout();
    QLabel *pSerial3Data = new QLabel(this);
    pSerial3Data->setText("");
    pSerial3Data->setPalette(paWhite);
    QLabel *pSerial3 = new QLabel(this);
    pSerial3->setText(tr(""));
    pSerial3->setPalette(paWhite);
    QLabel *pSerial3Info = new QLabel(this);
    pSerial3Info->setText(tr(""));
    pSerial3Info->setPalette(paWhite);
    QLabel *pSerial3Pro = new QLabel(this);
    pSerial3Pro->setText(tr(""));
    pSerial3Pro->setPalette(paWhite);

    pSerial3->setFixedWidth(7);
    pSerial3Info->setFixedWidth(235);
    pSerial3Pro->setFixedWidth(90);
    pSerial3Data->setFixedWidth(62);

    pSerial3->setVisible(false);
    pSerial3Info->setVisible(false);
    pSerial3Pro->setVisible(false);
    pSerial3Data->setVisible(false);

    pSerial3->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial3Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial3Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial3Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pSerial3HBox->addWidget(pSerial3);
    pSerial3HBox->addStretch();
    pSerial3HBox->addWidget(pSerial3Info);
    pSerial3HBox->addStretch();
    pSerial3HBox->addWidget(pSerial3Pro);
    pSerial3HBox->addStretch();
    pSerial3HBox->addWidget(pSerial3Data);

    QHBoxLayout *pSerial4HBox = new QHBoxLayout();
    QLabel *pSerial4Data = new QLabel(this);
    pSerial4Data->setText("");
    pSerial4Data->setPalette(paWhite);
    QLabel *pSerial4 = new QLabel(this);
    pSerial4->setText(tr(""));
    pSerial4->setPalette(paWhite);
    QLabel *pSerial4Info = new QLabel(this);
    pSerial4Info->setText(tr(""));
    pSerial4Info->setPalette(paWhite);
    QLabel *pSerial4Pro = new QLabel(this);
    pSerial4Pro->setText(tr(""));
    pSerial4Pro->setPalette(paWhite);

    pSerial4->setFixedWidth(7);
    pSerial4Info->setFixedWidth(235);
    pSerial4Pro->setFixedWidth(90);
    pSerial4Data->setFixedWidth(62);

    pSerial4->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial4Info->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial4Pro->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);
    pSerial4Data->setAlignment(Qt::AlignVCenter|Qt::AlignLeft);

    pSerial4->setVisible(false);
    pSerial4Info->setVisible(false);
    pSerial4Pro->setVisible(false);
    pSerial4Data->setVisible(false);

    pSerial4HBox->addWidget(pSerial4);
    pSerial4HBox->addStretch();
    pSerial4HBox->addWidget(pSerial4Info);
    pSerial4HBox->addStretch();
    pSerial4HBox->addWidget(pSerial4Pro);
    pSerial4HBox->addStretch();
    pSerial4HBox->addWidget(pSerial4Data);

    VSerialBox->addLayout(pSerial1HBox);
    VSerialBox->addLayout(pSerial2HBox);
    VSerialBox->addLayout(pSerial3HBox);
    VSerialBox->addLayout(pSerial4HBox);

    mainVLayout->setSpacing(10);

    mainVLayout->addLayout(pGeneralHBox);
    mainVLayout->addLayout(pCommunFunctionHBox);
    mainVLayout->addLayout(pEthHBox);
    mainVLayout->addLayout(pEth2HBox);
    mainVLayout->addLayout(pEth3HBox);
    mainVLayout->addLayout(pSerialHBox);
    mainVLayout->addStretch();

    pGeneralGBox->setVisible(false);
    pCommunFunctionGBox->setVisible(false);
}

void  KeyviaDeviceStatusWidget::setupDataWidget()
{
    pETH1_1Data->setText("");
    pETH1_1->setText("1");
    pETH1_1Info->setText("");
    pETH1_1Pro->setText("");
    pETH1_2Data->setText("");
    pETH1_2->setText("2");
    pETH1_2Info->setText("");
    pETH1_2Pro->setText("");
    pETH1_3Data->setText("");
    pETH1_3->setText("3");
    pETH1_3Info->setText("");
    pETH1_3Pro->setText("");
    pETH1_4Data->setText("");
    pETH1_4->setText("4");
    pETH1_4Info->setText("");
    pETH1_4Pro->setText("");
    pETH1_5Data->setText("");
    pETH1_5->setText("5");
    pETH1_5Info->setText("");
    pETH1_5Pro->setText("");

    pETH2_1Data->setText("");
    pETH2_1->setText("1");
    pETH2_1Info->setText("");
    pETH2_1Pro->setText("");
    pETH2_2Data->setText("");
    pETH2_2->setText("2");
    pETH2_2Info->setText("");
    pETH2_2Pro->setText("");
    pETH2_3Data->setText("");
    pETH2_3->setText("3");
    pETH2_3Info->setText("");
    pETH2_3Pro->setText("");
    pETH2_4Data->setText("");
    pETH2_4->setText("4");
    pETH2_4Info->setText("");
    pETH2_4Pro->setText("");
    pETH2_5Data->setText("");
    pETH2_5->setText("5");
    pETH2_5Info->setText("");
    pETH2_5Pro->setText("");

    pETH3_1Data->setText("");
    pETH3_1->setText("1");
    pETH3_1Info->setText("");
    pETH3_1Pro->setText("");
    pETH3_2Data->setText("");
    pETH3_2->setText("2");
    pETH3_2Info->setText("");
    pETH3_2Pro->setText("");
    pETH3_3Data->setText("");
    pETH3_3->setText("3");
    pETH3_3Info->setText("");
    pETH3_3Pro->setText("");
    pETH3_4Data->setText("");
    pETH3_4->setText("4");
    pETH3_4Info->setText("");
    pETH3_4Pro->setText("");
    pETH3_5Data->setText("");
    pETH3_5->setText("5");
    pETH3_5Info->setText("");
    pETH3_5Pro->setText("");

    pSerial1Data->setText("");
    pSerial1->setText("1");
    pSerial1Info->setText("");
    pSerial1Pro->setText("");

    pSerial2Data->setText("");
    pSerial2->setText("2");
    pSerial2Info->setText("");
    pSerial2Pro->setText("");


    databitList << QString("8")<<QString("7")<<QString("6")<<QString("5") ;

    oddList << QString("None")<<QString("Even")<<QString("Odd") ;

    stopList << QString("1")<<QString("2") ;

    baudList << QString("None")<<QString("150")<<QString("300")<<QString("600")
                << QString("1200")<<QString("2400")<<QString("4800")<<QString("9600")
                << QString("19200")<<QString("38400")<<QString("57600")<<QString("115200");
    protocolList << QString("None")<<QString("KF_Net")<<QString("KF_Maint")<<QString("SHELL")
                << QString("IEC103")<<QString("IEC101")<<QString("IEC104")<<QString("Modbus-RTU")
                   <<QString("Modbus-TCP");

    pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeDone()));
    pTimer->start(100);

    for(int i = 0 ; i < 5 ; i++)
    {
        bGetEth1[i] = false;
        bGetEth2[i] = false;
        bGetEth3[i] = false;

        bEth1Pro[i] = false;
        bEth2Pro[i] = false;
        bEth3Pro[i] = false;
    }
    bGetSerial1 = false;
    bGetSerial2 = false;

    bSerial1Pro = false;
    bSerial2Pro = false;

    bGetStatues = false;
}

void  KeyviaDeviceStatusWidget::upDateInfo()
{


}


void  KeyviaDeviceStatusWidget::receiveDevicesStatusMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    QByteArray data = message.data;
    BYTE parameter = data[13];
    if(message.id == ID_GETCOMMADDRESS)
    {
        if((0x05 == parameter))
        {
            //串口端口配置
            if (0x20 == (data[10]&0x20))
            {
                return;
            }

            BYTE temp;
            int databit;
            int odd;
            int stop;
            int baud;
            int protocol;
            BYTE count = data[14];
            BYTE num;
            for (BYTE i = 0; i < count; i++)
            {
                num = data[15+i*4];
                if(0x1 == num)
                {
                    temp = data[16 + i*4];

                    databit = (temp & 0x03);
                    odd     = ((temp>>2)&0x03);
                    stop    = ((temp>>4)&0x03);
                    protocol = data[17 + i * 4];
                    baud    = data[18 + i * 4];
                    strSerialInfo[0] = QString("") + databitList[databit] + "/"+ oddList[odd] +"/"+ stopList[stop]+"/" + baudList[baud];
                    pSerial1Info->setText(strSerialInfo[0]);
                    pSerial1Pro->setText(protocolList[protocol]);

                    bGetSerial1 = true;

                }
                else if(0x2 == num)
                {
                    //com2
                    temp = data[16 + i*4];

                    databit = (temp & 0x03);
                    odd     = ((temp>>2)&0x03);
                    stop    = ((temp>>4)&0x03);
                    protocol = data[17 + i * 4];
                    baud    = data[18 + i * 4];
                    strSerialInfo[1] = QString("") + databitList[databit] + "/"+ oddList[odd] +"/"+ stopList[stop]+"/" + baudList[baud];
                    pSerial2Info->setText(strSerialInfo[1]);
                    pSerial2Pro->setText(protocolList[protocol]);
                    bGetSerial2 = true;

                }


            }
        }
        if((0x07 == parameter))
        {
                if (0x20 == (data[10]&0x20))
                {
                    return;
                }
                WORD num;
                BYTE count = data[14];
                KeyviaDebug() << "netCount:" << QString::number(count) ;
                for (BYTE i = 0; i < count; i++)
                {
                    TEthCFGDat cfgdata ;
                    cfgdata.byprotocol = data[17+i*10];
                    cfgdata.byMode = data[18+i*10];
                    cfgdata.byIPPart[0] = data[19+i*10];
                    cfgdata.byIPPart[1] = data[20+i*10];
                    cfgdata.byIPPart[2] = data[21+i*10];
                    cfgdata.byIPPart[3] = data[22+i*10];
                    cfgdata.wPortNum = MAKEWORD(data[23+i*10], data[24+i*10]);

                    QString info = "";
                    QString protocol = "";
                    if((cfgdata.byMode&0x01) == 0x01)
                        info += QString("C/");
                    else
                        info += QString("S/");

                    if((cfgdata.byMode>>0x1&0x01) == 0x01)
                        info += QString("UDP/");
                    else
                        info += QString("TCP/");

                    info += QString::number(cfgdata.byIPPart[3] ) +".";
                    info += QString::number(cfgdata.byIPPart[2] ) +".";
                    info += QString::number(cfgdata.byIPPart[1] ) +".";
                    info += QString::number(cfgdata.byIPPart[0] ) +":";

                    info += QString::number(cfgdata.wPortNum);
                    protocol = protocolList[cfgdata.byprotocol];
                    num = MAKEWORD(data[16+i*10], data[15+i*10]);
                    switch(num)
                    {
                    case 0x101:
                        pETH1_1Info->setText(info);
                        pETH1_1Pro->setText(protocol);
                        bGetEth1[0] = true;
                        break;
                    case 0x102:
                        pETH1_2Info->setText(info);
                        pETH1_2Pro->setText(protocol);
                        bGetEth1[1] = true;
                        break;
                    case 0x103:
                        pETH1_3Info->setText(info);
                        pETH1_3Pro->setText(protocol);
                        bGetEth1[2] = true;
                        break;
                    case 0x104:
                        pETH1_4Info->setText(info);
                        pETH1_4Pro->setText(protocol);
                        bGetEth1[3] = true;
                        break;
                    case 0x105:
                        pETH1_5Info->setText(info);
                        pETH1_5Pro->setText(protocol);
                        bGetEth1[4] = true;
                        break;

                    case 0x201:
                        pETH2_1Info->setText(info);
                        pETH2_1Pro->setText(protocol);
                        bGetEth2[0] = true;
                        break;
                    case 0x202:
                        pETH2_2Info->setText(info);
                        pETH2_2Pro->setText(protocol);
                        bGetEth2[1] = true;
                        break;
                    case 0x203:
                        pETH2_3Info->setText(info);
                        pETH2_3Pro->setText(protocol);
                        bGetEth2[2] = true;
                        break;
                    case 0x204:
                        pETH2_4Info->setText(info);
                        pETH2_4Pro->setText(protocol);
                        bGetEth2[3] = true;
                        break;
                    case 0x205:
                        pETH2_5Info->setText(info);
                        pETH2_5Pro->setText(protocol);
                        bGetEth2[4] = true;
                        break;
                    case 0x301:
                        pETH3_1Info->setText(info);
                        pETH3_1Pro->setText(protocol);
                        bGetEth3[0] = true;
                        break;
                    case 0x302:
                        pETH3_2Info->setText(info);
                        pETH3_2Pro->setText(protocol);
                        bGetEth3[1] = true;
                        break;
                    case 0x303:
                        pETH3_3Info->setText(info);
                        pETH3_3Pro->setText(protocol);
                        bGetEth3[2] = true;
                        break;
                    case 0x304:
                        pETH3_4Info->setText(info);
                        pETH3_4Pro->setText(protocol);
                        bGetEth3[3] = true;
                        break;
                    case 0x305:
                        pETH3_5Info->setText(info);
                        pETH3_5Pro->setText(protocol);
                        bGetEth3[4] = true;
                        break;

                    default:
                        break;
                    }

                }
        }
    }
    else if(message.id == ID_MODULESTATUS)
    {
        if (0x20 == (data[10]&0x20))
        {
            return ;
        }
        else
        {
            QString strStatusInvalid = tr("Void");
            QString strStatusReady = tr("Ready");
            QString strStatusFault = tr("Fault");

            DWORD status;
            DWORD status2;
            memcpy(&status, data.data()+ 39, 4);
            memcpy(&status2, data.data()+ 45, 4);
            KeyviaDebug() << "statues" << QString::number(status,2);
            if (pETH1_1Pro->text() == NULL || protocolList[0] == pETH1_1Pro->text())
            {
                  pETH1_1Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (0))) & 0x01) )
                    pETH1_1Data->setText(strStatusFault);
                else
                    pETH1_1Data->setText(strStatusReady);
            }
            if (pETH1_2Pro->text() == NULL || protocolList[0] == pETH1_2Pro->text())
            {
                  pETH1_2Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (1))) & 0x01) )
                    pETH1_2Data->setText(strStatusFault);
                else
                    pETH1_2Data->setText(strStatusReady);
            }
            if (pETH1_3Pro->text() == NULL || protocolList[0] == pETH1_3Pro->text())
            {
                  pETH1_3Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (2))) & 0x01) )
                    pETH1_3Data->setText(strStatusFault);
                else
                    pETH1_3Data->setText(strStatusReady);
            }
            if (pETH1_4Pro->text() == NULL || protocolList[0] == pETH1_4Pro->text())
            {
                  pETH1_4Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (3))) & 0x01) )
                    pETH1_4Data->setText(strStatusFault);
                else
                    pETH1_4Data->setText(strStatusReady);
            }
            if (pETH1_5Pro->text() == NULL || protocolList[0] == pETH1_5Pro->text())
            {
                  pETH1_5Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (4))) & 0x01) )
                    pETH1_5Data->setText(strStatusFault);
                else
                    pETH1_5Data->setText(strStatusReady);
            }




            if (pETH2_1Pro->text() == NULL || protocolList[0] == pETH2_1Pro->text())
            {
                  pETH2_1Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (5))) & 0x01) )
                    pETH2_1Data->setText(strStatusFault);
                else
                    pETH2_1Data->setText(strStatusReady);
            }
            if (pETH2_2Pro->text() == NULL || protocolList[0] == pETH2_2Pro->text())
            {
                  pETH2_2Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (6))) & 0x01) )
                    pETH2_2Data->setText(strStatusFault);
                else
                    pETH2_2Data->setText(strStatusReady);
            }
            if (pETH2_3Pro->text() == NULL || protocolList[0] == pETH2_3Pro->text())
            {
                  pETH2_3Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (7))) & 0x01) )
                    pETH2_3Data->setText(strStatusFault);
                else
                    pETH2_3Data->setText(strStatusReady);
            }
            if (pETH2_4Pro->text() == NULL || protocolList[0] == pETH2_4Pro->text())
            {
                  pETH2_4Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (8))) & 0x01) )
                    pETH2_4Data->setText(strStatusFault);
                else
                    pETH2_4Data->setText(strStatusReady);
            }
            if (pETH2_5Pro->text() == NULL || protocolList[0] == pETH2_5Pro->text())
            {
                  pETH2_5Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (9))) & 0x01) )
                    pETH2_5Data->setText(strStatusFault);
                else
                    pETH2_5Data->setText(strStatusReady);
            }

            if (pSerial1Pro->text() == NULL || protocolList[0] == pSerial1Pro->text())
            {
                  pSerial1Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (10))) & 0x01) )
                    pSerial1Data->setText(strStatusFault);
                else
                    pSerial1Data->setText(strStatusReady);
            }
            if (pSerial2Pro->text() == NULL || protocolList[0] == pSerial2Pro->text())
            {
                  pSerial2Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (11))) & 0x01) )
                    pSerial2Data->setText(strStatusFault);
                else
                    pSerial2Data->setText(strStatusReady);
            }




            if (pETH3_1Pro->text() == NULL || protocolList[0] == pETH3_1Pro->text())
            {
                  pETH3_1Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (0))) & 0x01) )
                    pETH3_1Data->setText(strStatusFault);
                else
                    pETH3_1Data->setText(strStatusReady);
            }
            if (pETH3_2Pro->text() == NULL || protocolList[0] == pETH3_2Pro->text())
            {
                  pETH3_2Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (1))) & 0x01) )
                    pETH3_2Data->setText(strStatusFault);
                else
                    pETH3_2Data->setText(strStatusReady);
            }
            if (pETH3_3Pro->text() == NULL || protocolList[0] == pETH3_3Pro->text())
            {
                  pETH3_3Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (2))) & 0x01) )
                    pETH3_3Data->setText(strStatusFault);
                else
                    pETH3_3Data->setText(strStatusReady);
            }
            if (pETH3_4Pro->text() == NULL || protocolList[0] == pETH3_4Pro->text())
            {
                  pETH3_4Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (3))) & 0x01) )
                    pETH3_4Data->setText(strStatusFault);
                else
                    pETH3_4Data->setText(strStatusReady);
            }
            if (pETH3_5Pro->text() == NULL || protocolList[0] == pETH3_5Pro->text())
            {
                  pETH3_5Data->setText(strStatusInvalid);
            }
            else
            {
                if (0x01 == (((BYTE)(status >> (4))) & 0x01) )
                    pETH3_5Data->setText(strStatusFault);
                else
                    pETH3_5Data->setText(strStatusReady);
            }

            bGetStatues = true;

        }
    }
}
void  KeyviaDeviceStatusWidget::timeDone()
{

    if (isConnectedToService ==true)
    {
        if(!(bGetEth1[0]&&bGetEth1[1]&&bGetEth1[2]&&bGetEth1[3]&&bGetEth1[4]&&
             bGetEth2[0]&&bGetEth2[1]&&bGetEth2[2]&&bGetEth2[3]&&bGetEth2[4]
 //            &&bGetEth3[0]&&bGetEth3[1]&&bGetEth3[2]&&bGetEth3[3]&&bGetEth3[4]
             ))
        {

            TRXMessage message;
            message.type = 0;
            message.id = ID_GETCOMMADDRESS;
            message.data[0] = 7;
            emit sendDevicesStatusMessage(message);
        }

        if(!(bGetSerial1&&bGetSerial2))
        {
            TRXMessage message;
            message.type = 0;
            message.id = ID_GETCOMMADDRESS;
            message.data[0] = 5;
            emit sendDevicesStatusMessage(message);
        }

        if((!bGetStatues) && (bGetEth1[0]&&bGetEth1[1]&&bGetEth1[2]&&bGetEth1[3]&&bGetEth1[4]&&
             bGetEth2[0]&&bGetEth2[1]&&bGetEth2[2]&&bGetEth2[3]&&bGetEth2[4]
 //            &&bGetEth3[0]&&bGetEth3[1]&&bGetEth3[2]&&bGetEth3[3]&&bGetEth3[4]
            &&bGetSerial1&&bGetSerial2
             ))
        {
            TRXMessage message;
            message.type = 0;
            message.id = ID_MODULESTATUS;
            emit sendDevicesStatusMessage(message);
        }


    }
}
