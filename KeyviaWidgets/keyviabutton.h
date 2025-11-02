/**
 * 基于QPushButton类，添加了进入离开时图片的切换功能，图片通过两个函数实现
 * bool setOnImage(QString *path);//设置进入时的图片
 * bool setleaveImage(QString *path);//设置离开时的图片
 *
 */
#ifndef KEYVIABUTTON_H
#define KEYVIABUTTON_H


#include <QPushButton>
#include <QEvent>

#include <QDebug>
class KeyviaButton:public QPushButton
{


    Q_OBJECT
public:
    KeyviaButton(QWidget *parent = 0);
    ~KeyviaButton();

    QImage *pImageOn;
    QImage *pImageLeave;
    QImage *pImageNoraml;
    QImage  ImageOn;
    QImage  ImageLeave;
    QImage  ImageNoraml;
private:
public:
    bool setOnImage(QString *path);
    bool setLeaveImage(QString *path);
    bool setNoramlImage(QString *path);
signals:
    void  focusIn();
    void  focusOut();
public slots:
    void  setFocusIn();
    void  setFocusOut();
    void  myPbtnClicked();
};





#endif // KEYVIABUTTON_H
