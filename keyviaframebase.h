#ifndef KEYVIAFRAMEBASE_H
#define KEYVIAFRAMEBASE_H

#include <QDialog>
//#include "global/global.h"
#ifdef Q_OS_LINUX
   #include "unix_widgets/keyviakey.h"
#endif
//#endif
#include "KeyviaWidgets/keyviameasurementwidget.h"
#include "KeyviaWidgets/keyviameasurement2widget.h"
#include "KeyviaWidgets/keyviadiwidget.h"
#include "KeyviaWidgets/keyviadi2widget.h"
#include "KeyviaWidgets/keyviasettingswidget.h"
#include "KeyviaWidgets/keyviasettings2widget.h"
#include "KeyviaWidgets/keyviasettings3widget.h"
//#include "KeyviaWidgets/keyviareportswidget.h"
#include "KeyviaWidgets/keyviareports2widget.h"

//#include "KeyviaWidgets/keyviaanaloginputwidget.h"
#include "KeyviaWidgets/keyviaanaloginput2widget.h"
#include "KeyviaWidgets/keyviaanalogoutputwidget.h"
#include "KeyviaWidgets/keyviaanalogoutput2widget.h"
//#include "KeyviaWidgets/keyviaparamwidget.h"
#include "KeyviaWidgets/keyviaconfigurationwidget.h"
#include "KeyviaWidgets/keyviacommunicationwidget.h"


#include "KeyviaWidgets/keyviamenutestwidget.h"
#include "KeyviaWidgets/keyviatestwidget.h"
#include "KeyviaWidgets/keyviapasswordwidget.h"
#include "KeyviaWidgets/keyvialanguage2widget.h"
#include "KeyviaWidgets/keyviatime3widget.h"

#include "KeyviaWidgets/keyviadevicestatuswidget.h"
#include "KeyviaWidgets/keyviastaterswidget.h"
#include "KeyviaWidgets/keyviamainwiringwidget.h"
#include "KeyviaWidgets/KeyviaUpdataAndBackupWidget.h"
#include "KeyviaWidgets/keyviaaboutwidget.h"
#include "KeyviaWidgets/KeyviaDisturbanceWidget.h"
#include "KeyviaWidgets/keyviasecondpagewidget.h"

class KeyviaMeasurementWidget;
//class KeyviaMeasurement2Widget;
class KeyviaDIWidget;
class KeyviaSettingsWidget;
//class KeyviaReportsWidget;
//class KeyviaAnalogInputWidget;
class KeyviaAnalogOutputWidget;
class KeyviaMenuTestWidget;
class KeyviaPasswordWidget;
class KeyviaLanguage2Widget;
class KeyviaTime3Widget;
class KeyviaDeviceStatusWidget;
class KeyviaStatersWidget;
class KeyviaMainWiringWidget;
class KeyviaUpdataAndBackupWidget;
class KeyviaAboutWidget;
//class KeyviaParamWidget;
class KeyviaCommunicationWidget;
namespace Ui {
class KeyviaFrameBase;
}


class KeyviaFrameBase : public QDialog
{
    Q_OBJECT
public:
    explicit KeyviaFrameBase(QWidget *parent = 0);
    ~KeyviaFrameBase();
    bool bFrameBackEnableForNoChild;
    bool bFrameBackEnable;
    bool bReportEventHide;
    bool bSkipKeyboardPress;
    bool bFinishLoadWidget;
    bool disableReleaseReturenKey;
private:
    //virtual bool event(QEvent *e);
public:
    void  initMeasurement();
    void  initDI();
    void  initSettings();
    void  initReport();
    void  initAI();
    void  initAO();
    void  initConfiguration();
    void  initCommunication();
    void  initTests();
    void  initPassword();
    void  initLanguage();
    void  initTime();
    void  initRunning();
    void  initStaters();
    void  initMainWiring();
    void  initUpdate();
    void  initUpdateFromPC();
    void  initAbout();
    void  initHelp();
    void  initMimic();
signals:
    void  refreshLcdLightOffTime();
    void  enableReturnKeyDone();
    void  disableReturnKeyDone();
    void  closereport();
    void  sendSignalToTestPlotDotSignal();
    void  closeKeyviaFrameBaseSignal();
public slots:
    void  setTitleTime(QString time);
    void  receiveKeyEvent(input_event ev);
    void  closeMyWindow();
    void  closeMyNoSoftKeysWindow();
    void  enableReturnKey();
    void  disableReturnKey();
    void  showreportnow();
    void hideKeyviaFrameBase();
    void showKeyviaFrameBase();
    void refreshLanguageText();
private slots:
    void  closewidget();
    void  setFinshLoadWidgetFroce();
private:
    Ui::KeyviaFrameBase *ui;
protected:
    bool eventFilter(QObject *obj, QEvent *event);
};

#endif // KEYVIAFRAMEBASE_H
