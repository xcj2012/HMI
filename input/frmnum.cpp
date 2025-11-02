/*************************************************************************
*
*   文件名称：
*			frmnum.cpp
*
*   软件模块：九宫格输入控件
*
*
*	描述：生成输入控件页面，并根据不同槽函数改变控件风格和按钮功能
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

    this->setObjectName("frmNum");
    bforwardback=false;
    ui->setupUi(this);
    this->setAutoFillBackground(true);
    this->InitForm();
    this->InitProperty();
    this->ChangeStyle();
    this->rot = 0;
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
        currentSelectBtn = 3;
        for(int i = 0 ; i < 16; i++)
        {
            connect(pBtnAll[i],SIGNAL(clicked(bool)),this,SLOT(selectItem()));
            pBtnAll[i]->setStyleSheet((QString)COL_NORMAL);
        }
#if 1
    QString pathName;
    if(iColorStyle==1)
    {
        pathName = QDir::currentPath() + PNGFILE + QString("Close.png");
    }
    else
    {
        pathName = QDir::currentPath() + PNGFILE_2 + QString("Close.png");
    }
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
    if(iColorStyle==1)
    {
        pathName = QDir::currentPath() + PNGFILE + QString("Enter.png");
    }
    else
    {
        pathName = QDir::currentPath() + PNGFILE_2 + QString("Enter.png");
    }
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
    }
    if(iColorStyle==1)
    {
        pathName = QDir::currentPath() + PNGFILE + QString("BackSpace.png");
    }
    else
    {
        pathName = QDir::currentPath() + PNGFILE_2 + QString("BackSpace.png");
    }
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
    }
#else
    QPalette pal_back(this->palette());
    QPixmap PixmapBackGroud;
    QImage  ImageBackGround;
    QString pathName ;
    if(iColorStyle==1)
    {
        pathName = QDir::currentPath() + PNGFILE + QString("Close.png");
    }
    else
    {
        pathName = QDir::currentPath() + PNGFILE_2 + QString("Close.png");
    }
    if(ImageBackGround.load(pathName))
    {

          KeyviaDebug()<< "<<<<<<<<<<<<<<<<<<<<<<<<<ImageBackGround.load(pathName)>>>>>>>>>>>>>>>>>>>>>>>>>.";

#ifdef KF_BGR_COLOR
        PixmapBackGroud=QPixmap::fromImage(
                    ImageBackGround.rgbSwapped().scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(this->ui->btnClose->width(),this->ui->btnClose->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation));
#else
        PixmapBackGroud=QPixmap::fromImage(
                    ImageBackGround.scaled(ImageBackGround.width(),ImageBackGround.height()).scaled(this->ui->btnClose->width(),this->ui->btnClose->height(),Qt::KeepAspectRatio,Qt::SmoothTransformation));

#endif

    }
    PixmapBackGroud=QPixmap::fromImage(ImageBackGround);
    pal_back.setBrush(QPalette::Button,QBrush(PixmapBackGroud));
    this->ui->btnClose->setAutoFillBackground(true);
    this->ui->btnClose->setPalette(pal_back);

#endif
    this->ui->btnSpace->setVisible(false);

    QTimer *setFlagStopRsponseKeyEventTimer=new QTimer(this);
    connect(setFlagStopRsponseKeyEventTimer,SIGNAL(timeout()),this,SLOT(setFlagStopRsponseKeyEventSlot()));//make sure that key event is not blocked when frmnum is hiden
    stopRsponseKeyEvent=false;
    setFlagStopRsponseKeyEventTimer->start(1000);

}

frmNum::~frmNum()
{
    delete ui;
}

void  frmNum::Init(QString style, int fontSize) {
    this->currentStyle = style;
    this->currentFontSize = fontSize;
    this->ChangeStyle();
}

void  frmNum::InitForm()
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
    installEventFilter(this);
}

void  frmNum::InitProperty()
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

void  frmNum::focusChanged(QWidget *oldWidget, QWidget *nowWidget)
{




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
        if (nowWidget->inherits("QLineEdit"))
            if(nowWidget->objectName()=="SkipInput")
                return;

        this->update();
        //isFirst = false;
        if (nowWidget->inherits("QDataTimeEdit")) {
            currentDateTimeEdit = (QDateTimeEdit *)nowWidget;
            currentEditType = "QDateTime";
            this->setVisible(true);
            stopRsponseKeyEvent=true;
            currentSelectBtn = 3;
            selectItemEvent(currentSelectBtn);
        }
        else
        if (nowWidget->inherits("QLineEdit")) {
            currentLineEdit = (QLineEdit *)nowWidget;
            currentEditType = "QLineEdit";
            this->setVisible(true);
            stopRsponseKeyEvent=true;
            currentSelectBtn = 3;
            selectItemEvent(currentSelectBtn);
            //KeyviaDebug() << "<<<<<<<<<<<<<<<<,QLineEdit";
        } else if (nowWidget->inherits("QTextEdit")) {
            currentTextEdit = (QTextEdit *)nowWidget;
            currentEditType = "QTextEdit";
            this->setVisible(true);
            stopRsponseKeyEvent=true;
            currentSelectBtn = 3;
            selectItemEvent(currentSelectBtn);
        } else if (nowWidget->inherits("QPlainTextEdit")) {
            currentPlain = (QPlainTextEdit *)nowWidget;
            currentEditType = "QPlainTextEdit";
            this->setVisible(true);
            stopRsponseKeyEvent=true;
            currentSelectBtn = 3;
            selectItemEvent(currentSelectBtn);
        } else if (nowWidget->inherits("QTextBrowser")) {
            currentBrowser = (QTextBrowser *)nowWidget;
            currentEditType = "QTextBrowser";
            this->setVisible(true);
            stopRsponseKeyEvent=true;
            selectItemEvent(3);
        } else if (nowWidget->inherits("QComboBox")) {
            QComboBox *cbox = (QComboBox *)nowWidget;
            //只有当下拉选择框处于编辑模式才可以输入
            if (cbox->isEditable()) {
                currentLineEdit = cbox->lineEdit() ;
                currentEditType = "QLineEdit";
                this->setVisible(true);
                stopRsponseKeyEvent=true;
                currentSelectBtn = 3;
                selectItemEvent(currentSelectBtn);
            }
        }
        else if (nowWidget->inherits("QSpinBox") ||
                   nowWidget->inherits("QDoubleSpinBox") ||
                   nowWidget->inherits("QDateEdit") ||
                   nowWidget->inherits("QTimeEdit") ||
                   nowWidget->inherits("KeyviaTableWidget") ||
                   nowWidget->inherits("QDateTimeEdit")) {
            currentWidget = nowWidget;
            currentEditType = "QWidget";
            this->setVisible(true);
            stopRsponseKeyEvent=true;
            currentSelectBtn = 3;

            selectItemEvent(currentSelectBtn);
        } else {
            currentWidget = 0;
            currentLineEdit = 0;
            currentTextEdit = 0;
            currentPlain = 0;
            currentBrowser = 0;
            currentEditType = "";
            this->setVisible(false);
            stopRsponseKeyEvent=false;
        }

        pCurrentWidget=nowWidget;
        connect(nowWidget,SIGNAL(destroyed(QObject*)),this,SLOT(hidethis()));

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
#ifdef Q_OS_WIN
        stopRsponseKeyEvent=true;
#else
        this->setVisible(false);
        stopRsponseKeyEvent=false;
#endif


    }
}

bool frmNum::eventFilter(QObject *obj, QEvent *event)
{
    if((event->type()==QEvent::Hide))
    {
        hidePlusMinus();
    }

    if ((event->type() == QEvent::MouseButtonPress)|| (event->type() == QEvent::MouseMove))
    {

        if (currentEditType != "") {
            if (obj != ui->btnClose) {
                this->setVisible(true);
            }
            btnPress = (QPushButton *)obj;
            if (checkPress()) {
                isPress = true;
                timerPress->start(50);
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
    return QWidget::eventFilter(obj, event);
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

void  frmNum::reClicked()
{

    //重复点击
    if (isPress) {
        timerPress->setInterval(30);
        btnPress->click();
    }
}
/***********************************************************************************************
*函数名 : showforwardback
*函数功能描述 : 槽函数，连接到Mainwindows，作用是显示左右箭头，并且将“Spa”按键改为“→”按键，将“-”按键改成“←”
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  frmNum::showforwardback()
{
   bforwardback=true;
   this->ui->btnSpace->setVisible(true);
   this->ui->btnSpace->setText(QString(tr("cur")+"\n→"));
   this->ui->btn00->setText(QString(tr("cur ")+"\n←"));
}
/***********************************************************************************************
*函数名 : hideforwardback
*函数功能描述 : 槽函数，连接到Mainwindows，作用是隐藏左右箭头，并且将“→”按键改为“Spa”按键，将“←”按键改成“-”
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  frmNum::hideforwardback()
{
    bforwardback=false;
    this->ui->btnSpace->setVisible(false);
    this->ui->btnSpace->setText(QString("Spa"));
    this->ui->btn00->setText(QString("-"));
}
/***********************************************************************************************
*函数名 : hidePlusMinus
*函数功能描述 : 设置第四排第二个按钮为"."
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  frmNum::hidePlusMinus()
{
    this->ui->btnDot->setText(".");
}
/***********************************************************************************************
*函数名 : hidePlusMinus
*函数功能描述 : 设置第四排第二个按钮为"±"
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  frmNum::showPlusMinus()
{
    this->ui->btnDot->setText("±");
}
void  frmNum::hidethis()
{
    pCurrentWidget=NULL;
//    qDebug()<<"hide";
    this->hide();
}

/***********************************************************************************************
*函数名 : btn_clicked
*函数功能描述 : 修正一些按键的功能
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 :
*历史版本 : 无
***********************************************************************************************/
void  frmNum::btn_clicked()
{
    if(this->isHidden())
        return;

    if(pCurrentWidget==NULL)
        return;

    //如果当前焦点控件类型为空,则返回不需要继续处理
    if (currentEditType == "") {
        return;
    }
    QPushButton *btn = (QPushButton *)sender();
    QString objectName = btn->objectName();

    //qDebug()<<currentEditType<<objectName;

    if((currentEditType=="QLineEdit")&&(objectName=="btnDot"))
    {
        if(this->ui->btnDot->text()=="±")
            emit PlusMinusSignal();

        return;
    }

    if (objectName == "btnDelete")
    {
        deleteValue();
    }
    else if (objectName == "btnClose")
    {
        emit keyvia_enter();
        if(!((MainWindow*)(pKeyviaMainWindow))->bSpinboxKeyOp)
        {
           this->setVisible(false);
        }
        else
        {
          ((MainWindow*)(pKeyviaMainWindow))->bSpinboxKeyOp=false;
        }


        emit frmNumIsClosed();
    }
    else if (objectName == "btnEnter")
    {
        emit keyvia_enter();
        this->setVisible(false);
        emit frmNumIsClosed();
    }
    else if(objectName == "btn00")
    {
        if(bforwardback)
            cursortforward();
    }
    else if (objectName == "btnSpace")
    {
        if(bforwardback)
        {
            cursortback();
        }
        else
            insertValue(" ");
    }
    else
    {
        QString value = btn->text();
        insertValue(value);
    }
}

