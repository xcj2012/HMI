#ifndef KEYVIATIME3WIDGET_H
#define KEYVIATIME3WIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "KeyviaWidgets/keyviacombobox.h"

class KeyviaTime3Widget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaTime3Widget(QWidget *parent = 0);

protected:
    virtual bool event(QEvent *e);

    QWidget *timedateWidget;

    QComboBox *yearCom ;
    QComboBox *monthCom ;
    QComboBox *dayCom ;

    QComboBox *hourCom ;
    QComboBox *MinuteCom ;
    QComboBox *SecondCom ;

    QComboBox   *setTimeZoneCombobox;

    QCheckBox *  summerTimeEnable;

    QPushButton *pBbtnSave;
    bool    bUseSummerTime_TimeData;
    BYTE    BZone;
    bool    bGetTime;
    bool    bDisableSetTime;

    QMap<BYTE, QString> mapTimeZone;

public:
//    void  setupWidget();
    void  setupTimeWidget();
    void  setuTimeDataWidget();
    ~KeyviaTime3Widget();

signals:
    void  sendGetTimeMessage(TRXMessage);
    void  sendSetTimeMessage(TRXMessage);

public slots:
    void  setupDataWidget();
    void  receiveCurrentTime(QDateTime time);
    void  receiveMessage(TRXMessage);

    void  getClockTime();
    void  getABSClockTime();
    void  on_pBtnSave_clicked();
    void  on_pTimeZoneComboBox_clicked();


    //void  startFlush();
    //void  stopFlush();
private slots:
    //void  timeDone();
    void  setupWidget();
private:
    quint64   allTimeBeSet;
    BYTE      timeZoneBeSet;
    bool      pBtnSavedClicked;
};

#endif // KEYVIATIME3WIDGET_H
