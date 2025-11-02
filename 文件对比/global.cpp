#include "global.h"

QString     strCurrentModuleName;  //当前模块名称
QString     strCurrentDeviceName;   //当前设备名称
QString           strCurrentDeviceType;//当前设备类型
QString           strCurrentModuleType;
QString           strOnline_ModuleType;
QByteArray  Fun_author;
int Function_ver = CHINA_SPI;
QTimeZone localPosition;
TNetCfg DeviceCfg;
int           iCurrentModuleType;
int MainOS_Flag = 0;
int                     TimeZone_I;
int                     DownAndUpLength;
int Little_Flag =0;

volatile  bool    isConnectedToService;       //是否连接到服务器
volatile  int     currentModuleLibrary;

volatile TCommunicationType    communicationType;

//uplaod or downlaod file data buffer and message
TFileTransmitMessage g_fileTransmitMessage;
BYTE  uploadFileData[0xFFFFFF];
BYTE  DownloadFileData[0xFFFFFF];
QString g_FilePath;
bool g_online;
//User class
TUserClass  currentUserType;
char  admintUserPassword[9];
char  advancedUserPassword[9];
char  normalUserPassword[9];
UserPassword Online_Pwd;
//Current language id
QString currentLanguage;
int iLanguageID =0;
//DB Translator
CDBTranslator g_dbTranslator;
BYTE dbTransatorBuf[0xFFFFFF];

//Translator
QTranslator *g_appTranslator;
QString LOCLALOAD_PATH;
QString Upload_FilePath;
QString Upload_DirPath;
QString OneKey_BackUpPath;
QString OneKey_RestorePath;
QString Upload_HMIPath;
QString Upload_MimicPath;
QString Upload_MPUPath;
QString Upload_IECPath;
QString Upload_CIDPath;
BYTE CheckBuf[0xFFFFFF];
int n_dec =0;
float Max_value=0;
float Min_Value=0;
//注册消息传递类
int TRxGZ = qRegisterMetaType<TRXMessage>("TRXMessage");
int transimitGZ = qRegisterMetaType<TFileTransmitMessage>("TFileTransmitMessage");
int wordGZ = qRegisterMetaType<WORD>("WORD");
char * GBKToUTF8(const std::string& strGBK)
{
    WCHAR * str1;

    int n = MultiByteToWideChar(936  , 0, strGBK.c_str(), -1, NULL, 0);
    str1 = new WCHAR[n];
    MultiByteToWideChar(936  , 0, strGBK.c_str(), -1, str1, n);
    n = WideCharToMultiByte(CP_UTF8, 0, str1, -1, NULL, 0, NULL, NULL);
    char * str2 = new char[n];
    WideCharToMultiByte(CP_UTF8, 0, str1, -1, str2, n, NULL, NULL);
    return str2;
}


bool deleteDir(const QString dirName)
{
    QDir directory(dirName);

    if (!directory.exists())
    {
        return true;
    }

    QStringList files = directory.entryList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden);


    QList<QString>::iterator f = files.begin();

    bool error = false;

    for (; f != files.end(); ++f)
    {
        QString filePath = QDir::toNativeSeparators(directory.path() + '/' + (*f));
        QFileInfo fi(filePath);
        if (fi.isFile() || fi.isSymLink())
        {
            QFile::setPermissions(filePath, QFile::WriteOwner);
            if (!QFile::remove(filePath))
            {
                error = true;
            }
        }
        else if (fi.isDir())
        {
            if (!deleteDir(filePath))
            {
                error = true;
            }
        }
    }

    if(!directory.rmdir(QDir::toNativeSeparators(directory.path())))
    {
        error = true;
    }

    return !error;

}

