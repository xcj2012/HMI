#include "tripcountdialog.h"
#include "ui_tripcountdialog.h"

TripCountDialog::TripCountDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TripCountDialog)
{
    ui->setupUi(this);
  /*  QPalette paMain(this->ui->frame->palette());
    paMain.setColor(QPalette::Background,QColor(49,62,102));
    this->ui->frame->setAutoFillBackground(true);
    this->ui->frame->setPalette(paMain);

    QPalette pa;
    pa.setColor(QPalette::WindowText,Qt::white);
    this->ui->label->setPalette(pa);
    this->ui->label_2->setPalette(pa);
    this->ui->label_3->setPalette(pa);*/
}

TripCountDialog::~TripCountDialog()
{
    delete ui;
}
