#include "frmnum.h"
#include "ui_frmnum.h"
#include "qdebug.h"
//#include "qdesktopwidget.h"
#include <QDir>
#include "global/global.h"
#ifdef Q_OS_LINUX
#define KF_BGR_COLOR
#else
#ifdef KF_BGR_COLOR
#undef KF_BGR_COLOR
#endif
#endif

frmNum *frmNum::_instance = 0;
frmNum::frmNum(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::frmNum)
{
    ui->setupUi(this);
    this->setAutoFillBackground(true);
    this->InitForm();
    this->InitProperty();
    this->ChangeStyle();
    this->rot = 0;
/*
    pBtnAll[0] = this->ui->btn7;
    pBtnAll[1] = this->ui->btn8;
    pBtnAll[2] = this->ui->btn9;
    pBtnAll[3] = this->ui->btnClose;

    pBtnAll[4] = this->ui->btn4;
    pBtnAll[5] = this->ui->btn5;
    pBtnAll[6] = this->ui->btn6;
    pBtnAll[7] = this->ui->btnSpace;

    pBtnAll[8] = this->ui->btn1;
    pBtnAll[9] = this->ui->btn2;
    pBtnAll[10] = this->ui->btn3;
    pBtnAll[11] = this->ui->btnDelete;

    pBtnAll[12] = this->ui->btn0;
    pBtnAll[13] = this->ui->btnDot;
    pBtnAll[14] = this->ui->btn00;
    pBtnAll[15] = this->ui->btnEnter;
*/
    currentSelectBtn = 0;
//    for(int i = 0 ; i < 16; i++)
//        connect(pBtnAll[i],SIGNAL(clicked(bool)),this,SLOT(selectItem()));
    //this->ui->btnClose->setFlat(true);//就是这句能够实现按钮透明，用png图片时很有用
    //this->ui->btnClose->setStyleSheet("QPushButton{background:white}");//消除边框，取消点击效果
#if 1
    //QString pathName = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/QtFrame/572336.png");


    QString pathName = QDir::currentPath() + PNGFILE + QString("Close.png");
    QImage* pImageNoraml = new QImage();
    if(pImageNoraml->load(pathName))
    {
#ifdef KF_BGR_COLOR
        QImage bgr = pImageNoraml->rgbSwapped();
        pImageNoraml = &bgr;
#else
#endif

        this->ui->btnClose->setIcon(QPixmap::fromImage(*pImageNoraml));
        this->ui->btnClose->setIconSize(this->ui->btnClose->size());


    }
    //QString pathName = QDir::currentPath() + PNG_RELATIVE_PATH +QString("/QtFrame/572336.png");
    pathName = QDir::currentPath() + PNGFILE + QString("Enter.png");
    pImageNoraml = new QImage();
    if(pImageNoraml->load(pathName))
    {
#ifdef KF_BGR_COLOR
        QImage bgr = pImageNoraml->rgbSwapped();
        pImageNoraml = &bgr;
#else
#endif
        this->ui->btnEnter->setIcon(QPixmap::fromImage(*pImageNoraml));
        this->ui->btnEnter->setIconSize(this->ui->btnEnter->size());
        //this->ui->btnEnter->setFlat(true);//就是这句能够实现按钮透明，用png图片时很有用
        //this->ui->btnEnter->setStyleSheet("QPushButton{background:white}");//消除边框，取消点击效果

    }

    pathName = QDir::currentPath() + PNGFILE + QString("BackSpace.png");
    pImageNoraml = new QImage();
    if(pImageNoraml->load(pathName))
    {
#ifdef KF_BGR_COLOR
        QImage bgr = pImageNoraml->rgbSwapped();
        pImageNoraml = &bgr;
#else
#endif
        this->ui->btnDelete->setIcon(QPixmap::fromImage(*pImageNoraml));
        this->ui->btnDelete->setIconSize(this->ui->btnDelete->size());
        //this->ui->btn6->setFixedSize(this->ui->btnDelete->size());
        //this->ui->btnDelete->setFlat(true);//就是这句能够实现按钮透明，用png图片时很有用

        //this->ui->btnDelete->setStyleSheet("QPushButton:focus{outline:  }");//消除边框，取消点击效果

    }
#else
    QPalette pal_back(this->palette());
    QPixmap PixmapBackGroud;
    QImage  ImageBackGround;
    QString pathName ;
    pathName = QDir::currentPath() + PNGFILE + QString("Close.png");
    //QString backgroundPng = QDir::currentPath() + PNG_RELATIVE_PATH +QString("BackGround.png");
    //QPixmap PixmapBackGround;
    if(ImageBackGround.load(pathName))
    {

        qDebug()<< "<<<<<<<<<<<<<<<<<<<<<<<<<ImageBackGround.load(pathName)>>>>>>>>>>>>>>>>>>>>>>>>>.";

#ifdef KF_BGR_COLOR
        //QImage bgr = pImageClose.rgbSwapped();
        PixmapBackGroud=QPixmap::fromImage(
                    ImageBackGround.rgbSwapped().scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(this->ui->btnClose->width(),this->ui->btnClose->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation));
#else
        PixmapBackGroud=QPixmap::fromImage(
                    ImageBackGround.scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(this->ui->btnClose->width(),this->ui->btnClose->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation));

#endif

    }
    PixmapBackGroud=QPixmap::fromImage(
                ImageBackGround);
    //PixmapBackGroudMimic=QPixmap::fromImage(ImageBackGround);

    //button->setStyleSheet("QPushButton{border: 4px groove blue;}");


    pal_back.setBrush(QPalette::Button,QBrush(PixmapBackGroud));
    this->ui->btnClose->setAutoFillBackground(true);
    this->ui->btnClose->setPalette(pal_back);

#endif
    this->ui->btnSpace->setVisible(false);
    //this->ui->btnSpace->setHidden(true);
    //this->ui->btnDelete->setText(QString("↙"));


//    this->ui->btnClose->setStyleSheet((QString)COL_SEL);
//    this->ui->btn9->setStyleSheet((QString)COL_NORMAL);

//    pBtnAll[3]->setStyleSheet((QString)COL_NORMAL);
//selectItemEvent(5);
}

