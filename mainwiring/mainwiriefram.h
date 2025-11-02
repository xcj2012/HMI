#ifndef MAINWIRIEFRAM_H
#define MAINWIRIEFRAM_H

#include <QWidget>
#include <QtWidgets>

#define MAXSHOWN 16
class KeyviaMainWireAIDataClass;
class KeyviaMainWireSwitchDataClass;
class MainWirieFram : public QWidget
{
    Q_OBJECT
public:
    explicit MainWirieFram(QWidget *parent = 0);
    QLabel  *backPic;
    QPushButton * pBtnLeft;
    QPushButton * pBtnRight;
    QPushButton * pBtnSave;
    QPushButton * pBtnDel;
    QPushButton * pBtnCancle;
    QHBoxLayout * pBtnsHLayout;
    QHBoxLayout * pBtnsHLayoutdetails;

    QLabel *info;
    int bmpHeight;
    int bmpWidth;
    float fixedx;
    float fixedy;
    float fScaleX;
    float fScaleY;
    QString strType[MAXSHOWN];
    QString strBIBO[MAXSHOWN];
    class KeyviaMainWireFrameDataClass *pdataclass;
    class KeyviaNoteBox2 *notebox;
    bool         bshowNoteBox;
    bool         bshowNoteBoxCancle;
private:
    QString       pBITypeInfoStr[MAXSHOWN];
    int           pTypeNumber[MAXSHOWN];
    QString       pStrNameStr;
    QPushButton  *pBtnBIBO[MAXSHOWN];
    QLabel       *pLabelAI[10];
    QPushButton  *pBtndetail;
    QPushButton  *pBtnBack;
    QLabel       *pBtnInfo[MAXSHOWN];
    bool         bshown[MAXSHOWN];
    bool         bshownDetails;

    bool         eventFilter(QObject *, QEvent *);
    class KeyviaTableView *reports;
    class KeyviaCenterModel *m_Model;
    int          currentOfPbtn;
    int          countOfPbtn;
    bool         bEnterBoxByTouchIneventFilter;

signals:

public slots:
    void  loadMainBmp(QString *bmpPath);
    void  showMainName(QString pStrName);
private slots:
    void  destroyedNote();
    void  showNoteBox();
    bool  loadAis(QList<KeyviaMainWireAIDataClass *> *ailist);
    bool  loadAi(KeyviaMainWireAIDataClass *ai,int i);
    void  loadItemImage(int type,int group,int number);

};

#endif // MAINWIRIEFRAM_H
