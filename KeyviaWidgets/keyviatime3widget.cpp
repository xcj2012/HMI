#include "keyviatime3widget.h"

KeyviaTime3Widget::KeyviaTime3Widget(QWidget *parent) :
    QWidget(parent)
{
    pBtnSavedClicked=false;
    bShowTime=true;
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    setupWidget();
}

KeyviaTime3Widget::~KeyviaTime3Widget()
{
    bShowTime=false;
}

void  KeyviaTime3Widget::setupWidget()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    setLayout(mainLayout);
    setContentsMargins(0,0,0,0);
    mainLayout->setContentsMargins(0,0,0,0);
    timedateWidget = new QWidget(this);
    mainLayout->addWidget(timedateWidget);
    setupTimeWidget();

    QTimer::singleShot(100,this,SLOT(setupDataWidget()));
}
void  KeyviaTime3Widget::setupDataWidget()
{
    bGetTime = false; //
    setuTimeDataWidget();

    QTimer::singleShot(100,this,SLOT(getClockTime()));
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;
}

void  KeyviaTime3Widget::setupTimeWidget()
{
    QPalette paWhite;
    QPalette paMain(this->palette());
    if(iColorStyle==1)
    {
        paWhite.setColor(QPalette::WindowText,Qt::black);
        paMain.setColor(QPalette::Background,Qt::white);
    }
    else
    {
        paWhite.setColor(QPalette::WindowText,Qt::white);
#ifdef Q_OS_LINUX
        paMain.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_B_2));

#else
        paMain.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_B_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_R_2));

