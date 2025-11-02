#ifndef KEYVIARESTOREDIALOG_H
#define KEYVIARESTOREDIALOG_H

#include <QDialog>
#include "global/global.h"
namespace Ui {
class KeyviaRestoreDialog;
}

class KeyviaRestoreDialog : public QDialog
{
    Q_OBJECT


public:
    explicit KeyviaRestoreDialog(QWidget *parent = 0);
    ~KeyviaRestoreDialog();
protected:
    //事件过滤器，控件焦点改变时发送消息
    bool eventFilter(QObject *obj, QEvent *event);
signals:

    void  focusChanged(QWidget *, QWidget *);
public:
    DWORD dwDynamicCode;
    WORD  wPassword;
    WORD wBaseArray[10] ;

public:
    WORD getDynamicPassword(DWORD dwInput);
    WORD kCalCheckSum(const BYTE *pBuf,DWORD nLen);
private slots:
    void  on_pushButton_OK_clicked();

    void  on_pushButton_CANCLE_clicked();

private:
    Ui::KeyviaRestoreDialog *ui;
};

#endif // KEYVIARESTOREDIALOG_H
