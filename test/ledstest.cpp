#include "ledstest.h"
#include "ui_ledstest.h"

LedsTest::LedsTest(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LedsTest)
{
    ui->setupUi(this);
}

LedsTest::~LedsTest()
{
    delete ui;
}
