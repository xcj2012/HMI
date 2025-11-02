#include "keyviakeytest.h"
#include "ui_keyviakeytest.h"
#include "global/global.h"
KeyviaKeyTest::KeyviaKeyTest(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::KeyviaKeyTest)
{

    ui->setupUi(this);
    bKeysTest = false;
    this->ui->pBtn_start->setEnabled(true);
    this->ui->pBtn_stop->setEnabled(false);
#ifdef Q_OS_LINUX
    this->ui->pBtn_start->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    this->ui->pBtn_stop->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    this->ui->pBtn_start->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                        "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    this->ui->pBtn_stop->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                       "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
#endif
//2020 0223 del by du
//        if(iColorStyle==2)
//    {
//        QPalette paWhite;
//        paWhite.setColor(QPalette::WindowText,QColor(TITLE_NAME_COLOR_R_2,TITLE_NAME_COLOR_G_2,TITLE_NAME_COLOR_B_2));
//        this->ui->MY_KEY_F1->setPalette(paWhite);
//        this->ui->MY_KEY_F2->setPalette(paWhite);
//        this->ui->MY_KEY_F3->setPalette(paWhite);
//        this->ui->MY_KEY_F4->setPalette(paWhite);
//        this->ui->MY_KEY_I->setPalette(paWhite);
//        this->ui->MY_KEY_O->setPalette(paWhite);
//        this->ui->MY_KEY_ADD->setPalette(paWhite);
//        this->ui->MY_KEY_DEL->setPalette(paWhite);
//        this->ui->MY_KEY_RETURN->setPalette(paWhite);
//        this->ui->MY_KEY_TAB->setPalette(paWhite);
//        this->ui->MY_KEY_UP->setPalette(paWhite);
//        this->ui->MY_KEY_DOWN->setPalette(paWhite);
//        this->ui->MY_KEY_RIGHT->setPalette(paWhite);
//        this->ui->MY_KEY_LEFT->setPalette(paWhite);
//        this->ui->MY_KEY_ENTER->setPalette(paWhite);
//    }
//2020 0223 del by du

}

KeyviaKeyTest::~KeyviaKeyTest()
{
    bKeysTest = false;
    delete ui;
}
void  KeyviaKeyTest::receiveKeyEvent(input_event ev)
{
    //KeyviaDebug() << "ev->code"<<QString::number(ev->code);
    //KeyviaDebug() << "ev->value"<<QString::number(ev->value);


    QLabel *tempLabel = NULL;
//    QPalette *tempPa = NULL;
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    QPalette paBlue;
    paBlue.setColor(QPalette::WindowText,Qt::blue);
    QPalette paRed;
    paRed.setColor(QPalette::WindowText,Qt::red);



    switch(ev.code)
    {

//    KeyviaDebug() << "ev.type:"<<QString::number(ev.type)
//                   << " ev->code"<<QString::number(ev.code)
//                   << "ev->value"<<QString::number(ev.value);

    case KEY_F1:
        tempLabel = (this->ui->MY_KEY_F1);
        break;
    case KEY_F2:
        tempLabel = (this->ui->MY_KEY_F2);
        break;
    case KEY_F3:
        tempLabel = (this->ui->MY_KEY_F3);
        break;
    case KEY_F4:
        tempLabel = (this->ui->MY_KEY_F4);
        break;
    case KEY_STOP:
        tempLabel = (this->ui->MY_KEY_I);
        break;
    case KEY_OPEN:
        tempLabel = (this->ui->MY_KEY_O);
        break;
    case KEY_CHANNELUP:
        tempLabel = (this->ui->MY_KEY_ADD);
        break;
    case KEY_CHANNELDOWN:
        tempLabel = (this->ui->MY_KEY_DEL);
        break;
    case KEY_LEFT:
        tempLabel = (this->ui->MY_KEY_LEFT);
        break;
    case KEY_RIGHT:
        tempLabel = (this->ui->MY_KEY_RIGHT);
        break;
    case KEY_UP:
        tempLabel = (this->ui->MY_KEY_UP);
        break;
    case KEY_DOWN:
        tempLabel = (this->ui->MY_KEY_DOWN);
        break;
    case KEY_ENTER:
        tempLabel = (this->ui->MY_KEY_ENTER);
        break;

    case KEY_FRAMEBACK:
        tempLabel = (this->ui->MY_KEY_RETURN);
        break;
    case KEY_TAB:
        tempLabel = (this->ui->MY_KEY_TAB);
        break;
    default:
        return;

    }
    switch (ev.value)
    {
    case 0://release
        tempLabel->setPalette(paWhite);
//        tempPa = &paWhite;
        break;
    case 1://press
        tempLabel->setPalette(paRed);
//        tempPa = &paRed;
        break;
    case 2://hold
        tempLabel->setPalette(paBlue);
//        tempPa = &paBlue;
        break;
    default:
        return;
    }
//    tempLabel->setPalette(*tempPa);

}

void  KeyviaKeyTest::on_pBtn_start_clicked()
{
    bKeysTest = true;
    this->ui->pBtn_start->setEnabled(false);
    this->ui->pBtn_stop->setEnabled(true);
    emit startTest();
}

void  KeyviaKeyTest::on_pBtn_stop_clicked()
{
    bKeysTest = false;
    this->ui->pBtn_start->setEnabled(true);
    this->ui->pBtn_stop->setEnabled(false);

    //2020 0223 add by du
    QPalette paBlack;
    paBlack.setColor(QPalette::WindowText,QColor(0,0,0));
    this->ui->MY_KEY_F1->setPalette(paBlack);
    this->ui->MY_KEY_F2->setPalette(paBlack);
    this->ui->MY_KEY_F3->setPalette(paBlack);
    this->ui->MY_KEY_F4->setPalette(paBlack);
    this->ui->MY_KEY_I->setPalette(paBlack);
    this->ui->MY_KEY_O->setPalette(paBlack);
    this->ui->MY_KEY_ADD->setPalette(paBlack);
    this->ui->MY_KEY_DEL->setPalette(paBlack);
    this->ui->MY_KEY_RETURN->setPalette(paBlack);
    this->ui->MY_KEY_TAB->setPalette(paBlack);
    this->ui->MY_KEY_UP->setPalette(paBlack);
    this->ui->MY_KEY_DOWN->setPalette(paBlack);
    this->ui->MY_KEY_RIGHT->setPalette(paBlack);
    this->ui->MY_KEY_LEFT->setPalette(paBlack);
    this->ui->MY_KEY_ENTER->setPalette(paBlack);
    //2020 0223 add by du

    emit stopTest();
}
