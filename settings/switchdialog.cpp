#include "switchdialog.h"
#include "ui_switchdialog.h"

SwitchDialog::SwitchDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SwitchDialog)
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

SwitchDialog::~SwitchDialog()
{
    delete ui;
}

void  SwitchDialog::on_pushButton_clicked()
{
    this->close();
}

void  SwitchDialog::on_pushButton_2_clicked()
{
    this->close();
}
