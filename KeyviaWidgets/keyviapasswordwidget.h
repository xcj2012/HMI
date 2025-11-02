#ifndef KEYVIAPASSWORDWIDGET_H
#define KEYVIAPASSWORDWIDGET_H

#include <QWidget>
#include <QtWidgets>

#include <KeyviaWidgets/keyviacombobox.h>
#include "KeyviaWidgets/keyviacombobox.h"
#include "global/global.h"

#include "input/frmnum.h"
#define PASSWORD_MAX    9999
class KeyviaPasswordWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KeyviaPasswordWidget(QWidget *parent = 0);

    void  setupWidget();
    void  setuppassWordWidget();
    void  setupLoginWidget();
private:

    QTabWidget *passwordTabWidget;
    QWidget *passWordWidget ;
    QWidget *loginWidget;


    QVBoxLayout *passWordVLayout;

    QHBoxLayout *pTypeHBox ;
    QHBoxLayout *pOldHBox ;
    QHBoxLayout *pNewHBox ;
    QHBoxLayout *pConfirmHBox ;
    QHBoxLayout *pDynamicHBox ;
    QHBoxLayout *pPbtnHBox ;
    QHBoxLayout *pInfoHBox;

    QLabel *pTypeLabel;
    QComboBox *pTypeComboBox;

    QLabel *pOldLabel  ;
    KeyviaLineEdit *pOldLineEdit ;

    QLabel *pNewLabel ;
    KeyviaLineEdit *pNewLineEdit ;

    QLabel *pConfirmLabel  ;
    KeyviaLineEdit *pConfirmLineEdit ;


    QLabel *pDynamicCodeTextLabel  ;
    KeyviaLineEdit *pDynamicCodeLineEdit ;


    QPushButton *pBbtnSave ;
    QLabel *pInfoLabel;


    QLabel *pLoginInfoLabel;
    QComboBox *pUserCom;
    KeyviaLineEdit *pLoginPassWordLineEdit;
    QPushButton *pBbtnLogin ;
    QPushButton *pBbtnLogOut ;


    DWORD dwDynamicCode;
    WORD  wPassword;
    WORD wBaseArray[10] ;

    QLabel *plogOnNotLabel;

    KeyviaAccessInputWidget *keyBoardFull;
    QLineEdit *plogInUserNameLineEdit;
    QLineEdit *plogInPasswordLineEdit;
    QComboBox *typeCom;

public:
    bool modifyPassword(int UserClass, char * password);
    void  modifyPassword2(TUserClass userType, char * password);

    WORD getDynamicPassword(DWORD dwInput);
    WORD kCalCheckSum(const BYTE *pBuf,DWORD nLen);
signals:
    void  sendSetUsersPasswordMessage(TRXMessage);
public slots:
    void  pBtnSaveclicked();
    void  passwdclear();
    void  receiveMessage(TRXMessage );
private slots:
    void showPasswdLogin();
    void showPasswdLogOut();
    void switchToCustomInput();
    void ValidAuthenticationSlot();
    void saveCustomUserName();

};

#endif // KEYVIAPASSWORDWIDGET_H