frmNum::~frmNum()
{
    delete ui;
}

void frmNum::Init(QString style, int fontSize) {
    this->currentStyle = style;
    this->currentFontSize = fontSize;
    this->ChangeStyle();
}

void frmNum::InitForm()
{
    this->setWindowFlags(Qt::Tool | Qt::WindowStaysOnTopHint | Qt::FramelessWindowHint);

    isFirst = true;
    isPress = false;
    timerPress = new QTimer(this);
    connect(timerPress, SIGNAL(timeout()), this, SLOT(reClicked()));
    currentWidget = 0;


    //如果需要更改输入法面板的样式,改变currentStyle这个变量即可
    //blue--淡蓝色  dev--dev风格  black--黑色  brown--灰黑色  lightgray--浅灰色  darkgray--深灰色  gray--灰色  silvery--银色
    currentStyle = "";

    //输入法面板字体大小,如果需要更改面板字体大小,该这里即可
    currentFontSize = 10;

    QList<QPushButton *> btn = this->findChildren<QPushButton *>();
    foreach (QPushButton * b, btn) {
        connect(b, SIGNAL(clicked()), this, SLOT(btn_clicked()));
    }

    //绑定全局改变焦点信号槽
    //connect(qApp, SIGNAL(focusChanged(QWidget *, QWidget *)),
    //        this, SLOT(focusChanged(QWidget *, QWidget *)));
    //QWidget * k = this->parentWidget()->focusWidget();
    //绑定按键事件过滤器
    //qApp->installEventFilter(this);
    installEventFilter(this);



}

void frmNum::InitProperty()
{
    ui->btn0->setProperty("btnNum", true);
    ui->btn1->setProperty("btnNum", true);
    ui->btn2->setProperty("btnNum", true);
    ui->btn3->setProperty("btnNum", true);
    ui->btn4->setProperty("btnNum", true);
    ui->btn5->setProperty("btnNum", true);
    ui->btn6->setProperty("btnNum", true);
    ui->btn7->setProperty("btnNum", true);
    ui->btn8->setProperty("btnNum", true);
    ui->btn9->setProperty("btnNum", true);
    ui->btn00->setProperty("btnNum", true);

    ui->btnDot->setProperty("btnOther", true);
    ui->btnSpace->setProperty("btnOther", true);
    ui->btnDelete->setProperty("btnOther", true);
}

