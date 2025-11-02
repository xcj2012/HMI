#include "keyviasettingcopydialog.h"
#include "ui_keyviasettingcopydialog.h"

KeyviaSettingCopyDialog::KeyviaSettingCopyDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::KeyviaSettingCopyDialog)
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
    //this->ui->label_3->setPalette(pa);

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
void  KeyviaSettingCopyDialog::setupCurrentAreaLineEdit(int currentarea)
{
    //2018.4.3 zjm 修改界面显示为1-4
    //this->ui->lineEdit_from->setText(QString::number(currentarea));
    this->ui->lineEdit_from->setText(QString::number(currentarea+1));
}
KeyviaSettingCopyDialog::~KeyviaSettingCopyDialog()
{
    this->close();
    delete ui;
}

void  KeyviaSettingCopyDialog::on_pushButton_clicked()
{

    BYTE wfrom = this->ui->lineEdit_from->text().toInt();
    BYTE start = this->ui->lineEdit_start->text().toInt()+1;
    //BYTE end = this->ui->lineEdit_end->text().toInt()+1;
    BYTE end = start;
    emit copySignalSettingSlot(wfrom,start,end);
    this->close();
}

void  KeyviaSettingCopyDialog::on_pushButton_2_clicked()
{
    this->close();
}
void  KeyviaSettingCopyDialog::closeEvent(QCloseEvent *event)
{
    //this->destroy();
    emit dialogClosed();
    QDialog::closeEvent(event);
}
void  KeyviaSettingCopyDialog::reject()
{
    QDialog::reject();
}
