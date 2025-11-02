#ifndef RESTOREDIALOG_H
#define RESTOREDIALOG_H

#include <QDialog>
#include "global/global.h"
namespace Ui {
class RestoreDialog;
}

class RestoreDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RestoreDialog(QWidget *parent = 0);
    ~RestoreDialog();
protected:
    //事件过滤器，控件焦点改变时发送消息
    bool eventFilter(QObject *obj, QEvent *event);
signals:

    void focusChanged(QWidget *, QWidget *);
public:
    DWORD dwDynamicCode;
    WORD  wPassword;
    WORD wBaseArray[10] ;

public:
    WORD getDynamicPassword(DWORD dwInput);
    WORD kCalCheckSum(const BYTE *pBuf,DWORD nLen);

public slots:
    void pBtnOKclicked();
    void pBtnCANCLEclicked();
private slots:
    void on_pushButton_OK_clicked();

    void on_pushButton_CANCLE_clicked();

private:
    Ui::RestoreDialog *ui;
};

#endif // RESTOREDIALOG_H
