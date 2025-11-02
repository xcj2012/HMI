#include "mainwiringframwidget.h"
#include "ui_mainwiringframwidget.h"
#include <QDebug>
MainwiringFramWidget::MainwiringFramWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::MainwiringFramWidget)
{

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    ui->setupUi(this);


    QString cfgname("MainWireCfg");
    KeyviaMainWireFrameDataClass *pdataclass = new KeyviaMainWireFrameDataClass();
    readxmlcfg(pdataclass,&cfgname);

    this->ui->frame->setObjectName("myframe");
    QString currentdir = QDir::currentPath();

    QString stylesheet = "QFrame#myframe{border-image:url("+currentdir+
            (QString)MAINWIRING_RELATIVE_PICTURE +")}";
    this->ui->frame->setStyleSheet(stylesheet);

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    this->ui->label->setPalette(paWhite);
    this->ui->label_2->setPalette(paWhite);
    this->ui->label_3->setPalette(paWhite);



    pathNameBtnOn = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"1.0.0.png";
    pathNameBtnOnClicked = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"1.0.1.png";
    pathNameBtnOFF = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"1.1.0.png";
    pathNameBtnOFFClicked = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"1.1.1.png";

    pathNameBtn2On = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"3.0.0.png";
    pathNameBtn2OnClicked = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"3.0.1.png";
    pathNameBtn2OFF = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"3.1.0.png";
    pathNameBtn2OFFClicked = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"3.1.1.png";

    pathNameBtn3On = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"4.0.0.png";
    pathNameBtn3OnClicked = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"4.0.1.png";
    pathNameBtn3OFF = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"4.1.0.png";
    pathNameBtn3OFFClicked = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"4.1.1.png";

    pathNameBtn4On = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"3.0.0.png";
    pathNameBtn4OnClicked = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"1.0.1.png";
    pathNameBtn4OFF = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"3.1.0.png";
    pathNameBtn4OFFClicked = currentdir+(QString)MAINWIRING_RELATIVE_FRAME +"3.1.1.png";

    Btnstatus.clicked = false;
    Btnstatus.ON = true;

    Btn3status.clicked = false;
    Btn3status.ON = true;

    Btn2status.clicked = false;
    Btn2status.ON = true;

    Btn4status.clicked = false;
    Btn4status.ON = true;
    this->ui->pushButton->setStyleSheet("border:none"); //取消按钮的边框
    this->ui->pushButton_2->setStyleSheet("border:none"); //取消按钮的边框
    this->ui->pushButton_3->setStyleSheet("border:none"); //取消按钮的边框
    this->ui->pushButton_4->setStyleSheet("border:none"); //取消按钮的边框
    updataBtnStaus();
    updataBtn2Staus();
    updataBtn3Staus();
    updataBtn4Staus();
    connect(this->ui->pushButton,SIGNAL(clicked()),this,SLOT(clickedBtn()));
    connect(this->ui->pushButton_2,SIGNAL(clicked()),this,SLOT(clickedBtn2()));
    connect(this->ui->pushButton_3,SIGNAL(clicked()),this,SLOT(clickedBtn3()));
    connect(this->ui->pushButton_4,SIGNAL(clicked()),this,SLOT(clickedBtn4()));
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;

}

MainwiringFramWidget::~MainwiringFramWidget()
{
    delete ui;
}
void  MainwiringFramWidget::updataBtnStaus()
{
    if(Btnstatus.clicked == true && Btnstatus.ON == true)
        this->ui->pushButton->setIcon(QPixmap::fromImage(QImage(pathNameBtnOnClicked)));
    else if(Btnstatus.clicked == false && Btnstatus.ON == true)
        this->ui->pushButton->setIcon(QPixmap::fromImage(QImage(pathNameBtnOn)));
    else if(Btnstatus.clicked == true && Btnstatus.ON == false)
    this->ui->pushButton->setIcon(QPixmap::fromImage(QImage(pathNameBtnOFFClicked)));
    else if(Btnstatus.clicked == false && Btnstatus.ON == false)
    this->ui->pushButton->setIcon(QPixmap::fromImage(QImage(pathNameBtnOFF)));
}
void  MainwiringFramWidget::updataBtn4Staus()
{
    if(Btn4status.clicked == true && Btn4status.ON == true)
        this->ui->pushButton_4->setIcon(QPixmap::fromImage(QImage(pathNameBtn4OnClicked)));
    else if(Btn4status.clicked == false && Btn4status.ON == true)
        this->ui->pushButton_4->setIcon(QPixmap::fromImage(QImage(pathNameBtn4On)));
    else if(Btn4status.clicked == true && Btn4status.ON == false)
    this->ui->pushButton_4->setIcon(QPixmap::fromImage(QImage(pathNameBtn4OFFClicked)));
    else if(Btn4status.clicked == false && Btn4status.ON == false)
    this->ui->pushButton_4->setIcon(QPixmap::fromImage(QImage(pathNameBtn4OFF)));
}
void  MainwiringFramWidget::updataBtn2Staus()
{
    if(Btn2status.clicked == true && Btn2status.ON == true)
        this->ui->pushButton_2->setIcon(QPixmap::fromImage(QImage(pathNameBtn2OnClicked)));
    else if(Btn2status.clicked == false && Btn2status.ON == true)
        this->ui->pushButton_2->setIcon(QPixmap::fromImage(QImage(pathNameBtn2On)));
    else if(Btn2status.clicked == true && Btn2status.ON == false)
    this->ui->pushButton_2->setIcon(QPixmap::fromImage(QImage(pathNameBtn2OFFClicked)));
    else if(Btn2status.clicked == false && Btn2status.ON == false)
    this->ui->pushButton_2->setIcon(QPixmap::fromImage(QImage(pathNameBtn2OFF)));
}
void  MainwiringFramWidget::updataBtn3Staus()
{
    if(Btn3status.clicked == true && Btn3status.ON == true)
        this->ui->pushButton_3->setIcon(QPixmap::fromImage(QImage(pathNameBtn3OnClicked)));
    else if(Btn3status.clicked == false && Btn3status.ON == true)
        this->ui->pushButton_3->setIcon(QPixmap::fromImage(QImage(pathNameBtn3On)));
    else if(Btn3status.clicked == true && Btn3status.ON == false)
        this->ui->pushButton_3->setIcon(QPixmap::fromImage(QImage(pathNameBtn3OFFClicked)));
    else if(Btn3status.clicked == false && Btn3status.ON == false)
        this->ui->pushButton_3->setIcon(QPixmap::fromImage(QImage(pathNameBtn3OFF)));
}
void  MainwiringFramWidget::clickedBtn4()
{
    Btn4status.ON = !Btn4status.ON;
    updataBtn4Staus();

}
void  MainwiringFramWidget::clickedBtn3()
{
    Btn3status.ON = !Btn3status.ON;
    updataBtn3Staus();

}
void  MainwiringFramWidget::clickedBtn2()
{
    Btn2status.ON = !Btn2status.ON;
    updataBtn2Staus();

}
void  MainwiringFramWidget::clickedBtn()
{
    Btnstatus.ON = !Btnstatus.ON;
    updataBtnStaus();
}
bool MainwiringFramWidget::readxmlcfg(KeyviaMainWireFrameDataClass *pdataclass,QString *cfgname)
{
    xml *myxml = new xml();
    if(false == myxml->readWidgetCfg(*cfgname,MAINWIREFRAMETTYPE,(PTR)pdataclass))
    {
        delete myxml;
        qWarning() << "load config File:" + *cfgname + " fail.Use default cfg.";
        return false;
    }
    delete myxml;
    return true;
}