#endif

    }
    timedateWidget->setAutoFillBackground(true);
    timedateWidget->setPalette(paMain);
    QVBoxLayout *timedateVLayout = new QVBoxLayout();
    timedateVLayout->setContentsMargins(0,0,0,0);
    timedateWidget->setLayout(timedateVLayout);

    QHBoxLayout *timeSetInfoHBox = new QHBoxLayout();
    QLabel      *timeSetLabel = new QLabel(this);
    timeSetLabel->setPalette(paWhite);
    timeSetLabel->setText(tr("Set Time:"));

    timeSetInfoHBox->addSpacing(50);
    timeSetInfoHBox->addWidget(timeSetLabel);
    timeSetInfoHBox->addStretch();
    timeSetLabel->setVisible(false);

    QHBoxLayout *dateHBox = new QHBoxLayout();

    QLabel *yearLabel = new QLabel(this);
    QLabel *monthLabel = new QLabel(this);
    QLabel *dayLabel = new QLabel(this);
    yearCom = new QComboBox(this->parentWidget());
    yearCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                           "QScrollBar:vertical {"
                           "margin: 0px 0px 0px 0px;"
                           "width: 40px;"
                           "}");
    monthCom = new QComboBox(this->parentWidget());
    monthCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                            "QScrollBar:vertical {"
                            "margin: 0px 0px 0px 0px;"
                            "width: 40px;"
                            "}");
    dayCom = new QComboBox(this->parentWidget());
    dayCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                          "QScrollBar:vertical {"
                          "margin: 0px 0px 0px 0px;"
                          "width: 40px;"
                          "}");
    yearLabel->setText(tr("Year")+":");
    monthLabel->setText(tr("Month")+":");
    dayLabel->setText(tr("Day")+":");

    yearLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
    monthLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
    dayLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

    yearLabel->setPalette(paWhite);
    monthLabel->setPalette(paWhite);
    dayLabel->setPalette(paWhite);

    yearLabel->setFixedWidth(45);
    monthLabel->setFixedWidth(45);
    dayLabel->setFixedWidth(45);
    yearCom->setFixedWidth(100);
    monthCom->setFixedWidth(82);
    dayCom->setFixedWidth(82);


    dateHBox->setSpacing(2);
    dateHBox->addSpacing(30);
    dateHBox->addStretch();
    dateHBox->addWidget(yearLabel);
    dateHBox->addWidget(yearCom);
    dateHBox->addStretch();
    dateHBox->addWidget(monthLabel);
    dateHBox->addWidget(monthCom);
    dateHBox->addStretch();
    dateHBox->addWidget(dayLabel);
    dateHBox->addWidget(dayCom);
    dateHBox->addStretch();
    dateHBox->addSpacing(30);

    QHBoxLayout *time2HBox = new QHBoxLayout();

    QLabel *hourLabel = new QLabel(this);
    QLabel *MinuteLabel = new QLabel(this);
    QLabel *SecondLabel = new QLabel(this);
    hourCom = new QComboBox(this->parentWidget());
    hourCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                           "QScrollBar:vertical {"
                           "margin: 0px 0px 0px 0px;"
                           "width: 40px;"
                           "}");
    MinuteCom = new QComboBox(this->parentWidget());
    MinuteCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                             "QScrollBar:vertical {"
                             "margin: 0px 0px 0px 0px;"
                             "width: 40px;"
                             "}");
    SecondCom = new QComboBox(this->parentWidget());
    SecondCom->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                             "QScrollBar:vertical {"
                             "margin: 0px 0px 0px 0px;"
                             "width: 40px;"
                             "}");
    hourLabel->setText(tr("Hour")+":");
    MinuteLabel->setText(tr("Min.")+":");
    SecondLabel->setText(tr("Sec.")+":");

    hourLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
    MinuteLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
    SecondLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);


    hourLabel->setPalette(paWhite);
    MinuteLabel->setPalette(paWhite);
    SecondLabel->setPalette(paWhite);

    hourLabel->setFixedWidth(45);
    MinuteLabel->setFixedWidth(45);
    SecondLabel->setFixedWidth(45);
    hourCom->setFixedWidth(100);
    MinuteCom->setFixedWidth(82);
    SecondCom->setFixedWidth(82);


    time2HBox->setSpacing(2);
    time2HBox->addSpacing(30);
    time2HBox->addStretch();
    time2HBox->addWidget(hourLabel);
    time2HBox->addWidget(hourCom);
    time2HBox->addStretch();
    time2HBox->addWidget(MinuteLabel);
    time2HBox->addWidget(MinuteCom);
    time2HBox->addStretch();
    time2HBox->addWidget(SecondLabel);
    time2HBox->addWidget(SecondCom);
    time2HBox->addStretch();
    time2HBox->addSpacing(30);

    QHBoxLayout *setTimeZoneHBox = new QHBoxLayout();
    QLabel *setTimeZoneLabel = new QLabel(this);
    setTimeZoneLabel->setPalette(paWhite);
    setTimeZoneLabel->setText(tr("Set Time Zone:"));
    setTimeZoneCombobox = new QComboBox(this->parentWidget());
    setTimeZoneCombobox->setFixedWidth(150);

    setTimeZoneHBox->addSpacing(50);
    setTimeZoneHBox->addWidget(setTimeZoneLabel);
    setTimeZoneHBox->addStretch();
    setTimeZoneHBox->addWidget(setTimeZoneCombobox);
    setTimeZoneHBox->addSpacing(50);

    QHBoxLayout *setTimeHBox = new QHBoxLayout();
    QLabel *setTimeLabel = new QLabel(this);
    setTimeLabel->setPalette(paWhite);
    setTimeLabel->setText(tr("Set Time:"));
    QTimeEdit   *timeEdit = new QTimeEdit(this);
    timeEdit->setFixedWidth(150);
    timeEdit->installEventFilter(this->parent()->parent());
    setTimeHBox->addSpacing(50);
    setTimeHBox->addWidget(setTimeLabel);
    setTimeHBox->addStretch();
    setTimeHBox->addWidget(timeEdit);
    setTimeHBox->addSpacing(50);

    setTimeLabel->setVisible(false);
    timeEdit->setVisible(false);

    QHBoxLayout *summerTimeHBox = new QHBoxLayout();
    QLabel *summerTimeLabel = new QLabel(this);
    summerTimeLabel->setPalette(paWhite);
    summerTimeLabel->setText(tr("Automatic Active Summer Time:"));
    summerTimeLabel->setAlignment(Qt::AlignVCenter);
    summerTimeEnable = new QCheckBox(this);
    QString checked;
    QString unchecked;
    if(iColorStyle==1)
    {
        checked = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/QtFrame/clickBox4_checked.png");
        unchecked = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/QtFrame/clickBox4_unchecked.png");
    }
    else
    {
        checked = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("/QtFrame/clickBox4_checked.png");
        unchecked = QDir::currentPath() + PNG_RELATIVE_PATH_2 +QString("/QtFrame/clickBox4_unchecked.png");
    }
    QString clickStyle;
    if(iColorStyle==1)
    {
    clickStyle = QString("QCheckBox::indicator {width: 40px; height: 40px; } ")
            + "QCheckBox{ background:transparent} "
            + "QCheckBox::indicator:checked{border-image:url("+checked+")} "
            + "QCheckBox::indicator:unchecked{border-image:url("+unchecked+")} ";
    }
    else
    {
      clickStyle = QString("QCheckBox::indicator {width: 40px; height: 40px; } ")
                + "QCheckBox{ background:transparent} "
                + "QCheckBox::indicator:checked{border-image:url("+checked+")} "
                + "QCheckBox::indicator:unchecked{border-image:url("+unchecked+")} "
                + "QCheckBox{background-color: rgb(255, 255, 255);}";

    }

    summerTimeEnable->setStyleSheet(clickStyle);
    summerTimeEnable->setPalette(paWhite);
    summerTimeEnable->setAutoFillBackground(false);
    summerTimeEnable->setText("");
    summerTimeEnable->setFixedSize(40,40);
    summerTimeHBox->addSpacing(50);
    summerTimeHBox->addWidget(summerTimeLabel);
    summerTimeHBox->addStretch();
    summerTimeHBox->addWidget(summerTimeEnable);
    summerTimeHBox->addStretch();
    summerTimeHBox->addSpacing(50);



    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBbtnSave  = new QPushButton(this);
