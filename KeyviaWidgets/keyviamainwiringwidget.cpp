/*************************************************************************
*
*   KeyviaMainWiringWidget
*
*
*   软件模块：主接线图九宫格页面和子页面（MIMIC）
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
#include "keyviamainwiringwidget.h"
/*********************************************************************************************
*函数名 : KeyviaMainWiringWidget
*函数功能描述 : 构建九宫格页面和子页面
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaMainWiringWidget::KeyviaMainWiringWidget(QWidget *parent) :
    QWidget(parent)
{

    QVBoxLayout *mainVLayout = new QVBoxLayout(this);
    setContentsMargins(0,0,0,0);
    setGeometry(0,0,480,570);
    mainVLayout->setContentsMargins(0,0,0,0);
    setLayout(mainVLayout);

    mainVLayout->setSpacing(0);

    area = new QScrollArea(this);
    area->setWidgetResizable(false);

    QPalette pal_back(this->palette());
    pal_back.setColor(QPalette::Background,QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B));
    area->setPalette(pal_back);

    mainVLayout->addWidget(area);

    QWidget* contents = new QWidget(this);

    QHBoxLayout *contentsHlayout = new QHBoxLayout();
    contentsHlayout->setContentsMargins(0,0,0,0);
    contents->setLayout(contentsHlayout);

    contentsVlayout1 = new QVBoxLayout();
    contentsVlayout2 = new QVBoxLayout();
    contentsVlayout3 = new QVBoxLayout();


    contentsHlayout->setSizeConstraint(QLayout::SetMinimumSize);
    contentsHlayout->addLayout(contentsVlayout1);
    contentsHlayout->addLayout(contentsVlayout2);
    contentsHlayout->addLayout(contentsVlayout3);

    //底部滑动条关闭
    area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    //右侧增宽滑动条的宽度
    area->verticalScrollBar()->setStyleSheet("QScrollBar:vertical {"
                                              "width: 45px;"
                                              "}");
    area->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    area->setWidget(contents);
    area->installEventFilter(this);
    mainwirewidget3 = new MainWirieFram(this);

    mainVLayout->addWidget(mainwirewidget3);

    showMenuWire();

    currentMimic = 0;
    bShowThisFristTime=false;
    connect(mainwirewidget3->pBtnCancle,SIGNAL(clicked()),this,SLOT(showMimicList()));
    connect(mainwirewidget3->pBtnLeft,SIGNAL(clicked()),this,SLOT(showPreWire()));
    connect(mainwirewidget3->pBtnRight,SIGNAL(clicked()),this,SLOT(showNextWire()));
    connect(mainwirewidget3->pBtnSave,SIGNAL(clicked()),this,SLOT(changeMimicInUse()));
    connect(mainwirewidget3->pBtnDel,SIGNAL(clicked()),this,SLOT(delMimicFile()));
    connect(mainwirewidget3->notebox,SIGNAL(dialogClosed()),this,SLOT(refreshWire()));

    connect(this,SIGNAL(disableReturnKeyToKeyviaFrameBase()),(KeyviaFrameBase*)(this->parentWidget()->parentWidget()),SLOT(disableReturnKey()));
    connect(this,SIGNAL(enableReturnKeyToKeyviaFrameBase()),(KeyviaFrameBase*)(this->parentWidget()->parentWidget()),SLOT(enableReturnKey()));

    connect((KeyviaFrameBase*)(this->parentWidget()->parentWidget()),SIGNAL(enableReturnKeyDone()),this,SLOT(ReturnKeyStatusEnable()));
    connect((KeyviaFrameBase*)(this->parentWidget()->parentWidget()),SIGNAL(disableReturnKeyDone()),this,SLOT(ReturnKeyStatusDisable()));

    connect(this,SIGNAL(saveCurrentMimicInUse()),this,SLOT(saveCurrentUseMimic()));
}
/*********************************************************************************************
*函数名 : ~KeyviaMainWiringWidget
*函数功能描述 : 析构时删除按钮
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaMainWiringWidget::~KeyviaMainWiringWidget()
{
    for(int i=0;i<pBtnMimicsList.size();i++)
    {
        QPushButton *pbtn =pBtnMimicsList.at(i);
        if(pbtn!=NULL)
            delete pbtn;
    }
    deleteLater();
}
/*********************************************************************************************
*函数名 : setButtonBackImageNoFlue
*函数功能描述 : 处理九宫格背景图（弃用）
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::setButtonBackImageNoFlue(QPushButton *button,QString image,int sizeW, int sizeH)
{

    //163,163为原始分辨率，这里稍做了调整。
    QIcon *  iconTemp = new QIcon();
    QPixmap pixmapState2_1 ;

    QImage *qImageState2_1 = new QImage();

    if(qImageState2_1->load(image))
    {
        KeyviaDebug() << "loading";

#ifdef KF_BGR_COLOR
        pixmapState2_1=QPixmap::fromImage(qImageState2_1->rgbSwapped());
#else
        pixmapState2_1=QPixmap::fromImage(*qImageState2_1);
#endif
    }

    iconTemp->addPixmap(pixmapState2_1,QIcon::Normal);

    button->setIcon(*iconTemp);
    button->setIconSize(QSize(sizeW,sizeH));
    button->resize(QSize(sizeW,sizeH));
    button->setStyleSheet("QPushButton{background:grey};QPushButton:focus{border: 5px solid red;}");
    delete iconTemp;
    delete qImageState2_1;

}
/*********************************************************************************************
*函数名 : setButtonBackImage
*函数功能描述 : 显示九宫格背景图
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::setButtonBackImage(QPushButton *button,QString image,int sizeW, int sizeH)
{
    QPixmap PixmapBackGroudMimic;
    QImage  ImageBackGround;


    QFile pngtemp(image);
    QByteArray pngTemp;
    pngtemp.open(QIODevice::ReadOnly);
    pngTemp=pngtemp.readAll();
    pngtemp.close();

#ifdef KF_BGR_COLOR
    if(ImageBackGround.loadFromData(pngTemp))
#else
    if(ImageBackGround.load(image))
#endif
    {
        button->setFixedSize(sizeW,sizeH);

#ifdef KF_BGR_COLOR
        PixmapBackGroudMimic=QPixmap::fromImage(ImageBackGround.rgbSwapped().scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(sizeW,sizeH,Qt::KeepAspectRatio,Qt::SmoothTransformation));
#else
        PixmapBackGroudMimic=QPixmap::fromImage(ImageBackGround.scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(sizeW,sizeH,Qt::KeepAspectRatio,Qt::SmoothTransformation));

#endif
    }
    pBtnQPixmapList.append(PixmapBackGroudMimic);
    QPalette pal_back(this->palette());
    pal_back.setBrush(QPalette::Button,QBrush(PixmapBackGroudMimic));
    button->setAutoFillBackground(true);
    button->setPalette(pal_back);
#ifdef Q_OS_WIN
    button->setFlat(true);
#endif
    QFont ft;
    ft.setPointSize(8);
    button->setFont(ft);

}
/*********************************************************************************************
*函数名 : setButtonBackImage
*函数功能描述 : 处理图片，当有新图片时生成thumb图片，加快速度
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::showMenuWire()
{
    currentMimic = 0;
    pBtnMimicsList.clear();
    QLayoutItem * child;
    while((child = contentsVlayout1->takeAt(0)) != 0)
    {
        if(child->widget())
        {
            child->widget()->setParent(NULL);
        }
        delete child;
    }
    while((child = contentsVlayout2->takeAt(0)) != 0)
    {
        if(child->widget())
        {
            child->widget()->setParent(NULL);
        }
        delete child;
    }
    while((child = contentsVlayout3->takeAt(0)) != 0)
    {
        if(child->widget())
        {
            child->widget()->setParent(NULL);
        }
        delete child;
    }
    int currentContentV = 0;
    int n=0;

    pBtnQPixmapList.clear();

    foreach(QString mimicFile, sMimicNamesList)
    {

        QPushButton *pbtn = new QPushButton(area);
        pBtnMimicsList.append(pbtn);

        QFile pngtemp(QDir::currentPath()+ "/" +(QString)CONFIG_MIMIC_PATH+mimicFile+".PNG");

        if(pngtemp.exists())
        {
            if(reducePngFileSize(QDir::currentPath()+ "/" +(QString)CONFIG_MIMIC_PATH+mimicFile))
                setButtonBackImage(pbtn,QDir::currentPath()+ "/" +(QString)CONFIG_MIMIC_PATH+mimicFile+".thumb.png",144,192);
            else
                setButtonBackImage(pbtn,QDir::currentPath()+ "/" +(QString)CONFIG_MIMIC_PATH+mimicFile+".PNG",144,192);
        }

        else
        {
            if(reducePngFileSize(QDir::currentPath()+ "/" +(QString)CONFIG_MIMIC_PATH+mimicFile))
                setButtonBackImage(pbtn,QDir::currentPath()+ "/" +(QString)CONFIG_MIMIC_PATH+mimicFile+".thumb.png",144,192);
            else
                setButtonBackImage(pbtn,QDir::currentPath()+ "/" +(QString)CONFIG_MIMIC_PATH+mimicFile+".png",144,192);
        }



        pbtn->setText(mimicFile);
        currentContentV %=3;
        if (0 == currentContentV )
            contentsVlayout1->addWidget(pbtn);
        else if(1 == currentContentV )
            contentsVlayout2->addWidget(pbtn);
        else if(2 == currentContentV )
            contentsVlayout3->addWidget(pbtn);
        currentContentV ++;

        connect(pbtn,SIGNAL(pressed()),this,SLOT(showWire3()));
        pbtn->setObjectName(QString::number(n));
        pbtn->installEventFilter(this);
        n++;

        QCoreApplication::processEvents(QEventLoop::AllEvents, 10);



    }
    for(int ii=0;ii<pBtnMimicsList.size()-1;ii++)
    {
        setTabOrder(pBtnMimicsList[ii],pBtnMimicsList[ii+1]);
    }
    setTabOrder(pBtnMimicsList[pBtnMimicsList.size()-1],pBtnMimicsList[0]);

    markCurrentMimic();
    markFocusMimic();
    contentsVlayout1->addStretch();
    contentsVlayout2->addStretch();
    contentsVlayout3->addStretch();

    mainwirewidget3->setVisible(false);
    area->setVisible(true);
}
/*********************************************************************************************
*函数名 : eventFilter
*函数功能描述 : 1、当被选中后，设置不同的字体 2、当按回车后进入对应的主接线图
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool KeyviaMainWiringWidget::eventFilter(QObject *obj, QEvent *event)
{

    if(obj==area)
    {
        if((event->type() == QEvent::KeyRelease)&&(area->hasFocus()))
        {
            QKeyEvent * ke = static_cast<QKeyEvent * > (event);
            switch(ke->key())
            {
            case Qt::Key_Return://数字键盘的Enter键
                if(pBtnMimicsList.length()>0)
                {
                    emit pBtnMimicsList.at(0)->click();
                }
                break;
            case Qt::Key_Right:
                if(currentMimic==0)
                {
                    if(pBtnMimicsList.length()>1)
                    {
                        area->clearFocus();
                        pBtnMimicsList.at(1)->setFocus();
                        currentMimic=1;
                    }
                }
                break;
            case Qt::Key_Left:
                break;
            default:
                break;

            }
        }
        else if(event->type()==QEvent::FocusIn)
        {
            if(pBtnMimicsList.length()>0)
            {
                currentMimic=0;
                markFocusMimic(0);
            }
        }

        else if(event->type()==QEvent::FocusOut)
                {
                }
    }
    else
    {

    if(event->type()==QEvent::FocusIn)
    {
        currentMimic=obj->objectName().toInt();
        markFocusMimic(currentMimic);
    }
    }

    return QWidget::eventFilter(obj,event);
}
/*********************************************************************************************
*函数名 : reducePngFileSize
*函数功能描述 : 生成thumb文件，加快加载速度
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool  KeyviaMainWiringWidget::reducePngFileSize(QString path)
{
    int sizeW=144,sizeH=192;

    QString pngTimeFileSrcStr=path+".PNG";
    QString pngthumbFileStr=path+".thumb.png";


    if(!QFile(pngTimeFileSrcStr).exists())
    {
       pngTimeFileSrcStr=path+".png";
    }


    QFileInfo png_temp_Info(pngTimeFileSrcStr);
    QString modify_time_Date =png_temp_Info.lastModified().toString("yyyyMMddhhmmss");

    QFile pngtimefile(path+"/modifytime");

    QFile pngthumbfile(pngthumbFileStr);
    if(!pngthumbfile.exists())
    {

        pngtimefile.open(QIODevice::ReadWrite);
        pngtimefile.write(modify_time_Date.toLatin1());
        pngtimefile.close();

        QImage pngTimeFileSrcQImage;
        QPixmap pngTimeFileSrcQPixmap;
        if(pngTimeFileSrcQImage.load(pngTimeFileSrcStr))
        {
            pngTimeFileSrcQPixmap=QPixmap::fromImage(pngTimeFileSrcQImage.scaled(pngTimeFileSrcQImage.width(),pngTimeFileSrcQImage.height()).scaled(sizeW,sizeH,Qt::KeepAspectRatio,Qt::SmoothTransformation));
            pngTimeFileSrcQPixmap.save(pngthumbFileStr);
            pngtimefile.open(QIODevice::ReadWrite);
            pngtimefile.write(modify_time_Date.toLatin1());
            pngtimefile.close();
        }
        else
        {
            return false;
        }
    }
    else
    {

       if(pngtimefile.exists())
       {
           QFileInfo png_thumb_temp_Info(pngthumbFileStr);
           QString modify_thumb_time_Date =png_thumb_temp_Info.lastModified().toString("yyyyMMddhhmmss");

           QFileInfo pngtimefileInfo(path+"/modifytime");
           QString   png_file_time_Date =pngtimefileInfo.lastModified().toString("yyyyMMddhhmmss");

           pngtimefile.open(QIODevice::ReadOnly);
           QString smallpngTimeRecord=pngtimefile.readAll();
           pngtimefile.close();

           if((modify_time_Date!=smallpngTimeRecord)||(modify_thumb_time_Date!=png_file_time_Date))
           {
               QImage pngTimeFileSrcQImage;
               QPixmap pngTimeFileSrcQPixmap;
               if(pngTimeFileSrcQImage.load(pngTimeFileSrcStr))
               {
                   pngTimeFileSrcQPixmap=QPixmap::fromImage(pngTimeFileSrcQImage.scaled(pngTimeFileSrcQImage.width(),pngTimeFileSrcQImage.height()).scaled(sizeW,sizeH,Qt::KeepAspectRatio,Qt::SmoothTransformation));
                   pngTimeFileSrcQPixmap.save(pngthumbFileStr);
                   pngtimefile.open(QIODevice::ReadWrite);
                   pngtimefile.write(modify_time_Date.toLatin1());
                   pngtimefile.close();
               }
               else
               {
                   return false;
               }
           }

       }
       else
       {
           QImage pngTimeFileSrcQImage;
           QPixmap pngTimeFileSrcQPixmap;
           if(pngTimeFileSrcQImage.load(pngTimeFileSrcStr))
           {
               pngTimeFileSrcQPixmap=QPixmap::fromImage(pngTimeFileSrcQImage.scaled(pngTimeFileSrcQImage.width(),pngTimeFileSrcQImage.height()).scaled(sizeW,sizeH,Qt::KeepAspectRatio,Qt::SmoothTransformation));
               pngTimeFileSrcQPixmap.save(pngthumbFileStr);

               pngtimefile.open(QIODevice::ReadWrite);
               pngtimefile.write(modify_time_Date.toLatin1());
               pngtimefile.close();
           }
           else
           {
               return false;
           }
       }
    }

 return true;
}
/*********************************************************************************************
*函数名 : showMimicList
*函数功能描述 : 显示九宫格
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::showMimicList()
{
    mainwirewidget3->notebox->hide();
    mainwirewidget3->bshowNoteBox=false;
    sleep(200);
    mainwirewidget3->setVisible(false);
    markFocusMimic();
    markCurrentMimic();

    area->setVisible(true);
}
/*********************************************************************************************
*函数名 : showWire3
*函数功能描述 : 显示子页面
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::showWire3()
{

    mainwirewidget3->setVisible(true);
    QPushButton * pbtn;
    int i = 0;
    bool bsendisMimic = false;
    foreach(pbtn,pBtnMimicsList)
    {
        if(( QPushButton * )sender() == pbtn)
        {
            bsendisMimic = true;
            break;
        }
        i++;
    }
    if(bsendisMimic)
        currentMimic = i;
    QString str = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH + sMimicNamesList.at(currentMimic)+".PNG";
    QFile pngtemp(str);
    if(!pngtemp.exists())
            str = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH + sMimicNamesList.at(currentMimic)+".png";
    mainwirewidget3->loadMainBmp(&(str));
    mainwirewidget3->showMainName(sMimicNamesList.at(currentMimic));
    if (currentMimic == 0)
    {
        if(mainwirewidget3->pBtnLeft->isEnabled())
            mainwirewidget3->pBtnLeft->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnLeft->isEnabled())
            mainwirewidget3->pBtnLeft->setEnabled(true);
    }
    if (currentMimic == sMimicNamesList.length()-1)
    {
        if(mainwirewidget3->pBtnRight->isEnabled())
            mainwirewidget3->pBtnRight->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnRight->isEnabled())
            mainwirewidget3->pBtnRight->setEnabled(true);
    }
    if (sMimicNamesList.at(currentMimic) == strCurrentMimicName)
    {
        if(mainwirewidget3->pBtnSave->isEnabled())
            mainwirewidget3->pBtnSave->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnSave->isEnabled())
            mainwirewidget3->pBtnSave->setEnabled(true);
    }


    if(1 >= sMimicNamesList.length()|| sMimicNamesList.at(currentMimic) == strCurrentMimicName)
    {
        if(mainwirewidget3->pBtnDel->isEnabled())
            mainwirewidget3->pBtnDel->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnDel->isEnabled())
            mainwirewidget3->pBtnDel->setEnabled(true);
    }
    area->setVisible(false);

    mainwirewidget3->pBtnCancle->setFocus();

}
/*********************************************************************************************
*函数名 : refreshWire
*函数功能描述 : 刷新当前子页面
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::refreshWire()
{
    mainwirewidget3->showMainName(sMimicNamesList.at(currentMimic));
}
/*********************************************************************************************
*函数名 : showPreWire
*函数功能描述 : 显示上一个页面
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::showPreWire()
{
    mainwirewidget3->notebox->hide();
    mainwirewidget3->bshowNoteBox=false;
    if(currentMimic < 0 || currentMimic==0 || currentMimic >= sMimicNamesList.length())
        currentMimic = 0;
    else
        currentMimic--;

    mainwirewidget3->setVisible(true);

    QString str = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH + sMimicNamesList.at(currentMimic)+".PNG";
    QFile pngtemp(str);
    if(!pngtemp.exists())
            str = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH + sMimicNamesList.at(currentMimic)+".png";
    mainwirewidget3->loadMainBmp(&(str));
    mainwirewidget3->showMainName(sMimicNamesList.at(currentMimic));
    area->setVisible(false);

    if (currentMimic == 0)
    {
        if(mainwirewidget3->pBtnLeft->isEnabled())
            mainwirewidget3->pBtnLeft->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnLeft->isEnabled())
            mainwirewidget3->pBtnLeft->setEnabled(true);
    }
    if (currentMimic == sMimicNamesList.length()-1)
    {
        if(mainwirewidget3->pBtnRight->isEnabled())
            mainwirewidget3->pBtnRight->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnRight->isEnabled())
            mainwirewidget3->pBtnRight->setEnabled(true);
    }

    if (sMimicNamesList.at(currentMimic) == strCurrentMimicName)
    {
        if(mainwirewidget3->pBtnSave->isEnabled())
            mainwirewidget3->pBtnSave->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnSave->isEnabled())
            mainwirewidget3->pBtnSave->setEnabled(true);
    }

    if(1 >= sMimicNamesList.length()|| sMimicNamesList.at(currentMimic) == strCurrentMimicName)
    {
        if(mainwirewidget3->pBtnDel->isEnabled())
            mainwirewidget3->pBtnDel->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnDel->isEnabled())
            mainwirewidget3->pBtnDel->setEnabled(true);
    }

}
/*********************************************************************************************
*函数名 : showPreWire
*函数功能描述 : 显示下一个页面
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::showNextWire()
{

    mainwirewidget3->notebox->hide();
    mainwirewidget3->bshowNoteBox=false;
    if(currentMimic < 0 || currentMimic==sMimicNamesList.length()-1 || currentMimic >= sMimicNamesList.length())
        currentMimic = sMimicNamesList.length()-1;
    else
        currentMimic++;

    mainwirewidget3->setVisible(true);

    QString str = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH + sMimicNamesList.at(currentMimic)+".PNG";
    QFile pngtemp(str);
    if(!pngtemp.exists())
        str = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH + sMimicNamesList.at(currentMimic)+".png";
    mainwirewidget3->loadMainBmp(&(str));
    mainwirewidget3->showMainName(sMimicNamesList.at(currentMimic));
    area->setVisible(false);
    if (currentMimic == 0)
    {
        if(mainwirewidget3->pBtnLeft->isEnabled())
            mainwirewidget3->pBtnLeft->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnLeft->isEnabled())
            mainwirewidget3->pBtnLeft->setEnabled(true);
    }
    if (currentMimic == sMimicNamesList.length()-1)
    {
        if(mainwirewidget3->pBtnRight->isEnabled())
            mainwirewidget3->pBtnRight->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnRight->isEnabled())
            mainwirewidget3->pBtnRight->setEnabled(true);
    }

    if (sMimicNamesList.at(currentMimic) == strCurrentMimicName)
    {
        if(mainwirewidget3->pBtnSave->isEnabled())
            mainwirewidget3->pBtnSave->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnSave->isEnabled())
            mainwirewidget3->pBtnSave->setEnabled(true);
    }

    if(1 >= sMimicNamesList.length()|| sMimicNamesList.at(currentMimic) == strCurrentMimicName)
    {
        if(mainwirewidget3->pBtnDel->isEnabled())
            mainwirewidget3->pBtnDel->setEnabled(false);
    }
    else
    {
        if(!mainwirewidget3->pBtnDel->isEnabled())
            mainwirewidget3->pBtnDel->setEnabled(true);
    }

}
/*********************************************************************************************
*函数名 : getMimicNames
*函数功能描述 : 扫描文件夹，生成九宫格
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::getMimicNames(QString path)
{
    sMimicNamesList.clear();
    QDir dir(path);

    QStringList filters;
    filters << (QString)CONFIG_MIMICNAME_TITLE+"*";
    dir.setNameFilters(filters);
    dir.setSorting(QDir::Name);
    dir.setFilter(QDir::Dirs|QDir::NoSymLinks);

    foreach(QFileInfo item, dir.entryInfoList())
    {
        QString name = item.filePath();
        sMimicNamesList.append(name);
    }
}
/*********************************************************************************************
*函数名 : ReturnKeyStatusEnable
*函数功能描述 : 槽函数，当上级页面启用返回按钮时，置位
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::ReturnKeyStatusEnable()
{
    ReturnKeyStatus=true;

}
/*********************************************************************************************
*函数名 : ReturnKeyStatusDisable
*函数功能描述 : 槽函数，当上级页面禁用返回按钮时，置位
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::ReturnKeyStatusDisable()
{
    ReturnKeyStatus=false;

}
/*********************************************************************************************
*函数名 : changeMimicInUse
*函数功能描述 : 切换当前使用的主接线图
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::changeMimicInUse()
{
#ifdef Q_OS_WIN

    NoteBox(tr(""),tr("Can Not Set In Windows"),this,QMessageBox::Information);

    return;
#endif

    ReturnKeyStatus=true;
    emit disableReturnKeyToKeyviaFrameBase();

    int count=0;
    while((ReturnKeyStatus)&&(count<1000))
    {
        QTime delayTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }
        count++;
    }
    if(count>900)
    {
        NoteBox(tr(""),tr("err when disable returnkey"),this,QMessageBox::Information);
        return;
    }
    if(0 != QMessageBox::question(this,NULL,tr("Use Current Mimic?"),tr("OK") , tr("Cancel")) )
    {
        ReturnKeyStatus=false;
        emit enableReturnKeyToKeyviaFrameBase();
        count=0;
        while((!ReturnKeyStatus)&&(count<1000))
        {
            QTime delayTime = QTime::currentTime().addMSecs(2);
            while( QTime::currentTime() < delayTime)
            {
                QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
            }
            count++;
        }
        if(count>900)
        {
            NoteBox(tr(""),tr("err when enable returnkey"),this,QMessageBox::Information);
            return;
        }
        return;
    }
    ReturnKeyStatus=false;
    emit enableReturnKeyToKeyviaFrameBase();
    count=0;
    while((!ReturnKeyStatus)&&(count<1000))
    {
        QTime delayTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }
        count++;
    }
    if(count>900)
    {
        NoteBox(tr(""),tr("err when enable returnkey"),this,QMessageBox::Information);
        return;
    }

    strCurrentMimicName = sMimicNamesList.at(currentMimic);

    markCurrentMimic();

    mainwirewidget3->pBtnSave->setEnabled(false);
    mainwirewidget3->pBtnDel->setEnabled(false);
    QString filePath =  QDir::currentPath() +"/" + CONFIG_MIMIC_PATH + "currentUseMimic.ind";
    QSettings   *currentUseMimicini = new QSettings(filePath,QSettings::IniFormat);
    currentUseMimicini->beginGroup("CurrentMimic");
    currentUseMimicini->setValue("MimicName",strCurrentMimicName);
    currentUseMimicini->endGroup();
    delete currentUseMimicini;

    markCurrentMimic();

    QDir dir("/usr/mmcblk1p6/");
    if(dir.exists())
    {
        filePath =  "/usr/mmcblk1p6/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "currentUseMimic.ind";
        QSettings   *currentUseMimicini2 = new QSettings(filePath,QSettings::IniFormat);
        currentUseMimicini2->beginGroup("CurrentMimic");
        currentUseMimicini2->setValue("MimicName",strCurrentMimicName);
        currentUseMimicini2->endGroup();
        delete currentUseMimicini2;
    }
    else
    {
        filePath =  "/usr/mmcblk1p7/"+QDir::currentPath() + "/" +CONFIG_MIMIC_PATH + "currentUseMimic.ind";
        QSettings   *currentUseMimicini2 = new QSettings(filePath,QSettings::IniFormat);
        currentUseMimicini2->beginGroup("CurrentMimic");
        currentUseMimicini2->setValue("MimicName",strCurrentMimicName);
        currentUseMimicini2->endGroup();
        delete currentUseMimicini2;
    }

    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE,LOG_INDEX_BASE+98,QString(strCurrentMimicName+" ").toUtf8(),LOG_INDEX_BASE+99));


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+97,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);


}
/*********************************************************************************************
*函数名 : markCurrentMimic
*函数功能描述 : 聚焦当前使用的主接线图（在九宫格上）
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::markCurrentMimic()
{
    QFont font;
    font.setPointSize(10);

    QFont font2;
    font2.setPointSize(7);


    for(int i = 0 ; (i <  sMimicNamesList.length())|| (i <  pBtnMimicsList.length()); i++)
    {

        if(sMimicNamesList.at(i) == strCurrentMimicName)
        {
            pBtnMimicsList.at(i)->setText("\n\n\n\n√\n"+sMimicNamesList.at(i));
            pBtnMimicsList.at(i)->setFont(font);

            QPalette paletteTemp(this->palette());
            paletteTemp = pBtnMimicsList.at(i)->palette();
            paletteTemp.setColor(QPalette::ButtonText,COLOR_MIMIC_IN_USE);
            pBtnMimicsList.at(i)->setPalette(paletteTemp);

        }
        else
        {
            pBtnMimicsList.at(i)->setText("\n\n\n\n\n\n\n"+sMimicNamesList.at(i));
            pBtnMimicsList.at(i)->setFont(font2);

            QPalette paletteTemp(this->palette());
            paletteTemp = pBtnMimicsList.at(i)->palette();
            paletteTemp.setColor(QPalette::ButtonText,COLOR_MIMIC_NO_USE);
            pBtnMimicsList.at(i)->setPalette(paletteTemp);
        }

    }

}
/*********************************************************************************************
*函数名 : markFocusMimic
*函数功能描述 : 聚焦当前使用的主接线图（显示红框）
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::markFocusMimic()
{
    QPalette paletteTemp(this->palette());

    for(int i = 0 ; (i <  sMimicNamesList.length())||(i <  pBtnMimicsList.length()); i++)
    {

        paletteTemp = pBtnMimicsList.at(i)->palette();
        if(i == currentMimic)
        {

            QPixmap temp;
            temp=pBtnQPixmapList.at(i);

            QPainter painter(&temp);
            painter.setPen(QPen(Qt::blue, 5, Qt::SolidLine, Qt::RoundCap));
            painter.drawRect(QRect(2, 2, pBtnQPixmapList.at(i).width()-6, pBtnQPixmapList.at(i).height()+5));
            painter.end();


            QPalette pal_back(this->palette());
            pal_back.setBrush(QPalette::Button,QBrush(temp));
            pBtnMimicsList.at(i)->setAutoFillBackground(true);
            pBtnMimicsList.at(i)->setPalette(pal_back);

        }
        else
        {
        }
        QPalette pal_back(this->palette());
        pal_back.setBrush(QPalette::Button,QBrush(pBtnQPixmapList.at(i)));
        pBtnMimicsList.at(i)->setAutoFillBackground(true);
        pBtnMimicsList.at(i)->setPalette(pal_back);

    }

}
/*********************************************************************************************
*函数名 : markFocusMimic
*函数功能描述 : 聚焦当前使用的主接线图（标记红框）
*函数参数 : number，聚焦到第number个主接线图上
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::markFocusMimic(int number)
{

    for(int i = 0 ; (i <  sMimicNamesList.length())||(i <  pBtnMimicsList.length()); i++)
    {
        QPalette pal_back(this->palette());
        pal_back.setBrush(QPalette::Button,QBrush(pBtnQPixmapList.at(i)));
        pBtnMimicsList.at(i)->setAutoFillBackground(true);
        pBtnMimicsList.at(i)->setPalette(pal_back);
    }


    QPixmap temp;
    temp=pBtnQPixmapList.at(number);

    QPainter painter(&temp);
    painter.setPen(QPen(Qt::blue, 3, Qt::SolidLine, Qt::RoundCap));
    painter.drawRect(QRect(2, 2, pBtnQPixmapList.at(number).width()-6, pBtnQPixmapList.at(number).height()+10));
    painter.end();


    QPalette pal_back(this->palette());
    pal_back.setBrush(QPalette::Button,QBrush(temp));
    pBtnMimicsList.at(number)->setAutoFillBackground(true);
    pBtnMimicsList.at(number)->setPalette(pal_back);

    markCurrentMimic();



}
void  KeyviaMainWiringWidget::saveCurrentUseMimic()
{

}
/*********************************************************************************************
*函数名 : deleteDir
*函数功能描述 : 删除文件夹（删除主接线图）
*函数参数 :
*函数返回值 : bool
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool KeyviaMainWiringWidget::deleteDir(const QString &dirName)
{
    QDir directory(dirName);
    if (!directory.exists())
    {
        return true;
    }


    QString srcPath = QDir::toNativeSeparators(dirName);
    if (!srcPath.endsWith(QDir::separator()))
        srcPath += QDir::separator();


    QStringList fileNames = directory.entryList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden);
    bool error = false;
    for (QStringList::size_type i=0; i != fileNames.size(); ++i)
    {
        QString filePath = srcPath + fileNames.at(i);
        QFileInfo fileInfo(filePath);
        if (fileInfo.isFile() || fileInfo.isSymLink())
        {
            QFile::setPermissions(filePath, QFile::WriteOwner);
            if (!QFile::remove(filePath))
            {
                KeyviaDebug() << "remove file" << filePath << " faild!";
                error = true;
            }
        }
        else if (fileInfo.isDir())
        {
            if (!deleteDir(filePath))
            {
                error = true;
            }
        }
    }


    if (!directory.rmdir(QDir::toNativeSeparators(directory.path())))
    {
        KeyviaDebug() << "remove dir" << directory.path() << " faild!";
        error = true;
    }
    return !error;
}
/*********************************************************************************************
*函数名 : deleteDir
*函数功能描述 : 删除主接线图文件（删除主接线图）
*函数参数 :
*函数返回值 : bool
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::delMimicFile()
{

#ifdef Q_OS_WIN

    NoteBox(tr(""),tr("Can Not Set In Windows"),this,QMessageBox::Information);

    return;
#endif

    ReturnKeyStatus=true;
    emit disableReturnKeyToKeyviaFrameBase();

    int count=0;
    while((ReturnKeyStatus)&&(count<1000))
    {
        QTime delayTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }
        count++;
    }
    if(count>900)
    {
        NoteBox(tr(""),tr("err when disable returnkey"),this,QMessageBox::Information);
        return;
    }

    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {

        return;
    }

    ReturnKeyStatus=false;
    emit enableReturnKeyToKeyviaFrameBase();
    count=0;
    while((!ReturnKeyStatus)&&(count<1000))
    {
        QTime delayTime = QTime::currentTime().addMSecs(2);
        while( QTime::currentTime() < delayTime)
        {
            QCoreApplication::processEvents(QEventLoop::AllEvents, 1);
        }
        count++;
    }
    if(count>900)
    {
        NoteBox(tr(""),tr("err when enable returnkey"),this,QMessageBox::Information);
        return;
    }

    QString str = (QString)CONFIG_MIMIC_PATH + sMimicNamesList.at(currentMimic);

    QString strDelFolder    = QDir::currentPath()+"/mimic/" +(QString)sMimicNamesList.at(currentMimic);
    QString strDelFile2    = QDir::currentPath()+"/mimic/" +(QString)sMimicNamesList.at(currentMimic)+".PNG";
    QFile pngtemp(strDelFile2);
    if(!pngtemp.exists())
        strDelFile2 = QDir::currentPath()+"/mimic/" +(QString)sMimicNamesList.at(currentMimic)+".png";
    deleteDir(strDelFolder);

    sMimicNamesList.removeAt(currentMimic);
    currentMimic--;
    emit mainwirewidget3->pBtnLeft->clicked();
    QFile::remove(strDelFile2);
}
/*********************************************************************************************
*函数名 : receiveKeyEvent
*函数功能描述 :处理回车按键
*函数参数 :
*函数返回值 : bool
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaMainWiringWidget::receiveKeyEvent(input_event ev)
{

    if(!this->area->isVisible())
        return;
    if(ev.value != 0) return ;
    if(ev.type != 1) return;

    switch(ev.code)
    {
    case KEY_F1:
        break;
    case KEY_F2:
        break;
    case KEY_F3:
        break;
    case KEY_F4:
        break;
    case KEY_STOP:
        break;
    case KEY_OPEN:
        break;
    case KEY_CHANNELUP:
        break;
    case KEY_CHANNELDOWN:
        break;
    case KEY_LEFT:
        break;
    case KEY_RIGHT:
        break;
    case KEY_UP:
        break;
    case KEY_DOWN:
        break;
    case KEY_ENTER:
        if(this->pBtnMimicsList.at(currentMimic)->hasFocus())
           emit this->pBtnMimicsList.at(currentMimic)->pressed();
        break;

    case KEY_FRAMEBACK:

        break;
    case KEY_TAB:

        break;
    default:
        return;
    }
}
bool KeyviaMainWiringWidget::event(QEvent *e)
{

   if(e->type() == QEvent::KeyRelease)
    {
        QKeyEvent * ke = static_cast<QKeyEvent * > (e);
        switch(ke->key())
        {
        case Qt::Key_ChannelUp:
            break;
        case Qt::Key_ChannelDown:
            break;
        case Qt::Key_Tab://数字键盘的Tab键
            break;
        case Qt::Key_Return://数字键盘的Enter键
        case Qt::Key_Enter://Enter键
            break;
        case Qt::Key_Stop:
            break;
        case Qt::Key_Open:
            break;
        default:
            break;
        }
    }

    return QWidget::event(e);
}
