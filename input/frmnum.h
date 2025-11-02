#ifndef FRMNUM_H
#define FRMNUM_H

#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QTextEdit>
#include <QPlainTextEdit>
#include <QTextBrowser>
#include <QPushButton>
#include <QTimer>
#include <QTimeEdit>
#include <QDateTimeEdit>
#include <QTableWidget>
#include <QLabel>
#ifdef Q_OS_WIN
#include <input/input.h>
#else
#include <linux/input.h>
#endif
#define PNGFILE "/config/BMP/Test/"
#define PNGFILE_2 "/config/BMP2/Test/"
#define COL_SEL "QPushButton{background:lightGray}"
#define COL_NORMAL "QPushButton{background:white}"

namespace Ui
{
    class frmNum;
}

class frmNum : public QWidget
{
    Q_OBJECT

public:
    explicit frmNum(QWidget *parent = 0);
    ~frmNum();

    //单例模式,保证一个程序只存在一个输入法实例对象
    static frmNum *Instance() {
        if (!_instance) {
            _instance = new frmNum;
        }
        return _instance;
    }
public:

    //初始化面板状态,包括字体大小
    void  Init(QString style, int fontSize);
    void  setRot(int rot);           //设置屏幕旋转的方向

protected:
    //事件过滤器,处理鼠标按下弹出输入法面板
    bool eventFilter(QObject *obj, QEvent *event);
signals:
    void  keyvia_enter();
    void  frmNumIsClosed();
    void  CursortForwardSignal();
    void  CursortBackSignal();
    void  InsertValueSignal(QString);
    void  InsertDotSignal();
    void  BackspaceSignal();
    void  PlusMinusSignal();
private slots:
    //焦点改变事件槽函数处理
    void  focusChanged(QWidget *oldWidget, QWidget *nowWidget);
    //焦点改变事件槽函数处理
    //void  focusOut(QWidget *oldWidget, QWidget *nowWidget);
    //输入法面板按键处理
    void  btn_clicked();
    //改变输入法面板样式
    void  changeStyle(QString topColor, QString bottomColor,
                     QString borderColor, QString textColor);
    //定时器处理退格键
    void  reClicked();

    void  setFlagStopRsponseKeyEventSlot();


public slots:
    void  receiveKeyEvent(input_event ev);
    void  selectItem();
    void  selectItemEvent(int btn);
    void  showforwardback();
    void  hideforwardback();
    void  hidePlusMinus();
    void  showPlusMinus();
private:
    bool  bforwardback;


private slots:
    void  cursortback();
    void  cursortforward();
    void  hidethis();

private:

    Ui::frmNum *ui;
    static frmNum *_instance;       //实例对象

    int  rot;                       //定义旋转方向0:0度；1：:90度；2:180度；3；270度;默认0度
    bool isPress;                   //是否长按退格键
    QPushButton *btnPress;          //长按按钮
    QTimer *timerPress;             //退格键定时器
    bool checkPress();              //校验当前长按的按钮

    bool isFirst;                   //是否首次加载
    void  InitForm();                //初始化窗体数据
    void  InitProperty();            //初始化属性
    void  ChangeStyle();             //改变样式


    //QWidget *lastWidget;            //上次焦点的对象
    QWidget *currentWidget;         //当前焦点的对象
    QDateTimeEdit *currentDateTimeEdit;     //当前焦点的单行文本框
    QTimeEdit *currentTimeEdit;     //当前焦点的单行文本框
    QLineEdit *currentLineEdit;     //当前焦点的单行文本框
    QTextEdit *currentTextEdit;     //当前焦点的多行文本框
    QPlainTextEdit *currentPlain;   //当前焦点的富文本框
    QTextBrowser *currentBrowser;   //当前焦点的文本浏览框

    QTableWidget  *currentTableWidget;  //当前焦点的tabwidget

    QPushButton * pBtnAll[16];             //重指向按键
    int currentSelectBtn;                  //当前选中按钮

    QString currentEditType;        //当前焦点控件的类型
    QString currentStyle;           //当前输入法面板样式
    int currentFontSize;            //当前输入法面板字体大小
    void  insertValue(QString value);//插入值到当前焦点控件
    void  deleteValue();             //删除当前焦点控件的一个字符

    QWidget *pCurrentWidget;


    virtual void  mousePressEvent(QMouseEvent *e);
};




#define COL_SEL2 "QPushButton{background-color:rgba(100,100,100,150);border:2px groove gray;border-radius:10px;padding:2px 4px;}"
#define COL_NORMAL2 "QPushButton{background-color:rgba(220,220,220,150);border:2px groove gray;border-radius:10px;padding:2px 4px;}"


enum KEYBOARD
{
    KEYBOARD_Q,
    KEYBOARD_W,
    KEYBOARD_E,
    KEYBOARD_R,
    KEYBOARD_T,
    KEYBOARD_Y,
    KEYBOARD_U,
    KEYBOARD_I,
    KEYBOARD_O,
    KEYBOARD_P,
    KEYBOARD_A,
    KEYBOARD_S,
    KEYBOARD_D,
    KEYBOARD_F,
    KEYBOARD_G,
    KEYBOARD_H,
    KEYBOARD_J,
    KEYBOARD_K,
    KEYBOARD_L,
    KEYBOARD_UpDown,
    KEYBOARD_Z,
    KEYBOARD_X,
    KEYBOARD_C,
    KEYBOARD_V,
    KEYBOARD_B,
    KEYBOARD_N,
    KEYBOARD_M,
    KEYBOARD_Enter,
    KEYBOARD_NumSpecial,
    KEYBOARD_AA,
    KEYBOARD_OO,
    KEYBOARD_UU,
    KEYBOARD_BB,
    KEYBOARD_douhao,
    KEYBOARD_juhao,
    KEYBOARD_Back,
    KEYBOARD_lift,
    KEYBOARD_Space,
    KEYBOARD_right,
};


class KeyviaAccessInputWidget: public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaAccessInputWidget(QWidget *parent = 0);
    explicit KeyviaAccessInputWidget(QWidget *parent,int Type);
private:
    QPushButton *button[39];
    QLabel      *note;
    bool        buttonCaps;
    QComboBox   *typeCom;
    bool        buttonShift;
    bool        finishLoadThis;
    int currentSelectBtn;
    QObject *curretnobj;

    int thisType;
private slots:
    void selectItem();
    void selectItemEvent(int btn);
    void switchButtonCaps();
    void shiftButton();
    void resetButtonCaps();
    void inputText();
    void deleteText();
    void cursorR();
    void cursorL();
    void hideThis();
    void inputTextSpace();
    void receiveKeyEvent(input_event ev);
    void key_left();
    void key_right();
    void key_up();
    void key_down();
    void key_enter();
protected:
    bool eventFilter(QObject *obj, QEvent *event);
signals:
    void inputTextSignal(QString);
    void finishInputText();
};


#endif // FRMNUM_H
