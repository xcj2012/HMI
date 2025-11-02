#ifndef XML_H
#define XML_H

#include <QObject>
#include <iostream>
#include <QtXml/qdom.h>
#include <QtXml/QDomDocument>
#include <QString>
#include <QFile>
#include "global/global.h"

//#include "KeyviaCom/keyviacomwidget.h"

class KeyviaBtnStructDataClass;
class KeyviaConnectDataClass;
class KeyviaTableDataClass;
class KeyviaMenusWidgetDataClass;
class KeyviaScreenDataClass;
class KeyviaComWidgetDataClass;
class KeyviaMainWireFrameDataClass;
class KeyviaMainWireAIDataClass;
class KeyviaMainWireSwitchDataClass;
class KeyviaTableDataClass;
class KeyviaTableItemDataClass;
class KeyviaTableStringItemDataClass;
class KeyviaTableAIDataClass;
class KeyviaTableAIRowDataClass;
class KeyviaTableBIDataClass;
class KeyviaTableBIRowDataClass;
class KeyviaSettingsDataClass;
class KeyviaReportDataClass;

class KeyviaLanguagesDataClass;

class KeyviaAnalogInputDataClass;
class KeyviaAnalogOutputDataClass;
class KeyviaParmDataClass;
class KeyviaCommunityDataClass;

class KeyviaTestDataClass;
class KeyviaPasswordDataClass;
class KeyviaLanguageDataClass;
class KeyviaTimeDataClass;

class KeyviaDeviceStatusDataClass;
class KeyviaMainWireDataClass;
class KeyviaFileTranslateDataClass;
class KeyviaAboutDataClass;

class KeyviaTableComItemDataClass;
class KeyviaTableBtnItemDataClass;
class KeyviaTableLineEditItemDataClass;
class KeyviaTableLabelItemDataClass;
class KeyviaMenuItemDataClass;

//class KeyviaMainWireDataClass;
class xml : public QObject
{
    Q_OBJECT

public:
    explicit xml(QObject *parent = 0);
    QDomDocument doc;
public:
    //读取配置文件信息到数据结构中
    bool readWidgetCfg(const QString &xmlname,DataClassType type,PTR pdataclass);
    //bool readGlobalCfg(const QString &xmlname,class );

    bool readDomXmlFile(const QString &fileName);


    bool readWidgets(const QDomElement &element, KeyviaScreenDataClass *pdataclass);  //读取屏幕配置信息到KeyviaScreenDataClass中
    bool readWidgets(const QDomElement &element,KeyviaMenusWidgetDataClass *pdataclass);//读取导航界面配置信息
    bool readWidgets(const QDomElement &element,KeyviaComWidgetDataClass *pdataclass);//读取导航界面配置信息
    bool readWidgets(const QDomElement &element,KeyviaMainWireFrameDataClass *pdataclass);//读取主接线图配置信息
    //bool readWidgets(const QDomElement &element,KeyviaLanguagesDataClass *pdataclass);

    bool readGlobalData(const QDomElement &element,class KeyviaGlobalDataClass *pdataclass);
    bool readLanguagesList(const QDomElement &element,class KeyviaLanguagesDataClass *pdataclass);
    bool readHelpButtonList(const QDomElement &element,class KeyviaHelpButtonListDataClass *pdataclass);
    bool readHelpButtonsByLanguage(const QDomElement &element,KeyviaHelpButtonListDataClass *pdataclass);
    bool readScreenCfg(const QString &xmlname,class KeyviaScreenDataClass *pdataclass);

    bool writeKeyviaMainWireFrameDataClassXML(QString &fileName,int pdataclassptr);


private:
    bool readFrame(const QDomNode &Frame,struct KeyviaFrameStructData *framedata );
    bool readNameLable(const QDomNode &NameLable,struct KeyviaLableStructData *labledata);
    bool readTimeLable(const QDomNode &TimeLable,struct KeyviaLableStructData *labledata);


    bool readScreen(const QDomNode &screen,struct KeyviaScreenStructData *screendata);
    bool readTitle(const QDomNode &title,struct KeyviaTitleStructData * titledata);

    bool readComBtns(const QDomNode &btns , QList<KeyviaBtnStructDataClass *> *list);
    bool readComBtn(const QDomNode &btn, KeyviaBtnStructDataClass *btndata);

    bool readConnects(const QDomNode &connects , QList<KeyviaConnectDataClass *> *list);
    bool readConnect(const QDomNode &connect,KeyviaConnectDataClass *connectdata);

    bool readTableWidgets(const QDomNode &tables ,QList<KeyviaTableDataClass *> *list);
    bool readTableWidget(const QDomNode &table, KeyviaTableDataClass *tabledata);
    bool readTableRowsHight(const QDomNode &rows ,QList<int> *rowshight);
    bool readTableColumnsWidth(const QDomNode &column ,QList<int> *columnswidth);
    bool readTableHeadersText(const QDomNode &headers, QStringList *stringlist);

    bool readTableItems(const QDomNode &items, QList <KeyviaTableItemDataClass *> *list);
    bool readTableItem(const QDomNode &item, KeyviaTableItemDataClass *itemdata);
    bool readTableStringItem(const QDomNode &item, KeyviaTableStringItemDataClass * pstringitemdata );
    bool readTableComboBoxItem(const QDomNode &item, KeyviaTableComItemDataClass  * pcomboboxitemdata);
    bool readTableBtnItem(const QDomNode &item, KeyviaTableBtnItemDataClass * pbtnitemdata);
    bool readTableLineeditItem(const QDomNode &item, KeyviaTableLineEditItemDataClass *pedititemdata);
    bool readTableLabelItem(const QDomNode &item, KeyviaTableLabelItemDataClass * plabelitemdata );