void frmNum::focusChanged(QWidget *oldWidget, QWidget *nowWidget)
{
    //QWidget * k = this->parentWidget()->focusWidget();
    //nowWidget = k;
    //qDebug() << "oldWidget:" << oldWidget << " nowWidget:" << nowWidget;
    if (nowWidget != 0 && !this->isAncestorOf(nowWidget)) {
        //在Qt5和linux系统中(嵌入式linux除外),当输入法面板关闭时,焦点会变成无,然后焦点会再次移到焦点控件处
        //这样导致输入法面板的关闭按钮不起作用,关闭后马上有控件获取焦点又显示.
        //为此,增加判断,当焦点是从有对象转为无对象再转为有对象时不要显示.
        //这里又要多一个判断,万一首个窗体的第一个焦点就是落在可输入的对象中,则要过滤掉
#ifndef __arm__
        if(oldWidget == nowWidget)
            return;
        if (/*oldWidget == 0x0 && */!isFirst) {
            return;
        }
#endif

        this->update();
        //isFirst = false;
        if (nowWidget->inherits("QDataTimeEdit")) {
            currentDateTimeEdit = (QDateTimeEdit *)nowWidget;
            currentEditType = "QDateTime";
            this->setVisible(true);
        }/*else if (nowWidget->inherits("QTimeEdit")) {
            currentTimeEdit = (QTimeEdit *)nowWidget;
            currentEditType = "QTime";
            this->setVisible(true);
        }*/else
            if (nowWidget->inherits("QLineEdit")) {
                currentLineEdit = (QLineEdit *)nowWidget;
                currentEditType = "QLineEdit";
                this->setVisible(true);
                qDebug() << "<<<<<<<<<<<<<<<<,QLineEdit";
            } else if (nowWidget->inherits("QTextEdit")) {
                currentTextEdit = (QTextEdit *)nowWidget;
                currentEditType = "QTextEdit";
                this->setVisible(true);
            } else if (nowWidget->inherits("QPlainTextEdit")) {
                currentPlain = (QPlainTextEdit *)nowWidget;
                currentEditType = "QPlainTextEdit";
                this->setVisible(true);
            } else if (nowWidget->inherits("QTextBrowser")) {
                currentBrowser = (QTextBrowser *)nowWidget;
                currentEditType = "QTextBrowser";
                this->setVisible(true);
            } else if (nowWidget->inherits("QComboBox")) {
                QComboBox *cbox = (QComboBox *)nowWidget;
                //只有当下拉选择框处于编辑模式才可以输入
                if (cbox->isEditable()) {
                    currentLineEdit = cbox->lineEdit() ;
                    currentEditType = "QLineEdit";
                    this->setVisible(true);
                }
            } /*else if(nowWidget->inherits("KeyviaTableWidget")) {
            currentTableWidget = (QTableWidget *)nowWidget;
            currentEditType = "QTableWidget";
            this->setVisible(true);
            }
*/

            else if (nowWidget->inherits("QSpinBox") ||
                     nowWidget->inherits("QDoubleSpinBox") ||
                     nowWidget->inherits("QDateEdit") ||
                     nowWidget->inherits("QTimeEdit") ||
                     nowWidget->inherits("KeyviaTableWidget") ||
                     nowWidget->inherits("QDateTimeEdit")) {
                //qDebug() << "QDoubleSpinBox <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<";
                currentWidget = nowWidget;
                currentEditType = "QWidget";
                this->setVisible(true);
            } else {
                currentWidget = 0;
                currentLineEdit = 0;
                currentTextEdit = 0;
                currentPlain = 0;
                currentBrowser = 0;
                currentEditType = "";
                this->setVisible(false);
            }

        switch(this->rot)
        {
        case 0:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            QPoint pos_rd = (pKeyviaMainWindow->rect().bottomRight());
            pos_rd = pKeyviaMainWindow->mapToGlobal(pos_rd);
            pos = nowWidget->mapToGlobal(pos);
            if(pos.x()+this->width() < pos_rd.x() && pos.y()+this->height() < pos_rd.y())//未超出屏幕
                this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
            else if (pos.x()+this->width() >= pos_rd.x() && pos.y()+this->height() < pos_rd.y())//触右
                this->setGeometry(pos_rd.x() - this->width(), pos.y(), this->width(), this->height());
            else if (pos.x()+this->width() < pos_rd.x() && pos.y()+this->height() >= pos_rd.y())//触底
                this->setGeometry(pos.x(), pos.y()-rect.height()-this->height()-6, this->width(), this->height());
            else if (pos.x()+this->width() >= pos_rd.x() && pos.y()+this->height() >= pos_rd.y())//触右底
                this->setGeometry(pos_rd.x()-this->width(), pos.y()-rect.height()-this->height()-6,
                                  this->width(), this->height());
        }
            break;
        case 3:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            pos = nowWidget->mapToGlobal(pos);

            QPoint pos_rd = (pKeyviaMainWindow->rect().bottomRight());
            pos_rd = pKeyviaMainWindow->mapToGlobal(pos_rd);

            if(pos.x()+this->height() < pos_rd.x() && pos.y()-this->width() > pos_rd.y())//未超出屏幕
                this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
            else if (pos.x()+this->height() > pos_rd.x() && pos.y()-this->width() > pos_rd.y())//触底
                this->setGeometry(pos.x() - this->height() -rect.height()-6, pos.y(), this->width(), this->height());
            else if (pos.x()+this->height() < pos_rd.x() && pos.y()-this->width() < pos_rd.y())//触右
                this->setGeometry(pos.x(), pos_rd.y()+this->width()+2/*pos.y()+this->width()-rect.width()*/, this->width(), this->height());
            else if (pos.x()+this->height() > pos_rd.x() && pos.y()-this->width() < pos_rd.y())//触右底
                this->setGeometry(pos_rd.x()-this->width(),pos_rd.y()+this->width()+2,
                                  this->width(), this->height());
        }
            break;
        case 2:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            QPoint pos_rd = (pKeyviaMainWindow->rect().bottomRight());
            pos_rd = pKeyviaMainWindow->mapToGlobal(pos_rd);
            pos = nowWidget->mapToGlobal(pos);
            if(pos.x()-this->width() < pos_rd.x() && pos.y()-this->height() < pos_rd.y())//未超出屏幕
                this->setGeometry(pos_rd.x() + this->width(), pos.y()+rect.height()+this->height()+6,
                                  this->width(), this->height());
            else if (pos.x()-this->width() > pos_rd.x() && pos.y()-this->height() < pos_rd.y())//触底
                this->setGeometry(pos.x(), pos.y()+rect.height()+this->height()+6, this->width(), this->height());
            else if (pos.x()-this->width() < pos_rd.x() && pos.y()-this->height() > pos_rd.y())//触右
                this->setGeometry(pos_rd.x() + this->width(), pos.y(), this->width(), this->height());
            else if (pos.x()-this->width() > pos_rd.x() && pos.y()-this->height() > pos_rd.y())//未超出
                this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
        }
            break;
        case 1:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            QPoint pos_rd = (pKeyviaMainWindow->rect().bottomRight());
            pos_rd = pKeyviaMainWindow->mapToGlobal(pos_rd);
            pos = nowWidget->mapToGlobal(pos);
            if(pos.x()-this->height() < pos_rd.x() && pos.y()+this->width() > pos_rd.y())//触右底
                this->setGeometry(pos.x() + this->height() +rect.height()+6, pos_rd.y()-this->width()-2,
                                  this->width(), this->height());
            else if (pos.x()-this->height() > pos_rd.x() && pos.y()+this->width() > pos_rd.y())//触右
                this->setGeometry(pos.x(), pos_rd.y()-this->width()-2, this->width(), this->height());
            else if (pos.x()-this->height() < pos_rd.x() && pos.y()+this->width() < pos_rd.y())//触底
                this->setGeometry(pos.x() + this->height() +rect.height()+6, pos.y(), this->width(), this->height());
            else if (pos.x()-this->height() > pos_rd.x() && pos.y()+this->width() < pos_rd.y())//未超出屏幕
                this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
        }
            break;
        default:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            pos = nowWidget->mapToGlobal(pos);
            this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
        }
        }


    }
    else if(nowWidget == NULL&& oldWidget == NULL)
    {
        this->setVisible(false);
    }
}
void frmNum::focusOut(QWidget *oldWidget, QWidget *nowWidget)
{
    //QWidget * k = this->parentWidget()->focusWidget();
    //nowWidget = k;
    //qDebug() << "oldWidget:" << oldWidget << " nowWidget:" << nowWidget;
    if (nowWidget != 0 && !this->isAncestorOf(nowWidget)) {
        //在Qt5和linux系统中(嵌入式linux除外),当输入法面板关闭时,焦点会变成无,然后焦点会再次移到焦点控件处
        //这样导致输入法面板的关闭按钮不起作用,关闭后马上有控件获取焦点又显示.
        //为此,增加判断,当焦点是从有对象转为无对象再转为有对象时不要显示.
        //这里又要多一个判断,万一首个窗体的第一个焦点就是落在可输入的对象中,则要过滤掉
#ifndef __arm__
        if(oldWidget == nowWidget)
            return;
        if (/*oldWidget == 0x0 && */!isFirst) {
            return;
        }
#endif

        this->update();
        //isFirst = false;
        if (nowWidget->inherits("QDataTimeEdit")) {
            currentDateTimeEdit = (QDateTimeEdit *)nowWidget;
            currentEditType = "QDateTime";
            this->setVisible(true);
        }/*else if (nowWidget->inherits("QTimeEdit")) {
            currentTimeEdit = (QTimeEdit *)nowWidget;
            currentEditType = "QTime";
            this->setVisible(true);
        }*/else
            if (nowWidget->inherits("QLineEdit")) {
                currentLineEdit = (QLineEdit *)nowWidget;
                currentEditType = "QLineEdit";
                this->setVisible(true);
                qDebug() << "<<<<<<<<<<<<<<<<,QLineEdit";
            } else if (nowWidget->inherits("QTextEdit")) {
                currentTextEdit = (QTextEdit *)nowWidget;
                currentEditType = "QTextEdit";
                this->setVisible(true);
            } else if (nowWidget->inherits("QPlainTextEdit")) {
                currentPlain = (QPlainTextEdit *)nowWidget;
                currentEditType = "QPlainTextEdit";
                this->setVisible(true);
            } else if (nowWidget->inherits("QTextBrowser")) {
                currentBrowser = (QTextBrowser *)nowWidget;
                currentEditType = "QTextBrowser";
                this->setVisible(true);
            } else if (nowWidget->inherits("QComboBox")) {
                QComboBox *cbox = (QComboBox *)nowWidget;
                //只有当下拉选择框处于编辑模式才可以输入
                if (cbox->isEditable()) {
                    currentLineEdit = cbox->lineEdit() ;
                    currentEditType = "QLineEdit";
                    this->setVisible(true);
                }
            } /*else if(nowWidget->inherits("KeyviaTableWidget")) {
            currentTableWidget = (QTableWidget *)nowWidget;
            currentEditType = "QTableWidget";
            this->setVisible(true);
            }
*/

            else if (nowWidget->inherits("QSpinBox") ||
                     nowWidget->inherits("QDoubleSpinBox") ||
                     nowWidget->inherits("QDateEdit") ||
                     nowWidget->inherits("QTimeEdit") ||
                     nowWidget->inherits("KeyviaTableWidget") ||
                     nowWidget->inherits("QDateTimeEdit")) {
                //qDebug() << "QDoubleSpinBox <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<";
                currentWidget = nowWidget;
                currentEditType = "QWidget";
                this->setVisible(true);
            } else {
                currentWidget = 0;
                currentLineEdit = 0;
                currentTextEdit = 0;
                currentPlain = 0;
                currentBrowser = 0;
                currentEditType = "";
                this->setVisible(false);
            }

        switch(this->rot)
        {
        case 0:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            QPoint pos_rd = (pKeyviaMainWindow->rect().bottomRight());
            pos_rd = pKeyviaMainWindow->mapToGlobal(pos_rd);
            pos = nowWidget->mapToGlobal(pos);
            if(pos.x()+this->width() < pos_rd.x() && pos.y()+this->height() < pos_rd.y())//未超出屏幕
                this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
            else if (pos.x()+this->width() >= pos_rd.x() && pos.y()+this->height() < pos_rd.y())//触右
                this->setGeometry(pos_rd.x() - this->width(), pos.y(), this->width(), this->height());
            else if (pos.x()+this->width() < pos_rd.x() && pos.y()+this->height() >= pos_rd.y())//触底
                this->setGeometry(pos.x(), pos.y()-rect.height()-this->height()-6, this->width(), this->height());
            else if (pos.x()+this->width() >= pos_rd.x() && pos.y()+this->height() >= pos_rd.y())//触右底
                this->setGeometry(pos_rd.x()-this->width(), pos.y()-rect.height()-this->height()-6,
                                  this->width(), this->height());
        }
            break;
        case 3:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            pos = nowWidget->mapToGlobal(pos);

            QPoint pos_rd = (pKeyviaMainWindow->rect().bottomRight());
            pos_rd = pKeyviaMainWindow->mapToGlobal(pos_rd);

            if(pos.x()+this->height() < pos_rd.x() && pos.y()-this->width() > pos_rd.y())//未超出屏幕
                this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
            else if (pos.x()+this->height() > pos_rd.x() && pos.y()-this->width() > pos_rd.y())//触底
                this->setGeometry(pos.x() - this->height() -rect.height()-6, pos.y(), this->width(), this->height());
            else if (pos.x()+this->height() < pos_rd.x() && pos.y()-this->width() < pos_rd.y())//触右
                this->setGeometry(pos.x(), pos_rd.y()+this->width()+2/*pos.y()+this->width()-rect.width()*/, this->width(), this->height());
            else if (pos.x()+this->height() > pos_rd.x() && pos.y()-this->width() < pos_rd.y())//触右底
                this->setGeometry(pos_rd.x()-this->width(),pos_rd.y()+this->width()+2,
                                  this->width(), this->height());
        }
            break;
        case 2:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            QPoint pos_rd = (pKeyviaMainWindow->rect().bottomRight());
            pos_rd = pKeyviaMainWindow->mapToGlobal(pos_rd);
            pos = nowWidget->mapToGlobal(pos);
            if(pos.x()-this->width() < pos_rd.x() && pos.y()-this->height() < pos_rd.y())//未超出屏幕
                this->setGeometry(pos_rd.x() + this->width(), pos.y()+rect.height()+this->height()+6,
                                  this->width(), this->height());
            else if (pos.x()-this->width() > pos_rd.x() && pos.y()-this->height() < pos_rd.y())//触底
                this->setGeometry(pos.x(), pos.y()+rect.height()+this->height()+6, this->width(), this->height());
            else if (pos.x()-this->width() < pos_rd.x() && pos.y()-this->height() > pos_rd.y())//触右
                this->setGeometry(pos_rd.x() + this->width(), pos.y(), this->width(), this->height());
            else if (pos.x()-this->width() > pos_rd.x() && pos.y()-this->height() > pos_rd.y())//未超出
                this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
        }
            break;
        case 1:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            QPoint pos_rd = (pKeyviaMainWindow->rect().bottomRight());
            pos_rd = pKeyviaMainWindow->mapToGlobal(pos_rd);
            pos = nowWidget->mapToGlobal(pos);
            if(pos.x()-this->height() < pos_rd.x() && pos.y()+this->width() > pos_rd.y())//触右底
                this->setGeometry(pos.x() + this->height() +rect.height()+6, pos_rd.y()-this->width()-2,
                                  this->width(), this->height());
            else if (pos.x()-this->height() > pos_rd.x() && pos.y()+this->width() > pos_rd.y())//触右
                this->setGeometry(pos.x(), pos_rd.y()-this->width()-2, this->width(), this->height());
            else if (pos.x()-this->height() < pos_rd.x() && pos.y()+this->width() < pos_rd.y())//触底
                this->setGeometry(pos.x() + this->height() +rect.height()+6, pos.y(), this->width(), this->height());
            else if (pos.x()-this->height() > pos_rd.x() && pos.y()+this->width() < pos_rd.y())//未超出屏幕
                this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
        }
            break;
        default:
        {
            QRect rect = nowWidget->rect();
            QPoint pos = QPoint(rect.left(), rect.bottom() + 2);
            pos = nowWidget->mapToGlobal(pos);
            this->setGeometry(pos.x(), pos.y(), this->width(), this->height());
        }
        }


    }
    else if(nowWidget == NULL&& oldWidget == NULL)
    {
        this->setVisible(false);
    }
}