//密码加密算法
/*密码共8个字节
  每个字节的相同位置bit组成一个字节(顺序为从低到高)
  例如 密码为 12345678
    0 0011 0000
    1 0011 0001
    2 0011 0010
    3 0011 0011
    4 0011 0100
    5 0011 0101
    6 0011 0110
    7 0011 0111

    密文为
    1010 1010
    0110 0110
    0001 1110
    1111 1111
    1111 1111
    0000 0000
    0000 0000
*/
void encodePassword(char *password, char *code, int size)
{
    memset(code, 0, size);
    for(int i = 0; i < size; i++)
    {
        for(int j = 0; j < 8; j++)
        {
            code[i] |= (((password[j]>>i)&0x01) << j);
        }
    }
    code[8] = '\0';
}

//密码解密算法
void decodingPassword(char *code, char *password, int size)
{
    memset(password, 0, size);
    for(int i = 0; i < size; i++)
    {
        for(int j = 0; j < 8; j++)
        {
            password[j] |= (((code[i]>>j)&0x01) << i);
        }
    }
}

/**************************************************************
 函数名称:LPC校验
 输入:
        origianlValue    :陪码(0或0xFF)
        data         :要校验的数据的起始地址
        dataSize     :要校验的数据的个数
输出:LPC校验结果
功能: 标准LPC校验算法
**************************************************************/

quint8 LPC(quint8* data, quint16 dataSize, quint8 origianlValue)
{
    register quint32 i;
    register quint8 result = origianlValue;

    for(i = 0; i < dataSize; i++)
        result ^= data[i];

    return result;
}

// CRC校验
WORD CheckSum(BYTE* pData, DWORD length)
{
    WORD wResult = 0x55AA;

    if(pData == NULL)
        return 0;
    for(DWORD i = 0; i< length; i++)
        wResult += pData[i];

    return ~wResult;
}


//提示框
int NoteBox(QString title, QString context, QMessageBox::Icon icon, QMessageBox::StandardButtons buttons)
{
    return QMessageBox::critical(NULL, title, context, buttons);
}


//QByteArray 转int（） 直接转化
int bytesToInt(QByteArray bytes)
{
    int addr;

    addr= bytes[0] & 0x000000FF;
    addr |= ((bytes[1] << 8) & 0x0000FF00);
    addr |= ((bytes[2] << 16) & 0x00FF0000);
    addr |= ((bytes[3] << 24) & 0xFF000000);

    return addr;
}

//int转QByteArray
QByteArray  intToByte(int number)
{
    QByteArray abyte0;
    abyte0.resize(4);
    abyte0[0] = (uchar)  (0x000000ff & number);
    abyte0[1] = (uchar) ((0x0000ff00 & number) >> 8);
    abyte0[2] = (uchar) ((0x00ff0000 & number) >> 16);
    abyte0[3] = (uchar) ((0xff000000 & number) >> 24);
    return abyte0;
}

//float转QByteArray
QByteArray  floatToByte(float value)
{
    DWORD dwTemp;
    dwTemp =*(DWORD*)&value;
    return dwordToByte(dwTemp);
}

//DWORD转QByteArray
QByteArray  dwordToByte(DWORD value)
{
    QByteArray abyte0;
    abyte0.resize(4);
    abyte0[0] = (uchar)  (0x000000ff & value);
    abyte0[1] = (uchar) ((0x0000ff00 & value) >> 8);
    abyte0[2] = (uchar) ((0x00ff0000 & value) >> 16);
    abyte0[3] = (uchar) ((0xff000000 & value) >> 24);
    return abyte0;
}

DWORD  wordToDword(WORD LOValue, WORD HIValue)
{
    DWORD result;
    DWORD dwLO, dwHI;
    dwLO = ((DWORD)LOValue)&0x0000FFFF;
    dwHI = (((DWORD)HIValue)<<16)&0xFFFF0000;
    result = dwHI|dwLO;
    return result;
}

