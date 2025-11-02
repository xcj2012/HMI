#ifndef KEYVIADIWIDGET_H
#define KEYVIADIWIDGET_H

#include <QWidget>
#include <QtWidgets>
#include <global/global.h>
#include "KeyviaWidgets/keyviatablewidget.h"
class KeyviaDIWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaDIWidget(QWidget *parent = 0);
    QWidget *DIWidget;
    KeyviaTableWidget *DITable;

    WORD wDIRowCount;
    WORD wDIColCount;

    QTimer *pTimer;
    bool    m_bStartFlush;          //启动接收

    WORD    wDIStart;
    WORD    wDICount;
public:
    void setupWidget();


    void setupDIWidget();
    void setupDIDataWidget();

    void getDI();
signals:
    void sendDIMessage(TRXMessage);
public slots:
    void setupDataWidget();
    void receiveDIMessage(TRXMessage message);

    void startFlush();
    void stopFlush();
private slots:
    void timeDone();


};

#endif // KEYVIADIWIDGET_H