void  frmNum::cursortback()
{
    if ((currentEditType == "QWidget" )||(currentEditType == "QLineEdit" ))
        emit CursortBackSignal();

}
void  frmNum::cursortforward()
{
    if ((currentEditType == "QWidget" )||(currentEditType == "QLineEdit" ))
        emit CursortForwardSignal();
}

void  frmNum::insertValue(QString value)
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
        QKeyEvent keyPress(QEvent::KeyPress, 0, Qt::NoModifier, QString(value));
        QApplication::sendEvent(currentTableWidget, &keyPress);
    }
    else if (currentEditType == "QWidget" ) {
#ifdef Q_OS_WIN
        QKeyEvent keyPress(QEvent::KeyPress, 0, Qt::NoModifier, QString(value));
        QApplication::sendEvent(currentWidget, &keyPress);
#endif
        emit InsertValueSignal(QString(value));
    }
}

void  frmNum::deleteValue()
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
        emit BackspaceSignal();
        QKeyEvent keyPress(QEvent::KeyPress, Qt::Key_Backspace, Qt::NoModifier, QString());
        QApplication::sendEvent(currentWidget, &keyPress);
    }
}

void  frmNum::ChangeStyle()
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

void  frmNum::changeStyle(QString topColor, QString bottomColor, QString borderColor, QString textColor)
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
void  frmNum::setRot(int rot)
{
    this->rot = rot;
}

