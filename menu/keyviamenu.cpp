#include "keyviamenu.h"
#include "ui_keyviamenu.h"

KeyviaMenu::KeyviaMenu(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::KeyviaMenu)
{
    ui->setupUi(this);

    QPalette pal_back(this->palette());
    pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B));
    this->setPalette(pal_back);
    this->setAutoFillBackground(true);

    //设定标头
    this->ui->TitleWidget->setAutoFillBackground(true);
    this->ui->TitleNameLabel->setText(tr("MENU"));
    //设定背景色
    QPalette pal_title(this->palette());
    pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_R,TITLE_BACK_COLOR_G,TITLE_BACK_COLOR_B));
    this->ui->TitleWidget->setPalette(pal_title);

    //设置字号
    QFont ft;
    ft.setPointSize(TITLE_NAME_FT_SIZE);
    //设置字体颜色
    QPalette pa;
    pa.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R,TITLE_NAME_COLOR_G,TITLE_NAME_COLOR_B)/*Qt::white*/);
    this->ui->TitleNameLabel->setFont(ft);
    this->ui->TitleNameLabel->setPalette(pa);

    //设置字号
    //QFont ft;
    ft.setPointSize(TITLE_TIME_FT_SIZE);
    //设置字体颜色
    pa.setColor(QPalette::WindowText,QColor(TITLE_TIME_COLOR_R,TITLE_TIME_COLOR_G,TITLE_TIME_COLOR_B)/*Qt::white*/);
    this->ui->TitleTimeLabel->setFont(ft);
    this->ui->TitleTimeLabel->setPalette(pa);
    connect( ((MainWindow *)(pKeyviaMainWindow))->pKeyviaHmiTime,SIGNAL(currentTimeString(QString)),
             this,SLOT(setTitleTime(QString)));

    //this->ui->TitleTimeLabel->setText("20180908-12:15:39");



    //设置所有按钮的字体
    ft.setPointSize(BUTTON_NAME_FT_SIZE);
    pa.setColor(QPalette::WindowText,BUTTON_NAME_COLOR);

    initItemDate();
    QString pathOn;
    QString pathLeave;
    QString pathNoraml;
    for(int i = 0 ; i < 16 ;i ++)
    {
        //设置按钮
        if(iColorStyle==1)
        {
            pathOn =  QDir::currentPath() + PNG_RELATIVE_PATH +btnsInfo[i].onImagePath;
            pathLeave =  QDir::currentPath() + PNG_RELATIVE_PATH + btnsInfo[i].leaveImagePath;
            pathNoraml =  QDir::currentPath() + PNG_RELATIVE_PATH + btnsInfo[i].normalImagePath;
        }
        else
        {
            pathOn =  QDir::currentPath() + PNG_RELATIVE_PATH_2 +btnsInfo[i].onImagePath;
            pathLeave =  QDir::currentPath() + PNG_RELATIVE_PATH_2 + btnsInfo[i].leaveImagePath;
            pathNoraml =  QDir::currentPath() + PNG_RELATIVE_PATH_2 + btnsInfo[i].normalImagePath;
        }

        btnsInfo[i].pLabel->setFont(ft);
        btnsInfo[i].pLabel->setPalette(pa);
        btnsInfo[i].pLabel->setText(btnsInfo[i].Name);
        btnsInfo[i].pButton->setIconSize(QSize(100,100));
        btnsInfo[i].pButton->setStyleSheet("border:none");

        btnsInfo[i].pButton->setOnImage(&pathOn);
        btnsInfo[i].pButton->setLeaveImage(&pathLeave);
        btnsInfo[i].pButton->setNoramlImage(&pathNoraml);
        connect(btnsInfo[i].pButton,SIGNAL(clicked(bool)),this,SLOT(selectItem()));
        //QString l = "1showMeasurmentDialog()";
        //std::string slot_string = l.toStdString();
        // const char* slot = slot_string.c_str();
        connect(btnsInfo[i].pButton,SIGNAL(clicked(bool)),pKeyviaMainWindow,btnsInfo[i].connectSlot.toStdString().c_str());
        //connect(btnsInfo[i].pButton,SIGNAL(clicked(bool)),this,SLOT(showMeasurmentDialog()));


        //std::string slot_string = connectdata->slot.toStdString();
        //slot = slot_string.c_str();
        //showMeasurmentDialog()

    }
    //设置按钮1
