#ifndef KEYVIAPASSWORDINPUT_H
#define KEYVIAPASSWORDINPUT_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"
class KeyviaPassWordInput : public QFrame
{
    Q_OBJECT
public:
    explicit KeyviaPassWordInput(QWidget *parent = 0);

    QLabel *text;
    QLabel *info;
    QLineEdit *passWord;
    QPushButton *pBtnSave;
    QPushButton *pBtnCancle;
signals:
    void  dialogClosed();
    void  passwordAccepted(TUserClass usertype);
public slots:
    void  setText(QString str);
    void  on_pBtnSave_clicked();
    void  on_pBtnCancle_clicked();
    void  on_clear_info();

};

#endif // KEYVIAPASSWORDINPUT_H
