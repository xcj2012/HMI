#ifndef MAINWIRINGFRAMWIDGET_H
#define MAINWIRINGFRAMWIDGET_H

#include <QWidget>
#include "global/global.h"
#include "xml/xml.h"
namespace Ui {
class MainwiringFramWidget;
}
struct btnstatus{
    bool clicked;
    bool ON;
};
class KeyviaMainWireFrameDataClass;
class MainwiringFramWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainwiringFramWidget(QWidget *parent = 0);
    ~MainwiringFramWidget();
    bool readxmlcfg(KeyviaMainWireFrameDataClass *pdataclass,QString *cfgname);
    QImage *pImageBtnOn ;
    QImage *pImageBtnOnSelect ;

    QString pathNameBtnOn;
    QString pathNameBtnOnClicked;
    QString pathNameBtnOFF;
    QString pathNameBtnOFFClicked;

    QImage *pImageBtn2On ;
    QImage *pImageBtnOn2Select ;

    QString pathNameBtn2On;
    QString pathNameBtn2OnClicked;
    QString pathNameBtn2OFF;
    QString pathNameBtn2OFFClicked;

    QImage *pImageBtn3On ;
    QImage *pImageBtn3OnSelect ;

    QString pathNameBtn3On;
    QString pathNameBtn3OnClicked;
    QString pathNameBtn3OFF;
    QString pathNameBtn3OFFClicked;

    QImage *pImageBtn4On ;
    QImage *pImageBtn4OnSelect ;

    QString pathNameBtn4On;
    QString pathNameBtn4OnClicked;
    QString pathNameBtn4OFF;
    QString pathNameBtn4OFFClicked;

    struct btnstatus Btnstatus;
    struct btnstatus Btn2status;
    struct btnstatus Btn3status;
    struct btnstatus Btn4status;
private:
    Ui::MainwiringFramWidget *ui;
public slots:
    void  updataBtnStaus();
    void  clickedBtn();

    void  updataBtn4Staus();
    void  clickedBtn4();

    void  updataBtn3Staus();
    void  clickedBtn3();

    void  updataBtn2Staus();
    void  clickedBtn2();

};

#endif // MAINWIRINGFRAMWIDGET_H