void  frmNum::receiveKeyEvent(input_event ev)
{


    if(!this->isVisible()) return;
    if(ev.value != 0) return ;
    if(ev.type != 1) return;

    //KeyviaDebug() << "ev.type:"<<QString::number(ev.type)
     //             << " ev->code"<<QString::number(ev.code)
     //             << "ev->value"<<QString::number(ev.value);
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
        currentSelectBtn = (currentSelectBtn-currentSelectBtn%4)+(currentSelectBtn%4 + 4 - 1)%4;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_RIGHT:
        currentSelectBtn = (currentSelectBtn-currentSelectBtn%4)+(currentSelectBtn%4 + 4 + 1)%4;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_UP:
        currentSelectBtn = (currentSelectBtn+16 -4 )%16;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_DOWN:
        currentSelectBtn = (currentSelectBtn+16 +4 )%16;
        selectItemEvent(currentSelectBtn);
        break;
    case KEY_ENTER:
        if(currentSelectBtn==3)
        {
            emit frmNumIsClosed();
        }
        pBtnAll[currentSelectBtn]->clicked();
        break;

    case KEY_FRAMEBACK:
        sleep(10);
        if(this->isVisible())
        {
             this->setVisible(false);
        }
        usleep(500000);
        emit frmNumIsClosed();
        break;
    case KEY_TAB:

        break;
    default:

        return;
    }
}
void  frmNum::selectItem()
{
    for(int i = 0; i < 16 ; i++)
    {
        if((QPushButton *)sender() == pBtnAll[i])
        {
            currentSelectBtn = i;
            selectItemEvent(currentSelectBtn);
            if(i==13)
            {
                emit InsertDotSignal();
            }
            break;
        }
    }

}
void  frmNum::selectItemEvent(int btn)
{
    for(int i = 0; i < 16 ; i++)
    {
        QString temp=pBtnAll[i]->styleSheet();

        if((i == btn)&&(temp==COL_NORMAL))
        {
            pBtnAll[i]->setStyleSheet((QString)COL_SEL);
            continue;
        }
        if((i != btn)&&(temp==COL_SEL))
        {
             pBtnAll[i]->setStyleSheet((QString)COL_NORMAL);

        }
    }
}

void  frmNum::setFlagStopRsponseKeyEventSlot()
{
    if(this->isVisible())
        stopRsponseKeyEvent=true;
    else
        stopRsponseKeyEvent=false;
}

void  frmNum::mousePressEvent(QMouseEvent *e)
{

    if(!this->isVisible())
        return;

    for(int i = 0 ; i < 16; i++)
    {

        if(!pBtnAll[i]->isVisible())
            continue;
        int x=(e->globalPos()+pBtnAll[i]->mapFromGlobal(QPoint(0,0))).x();
        int y=(e->globalPos()+pBtnAll[i]->mapFromGlobal(QPoint(0,0))).y();


        if((x<pBtnAll[i]->width())&&(x>0))
            if((y<pBtnAll[i]->height())&&(y>0))
            {
                pBtnAll[i]->click();
                break;
            }

    }

    QWidget::mousePressEvent(e);
}


KeyviaAccessInputWidget::KeyviaAccessInputWidget(QWidget *parent,int Type)
{

    (void) parent;

    this->showNormal();

    thisType=Type;


    finishLoadThis=false;
    setContentsMargins(0,0,0,0);
    QVBoxLayout *KeyviaAccessInputVLayout = new QVBoxLayout();
    KeyviaAccessInputVLayout->setContentsMargins(0,0,0,0);
    setLayout(KeyviaAccessInputVLayout);
    setFixedSize(460,240);

    setGeometry(10,380,460,240);

    this->setWindowFlags(Qt::Tool | Qt::WindowStaysOnTopHint | Qt::FramelessWindowHint);



    QPalette pal_title(this->palette());
#ifdef Q_OS_LINUX
    if (iColorStyle==1)
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_R,TITLE_BACK_COLOR_G,TITLE_BACK_COLOR_B));
    else
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_R_2,TITLE_BACK_COLOR_G_2,TITLE_BACK_COLOR_B_2));
#else
    if (iColorStyle==1)
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_B,TITLE_BACK_COLOR_G,TITLE_BACK_COLOR_R));
    else
        pal_title.setColor(QPalette::Background,QColor(TITLE_BACK_COLOR_B_2,TITLE_BACK_COLOR_G_2,TITLE_BACK_COLOR_R_2));

