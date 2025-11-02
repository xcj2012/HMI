#ifndef MYTESTDIALOG_H
#define MYTESTDIALOG_H

#include <QDialog>

namespace Ui {
class mytestDialog;
}

class mytestDialog : public QDialog
{
    Q_OBJECT

public:
    explicit mytestDialog(QWidget *parent = 0);
    ~mytestDialog();

private slots:
    //void  on_buttonBox_clicked(QAbstractButton *button);

private:
    Ui::mytestDialog *ui;
};

#endif // MYTESTDIALOG_H
