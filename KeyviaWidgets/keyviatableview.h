#ifndef KEYVIATABLEVIEW_H
#define KEYVIATABLEVIEW_H
#include "global/global.h"
#include <QtWidgets>
class KeyviaTableView : public QTableView
{
       Q_OBJECT

public:
    explicit KeyviaTableView(QWidget *parent = 0);
signals:
    void  enterKeyPressed();


protected:
    virtual bool event(QEvent *e);
    //virtual void  keyPressEvent(QKeyEvent *event);
    //virtual void  keyReleaseEvent(QKeyEvent *event);
};

#endif // KEYVIATABLEVIEW_H

