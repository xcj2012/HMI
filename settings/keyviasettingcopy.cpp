#include "keyviasettingcopy.h"
#include "ui_keyviasettingcopy.h"

KeyviaSettingCopy::KeyviaSettingCopy(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::KeyviaSettingCopy)
{
    ui->setupUi(this);
    QPalette paMain(this->ui->frame->palette());
    paMain.setColor(QPalette::Background,QColor(49,62,102));
    this->ui->frame->setAutoFillBackground(true);
    this->ui->frame->setPalette(paMain);

    QPalette pa;
    pa.setColor(QPalette::WindowText,Qt::white);
    this->ui->label->setPalette(pa);
    this->ui->label_2->setPalette(pa);
    this->ui->label_3->setPalette(pa);


    this->setWindowTitle(tr("COPY"));
}

KeyviaSettingCopy::~KeyviaSettingCopy()
{
    delete ui;
}