#endif



    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    this->setAutoFillBackground(true);



    QHBoxLayout *Row1=new QHBoxLayout();
    QHBoxLayout *Row2=new QHBoxLayout();
    QHBoxLayout *Row3=new QHBoxLayout();
    QHBoxLayout *Row4=new QHBoxLayout();
    QHBoxLayout *Row5=new QHBoxLayout();
    QHBoxLayout *RowNote=new QHBoxLayout();

    KeyviaAccessInputVLayout->addSpacing(5);
    KeyviaAccessInputVLayout->addLayout(Row1);
    KeyviaAccessInputVLayout->addLayout(Row2);
    KeyviaAccessInputVLayout->addLayout(Row3);
    KeyviaAccessInputVLayout->addLayout(Row4);
    KeyviaAccessInputVLayout->addLayout(Row5);
    KeyviaAccessInputVLayout->addLayout(RowNote);


    note=new QLabel(this);
    RowNote->addWidget(note);
    RowNote->addStretch();


    for(int i=0;i<39;i++)
    {
        QPushButton *buttontmp=new QPushButton();
        buttontmp->setFixedSize(38,38);

        button[i]=buttontmp;
         connect(buttontmp,SIGNAL(pressed()),this,SLOT(selectItem()));

        buttontmp->setStyleSheet((QString)COL_NORMAL2);
    }

    if(Type!=1)
    {
        Row1->addStretch();
        for(int i=0;i<10;i++)
        {
            Row1->addWidget(button[i]);
            Row1->addSpacing(2);
        }
        Row1->addStretch();

        Row2->addStretch();
        for(int i=10;i<19;i++)
        {

            Row2->addWidget(button[i]);
            Row2->addSpacing(2);
        }
        Row2->addStretch();

        Row3->addStretch();
        for(int i=19;i<28;i++)
        {

            Row3->addWidget(button[i]);
            Row3->addSpacing(2);
        }
        Row3->addStretch();

        Row4->addStretch();
        for(int i=28;i<36;i++)
        {
            Row4->addWidget(button[i]);
            Row4->addSpacing(2);
        }
        Row4->addStretch();

        Row5->addStretch();
        for(int i=36;i<39;i++)
        {
            Row5->addWidget(button[i]);
            Row5->addSpacing(2);
        }
        Row5->addStretch();

        button[KEYBOARD_Space]->setFixedWidth(250);
    }
    else
    {
        Row1->addStretch();
        for(int i=0;i<10;i++)
        {
            Row1->addWidget(button[i]);
            Row1->addSpacing(2);
        }
        Row1->addStretch();

        Row2->addStretch();
        for(int i=10;i<19;i++)
        {

            Row2->addWidget(button[i]);
            Row2->addSpacing(2);
        }
        Row2->addStretch();

        Row3->addStretch();
        for(int i=19;i<28;i++)
        {

            Row3->addWidget(button[i]);
            Row3->addSpacing(2);
        }
        Row3->addStretch();


        Row4->addStretch();


        Row4->addWidget(button[KEYBOARD_NumSpecial]);

        Row4->addWidget(button[KEYBOARD_douhao]);

        Row4->addWidget(button[KEYBOARD_Space]);

        Row4->addWidget(button[KEYBOARD_juhao]);

        Row4->addWidget(button[KEYBOARD_Back]);

        button[KEYBOARD_Space]->setFixedWidth(180);

        Row4->addStretch();




        button[KEYBOARD_AA]->hide();
        button[KEYBOARD_OO]->hide();
        button[KEYBOARD_UU]->hide();
        button[KEYBOARD_BB]->hide();
        button[KEYBOARD_lift]->hide();
        button[KEYBOARD_right]->hide();


        setFixedSize(460,190);

        setGeometry(10,380,460,190);
    }





    button[KEYBOARD_Enter]->setText("Enter");
    button[KEYBOARD_NumSpecial]->setText("Shift");


    button[KEYBOARD_Space]->setText("Space");
    button[KEYBOARD_Back]->setText("Del");

    button[KEYBOARD_douhao]->setText(",");
    button[KEYBOARD_juhao]->setText(".");

    button[KEYBOARD_lift]->setText("<--");
    button[KEYBOARD_right]->setText("-->");



    button[KEYBOARD_NumSpecial]->setFixedWidth(90);
    button[KEYBOARD_UpDown]->setFixedWidth(60);
    button[KEYBOARD_Enter]->setFixedWidth(60);
    button[KEYBOARD_Back]->setFixedWidth(90);





    connect(button[KEYBOARD_UpDown],SIGNAL(clicked(bool)),this,SLOT(switchButtonCaps()));
    connect(button[KEYBOARD_NumSpecial],SIGNAL(clicked(bool)),this,SLOT(shiftButton()));

    connect(button[KEYBOARD_Enter],SIGNAL(clicked(bool)),this,SLOT(hideThis()));




    connect(button[KEYBOARD_Q],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_W],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_E],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_R],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_T],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_Y],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_U],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_I],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_O],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_P],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_A],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_S],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_D],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_F],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_G],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_H],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_J],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_K],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_L],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_Z],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_X],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_C],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_V],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_B],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_N],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_M],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_AA],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_OO],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_UU],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_BB],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_douhao],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_juhao],SIGNAL(clicked(bool)),this,SLOT(inputText()));


    connect(button[KEYBOARD_Back],SIGNAL(clicked(bool)),this,SLOT(deleteText()));

    button[KEYBOARD_lift]->hide();
    button[KEYBOARD_right]->hide();


    connect(button[KEYBOARD_Space],SIGNAL(clicked(bool)),this,SLOT(inputTextSpace()));


    finishLoadThis=true;

    buttonCaps=true;
    buttonShift=false;
    switchButtonCaps();

    connect(((MainWindow*)pKeyviaMainWindow),SIGNAL(ev_siganl(input_event)),this,SLOT(receiveKeyEvent(input_event)),Qt::QueuedConnection);

}



