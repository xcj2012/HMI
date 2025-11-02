#include "distrurbancedata.h"
#include "ui_distrurbancedata.h"

DistrurbanceData::DistrurbanceData(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DistrurbanceData)
{
    ui->setupUi(this);
}

DistrurbanceData::~DistrurbanceData()
{
    delete ui;
}