bool frmNum::eventFilter(QObject *obj, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        if (currentEditType != "") {
            if (obj != ui->btnClose) {
                this->setVisible(true);
            }
            btnPress = (QPushButton *)obj;
            if (checkPress()) {
                isPress = true;
                timerPress->start(500);
            }
        }
        return false;
    } else if (event->type() == QEvent::MouseButtonRelease) {
        btnPress = (QPushButton *)obj;
        if (checkPress()) {
            isPress = false;
            timerPress->stop();
        }
        return false;
    }
    else if(event->type() == QEvent::KeyPress)
    {
        if(this->isVisible())
        return true;
    }
    else if(event->type() == QEvent::KeyRelease)
    {
        if(this->isVisible())
        return true;
    }
    //return QWidget::eventFilter(obj, event);
}

bool frmNum::checkPress()
{
    //只有属于数字键盘的合法按钮才继续处理
    bool num_ok = btnPress->property("btnNum").toBool();
    bool other_ok = btnPress->property("btnOther").toBool();
    if (num_ok || other_ok) {
        return true;
    }
    return false;
}

void frmNum::reClicked()
{
    if (isPress) {
        timerPress->setInterval(30);
        btnPress->click();
    }
}

void frmNum::btn_clicked()
{

    //如果当前焦点控件类型为空,则返回不需要继续处理
    if (currentEditType == "") {
        return;
    }

    QPushButton *btn = (QPushButton *)sender();
    QString objectName = btn->objectName();
    if (objectName == "btnDelete") {
        deleteValue();
    } else if (objectName == "btnClose") {
        this->setVisible(false);
    } else if (objectName == "btnEnter") {
        emit keyvia_enter();
        this->setVisible(false);
    } else if (objectName == "btnSpace") {
        insertValue(" ");
    } else {
        QString value = btn->text();
        insertValue(value);
    }
}