//long to BYTE
QByteArray  longToByte(long value)
{
    QByteArray abyte0;
    abyte0.resize(4);
    abyte0[0] = (char)  (0x000000ff & value);
    abyte0[1] = (char) ((0x0000ff00 & value) >> 8);
    abyte0[2] = (char) ((0x00ff0000 & value) >> 16);
    abyte0[3] = (char) ((0xff000000 & value) >> 24);
    return abyte0;
}

QByteArray  wordToByte(WORD value)
{
    QByteArray abyte0;
    abyte0.resize(2);
    abyte0[0] = (uchar)  (0x00ff & value);
    abyte0[1] = (uchar) ((0xff00 & value) >> 8);
    return abyte0;
}

//DWORD ReversDWord(DWORD dwSource, bool bIsRevers)
//{
//    if (!bIsRevers)
//        return dwSource;

//    DWORD by1,by2,by3,by4;
//    DWORD dw;
//            if(Little_Flag==1)
//            {
//                by4 = ((0xFF000000&dwSource)>>24)&0x000000FF;
//                by3 = ((0x00FF0000&dwSource)>>8)&0x0000FF00;
//                by2 = ((0x0000FF00&dwSource)<<8)&0x00FF0000;
//                by1 = ((0x000000FF&dwSource)<<24)&0xFF000000;
//                dw = by1|by2|by3|by4;
//            }else
//            {
//                by1 = ((0xFF000000&dwSource)>>24)&0x000000FF;
//                by2 = ((0x00FF0000&dwSource)>>8)&0x0000FF00;
//                by3 = ((0x0000FF00&dwSource)<<8)&0x00FF0000;
//                by4 = ((0x000000FF&dwSource)<<24)&0xFF000000;
//                dw = by4|by3|by2|by1;
//            }
////    by1 = ((0xFF000000&dwSource)>>24)&0x000000FF;
////    by2 = ((0x00FF0000&dwSource)>>8)&0x0000FF00;
////    by3 = ((0x0000FF00&dwSource)<<8)&0x00FF0000;
////    by4 = ((0x000000FF&dwSource)<<24)&0xFF000000;
////    dw = by4|by3|by2|by1;
//    //dw = by4|by3|by2|by1;

//    return dw;
//}


float _ConvertFloat(float fIn)
{
    BYTE	*pTemp,byTemp;

    pTemp = (BYTE *)&fIn;

    byTemp = pTemp[0];
    pTemp[0] = pTemp[3];
    pTemp[3] = byTemp;

    byTemp = pTemp[1];
    pTemp[1] = pTemp[2];
    pTemp[2] = byTemp;

    return *(float *)pTemp;
}
DWORD _ConvertDword(DWORD fIn)
{
    BYTE	*pTemp,byTemp;

    pTemp = (BYTE *)&fIn;

    byTemp = pTemp[0];
    pTemp[0] = pTemp[3];
    pTemp[3] = byTemp;

    byTemp = pTemp[1];
    pTemp[1] = pTemp[2];
    pTemp[2] = byTemp;

    return *(DWORD *)pTemp;
}
WORD _ConvertWord(WORD fIn)
{
    BYTE	*pTemp,byTemp;

    pTemp = (BYTE *)&fIn;

    byTemp = pTemp[0];
    pTemp[0] = pTemp[1];
    pTemp[1] = byTemp;
    return *(WORD *)pTemp;
}
//获得时间字符串  根据数据
QString GetTimeStringFormData(char *data, int size)
{
    quint64  allTime = 0;
    QDateTime  dataTime;
    QString timeString;
    int msec;

    WORD highTime = MAKEWORD(data[4], data[5]);
    DWORD lowTime = MAKEDWORD(MAKEWORD(data[0], data[1]), MAKEWORD(data[2], data[3]));

    allTime = highTime;
    allTime <<= 32;
    allTime += lowTime;

    if(allTime == 0)
    {
        timeString.arg("2000/1/1 00:00:00");
        return timeString;
    }

    allTime -=  8*3600*1000;     //与格林时间相差8小时

    dataTime.setMSecsSinceEpoch(allTime);
    timeString =  dataTime.toString("yyyy/MM/dd hh:mm:ss:");
    msec = dataTime.time().msec();
    timeString += QString::number(msec, 10);

    return timeString;
}

