#ifndef KEYVIADISTURBANCEANALYSISWIDGET_H
#define KEYVIADISTURBANCEANALYSISWIDGET_H



#include <QWidget>
#include <QtWidgets>
#include "KeyviaWidgets/qcustomplot.h"
#include "KeyviaWidgets/keyvianotebox.h"

#define TIMEOUT 10

struct wavelogCfgFileAInformation{

    char An[6];
    char ch_id[64];
    char ph[2];
    char ccbm[64];
    char uu[32];
    double a;
    double b;
    char skew[64];

    int  min;
    int  max;
    char primary[32];
    char secondary[32];
    char PS[1];

};


struct wavelogDatFileAInformation{

    int    *n;
    int    *timestamp;
    double **A;
    char   **D;
    bool   bHasAData;
};

struct wavelogCfgFileDInformation{
    char Dn[6];
    char ch_id[64];
    char ph[2];
    char ccbm[64];
    bool y;
};
struct wavelogCfgFile{

    char station_name[64];
    char dev_id[64];
    char year[4];
    int  total_number;
    int  a_number;
    int  d_number;

    wavelogCfgFileAInformation *Ainformation;
    wavelogCfgFileDInformation *Dinformation;

    char If[32];
    char nrates[3];
    char samp[32];
    char endsamp[32];

    char startdate[10];
    char starttime[16];

    char triggerdate[10];
    char triggertime[16];

    char ft[6];
    char timemult[32];
};

class KeyviaDisturbanceAnalysis : public QWidget
{
    Q_OBJECT

public:
    explicit KeyviaDisturbanceAnalysis(QWidget *parent);

    void  initDisturbanceAnalysisPage(QString WavedatafileName);

    ~KeyviaDisturbanceAnalysis();

signals:
    void hideEnlargeNarrowSignal();
    void showEnlargeNarrowSignal();

    void datErr();
    void hidethis();
    void replot();
    void loadDatFromMpu();

    void stopTransimitFileSignal();
    void getWaveCfgFileFromMpuSignal();
public:
    QPushButton *returnToDistrubance;
    QPushButton *returnToComparison;
    QPushButton *details;
    wavelogDatFileAInformation *dataFile;
    bool         bstartTransmateDat;
    KeyviaNoteBox3 *ProcessBarWhenLoadingWavefile;
    QComboBox      *plot1Combox;
    QComboBox      *plot1ComboxA;
    QComboBox      *plot1ComboxB;
public slots:
    void refreshWaveData();
    void loadCfg();
    void loadDat();
    void showProcessBar();
    void hideProcessBar();
    void loadDatFromMpuSlot();

private:
    wavelogCfgFile cfgfile ;
    QMessageBox *message;


    QLabel         *channelname;
    QLabel         *wavedata;

    QCustomPlot    *plot1;


    QGroupBox *pplot1GBox;
    QGroupBox *detailsGBox;
    QLabel *startTime;
    QLabel *triggerdateTime;

    QLabel *Station_name;
    QLabel *Dev_type;
    QLabel *Year;
    QLabel *Total_count;
    QLabel *A_Count;
    QLabel *D_Count;
    QLabel *Primary;
    QLabel *Secondary;
    QLabel *PS;
    QLabel *Grid_Frequency;
    QLabel *Sampling_Frequency;

    int    groupLength;
    bool   bloadCFG;
    bool   bloadDAT;
    bool   brefreshALL;
    QPushButton *xEnlarge;
    QPushButton *xNarrow;
    QPushButton *yEnlarge;
    QPushButton *yNarrow;
    QPushButton *normalSize;
    bool  bisPlot1focus;
    bool  binitDat;
    QString fileName;
    double rangemax;
    double rangemin;

    QList<int> sortComboBoxList;


    int loadWaveDataTimeOutCount;




private slots:
    bool loadCfgFile(QString fileName);
    bool fixFiles(QString fileName);
    bool loadCfgAFile(char *Achar,wavelogCfgFileAInformation *Ainformation,int sizeAchar,int row);
    bool loadCfgDFile(char *Achar,wavelogCfgFileDInformation *Dinformation,int sizeDchar,int row);
    bool loadDatFile(QString fileName);
    void sortComboBoxShows();

    void setCommbox();
    void iniDatFile();
    void plotWaveSlot();

    void plotXEnlargeSlot();
    void plotYEnlargeSlot();
    void plotXNarrowSlot();
    void plotYNarrowSlot();

    void plotNormalSizeSlot();

    void hideEnlargeNarrowSlot();
    void showEnlargeNarrowSlot();

    void backToComparisonSlot();
    void showdetailsSlot();
    void replotAll();

    void analysisDatFile();

    void startTransmateDatSlot();
    void stopTransmateDatSlot();

    void closeThisPage();
    void loadDetails();

    void loadWaveDataTimeOutSlot();
    void refreshProcessBarTimeOut();




protected:
    bool eventFilter(QObject *obj, QEvent *event);


};





#endif // KEYVIADISTURBANCEANALYSISWIDGET_H
