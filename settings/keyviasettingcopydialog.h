#ifndef KEYVIASETTINGCOPYDIALOG_H
#define KEYVIASETTINGCOPYDIALOG_H

#include <QDialog>
#include "global/global.h"
namespace Ui {
class KeyviaSettingCopyDialog;
}

class KeyviaSettingCopyDialog : public QDialog
{
    Q_OBJECT

public:
    explicit KeyviaSettingCopyDialog(QWidget *parent = 0);
    ~KeyviaSettingCopyDialog();

private:
    Ui::KeyviaSettingCopyDialog *ui;

signals:
    void  copySignalSettingSlot(BYTE,BYTE,BYTE);
    void  dialogClosed();

protected:
    void  closeEvent(QCloseEvent *event);
    void  reject();

public slots:
    void  setupCurrentAreaLineEdit(int currentarea);
    void  on_pushButton_clicked();

    void  on_pushButton_2_clicked();
};

#endif // KEYVIASETTINGCOPYDIALOG_H
