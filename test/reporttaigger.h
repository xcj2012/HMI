#ifndef REPORTTAIGGER_H
#define REPORTTAIGGER_H

#include <QWidget>

namespace Ui {
class ReportTaigger;
}

class ReportTaigger : public QWidget
{
    Q_OBJECT

public:
    explicit ReportTaigger(QWidget *parent = 0);
    ~ReportTaigger();

private:
    Ui::ReportTaigger *ui;
};

#endif // REPORTTAIGGER_H
