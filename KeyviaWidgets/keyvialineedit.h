#ifndef KEYVIALINEEDIT_H
#define KEYVIALINEEDIT_H
#include "global/global.h"
#include <QtWidgets>
class  KeyviaLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit KeyviaLineEdit(QWidget *parent = 0);
protected:
    virtual bool event(QEvent *e);
    virtual void  mousePressEvent(QMouseEvent *e);
signals:
    void  clicked();
private slots:
    void CursortBack();
    void CursortForward();
    void PlusMinusSlot();
};

#endif // KEYVIALINEEDIT_H



