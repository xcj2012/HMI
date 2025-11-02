#ifndef KEYVIAMAINWIRINGWIDGET_H
#define KEYVIAMAINWIRINGWIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "mainwiring/mainwiringframwidget.h"
#include "mainwiring/mainwirieframwidget.h"
#include "mainwiring/mainwiriefram.h"

#ifdef Q_OS_WIN
#include <input/input.h>
#endif

#define COLOR_MIMIC_NO_USE QColor(0,0,0)
#define COLOR_MIMIC_IN_USE QColor(0,0,255)
#define COLOR_MIMIC_IN_USE_2 QColor(255,0,0)
class MainwiringFramWidget;
class mainwirieframwidget;
class KeyviaMainWiringWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaMainWiringWidget(QWidget *parent = 0);
    ~KeyviaMainWiringWidget();

    QVBoxLayout *contentsVlayout1;
    QVBoxLayout *contentsVlayout2;
    QVBoxLayout *contentsVlayout3;
    QScrollArea *area;
    MainWirieFram       *mainwirewidget3;


    QList<QPushButton *>       pBtnMimicsList;  //接线图图标按钮

    QList<QPixmap>             pBtnQPixmapList;

    int currentMimic;           //当前接线图（序号）
public:
    void  setButtonBackImage(QPushButton *button,QString image,int sizeW, int sizeH);
    void  setButtonBackImageNoFlue(QPushButton *button,QString image,int sizeW, int sizeH);
public:
signals:
    void  saveCurrentMimicInUse();
    void  disableReturnKeyToKeyviaFrameBase();
    void  enableReturnKeyToKeyviaFrameBase();
protected:
    bool eventFilter(QObject *obj, QEvent *event);
    bool event(QEvent *e);
public slots:
    void  showMenuWire();

    void  showMimicList();
    void  showWire3();
    void  showPreWire();
    void  showNextWire();
    void  refreshWire();

    void  markCurrentMimic();
    void  changeMimicInUse();
    void  delMimicFile();

    void  saveCurrentUseMimic();

    void  markFocusMimic();
    void  markFocusMimic(int number);
    void  receiveKeyEvent(input_event ev);
private:
    void  getMimicNames(QString path);
    bool  ReturnKeyStatus;
    bool  opByKey;
    bool  bShowThisFristTime;
    bool  deleteDir(const QString &dirName);
private slots:
    void  ReturnKeyStatusEnable();
    void  ReturnKeyStatusDisable();
    bool  reducePngFileSize(QString path);
};

#endif // KEYVIAMAINWIRINGWIDGET_H
