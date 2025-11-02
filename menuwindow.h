#ifndef MenuWindow_H
#define MenuWindow_H

#include <QWidget>
#include "global/global.h"
#include "KeyviaWidgets/keyviabutton.h"

#include "keyviaframebase.h"

#if defined(Q_OS_LINUX)
#include "unix_widgets/keyviakey.h"
#endif
//#define SCREEN_BACK_COLOR_R 49
//#define SCREEN_BACK_COLOR_G 62
//#define SCREEN_BACK_COLOR_B 102

#define SCREEN_BACK_COLOR_R 98
#define SCREEN_BACK_COLOR_G 124
#define SCREEN_BACK_COLOR_B 204

#define TITLE_BACK_COLOR_R 128
#define TITLE_BACK_COLOR_G 128
#define TITLE_BACK_COLOR_B 255

#define TITLE_NAME_COLOR_R 200
#define TITLE_NAME_COLOR_G 0
#define TITLE_NAME_COLOR_B 0
#define TITLE_NAME_FT_SIZE 15

#define TITLE_TIME_COLOR_R 49
#define TITLE_TIME_COLOR_G 62
#define TITLE_TIME_COLOR_B 102
#define TITLE_TIME_FT_SIZE 12

#define BUTTON_NAME_COLOR QColor(255,255,255)
#define BUTTON_NAME_FT_SIZE 10

#define BUTTON_T_COLOR QColor(255,255,255)
#define BUTTON_T_FT_SIZE 13

struct btnDateStruce {
    KeyviaButton *pButton;
    QLabel *pLabel;
    QString Name;
    QString onImagePath;
    QString leaveImagePath;
    QString normalImagePath;
    QString connectSlot;
};
namespace Ui {
class MenuWindow;
}

class MenuWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MenuWindow(QWidget *parent = 0);
    ~MenuWindow();

    virtual void keyPressEvent(QKeyEvent *event);
private:
    //QList< struct btnDateStruce > btnsInfo;
    struct btnDateStruce btnsInfo[16];

    int currentSelectBtn;
public:
    void initItemDate();
    void initTemperture();

    void selectItemEvent(int select);



#if defined(Q_OS_LINUX)
public:
    QThread *keysThread;
    KeyviaKey *keys;
public slots:
    void receiveKeyEvent(input_event *ev);
#else

#endif



public slots:





    void showMeasurmentDialog();
    void showDIDialog();
    void showSettingsDialog();
    void showReportDialog();
    void showAIDialog();
    void showAODialog();
    void showConfigurationDialog();
    void showCommunicationDialog();
    void showTestsDialog();
    void showPasswordDialog();
    void showLanguageDialog();
    void showTimeDialog();
    void showRunningDialog();
    void showMainWiringDialog();
    void showUpdateDialog();
    void showAboutDialog();

    void selectItem();
    void showTemperature(QString text);
private:
    Ui::MenuWindow *ui;
};

#endif // MenuWindow_H
