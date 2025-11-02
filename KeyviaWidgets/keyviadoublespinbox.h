#ifndef KEYVIADOUBLESPINBOX_H
#define KEYVIADOUBLESPINBOX_H
#include <QDoubleSpinBox>
#include <QtWidgets>
#include "global/global.h"
class KeyviaDoubleSpinBox : public QDoubleSpinBox
{
    Q_OBJECT
public:


    explicit KeyviaDoubleSpinBox(QWidget *parent = 0);

protected:
    virtual bool event(QEvent *e);
    bool  eventFilter(QObject *obj, QEvent *event);

#if 0
    virtual void  keyReleaseEvent(QKeyEvent *event);
#endif
protected slots:
    void  cursorPositionChanged_slot(int pre,int current);
    void  cursorValueChanged();
public slots:
    void  cursorValueChangedWhenDotInput();
    void  cursorValueChangedWhenInsertValue(QString value);
    void  cursorValueChangedWhenBackspace();
    void  CursortBack();
    void  CursortForward();
private:
    int   currentCursorPosition;

};

#endif // KEYVIADOUBLESPINBOX_H