    bool readTableAiWidgets(const QDomNode &tableais ,QList<KeyviaTableAIDataClass *> *list);
    bool readTableAiWidget(const QDomNode &tablaie, KeyviaTableAIDataClass *tableaidata);

    bool readTableAiRows(const QDomNode &items, QList <KeyviaTableAIRowDataClass *> *list);
    bool readTableAiRow(const QDomNode &item, KeyviaTableAIRowDataClass *itemdata);
    bool readTableAiColumnTypes(const QDomNode &types,QList<TableAIColumnType> *columntypeslist);

    bool readTableBiWidgets(const QDomNode &tableais ,QList<KeyviaTableBIDataClass *> *list);
    bool readTableBiWidget(const QDomNode &tablaie, KeyviaTableBIDataClass *tablebidata);

    bool readTableBiRows(const QDomNode &items, QList <KeyviaTableBIRowDataClass *> *list);
    bool readTableBiRow(const QDomNode &item, KeyviaTableBIRowDataClass *itemdata);
    bool readTableBiColumnTypes(const QDomNode &types,QList<TableBIColumnType> *columntypeslist);

    bool readSettingsWidgets(const QDomNode &settingss ,QList<KeyviaSettingsDataClass *> *list);
    bool readSettingsWidget(const QDomNode &settings, KeyviaSettingsDataClass *settingsdata);

    bool readReportsWidgets(const QDomNode &reports ,QList<KeyviaReportDataClass *> *list);
    bool readReportsWidget(const QDomNode &report, KeyviaReportDataClass *reportsdata);

    bool readAnalogInputsWidgets(const QDomNode &targets ,QList<KeyviaAnalogInputDataClass *> *list);
    bool readAnalogInputsWidget(const QDomNode &target, KeyviaAnalogInputDataClass *data);

    bool readAnalogOutputsWidgets(const QDomNode &targets ,QList<KeyviaAnalogOutputDataClass *> *list);
    bool readAnalogOutputsWidget(const QDomNode &target, KeyviaAnalogOutputDataClass *data);

    bool readParmsWidgets(const QDomNode &targets ,QList<KeyviaParmDataClass *> *list);
    bool readParmWidget(const QDomNode &target, KeyviaParmDataClass *data);

    bool readCommunityWidgets(const QDomNode &targets ,QList<KeyviaCommunityDataClass *> *list);
    bool readCommunityWidget(const QDomNode &target, KeyviaCommunityDataClass *data);

    bool readTestWidgets(const QDomNode &targets ,QList<KeyviaTestDataClass *> *list);
    bool readTestWidget(const QDomNode &target, KeyviaTestDataClass *data);

    bool readPasswordWidgets(const QDomNode &targets ,QList<KeyviaPasswordDataClass *> *list);
    bool readPasswordWidget(const QDomNode &target, KeyviaPasswordDataClass *data);

    bool readLanguageWidgets(const QDomNode &targets ,QList<KeyviaLanguageDataClass *> *list);
    bool readLanguageWidget(const QDomNode &target, KeyviaLanguageDataClass *data);

    bool readTimeWidgets(const QDomNode &targets ,QList<KeyviaTimeDataClass *> *list);
    bool readTimeWidget(const QDomNode &target, KeyviaTimeDataClass *data);

    bool readDeviceStatusWidgets(const QDomNode &targets ,QList<KeyviaDeviceStatusDataClass *> *list);
    bool readDeviceStatusWidget(const QDomNode &target, KeyviaDeviceStatusDataClass *data);

    bool readMainWireWidgets(const QDomNode &targets ,QList<KeyviaMainWireDataClass *> *list);
    bool readMainWireWidget(const QDomNode &target, KeyviaMainWireDataClass *data);

    bool readFileTranslateWidgets(const QDomNode &targets ,QList<KeyviaFileTranslateDataClass *> *list);
    bool readFileTranslateWidget(const QDomNode &target, KeyviaFileTranslateDataClass *data);

    bool readAboutWidgets(const QDomNode &targets ,QList<KeyviaAboutDataClass *> *list);
    bool readAboutWidget(const QDomNode &target, KeyviaAboutDataClass *data);

    bool readGraph(const QDomNode &target, KeyviaMainWireFrameDataClass *data);
    bool readMainWireSwitchs(const QDomNode &targets ,QList<KeyviaMainWireSwitchDataClass *> *list);

    bool readMainWireAIs(const QDomNode &targets ,QList<KeyviaMainWireAIDataClass *> *list);

    bool readLangList(const QDomNode &targets,QList<struct KeyviaLanguageStruct > *list);

    //读取导航链表
    bool readMenuItems(const QDomNode &menuitems,QList <KeyviaMenuItemDataClass *> *list);
    bool readMenuItem(const QDomNode &menuitem, KeyviaMenuItemDataClass *menuitemdata);
    bool checkDataclass(KeyviaMainWireFrameDataClass *pdataclass);
signals:

public slots:

public:

};

#endif // XML_H
