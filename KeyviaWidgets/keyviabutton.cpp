/*************************************************************************
*
*   文件名称：
*
*
*   软件模块：没有使用此文件，弃用
*
*
*	描述
*
*
*
*   函数
*
*
*	修改历史
*
*		修改人		修改日期		修改内容
*
*
*************************************************************************/
#include "keyviabutton.h"
#ifdef Q_OS_LINUX
#define KF_BGR_COLOR
#else
#ifdef KF_BGR_COLOR
#undef KF_BGR_COLOR
#endif
#endif


KeyviaButton::KeyviaButton(QWidget *parent)
    :QPushButton(parent)
{
    pImageOn = NULL;
    pImageLeave = NULL;
    pImageNoraml = NULL;
    connect(this,SIGNAL(clicked(bool)),this,SLOT(myPbtnClicked()));
}

KeyviaButton::~KeyviaButton()
{
    if (pImageOn != NULL)
        delete pImageOn;
    if(pImageLeave != NULL)
        delete pImageLeave;
}
void  KeyviaButton::setFocusIn()
{
    //重写进入事件

    if(pImageOn != NULL)
    {
        setIcon(QPixmap::fromImage(ImageOn));
        emit focusIn();
    }

}
void  KeyviaButton::setFocusOut()
{
    //重写离开事件
    if(pImageLeave != NULL)
    {
        setIcon(QPixmap::fromImage(ImageLeave));
        emit focusOut();
    }

}
bool KeyviaButton::setOnImage(QString *path)
{
    //设置进入图片
    QString pathName = *path;
    if(pImageOn != NULL)
    {
        delete pImageOn;
        pImageOn = NULL;
    }
    pImageOn = new QImage();
    if(pImageOn->load(pathName))
    {
#ifdef KF_BGR_COLOR
        ImageOn = pImageOn->rgbSwapped();
#else
        ImageOn = *pImageOn;
#endif
        return true;
    }
    else
    {
        qDebug() << "Selected file is not an image, please select another.";
        delete pImageOn;
        pImageOn = NULL;
        return false;
    }
}
bool KeyviaButton::setLeaveImage(QString *path)
{
    //设置离开动作图片
    QString pathName = *path;
    if(pImageLeave != NULL)
    {
        delete pImageLeave;
        pImageLeave = NULL;
    }
    pImageLeave = new QImage();
    if(pImageLeave->load(pathName))
    {
#ifdef KF_BGR_COLOR
        ImageLeave = pImageLeave->rgbSwapped();
#else
        ImageLeave = *pImageLeave;
#endif
        return true;
    }
    else
    {
        qDebug() << "Selected file is not an image, please select another.";
        delete pImageLeave;
        pImageLeave = NULL;
        return false;
    }
}
bool KeyviaButton::setNoramlImage(QString *path)
{
    //设置离开动作图片
    QString pathName = *path;
    if(pImageNoraml != NULL)
    {
        delete pImageNoraml;
        pImageNoraml = NULL;
    }
    pImageNoraml = new QImage();
    if(pImageNoraml->load(pathName))
    {
#ifdef KF_BGR_COLOR
        ImageNoraml = pImageNoraml->rgbSwapped();
#else
        ImageNoraml = *pImageNoraml;
#endif
        setIcon(QPixmap::fromImage(ImageNoraml));
        return true;
    }
    else
    {
        qDebug() << "Selected file is not an image, please select another.";
        delete pImageNoraml;
        pImageNoraml = NULL;
        return false;
    }
}
void  KeyviaButton::myPbtnClicked()
{
    setFocusIn();
}
