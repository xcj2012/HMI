#ifndef SWITCHKDIALOG_H
#define SWITCHKDIALOG_H

#include <QDialog>
#include "global/global.h"
namespace Ui {
class SwitchKDialog;
}

class SwitchKDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SwitchKDialog(QWidget *parent = 0);
    ~SwitchKDialog();
signals:
    void  switchSignalSettingSlot(WORD target);
public slots:
    void  setupCurrentAreaLineEdit(int currentarea);
    void  on_pushButton_clicked();

    void  on_pushButton_2_clicked();

private:
    Ui::SwitchKDialog *ui;
};

#endif // SWITCHKDIALOG_H
