#ifndef KEYVIALANGUAGE2WIDGET_H
#define KEYVIALANGUAGE2WIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "global/global.h"

class ModelCenter;
class KeyviaLanguage2Widget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaLanguage2Widget(QWidget *parent = 0);

    QTableView *languageTable;
    ModelCenter *m_Model;

    QPushButton *pBbtnSave;

    int RowLanguageTable ;
    int ColumnLanguageTable;
    int currentRowLanguage;
    ~KeyviaLanguage2Widget();
protected:
    bool eventFilter(QObject *obj, QEvent *event);
public:
    void  setupWidget();
    void  selectLanguageUseRow(int row);
signals:
    void  signal_saveTabLanguage();
    void  signal_saveLanguage();

public slots:
    void  setupDataWidget();
    void  setupData2Widget();
    void  onPbtnSaveClicked();
    void  on_pBtnProgramRestartHMI_clicked();
private:
     bool  bFocusInTableEnd;
     bool  bFocusInTable;
     int   maxOfTable;
     QProgressBar *m_pProcessBar;
     QMessageBox *messagea ;


};

#endif // KEYVIALANGUAGE2WIDGET_H