KeyviaAccessInputWidget::KeyviaAccessInputWidget(QWidget *parent)
{

    thisType=0;

    this->showNormal();
    this->raise();

    curretnobj=NULL;

    finishLoadThis=false;
    setContentsMargins(0,0,0,0);
    QVBoxLayout *KeyviaAccessInputVLayout = new QVBoxLayout();
    KeyviaAccessInputVLayout->setContentsMargins(0,0,0,0);
    setLayout(KeyviaAccessInputVLayout);
    setFixedSize(460,240);

    setGeometry(10,380,460,240);

    this->setWindowFlags(Qt::Tool | Qt::WindowStaysOnTopHint | Qt::FramelessWindowHint);

    QPalette palette = this->palette();
    palette.setBrush(QPalette::Background,QColor(50,50,50,220));
    this->setPalette(palette);

    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    this->setAutoFillBackground(true);



    QHBoxLayout *Row1=new QHBoxLayout();
    QHBoxLayout *Row2=new QHBoxLayout();
    QHBoxLayout *Row3=new QHBoxLayout();
    QHBoxLayout *Row4=new QHBoxLayout();
    QHBoxLayout *Row5=new QHBoxLayout();
    QHBoxLayout *RowNote=new QHBoxLayout();

    KeyviaAccessInputVLayout->addSpacing(5);
    KeyviaAccessInputVLayout->addLayout(Row1);
    KeyviaAccessInputVLayout->addLayout(Row2);
    KeyviaAccessInputVLayout->addLayout(Row3);
    KeyviaAccessInputVLayout->addLayout(Row4);
    KeyviaAccessInputVLayout->addLayout(Row5);
    KeyviaAccessInputVLayout->addLayout(RowNote);


    note=new QLabel(this);
    RowNote->addWidget(note);
    RowNote->addStretch();


    for(int i=0;i<39;i++)
    {
        QPushButton *buttontmp=new QPushButton(parent);
        buttontmp->setFixedSize(38,38);

        button[i]=buttontmp;
         connect(buttontmp,SIGNAL(pressed()),this,SLOT(selectItem()));

        buttontmp->setStyleSheet((QString)COL_NORMAL2);
    }

    Row1->addStretch();
    for(int i=0;i<10;i++)
    {
        Row1->addWidget(button[i]);
        Row1->addSpacing(2);
    }
    Row1->addStretch();

    Row2->addStretch();
    for(int i=10;i<19;i++)
    {

        Row2->addWidget(button[i]);
        Row2->addSpacing(2);
    }
    Row2->addStretch();

    Row3->addStretch();
    for(int i=19;i<28;i++)
    {

        Row3->addWidget(button[i]);
        Row3->addSpacing(2);
    }
    Row3->addStretch();

    Row4->addStretch();
    for(int i=28;i<36;i++)
    {
        Row4->addWidget(button[i]);
        Row4->addSpacing(2);
    }
    Row4->addStretch();

    Row5->addStretch();
    for(int i=36;i<39;i++)
    {
        Row5->addWidget(button[i]);
        Row5->addSpacing(2);
    }
    Row5->addStretch();





    button[KEYBOARD_Enter]->setText("Enter");
    button[KEYBOARD_NumSpecial]->setText("Shift");


    button[KEYBOARD_Space]->setText("Space");
    button[KEYBOARD_Back]->setText("Del");

    button[KEYBOARD_douhao]->setText(",");
    button[KEYBOARD_juhao]->setText(".");

    button[KEYBOARD_lift]->setText("<--");
    button[KEYBOARD_right]->setText("-->");



    button[KEYBOARD_NumSpecial]->setFixedWidth(90);
    button[KEYBOARD_UpDown]->setFixedWidth(60);
    button[KEYBOARD_Enter]->setFixedWidth(60);
    button[KEYBOARD_Back]->setFixedWidth(90);

    button[KEYBOARD_Space]->setFixedWidth(250);



    connect(button[KEYBOARD_UpDown],SIGNAL(clicked(bool)),this,SLOT(switchButtonCaps()));
    connect(button[KEYBOARD_NumSpecial],SIGNAL(clicked(bool)),this,SLOT(shiftButton()));

    connect(button[KEYBOARD_Enter],SIGNAL(clicked(bool)),this,SLOT(hideThis()));




    connect(button[KEYBOARD_Q],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_W],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_E],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_R],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_T],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_Y],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_U],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_I],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_O],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_P],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_A],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_S],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_D],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_F],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_G],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_H],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_J],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_K],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_L],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_Z],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_X],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_C],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_V],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_B],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_N],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_M],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_AA],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_OO],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_UU],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_BB],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_douhao],SIGNAL(clicked(bool)),this,SLOT(inputText()));
    connect(button[KEYBOARD_juhao],SIGNAL(clicked(bool)),this,SLOT(inputText()));


    connect(button[KEYBOARD_Back],SIGNAL(clicked(bool)),this,SLOT(deleteText()));

    button[KEYBOARD_lift]->hide();
    button[KEYBOARD_right]->hide();


    connect(button[KEYBOARD_Space],SIGNAL(clicked(bool)),this,SLOT(inputTextSpace()));


    finishLoadThis=true;

    buttonCaps=true;
    buttonShift=false;
    switchButtonCaps();

    currentSelectBtn=KEYBOARD_Enter;



    connect(((MainWindow*)pKeyviaMainWindow),SIGNAL(ev_siganl(input_event)),this,SLOT(receiveKeyEvent(input_event)),Qt::QueuedConnection);

}

void  KeyviaAccessInputWidget::hideThis()
{

   emit finishInputText();

   this->hide();

}

void  KeyviaAccessInputWidget::cursorR()
{
    if(!finishLoadThis)
        return;

    if(curretnobj==NULL)
        return;

    QLineEdit *tmp=(QLineEdit *)curretnobj;

    if(tmp->isHidden())
        return;

    tmp->setCursorPosition((tmp->cursorPosition()+(1+tmp->text().size())-1)%(1+tmp->text().size()));

}
void  KeyviaAccessInputWidget::cursorL()
{
    if(!finishLoadThis)
        return;


    if(curretnobj==NULL)
        return;

    QLineEdit *tmp=(QLineEdit *)curretnobj;

    if(tmp->isHidden())
        return;


    tmp->setCursorPosition((1+tmp->cursorPosition())%(1+tmp->text().size()));
}


void  KeyviaAccessInputWidget::inputTextSpace()
{
    if(!finishLoadThis)
        return;

    if(curretnobj==NULL)
        return;

    QLineEdit *tmp=(QLineEdit *)curretnobj;

    if(tmp->isHidden())
        return;

    tmp->insert(" ");
}

void  KeyviaAccessInputWidget::inputText()
{
    if(!finishLoadThis)
        return;

    if(curretnobj==NULL)
        return;

    QLineEdit *tmp=(QLineEdit *)curretnobj;

    if(tmp->isHidden())
        return;

    tmp->insert(((QPushButton *)sender())->text());


}
void  KeyviaAccessInputWidget::deleteText()
{
    if(!finishLoadThis)
        return;

    if(curretnobj==NULL)
        return;

    QLineEdit *tmp=(QLineEdit *)curretnobj;

    if(tmp->isHidden())
        return;

    tmp->backspace();
}

