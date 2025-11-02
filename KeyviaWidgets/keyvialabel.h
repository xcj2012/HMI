#ifndef KEYVIALABEL_H
#define KEYVIALABEL_H

#include <QLabel>
#include <QtWidgets>
#include "global/global.h"
class KeyviaLabel : public QLabel
{
    Q_OBJECT
public:
/*旋转的方向*/
enum  SCROOLDIRECTION
{
    SCROOLDIRECTION_LEFT = 0, //向左侧转
    SCROOLDIRECTION_RIGHT,    //向右侧循环
    SCROOLDIRECTION_UP,
    SCROOLDIRECTION_DOWN
};
/*循环模式*/
enum SCROOLMODE
{
    SCROOLMODE_AUTO = 0,    //自动旋转
    SCROOLMODE_NOSPACE,     //文字短的不留空位旋转
    SCROOLMODE_OVERFLOW,    //超出范围旋转，文字短的不旋转
    SCROOLMODE_ONE_TAIL,    //旋转一次后停止再尾部
    SCROOLMODE_ONE_HEAD,    //旋转一次后停止在首部
    SCROOLMODE_NO           //不滚动
};


public:
    explicit KeyviaLabel(QWidget *parent = 0);
protected:
    void  paintEvent(QPaintEvent *event);
    void  timerEvent(QTimerEvent *event);


    virtual void  focusInEvent(QFocusEvent *e);
    virtual void  focusOutEvent(QFocusEvent *e);

    virtual void  mousePressEvent(QMouseEvent *e);
    virtual void  mouseDoubleClickEvent();


public:
    bool setScrollTime(int ms);
    void  setScrollDirection(SCROOLDIRECTION direct  ); //设置旋转的方向
    void  setScrollMode(SCROOLMODE scroolmode);               //设置模式
    enum SCROOLDIRECTION scrollDirection();                 //旋转方向
    enum SCROOLMODE scroolMode();                       //循环模式

private:
    QColor backcolor;
    QColor pencolor;
    QTimer *pTimer;
    int offsetx;
    int offsety;
    int myTimerId;            //记录定时器ID
    int scrooltime_ms;        //转动动作时间间隔
    bool scroolflag;          //记录是否需要循环
    bool scroolOneFineshed;   //完成第一次重绘
    bool scroolTwoFineshed;   //完成第二次重绘
    SCROOLDIRECTION direction;//滚动方向
    SCROOLMODE      mode;  //滚动模式
private slots:
    void  timeDone();
signals:
    void  clicked();

public slots:
    void  startscroll();         //开启循环
    void  stopscroll();          //停止循环
    void  pausescroll();         //暂停循环
    void  continuescroll();      //继续循环
    void  stopscrolltail();      //停止循环

};


class KeyviaLabelForVirtualLED: public QLabel
{
    Q_OBJECT
public:
    explicit KeyviaLabelForVirtualLED(QWidget *parent = 0);
public slots:
    void setShowThis(bool showThis);
    void setLabelStatus(int status);
    void pPaintLabel(int status);
private:
    QString sLabelText;
    QPixmap PixmapT;
    QPixmap PixmapF;
    bool bShowText;

private slots:
    void refreshTextByTimerSlot();
};

#endif // KEYVIALABEL_H
