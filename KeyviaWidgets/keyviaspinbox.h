#ifndef KEYVIASPINBOX_H
#define KEYVIASPINBOX_H
#include "global/global.h"
#include <QtWidgets>
class KeyviaSpinBox : public QSpinBox
{
    Q_OBJECT
public:

    explicit KeyviaSpinBox(QWidget *parent = 0);
protected:
    virtual bool event(QEvent *e);
public slots:
    void  CursortForward();
    void  CursortBack();


protected slots:
    void  cursorPositionChanged_slot(int pre,int current);
    void  cursorValueChanged();
    void  cursorValueChangedWhenInsertValue(QString);
    void  BackspaceSlot();
private:
    int currentCursorPosition;


};

#endif // KEYVIASPINBOX_H
