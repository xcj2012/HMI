#include "keyvialabel.h"

KeyviaLabel::KeyviaLabel(QWidget *parent) :
    QLabel(parent)
{

    offsetx = 0;
    offsety = 0;
    myTimerId = 0;
    scrooltime_ms = 400;

    mode = SCROOLMODE_ONE_HEAD;
    direction = SCROOLDIRECTION_LEFT;
    scroolflag = false;

    setFocusPolicy(Qt::ClickFocus);
    setStyleSheet("background:transparent;border-width:0;border-style:outset");

    pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(timeDone()));
    pTimer->stop();
}

void  KeyviaLabel::paintEvent(QPaintEvent *e )
{
    (void)e;
    QPainter painter(this);
    int textWidth = fontMetrics().width(text());
    int textHeight = fontMetrics().height();
    if (textWidth < 1)
        return;
    int x = offsetx;
    int y = offsety;
    switch(mode)
    {
    case SCROOLMODE_NOSPACE:
    {
        scroolflag = true;
        if(SCROOLDIRECTION_LEFT == direction)
        {
                while (x < width()) {
                    //字符长长度不够时自动重复
                    painter.drawText(x, 0, textWidth, height(),
                    Qt::AlignLeft | Qt::AlignVCenter, text());
                    x += textWidth; //向右侧补一个长度
                }
        }
        else if(SCROOLDIRECTION_RIGHT == direction)
        {
                while (x > (0-textWidth)) {
                    //字符长长度不够时自动重复
                    painter.drawText(x, 0, textWidth, height(),
                    Qt::AlignLeft | Qt::AlignVCenter, text());
                    x -= textWidth; //向左侧补一个长度
                }
        }
        else if(SCROOLDIRECTION_DOWN == direction)
        {
                while (y > (0-textHeight)) {
                    //字符长长度不够时自动重复
                    painter.drawText(0, y, textWidth, textHeight,
                    Qt::AlignHCenter | Qt::AlignVCenter, text());
                    y -= textHeight; //向上侧补一个长度
                }
        }
        else if(SCROOLDIRECTION_UP == direction)
        {
                while (y < height()) {
                    //字符长长度不够时自动重复
                    painter.drawText(0, y, textWidth, textHeight,
                    Qt::AlignHCenter | Qt::AlignVCenter, text());
                    y += textHeight; //向下侧补一个长度
                }
        }

    }
        break;
    case SCROOLMODE_AUTO:
    {
        scroolflag = true;
        painter.drawText(x, y, textWidth, height(),
                Qt::AlignLeft | Qt::AlignVCenter, text());
    }
        break;
    case SCROOLMODE_NO:
    {
        scroolflag = false;
        painter.drawText(0, 0, textWidth, height(),
                Qt::AlignLeft | Qt::AlignVCenter, text());
    }
        break;
    case SCROOLMODE_OVERFLOW:
    case SCROOLMODE_ONE_TAIL:
    case SCROOLMODE_ONE_HEAD:
    {
        scroolflag = true;
        if(SCROOLDIRECTION_LEFT == direction ||
                SCROOLDIRECTION_RIGHT == direction)
        {
            if(textWidth < width()+4)
            {
                scroolflag = false;
                painter.drawText(x, y, width(), height(),
                                 Qt::AlignHCenter | Qt::AlignVCenter, text());
            }
            else
            {
                scroolflag = true;
                painter.drawText(x, y, textWidth, height(),
                                 Qt::AlignLeft | Qt::AlignVCenter, text());
            }
        }
        else if(SCROOLDIRECTION_DOWN == direction ||
                SCROOLDIRECTION_UP == direction)
        {
            if(textHeight < height())
            {
                scroolflag = false;
                painter.drawText(x, y, width(), height(),
                                 Qt::AlignHCenter | Qt::AlignVCenter, text());
            }
            else
            {
                scroolflag = true;
                painter.drawText(x, y, textWidth, textHeight,
                                 Qt::AlignHCenter | Qt::AlignVCenter, text());
            }
        }

    }

    }
}

