#include "restart.h"
#include "ui_restart.h"

Restart::Restart(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Restart)
{
    ui->setupUi(this);
}

Restart::~Restart()
{
    delete ui;
}
