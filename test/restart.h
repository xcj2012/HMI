#ifndef RESTART_H
#define RESTART_H

#include <QWidget>

namespace Ui {
class Restart;
}

class Restart : public QWidget
{
    Q_OBJECT

public:
    explicit Restart(QWidget *parent = 0);
    ~Restart();

private:
    Ui::Restart *ui;
};

#endif // RESTART_H
