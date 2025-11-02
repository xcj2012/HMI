#include "reporttaigger.h"
#include "ui_reporttaigger.h"

ReportTaigger::ReportTaigger(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ReportTaigger)
{
    ui->setupUi(this);
}

ReportTaigger::~ReportTaigger()
{
    delete ui;
}
