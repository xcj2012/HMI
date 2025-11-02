#include "mytestdialog.h"
#include "ui_mytestdialog.h"

mytestDialog::mytestDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::mytestDialog)
{

    ui->setupUi(this);
}

mytestDialog::~mytestDialog()
{
    delete ui;
}

//void  mytestDialog::on_buttonBox_clicked(QAbstractButton *button)
//{
//    this->close();
//}