void  KeyviaAccessInputWidget::shiftButton()
{
    if(!finishLoadThis)
        return;

    if(curretnobj==NULL)
        return;

    if(buttonShift)
    {
        buttonShift=false;
        resetButtonCaps();
        return;
    }

    buttonShift=true;
    button[KEYBOARD_Q]->setText("1");
    button[KEYBOARD_W]->setText("2");
    button[KEYBOARD_E]->setText("3");
    button[KEYBOARD_R]->setText("4");
    button[KEYBOARD_T]->setText("5");
    button[KEYBOARD_Y]->setText("6");
    button[KEYBOARD_U]->setText("7");
    button[KEYBOARD_I]->setText("8");
    button[KEYBOARD_O]->setText("9");
    button[KEYBOARD_P]->setText("0");
    button[KEYBOARD_A]->setText("!");
    button[KEYBOARD_S]->setText("@");
    button[KEYBOARD_D]->setText("#");
    button[KEYBOARD_F]->setText("$");
    button[KEYBOARD_G]->setText("%");
    button[KEYBOARD_H]->setText("?");
    button[KEYBOARD_J]->setText("*");
    button[KEYBOARD_K]->setText("(");
    button[KEYBOARD_L]->setText(")");
    button[KEYBOARD_Z]->setText("'");
    button[KEYBOARD_X]->setText("/");
    button[KEYBOARD_C]->setText("-");
    button[KEYBOARD_V]->setText("_");
    button[KEYBOARD_B]->setText(":");
    button[KEYBOARD_N]->setText(";");
    button[KEYBOARD_M]->setText(",");
}

void  KeyviaAccessInputWidget::resetButtonCaps()
{
    if(!finishLoadThis)
        return;

    if(curretnobj==NULL)
        return;

    if(buttonCaps)
        buttonCaps=false;
    else
        buttonCaps=true;

    switchButtonCaps();

}

void  KeyviaAccessInputWidget::switchButtonCaps()
{

    if(!finishLoadThis)
        return;

    if(buttonShift)
        return;

    if(!buttonCaps)
    {
        button[KEYBOARD_Q]->setText("Q");
        button[KEYBOARD_W]->setText("W");
        button[KEYBOARD_E]->setText("E");
        button[KEYBOARD_R]->setText("R");
        button[KEYBOARD_T]->setText("T");
        button[KEYBOARD_Y]->setText("Y");
        button[KEYBOARD_U]->setText("U");
        button[KEYBOARD_I]->setText("I");
        button[KEYBOARD_O]->setText("O");
        button[KEYBOARD_P]->setText("P");
        button[KEYBOARD_A]->setText("A");
        button[KEYBOARD_S]->setText("S");
        button[KEYBOARD_D]->setText("D");
        button[KEYBOARD_F]->setText("F");
        button[KEYBOARD_G]->setText("G");
        button[KEYBOARD_H]->setText("H");
        button[KEYBOARD_J]->setText("J");
        button[KEYBOARD_K]->setText("K");
        button[KEYBOARD_L]->setText("L");
        button[KEYBOARD_Z]->setText("Z");
        button[KEYBOARD_X]->setText("X");
        button[KEYBOARD_C]->setText("C");
        button[KEYBOARD_V]->setText("V");
        button[KEYBOARD_B]->setText("B");
        button[KEYBOARD_N]->setText("N");
        button[KEYBOARD_M]->setText("M");
        button[KEYBOARD_UpDown]->setText("CAPS");
        button[KEYBOARD_AA]->setText("Ä");
        button[KEYBOARD_OO]->setText("Ö");
        button[KEYBOARD_UU]->setText("Ü");
        button[KEYBOARD_BB]->setText("ß");

        buttonCaps=true;
    }
    else
    {
        button[KEYBOARD_Q]->setText("q");
        button[KEYBOARD_W]->setText("w");
        button[KEYBOARD_E]->setText("e");
        button[KEYBOARD_R]->setText("r");
        button[KEYBOARD_T]->setText("t");
        button[KEYBOARD_Y]->setText("y");
        button[KEYBOARD_U]->setText("u");
        button[KEYBOARD_I]->setText("i");
        button[KEYBOARD_O]->setText("o");
        button[KEYBOARD_P]->setText("p");
        button[KEYBOARD_A]->setText("a");
        button[KEYBOARD_S]->setText("s");
        button[KEYBOARD_D]->setText("d");
        button[KEYBOARD_F]->setText("f");
        button[KEYBOARD_G]->setText("g");
        button[KEYBOARD_H]->setText("h");
        button[KEYBOARD_J]->setText("j");
        button[KEYBOARD_K]->setText("k");
        button[KEYBOARD_L]->setText("l");
        button[KEYBOARD_Z]->setText("z");
        button[KEYBOARD_X]->setText("x");
        button[KEYBOARD_C]->setText("c");
        button[KEYBOARD_V]->setText("v");
        button[KEYBOARD_B]->setText("b");
        button[KEYBOARD_N]->setText("n");
        button[KEYBOARD_M]->setText("m");
        button[KEYBOARD_UpDown]->setText("caps");
        button[KEYBOARD_AA]->setText("ä");
        button[KEYBOARD_OO]->setText("ö");
        button[KEYBOARD_UU]->setText("ü");
        button[KEYBOARD_BB]->setText("ß");

        buttonCaps=false;
    }

}

void  KeyviaAccessInputWidget::selectItem()
{
    if(!finishLoadThis)
        return;
    if(curretnobj==NULL)
        return;

    for(int i = 0; i < 39 ; i++)
    {
        if((QPushButton *)sender() == button[i])
        {
            currentSelectBtn = i;
            selectItemEvent(currentSelectBtn);

            break;
        }
    }

}

void  KeyviaAccessInputWidget::selectItemEvent(int btn)
{
    if(!finishLoadThis)
        return;
    if(curretnobj==NULL)
        return;

    for(int i = 0; i < 39 ; i++)
    {
        QString temp=button[i]->styleSheet();

        if((i == btn)&&(temp==COL_NORMAL2))
        {
            button[i]->setStyleSheet((QString)COL_SEL2);
            button[currentSelectBtn]->setFocus();
            continue;
        }
        if((i != btn)&&(temp==COL_SEL2))
        {
             button[i]->setStyleSheet((QString)COL_NORMAL2);

        }
    }
}