/**/
void  KeyviaLabel::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == myTimerId)
    {
        switch(direction)
        {
        case SCROOLDIRECTION_UP:
        {
            --offsety;
            if (offsety <= -fontMetrics().height())
            {
                if(SCROOLMODE_NOSPACE == mode)
                    offsety = 0;
                else
                    offsety = height();
                if(scroolOneFineshed && !scroolTwoFineshed) scroolTwoFineshed=true;
                if(!scroolOneFineshed) scroolOneFineshed=true;
            }

            if(SCROOLMODE_ONE_HEAD == mode)
            {
                //确保一次重绘
                if (scroolOneFineshed
                        && (offsety <= 0) )
                    stopscroll();
            }
            else if(SCROOLMODE_ONE_TAIL == mode)
            {
                if (offsety <= height()-fontMetrics().height())
                {
                    stopscroll();
                    offsety = height()-fontMetrics().height();
                }
            }
        }
            break;
        case SCROOLDIRECTION_DOWN:
        {
            ++offsety;
            if (offsety >= height())
            {
                if(SCROOLMODE_NOSPACE == mode)
                    offsety -= fontMetrics().height();
                else
                    offsety = 0-fontMetrics().height();

                if(scroolOneFineshed && !scroolTwoFineshed) scroolTwoFineshed=true;
                if(!scroolOneFineshed) scroolOneFineshed=true;
            }
            if(SCROOLMODE_ONE_HEAD == mode)
            {
                //确保一次重绘
                if (scroolOneFineshed && offsety >= 0)
                {
                    stopscroll();
                }
            }
            else if(SCROOLMODE_ONE_TAIL == mode)
            {
                //确保两次重绘
                if (scroolTwoFineshed &&
                        offsety >= height()-fontMetrics().height() )
                {
                    stopscroll();
                    offsety = height()-fontMetrics().height();
                }
            }
            break;
        }
        case SCROOLDIRECTION_RIGHT:
        {
            ++offsetx;
            if (offsetx >= width())
            {
                if(SCROOLMODE_NOSPACE == mode)
                    offsetx -= fontMetrics().width(text());
                else
                    offsetx = 0-fontMetrics().width(text());
                if(scroolOneFineshed && !scroolTwoFineshed) scroolTwoFineshed=true;
                if(!scroolOneFineshed) scroolOneFineshed=true;
            }
            if(SCROOLMODE_ONE_HEAD == mode)
            {
                //确保一次重绘
                if (scroolOneFineshed && offsetx >= 0)
                {
                    stopscroll();
                }
            }
            else if(SCROOLMODE_ONE_TAIL == mode)
            {
                //确保两次重绘
                if (scroolTwoFineshed &&
                        offsetx >= width()-fontMetrics().width(text()))
                {
                    stopscroll();
                    offsetx = width()-fontMetrics().width(text());
                }
            }

        }
            break;
        case SCROOLDIRECTION_LEFT:
        {
            --offsetx;
            if (offsetx <= 0-fontMetrics().width(text()))
            {
                if(SCROOLMODE_NOSPACE == mode)
                    offsetx = 0;
                else
                    offsetx = width();
                if(scroolOneFineshed && !scroolTwoFineshed) scroolTwoFineshed=true;
                if(!scroolOneFineshed) scroolOneFineshed=true;
            }

            if(SCROOLMODE_ONE_HEAD == mode)
            {
                //确保一次重绘
                if (scroolOneFineshed && (offsetx <= 0))
                    stopscroll();
            }
            else if(SCROOLMODE_ONE_TAIL == mode)
            {
                if (offsetx <= width()-fontMetrics().width(text()))
                {
                    stopscroll();
                    offsetx = width()-fontMetrics().width(text());
                }
            }
        }
            break;
        default:
            scroolflag = false;
        }
        scroll(-1, 0);
    }
    else
    {
        QLabel::timerEvent(event);
    }
}

