#include "passwddialog.h"
#include "ui_passwddialog.h"

PassWdDialog::PassWdDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::PassWdDialog)
{
    ui->setupUi(this);
    this->ui->label_info->setText("");

}

PassWdDialog::~PassWdDialog()
{
    delete ui;
}

void  PassWdDialog::on_pBtn_OK_clicked()
{
    QByteArray password = this->ui->lineEdit_passwd->text().toLatin1();

    QByteArray normalPassword(normalUserPassword, 8);
    QByteArray advancedPassword(advancedUserPassword, 8);
    QByteArray adminitPassword(admintUserPassword, 8);

    int len = password.size();
    password.resize(8);
    memset(password.data() + len, 0, 8 - len);

    if (password == normalPassword)
    {
        passwordAccepted(GucessUser);
    }
    else if (password == advancedPassword)
    {
        passwordAccepted(AdvancedUser);
    }
    else if (password == adminitPassword)
    {
        passwordAccepted(AdministratorUser);
    }else
    {
        this->ui->label_info->setText(tr("Password is not right."));
    }

}

void  PassWdDialog::on_pBtn_CONCLE_clicked()
{
    this->ui->label_info->setText(tr(""));
    this->ui->lineEdit_passwd->clear();
}
void  PassWdDialog::passwdclear()
{
    this->ui->lineEdit_passwd->clear();
}
