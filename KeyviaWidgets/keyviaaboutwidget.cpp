/*************************************************************************
*
*   文件名称：
*
*
*   软件模块：没有使用此文件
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
#include "keyviaaboutwidget.h"

/*********************************************************************************************
*函数名 : KeyviaAboutWidget
*函数功能描述 : 创建KeyviaAboutWidget页面，此页面被弃用
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

KeyviaAboutWidget::KeyviaAboutWidget(QWidget *parent) :
    QWidget(parent)
{

    tr("No use this class");
    QVBoxLayout *mainVLayout = new QVBoxLayout();
    setGeometry(0,0,480,570);
    setLayout(mainVLayout);

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    QHBoxLayout *pHBox[16];

    QLabel *pLabel[16];

    for(int i = 0 ; i < 16 ; i++ )
    {
        pHBox[i] = new QHBoxLayout();
        pLabel[i] = new QLabel(this);
        pLabel[i]->setPalette(paWhite);
    }

    pHBox[0]->addSpacing(40);
    pHBox[1]->addSpacing(60);
    pHBox[2]->addSpacing(80);
    pHBox[3]->addSpacing(80);
    pHBox[4]->addSpacing(80);
    pHBox[5]->addSpacing(80);
    pHBox[6]->addSpacing(80);
    pHBox[7]->addSpacing(80);
    pHBox[8]->addSpacing(80);
    pHBox[9]->addSpacing(80);
    pHBox[10]->addSpacing(60);
    pHBox[11]->addSpacing(80);
    pHBox[12]->addSpacing(80);
    pHBox[13]->addSpacing(80);
    pHBox[14]->addSpacing(40);
    pHBox[15]->addSpacing(40);
    for(int i = 0 ; i < 16 ; i++ )
    {
        pHBox[i]->addWidget(pLabel[i]);
    }
    mainVLayout->setSpacing(20);
    mainVLayout->addSpacing(50);
    mainVLayout->addLayout(pHBox[0]);
    mainVLayout->addLayout(pHBox[1]);
    mainVLayout->addLayout(pHBox[2]);
    mainVLayout->addLayout(pHBox[3]);
    mainVLayout->addLayout(pHBox[4]);
    mainVLayout->addLayout(pHBox[5]);
    mainVLayout->addLayout(pHBox[6]);
    mainVLayout->addLayout(pHBox[7]);
    mainVLayout->addLayout(pHBox[8]);
    mainVLayout->addLayout(pHBox[9]);
    mainVLayout->addLayout(pHBox[10]);
    mainVLayout->addLayout(pHBox[11]);
    mainVLayout->addLayout(pHBox[12]);
    mainVLayout->addLayout(pHBox[13]);
    mainVLayout->addStretch();
    mainVLayout->addLayout(pHBox[14]);
    mainVLayout->addLayout(pHBox[15]);
    mainVLayout->addSpacing(30);


    
    
    
}