bool KeyviaAccessInputWidget::eventFilter(QObject *obj, QEvent *event)
{
    if(finishLoadThis)
    {

        if(event->type() == QEvent::FocusIn)
        {
            curretnobj=obj;
            this->show();
            currentSelectBtn=KEYBOARD_Enter;

            selectItemEvent(currentSelectBtn);

        }

        if(event->type() == QEvent::FocusOut)
        {
            curretnobj=NULL;
            this->hide();

        }

    }

    return QWidget::eventFilter(obj,event);
}


void  KeyviaAccessInputWidget::key_right()
{

    if(currentSelectBtn==KEYBOARD_P)
    {
        currentSelectBtn=KEYBOARD_Q;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if(currentSelectBtn==KEYBOARD_L)
    {
        currentSelectBtn=KEYBOARD_A;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if(currentSelectBtn==KEYBOARD_Enter)
    {
        currentSelectBtn=KEYBOARD_UpDown;
        selectItemEvent(currentSelectBtn);
        return;
    }



    if((currentSelectBtn>=KEYBOARD_Q)&&(currentSelectBtn<KEYBOARD_P))
    {
        currentSelectBtn+=1;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if((currentSelectBtn>=KEYBOARD_A)&&(currentSelectBtn<KEYBOARD_L))
    {
        currentSelectBtn+=1;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if((currentSelectBtn>=KEYBOARD_UpDown)&&(currentSelectBtn<KEYBOARD_Enter))
    {
        currentSelectBtn+=1;
        selectItemEvent(currentSelectBtn);
        return;
    }


    if(thisType==0)
    {
        if(currentSelectBtn==KEYBOARD_Back)
        {
            currentSelectBtn=KEYBOARD_NumSpecial;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_NumSpecial)
        {
            currentSelectBtn=KEYBOARD_AA;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_AA)
        {
            currentSelectBtn=KEYBOARD_OO;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_OO)
        {
            currentSelectBtn=KEYBOARD_UU;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_UU)
        {
            currentSelectBtn=KEYBOARD_BB;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_BB)
        {
            currentSelectBtn=KEYBOARD_douhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_douhao)
        {
            currentSelectBtn=KEYBOARD_juhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_juhao)
        {
            currentSelectBtn=KEYBOARD_Back;
            selectItemEvent(currentSelectBtn);
            return;
        }

    }


    if(thisType==1)
    {

        if(currentSelectBtn==KEYBOARD_Back)
        {
            currentSelectBtn=KEYBOARD_NumSpecial;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_NumSpecial)
        {
            currentSelectBtn=KEYBOARD_douhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_douhao)
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_Space)
        {
            currentSelectBtn=KEYBOARD_juhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_juhao)
        {
            currentSelectBtn=KEYBOARD_Back;
            selectItemEvent(currentSelectBtn);
            return;
        }
    }



}
void  KeyviaAccessInputWidget::key_left()
{

    if(currentSelectBtn==KEYBOARD_Q)
    {
        currentSelectBtn=KEYBOARD_P;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if(currentSelectBtn==KEYBOARD_A)
    {
        currentSelectBtn=KEYBOARD_L;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if(currentSelectBtn==KEYBOARD_UpDown)
    {
        currentSelectBtn=KEYBOARD_Enter;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if(currentSelectBtn==KEYBOARD_Enter)
    {
        currentSelectBtn=KEYBOARD_M;
        selectItemEvent(currentSelectBtn);
        return;
    }


    if((currentSelectBtn>KEYBOARD_Q)&&(currentSelectBtn<=KEYBOARD_P))
    {
        currentSelectBtn-=1;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if((currentSelectBtn>KEYBOARD_A)&&(currentSelectBtn<=KEYBOARD_L))
    {
        currentSelectBtn-=1;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if((currentSelectBtn>KEYBOARD_UpDown)&&(currentSelectBtn<=KEYBOARD_Enter))
    {
        currentSelectBtn-=1;
        selectItemEvent(currentSelectBtn);
        return;
    }


    if(thisType==0)
    {
        if(currentSelectBtn==KEYBOARD_NumSpecial)
        {
            currentSelectBtn=KEYBOARD_Back;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_Back)
        {
            currentSelectBtn=KEYBOARD_juhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_juhao)
        {
            currentSelectBtn=KEYBOARD_douhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_douhao)
        {
            currentSelectBtn=KEYBOARD_BB;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_BB)
        {
            currentSelectBtn=KEYBOARD_UU;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_UU)
        {
            currentSelectBtn=KEYBOARD_OO;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_OO)
        {
            currentSelectBtn=KEYBOARD_AA;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_AA)
        {
            currentSelectBtn=KEYBOARD_NumSpecial;
            selectItemEvent(currentSelectBtn);
            return;
        }

    }

    if(thisType==1)
    {
        if(currentSelectBtn==KEYBOARD_NumSpecial)
        {
            currentSelectBtn=KEYBOARD_Back;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_douhao)
        {
            currentSelectBtn=KEYBOARD_NumSpecial;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_Space)
        {
            currentSelectBtn=KEYBOARD_douhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_juhao)
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if(currentSelectBtn==KEYBOARD_Back)
        {
            currentSelectBtn=KEYBOARD_juhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

    }


}

void  KeyviaAccessInputWidget::key_up()
{

    if((currentSelectBtn>=KEYBOARD_A)&&(currentSelectBtn<=KEYBOARD_L))
    {
        currentSelectBtn-=10;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if((currentSelectBtn==KEYBOARD_UpDown))
    {
        currentSelectBtn=KEYBOARD_A;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if((currentSelectBtn>=KEYBOARD_UpDown)&&(currentSelectBtn<KEYBOARD_Enter))
    {
        currentSelectBtn-=10;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if((currentSelectBtn==KEYBOARD_Enter))
    {
        currentSelectBtn=KEYBOARD_L;
        selectItemEvent(currentSelectBtn);
        return;
    }


    if(thisType==0)
    {
        if((currentSelectBtn==KEYBOARD_Space))
        {
            currentSelectBtn=KEYBOARD_NumSpecial;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn>=KEYBOARD_Q)&&(currentSelectBtn<=KEYBOARD_P))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_NumSpecial))
        {
            currentSelectBtn=KEYBOARD_UpDown;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_AA))
        {
            currentSelectBtn=KEYBOARD_Z;
            selectItemEvent(currentSelectBtn);
            return;
        }
        if((currentSelectBtn==KEYBOARD_OO))
        {
            currentSelectBtn=KEYBOARD_X;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_UU))
        {
            currentSelectBtn=KEYBOARD_C;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_BB))
        {
            currentSelectBtn=KEYBOARD_V;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_douhao))
        {
            currentSelectBtn=KEYBOARD_B;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_juhao))
        {
            currentSelectBtn=KEYBOARD_N;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_Back))
        {
            currentSelectBtn=KEYBOARD_M;
            selectItemEvent(currentSelectBtn);
            return;
        }

    }


    if(thisType==1)
    {
        if((currentSelectBtn==KEYBOARD_Back))
        {
            currentSelectBtn=KEYBOARD_M;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_juhao))
        {
            currentSelectBtn=KEYBOARD_N;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_Space))
        {
            currentSelectBtn=KEYBOARD_V;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_douhao))
        {
            currentSelectBtn=KEYBOARD_Z;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_NumSpecial))
        {
            currentSelectBtn=KEYBOARD_UpDown;
            selectItemEvent(currentSelectBtn);
            return;
        }


        if((currentSelectBtn==KEYBOARD_Q))
        {
            currentSelectBtn=KEYBOARD_NumSpecial;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_W))
        {
            currentSelectBtn=KEYBOARD_douhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_E))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_R))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_T))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_Y))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_U))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_I))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_O))
        {
            currentSelectBtn=KEYBOARD_juhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_P))
        {
            currentSelectBtn=KEYBOARD_Back;
            selectItemEvent(currentSelectBtn);
            return;
        }


    }



}

