#-------------------------------------------------
#
# Project created by QtCreator 2018-09-08T09:17:52
#
#-------------------------------------------------

unix {
#QMAKE_CXX= ccache $$QMAKE_CXX
#QMAKE_CXXFLAGS +=   -rdynamic -funwind-tables -ffunction-sections
#QMAKE_CXXFLAGS_RELEASE = $$QMAKE_CFLAGS_RELEASE_WITH_DEBUGINFO
}

#LIBS += lib/libprotocolandtranslation.so

QT       += core gui xml network dbus printsupport serialport xlsx

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
RC_ICONS = icon256.ico
TARGET = dcp3
TEMPLATE = app
TRANSLATIONS += lang_cn.ts
TRANSLATIONS += lang_zh-cn.ts
TRANSLATIONS += lang_de-de.ts
TRANSLATIONS += lang_nl-nl.ts
SOURCES +=\
    global/global.cpp \
    KeyviaWidgets/keyvianotebox.cpp \
    KeyviaWidgets/keyviapasswordinput.cpp \
    KeyviaWidgets/passwddialog.cpp \
    KeyviaWidgets/keyviabutton.cpp \
    communication/cfileupaanddownlthread.cpp \
    communication/receiveObject.cpp \
    communication/sendObject.cpp \
    keyviaframebase.cpp \
    menu/keyviamenu.cpp \
    KeyviaWidgets/keyviatimebase.cpp \
    input/frmnum.cpp \
    moduleObject/moduleobject.cpp \
    KeyviaWidgets/keyviatablewidget.cpp \
    KeyviaWidgets/keyvialabel.cpp \
    KeyviaWidgets/keyviaaboutwidget.cpp \
    KeyviaWidgets/keyviacommunicationwidget.cpp \
    KeyviaWidgets/keyviadevicestatuswidget.cpp \
    KeyviaWidgets/keyvialanguage2widget.cpp \
    KeyviaWidgets/keyviamainwiringwidget.cpp \
    KeyviaWidgets/keyviamenutestwidget.cpp \
    KeyviaWidgets/keyviapasswordwidget.cpp \
    KeyviaWidgets/keyviatableaiwidget.cpp \
    KeyviaWidgets/keyviatime3widget.cpp \
    KeyviaWidgets/keyviacombobox.cpp \
    KeyviaWidgets/keyviacombobox2.cpp\
    KeyviaWidgets/keyviatablewithfilterwidget.cpp \
    myipaddredit/myipaddredit.cpp \
    myipaddredit/myippartlineedit.cpp \
    mainwiring/mainwiriefram.cpp \
    mainwiring/mainwiringframwidget.cpp \
    settings/keyviasettingcopydialog.cpp \
    settings/keyviasettingcopyframe.cpp \
    settings/keyviasettingswitchframe.cpp \
    settings/saveform.cpp \
    settings/switchdialog.cpp \
    settings/switchkdialog.cpp \
    communication/qt_qextserialport/qextserialbase.cpp \
    communication/qt_qextserialport/qextserialport.cpp \
    KeyviaWidgets/keyviastaterswidget.cpp \
    KeyviaWidgets/keyviadi2widget.cpp \
    KeyviaWidgets/keyviameasurement2widget.cpp \
    KeyviaWidgets/keyviareports2widget.cpp \
    KeyviaWidgets/keyviasettings3widget.cpp \
    KeyviaWidgets/keyviaanalogoutput2widget.cpp \
    KeyviaWidgets/keyviaanaloginput2widget.cpp \
    KeyviaWidgets/keyviaconfigurationwidget.cpp \
    KeyviaWidgets/keyviatestwidget.cpp \
    mytestdialog.cpp \
    dbtrans/dbtrans.cpp \
    dbtrans/kTrans.cpp \
    dbtrans/Translator.cpp \
    mainwiring/mainwirieframwidget.cpp \
    password/keyviapassworddialog.cpp \
    password/keyviarestoredialog.cpp \
    mainwindow.cpp \
    unix_widgets/keyviakeytest.cpp \
    KeyviaWidgets/keyviadoublespinbox.cpp \
    KeyviaWidgets/keyviaspinbox.cpp \
    KeyviaWidgets/keyviatableview.cpp \
    xml/xml.cpp \
    KeyviaWidgets/keyvialineedit.cpp \
    main.cpp \
    KeyviaWidgets/keyviadisturbanceanalysiswidget.cpp \
    KeyviaWidgets/qcustomplot.cpp \
    KeyviaWidgets/KeyviaUpdataAndBackupWidget.cpp \
    KeyviaWidgets/KeyviaDisturbanceWidget.cpp \
    unix_widgets/keyviakernelcom.cpp \
    menu/keyviascreenshot.cpp \
    communication/qaesencryption.cpp \
    communication/qt_qextserialport/keyvianet.cpp