//判读该版本是否为KF65系列
bool  isKF65Device(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(4);

    if (shortName == "KF65")
        return true;
    else
        return false;
}

//判读该版本是否为KF13系列
bool  isKF13Device(QString name)
{
    if(name.isEmpty())
        return false;
    if(name.contains("DCP",Qt::CaseInsensitive)||name.contains("KF13",Qt::CaseInsensitive))
        return true;
}

//判读该版本是否为KF1300
bool  isKF1300Device(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(6);

    if (shortName == "KF1300")
        return true;
    else
        return false;
}
bool  isKF1305ADevice(QString name)
{
    if(name.isEmpty())
        return false;
    if(name.startsWith("DCP3L",Qt::CaseInsensitive)||name.startsWith("KF1305",Qt::CaseInsensitive))
        return true;
    return false;
}
//判读该版本是否为KF6571
bool  isKF6571Device(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(6);

    if (shortName == "KF6571")
        return true;
    else
        return false;
}

//判读该版本是否为KF1305
bool  isKF1305Device(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(6);

    if (shortName == "KF1305")
        return true;
    else
        return false;
}
bool  isKF6500SDevice(QString name)
{
    if(name.isEmpty())
        return false;

    QString shortName = name.left(6);

    if (shortName == "KF6500S")
        return true;
    else
        return false;
}
void    sleep(int sec)
{
    QTime t;
    t.start();
    while(t.elapsed()<sec)
        QCoreApplication::processEvents();
}
WORD CheckSum333(char* pData, DWORD length)
{
    WORD wResult = 0x55AA;
    unsigned char cc;

    if(pData == NULL)
        return 0;
    for(DWORD i = 0; i< length; i++)
    {
        cc = pData[i];
        wResult += cc;
    }
    return ~wResult;
}
int CheckFileCRC(QString filename)
{
    char *temp =new char[0xFFFFFF];
    QFile file(filename);

    if(!file.open(QIODevice::ReadOnly))
    {
        NoteBox("Error", QObject::tr("Open %1 file failed").arg(filename));
        return 1;
    }
    file.read(temp,file.size()-2);
    WORD Crc =CheckSum333(temp,file.size()-2);
    WORD o_Crc ;
    char ch_L,ch_H;
    file.read(&ch_L,sizeof(char));
    file.read(&ch_H,sizeof(char));
    o_Crc= MAKEWORD(ch_L,ch_H);
    file.close();
    if(Crc==o_Crc)
        return 2;
    else
        return 3;
}
void ReadFileIni()
{
    QString path =QDir::currentPath();
    path+="/config/Dir.ini";
    QSettings *configIniRead = new QSettings(path, QSettings::IniFormat);
    Upload_FilePath =configIniRead->value("Path/Singal").toString();
    Upload_DirPath=configIniRead->value("Path/Multifile").toString();
    OneKey_BackUpPath=configIniRead->value("Path/Backup").toString();
    OneKey_RestorePath=configIniRead->value("Path/Restore").toString();
    Upload_HMIPath=configIniRead->value("Path/HMI").toString();
    Upload_MimicPath=configIniRead->value("Path/Mimic").toString();
    Upload_MPUPath=configIniRead->value("Path/MPU").toString();
    Upload_IECPath=configIniRead->value("Path/IEC").toString();
    Upload_CIDPath=configIniRead->value("Path/CID").toString();
}