void  KeyviaAccessInputWidget::key_down()
{

    if((currentSelectBtn==KEYBOARD_Space))
    {
        currentSelectBtn=KEYBOARD_Q;
        selectItemEvent(currentSelectBtn);
        return;
    }


    if((currentSelectBtn>=KEYBOARD_Q)&&(currentSelectBtn<KEYBOARD_P))
    {
        currentSelectBtn+=10;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if((currentSelectBtn==KEYBOARD_P))
    {
        currentSelectBtn=KEYBOARD_L;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if((currentSelectBtn>=KEYBOARD_A)&&(currentSelectBtn<KEYBOARD_L))
    {
        currentSelectBtn+=10;
        selectItemEvent(currentSelectBtn);
        return;
    }


    if(currentSelectBtn==KEYBOARD_L)
    {
        currentSelectBtn=KEYBOARD_Enter;
        selectItemEvent(currentSelectBtn);
        return;
    }

    if(thisType==0)
    {

        if((currentSelectBtn==KEYBOARD_UpDown))
        {
            currentSelectBtn=KEYBOARD_NumSpecial;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_Z))
        {
            currentSelectBtn=KEYBOARD_AA;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_X))
        {
            currentSelectBtn=KEYBOARD_OO;
            selectItemEvent(currentSelectBtn);
            return;
        }
        if((currentSelectBtn==KEYBOARD_C))
        {
            currentSelectBtn=KEYBOARD_UU;
            selectItemEvent(currentSelectBtn);
            return;
        }
        if((currentSelectBtn==KEYBOARD_V))
        {
            currentSelectBtn=KEYBOARD_BB;
            selectItemEvent(currentSelectBtn);
            return;
        }
        if((currentSelectBtn==KEYBOARD_B))
        {
            currentSelectBtn=KEYBOARD_douhao;
            selectItemEvent(currentSelectBtn);
            return;
        }
        if((currentSelectBtn==KEYBOARD_N))
        {
            currentSelectBtn=KEYBOARD_juhao;
            selectItemEvent(currentSelectBtn);
            return;
        }
        if((currentSelectBtn==KEYBOARD_M))
        {
            currentSelectBtn=KEYBOARD_Back;
            selectItemEvent(currentSelectBtn);
            return;
        }


        if((currentSelectBtn==KEYBOARD_NumSpecial))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_AA))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_OO))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_UU))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_BB))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_douhao))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_juhao))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_Back))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }
    }


    if(thisType==1)
    {
        if((currentSelectBtn==KEYBOARD_Back))
        {
            currentSelectBtn=KEYBOARD_P;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_juhao))
        {
            currentSelectBtn=KEYBOARD_U;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_Space))
        {
            currentSelectBtn=KEYBOARD_T;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_douhao))
        {
            currentSelectBtn=KEYBOARD_W;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_NumSpecial))
        {
            currentSelectBtn=KEYBOARD_Q;
            selectItemEvent(currentSelectBtn);
            return;
        }


        if((currentSelectBtn==KEYBOARD_UpDown))
        {
            currentSelectBtn=KEYBOARD_NumSpecial;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_Z))
        {
            currentSelectBtn=KEYBOARD_douhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_X)||(currentSelectBtn==KEYBOARD_C)||(currentSelectBtn==KEYBOARD_V)||(currentSelectBtn==KEYBOARD_B))
        {
            currentSelectBtn=KEYBOARD_Space;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_N))
        {
            currentSelectBtn=KEYBOARD_juhao;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_M))
        {
            currentSelectBtn=KEYBOARD_Back;
            selectItemEvent(currentSelectBtn);
            return;
        }

        if((currentSelectBtn==KEYBOARD_Enter))
        {
            currentSelectBtn=KEYBOARD_Back;
            selectItemEvent(currentSelectBtn);
            return;
        }

    }

}


void  KeyviaAccessInputWidget::key_enter()
{
    emit button[currentSelectBtn]->click();

//    emit finishInputText();

}


void  KeyviaAccessInputWidget::receiveKeyEvent(input_event ev)
{
    if(!this->isVisible()) return;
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
        key_left();
        break;
    case KEY_RIGHT:
        key_right();

        break;
    case KEY_UP:
        key_up();

        break;
    case KEY_DOWN:
        key_down();

        break;
    case KEY_ENTER:
        key_enter();
        break;

    case KEY_FRAMEBACK:
        break;
    case KEY_TAB:

        break;
    default:

        return;
    }
}