HEADERS  += \
    global/keyviacommontype.h \
    global/windowdefault.h \
    KeyviaWidgets/keyvianotebox.h \
    KeyviaWidgets/keyviapasswordinput.h \
    KeyviaWidgets/passwddialog.h \
    KeyviaWidgets/keyviabutton.h \
    communication/cfileupaanddownlthread.h \
    communication/receiveObject.h \
    communication/sendObject.h \
    keyviaframebase.h \
    menu/keyviamenu.h \
    KeyviaWidgets/keyviatimebase.h \
    input/frmnum.h \
    moduleObject/moduleobject.h \
    KeyviaWidgets/keyviatablewidget.h \
    KeyviaWidgets/keyvialabel.h \
    KeyviaWidgets/keyviaaboutwidget.h \
    KeyviaWidgets/keyviacommunicationwidget.h \
    KeyviaWidgets/keyviadevicestatuswidget.h \
    KeyviaWidgets/keyvialanguage2widget.h \
    KeyviaWidgets/keyviamainwiringwidget.h \
    KeyviaWidgets/keyviamenutestwidget.h \
    KeyviaWidgets/keyviapasswordwidget.h \
    KeyviaWidgets/keyviatableaiwidget.h \
    KeyviaWidgets/keyviatime3widget.h \
    KeyviaWidgets/keyviacombobox.h \
    KeyviaWidgets/keyviacombobox2.h \
    KeyviaWidgets/keyviatablewithfilterwidget.h \
    myipaddredit/myipaddredit.h \
    myipaddredit/myippartlineedit.h \
    mainwiring/mainwiriefram.h \
    mainwiring/mainwirieframwidget.h \
    mainwiring/mainwiringframwidget.h \
    xml/xml.h \
    settings/keyviasettingcopydialog.h \
    settings/keyviasettingcopyframe.h \
    settings/keyviasettingswitchframe.h \
    settings/saveform.h \
    settings/switchdialog.h \
    settings/switchkdialog.h \
    communication/qt_qextserialport/qextserialport.h \
    communication/qt_qextserialport/qextserialbase.h \
    KeyviaWidgets/keyviastaterswidget.h \
    KeyviaWidgets/keyviadi2widget.h \
    KeyviaWidgets/keyviameasurement2widget.h \
    KeyviaWidgets/keyviareports2widget.h \
    KeyviaWidgets/keyviasettings3widget.h \
    KeyviaWidgets/keyviaanalogoutput2widget.h \
    KeyviaWidgets/keyviaanaloginput2widget.h \
    KeyviaWidgets/keyviaconfigurationwidget.h \
    KeyviaWidgets/keyviatestwidget.h \
    mytestdialog.h \
    dbtrans/dbtrans.h \
    dbtrans/kTrans.h \
    dbtrans/Translator.h \
    password/keyviapassworddialog.h \
    password/keyviarestoredialog.h \
    mainwindow.h \
    unix_widgets/keyviakeytest.h \
    global/global.h \
    KeyviaWidgets/keyviadoublespinbox.h \
    KeyviaWidgets/keyviaspinbox.h \
    KeyviaWidgets/keyviatableview.h \
    KeyviaWidgets/keyvialineedit.h \
    KeyviaWidgets/keyviadisturbanceanalysiswidget.h \
    KeyviaWidgets/qcustomplot.h \
    KeyviaWidgets/KeyviaUpdataAndBackupWidget.h \
    KeyviaWidgets/KeyviaDisturbanceWidget.h \
    unix_widgets/keyviakernelcom.h \
    updatafilesh.h \
    upgradesh.h \
    menu/keyviascreenshot.h \
    communication/qaesencryption.h \
    communication/qt_qextserialport/keyvianet.h

FORMS    += mainwindow.ui \
    KeyviaWidgets/passwddialog.ui \
    keyviaframebase.ui \
    menu/keyviamenu.ui \
    input/frmnum.ui \
    mainwiring/mainwiringframwidget.ui \
    settings/keyviasettingcopydialog.ui \
    settings/saveform.ui \
    settings/switchdialog.ui \
    settings/switchkdialog.ui \
    mytestdialog.ui \
    password/keyviapassworddialog.ui \
    password/keyviarestoredialog.ui \
    unix_widgets/keyviakeytest.ui \
    KeyviaWidgets/updataandbackup.ui

win32 {
SOURCES += communication/qt_qextserialport/win_qextserialport.cpp
HEADERS +=communication/qt_qextserialport/win_qextserialport.h
}
unix {
LIBS+=-lutil
SOURCES +=communication/qt_qextserialport/posix_qextserialport.cpp
HEADERS +=communication/qt_qextserialport/posix_qextserialport.h
SOURCES +=unix_widgets/keyvialed.cpp
HEADERS +=unix_widgets/keyvialed.h
SOURCES +=unix_widgets/keyviakey.cpp  \
          communication/hmilog.cpp
HEADERS +=unix_widgets/keyviakey.h     \
          communication/hmilog.h
}

DISTFILES +=

RESOURCES += \
    icon.qrc
