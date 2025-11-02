#ifndef TRIPCOUNTDIALOG_H
#define TRIPCOUNTDIALOG_H

#include <QDialog>

namespace Ui {
class TripCountDialog;
}

class TripCountDialog : public QDialog
{
    Q_OBJECT

public:
    explicit TripCountDialog(QWidget *parent = 0);
    ~TripCountDialog();

private:
    Ui::TripCountDialog *ui;
};

#endif // TRIPCOUNTDIALOG_H
