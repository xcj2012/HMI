#ifndef DISTRURBANCEDATA_H
#define DISTRURBANCEDATA_H

#include <QWidget>

namespace Ui {
class DistrurbanceData;
}

class DistrurbanceData : public QWidget
{
    Q_OBJECT

public:
    explicit DistrurbanceData(QWidget *parent = 0);
    ~DistrurbanceData();

private:
    Ui::DistrurbanceData *ui;
};

#endif // DISTRURBANCEDATA_H
