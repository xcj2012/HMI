#ifndef KEYVIAMEASUREMENTWIDGET_H
#define KEYVIAMEASUREMENTWIDGET_H


#include <QWidget>
#include <QtWidgets>
#include <global/global.h>
#include <KeyviaWidgets/keyviatablewidget.h>
#include <KeyviaWidgets/keyvialabel.h>
class KeyviaLabel;
class KeyviaTableWidget;
class KeyviaMeasurementWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaMeasurementWidget(QWidget *parent = 0);


    QWidget *MeasurementWidget;
    KeyviaTableWidget *MeasurementTable;

    WORD wMeasurementRowCount;
    WORD wMeasurementColCount;

    QList<WORD> wMeasurementDecslist;

    QTimer *pTimer;
    bool    m_bStartFlush;          //启动接收

    WORD    wMeasurementStart;
    WORD    wMeasurementCount;
public:
    void setupWidget();
    void setupDataWidget();

    void setupMeasurementWidget();
    void setupMeasurementDataWidget();

    void getMeasurement();




signals:
    void sendMeasurementMessage(TRXMessage);
public slots:
    void receiveMeasurementMessage(TRXMessage message);

    void startFlush();
    void stopFlush();
private slots:
    void timeDone();

};

#endif // KEYVIAMEASUREMENTWIDGET_H