#ifdef Q_OS_LINUX
      pBbtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
     pBbtnSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pBbtnSave->setText(tr("SAVE"));
    pBbtnSave->setFixedHeight(40);
    pBbtnSave->setVisible(true);

    pPbtnHBox->setSpacing(50);
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBbtnSave);
    pPbtnHBox->addStretch();


    timedateVLayout->setSpacing(30);
    timedateVLayout->addLayout(dateHBox);
    timedateVLayout->addLayout(time2HBox);
    timedateVLayout->addLayout(setTimeZoneHBox);
    timedateVLayout->addLayout(summerTimeHBox);
    timedateVLayout->addLayout(pPbtnHBox);

}
void  KeyviaTime3Widget::setuTimeDataWidget()
{

    QPixmap imap(1,40);
    imap.fill(Qt::transparent);
    QIcon icon(imap);
    //年月日时分秒
    for(int i = 2000;i <= 2099; i++)
    {
        yearCom->addItem(icon,QString::number(i));
    }
    for(int i = 1;i <= 12; i++)
    {
        monthCom->addItem(icon,QString::number(i));
    }
    for(int i = 1;i <= 31; i++)
    {
        dayCom->addItem(icon,QString::number(i));
    }

    for(int i = 0;i <= 23; i++)
    {
        hourCom->addItem(icon,QString::number(i));
    }
    for(int i = 0;i <= 59; i++)
    {
        MinuteCom->addItem(icon,QString::number(i));
    }
    for(int i = 0;i <= 59; i++)
    {
        SecondCom->addItem(icon,QString::number(i));
    }

    yearCom->setIconSize(QSize(1,40));
    monthCom->setIconSize(QSize(1,40));
    dayCom->setIconSize(QSize(1,40));
    hourCom->setIconSize(QSize(1,40));
    MinuteCom->setIconSize(QSize(1,40));
    SecondCom->setIconSize(QSize(1,40));
    yearCom->setFixedHeight(35);
    monthCom->setFixedHeight(35);
    dayCom->setFixedHeight(35);
    hourCom->setFixedHeight(35);
    MinuteCom->setFixedHeight(35);
    SecondCom->setFixedHeight(35);


    mapTimeZone.clear();
    mapTimeZone.insert(0,QString("UTC-12"));
    mapTimeZone.insert(1,QString("UTC-11"));
    mapTimeZone.insert(2,QString("UTC-10"));
    mapTimeZone.insert(3,QString("UTC-9"));
    mapTimeZone.insert(4,QString("UTC-8"));
    mapTimeZone.insert(5,QString("UTC-7"));
    mapTimeZone.insert(6,QString("UTC-6"));
    mapTimeZone.insert(7,QString("UTC-5"));
    mapTimeZone.insert(8,QString("UTC-4"));
    mapTimeZone.insert(9,QString("UTC-3"));
    mapTimeZone.insert(10,QString("UTC-2"));
    mapTimeZone.insert(11,QString("UTC-1"));

    mapTimeZone.insert(12,QString("UTC"));
    mapTimeZone.insert(13,QString("UTC+1"));
    mapTimeZone.insert(14,QString("UTC+2"));
    mapTimeZone.insert(15,QString("UTC+3"));
    mapTimeZone.insert(16,QString("UTC+4"));
    mapTimeZone.insert(17,QString("UTC+5"));
    mapTimeZone.insert(18,QString("UTC+6"));
    mapTimeZone.insert(19,QString("UTC+7"));
    mapTimeZone.insert(20,QString("UTC+8"));
    mapTimeZone.insert(21,QString("UTC+9"));
    mapTimeZone.insert(22,QString("UTC+10"));
    mapTimeZone.insert(23,QString("UTC+11"));
    mapTimeZone.insert(24,QString("UTC+12"));



    setTimeZoneCombobox->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");

    setTimeZoneCombobox->setIconSize(QSize(1,50));
    setTimeZoneCombobox->setFixedHeight(35);
    QMap<BYTE,QString>::iterator i;
    for ( i = mapTimeZone.begin(); i != mapTimeZone.end(); ++i )
    {
        setTimeZoneCombobox->addItem(icon,i.value());
    }

    bUseSummerTime_TimeData =false;

    setTimeZoneCombobox->setCurrentIndex(timeZone);
    setTimeZoneCombobox->setCurrentText("UTC");
    summerTimeEnable->setChecked(bUseSummerTime_TimeData);
    pBbtnSave->setEnabled(false);

    connect(pBbtnSave,SIGNAL(clicked(bool)),this,SLOT(on_pBtnSave_clicked()));
}
void  KeyviaTime3Widget::getClockTime()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCLOCK;
    bGetTime = false;
    //发送获取时钟参数的消息
    emit sendGetTimeMessage(message);

}
void  KeyviaTime3Widget::getABSClockTime()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETABSCLOCK;
    //发送获取时钟参数的消息
    emit sendGetTimeMessage(message);
}
/*接收到时间信息*/
void  KeyviaTime3Widget::receiveCurrentTime(QDateTime time)
{
  (void)time;
}
void  KeyviaTime3Widget::receiveMessage(TRXMessage message)
{
    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    if(message.id == ID_GETCLOCK)
    {
        if(bGetTime)
            return;

        quint64 allTime;
        QByteArray data = message.data;
        QDateTime datetime;
        if ( (0x20 == (data[10]&0x20)))
        {
            return;
        }
        WORD   highTime = MAKEWORD(data[17],data[18]);
        DWORD  lowTime = MAKEDWORD(MAKEWORD(data[13],data[14]),MAKEWORD(data[15],data[16]));
        BYTE   bZoneSummer = data[19];
        bool  ok=false;

        allTime = highTime;
        allTime <<= 32;
        allTime += lowTime;


        quint64 cutoff=abs(allTime-allTimeBeSet);
        if(cutoff>1000)
            ok=true;
#ifdef Q_OS_WIN
        datetime.setMSecsSinceEpoch(allTime-1000*QDateTime::currentDateTime().offsetFromUtc());
#else
        datetime.setMSecsSinceEpoch(allTime);
#endif


        yearCom->setCurrentText(QString::number(datetime.date().year()));
        monthCom->setCurrentText(QString::number(datetime.date().month()));
        dayCom->setCurrentText(QString::number(datetime.date().day()));

        hourCom->setCurrentText(QString::number(datetime.time().hour()));
        MinuteCom->setCurrentText(QString::number(datetime.time().minute()));
        SecondCom->setCurrentText(QString::number(datetime.time().second()));

        BZone = bZoneSummer & 0x3F;//时区

        if(((bZoneSummer & 0x3F)|(bZoneSummer & 0x80))!=timeZoneBeSet)
            ok=true;

        if((bZoneSummer >> 6 &1) == 1)//是否对时
            bDisableSetTime=true;
        else if((bZoneSummer >> 6 &1) == 0)
            bDisableSetTime=false;

        if(bDisableSetTime)
        {
            yearCom->setDisabled(true);
            monthCom->setDisabled(true);
            dayCom->setDisabled(true);
            hourCom->setDisabled(true);
            MinuteCom->setDisabled(true);
            SecondCom->setDisabled(true);

            ok=false;

            if(((bZoneSummer & 0x3F)|(bZoneSummer & 0x80))!=timeZoneBeSet)
                ok=true;
        }

        if((bZoneSummer >> 7 &1) == 1)//夏令时
            bUseSummerTime_TimeData = true;
        else if((bZoneSummer >> 7 &1) == 0)
            bUseSummerTime_TimeData = false;

        setTimeZoneCombobox->setCurrentText(mapTimeZone.value(BZone));

        summerTimeEnable->setChecked(bUseSummerTime_TimeData);


        pBbtnSave->setEnabled(true);
        bGetTime = true;

        if(pBtnSavedClicked)
        {
            if (ok)
            {
                NoteBox(tr(""),tr("Save failed."),this,QMessageBox::Information);
            }
            else
            {
                NoteBox(tr(""),tr("Save successfully."),this,QMessageBox::Information);
            }

            pBtnSavedClicked=false;
        }

    }
    else if(message.id == ID_SETCLOCK)
    {

        qDebug()<<"ID_SETCLOCK";

        QByteArray data = message.data;
        if ( (0x20 == (data[10]&0x20)))
        {
            NoteBox(tr(""),tr("Save failed."),this,QMessageBox::Information);
            return;
        }

        NoteBox(tr(""),tr("Save successfully."),this,QMessageBox::Information);

    }

}
void  KeyviaTime3Widget::on_pBtnSave_clicked()
{
    if((QPushButton *)(this->focusWidget()) != this->pBbtnSave)
        return;

    quint64   allTime;
    QDateTime datetime;
    QDate     datetmp;
    QTime     timetmp;


    BYTE    timeZonetmp;

    QByteArray log;


    datetmp.setDate(yearCom->currentText().toInt(),monthCom->currentText().toInt(),dayCom->currentText().toInt());
    timetmp.setHMS(hourCom->currentText().toInt(),MinuteCom->currentText().toInt(),SecondCom->currentText().toInt());
    datetime.setDate(datetmp);
    datetime.setTime(timetmp);

    if(!bDisableSetTime)
    {

        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+85,0,QString(yearCom->currentText()+"-"+monthCom->currentText()+"-"+dayCom->currentText()+" "+hourCom->currentText()+":"+MinuteCom->currentText()+":"+SecondCom->currentText()).toUtf8(),0));
    }