void  KeyviaLabel::timeDone()
{
    switch(direction)
    {
    case SCROOLDIRECTION_UP:
    {
        --offsety;
        if (offsety <= -fontMetrics().height())
        {
            if(SCROOLMODE_NOSPACE == mode)
                offsety = 0;
            else
                offsety = height();
            if(scroolOneFineshed && !scroolTwoFineshed) scroolTwoFineshed=true;
            if(!scroolOneFineshed) scroolOneFineshed=true;
        }

        if(SCROOLMODE_ONE_HEAD == mode)
        {
            //确保一次重绘
            if (scroolOneFineshed
                    && (offsety <= 0) )
                stopscroll();
        }
        else if(SCROOLMODE_ONE_TAIL == mode)
        {
            if (offsety <= height()-fontMetrics().height())
            {
                stopscroll();
                offsety = height()-fontMetrics().height();
            }
        }
    }
        break;
    case SCROOLDIRECTION_DOWN:
    {
        ++offsety;
        if (offsety >= height())
        {
            if(SCROOLMODE_NOSPACE == mode)
                offsety -= fontMetrics().height();
            else
                offsety = 0-fontMetrics().height();

            if(scroolOneFineshed && !scroolTwoFineshed) scroolTwoFineshed=true;
            if(!scroolOneFineshed) scroolOneFineshed=true;
        }
        if(SCROOLMODE_ONE_HEAD == mode)
        {
            //确保一次重绘
            if (scroolOneFineshed && offsety >= 0)
            {
                stopscroll();
            }
        }
        else if(SCROOLMODE_ONE_TAIL == mode)
        {
            //确保两次重绘
            if (scroolTwoFineshed &&
                    offsety >= height()-fontMetrics().height() )
            {
                stopscroll();
                offsety = height()-fontMetrics().height();
            }
        }
        break;
    }
    case SCROOLDIRECTION_RIGHT:
    {
        ++offsetx;
        ++offsetx;
        ++offsetx;
        ++offsetx;
        ++offsetx;
        ++offsetx;
        ++offsetx;
        ++offsetx;
        ++offsetx;
        ++offsetx;
        if (offsetx >= width())
        {
            if(SCROOLMODE_NOSPACE == mode)
                offsetx -= fontMetrics().width(text());
            else
                offsetx = 0-fontMetrics().width(text());
            if(scroolOneFineshed && !scroolTwoFineshed) scroolTwoFineshed=true;
            if(!scroolOneFineshed) scroolOneFineshed=true;
        }
        if(SCROOLMODE_ONE_HEAD == mode)
        {
            //确保一次重绘
            if (scroolOneFineshed && offsetx >= 0)
            {
                stopscroll();
            }
        }
        else if(SCROOLMODE_ONE_TAIL == mode)
        {
            //确保两次重绘
            if (scroolTwoFineshed &&
                    offsetx >= width()-fontMetrics().width(text()))
            {
                stopscroll();
                offsetx = width()-fontMetrics().width(text());
            }
        }

    }
        break;
    case SCROOLDIRECTION_LEFT:
    {
        --offsetx;
        --offsetx;
        --offsetx;
        --offsetx;
        --offsetx;
        --offsetx;
        --offsetx;
        --offsetx;
        --offsetx;
        --offsetx;
        if (offsetx <= 0-fontMetrics().width(text()))
        {
            if(SCROOLMODE_NOSPACE == mode)
                offsetx = 0;
            else
                offsetx = width();
            if(scroolOneFineshed && !scroolTwoFineshed) scroolTwoFineshed=true;
            if(!scroolOneFineshed) scroolOneFineshed=true;
        }

        if(SCROOLMODE_ONE_HEAD == mode)
        {
            //确保一次重绘
            if (scroolOneFineshed && (offsetx <= 0))
                stopscroll();
        }
        else if(SCROOLMODE_ONE_TAIL == mode)
        {
            if (offsetx <= width()-fontMetrics().width(text()))
            {
                stopscroll();
                offsetx = width()-fontMetrics().width(text());
            }
        }
    }
        break;
    default:
        scroolflag = false;
    }
    scroll(-1, 0);
}
void  KeyviaLabel::focusInEvent(QFocusEvent *e)
{
    startscroll();

    QLabel::focusInEvent(e);
}
void  KeyviaLabel::focusOutEvent(QFocusEvent *e)
{
    stopscroll();
    QLabel::focusOutEvent(e);
}
void  KeyviaLabel::mousePressEvent(QMouseEvent *e)
{

    static bool scroll = false;
    if (!scroll)
    {
        continuescroll();
        scroll = true;
    }
    else
    {
        pausescroll();
        scroll = false;
    }
    emit clicked();
    QLabel::mousePressEvent(e);
}
void  KeyviaLabel::mouseDoubleClickEvent()
{
    stopscroll();
}
void  KeyviaLabel::startscroll()
{

    scroolOneFineshed = false;
    scroolTwoFineshed = false;
    if(scroolflag)
    {
        pTimer->start(scrooltime_ms);
        timeDone();
    }
}
void  KeyviaLabel::stopscroll()
{

    if(pTimer->isActive())
    {
        pTimer->stop();
    }
    offsetx = 0;
    offsety = 0;
    this->repaint();
}
void  KeyviaLabel::stopscrolltail()
{

    if(pTimer->isActive())
    {
        pTimer->stop();
    }
    offsetx = -width();
    this->repaint();
}
void  KeyviaLabel::pausescroll()
{

    if(pTimer->isActive())
    {
        pTimer->stop();
    }
}
void  KeyviaLabel::continuescroll()
{
    if(scroolflag && !pTimer->isActive())
        pTimer->start(scrooltime_ms);


}
bool KeyviaLabel::setScrollTime(int ms)
{
    //判断时间有效
    if(ms <= 0)
        return false;

    scrooltime_ms = ms;
    if(scrooltime_ms == ms)
        return true;
    return false;
}

void  KeyviaLabel::setScrollDirection(SCROOLDIRECTION direct  )
{
    direction = direct;
}
void  KeyviaLabel::setScrollMode(SCROOLMODE scroolmode)
{
    mode = scroolmode;
}
KeyviaLabel::SCROOLDIRECTION KeyviaLabel::scrollDirection()
{
    return direction;
}
KeyviaLabel::SCROOLMODE KeyviaLabel::scroolMode()
{
    return mode;
}








