#include "saveform.h"
#include "ui_saveform.h"

SaveForm::SaveForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SaveForm)
{
    ui->setupUi(this);
    this->showNormal();
    QPalette paMain(this->ui->frame->palette());
    paMain.setColor(QPalette::Background,QColor(49,62,102));
    this->ui->frame->setAutoFillBackground(true);
    this->ui->frame->setPalette(paMain);


    QPalette pa;
    pa.setColor(QPalette::WindowText,Qt::white);
    this->ui->label->setPalette(pa);
    this->ui->label_2->setPalette(pa);
    this->ui->label_3->setPalette(pa);

    //this->ui->lineEdit_from->setEnabled(false);

    this->setWindowTitle(tr("COPY"));

    //Qt::WindowFlags flags = 0;
    //flags &= ~Qt::FramelessWindowHint;
    //view->setWindowFlags(flags);
    Qt::WindowFlags flags = windowFlags();
    //Qt::WindowFlags flags = 0;
    //flags &= ~Qt::WindowCloseButtonHint;
    flags &= ~Qt::FramelessWindowHint;
    flags |= Qt::WindowCloseButtonHint;
    flags |= Qt::WindowContextHelpButtonHint;
    setWindowFlags(flags);

    /*flags = 0;
    flags &= ~Qt::FramelessWindowHint;
    this->setWindowFlags(flags);*/
}

SaveForm::~SaveForm()
{
    delete ui;
}