#ifdef Q_OS_WIN
    allTime = datetime.toMSecsSinceEpoch()+1000*QDateTime::currentDateTime().offsetFromUtc();
#else
    allTime = datetime.toMSecsSinceEpoch();
#endif


    allTimeBeSet=allTime;

    timeZonetmp = mapTimeZone.key(setTimeZoneCombobox->currentText());

    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,0,QString(setTimeZoneCombobox->currentText()).toUtf8(),0));

    if(summerTimeEnable->isChecked())
    {
        if(!((timeZonetmp==14)||(timeZonetmp==13)))
        {
            QMessageBox message;
            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
            QString messagestr=tr("The current time zone does not support summer time,Time will not be changed,and \"Save failed\".");
            message.setText(messagestr);
            message.setIcon(QMessageBox::Warning);
            message.removeButton(message.button(QMessageBox::Cancel));
            message.removeButton(message.button(QMessageBox::Ok));
            message.addButton(QMessageBox::Cancel);
            message.addButton(QMessageBox::Ok);
            message.setButtonText(QMessageBox::Cancel,tr("Cancel"));
            message.setButtonText(QMessageBox::Ok,tr("continue"));

            if(message.exec() == QMessageBox::Cancel)
            {
                return;
            }

            return;


        }

        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+86,0,"Yes",0));


        timeZonetmp |= (0x1 <<7);
    }
    else
    {
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+86,0,"No",0));
    }

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdvancedUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();


    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCLOCK;

    message.data[0] = (BYTE)(allTime&0xFF);
    message.data[1] = (BYTE)(allTime>>8&0xFF);
    message.data[2] = (BYTE)(allTime>>16&0xFF);
    message.data[3] = (BYTE)(allTime>>24&0xFF);
    message.data[4] = (BYTE)(allTime>>32&0xFF);
    message.data[5] = (BYTE)(allTime>>40&0xFF);
    message.data[6] = timeZonetmp;

    timeZoneBeSet=    (timeZonetmp & 0x3F)|(timeZonetmp & 0x80);

    sendSetTimeMessage(message);

    pBtnSavedClicked=true;

    QTimer::singleShot(100,this,SLOT(getClockTime()));


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+85,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


}
void  KeyviaTime3Widget::on_pTimeZoneComboBox_clicked()
{
    if(summerTimeEnable->isChecked())
        summerTimeEnable->setCheckState(Qt::Unchecked);
    else
        summerTimeEnable->setCheckState(Qt::Checked);
}
bool KeyviaTime3Widget::event(QEvent *e)
{
    if(  e->type() == QEvent::KeyPress)
    {
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
        switch(ke->key())
        {
        case Qt::Key_ChannelUp:
            break;
        case Qt::Key_ChannelDown:
            break;
        case Qt::Key_Tab://数字键盘的Tab键
            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
            if((QCheckBox * )focusWidget() == summerTimeEnable)
                on_pTimeZoneComboBox_clicked();
            return true;
            break;
        case Qt::Key_Left:

            break;
        case Qt::Key_Right:

            break;
        case Qt::Key_Up:

            break;
        case Qt::Key_Down:

            break;
        case Qt::Key_Stop:

            break;
        case Qt::Key_Open:
            break;
        case Qt::Key_Backspace:


            break;

        default:
            break;
        }
    }
    else if(e->type() == QEvent::KeyRelease)
    {
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
        switch(ke->key())
        {
        case Qt::Key_ChannelUp:
            break;
        case Qt::Key_ChannelDown:
            break;
        case Qt::Key_Tab://数字键盘的Tab键

            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
            return true;
            break;
        case Qt::Key_Left:

            break;
        case Qt::Key_Right:

            break;
        case Qt::Key_Up:

            break;
        case Qt::Key_Down:

            break;
        case Qt::Key_Stop:


            break;
        case Qt::Key_Open:
            //Never do here
            break;

        default:
            break;
        }
    }

    return QWidget::event(e);
}
