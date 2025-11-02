#ifndef KEYVIAPASSWORDDIALOG_H
#define KEYVIAPASSWORDDIALOG_H

#include <QDialog>
#include "global/global.h"
#include "input/frmnum.h"
namespace Ui {
class KeyviaPasswordDialog;
}

class KeyviaPasswordDialog : public QDialog
{
    Q_OBJECT

public:
    explicit KeyviaPasswordDialog(QWidget *parent = 0);
    explicit KeyviaPasswordDialog(QWidget *parent,TUserClass usertype);
    ~KeyviaPasswordDialog();


    TUserClass myusertype;

protected:
    //事件过滤器，控件焦点改变时发送消息
    bool eventFilter(QObject *obj, QEvent *event);
    bool frmNumfocusStatus;
    bool fristBackspace;
signals:

    void  focusChanged(QWidget *, QWidget *);

private slots:

    void  on_pBtn_OK_clicked();
    void  on_pBtn_CANCLE_clicked();
//    void  on_pBtn_Backspace_clicked();
//    void  on_frmNumIsClosed_clicked();

private:
    Ui::KeyviaPasswordDialog *ui;
};


class KeyviaPasswordDialogFull : public QDialog
{
    Q_OBJECT

public:
    explicit KeyviaPasswordDialogFull(QWidget *parent = 0);

    ~KeyviaPasswordDialogFull();

private:
    bool finishLoadThis;
    QComboBox *typeCom;
    QLineEdit *ptypeEdit;
    QLineEdit *pLineEdit;

    KeyviaAccessInputWidget *keyBoardFull;
private slots:
    void on_pBtn_OK_clicked();
    void on_pBtn_CANCLE_clicked();
    void switchToCustomInput();
};

#endif // KEYVIAPASSWORDDIALOG_H
