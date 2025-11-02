#ifndef KEYVIAFILETRANSLATE2WIDGET_H
#define KEYVIAFILETRANSLATE2WIDGET_H

#include <QWidget>
#include <QtWidgets>
#include "KeyviaWidgets/keyviatablewidget.h"
#include "KeyviaWidgets/keyvialabel.h"
#include "global/global.h"
#include "KeyviaWidgets/keyviadoublespinbox.h"
class KeyviaFileTranslate2Widget : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaFileTranslate2Widget(QWidget *parent = 0);

    QLabel *pdownloadText;
    QGroupBox *downloadGroupBox;
    QTabWidget *pdownloadTab;
    KeyviaTableWidget *pwaveTable;
    KeyviaTableWidget *pparaTable;
    QPushButton *pBtnDownLoad;
    QPushButton *pBtnRefreshDownLoad;

    QTabWidget *puploadTab;
    QGroupBox *uploadGroupBox;
    QLabel *puploadText;
    KeyviaTableWidget *pMPUTable;
    KeyviaTableWidget *pHMITable;
    KeyviaTableWidget *pUSB2HMITable;
    QPushButton *pBtnUpLoad;
    QPushButton *pBtnRefreshUpLoad;

    KeyviaTableWidget *MPU2usbTable;
    KeyviaTableWidget *usb2MPUTable;
    KeyviaTableWidget *usb2HMITable;

private:
    QProgressBar *m_pChildProcessBar;
    QProgressBar *m_pParentProcessBar;
    int           m_updatatimer;
    QString       localPath;
    QString       backupPath;
    int           progressbarcount;
    int           updatabarccount;
    int           progressbarcurrent;
    int           Compresslength;
    int           UpdataTreelength;

    QTabWidget    *UpdataAndBackup;
    QWidget       *MPUUpdataWidget;
    QWidget       *HMIUpdataWidget;
    QWidget       *BackUpWidget;
    QVBoxLayout   *MPUUpdataLayout;
    QVBoxLayout   *HMIUpdataLayout;
    QVBoxLayout   *BackupLayout;
    QImage        ImageUSBdown;
    QImage        ImageUSBup;
    QPixmap       PixmapImageUSBdown;
    QPixmap       PixmapImageUSBup;
    QPushButton  *pBtnUSBstatus;

    int         ptrLineEditBackUpNameEditor;

    QLabel       *MPUUpdataName;
    QLabel       *HMIUpdataName;

    KeyviaTableView   *BackUpFileListGroupTableWidget;
    KeyviaCenterModel *BackUpFileListModel;

    KeyviaTableView   *MPUFileListGroupTableWidget;
    KeyviaCenterModel *MPUFileListModel;

    KeyviaTableView   *HMIFileListGroupTableWidget;
    KeyviaCenterModel *HMIFileListModel;

signals:
    void  sendUPDTBCUPMessage(TRXMessage);
    void  UsbUp();
    void  UsbDown();

private:
    void  setupWidget();
    void  creatWidget();
    void  mytest();
    bool  checkHMIUpgradeFiles();
    bool  updataHMIFiles();
    int   FindFile(const QString& filePath);
    int   syncFile(const QString& filePath);
    bool  releaseUpdatatreecomefromMPU();
    bool  getIncrementalFileList();
    bool  bHaveDCP3File;
    void  initLoadImage();

    void  initBackupWidget();
    void  initMPUUpdataWidget();
    void  initHMIUpdataWidget();

public:
    void  addData2Table(KeyviaTableWidget *widget,QString name);
    void  addWave(QString &filename);
    void  addPara(QString &filename);
public slots:
    void receiveKeyEvent(input_event ev);
private slots:
    void sendOnykeyBackupMessage();
    void sendSaveWaveLogToUSBMessage();
    void setProgressBar();
    bool processCompressFile();

    bool creatLocalCheckFile();
    void setUsbUp();
    void setUsbDown();

    void  selectMPUUpdataFileType(QString types);
    void  selectMPUUpdataFileList(QModelIndex s,QModelIndex s2);
    void  selectHMIUpdataFileList(QModelIndex s,QModelIndex s2);
    void  selectBackupFileList(QModelIndex s,QModelIndex s2);

public slots:

protected:
    bool eventFilter(QObject *obj, QEvent *event);
    virtual void keyReleaseEvent(QKeyEvent *event);


};

#endif // KEYVIAFILETRANSLATE2WIDGET_H
