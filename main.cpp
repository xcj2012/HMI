#include "mainwindow.h"
#include <QApplication>
#include <stdio.h>
#include <stdlib.h>

#include "global/global.h"
#include "global/global.h"

#include "input/frmnum.h"
#include <QTranslator>
#define FRAMELESS
#ifdef  FRAMELESS
#define WINDOWFRAMELESS true
#else
#define WINDOWFRAMELESS false
#endif

class KeyviaDcp3App:public QApplication
{
    public:
    KeyviaDcp3App(int argc,char *argv[]):QApplication(argc,argv){}
public:
    virtual bool notify(QObject *receive, QEvent *event);
};




bool KeyviaDcp3App::notify(QObject *receive, QEvent *event)
{

    if((event->type() == QEvent::MouseMove)||(event->type() == QEvent::MouseButtonRelease)||(event->type() == QEvent::MouseButtonPress)||event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease)
    {
        if(event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease)
        {

        }

        if(stopRsponseALLEvent)
        {  
            return true;
        }
    }

   if(event->type() == QEvent::MouseMove)
   {

       emit ((MainWindow*)pKeyviaMainWindow)->plotSignalToTestPage();

       if(!bSKipRefreshLCDBackLightOffOnce)
          bRefreshLCDBackLightOffTimer = true;
//       else
//           bSKipRefreshLCDBackLightOffOnce=false;

       return QApplication::notify(receive,event);;
   }

    if(event->type() == QEvent::MouseButtonRelease)
    {
        if(bBackLightOff)
            return true;
    }
    else  if(event->type() == QEvent::KeyPress || event->type() == QEvent::KeyRelease)
    {

        if(event->type() == QEvent::KeyRelease)
        {
            if(!bSKipRefreshLCDBackLightOffOnce)
                bRefreshLCDBackLightOffTimer = true;
//            else
//                bSKipRefreshLCDBackLightOffOnce=false;

        }

        if(bBackLightOff)
            return true;

        QKeyEvent * ke = static_cast<QKeyEvent * > (event);
        if((ke->key()==Qt::Key_Return)&&(stopRsponseKeyEvent))
            return true;

    }
#ifdef Q_OS_WIN
    else if(event->type() == QEvent::FocusOut)
    {
        if(stopRsponseKeyEvent)
            return true;
    }
#endif
    return QApplication::notify(receive,event);
}
int main(int argc, char *argv[])
{

    QProcess ps;
    ps.start("ps -ef");
    if(ps.waitForFinished())//首先不能在升级时检查升级脚本
    {
        QByteArray result = ps.readAll();
        char temp[14];
        memset(temp,'\0',14);

        int DCP3online=0;

        for(int i=0;i<result.length()-4;i++)
        {
            memcpy(temp,result.data()+i,4);

            if(QString(temp)=="dcp3")
            {
                DCP3online++;
            }

        }

        if(DCP3online>1)
        {
            exit(0);
            return 0;
        }

    }


    KeyviaDcp3App a(argc, argv);

    QString l = QDir::currentPath() + "/config/db/wenquanyi.ttf";
    int id = QFontDatabase::addApplicationFont(l);

    QString msyh = QFontDatabase::applicationFontFamilies (id).at(0);
    QFont font(msyh,10);
    font.setPointSize(10);
    a.setFont(font);


    MainWindow *mainwindow = new MainWindow();

    mainwindow->show();
    return a.exec();
}
