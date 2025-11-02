#include "switchkdialog.h"
#include "ui_switchkdialog.h"

SwitchKDialog::SwitchKDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SwitchKDialog)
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

    this->setWindowTitle(tr("SWITCH"));
    Qt::WindowFlags flags = Qt::Dialog;
    setWindowFlags(flags);
}

SwitchKDialog::~SwitchKDialog()
{
    delete ui;
}
void  SwitchKDialog::setupCurrentAreaLineEdit(int currentarea)
{
    this->ui->lineEdit_Current->setText(QString::number(currentarea+1));
}
void  SwitchKDialog::on_pushButton_clicked()
{
    //2018.4.3 zjm 修改界面显示为1-4,原0-15
    WORD target = this->ui->lineEdit_target->text().toInt()-1;
    //WORD target = this->ui->lineEdit_target->text().toInt();
    emit switchSignalSettingSlot(target);
    this->close();
}

void  SwitchKDialog::on_pushButton_2_clicked()
{
    this->close();
}