void WriteFileIni()
{
    QString path =QDir::currentPath();
    path+="/config/Dir.ini";
    QSettings *configIniRead = new QSettings(path, QSettings::IniFormat);
    configIniRead->setValue("Path/Singal",Upload_FilePath);
    configIniRead->setValue("Path/Multifile",Upload_DirPath);
    configIniRead->setValue("Path/Backup",OneKey_BackUpPath);
    configIniRead->setValue("Path/Restore",OneKey_RestorePath);
    configIniRead->setValue("Path/HMI",Upload_HMIPath);
    configIniRead->setValue("Path/Mimic",Upload_MimicPath);
    configIniRead->setValue("Path/MPU",Upload_MPUPath);
    configIniRead->setValue("Path/IEC",Upload_IECPath);
    configIniRead->setValue("Path/CID",Upload_CIDPath);
}
/****************************************************/
/*					校验函数		             	*/
/****************************************************/
static const WORD s_Crc16Table[256] =
{
    0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
    0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
    0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6,
    0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de,
    0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485,
    0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d,
    0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4,
    0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc,
    0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823,
    0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b,
    0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12,
    0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a,
    0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41,
    0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49,
    0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70,
    0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78,
    0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f,
    0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067,
    0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e,
    0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256,
    0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d,
    0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
    0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c,
    0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634,
    0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab,
    0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3,
    0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a,
    0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92,
    0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9,
    0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1,
    0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8,
    0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0
};

/* 计算整个缓冲区校验码,16位 */
DWORD helpCalcCRC16(const void* pBuf, DWORD dwLen, bool bWrite)
{
    WORD wCRC = 0;
    DWORD i = 0;
    BYTE* pData = (BYTE*)pBuf;
    //@	WORD* pwData = NULL;

    /* 计算校验码 */
    for (i = 0; i < dwLen; i++, pData++)
    {
        wCRC = (WORD)(s_Crc16Table[(wCRC >> 8) & 255] ^ (wCRC << 8) ^ *pData);
    }
    wCRC = (WORD)(s_Crc16Table[(wCRC >> 8) & 255] ^ (wCRC << 8) ^ 0);
    wCRC = (WORD)(s_Crc16Table[(wCRC >> 8) & 255] ^ (wCRC << 8) ^ 0);

    /* 回写校验码 */
    if (bWrite)
    {
        //@		/* 由于目前sram不能写字节，只能写字，暂改成如下 */
        //@		pwData = (WORD*)pData;
        //@		*pwData = wCRC;
        //@		*(pwData++) = 0;
        *(pData++) = HIBYTE(wCRC);
        *(pData++) = LOBYTE(wCRC);
        *(pData++) = 0;
        *(pData++) = 0;
    }
    return (DWORD)wCRC;
}

/* 将校验码写入缓冲区,通过该函数写入后,整个缓冲区校验为0 */
void helpWriteCRC16(void* pBuf, DWORD dwCRC)
{
    BYTE* pData = (BYTE*)pBuf;

    /* 写入crc时必须先写高位 */
    /* 实际上CRC都是WORD，高位WORD均为0，参考helpCalcCRC16，因此修改如下 */
    *pData++ = LHBYTE(dwCRC);
    *pData++ = LLBYTE(dwCRC);
    *pData++ = HHBYTE(dwCRC);
    *pData++ = HLBYTE(dwCRC);
}

/* 从缓冲区中读取校验码 */
DWORD helpReadCRC16(const void* pBuf)
{
    DWORD dwCrc;
    BYTE* pData = (BYTE*)pBuf;

    /* 写入crc时必须先写高位 */
    dwCrc = MAKELONG(MAKEWORD(pData[1], pData[0]), MAKEWORD(pData[3], pData[2]));
    return dwCrc;
}