/*    this->ui->MenuitemLabel1->setFont(ft);
    this->ui->MenuitemLabel1->setPalette(pa);
    this->ui->MenuitemLabel1->setText(tr("Measurement"));
    this->ui->MenuitempBtn1->setIconSize(QSize(100,100));
    this->ui->MenuitempBtn1->setStyleSheet("border:none");
    pa.setColor(QPalette::WindowText,Qt::white);
    this->ui->MenuitemLabel1->setPalette(pa);
    QString pathOn =  QDir::currentPath() + PNG_RELATIVE_PATH + "AIDown.png";
    this->ui->MenuitempBtn1->setOnImage(&pathOn);
    QString pathLeave =  QDir::currentPath() + PNG_RELATIVE_PATH + "AIUp.png";
    this->ui->MenuitempBtn1->setLeaveImage(&pathLeave);
    this->ui->MenuitempBtn1->setNoramlImage(&pathLeave);
*/

    //初始化温度label
    ft.setPointSize(BUTTON_T_FT_SIZE);
    pa.setColor(QPalette::WindowText,BUTTON_T_COLOR);
    this->ui->TemperatureLabel->setFont(ft);
    this->ui->TemperatureLabel->setPalette(pa);

    showTemperature("10");

    currentSelectBtn = 0;
    this->ui->TemperatureLabel->setVisible(false);
    //btnsInfo[currentSelectBtn].pButton->setFocus();
    selectItemEvent(currentSelectBtn);

//#ifdef Q_OS_LINUX
//    keys = new KeyviaKey();
//    connect(keys,SIGNAL(sentKeyEvent(input_event)),this,SLOT(receiveKeyEvent(input_event)));
//    QString keydevice = QString("/dev/input/event2");
//    if(true == keys->initDevice(keydevice))
//    {
//        keysThread = new QThread();

//        keys->moveToThread(keysThread);
//        keys->start();
//        //keysThread->run();
//        //keys->waitForKey();
//        //keysThread->start();
//    }
//#endif
}

