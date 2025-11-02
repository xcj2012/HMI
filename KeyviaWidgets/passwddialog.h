#ifndef PASSWDDIALOG_H
#define PASSWDDIALOG_H

#include <QDialog>
#include "global/global.h"
namespace Ui {
class PassWdDialog;
}

class PassWdDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PassWdDialog(QWidget *parent = 0);
    ~PassWdDialog();

private:
    Ui::PassWdDialog *ui;
public:
signals:
    void  passwordAccepted(TUserClass usertype);

private slots:
    void  on_pBtn_OK_clicked();
    void  on_pBtn_CONCLE_clicked();
    void  passwdclear();
};

#endif // PASSWDDIALOG_H
