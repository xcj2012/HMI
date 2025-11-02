#include "keyviadiwidget.h"

KeyviaDIWidget::KeyviaDIWidget(QWidget *parent) :
    QWidget(parent)
{
}
void KeyviaDIWidget::setupWidget()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);
    setContentsMargins(0,0,0,0);
    mainLayout->setContentsMargins(0,0,0,0);


    DIWidget = new QWidget(this);
    mainLayout->addWidget(DIWidget);

    setupDIWidget();

    pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeDone()));
    pTimer->stop();
}
void KeyviaDIWidget::setupDataWidget()
{
    setupDIDataWidget();
    startFlush();
}

void KeyviaDIWidget::setupDIWidget()
{
    QVBoxLayout *DI1VLayout = new QVBoxLayout(this);
    DI1VLayout->setContentsMargins(0,0,0,0);
    DIWidget->setLayout(DI1VLayout);
    DITable =  new KeyviaTableWidget(this);
    DI1VLayout->addWidget(DITable);


    wDIRowCount = moduleobject->KF130_BIList.length();
    wDIColCount = 3;

    DITable->setColumnCount(wDIColCount);
    DITable->setRowCount(wDIRowCount);

    DITable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.") << tr("Status")<< tr("Name");
    DITable->setHorizontalHeaderLabels(headers);

    //BOTable->setItem(0,0,new QTableWidgetItem(QString(tr("1"))));
    DITable->setSelectionBehavior ( QAbstractItemView::SelectRows); //设置选择行为，以行为单位
    DITable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行

    DITable->horizontalHeader()->setStretchLastSection(true);
    DITable->verticalScrollBar()->setStyleSheet(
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
    DITable->horizontalHeader()->setStyleSheet(stylesheet);
    DITable->verticalHeader()->setStyleSheet(stylesheet);

    DITable->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    DITable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    //设置列宽

    DITable->setColumnWidth(0,50);
    DITable->setColumnWidth(1,60);
    DITable->setColumnWidth(2,320);
}
void KeyviaDIWidget::setupDIDataWidget()
{
    //初始化数据
    T130_BIPara tcDisp;
    QList<T130_BIPara> *list = &(moduleobject->KF130_BIList);
    QListIterator<T130_BIPara> i(*list);

    int n = 0;
    QTableWidgetItem *item;
    //QPushButton *pBtn;
    while(i.hasNext())
    {
        tcDisp = i.next();

        QString str;
        str = QString::number(n+1);
        KeyviaLabel *name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        DITable->setCellWidget(n, 0, name);
        connect(name,SIGNAL(clicked()),DITable,SLOT(myselectRow()));

//        if (g_dbTranslator.m_bIsDBTransOk == true)
//        {
//            str = loadQStringDateFromGBK(g_dbTranslator.GetBITr(n));
//        }
//        else
//        {
//            str = loadQStringDateFromGBK(moduleobject->BIDispList.at(n).strCHName);
//        }
        QByteArray arry;
        arry.append(moduleobject->KF130_BIList.at(n).strCHName,32);
        str = loadQStringDateFromGBK(arry);
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        DITable->setCellWidget(n, 2, name);
        connect(name,SIGNAL(clicked()),DITable,SLOT(myselectRow()));



        str = "";
        name = new KeyviaLabel(this);
        name->setStyleSheet("background:transparent;border-width:0;border-style:outset");
        name->setText(str);
        DITable->setCellWidget(n, 1, name);
        connect(name,SIGNAL(clicked()),DITable,SLOT(myselectRow()));

        n++;
    }
}

void KeyviaDIWidget::getDI()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETBI;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wDIRowCount);
    message.data[3] = HIBYTE(wDIRowCount);
    emit sendDIMessage(message);
}
void KeyviaDIWidget::timeDone()
{
    getDI();
}
void KeyviaDIWidget::receiveDIMessage(TRXMessage message)
{
    if(false == m_bStartFlush)
        return;
    if(pTimer->isActive())
    {
        pTimer->stop();
    }
    if(message.id == ID_GETBI)
    {

        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wDIRowCount) || (0x20 == (data[10]&0x20)))
        {
            return;
        }

        BYTE  bValue;
        for(int i= 0; i < wCount; i++)
        {
            bValue = data[i+17];

            //状态
            if(0x01 == ((bValue>>7)&0x01))
            {
                ((KeyviaLabel *)(DITable->cellWidget(i,1)))->setText(tr("1"));
            }
            else
            {
                ((KeyviaLabel *)(DITable->cellWidget(i,1)))->setText(tr("0"));
            }
        }
    }

    if(!pTimer->isActive())
    {
        pTimer->start(1000);
    }

}
void KeyviaDIWidget::startFlush()
{
    m_bStartFlush = true;
    if(!pTimer->isActive())
    {
        pTimer->start(1000);
    }
}
void KeyviaDIWidget::stopFlush()
{
    m_bStartFlush = false;
    if(pTimer->isActive())
    {
        pTimer->stop();
    }
}