KeyviaMenu::~KeyviaMenu()
{
    delete ui;
}
void  KeyviaMenu::initItemDate()
{
    btnsInfo[0].pButton = this->ui->MenuitempBtn1;
    btnsInfo[0].pLabel = this->ui->MenuitemLabel1;
    btnsInfo[0].Name = QString(tr("Measurement"));
    btnsInfo[0].leaveImagePath = QString("AIUp.png");
    btnsInfo[0].normalImagePath = QString("AIUp.png");
    btnsInfo[0].onImagePath = QString("AIDown.png");
    btnsInfo[0].connectSlot = QString("1showMeasurmentDialog()");


    btnsInfo[1].pButton = this->ui->MenuitempBtn2;
    btnsInfo[1].pLabel = this->ui->MenuitemLabel2;
    btnsInfo[1].Name = QString(tr("Digital Input"));
    btnsInfo[1].leaveImagePath = QString("BIUp.png");
    btnsInfo[1].normalImagePath = QString("BIUp.png");
    btnsInfo[1].onImagePath = QString("BIDown.png");
    btnsInfo[1].connectSlot = QString("1showDIDialog()");

    btnsInfo[2].pButton = this->ui->MenuitempBtn3;
    btnsInfo[2].pLabel = this->ui->MenuitemLabel3;
    btnsInfo[2].Name = QString(tr("Settings"));
    btnsInfo[2].leaveImagePath = QString("SettingUp.png");
    btnsInfo[2].normalImagePath = QString("SettingUp.png");
    btnsInfo[2].onImagePath = QString("SettingDown.png");
    btnsInfo[2].connectSlot = QString("1showSettingsDialog()");

    btnsInfo[3].pButton = this->ui->MenuitempBtn4;
    btnsInfo[3].pLabel = this->ui->MenuitemLabel4;
    btnsInfo[3].Name = QString(tr("Report&Events"));
    btnsInfo[3].leaveImagePath = QString("ReportUp.png");
    btnsInfo[3].normalImagePath = QString("ReportUp.png");
    btnsInfo[3].onImagePath = QString("ReportDown.png");
    btnsInfo[3].connectSlot = QString("1showReportDialog()");


    btnsInfo[4].pButton = this->ui->MenuitempBtn5;
    btnsInfo[4].pLabel = this->ui->MenuitemLabel5;
    btnsInfo[4].Name = QString(tr("Analog Input"));
    btnsInfo[4].leaveImagePath = QString("InputUp.png");
    btnsInfo[4].normalImagePath = QString("InputUp.png");
    btnsInfo[4].onImagePath = QString("InputDown.png");
    btnsInfo[4].connectSlot = QString("1showAIDialog()");

    btnsInfo[5].pButton = this->ui->MenuitempBtn6;
    btnsInfo[5].pLabel = this->ui->MenuitemLabel6;
    btnsInfo[5].Name = QString(tr("Analog OutPut"));
    btnsInfo[5].leaveImagePath = QString("OutUp.png");
    btnsInfo[5].normalImagePath = QString("OutUp.png");
    btnsInfo[5].onImagePath = QString("OutDown.png");
    btnsInfo[5].connectSlot = QString("1showAODialog()");

    btnsInfo[6].pButton = this->ui->MenuitempBtn7;
    btnsInfo[6].pLabel = this->ui->MenuitemLabel7;
    btnsInfo[6].Name = QString(tr("Configuration"));
    btnsInfo[6].leaveImagePath = QString("ParamUp.png");
    btnsInfo[6].normalImagePath = QString("ParamUp.png");
    btnsInfo[6].onImagePath = QString("ParamDown.png");
    btnsInfo[6].connectSlot = QString("1showConfigurationDialog()");

    btnsInfo[7].pButton = this->ui->MenuitempBtn8;
    btnsInfo[7].pLabel = this->ui->MenuitemLabel8;
    btnsInfo[7].Name = QString(tr("Communication"));
    btnsInfo[7].leaveImagePath = QString("ComUp.png");
    btnsInfo[7].normalImagePath = QString("ComUp.png");
    btnsInfo[7].onImagePath = QString("ComDown.png");
    btnsInfo[7].connectSlot = QString("1showCommunicationDialog()");

    btnsInfo[8].pButton = this->ui->MenuitempBtn9;
    btnsInfo[8].pLabel = this->ui->MenuitemLabel9;
    btnsInfo[8].Name = QString(tr("Test"));
    btnsInfo[8].leaveImagePath = QString("TestUp.png");
    btnsInfo[8].normalImagePath = QString("TestUp.png");
    btnsInfo[8].onImagePath = QString("TestDown.png");
    btnsInfo[8].connectSlot = QString("1showTestsDialog()");

    btnsInfo[9].pButton = this->ui->MenuitempBtn10;
    btnsInfo[9].pLabel = this->ui->MenuitemLabel10;
    btnsInfo[9].Name = QString(tr("Password"));
    btnsInfo[9].leaveImagePath = QString("PasswordUp.png");
    btnsInfo[9].normalImagePath = QString("PasswordUp.png");
    btnsInfo[9].onImagePath = QString("PasswordDown.png");
    btnsInfo[9].connectSlot = QString("1showPasswordDialog()");

    btnsInfo[10].pButton = this->ui->MenuitempBtn11;
    btnsInfo[10].pLabel = this->ui->MenuitemLabel11;
    btnsInfo[10].Name = QString(tr("Language"));
    btnsInfo[10].leaveImagePath = QString("LanUp.png");
    btnsInfo[10].normalImagePath = QString("LanUp.png");
    btnsInfo[10].onImagePath = QString("LanDown.png");
    btnsInfo[10].connectSlot = QString("1showLanguageDialog()");

    btnsInfo[11].pButton = this->ui->MenuitempBtn12;
    btnsInfo[11].pLabel = this->ui->MenuitemLabel12;
    btnsInfo[11].Name = QString(tr("Date&Time"));
    btnsInfo[11].leaveImagePath = QString("TimeUp.png");
    btnsInfo[11].normalImagePath = QString("TimeUp.png");
    btnsInfo[11].onImagePath = QString("TimeDown.png");
    btnsInfo[11].connectSlot = QString("1showTimeDialog()");

//    btnsInfo[12].pButton = this->ui->MenuitempBtn13;
//    btnsInfo[12].pLabel = this->ui->MenuitemLabel13;
//    btnsInfo[12].Name = QString(tr("Stater"));
//    btnsInfo[12].leaveImagePath = QString("StatueUp.png");
//    btnsInfo[12].normalImagePath = QString("StatueUp.png");
//    btnsInfo[12].onImagePath = QString("StatueDown.png");
//    btnsInfo[12].connectSlot = QString("1showRunningDialog()");

    btnsInfo[12].pButton = this->ui->MenuitempBtn13;
    btnsInfo[12].pLabel = this->ui->MenuitemLabel13;
    btnsInfo[12].Name = QString(tr("About"));
    btnsInfo[12].leaveImagePath = QString("StatueUp.png");
    btnsInfo[12].normalImagePath = QString("StatueUp.png");
    btnsInfo[12].onImagePath = QString("StatueDown.png");
    btnsInfo[12].connectSlot = QString("1showStatersDialog()");

    btnsInfo[13].pButton = this->ui->MenuitempBtn14;
    btnsInfo[13].pLabel = this->ui->MenuitemLabel14;
    btnsInfo[13].Name = QString(tr("Single line"));
    btnsInfo[13].leaveImagePath = QString("MainwiringUp.png");
    btnsInfo[13].normalImagePath = QString("MainwiringUp.png");
    btnsInfo[13].onImagePath = QString("MainwiringDown.png");
    btnsInfo[13].connectSlot = QString("1showMainWiringDialog()");

    btnsInfo[14].pButton = this->ui->MenuitempBtn15;
    btnsInfo[14].pLabel = this->ui->MenuitemLabel15;
    btnsInfo[14].Name = QString(tr("Update&Backup"));
    btnsInfo[14].leaveImagePath = QString("Report/HistoryUp.png");
    btnsInfo[14].normalImagePath = QString("Report/HistoryUp.png");
    btnsInfo[14].onImagePath = QString("Report/HistoryDown.png");
    btnsInfo[14].connectSlot = QString("1showUpdateDialog()");

//    btnsInfo[15].pButton = this->ui->MenuitempBtn16;
//    btnsInfo[15].pLabel = this->ui->MenuitemLabel16;
//    btnsInfo[15].Name = QString(tr("About"));
//    btnsInfo[15].leaveImagePath = QString("AboutUp.png");
//    btnsInfo[15].normalImagePath = QString("AboutUp.png");
//    btnsInfo[15].onImagePath = QString("AboutDown.png");
//    btnsInfo[15].connectSlot = QString("1showAboutDialog()");

    btnsInfo[15].pButton = this->ui->MenuitempBtn16;
    btnsInfo[15].pLabel = this->ui->MenuitemLabel16;
    btnsInfo[15].Name = QString(tr("Help"));
    btnsInfo[15].leaveImagePath = QString("AboutUp.png");
    btnsInfo[15].normalImagePath = QString("AboutUp.png");
    btnsInfo[15].onImagePath = QString("AboutDown.png");
    btnsInfo[15].connectSlot = QString("1showHelpDialog()");

}

