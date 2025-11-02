#ifndef LEDSTEST_H
#define LEDSTEST_H

#include <QWidget>

namespace Ui {
class LedsTest;
}

class LedsTest : public QWidget
{
    Q_OBJECT

public:
    explicit LedsTest(QWidget *parent = 0);
    ~LedsTest();

private:
    Ui::LedsTest *ui;
};

#endif // LEDSTEST_H
