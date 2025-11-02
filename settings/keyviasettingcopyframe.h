#ifndef KEYVIASETTINGCOPYFRAME_H
#define KEYVIASETTINGCOPYFRAME_H

#include <QFrame>
#include <QtWidgets>
#include "global/global.h"
#include "KeyviaWidgets/keyviaspinbox.h"
class KeyviaSettingCopyFrame : public QFrame
{
    Q_OBJECT
public:
    explicit KeyviaSettingCopyFrame(QWidget *parent = 0);

//    QLineEdit *copyFromLineEdit;
//    QLineEdit *copyToLineEdit;
    class KeyviaSpinBox *copyFromLineEdit;
    class KeyviaSpinBox *copyToLineEdit;
    QPushButton *pBtnSave;
    QPushButton *pBtnCancle;


signals:
    void  copySignalSettingSlot(BYTE,BYTE,BYTE);
    void  dialogClosed();

protected:
    void  closeEvent(QCloseEvent *event);
    //void  reject();

public slots:
    void  setupCurrentAreaLineEdit(int currentarea);
    void  on_pBtnSave_clicked();
    void  valueChanged();
    void  on_pBtnCancle_clicked();
private:
    QPushButton *zonesUp;
    QPushButton *zonesDown;
    QPushButton *zonesUpTo;
    QPushButton *zonesDownTo;
private slots:
    void  zonesUpClicked();
    void  zonesDownClicked();
    void  zonesUpToClicked();
    void  zonesDownToClicked();

};

#endif // KEYVIASETTINGCOPYFRAME_H