void frmNum::insertValue(QString value)
{
    if (currentEditType == "QLineEdit") {
        currentLineEdit->insert(value);
    } else if (currentEditType == "QTextEdit") {
        currentTextEdit->insertPlainText(value);
    } else if (currentEditType == "QPlainTextEdit") {
        currentPlain->insertPlainText(value);
    } else if (currentEditType == "QTextBrowser") {
        currentBrowser->insertPlainText(value);
    } else if (currentEditType == "QTableWidget")
    {
        //QString text = currentTableWidget->currentItem()->text();
        //text.insert(text.length(),value);
        //currentTableWidget->currentItem()->setText(text);
        QKeyEvent keyPress(QEvent::KeyPress, 0, Qt::NoModifier, QString(value));
        QApplication::sendEvent(currentTableWidget, &keyPress);
    }
    else if (currentEditType == "QWidget" ) {
        QKeyEvent keyPress(QEvent::KeyPress, 0, Qt::NoModifier, QString(value));
        QApplication::sendEvent(currentWidget, &keyPress);
    }
}

void frmNum::deleteValue()
{
    if (currentEditType == "QLineEdit") {
        currentLineEdit->backspace();
    } else if (currentEditType == "QTextEdit") {
        //获取当前QTextEdit光标,如果光标有选中,则移除选中字符,否则删除光标前一个字符
        QTextCursor cursor = currentTextEdit->textCursor();
        if(cursor.hasSelection()) {
            cursor.removeSelectedText();
        } else {
            cursor.deletePreviousChar();
        }
    } else if (currentEditType == "QPlainTextEdit") {
        //获取当前QTextEdit光标,如果光标有选中,则移除选中字符,否则删除光标前一个字符
        QTextCursor cursor = currentPlain->textCursor();
        if(cursor.hasSelection()) {
            cursor.removeSelectedText();
        } else {
            cursor.deletePreviousChar();
        }
    } else if (currentEditType == "QTextBrowser") {
        //获取当前QTextEdit光标,如果光标有选中,则移除选中字符,否则删除光标前一个字符
        QTextCursor cursor = currentBrowser->textCursor();
        if(cursor.hasSelection()) {
            cursor.removeSelectedText();
        } else {
            cursor.deletePreviousChar();
        }
    }  else if (currentEditType == "QTableWidget")
    {
        QKeyEvent keyPress(QEvent::KeyPress, Qt::Key_Delete, Qt::NoModifier, QString());
        QApplication::sendEvent(currentTableWidget, &keyPress);
    }
    else if (currentEditType == "QWidget") {
        //QKeyEvent keyPress(QEvent::KeyPress, Qt::Key_Delete, Qt::NoModifier, QString());
        QKeyEvent keyPress(QEvent::KeyPress, Qt::Key_Backspace, Qt::NoModifier, QString());
        QApplication::sendEvent(currentWidget, &keyPress);
    }
}

