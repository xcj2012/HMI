#ifndef KEYVIAMENU_H
#define KEYVIAMENU_H

#include <QWidget>
#include <QWidget>
#include "global/global.h"
#include "KeyviaWidgets/keyviabutton.h"

#include "keyviaframebase.h"

#ifdef Q_OS_WIN
#include <input/input.h>
#endif

//#define SCREEN_BACK_COLOR_R 49
//#define SCREEN_BACK_COLOR_G 62
//#define SCREEN_BACK_COLOR_B 102


#define SCREEN_BACK_COLOR_R 204
#define SCREEN_BACK_COLOR_G 124
#define SCREEN_BACK_COLOR_B 98

#define SCREEN_BACK_COLOR_R_2 96
#define SCREEN_BACK_COLOR_G_2 65
#define SCREEN_BACK_COLOR_B_2 4

//#define SCREEN_BACK_COLOR_R 0xef
//#define SCREEN_BACK_COLOR_G 0x8c
//#define SCREEN_BACK_COLOR_B 0x65

//#define SCREEN_BACK_COLOR_R 0
//#define SCREEN_BACK_COLOR_G 0
//#define SCREEN_BACK_COLOR_B 0

#define TITLE_BACK_COLOR_R 0xef
#define TITLE_BACK_COLOR_G 0x8c
#define TITLE_BACK_COLOR_B 0x65


#define TITLE_BACK_COLOR_R_2 96
#define TITLE_BACK_COLOR_G_2 65
#define TITLE_BACK_COLOR_B_2 0

#define TITLE_NAME_COLOR_R 0xf0
#define TITLE_NAME_COLOR_G 0xf0
#define TITLE_NAME_COLOR_B 0xf0

#define TITLE_NAME_COLOR_R_2 0xff
#define TITLE_NAME_COLOR_G_2 0xff
#define TITLE_NAME_COLOR_B_2 0xff




//#define TITLE_TIME_COLOR_R 102
//#define TITLE_TIME_COLOR_G 62
//#define TITLE_TIME_COLOR_B 49
#define TITLE_TIME_COLOR_R 0xff
#define TITLE_TIME_COLOR_G 0xff
#define TITLE_TIME_COLOR_B 0xff

#ifdef Q_OS_WIN
#define TITLE_TIME_FT_SIZE 12
#define TITLE_TIME_FT_SIZE_MINI 10
#define TITLE_NAME_FT_SIZE 14
#define BUTTON_NAME_FT_SIZE 10
#define NORMAL_TEXT_FT_SIZE 12
#define BUTTON_T_FT_SIZE 14
#else
#define TITLE_TIME_FT_SIZE 10
#define TITLE_TIME_FT_SIZE_MINI 8
#define TITLE_NAME_FT_SIZE 13
#define BUTTON_NAME_FT_SIZE 8
#define NORMAL_TEXT_FT_SIZE 10
#define BUTTON_T_FT_SIZE 13
#endif

#define BUTTON_NAME_COLOR QColor(0xa0,0x32,0x02)
#define BUTTON_NAME_COLOR_2 QColor(0x02,0x32,0xa0)


#define NORMAL_TEXT_COLOR QColor(0xa0,0x32,0x02)
#define NORMAL_TEXT_COLOR_2 QColor(0x0a,0x32,0xa0)


#define BUTTON_T_COLOR QColor(255,255,255)


struct btnDateStruce {
    KeyviaButton *pButton;
    QLabel *pLabel;
    QString Name;
    QString onImagePath;
    QString leaveImagePath;
    QString normalImagePath;
    QString connectSlot;
};
namespace Ui {
class KeyviaMenu;
}

class KeyviaMenu : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaMenu(QWidget *parent = 0);
    ~KeyviaMenu();
    virtual void  keyPressEvent(QKeyEvent *event);
private:
    //QList< struct btnDateStruce > btnsInfo;
    struct btnDateStruce btnsInfo[16];

    int currentSelectBtn;
public:
    void  initItemDate();
    void  initTemperture();

    void  selectItemEvent(int select);

public slots:
    void  setTitleTime(QString time);

//#ifdef Q_OS_LINUX
public:
//    QThread *keysThread;
//    KeyviaKey *keys;
public slots:
    void  receiveKeyEvent(input_event ev);
//#else

//#endif



public slots:







    void  selectItem();
    void  showTemperature(QString text);
private:
    Ui::KeyviaMenu *ui;
};

#endif // KEYVIAMENU_H