KeyviaLabelForVirtualLED::KeyviaLabelForVirtualLED(QWidget *parent) :
    QLabel(parent)
{
    setVisible(false);

    bShowText=false;

    QTimer *pRefreshTextTimer=new QTimer(this);
    connect(pRefreshTextTimer,SIGNAL(timeout()),this,SLOT(refreshTextByTimerSlot()));
    pRefreshTextTimer->start(1000);
}

void KeyviaLabelForVirtualLED::setShowThis(bool showThis)
{
    this->setVisible(showThis);
}

void KeyviaLabelForVirtualLED::pPaintLabel(int status)
{
    QColor a;
#ifdef Q_OS_LINUX
    if(iColorStyle==1)
     a=QColor(SCREEN_BACK_COLOR_R,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_B);
    else
     a=QColor(SCREEN_BACK_COLOR_R_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_B_2);
#else
    if(iColorStyle==1)
     a=QColor(SCREEN_BACK_COLOR_B,SCREEN_BACK_COLOR_G,SCREEN_BACK_COLOR_R);
    else
     a=QColor(SCREEN_BACK_COLOR_B_2,SCREEN_BACK_COLOR_G_2,SCREEN_BACK_COLOR_R_2);
#endif


    QFont ft;
    ft.setPointSize(14);

    this->setFixedSize(160,45);


    QPixmap PixmapA(160,45);
    PixmapA.fill(a);

    QPixmap PixmapB(160,45);
    PixmapB.fill(a);



    QRect rect=this->rect();
    int y=rect.y()+rect.height()/2-height()/2;

    QPainter PainterA(&PixmapA);

    PainterA.setPen(QPen(QBrush(Qt::white),0,Qt::SolidLine));
    PainterA.setFont(ft);

    bool ok = false;
    QString str;
    if(moduleobject->m_TNameConfTable.wVLEDCount!=0)
        str = moduleobject->GetVLEDName(status-1,&ok);

    switch(status)
    {
    case 1:
        if(ok)
            PainterA.drawText(18,y+25,str);
        else
            PainterA.drawText(18,y+25,("DATA ERROR"));
        break;
    case 2:
        if(ok)
            PainterA.drawText(18,y+25,str);
        else
            PainterA.drawText(18,y+25,("ERROR 1"));
        break;
    case 3:
        if(ok)
            PainterA.drawText(18,y+25,str);
        else
            PainterA.drawText(18,y+25,("ERROR 2"));
        break;
    case 4:
        if(ok)
            PainterA.drawText(18,y+25,str);
        else
            PainterA.drawText(18,y+25,("ERROR 3"));
        break;
    case 5:
        if(ok)
            PainterA.drawText(18,y+25,str);
        else
            PainterA.drawText(18,y+25,("ERROR 4"));
        break;
    case 6:
        if(ok)
            PainterA.drawText(18,y+25,str);
        else
            PainterA.drawText(18,y+25,("ERROR 5"));
        break;
    case 7:
        if(ok)
            PainterA.drawText(18,y+25,str);
        else
            PainterA.drawText(18,y+25,("ERROR 6"));
        break;
    case 8:
        if(ok)
            PainterA.drawText(18,y+25,str);
        else
            PainterA.drawText(18,y+25,("ERROR 7"));
        break;

    default:
        PainterA.drawText(18,y+25,("DATA ERROR"));
        break;
    }

    PainterA.setPen(QPen(QBrush(Qt::white),0,Qt::NoPen));
    PainterA.setBrush(QBrush(Qt::blue));
    PainterA.drawRect(0,13,15,15);


    QPainter PainterB(&PixmapB);

    PainterB.setPen(QPen(QBrush(Qt::white),0,Qt::SolidLine));
    PainterB.setFont(ft);

    PainterB.setPen(QPen(QBrush(Qt::white),0,Qt::NoPen));
    PainterB.setBrush(QBrush(Qt::blue));
    PainterB.drawRect(0,13,15,15);

    PixmapT=QPixmap(PixmapA);
    PixmapF=QPixmap(PixmapB);
}

void KeyviaLabelForVirtualLED::setLabelStatus(int status)
{

     pPaintLabel(status);

}
void KeyviaLabelForVirtualLED::refreshTextByTimerSlot()
{

    if(bGetProtectionErrorMessage==0)
    {
        if(this->isVisible())
            this->setVisible(false);

        return;
    }

    if(!this->isVisible())
    {
        pPaintLabel(bGetProtectionErrorMessage);
        this->setVisible(true);
    }

    if(bShowText)
    {
        this->setPixmap(PixmapT);
        bShowText=false;
    }
    else
    {
        this->setPixmap(PixmapF);
        bShowText=true;
    }
}



