void frmNum::ChangeStyle()
{
    if (currentStyle == "blue") {
        changeStyle("#DEF0FE", "#C0DEF6", "#C0DCF2", "#386487");
    } else if (currentStyle == "dev") {
        changeStyle("#C0D3EB", "#BCCFE7", "#B4C2D7", "#324C6C");
    } else if (currentStyle == "gray") {
        changeStyle("#E4E4E4", "#A2A2A2", "#A9A9A9", "#000000");
    } else if (currentStyle == "lightgray") {
        changeStyle("#EEEEEE", "#E5E5E5", "#D4D0C8", "#6F6F6F");
    } else if (currentStyle == "darkgray") {
        changeStyle("#D8D9DE", "#C8C8D0", "#A9ACB5", "#5D5C6C");
    } else if (currentStyle == "black") {
        changeStyle("#4D4D4D", "#292929", "#D9D9D9", "#CACAD0");
    } else if (currentStyle == "brown") {
        changeStyle("#667481", "#566373", "#C2CCD8", "#E7ECF0");
    } else if (currentStyle == "silvery") {
        changeStyle("#E1E4E6", "#CCD3D9", "#B2B6B9", "#000000");
    }
}

void frmNum::changeStyle(QString topColor, QString bottomColor, QString borderColor, QString textColor)
{
    QStringList qss;
    qss.append(QString("QWidget#frmNum{background:qlineargradient(spread:pad,x1:0,y1:0,x2:0,y2:1,stop:0 %1,stop:1 %2);}")
               .arg(topColor).arg(bottomColor));
    qss.append("QPushButton{padding:5px;border-radius:3px;}");
    qss.append(QString("QPushButton:hover{background:qlineargradient(spread:pad,x1:0,y1:0,x2:0,y2:1,stop:0 %1,stop:1 %2);}")
               .arg(topColor).arg(bottomColor));
    qss.append(QString("QLabel,QPushButton{font-size:%1pt;color:%2;}")
               .arg(currentFontSize).arg(textColor));
    qss.append(QString("QPushButton#btnPre,QPushButton#btnNext,QPushButton#btnClose{padding:5px;}"));
    qss.append(QString("QPushButton{border:1px solid %1;}")
               .arg(borderColor));
    qss.append(QString("QLineEdit{border:1px solid %1;border-radius:5px;padding:2px;background:none;selection-background-color:%2;selection-color:%3;}")
               .arg(borderColor).arg(bottomColor).arg(topColor));
    this->setStyleSheet(qss.join(""));
}
void frmNum::setRot(int rot)
{
    this->rot = rot;
}
void frmNum::receiveKeyEvent(input_event ev)
{

//    static bool binKeys = false;

//    if(true == binKeys)
//        return;

    if(!this->isVisible()) return;
    if(ev.value != 0) return ;
    if(ev.type != 1) return;
    KeyviaDebug() << "ev.type:"<<QString::number(ev.type)
                  << " ev->code"<<QString::number(ev.code)
                  << "ev->value"<<QString::number(ev.value);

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
        KeyviaDebug() << "Key_left";
        currentSelectBtn = (currentSelectBtn+16 -1 )%16;
        if(currentSelectBtn == 7)
            currentSelectBtn = 6;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_RIGHT:
        currentSelectBtn = (currentSelectBtn+16 +1 )%16;

        if(currentSelectBtn == 7)
            currentSelectBtn = 8;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_UP:
        currentSelectBtn = (currentSelectBtn+16 -4 )%16;
        if(currentSelectBtn == 7)
            currentSelectBtn = 3;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_DOWN:
        currentSelectBtn = (currentSelectBtn+16 +4 )%16;

        if(currentSelectBtn == 7)
            currentSelectBtn = 11;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_ENTER:
        //btnsInfo[currentSelectBtn].pButton->clicked();
        break;

    case KEY_FRAMEBACK:

        sleep(10);
        if(pNumWidget->isVisible())
             pNumWidget->setVisible(false);
        KeyviaDebug()<< "333333333333333333333333333333333333333";
//        if(bMainShow)
//            emit signalshowMimicDialog();

        break;
    case KEY_TAB:

        break;
    default:
        //emit refreshLcdLightOffTime();
//        binKeys = false;
        return;
    }
//    binKeys = false;

}
void frmNum::selectItem()
{
    for(int i = 0; i < 16 ; i++)
    {
        if((QPushButton *)sender() == pBtnAll[i])
        {
            currentSelectBtn = i;
            break;
        }
    }
    selectItemEvent(currentSelectBtn);
}
void frmNum::selectItemEvent(int btn)
{
    KeyviaDebug() << "btn " << QString::number(btn);
    for(int i = 0; i < 16 ; i++)
    {
        if(i == btn)
        {
            KeyviaDebug() << "btn in" << QString::number(i);
            pBtnAll[i]->setStyleSheet((QString)COL_SEL);
        }
        else
        {
            KeyviaDebug() << "btn out" << QString::number(i);
            pBtnAll[i]->setStyleSheet((QString)COL_NORMAL);
        }

    }
    this->repaint();
}
