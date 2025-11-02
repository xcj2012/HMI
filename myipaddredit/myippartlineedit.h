// MyIpPartLineEdit.h
#pragma once

#ifndef MYIPPARTLINEEDIT_H
#define MYIPPARTLINEEDIT_H


#include <QLineEdit>
#include "global/global.h"

class QWidget;
class QFocusEvent;
class QKeyEvent;

class MyIpPartLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    MyIpPartLineEdit(QWidget *parent = 0);
    ~MyIpPartLineEdit(void);

    void  set_nexttab_edit(QLineEdit *nexttab) { next_tab_ = nexttab; }

protected:
    virtual void  focusInEvent(QFocusEvent *e);
    virtual    void  keyPressEvent(QKeyEvent *event);
    virtual bool event(QEvent *e);

private slots:
    void  text_edited(const QString& text);
    void  CursortBack();
    void  CursortForward();

private:
    QLineEdit *next_tab_;
};
#endif // MYIPPARTLINEEDIT_H
