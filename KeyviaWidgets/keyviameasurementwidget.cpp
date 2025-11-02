#include "keyviameasurementwidget.h"

KeyviaMeasurementWidget::KeyviaMeasurementWidget(QWidget *parent) :
    QWidget(parent)
{
}
void KeyviaMeasurementWidget::setupWidget()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);
    setContentsMargins(0,0,0,0);
    mainLayout->setContentsMargins(0,0,0,0);


    MeasurementWidget = new QWidget(this);
    mainLayout->addWidget(MeasurementWidget);

    setupMeasurementWidget();

    pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeDone()));
    pTimer->stop();

}
void KeyviaMeasurementWidget::setupDataWidget()
{
    setupMeasurementDataWidget();
    m_bStartFlush = true;
    pTimer->start(1000);
}
void KeyviaMeasurementWidget::setupMeasurementWidget()
{
    QVBoxLayout *MeasurementVLayout = new QVBoxLayout(this);
    MeasurementVLayout->setContentsMargins(0,0,0,0);
    MeasurementWidget->setLayout(MeasurementVLayout);
    MeasurementTable =  new KeyviaTableWidget(this);
    MeasurementVLayout->addWidget(MeasurementTable);




    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int count = 0;
    while(i.hasNext())
    {
        rmDisp = i.next();

        if (0x02 != (rmDisp.dwCtrlWord & 0x06))
        {
            break;
        }

        count++;
    }

    wMeasurementRowCount = count;
    wMeasurementColCount = 5;

    MeasurementTable->setColumnCount(wMeasurementColCount);
    MeasurementTable->setRowCount(wMeasurementRowCount);

    MeasurementTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.") << tr("Name")<< tr("Index") << tr("Value")<< tr("Unit");
    MeasurementTable->setHorizontalHeaderLabels(headers);

    //BOTable->setItem(0,0,new QTableWidgetItem(QString(tr("1"))));
    MeasurementTable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    MeasurementTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行

    MeasurementTable->horizontalHeader()->setStretchLastSection(true);
    MeasurementTable->verticalScrollBar()->setStyleSheet(
                                                "QScrollBar:vertical {"
                                                "margin: 0px 0px 0px 0px;"
                                                "width: 30px;"
                                                "}"
                                                ".QScrollBar::add-line:vertical"
                                                "{"
                                                "height:0px;"
                                                "}"
                                              ".QScrollBar::sub-line:vertical"
                                              "{"
                                              "height:0px;"
                                              "}"
                                              );

    QString background_color_sheet = "background-color:rgb(40,143,218);";
    QString fontsize_sheet = QString("font-size:16px;"); //设置字号
    QString font_sheet = QString("font: SimSun;");//宋体
    QString stylesheet = QString("QHeaderView::section{") + background_color_sheet/* + font_sheet*/
            + fontsize_sheet + "}" ;
    MeasurementTable->horizontalHeader()->setStyleSheet(stylesheet);
    MeasurementTable->verticalHeader()->setStyleSheet(stylesheet);
    //table->horizontalHeader()->setStyleSheet("QHeaderView::section{background-color:rgb(40,143,218);font:15pt '宋体';color: white;};");

    MeasurementTable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    MeasurementTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    //设置列宽
    MeasurementTable->setColumnWidth(0,35);
    MeasurementTable->setColumnWidth(1,180);
    MeasurementTable->setColumnWidth(2,60);
    MeasurementTable->setColumnWidth(3,90);
    MeasurementTable->setColumnWidth(4,50);
}
void KeyviaMeasurementWidget::setupMeasurementDataWidget()
{
    //初始化数据
    wMeasurementDecslist.clear();
    T130_RM_Disp tcDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int n = 0;
    QTableWidgetItem *item;
    //QPushButton *pBtn;
    while(i.hasNext())
    {

        if(n >= wMeasurementRowCount)
            break;
        tcDisp = i.next();

        QString str;
        str = QString::number(n+1);
        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        MeasurementTable->setCellWidget(n, 0, name);
        connect(name,SIGNAL(clicked()),MeasurementTable,SLOT(myselectRow()));

        if (g_dbTranslator.m_bIsDBTransOk == true)
        {
            str = QString::fromUtf8(g_dbTranslator.GetRMTr(n));
        }
        else
        {
            str = loadQStringDateFromGBK(tcDisp.strCHName);

        }
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        MeasurementTable->setCellWidget(n, 1, name);
        connect(name,SIGNAL(clicked()),MeasurementTable,SLOT(myselectRow()));



        str = "";
        str = loadQStringDateFromGBK(tcDisp.strSymbol);
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        MeasurementTable->setCellWidget(n, 2, name);
        connect(name,SIGNAL(clicked()),MeasurementTable,SLOT(myselectRow()));

        str = "";
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        MeasurementTable->setCellWidget(n, 3, name);
        connect(name,SIGNAL(clicked()),MeasurementTable,SLOT(myselectRow()));

        str = "";
        str = loadQStringDateFromGBK(tcDisp.strUnit);
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        MeasurementTable->setCellWidget(n, 4, name);
        connect(name,SIGNAL(clicked()),MeasurementTable,SLOT(myselectRow()));

        wMeasurementDecslist.append(tcDisp.wDec);
        n++;
    }
}
void KeyviaMeasurementWidget::timeDone()
{
     getMeasurement();
}
void KeyviaMeasurementWidget::getMeasurement()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETAI;

    message.data[0] = LOBYTE(0);
    message.data[1] = HIBYTE(0);
    message.data[2] = LOBYTE(wMeasurementRowCount);
    message.data[3] = HIBYTE(wMeasurementRowCount);
    emit sendMeasurementMessage(message);
}
void KeyviaMeasurementWidget::receiveMeasurementMessage(TRXMessage message)
{
    if(false == m_bStartFlush)
        return;
    if(pTimer->isActive())
    {
         pTimer->stop();
    }

    QByteArray data = message.data;
    WORD wStart = MAKEWORD(data[13], data[14]);
    WORD wCount = MAKEWORD(data[15], data[16]);

    if ((wStart != 0)|| (wCount != wMeasurementRowCount) || (0x20 == (data[10]&0x20)))
    {
        return;
    }

    long lRMValue;
    double dRMValue;
    QString strRMValue;
    WORD    wDec;
    for(int i= 0; i < wCount; i++)
    {
        wDec = wMeasurementDecslist.at(i);
        memcpy(&lRMValue, data.data()+ 5 *i + 17, 4);

        dRMValue = (float)lRMValue;
        for (int j = 0; j < wDec; j++)
        {
             dRMValue = dRMValue/10;
        }

        switch(wDec)
        {
        case 0:
           strRMValue =  QString::number(dRMValue, 'f', 0);
                break;
        case 1:
                strRMValue =  QString::number(dRMValue, 'f', 1);
                break;
        case 2:
                strRMValue =  QString::number(dRMValue, 'f', 2);
                break;
        case 3:
               strRMValue =  QString::number(dRMValue, 'f', 3);
                break;
        case 4:
               strRMValue =  QString::number(dRMValue, 'f', 4);
                break;
        default:
                strRMValue =  QString::number(dRMValue, 'f', 5);
                break;
        }

        ((KeyviaLabel *)(MeasurementTable->cellWidget(i,3)))->setText(strRMValue);

    }
    if(!pTimer->isActive())
    {
        pTimer->start(1000);
    }
}

void KeyviaMeasurementWidget::startFlush()
{
    m_bStartFlush = true;
    if(!pTimer->isActive())
    {
         pTimer->start(1000);
    }
}
void KeyviaMeasurementWidget::stopFlush()
{
    m_bStartFlush = false;
    if(pTimer->isActive())
    {
         pTimer->stop();
    }
}