/* 转换从缓冲区中读取的CRC */
DWORD helpConvertCRC16(DWORD dwCRC)
{
    /* 缓冲区读出来的crc，必须将高低WORD置换 */
    DWORD dwCrcCvt = MAKELONG(HIWORD(dwCRC), LOWORD(dwCRC));
    return dwCrcCvt;
}
WORD MakeWord_Fun(char* pData)
{
    char p1=*pData++;
    char p2 =*pData;
    WORD wrc = MAKEWORD(p1,p2);
    return wrc;
}
DWORD MakeDWord_Fun(char* pData)
{
    char p1=*pData++;
    char p2 =*pData++;
    char p3 =*pData++;
    char p4 =*pData;
    WORD wrc1 = MAKEWORD(p1,p2);
    WORD wrc2 = MAKEWORD(p3,p4);
    DWORD dwrc =MAKEDWORD(wrc1,wrc2);
    return dwrc;
}
//Atuo Switch encoding
QString GetCorrectUnicode(const QByteArray &ba)
{
    QTextCodec::ConverterState state;
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    QString text = codec->toUnicode( ba.constData(), ba.size(), &state);
    if (state.invalidChars > 0)
    {
        text = QTextCodec::codecForName( "GBK" )->toUnicode(ba);
    }
    else
    {
        text = ba;
    }

    return text;
}
int GetProtocol_byString(QString    str)
{
    if(str=="None")
    {
        return 0;
    }
    else if(str=="Keyvia Network")
    {
        return 1;
    }
    else if(str=="Keyvia Maintain")
    {
        return 2;
    }
    else if(str=="SHELL")
    {
        return 3;
    }
    else if(str=="IEC103")
    {
        return 4;
    }
    else if(str=="IEC101")
    {
        return 5;
    }
    else if(str=="IEC104")
    {
        return 6;
    }
    else if(str=="MODBUS-RTU")
    {
        return 7;
    }
    else if(str=="MODBUS-TCP")
    {
        return 8;
    }
    return 0;
}
QString GetString_byProtocol(int index)
{
    QString name="None";
    switch (index) {
    case 0:
        name="None";
        break;
    case 1:
        name="Keyvia Network";
        break;
    case 2:
        name="Keyvia Maintain";
        break;
    case 3:
        name="SHELL";
        break;
    case 4:
        name="IEC103";
        break;
    case 5:
        name="IEC101";
        break;
    case 6:
        name="IEC104";
        break;
    case 7:
        name="MODBUS-RTU";
        break;
    case 8:
        name="MODBUS-TCP";
        break;
    default:
        name="None";
        break;
    }
    return name;
}
SPICombobox::SPICombobox(QObject *parent)
    : QItemDelegate(parent)
{
}
QWidget *SPICombobox::createEditor(QWidget *parent,
                                         const QStyleOptionViewItem &/* option */,
                                         const QModelIndex &/* index */) const
{

    QComboBox* editor = new QComboBox(parent);
    for(int i=0;i<spis.size();i++)
    {
        editor->addItem(spis.at(i));
    }
    return editor;
}

void SPICombobox::setEditorData(QWidget *editor,
                                      const QModelIndex &index) const
{
    QString str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);
    int i = box->findText(str);
    //int ind =index.model()->data(index,Qt::UserRole).toInt();
    box->setCurrentIndex(i);
}

void SPICombobox::setModelData(QWidget *editor, QAbstractItemModel *model,
                                     const QModelIndex &index) const
{
    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();
    int cur =box->currentIndex();
    model->setData(index, str,Qt::DisplayRole);
    model->setData(index, cur,Qt::UserRole);
}

void SPICombobox::updateEditorGeometry(QWidget *editor,
                                             const QStyleOptionViewItem &option, const QModelIndex &/* index */) const
{
    editor->setGeometry(option.rect);
}
Limit_Edit::Limit_Edit(QObject *parent)
    : QItemDelegate(parent)
{
}
QWidget *Limit_Edit::createEditor(QWidget *parent,
                                         const QStyleOptionViewItem &/* option */,
                                         const QModelIndex &/* index */) const
{

    QLineEdit* editor = new QLineEdit(parent);
    editor->setValidator(new QIntValidator(wMin, wMax));
    return editor;
}

