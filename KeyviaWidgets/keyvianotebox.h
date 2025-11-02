#ifndef KEYVIANOTEBOX_H
#define KEYVIANOTEBOX_H

#include <QFrame>
#include <QtWidgets>
class KeyviaNoteBox : public QFrame
{
    Q_OBJECT
public:
    explicit KeyviaNoteBox(QWidget *parent = 0);

    QLabel *text;
    QPushButton *pBtnSave;
    QPushButton *pBtnCancle;
    QProgressBar *m_pProcessBar;
    QLabel       *m_pProcessBarLabel;
    QLabel       *m_pProcessBarLabelPre;
protected:
    bool eventFilter(QObject *obj, QEvent *event);
signals:
    void  dialogClosed();
public slots:
    void  setText(QString str);
    void  on_pBtnSave_clicked();
    void  on_pBtnCancle_clicked();
    void  setProcessBarShow(bool show);
    void  setProcessBarRange(int range);
    void  setProcessBarValue(int value);
    void  setProcessBarName(QString);
    void  setProcessBarPreName(QString);
    void  setProcessBarBtnshow(bool show);
    void  setProcessBarCloseBtnshow(bool show);
};













class KeyviaNoteBox2 : public QFrame
{
    Q_OBJECT
public:
    explicit KeyviaNoteBox2(QWidget *parent = 0);
    ~KeyviaNoteBox2();
    QLabel *text;
    QPushButton *pBtnSave;
    QPushButton *pBtnCancle;

signals:
    void  dialogClosed();
    void  closethis();
public slots:
    void  setText(QString str);
    void  on_pBtnSave_clicked();
    void  on_pBtnCancle_clicked();
    void  initImages(QString cfgname,int type);
    void  writeXML(QString cfgname);
private:
    int   checkGroupImage(int group,int type);
    void  loadItemImage(int group,int type,int max);
    bool  checkDataclass();
    QComboBox *pComBoxName;
    QComboBox *pComBoxOn;
    QComboBox *pComBoxOff;
    QComboBox *pComBoxErr;
    class KeyviaMainWireFrameDataClass *pdataclass;
    QString   cfgnameStr;
    int       typeIner;
    QLabel *pLabelBI;
    class KeyviaSpinBox *pLineEditBIOFF;
    class KeyviaSpinBox *pLineEditBOClose;
    class KeyviaSpinBox *pLineEditBOOpen;
    int typetemp;

public:
    class KeyviaSpinBox *pLineEditBION;

private slots:
    void   savePtnClick();
    void   ComBoxNameIndexChanged();
};













class KeyviaNoteBox3 : public QFrame
{
    Q_OBJECT
public:
    explicit KeyviaNoteBox3(QWidget *parent = 0);

    QLabel *text;
    QPushButton *pBtnSave;
    QPushButton *pBtnCancle;
    QProgressBar *m_pProcessBar;
    QLabel       *m_pProcessBarLabel;
    QLabel       *m_pProcessBarLabelPre;
signals:
    void  dialogClosed();
public slots:
    void  setText(QString str);
    void  on_pBtnSave_clicked();
    void  on_pBtnCancle_clicked();
    void  setProcessBarShow(bool show);
    void  setProcessBarRange(int range);
    void  setProcessBarValue(int value);
    void  setProcessBarName(QString);
    void  setProcessBarBtnshow(bool show);
};











class KeyviaNoteBox4 : public QFrame
{
    Q_OBJECT
public:
    explicit KeyviaNoteBox4(QString showstr,QWidget *parent = 0);

    QLabel *text;
    QPushButton *pBtnOK;
    QPushButton *pBtnClick;

signals:
    void  dialogClosed();
    void  pBtnPressedSignal(QString);
public slots:
    void  setText(QString str);
    void  on_pBtnSave_clicked();
    void  on_pBtnClick_clicked();
};

#endif // KEYVIANOTEBOX_H
