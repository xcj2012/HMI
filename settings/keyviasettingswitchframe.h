#ifndef KEYVIASETTINGSWITCHFRAME_H
#define KEYVIASETTINGSWITCHFRAME_H

#include <QFrame>
#include <QtWidgets>
#include "global/global.h"
#include "KeyviaWidgets/keyviaspinbox.h"
class KeyviaSettingSwitchFrame : public QFrame
{
    Q_OBJECT
public:

    explicit KeyviaSettingSwitchFrame(QWidget *parent = 0);
    QLabel *switchFromLineEdit;
    class KeyviaSpinBox *switchToLineEdit;
    QPushButton *pBtnSave;
    QPushButton *pBtnCancle;
signals:
    void  switchSignalSettingSlot(WORD target);
    void  dialogClosed();
public slots:
    void  setupCurrentAreaLineEdit(int currentarea);
    void  on_pBtnSave_clicked();
    void  on_pBtnCancle_clicked();
    void  valueChanged();
private:
    QPushButton *zonesUp;
    QPushButton *zonesDown;

private slots:
    void  zonesUpClicked();
    void  zonesDownClicked();


};

#endif // KEYVIASETTINGSWITCHFRAME_H