void Limit_Edit::setEditorData(QWidget *editor,
                                      const QModelIndex &index) const
{
    QString str = index.model()->data(index).toString();
    QLineEdit* Edit = static_cast<QLineEdit*>(editor);
    Edit->setText(str);
}

void Limit_Edit::setModelData(QWidget *editor, QAbstractItemModel *model,
                                     const QModelIndex &index) const
{
    QLineEdit* Edit = static_cast<QLineEdit*>(editor);
    QString str = Edit->text();
    model->setData(index, str);
}

void Limit_Edit::updateEditorGeometry(QWidget *editor,
                                             const QStyleOptionViewItem &option, const QModelIndex &/* index */) const
{
    editor->setGeometry(option.rect);
}
Value_Edit::Value_Edit(QObject *parent)
    : QItemDelegate(parent)
{
}
QWidget *Value_Edit::createEditor(QWidget *parent,
                                  const QStyleOptionViewItem &/* option */,
                                  const QModelIndex &/* index */) const
{
    if(n_dec==0)
    {
        QSpinBox* editor = new QSpinBox(parent);
        editor->setMinimum(Min_Value);
        editor->setMaximum(Max_value);
        return editor;
    }else
    {
        QDoubleSpinBox* editor = new QDoubleSpinBox(parent);
        editor->setMinimum(Min_Value);
        editor->setDecimals(n_dec);
        double val =1;
        for(int i=0;i<n_dec;i++)
        {
            val=val/10;
        }
        editor->setSingleStep(val);
        editor->setMaximum(Max_value);
        return editor;
    }

}

void Value_Edit::setEditorData(QWidget *editor,
                               const QModelIndex &index) const
{
    QString str = index.model()->data(index).toString();
    if(n_dec==0)
    {
        QSpinBox* Edit = static_cast<QSpinBox*>(editor);
        Edit->setValue(str.toInt());
    }else
    {
        QDoubleSpinBox* Edit = static_cast<QDoubleSpinBox*>(editor);
        Edit->setValue(str.toFloat());
    }

}

void Value_Edit::setModelData(QWidget *editor, QAbstractItemModel *model,
                              const QModelIndex &index) const
{
    if(n_dec==0)
    {
        QSpinBox* Edit = static_cast<QSpinBox*>(editor);
        QString str = QString::number(Edit->value());
        model->setData(index, str);
    }else
    {
        QDoubleSpinBox* Edit = static_cast<QDoubleSpinBox*>(editor);
        QString str = QString::number(Edit->value(), 'f', n_dec);
        model->setData(index, str);
    }
}

void Value_Edit::updateEditorGeometry(QWidget *editor,
                                      const QStyleOptionViewItem &option, const QModelIndex &/* index */) const
{
    editor->setGeometry(option.rect);
}
QString GetABSTimeFormData(TAbsTime stTime)
{
    quint64  allTime = 0;
    QDateTime  dataTime;
    QString timeString;
    int msec;

    WORD highTime = stTime.Hi;
    DWORD lowTime = stTime.Lo;

    allTime = highTime;
    allTime <<= 32;
    allTime += lowTime;

    if(allTime == 0)
    {
        timeString.arg("2000:1:1 00:00:00");
        return timeString;
    }

//    allTime -=  8*3600*1000;     //与格林时间相差8小时
    //dataTime.setTimeZone(localPosition);
    dataTime.setTime_t(allTime);
    timeString =  dataTime.toString("yyyy/MM/dd hh:mm:ss:");
    msec = dataTime.time().msec();
    timeString += QString::number(msec, 10);
    return timeString;
}
WORD ReversWord_Fun(WORD wdata,BOOL bIsBigEnd)
{

    if(bIsBigEnd==true)
    {
        return ReversWord(wdata);
    }else
    {
        return wdata;
    }
}
DWORD ReversDWord_Fun(DWORD wdata,BOOL bIsBigEnd)
{

    if(bIsBigEnd==true)
    {
        return ReversDWord(wdata);
    }else
    {
        return wdata;
    }
}