void  KeyviaMenu::showTemperature(QString text)
{
    this->ui->TemperatureLabel->setText(tr("Temperature:")+text +"°C");
}
void  KeyviaMenu::keyPressEvent(QKeyEvent *event)
{

    (void)event;
 /*    switch (event->key())
     {
     case Qt::Key_Return://数字键盘的Enter键
     case Qt::Key_Enter://Enter键
            btnsInfo[currentSelectBtn].pButton->clicked();
        break;
     case Qt::Key_Left:
         //btnsInfo[currentSelectBtn].pButton->setFocusOut();
         KeyviaDebug()<< "Left";
        currentSelectBtn = (currentSelectBtn+16 -1 )%16;
        selectItemEvent(currentSelectBtn);
        break;
     case Qt::Key_Right:
         KeyviaDebug()<< "Key_Right";
         //btnsInfo[currentSelectBtn].pButton->setFocusOut();
        currentSelectBtn = (currentSelectBtn+16 +1 )%16;
        selectItemEvent(currentSelectBtn);
        break;
     case Qt::Key_Up:
         KeyviaDebug()<< "Key_Up";
         //btnsInfo[currentSelectBtn].pButton->setFocusOut();
        currentSelectBtn = (currentSelectBtn+16 -4 )%16;
        selectItemEvent(currentSelectBtn);
        break;
     case Qt::Key_Down:
         KeyviaDebug()<< "Key_Down";
         //btnsInfo[currentSelectBtn].pButton->setFocusOut();
        currentSelectBtn = (currentSelectBtn+16 +4 )%16;
        selectItemEvent(currentSelectBtn);
        break;

         default:
         break;
     }*/
}
void  KeyviaMenu::selectItem()
{
    //currentSelectButton = (KeyviaButton *)sender();
    for(int i = 0; i < 16 ; i++)
    {
        if((KeyviaButton *)sender() == btnsInfo[i].pButton)
        {
            currentSelectBtn = i;
            break;
        }
    }
    selectItemEvent(currentSelectBtn);
}
void  KeyviaMenu::selectItemEvent(int select)
{
    for(int i = 0; i < 16 ; i++)
    {
        if(i == select)
        {
            btnsInfo[i].pButton->setFocusIn();
            btnsInfo[i].pButton->setFocus();
        }
        else
        {
            btnsInfo[i].pButton->setFocusOut();
            //btnsInfo[i].pButton->n
        }
    }
}
void  KeyviaMenu::setTitleTime(QString time)
{
    this->ui->TitleTimeLabel->setText(time);
}
//#ifdef Q_OS_LINUX
void  KeyviaMenu::receiveKeyEvent(input_event ev)
{
//    switch (ev->value)
//    {
//    case 0://release
//        tempPa = &paWhite;
//        break;
//    case 1://press
//        tempPa = &paRed;
//        break;
//    case 2://hold
//        tempPa = &paBlue;
//        break;
//    default:
//        return;
//    }
    //捕获释放态
    if(ev.value != 0) return ;
    switch(ev.code)
    {
    case KEY_F1:

        break;
    case KEY_F2:

        break;
    case KEY_F3:

        break;
    case KEY_F4:

        break;
    case KEY_STOP:

        break;
    case KEY_OPEN:

        break;


    case KEY_CHANNELUP:

        break;
    case KEY_CHANNELDOWN:

        break;


    case KEY_LEFT:
        currentSelectBtn = (currentSelectBtn+16 -1 )%16;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_RIGHT:
        currentSelectBtn = (currentSelectBtn+16 +1 )%16;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_UP:
        currentSelectBtn = (currentSelectBtn+16 -4 )%16;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_DOWN:
        currentSelectBtn = (currentSelectBtn+16 +4 )%16;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_ENTER:
        btnsInfo[currentSelectBtn].pButton->clicked();
        break;

    case KEY_FRAMEBACK:

        break;
    case KEY_TAB:

        break;
    default:
        return;
    }
}
//#endif

