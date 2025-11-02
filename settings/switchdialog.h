#ifndef SWITCHDIALOG_H
#define SWITCHDIALOG_H

#include <QDialog>

namespace Ui {
class SwitchDialog;
}

class SwitchDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SwitchDialog(QWidget *parent = 0);
    ~SwitchDialog();

private slots:
    void  on_pushButton_clicked();

    void  on_pushButton_2_clicked();

private:
    Ui::SwitchDialog *ui;
};

#endif // SWITCHDIALOG_H
