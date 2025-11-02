#include "QtGui"
#include "moduleobject.h"


CModuleObj::CModuleObj()
{
    wVersion=0;
    iCFGMaxReduceMin=0;
}

CModuleObj::~CModuleObj()
{
}


void  CModuleObj::setModulePath(QString strPath)
{
    moduleFilePath = strPath;
}

void  CModuleObj::updateModuleObejct(QString strPath)
{
//    qDebug()<<"updateModuleObejct";

    m_bFinishLoadTrans=false;

    setModulePath(strPath);

    clearAllList();
    analysisHMIDILCConfigFile();
    analysisParaFile();
    analysisDispFile();
    analysisParaDispFile();

    m_bFinishLoadTrans=true;
}
void  CModuleObj::updateHMIDILCConfigObejct()
{
    //qDebug()<<"updateHMIDILCConfigObejct";

    m_bFinishLoadTrans=false;

    HMIBIConfigParaList.clear();
    HMILCConfigParaList.clear();
    HMIBILCConfigMapList.clear();

    analysisHMIDILCConfigFile();

    m_bFinishLoadTrans=true;
}

void  CModuleObj::updateModuleObejct()
{

    //qDebug()<<"updateModuleObejct";

    m_bFinishLoadTrans=false;

    clearAllList();
    analysisParaFile();
    analysisDispFile();
    analysisParaDispFile();
    analysisNameConfFile();
    analysisHMIDILCConfigFile();

    m_bFinishLoadTrans=true;
}
void  CModuleObj::getLocalDarChecks()
{
    wLocalParaConfCheck =getLocalDarFileCheck(DBFILE_PARACONF);
    wLocalRelayDispCheck =getLocalDarFileCheck("RelayDisp.DAR");
}
WORD CModuleObj::getLocalDarFileCheck(QString fileName)
{
    char pTemp[0xFFFFF];
    int  bRet = 0;
    WORD  wCalCheck = 0 ,wFileCheck = 0, wTempCheck;
    DWORD dwfileSize;
    TFileHead headTemp;


    QString name = moduleFilePath +"/" + fileName;
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        wTempCheck = 0xFFFF;
        file.close();
        return wTempCheck;
    }
    bRet = file.read(pTemp, sizeof(TFileHead));
    if(bRet <= 0)
    {
        wTempCheck = 0xFFFF;
        file.close();
        return wTempCheck;
    }
    headTemp = ReversFileHead(pTemp);

    if(fileName==DBFILE_PARACONF)
        parahead=headTemp;
    else if(fileName=="RelayDisp.DAR")
        relayhead=headTemp;

    dwfileSize = headTemp.dwSize;

    wVersion=headTemp.wVersion;

    if(dwfileSize > 0xFFFFF)
    {
        wTempCheck = 0xFFFF;
    }
    else
    {
        file.seek(0);
        bRet = file.read(pTemp,dwfileSize);
        if(bRet <= 0 )
        {
            wTempCheck = 0xFFFF;
        }
        else
        {
            wCalCheck = CheckSum((BYTE *)pTemp,dwfileSize - 2);
            file.seek(dwfileSize - 2);
            bRet = file.read((char *)(&wFileCheck),2);
            if(bRet <= 0 )
            {
                wTempCheck = 0xFFFF;
            }
            else
            {
                if(wCalCheck == wFileCheck)
                {
                    wTempCheck = wFileCheck;
                }
                else
                {
                    wTempCheck = 0xffff;
                }
            }

        }
    }
    file.close();
    return wTempCheck;
}

void  CModuleObj::getParaFileCheck()
{
    QString name = moduleFilePath +"/" + DBFILE_PARACONF;
    QFile file(name);
    char pTemp[0xFFFFF];
    if(!file.open(QIODevice::ReadOnly))
    {
        wLocalParaConfCheck = 0xFFFF;
        file.close();
        return;
    }
    int bRet = file.read(pTemp, sizeof(TFileHead));
    if(bRet <= 0)
    {
        wLocalParaConfCheck = 0xFFFF;
        file.close();
        return;
    }
    m_ParaConfFileHead = ReversFileHead(pTemp);
    if(m_ParaConfFileHead.dwSize > 0xFFFFF)
    {
        wLocalParaConfCheck = 0xFFFF;
    }
    else
    {
        file.seek(0);
        bRet = file.read(pTemp,m_ParaConfFileHead.dwSize);
        if(bRet <= 0 )
        {
            wLocalParaConfCheck = 0xFFFF;
        }
        else
        {
            WORD wCalCheck = CheckSum((BYTE *)pTemp,m_ParaConfFileHead.dwSize - 2);
            WORD wFileCheck = 0 ;
            file.seek(m_ParaConfFileHead.dwSize - 2);
            bRet = file.read((char *)(&wFileCheck),2);
            if(bRet <= 0 )
            {
                wLocalParaConfCheck = 0xFFFF;
            }
            else
            {
                if(wCalCheck == wFileCheck)
                {
                    wLocalParaConfCheck = wFileCheck;
                }
                else
                {
                    wLocalParaConfCheck = 0xffff;
                }
            }

        }
    }
    file.close();
    return;
}
void  CModuleObj::getDispFileCheck()
{
    QString name = moduleFilePath +"/RelayDisp.DAR";
    QFile file(name);
    char pTemp[0xFFFFF];
    if(!file.open(QIODevice::ReadOnly))
    {
        wLocalRelayDispCheck = 0xFFFF;
        file.close();
        return;
    }
    int bRet = file.read(pTemp, sizeof(TFileHead));
    if(bRet <= 0)
    {
        wLocalRelayDispCheck = 0xFFFF;
        file.close();
        return;
    }
    m_RelaydispFileHead = ReversFileHead(pTemp);

    wVersion=m_RelaydispFileHead.wVersion;

    if(m_RelaydispFileHead.dwSize > 0xFFFFF)
    {
        wLocalRelayDispCheck = 0xFFFF;
    }
    else
    {
        file.seek(0);
        bRet = file.read(pTemp,m_RelaydispFileHead.dwSize);
        if(bRet <= 0 )
        {
            wLocalParaConfCheck = 0xFFFF;
        }
        else
        {
            WORD wCalCheck = CheckSum((BYTE *)pTemp,m_RelaydispFileHead.dwSize - 2);
            WORD wFileCheck = 0 ;
            file.seek(m_RelaydispFileHead.dwSize - 2);
            bRet = file.read((char *)(&wFileCheck),2);
            if(bRet <= 0 )
            {
                wLocalRelayDispCheck = 0xFFFF;
            }
            else
            {
                if(wCalCheck == wFileCheck)
                {
                    wLocalRelayDispCheck = wFileCheck;
                }
                else
                {
                    wLocalRelayDispCheck = 0xffff;
                }
            }

        }
    }
    file.close();
    return;
}
void  CModuleObj::getDataFileCheck()
{

}

int  CModuleObj::getDeviceName(QString fileName)
{
    QString name = moduleFilePath +fileName;
    QFile file(name);
    char pTemp[128];

    if(!file.open(QIODevice::ReadOnly))
    {
        wLocalRelayDispCheck = 0xFFFF;
        file.close();
        return 1;
    }
    int bRet = file.read(pTemp, sizeof(TFileHead));

    if(bRet <= 0)
    {
        wLocalRelayDispCheck = 0xFFFF;
        file.close();
        return 2;
    }
    if(fileName=="/NameDefine.DAR")
    {
       memcpy(DeviceNameList.NameDefineName,pTemp+12,10);
       if(QString(DeviceNameList.NameDefineName)=="")
       {
           return 3;
       }
       DeviceNameList.bGetNameDefineName=true;
    }
    else if(fileName=="/ParaConf.DAR")
    {
       memcpy(DeviceNameList.ParaConfName,pTemp+12,10);
       if(QString(DeviceNameList.ParaConfName)=="")
       {
           return 4;
       }
       DeviceNameList.bGetParaConfName=true;
    }
    else if(fileName=="/RelayDisp.DAR")
    {
       memcpy(DeviceNameList.RelayDispName,pTemp+12,10);
       if(QString(DeviceNameList.RelayDispName)=="")
       {
           return 5;
       }
       DeviceNameList.bGetRelayDispName=true;
    }

return 0;
}

TFileHead CModuleObj::ReversFileHead(char* data)
{
    TFileHead	fileHead;
    fileHead.dwSize =  MAKEDWORD(MAKEWORD(data[3],data[2]), MAKEWORD(data[1],data[0]));
    fileHead.wVersion = MAKEDWORD(MAKEWORD(data[7],data[6]), MAKEWORD(data[5],data[4]));
    fileHead.dwMagic = MAKEDWORD(MAKEWORD(data[11],data[10]), MAKEWORD(data[9],data[8]));
    fileHead.sysTime.Year = MAKEWORD(data[13],data[12]);
    fileHead.sysTime.Month = data[14];
    fileHead.sysTime.Day =  data[15];
    fileHead.sysTime.Hour =  data[16];
    fileHead.sysTime.Minute =  data[17];
    fileHead.sysTime.Second =  data[18];
    fileHead.sysTime.Week =  data[19];
    fileHead.sysTime.MSecond = MAKEWORD(data[21],data[20]);
    fileHead.bFlagNew1=data[22];
    fileHead.bFlagNew2=data[23];
    fileHead.wrsv = MAKEWORD(data[25],data[24]);
    fileHead.wCheck = MAKEWORD(data[27],data[26]);
    return fileHead;
}


TParaConfigTable CModuleObj::ReversParaConfigTable(char *data)
{
    TParaConfigTable table;

    table.dwDevID =  MAKEDWORD(MAKEWORD(data[3],data[2]), MAKEWORD(data[1],data[0]));
    memcpy(table.strHostName, data + 4, 16);
    table.wAddress = MAKEWORD(data[21], data[20]);
    table.wMainAddr = MAKEWORD(data[23],data[22]);
    table.wTYPE = MAKEWORD(data[25],data[24]);
    table.wCRC = MAKEWORD(data[27],data[26]);
    memcpy(table.chPassWord1, data + 28, 8);
    memcpy(table.chPassWord2, data + 36, 8);
    table.dwControl = MAKEDWORD(MAKEWORD(data[47],data[46]), MAKEWORD(data[45],data[44]));
    table.wAIFCycle = MAKEWORD(data[49],data[48]);
    table.wCIFCycle = MAKEWORD(data[51],data[50]);
    table.wDICount = MAKEWORD(data[53],data[52]);
    table.wDAICount = MAKEWORD(data[55],data[54]);
    table.wAICount = MAKEWORD(data[57],data[56]);
    table.wBICount = MAKEWORD(data[59],data[58]);
    table.wDBICount = MAKEWORD(data[61],data[60]);
    table.wCICount = MAKEWORD(data[63],data[62]);
    table.wSPICount = MAKEWORD(data[65],data[64]);
    table.wBCDCount = MAKEWORD(data[67],data[66]);
    table.wBOCount = MAKEWORD(data[69],data[68]);
    table.wAOCount = MAKEWORD(data[71],data[70]);
    table.wSerCount = MAKEWORD(data[73],data[72]);
    table.wCanCount = MAKEWORD(data[75],data[74]);
    table.wEthCount = MAKEWORD(data[77],data[76]);
    table.nLanguageNo = MAKEWORD(data[79],data[78]);

    return table;
}

TDAIPara* CModuleObj::ReversDAIPara(char* data)
{
    TDAIPara *sample = new TDAIPara;

    sample->wLineNo = MAKEWORD(data[1],data[0]);
    sample->wClass = MAKEWORD(data[3],data[2]);

    return sample;
}

TDIPara* CModuleObj::ReversDIPara(char* data)
{
    TDIPara *sample = new TDIPara;

    sample->wClass = MAKEWORD(data[1],data[0]);
    sample->wFilterTime = MAKEWORD(data[3],data[2]);
    sample->bInDINo = data[4];
    sample->bInDIBoardNo = data[5];

    return sample;
}

TAIPara* CModuleObj::ReversAIPara(char* data)
{
    TAIPara *sample = new TAIPara;

    sample->wNameIndex = MAKEWORD(data[1],data[0]);
    memcpy(sample->strSymbol, data + 2, 8);
    memcpy(sample->strFirUnit, data + 10, 6);
    memcpy(sample->strFirUnit2, data + 16, 6);
    memcpy(sample->strFirUnit3, data + 22, 6);
    memcpy(sample->strSecUnit, data + 28, 6);
    sample->nFirDec1 = data[34];
    sample->nFirDec2 = data[35];
    sample->nFirDec3 = data[36];
    sample->nDataRate2 = data[37];
    sample->nDataRate3 = data[38];
    sample->nSecDec = data[39];
    sample->wRatioIndex = MAKEWORD(data[41],data[40]);
    sample->wControl = MAKEWORD(data[43],data[42]);
    sample->wRatioIndex = data[44];
    sample->wControl = data[45];
    sample->a = MAKEWORD(data[47],data[46]);
    sample->b = MAKEWORD(data[49],data[48]);
    sample->c = MAKEWORD(data[51],data[50]);
    sample->wDeadLine = MAKEWORD(data[53],data[52]);

    sample->lHiUpLimit = MAKEDWORD(MAKEWORD(data[57],data[56]), MAKEWORD(data[55],data[54]));
    sample->lUpLimit = MAKEDWORD(MAKEWORD(data[61],data[60]), MAKEWORD(data[59],data[58]));
    sample->lDownLimit = MAKEDWORD(MAKEWORD(data[65],data[64]), MAKEWORD(data[63],data[62]));
    sample->lLowDownLimit = MAKEDWORD(MAKEWORD(data[69],data[68]), MAKEWORD(data[67],data[66]));
    sample->lDispLimit12 = MAKEDWORD(MAKEWORD(data[73],data[72]), MAKEWORD(data[71],data[70]));
    sample->lDispLimit13 = MAKEDWORD(MAKEWORD(data[77],data[76]), MAKEWORD(data[75],data[74]));
    sample->nCFIndex = MAKEWORD(data[79],data[78]);

    return sample;
}

T130_BIPara* CModuleObj::KF130_ReversBIPara(char* data)
{
    T130_BIPara *sample = new T130_BIPara;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);
    memcpy(sample->strSymbol, data + 32+ADDITIVE_NAME_LEN, 8);
    sample->wControl = MAKEWORD(data[41+ADDITIVE_NAME_LEN],data[40+ADDITIVE_NAME_LEN]);
    sample->wMaptoDiNo = MAKEWORD(data[43+ADDITIVE_NAME_LEN],data[42+ADDITIVE_NAME_LEN]);

    return sample;
}

T130_DBIPara* CModuleObj::KF130_ReversDBIPara(char* data)
{
    T130_DBIPara *sample = new T130_DBIPara;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);
    memcpy(sample->strSymbol, data + 32+ADDITIVE_NAME_LEN, 8);
    sample->wControl = MAKEWORD(data[41+ADDITIVE_NAME_LEN],data[40+ADDITIVE_NAME_LEN]);
    sample->wMaptoDiNo = MAKEWORD(data[43+ADDITIVE_NAME_LEN],data[42+ADDITIVE_NAME_LEN]);
    sample->wFilterTime = MAKEWORD(data[44+ADDITIVE_NAME_LEN],data[44+ADDITIVE_NAME_LEN]);
    return sample;
}

T650_BIPara* CModuleObj::KF650_ReversBIPara(char* data)
{
    T650_BIPara *sample = new T650_BIPara;

    memcpy(sample->strSymbol, data, 8);
    sample->wNameIndex= MAKEWORD(data[9],data[8]);
    sample->wControl = MAKEWORD(data[11],data[10]);
    sample->wMaptoDiNo = MAKEWORD(data[13],data[12]);

    return sample;
}

T130_CIPara* CModuleObj::KF130_ReversCIPara(char* data)
{
    T130_CIPara *sample = new T130_CIPara;

    memcpy(sample->strCHName, data, 32);
    memcpy(sample->strSymbol, data + 32, 8);
    memcpy(sample->strUnit, data + 40, 8);
    sample->wControl = MAKEWORD(data[49],data[48]);
    sample->a = MAKEWORD(data[51],data[50]);
    sample->b = MAKEWORD(data[53],data[52]);
    sample->wMaptoDiNo = MAKEWORD(data[55],data[54]);
    sample->dwConst = MAKEDWORD(MAKEWORD(data[59],data[58]), MAKEWORD(data[57],data[56]));

    return sample;
}

T650_CIPara* CModuleObj::KF650_ReversCIPara(char* data)
{
    T650_CIPara *sample = new T650_CIPara;

    memcpy(sample->strSymbol, data , 8);
    memcpy(sample->strUnit, data + 8, 8);
    sample->wNameIndex = MAKEWORD(data[17],data[16]);
    sample->wControl = MAKEWORD(data[19],data[18]);
    sample->dwConst = MAKEDWORD(MAKEWORD(data[23],data[22]), MAKEWORD(data[21],data[20]));
    sample->a = MAKEWORD(data[25],data[24]);
    sample->b = MAKEWORD(data[27],data[26]);
    sample->wMaptoDiNo = MAKEWORD(data[29],data[28]);

    return sample;
}

T130_BOPara* CModuleObj::KF130_ReversBOPara(char* data)
{
    T130_BOPara *sample = new T130_BOPara;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);
    memcpy(sample->strSymbol, data + 32+ADDITIVE_NAME_LEN, 8);
    sample->dwControl = MAKEDWORD(MAKEWORD(data[43+ADDITIVE_NAME_LEN],data[42+ADDITIVE_NAME_LEN]), MAKEWORD(data[41+ADDITIVE_NAME_LEN],data[40+ADDITIVE_NAME_LEN]));
    sample->wSwitchNo = MAKEWORD(data[45+ADDITIVE_NAME_LEN],data[44+ADDITIVE_NAME_LEN]);
    sample->wRelayNo = MAKEWORD(data[47+ADDITIVE_NAME_LEN],data[46+ADDITIVE_NAME_LEN]);
    sample->wLastTime = MAKEWORD(data[49+ADDITIVE_NAME_LEN],data[48+ADDITIVE_NAME_LEN]);

    return sample;
}

T650_BOPara* CModuleObj::KF650_ReversBOPara(char* data)
{
    T650_BOPara *sample = new T650_BOPara;

    memcpy(sample->strSymbol, data, 8);
    sample->dwControl = MAKEDWORD(MAKEWORD(data[11],data[10]), MAKEWORD(data[9],data[8]));
    sample->wNameIndex = MAKEWORD(data[13],data[12]);
    sample->wSwitchNo = MAKEWORD(data[15],data[14]);
    sample->wRelayNo = MAKEWORD(data[17],data[16]);
    sample->wLastTime = MAKEWORD(data[19],data[18]);

    return sample;
}

T130_AOPara* CModuleObj::KF130_ReversAOPara(char* data)
{
    T130_AOPara *sample = new T130_AOPara;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);
    memcpy(sample->strSymbol, data + 32+ADDITIVE_NAME_LEN, 8);
    sample->wCtrlWord = MAKEWORD(data[41+ADDITIVE_NAME_LEN],data[40+ADDITIVE_NAME_LEN]);
    sample->wCHIndex = MAKEWORD(data[43+ADDITIVE_NAME_LEN],data[42+ADDITIVE_NAME_LEN]);
    sample->a = MAKEWORD(data[45+ADDITIVE_NAME_LEN],data[44+ADDITIVE_NAME_LEN]);
    sample->b = MAKEWORD(data[47+ADDITIVE_NAME_LEN],data[46+ADDITIVE_NAME_LEN]);
    sample->c = MAKEWORD(data[49+ADDITIVE_NAME_LEN],data[48+ADDITIVE_NAME_LEN]);

    return sample;
}

T650_AOPara* CModuleObj::KF650_ReversAOPara(char* data)
{
    T650_AOPara *sample = new T650_AOPara;

    memcpy(sample->strSymbol, data, 8);
    sample->wNameIndex = MAKEWORD(data[9],data[8]);
    sample->wCtrlWord = MAKEWORD(data[11],data[10]);
    sample->wREId = MAKEWORD(data[13],data[12]);
    sample->a = MAKEWORD(data[15],data[14]);
    sample->b = MAKEWORD(data[17],data[16]);
    sample->c = MAKEWORD(data[19],data[18]);

    return sample;
}
TSerialPara* CModuleObj::ReversSerialPara(char* data)
{
    TSerialPara *sample = new TSerialPara;

    sample->wPortID = MAKEWORD(data[1],data[0]);
    sample->wFlag = MAKEWORD(data[3],data[2]);
    sample->byBaud =data[4];
    sample->byDriver = data[5];
    sample->byRTSOnDelay = data[6];
    sample->byRTSOffDelay = data[7];

    return sample;
}

TCanBusPara* CModuleObj::ReversCanBusPara(char* data)
{
    TCanBusPara *sample = new TCanBusPara;

    sample->wPortID = MAKEWORD(data[1],data[0]);
    sample->wBaud = MAKEWORD(data[3],data[2]);
    sample->dwMask = MAKEDWORD(MAKEWORD(data[7],data[6]), MAKEWORD(data[5],data[4]));
    sample->byDriver = data[8];

    return sample;
}

TEthPortPara* CModuleObj::ReversEthPortPara(char* data)
{
    TEthPortPara *sample = new TEthPortPara;

    sample->wPortID = MAKEWORD(data[1],data[0]);
    sample->wDriver = MAKEWORD(data[3],data[2]);
    sample->dwMask = MAKEDWORD(MAKEWORD(data[7],data[6]), MAKEWORD(data[5],data[4]));

    sample->dwSideIP = MAKEDWORD(MAKEWORD(data[11],data[10]), MAKEWORD(data[9],data[8]));
    sample->dwSideMask = MAKEDWORD(MAKEWORD(data[15],data[14]), MAKEWORD(data[13],data[12]));
    sample->dwSidePort = MAKEDWORD(MAKEWORD(data[19],data[18]), MAKEWORD(data[17],data[16]));
    sample->dwSelfIP = MAKEDWORD(MAKEWORD(data[23],data[22]), MAKEWORD(data[21],data[20]));
    sample->dwSelfMask = MAKEDWORD(MAKEWORD(data[27],data[26]), MAKEWORD(data[25],data[24]));
    sample->dwSelfPort = MAKEDWORD(MAKEWORD(data[31],data[30]), MAKEWORD(data[29],data[28]));

    sample->dwGateWay1 = MAKEDWORD(MAKEWORD(data[35],data[34]), MAKEWORD(data[33],data[32]));
    sample->dwGateWay2 = MAKEDWORD(MAKEWORD(data[39],data[38]), MAKEWORD(data[37],data[36]));
    sample->dwDHCPIP = MAKEDWORD(MAKEWORD(data[43],data[42]), MAKEWORD(data[41],data[40]));

    memcpy(sample->chUser1, data + 44, 16);
    memcpy(sample->chPassword1, data + 60, 16);
    memcpy(sample->chUser2, data + 76, 16);
    memcpy(sample->chPassword2, data + 92, 16);
    memcpy(sample->chUser3, data + 108, 16);
    memcpy(sample->chPassword3, data + 134, 16);
    memcpy(sample->chUser4, data+150, 16);
    memcpy(sample->chPassword4, data+166, 16);

    return sample;
}

void  CModuleObj::analysisParaFile()
{

    if(bSkipUploadParaconf)
        return;

//    qDebug()<<"analysisParaFile";


    memset(&m_ParaConfigTable , 0 ,sizeof(TParaConfigTable));
    QString name = moduleFilePath +"/" + QString("ParaConf.DAR");
    //KeyviaDebug() << name;
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        NoteBox2(name +QObject::tr("name Open ParaConf.DAR file failed"),pKeyviaMainWindow);
        return;
    }

    char temp[256];

    file.read(temp, sizeof(TFileHead));
    m_ParaConfFileHead = ReversFileHead(temp);


    //解析配置表
    file.read(temp, sizeof(TParaConfigTable));
    m_ParaConfigTable = ReversParaConfigTable(temp);

    //DAI 数字采样点个数
    for(int i=0;i<m_ParaConfigTable.wDAICount;i++)
    {
        file.read(temp,sizeof(TDAIPara));
        DAIList.append(*ReversDAIPara(temp));
    }

    //DI 模拟量采样点个数
    for(WORD i=0;i<m_ParaConfigTable.wDICount;i++)
    {
        file.read(temp,sizeof(TDIPara));
        DIList.append(*ReversDIPara(temp));
    }

    //AI
    for(int i=0;i<m_ParaConfigTable.wAICount;i++)
    {
        file.read(temp, sizeof(TAIPara));
        AIList.append(*ReversAIPara(temp));
    }

    //BI
    for(int i=0;i<m_ParaConfigTable.wBICount;i++)
    {
        file.read(temp, sizeof(T130_BIPara));
        KF130_BIList.append(*KF130_ReversBIPara(temp));
    }

    //CI
    for(int i=0;i<m_ParaConfigTable.wCICount;i++)
    {
        file.read(temp, sizeof(T130_CIPara));
        KF130_CIList.append(*KF130_ReversCIPara(temp));
    }

    //BO
    for(int i=0;i<m_ParaConfigTable.wBOCount;i++)
    {
        file.read(temp, sizeof(T130_BOPara));
        KF130_BOList.append(*KF130_ReversBOPara(temp));
    }

    //AO
    for(int i=0;i<m_ParaConfigTable.wAOCount;i++)
    {
        file.read(temp, sizeof(T130_AOPara));
        KF130_AOList.append(*KF130_ReversAOPara(temp));
    }


    //Serial
    for(int i=0;i<m_ParaConfigTable.wSerCount;i++)
    {
        file.read(temp, sizeof(TSerialPara));
        serialList.append(*ReversSerialPara(temp));
    }

    //CanBus
    for(int i=0;i<m_ParaConfigTable.wCanCount;i++)
    {
        file.read(temp, sizeof(TCanBusPara));
        CanBusList.append(*ReversCanBusPara(temp));
    }
    //Eth
    for(int i=0;i<m_ParaConfigTable.wEthCount;i++)
    {
        file.read(temp, sizeof(TEthPortPara));
        EthPortList.append(*ReversEthPortPara(temp));
    }

    for(int i=0;i<m_ParaConfigTable.wDBICount;i++)
    {
        file.read(temp, sizeof(T130_DBIPara));

        KF130_DBIList.append(*KF130_ReversDBIPara(temp));
    }



    file.close();
}

void  CModuleObj::analysisHMIDILCConfigFile()
{
    memset(&m_BILCConfigParaaTable , 0 ,sizeof(TBILCConfigPara));
    QString name = moduleFilePath +"/" + QString("HMIQn.dar");
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        return;
    }

    char temp[256];

    file.read(temp, sizeof(TFileHead));

    file.read(temp, sizeof(TBILCConfigPara));
    m_BILCConfigParaaTable = ReversBILCConfigParaaTable(temp);

    for(int i=0;i<m_BILCConfigParaaTable.wQnBIcount;i++)
    {
        file.read(temp,sizeof(HMIBIConfigPara));
        HMIBIConfigParaList.append(*ReversHMIBIConfigPara(temp));
    }

    for(int i=0;i<m_BILCConfigParaaTable.wQnLCcount;i++)
    {
        file.read(temp,sizeof(HMILCConfigPara));
        HMILCConfigParaList.append(*ReversHMILCConfigPara(temp));
    }
    for(int i=0;i<m_BILCConfigParaaTable.wQnMapcount;i++)
    {
        file.read(temp,sizeof(HMIBILCConfigMap));
        HMIBILCConfigMapList.append(*ReversBILCConfigMap(temp));
    }
    file.close();


}

T130_RelayDispTable CModuleObj::KF130_ReversRelayDispTable(char* data)
{
    T130_RelayDispTable sample;

    sample.wInChannelSrcCount = MAKEWORD(data[1],data[0]);
    sample.wInChannelCount = MAKEWORD(data[3],data[2]);
    sample.wOutChannelCount = MAKEWORD(data[5],data[4]);
    sample.wCFCount = MAKEWORD(data[7],data[6]);
    sample.wSWCount = MAKEWORD(data[9],data[8]);
    sample.wConfigWordCount = MAKEWORD(data[11],data[10]);
    sample.wSETCount = MAKEWORD(data[13],data[12]);
    sample.wPublicSETCount = MAKEWORD(data[15],data[14]);
    sample.wRMCount = MAKEWORD(data[17],data[16]);
    sample.wRECount = MAKEWORD(data[19],data[18]);
    sample.wDataNameCount = MAKEWORD(data[21],data[20]);
    sample.wTCCount = MAKEWORD(data[23],data[22]);
    sample.wAnalogChannelCount = MAKEWORD(data[25],data[24]);
    sample.wDigitalChannelCount = MAKEWORD(data[27],data[26]);
    sample.wMapBitObjCount = MAKEWORD(data[29],data[28]);
    return sample;
}

T650_RelayDispTable CModuleObj::KF650_ReversRelayDispTable(char* data)
{
    T650_RelayDispTable sample;

    sample.wSWCount = MAKEWORD(data[1],data[0]);
    sample.wConfigWordCount = MAKEWORD(data[3],data[2]);
    sample.wSETCount = MAKEWORD(data[5],data[4]);
    sample.wSETAreaCount = MAKEWORD(data[7],data[6]);
    sample.wPublicSETCount = MAKEWORD(data[9],data[8]);
    sample.wRTCount = MAKEWORD(data[11],data[10]);
    sample.wCFCount = MAKEWORD(data[13],data[12]);
    sample.wRMCount = MAKEWORD(data[15],data[14]);
    sample.wRECount = MAKEWORD(data[17],data[16]);
    sample.wRWCount = MAKEWORD(data[19],data[18]);
    sample.wDataNameCount = MAKEWORD(data[21],data[20]);
    sample.wTCCount = MAKEWORD(data[23],data[22]);
    sample.wMapBitObjCount = MAKEWORD(data[25],data[24]);
    sample.wFLCount = MAKEWORD(data[27],data[26]);

    return sample;
}

T130_Dist_Disp* CModuleObj::KF130_ReversDistDisp(char* data)
{
    T130_Dist_Disp *sample = new T130_Dist_Disp;

    memcpy(sample->strDevName, data, 32+ADDITIVE_NAME_LEN);
    sample->wSampleRate = MAKEWORD(data[33+ADDITIVE_NAME_LEN],data[32+ADDITIVE_NAME_LEN]);
    sample->wSysFrequency = MAKEWORD(data[35+ADDITIVE_NAME_LEN],data[34+ADDITIVE_NAME_LEN]);
    sample->dwTotalSampleNum = MAKEDWORD(MAKEWORD(data[39+ADDITIVE_NAME_LEN],data[38+ADDITIVE_NAME_LEN]), MAKEWORD(data[37+ADDITIVE_NAME_LEN],data[36+ADDITIVE_NAME_LEN]));
    sample->dwPrevSampleNum = MAKEDWORD(MAKEWORD(data[43+ADDITIVE_NAME_LEN],data[42+ADDITIVE_NAME_LEN]), MAKEWORD(data[41+ADDITIVE_NAME_LEN],data[40+ADDITIVE_NAME_LEN]));
    sample->wRecordCapacity = MAKEWORD(data[45+ADDITIVE_NAME_LEN],data[44+ADDITIVE_NAME_LEN]);

    return sample;
}

T650_Dist_Disp* CModuleObj::KF650_ReversDistDisp(char* data)
{
    T650_Dist_Disp *sample = new T650_Dist_Disp;

    memcpy(sample->strDevName, data, 64);
    sample->wSampleRate = MAKEWORD(data[65],data[64]);
    sample->wSysFrequency = MAKEWORD(data[67],data[66]);
    sample->dwTotalSampleNum = MAKEDWORD(MAKEWORD(data[71],data[70]), MAKEWORD(data[69],data[68]));
    sample->dwPrevSampleNum = MAKEDWORD(MAKEWORD(data[75],data[74]), MAKEWORD(data[73],data[72]));
    sample->wRecordCapacity = MAKEWORD(data[77],data[76]);
    sample->wAnalogChannelNum = MAKEWORD(data[79],data[78]);
    sample->wDigitalChannelNum = MAKEWORD(data[81],data[80]);

    return sample;
}

TChannelSrc_Disp* CModuleObj::ReverInChannelSrcDisp(char* data)
{
    TChannelSrc_Disp *sample = new TChannelSrc_Disp;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);

    return sample;
}

TChannel_Disp* CModuleObj::ReversInChannelDisp(char* data)
{
    TChannel_Disp *sample = new TChannel_Disp;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);
    memcpy(sample->strUnit, data + 32+ADDITIVE_NAME_LEN, 8);
    sample->dwCtrlWord = MAKEDWORD(MAKEWORD(data[43+ADDITIVE_NAME_LEN],data[42+ADDITIVE_NAME_LEN]), MAKEWORD(data[41+ADDITIVE_NAME_LEN],data[40+ADDITIVE_NAME_LEN]));

    sample->wMeasureRange = MAKEWORD(data[45+ADDITIVE_NAME_LEN],data[44+ADDITIVE_NAME_LEN]);
    sample->wChannelType = MAKEWORD(data[47+ADDITIVE_NAME_LEN],data[46+ADDITIVE_NAME_LEN]);
    sample->wRangeMax = MAKEWORD(data[49+ADDITIVE_NAME_LEN],data[48+ADDITIVE_NAME_LEN]);
    sample->wRangeMin = MAKEWORD(data[51+ADDITIVE_NAME_LEN],data[50+ADDITIVE_NAME_LEN]);
    memset(sample->wRsv,0,4);
    return sample;
}

TOutputCH_Disp* CModuleObj::ReversOutChannelDisp(char* data)
{
    TOutputCH_Disp *sample = new TOutputCH_Disp;

    memcpy(sample->strSymbol, data, 8);
    sample->wControl = MAKEWORD(data[9],data[8]);
    sample->wCHIndex = MAKEWORD(data[11],data[10]);
    sample->wRange = MAKEWORD(data[13],data[12]);
    sample->wRangeMax = MAKEWORD(data[15],data[14]);
    sample->wRangeMin = MAKEWORD(data[17],data[16]);

    return sample;
}

TCF_Disp* CModuleObj::ReversCFDisp(char* data)
{
    TCF_Disp *sample = new TCF_Disp;

    memcpy(sample->strSymbol, data, 8);
    sample->wCof = MAKEWORD(data[9],data[8]);
    sample->wRet = MAKEWORD(data[11],data[10]);

    return sample;
}

TFL_Disp* CModuleObj::ReversFLDisp(char* data)
{
    TFL_Disp *sample = new TFL_Disp;

    sample->wControl = MAKEWORD(data[1],data[0]);
    sample->byNetAddr =data[2];
    sample->byFLNo = data[3];
    sample->dwMNetIP = MAKEDWORD(MAKEWORD(data[7],data[6]), MAKEWORD(data[5],data[4]));
    sample->dwSNetIP = MAKEDWORD(MAKEWORD(data[11],data[10]), MAKEWORD(data[9],data[8]));

    return sample;
}

T130_RM_Disp* CModuleObj::KF130_ReversRMDisp(char* data)
{
    T130_RM_Disp *sample = new T130_RM_Disp;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);
    memcpy(sample->strSymbol, data + 32+ADDITIVE_NAME_LEN, 16);
    memcpy(sample->strUnit, data+48+ADDITIVE_NAME_LEN, 8);
    sample->dwCtrlWord = MAKEDWORD(MAKEWORD(data[59+ADDITIVE_NAME_LEN],data[58+ADDITIVE_NAME_LEN]), MAKEWORD(data[57+ADDITIVE_NAME_LEN],data[56+ADDITIVE_NAME_LEN]));
    sample->wDec = MAKEWORD(data[61+ADDITIVE_NAME_LEN],data[60+ADDITIVE_NAME_LEN]);
    sample->wIndex = MAKEWORD(data[63+ADDITIVE_NAME_LEN],data[62+ADDITIVE_NAME_LEN]);
    sample->wAttr = MAKEWORD(data[65+ADDITIVE_NAME_LEN],data[64+ADDITIVE_NAME_LEN]);
    sample->wCHIndex = MAKEWORD(data[67+ADDITIVE_NAME_LEN],data[66+ADDITIVE_NAME_LEN]);
    sample->wCFIndex = MAKEWORD(data[69+ADDITIVE_NAME_LEN],data[68+ADDITIVE_NAME_LEN]);

    return sample;
}

T650_RM_Disp* CModuleObj::KF650_ReversRMDisp(char* data)
{
    T650_RM_Disp *sample = new T650_RM_Disp;

    memcpy(sample->strSymbol, data, 8);
    memcpy(sample->strFirUnit, data + 8, 6);
    memcpy(sample->strSecUnit, data + 14, 6);
    sample->byFirDec = data[20];
    sample->bySecDec = data[21];
    sample->wIndex = MAKEWORD(data[23],data[22]);
    sample->wRTIndex = MAKEWORD(data[25],data[24]);
    sample->wAttr = MAKEWORD(data[27],data[26]);
    sample->wCFIndex = MAKEWORD(data[29],data[28]);
    sample->byFirRate = data[30];

    return sample;
}

T130_SW_Disp* CModuleObj::KF130_ReversSWDisp(char* data)
{
    T130_SW_Disp *sample = new T130_SW_Disp;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);

    return sample;
}

T650_SW_Disp* CModuleObj::KF650_ReversSWDisp(char* data)
{
    T650_SW_Disp *sample = new T650_SW_Disp;

    memcpy(sample->strCHName, data, 20);

    return sample;
}
T130_CFG_Disp* CModuleObj::KF130_ReversCFGDisp(char* data)
{
    T130_CFG_Disp *sample = new T130_CFG_Disp;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);

    return sample;
}

T130_CFG_Disp* CModuleObj::KF130_ReversCFGDispNew(T130_SET_Disp data)
{
    T130_CFG_Disp *sample = new T130_CFG_Disp;

    memcpy(sample->strCHName, data.strCHName, 32+ADDITIVE_NAME_LEN);

    return sample;
}

T650_CFG_Disp* CModuleObj::KF650_ReversCFGDisp(char* data)
{
    T650_CFG_Disp *sample = new T650_CFG_Disp;

    memcpy(sample->strCHName, data, 20);

    return sample;
}

T130_SET_Disp* CModuleObj::KF130_ReversSETDisp(char* data)
{
    T130_SET_Disp *sample = new T130_SET_Disp;


    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);
    //()<<"************************************"<<sample->strCHName;
    memcpy(sample->strSymbol, data + 32+ADDITIVE_NAME_LEN, 16);
    memcpy(&(sample->fMaxValue), data + 48+ADDITIVE_NAME_LEN, 4);
    memcpy(&(sample->fMinValue), data + 52+ADDITIVE_NAME_LEN, 4);
    sample->fMaxValue = Reversfloat(sample->fMaxValue);
    sample->fMinValue = Reversfloat(sample->fMinValue);
    memcpy(sample->strUnit, data + 56+ADDITIVE_NAME_LEN, 8);
    sample->wCFG = MAKEWORD(data[65+ADDITIVE_NAME_LEN],data[64+ADDITIVE_NAME_LEN]);
    for (int i = 0;i < MAX_CFG_NUM; i++)
    {
        sample->byCfgList[i] = data[66+ADDITIVE_NAME_LEN + i];
    }


    sample->wItemStart = MAKEWORD(data[67+ADDITIVE_NAME_LEN+MAX_CFG_NUM],data[66+ADDITIVE_NAME_LEN+MAX_CFG_NUM]);
    sample->wItemNum = MAKEWORD(data[69+ADDITIVE_NAME_LEN+MAX_CFG_NUM],data[68+ADDITIVE_NAME_LEN+MAX_CFG_NUM]);
    sample->wDec = MAKEWORD(data[71+ADDITIVE_NAME_LEN+MAX_CFG_NUM],data[70+ADDITIVE_NAME_LEN+MAX_CFG_NUM]);
    sample->wCFIndex = MAKEWORD(data[73+ADDITIVE_NAME_LEN+MAX_CFG_NUM],data[72+ADDITIVE_NAME_LEN+MAX_CFG_NUM]);

    return sample;
}

T650_SET_Disp* CModuleObj::KF650_ReversSETDisp(char* data)
{
    T650_SET_Disp *sample = new T650_SET_Disp;

    memcpy(sample->strCHName, data, 20);
    memcpy(sample->strSymbol, data + 20, 16);
    memcpy(&(sample->fMaxValue), data + 36, 4);
    memcpy(&(sample->fMinValue), data + 40, 4);
    sample->fMaxValue = Reversfloat(sample->fMaxValue);
    sample->fMinValue = Reversfloat(sample->fMinValue);
    memcpy(sample->strUnit, data + 44, 8);
    sample->wCFG = MAKEWORD(data[53],data[52]);
    for (int i = 0;i < KF65_MAX_CFG_NUM; i++)
    {
        sample->byCfgList[i] = data[54 + i];
    }

    sample->wItemStart = MAKEWORD(data[55+KF65_MAX_CFG_NUM],data[54+KF65_MAX_CFG_NUM]);
    sample->wItemNum = MAKEWORD(data[57+KF65_MAX_CFG_NUM],data[56+KF65_MAX_CFG_NUM]);
    sample->wDec = MAKEWORD(data[59+KF65_MAX_CFG_NUM],data[58+KF65_MAX_CFG_NUM]);
    sample->wCFIndex = MAKEWORD(data[61+KF65_MAX_CFG_NUM],data[60+KF65_MAX_CFG_NUM]);

    return sample;
}

T130_PublicSET_Disp* CModuleObj::KF130_ReversPublicSETDisp(char* data)
{
    T130_PublicSET_Disp *sample = new T130_PublicSET_Disp;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);
    memcpy(sample->strSymbol, data + 32+ADDITIVE_NAME_LEN, 16);
    memcpy(&(sample->fMaxValue), data + 48+ADDITIVE_NAME_LEN, 4);
    memcpy(&(sample->fMinValue), data + 52+ADDITIVE_NAME_LEN, 4);
    sample->fMaxValue = Reversfloat(sample->fMaxValue);
    sample->fMinValue = Reversfloat(sample->fMinValue);
    memcpy(sample->strUnit, data + 56+ADDITIVE_NAME_LEN, 8);
    sample->wItemStart = MAKEWORD(data[65+ADDITIVE_NAME_LEN],data[64+ADDITIVE_NAME_LEN]);
    sample->wItemNum = MAKEWORD(data[67+ADDITIVE_NAME_LEN],data[66+ADDITIVE_NAME_LEN]);
    sample->wDec = MAKEWORD(data[69+ADDITIVE_NAME_LEN],data[68+ADDITIVE_NAME_LEN]);
    sample->wCFIndex = MAKEWORD(data[71+ADDITIVE_NAME_LEN],data[70+ADDITIVE_NAME_LEN]);

    return sample;
}

T650_PublicSET_Disp* CModuleObj::KF650_ReversPublicSETDisp(char* data)
{
    T650_PublicSET_Disp *sample = new T650_PublicSET_Disp;

    memcpy(sample->strCHName, data, 20);
    memcpy(sample->strSymbol, data + 20, 16);
    memcpy(&(sample->fMaxValue), data + 36, 4);
    memcpy(&(sample->fMinValue), data + 40, 4);
    sample->fMaxValue = Reversfloat(sample->fMaxValue);
    sample->fMinValue = Reversfloat(sample->fMinValue);
    memcpy(sample->strUnit, data + 44, 8);
    sample->wItemStart = MAKEWORD(data[53],data[52]);
    sample->wItemNum = MAKEWORD(data[55],data[54]);
    sample->wDec = data[56];
    sample->wCFIndex = data[57];

    return sample;
}


T130_RE_Disp* CModuleObj::KF130_ReversREDisp(char* data)
{
    T130_RE_Disp *sample = new T130_RE_Disp;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);
    sample->wInf = MAKEWORD(data[33+ADDITIVE_NAME_LEN],data[32+ADDITIVE_NAME_LEN]);
    sample->wFD = MAKEWORD(data[35+ADDITIVE_NAME_LEN],data[34+ADDITIVE_NAME_LEN]);

    for (int i = 0; i < MAX_FD_NUM; i++)
    {
        sample->wFDList[i] = MAKEWORD(data[37+ADDITIVE_NAME_LEN + i*2],data[36+ADDITIVE_NAME_LEN + i*2]);
    }

    for (int i = 0; i < MAX_FD_NUM; i++)
    {
        sample->wRMList[i] = MAKEWORD(data[37+ADDITIVE_NAME_LEN + MAX_FD_NUM*2 + i*2],data[36+ADDITIVE_NAME_LEN + MAX_FD_NUM*2+ i*2]);
    }

    return sample;
}

T650_RE_Disp* CModuleObj::KF650_ReversREDisp(char* data)
{
    T650_RE_Disp *sample = new T650_RE_Disp;

    memcpy(sample->strCHName, data, 20);
    sample->wInf = MAKEWORD(data[21],data[20]);
    sample->wFD = MAKEWORD(data[23],data[22]);

    for (int i = 0; i < KF65_MAX_FD_NUM; i++)
    {
        sample->wRMList[i] = MAKEWORD(data[25 + i*2],data[24 + i*2]);
    }

    return sample;
}

T130_AC_Disp* CModuleObj::KF130_ReversACDisp(char* data)
{
    T130_AC_Disp *sample = new T130_AC_Disp;

    memcpy(sample->strName, data, 16);
    memcpy(sample->strUnit, data + 16, 8);
    sample->wChannelIndex = MAKEWORD(data[25],data[24]);
    sample->wCompressMultiple = MAKEWORD(data[27],data[26]);

    return sample;
}

T650_AC_Disp* CModuleObj::KF650_ReversACDisp(char* data)
{
    T650_AC_Disp *sample = new T650_AC_Disp;

    memcpy(sample->strName, data, 16);
    memcpy(sample->strUnit, data + 16, 8);
    sample->wChannelIndex = MAKEWORD(data[25],data[24]);
    sample->wCoefIndex = MAKEWORD(data[27],data[26]);
    sample->wRTIndex = MAKEWORD(data[29],data[28]);
    sample->wCompressMultiple = MAKEWORD(data[31],data[30]);
    sample->wCFRatio = MAKEWORD(data[33],data[32]);

    return sample;
}

T130_DC_Disp* CModuleObj::KF130_ReversDCDisp(char* data)
{
    T130_DC_Disp *sample = new T130_DC_Disp;

    memcpy(sample->strCHName, data, 16);
    sample->wRelayMacro = MAKEWORD(data[17],data[16]);

    return sample;
}

T650_DC_Disp* CModuleObj::KF650_ReversDCDisp(char* data)
{
    T650_DC_Disp *sample = new T650_DC_Disp;

    memcpy(sample->strCHName, data, 8);
    sample->wRelayMacro = MAKEWORD(data[9],data[8]);

    return sample;
}

TDataName_Disp* CModuleObj::ReversDataNameDisp(char* data)
{
    TDataName_Disp *sample = new TDataName_Disp;

    memcpy(sample->strSymbol, data, 20);

    return sample;
}

T130_TC_Disp* CModuleObj::KF130_ReversTCDisp(char* data)
{
    T130_TC_Disp *sample = new T130_TC_Disp;

    memcpy(sample->strCHName, data, 32+ADDITIVE_NAME_LEN);

    return sample;
}

T650_TC_Disp* CModuleObj::KF650_ReversTCDisp(char* data)
{
    T650_TC_Disp *sample = new T650_TC_Disp;

    memcpy(sample->strCHName, data, 20);

    return sample;
}
TMapBitObj_Disp* CModuleObj::ReversMBODisp(char* data)
{
    TMapBitObj_Disp *sample = new TMapBitObj_Disp;
    memcpy(sample->strStationName, data, 20);
    sample->wControl = MAKEWORD(data[21],data[20]);
    sample->bySelfAddr = data[22];
    sample->bySideAddr = data[23];
    sample->dwSideIp = MAKEDWORD(MAKEWORD(data[27],data[26]), MAKEWORD(data[25],data[24]));
    sample->dwBaud = MAKEDWORD(MAKEWORD(data[31],data[30]), MAKEWORD(data[29],data[28]));
    sample->bySMBStart = data[32];
    sample->bySMBNum = data[33];
    sample->byRMBStart = data[34];
    sample->byRMBNum = data[35];
    return sample;
}

void  CModuleObj::analysisDispFile()
{

    memset(&m_T130_RelayDispTable , 0 ,sizeof(T130_RelayDispTable));
    QString name = moduleFilePath +"/RelayDisp.DAR";
    //KeyviaDebug() << name;
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        NoteBox2(QObject::tr("Opne RELAYDISP.DAR file failed"),pKeyviaMainWindow);
        return;
    }

    char temp[256];

    file.read(temp, sizeof(TFileHead));
    m_RelaydispFileHead = ReversFileHead(temp);


    //解析配置表
    file.read(temp, sizeof(T130_RelayDispTable));
    m_T130_RelayDispTable = KF130_ReversRelayDispTable(temp);



    //录波参数只有一条
    file.read(temp, sizeof(T130_Dist_Disp));
    KF130_DistList.append(*KF130_ReversDistDisp(temp));

    //通道源描述
    for(int i=0;i<m_T130_RelayDispTable.wInChannelSrcCount;i++)
    {
        file.read(temp, sizeof(TChannelSrc_Disp));
        inChannelSrcList.append(*ReverInChannelSrcDisp(temp));
    }

    //通道描述
    for(int i=0;i<m_T130_RelayDispTable.wInChannelCount;i++)
    {
        file.read(temp, sizeof(TChannel_Disp));
        inChannelList.append(*ReversInChannelDisp(temp));
    }

    //输出通道
    for(int i = 0;i< m_T130_RelayDispTable.wOutChannelCount;i++)
    {
        file.read(temp, sizeof(TOutputCH_Disp));
        outChannelList.append(*ReversOutChannelDisp(temp));
    }

    //系数描述
    for(int i=0;i<m_T130_RelayDispTable.wCFCount; i++)
    {
        file.read(temp, sizeof(TCF_Disp));
        CFList.append(*ReversCFDisp(temp));
    }
    //保护测量值描述
    for(int i=0;i<m_T130_RelayDispTable.wRMCount;i++)
    {
        file.read(temp, sizeof(T130_RM_Disp));
        KF130_RMList.append(*KF130_ReversRMDisp(temp));
    }
    //软压板
    for(int i=0;i<m_T130_RelayDispTable.wSWCount;i++)
    {
        file.read(temp, sizeof(T130_SW_Disp));
        KF130_SWList.append(*KF130_ReversSWDisp(temp));
    }

    if(moduleobject->GetVersion()<=MIN_SETTING_CFG_VERSION)
    {
        //配置字描述
        for(int i=0;i<m_T130_RelayDispTable.wConfigWordCount;i++)
        {
            file.read(temp, sizeof(T130_CFG_Disp));
            KF130_configWordList.append(*KF130_ReversCFGDisp(temp));
        }
    }

    //定值描述

    for(int i=0;i<m_T130_RelayDispTable.wSETCount; i++)
    {
        file.read(temp, sizeof(T130_SET_Disp));
        KF130_SETList.append(*KF130_ReversSETDisp(temp));
    }

    if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
    {
        for(int i=m_T130_RelayDispTable.wSETCount-m_T130_RelayDispTable.wConfigWordCount;(i<m_T130_RelayDispTable.wSETCount)&&(i<KF130_SETList.length()); i++)
        {
            KF130_configWordList.append(*KF130_ReversCFGDispNew(KF130_SETList.at(i)));
        }
    }

    //辅助定值描述

    for(int i=0;i<m_T130_RelayDispTable.wPublicSETCount;i++)
    {
        file.read(temp, sizeof(T130_PublicSET_Disp));
        KF130_publicSETList.append(*KF130_ReversPublicSETDisp(temp));
    }

    //保护动作描述
    for(int i=0;i<m_T130_RelayDispTable.wRECount;i++)
    {
        file.read(temp, sizeof(T130_RE_Disp));
        KF130_REList.append(*KF130_ReversREDisp(temp));
    }

    //模拟通道描述
    for(int i=0;i< m_T130_RelayDispTable.wAnalogChannelCount;i++)
    {
        file.read(temp, sizeof(T130_AC_Disp));
        KF130_ACList.append(*KF130_ReversACDisp(temp));
    }

    //数字通道描述
    for(int i=0;i<m_T130_RelayDispTable.wDigitalChannelCount;i++)
    {
        file.read(temp, sizeof(T130_DC_Disp));
        KF130_DCList.append(*KF130_ReversDCDisp(temp));
    }

    //名称表描述
    for(int i=0;i<m_T130_RelayDispTable.wDataNameCount;i++)
    {
        file.read(temp, sizeof(TDataName_Disp));
        DataNameList.append(*ReversDataNameDisp(temp));
    }

    //传动描述
    for(int i=0;i<m_T130_RelayDispTable.wTCCount;i++)
    {
        file.read(temp, sizeof(T130_TC_Disp));
        KF130_TCList.append(*KF130_ReversTCDisp(temp));
    }

    //镜像位
    for(int i=0; i<m_T130_RelayDispTable.wMapBitObjCount; i++)
    {
        file.read(temp, sizeof(TMapBitObj_Disp));
        MBOList.append(*ReversMBODisp(temp));
    }


    file.close();

    strList_AI_AIMap_AI.clear();
    strList_AI_AIMap_AI << QString("Null");

    for(int i=0;i<moduleobject->m_T130_RelayDispTable.wInChannelCount;i++)
    {
        strList_AI_AIMap_AI << QString("AI "+QString::number(i+1));

    }

    bAnalysisDispFile=true;

}

T13_TRelayDataTable CModuleObj::T13_ReversRelayDataTable(char* data)
{
    T13_TRelayDataTable sample;
    sample.wInChannelSrcCount = MAKEWORD(data[1],data[0]);
    sample.wInChannelCount = MAKEWORD(data[3],data[2]);
    sample.wCFCount = MAKEWORD(data[5],data[4]);
    sample.wSWCount = MAKEWORD(data[7],data[6]);
    sample.wCFGCount = MAKEWORD(data[9],data[8]);
    sample.wSETCount = MAKEWORD(data[11],data[10]);
    sample.wSETAreaCount = MAKEWORD(data[13],data[12]);
    sample.wSETAreaCurCount = MAKEWORD(data[15],data[14]);
    sample.wSETAreaCurBCount = MAKEWORD(data[17],data[16]);
    sample.wPublicSETCount = MAKEWORD(data[19],data[18]);

    return sample;
}

TMCoef_Data* CModuleObj::ReversCFData(char* data)
{
    TMCoef_Data *sample = new TMCoef_Data;
    sample->lMeasureCoef = MAKEDWORD(MAKEWORD(data[3],data[2]), MAKEWORD(data[1],data[0]));

    return sample;
}

TCHS_Data* CModuleObj::ReversCHSData(char* data)
{
    TCHS_Data* sample = new TCHS_Data;
    sample->dwValue = MAKEDWORD(MAKEWORD(data[3],data[2]),  MAKEWORD(data[1],data[0]));

    return sample;
}

TCHLP_Data* CModuleObj::ReversCHLPData(char*data )
{
    TCHLP_Data *sample = new TCHLP_Data;
    sample->lZerlDrift = MAKEDWORD(MAKEWORD(data[3],data[2]),  MAKEWORD(data[1],data[0]));

    return sample;
}

TCHLPOFF_Data* CModuleObj::ReversCHLPOffData(char* data)
{
    TCHLPOFF_Data *sample = new TCHLPOFF_Data;
    sample->lZerlDriftOffset = MAKEDWORD(MAKEWORD(data[3],data[2]),  MAKEWORD(data[1],data[0]));

    return sample;
}

TCHFV_Data* CModuleObj::ReversCHFVData(char* data)
{
    TCHFV_Data *sample = new TCHFV_Data;
    sample->lFullValue = MAKEDWORD(MAKEWORD(data[3],data[2]),  MAKEWORD(data[1],data[0]));

    return sample;
}

TSW_Data* CModuleObj::ReversSWData(char *data)
{
    TSW_Data *sample = new TSW_Data;
    sample->dwValue = MAKEDWORD(MAKEWORD(data[3],data[2]),  MAKEWORD(data[1],data[0]));
    sample->dwReValue = MAKEDWORD(MAKEWORD(data[7],data[6]),  MAKEWORD(data[5],data[4]));

    return sample;
}


QString CModuleObj::GetRMUnitByIndex(int index,bool *ok)
{

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;


    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index)>=KF130_RMList.size())
    {
        *ok =false;
        return str;
    }

    QByteArray byte;
    byte =QByteArray(KF130_RMList.at(index).strUnit);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}

TSET_Data* CModuleObj::ReversSETData(char*data )
{
    TSET_Data *sample = new TSET_Data;
    float *fstr;
    DWORD Dstr;
    Dstr = MAKEDWORD(MAKEWORD(data[3],data[2]), MAKEWORD(data[1],data[0]));
    fstr = (float *)&Dstr;
    sample->fSetData = *fstr;

    return sample;
}

TPublicSET_Data* CModuleObj::ReversPublicSETData(char* data)
{
    TPublicSET_Data *sample = new TPublicSET_Data;
    float *fstr;
    DWORD Dstr;
    Dstr = MAKEDWORD(MAKEWORD(data[3],data[2]), MAKEWORD(data[1],data[0]));
    fstr = (float *)&Dstr;
    sample->fSysSetData = *fstr;

    return sample;
}


void  CModuleObj::analysisDataFile()
{

    QString name = moduleFilePath +"/RELAYDATA.DAR";
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        NoteBox2(QObject::tr("Open RELAYDATA.DAR file"),pKeyviaMainWindow);
        return;
    }
    TFileHead m_RelayDataFileHead;
    char temp[0XFFFF];
    memset(temp,0,0XFFFF);
    file.read(temp, sizeof(TFileHead));
    m_RelayDataFileHead = ReversFileHead(temp);


    //解析配置表
    memset(temp,0,0XFFFF);
    file.read(temp, sizeof(T13_TRelayDataTable));
    m13_TRelayDataTable = T13_ReversRelayDataTable(temp);


    //通道源
    channelSrcDataList.clear();
    for(int i = 0; i < m13_TRelayDataTable.wInChannelSrcCount; i++)
    {
        memset(temp,0,0XFFFF);
        file.read(temp, sizeof(TCHS_Data));
        channelSrcDataList.append(*ReversCHSData(temp));
    }

    file.read(temp, sizeof(DWORD));

    //通道系数
    CFDataList.clear();
    for(int i = 0; i < m13_TRelayDataTable.wCFCount; i++)
    {
        memset(temp,0,0XFFFF);
        file.read(temp, sizeof(TMCoef_Data));
        CFDataList.append(*ReversCFData(temp));
    }

    file.read(temp,sizeof(DWORD));


    //通道零漂
    LPDataList.clear();
    for(int i = 0; i < m13_TRelayDataTable.wInChannelCount; i++)
    {
        memset(temp,0,0XFFFF);
        file.read(temp, sizeof(TCHLP_Data));
        LPDataList.append(*ReversCHLPData(temp));
    }

    file.read(temp,sizeof(DWORD));
    //通道满值
    fullValueDataList.clear();
    for(int i = 0; i < m13_TRelayDataTable.wInChannelCount; i++)
    {
        memset(temp,0,0XFFFF);
        file.read(temp, sizeof(TCHFV_Data));
        fullValueDataList.append(*ReversCHFVData(temp));
    }

    file.read(temp,sizeof(DWORD));





    file.read(temp, sizeof(TSW_Data));
    SWDataList.append(*ReversSWData(temp));
    //定值数据
    SETDataList->clear();
    for(int j=0;j<m13_TRelayDataTable.wSETAreaCount;j++)
    {
        for(int i=0;i<m13_TRelayDataTable.wSETCount;i++)
        {
            memset(temp,0,0XFFFF);
            file.read(temp, sizeof(TSET_Data));
            SETDataList[j].append(*ReversSETData(temp));
        }
        //CRC校验
        file.read(temp,sizeof(DWORD));
    }



    //辅助定值(变比数据作为辅助定值固定存储在最后的位置)
    publicSETDataList.clear();
    for(int i=0;i<m13_TRelayDataTable.wPublicSETCount;i++)
    {
        memset(temp,0,0XFFFF);
        file.read(temp, sizeof(TPublicSET_Data));
        publicSETDataList.append(*ReversPublicSETData(temp));
    }

    file.read(temp,sizeof(DWORD));


    file.close();

}


void  CModuleObj::clearAllList()
{


    if(!bSkipUploadParaconf)
    {
        //常规参数
        DIList.clear();
        DAIList.clear();
        AIList.clear();
        KF130_BIList.clear();
        KF650_BIList.clear();

        KF130_CIList.clear();
        KF650_CIList.clear();

        KF130_BOList.clear();
        KF650_BOList.clear();

        KF130_AOList.clear();
        KF650_AOList.clear();

        serialList.clear();
        CanBusList.clear();
        EthPortList.clear();
        KF130_DBIList.clear();
    }

    //参数描述


    BIDispList.clear();


    //保护描述
    outChannelList.clear();
    KF130_SWList.clear();
    KF650_SWList.clear();
    
    
    inChannelSrcList.clear();
    inChannelList.clear();
    KF130_configWordList.clear();
    KF650_configWordList.clear();
    KF130_SETList.clear();
    KF650_SETList.clear();
    KF130_publicSETList.clear();
    KF650_publicSETList.clear();
    CFList.clear();
    KF130_RMList.clear();
    KF650_RMList.clear();
    KF130_REList.clear();
    KF650_REList.clear();
    RWList.clear();
    KF130_DistList.clear();
    KF650_DistList.clear();
    KF130_ACList.clear();
    KF650_ACList.clear();
    KF130_DCList.clear();
    KF650_DCList.clear();
    DataNameList.clear();
    KF130_TCList.clear();
    KF650_TCList.clear();
    MBOList.clear();
    
    
    
    FLList.clear();

    HMIBIConfigParaList.clear();
    HMILCConfigParaList.clear();
    HMIBILCConfigMapList.clear();


    //保护数据
    channelSrcDataList.clear();
    CFDataList.clear();
    LPDataList.clear();
    LPOffDataList.clear();
    fullValueDataList.clear();
    SWDataList.clear();

    for(int i = 0; i < MAX_CFG_NUM; i++)
    {
        SETDataList[i].clear();
    }

    publicSETDataList.clear();

}

TParaDispTable CModuleObj::ReversParaDispTable(char *data)
{
    TParaDispTable	table;
    table.wAICount = MAKEWORD(data[1],data[0]);
    table.wBICount = MAKEWORD(data[3],data[2]);
    table.wCICount = MAKEWORD(data[5],data[4]);
    table.wBOCount = MAKEWORD(data[7],data[6]);
    table.wAOCount = MAKEWORD(data[9],data[8]);
    return table;
}
TNameConfigTable  CModuleObj::ReversNameConfigTable(char *data)
{
  //  WORD Rev = m_NameConfFileHead.dwRev;

    TNameConfigTable	table;
//    int Little_Flag;
    memcpy((void*)&table,data,sizeof(TNameConfigTable));
//    union{
//        int number;
//        char s;
//    }test;
//    test.number = 0x01000002;
//    if(test.s == 0x01)
//    {
//        Little_Flag=0;
//    }
//    else
//    {
//       Little_Flag=1;
//    }

    //if(Little_Flag==file_Little_flag)
    if(1)
    {
        table.wAICount = CONVERTWORD(table.wAICount);
        table.wAnalogChannelCount = CONVERTWORD(table.wAnalogChannelCount);
        table.wBICount = CONVERTWORD(table.wBICount);
        table.wBOCount = CONVERTWORD(table.wBOCount);
        table.wCICount = CONVERTWORD(table.wCICount);
        table.wDBICount = CONVERTWORD(table.wDBICount);
        table.wDigitalChannelCount = CONVERTWORD(table.wDigitalChannelCount);
        table.wInChannelCount = CONVERTWORD(table.wInChannelCount);
        table.wOutChannelCount = CONVERTWORD(table.wOutChannelCount);
        table.wRMCount = CONVERTWORD(table.wRMCount);
        table.wSize = CONVERTWORD(table.wSize);
        table.wTCCount = CONVERTWORD(table.wTCCount);
        table.wSystemSETCount = CONVERTWORD(table.wSystemSETCount);
        table.wReportCount = CONVERTWORD(table.wReportCount);
        table.wDOGOCount = CONVERTWORD(table.wDOGOCount);
//        table.wVLEDCount = CONVERTWORD(table.wVLEDCount);
    }
    return table;
}

TParaDispAll* CModuleObj::ReversBIParaDisp(char* data)
{
    TParaDispAll *sample = new TParaDispAll;

    memcpy(sample->strCHName, data, 32);

    return sample;
}

//ParaDisp文件改变后, 及时更新到内存中
bool CModuleObj::UpdateParaDispData()
{
    BIDispList.clear();
    analysisParaDispFile();
    return true;
}

void  CModuleObj::analysisParaDispFile()
{
    //初始化
    memset(&m_TParaDispTable, 0, sizeof(TParaDispTable));
    BIDispList.clear();

    QString name = moduleFilePath +"/" + DBFILE_PARADISP;
    //KeyviaDebug() << name;
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        return;
    }

    char temp[256];

    file.seek(0);
    file.read(temp, sizeof(TFileHead));
    m_ParaDispFileHead = ReversFileHead(temp);


    //解析配置表
    file.read(temp, sizeof(TParaDispTable));
    m_TParaDispTable = ReversParaDispTable(temp);

    //AI
    for(int i=0;i<m_TParaDispTable.wAICount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        AIDispList.append(*ReversBIParaDisp(temp));
    }

    //BI
    for(int i=0;i<m_TParaDispTable.wBICount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        BIDispList.append(*ReversBIParaDisp(temp));
    }
    //CI
    for(int i=0;i<m_TParaDispTable.wCICount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        CIDispList.append(*ReversBIParaDisp(temp));
    }
    //BO
    for(int i=0;i<m_TParaDispTable.wBOCount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        BODispList.append(*ReversBIParaDisp(temp));
    }
    //AO
    for(int i=0;i<m_TParaDispTable.wAOCount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        AODispList.append(*ReversBIParaDisp(temp));
    }
    file.close();
}
void  CModuleObj::analysisParaDispFile(QString filepath)
{
    memset(&m_TParaDispTable, 0, sizeof(TParaDispTable));
    BIDispList.clear();

    QString name = filepath;
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        //    NoteBox("Warning", "Open paraDisp.dar file failed.");
        return;
    }

    char temp[256];

    file.seek(0);
    file.read(temp, sizeof(TFileHead));
    m_ParaDispFileHead = ReversFileHead(temp);


    //解析配置表
    file.read(temp, sizeof(TParaDispTable));
    m_TParaDispTable = ReversParaDispTable(temp);

    //AI
    for(int i=0;i<m_TParaDispTable.wAICount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        AIDispList.append(*ReversBIParaDisp(temp));
    }

    //BI
    for(int i=0;i<m_TParaDispTable.wBICount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        BIDispList.append(*ReversBIParaDisp(temp));
    }
    //CI
    for(int i=0;i<m_TParaDispTable.wCICount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        CIDispList.append(*ReversBIParaDisp(temp));
    }
    //BO
    for(int i=0;i<m_TParaDispTable.wBOCount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        BODispList.append(*ReversBIParaDisp(temp));
    }
    //AO
    for(int i=0;i<m_TParaDispTable.wAOCount;i++)
    {
        file.read(temp, sizeof(TParaDispAll));
        AODispList.append(*ReversBIParaDisp(temp));
    }
    file.close();
}
void  CModuleObj::analysisNameConfFile()
{

    if(bSkipUploadNamedefine)
       return;


    memset(&m_TNameConfTable, 0, sizeof(TNameConfigTable));
    NameDataList.clear();

    if(!bNameDefineIsExist)
        return;
#if 1
    //QString name = moduleFilePath +"/" + DBFILE_PARACONF;
    QString name = moduleFilePath +"/" + DBFILE_NAMEDEFINE;
    //KeyviaDebug() << name;
    QFile file(name);


    if(!file.open(QIODevice::ReadOnly))
    {
        KeyviaDebug() << name +QObject::tr("name Open NameDefine.DAR file failed");
        return;
    }

    char temp[256];

    file.read(temp, sizeof(TFileHead));

    m_NameConfFileHead = ReversFileHead(temp);


    //解析配置表
    file.read(temp, sizeof(TNameConfigTable));
    m_TNameConfTable = ReversNameConfigTable(temp);

    for(int i=0;i<m_TNameConfTable.wAICount;i++)
    {
        NameConf m_data;
        file.read(m_data.name,NAME_MAX_LEN);
        //file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wBICount;i++)
    {
        NameConf m_data;
        file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wDBICount;i++)
    {
        NameConf m_data;
        file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wCICount;i++)
    {
        NameConf m_data;
        file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wBOCount;i++)
    {
        NameConf m_data;
        file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wInChannelCount;i++)
    {
        NameConf m_data;
        file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wOutChannelCount;i++)
    {
        NameConf m_data;
        file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wRMCount;i++)
    {
        NameConf m_data;
        file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wTCCount;i++)
    {
        NameConf m_data;
        file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wAnalogChannelCount;i++)
    {
        NameConf m_data;
        file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wDigitalChannelCount;i++)
    {
        NameConf m_data;
        file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);

    }
    //KeyviaDebug() << "m_TNameConfTable.wSystemSETCount" <<QString::number(m_TNameConfTable.wSystemSETCount,16);
    #if 1

    for(int i=0;i<m_TNameConfTable.wSystemSETCount;i++)
    {
        NameConf m_data;
        file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }

    for(int i=0;i<m_TNameConfTable.wReportCount;i++)
    {
        NameConf m_data;
        file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }


    for(int i=0;i<m_TNameConfTable.wDOGOCount;i++)
    {
        NameConf m_data;
        file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }

    for(int i=0;i<m_TNameConfTable.wVLEDCount;i++)
    {
        NameConf m_data;
        file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }


#endif

    file.close();
#endif
}

bool CModuleObj::analysisEepromFile()
{
    //初始化


    QString name = moduleFilePath +"/Eeprom.dat";
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        if (QMessageBox::warning(0, QObject::tr("Warnning"), QObject::tr("Open local Eeprom.dar false!"),
                                 QMessageBox::Ok) == QMessageBox::Ok)

            return false;
    }

    char temp[0XFFFF];

    file.seek(0);
    file.read(temp, 2560);
    file.close();
    ReversBasicConfig(temp);




    BITimeList.clear();
    //BI_Time_Debounce
    for(int i=0;i<m_ParaConfigTable.wBICount;i++)
    {

        Time_Debounce m_Time_Debounce;
        BYTE str1,str2;
        str1 = temp[2*i+0X200];
        str2 = temp[2*i+1+0X200];
        m_Time_Debounce.wTime =MAKEWORD(str2,str1);
        BITimeList.append(m_Time_Debounce);
    }
    Para5AList.clear();
    Para1AList.clear();
    for(int i=0;i<m_T650_RelayDispTable.wCFCount;i++)
    {

        Para_5A m_Para5A;
        m_Para5A.lPare =MAKELONG(MAKEWORD(temp[3+4*i+1024+512],temp[2+4*i+1024+512]), MAKEWORD(temp[1+4*i+1024+512],temp[0+4*i+1024+512]));


        Para5AList.append(m_Para5A);
    }
    int s = sizeof(LONG)*(m_T650_RelayDispTable.wCFCount+1)+1024+512;
    for(int i=0;i<m_T650_RelayDispTable.wCFCount;i++)
    {

        Para_1A m_Para1A;
        m_Para1A.lPare =MAKELONG(MAKEWORD(temp[3+4*i+s],temp[2+4*i+s]), MAKEWORD(temp[1+4*i+s],temp[0+4*i+s]));
        Para1AList.append(m_Para1A);
    }

    return true;
}


void  CModuleObj::writeParaDispFile()
{
    memset(&m_ParaDispFileHead, 0, sizeof(TFileHead));


    memset(&m_TParaDispTable, 0, sizeof(TParaDispTable));
    m_TParaDispTable.wBICount = m_ParaConfigTable.wBICount;


    QString name = moduleFilePath +"/" + DBFILE_PARADISP;
    QFile file(name);

    if(!file.open(QIODevice::ReadWrite))
    {
        NoteBox2(QObject::tr("Open paraDisp.dar file failed."),pKeyviaMainWindow);
        return;
    }


    m_ParaDispFileHead.dwSize = 100;
}

void  CModuleObj::ReversBasicConfig(char* data)
{
    m_TBasicConfig.dwInitFlag = MAKEDWORD(MAKEWORD(data[3],data[2]), MAKEWORD(data[1],data[0]));
    m_TBasicConfig.dwNetAIP = MAKEDWORD(MAKEWORD(data[7],data[6]), MAKEWORD(data[5],data[4]));
    m_TBasicConfig.dwNetAMask = MAKEDWORD(MAKEWORD(data[11],data[10]), MAKEWORD(data[9],data[8]));
    m_TBasicConfig.dwNetAGWIP = MAKEDWORD(MAKEWORD(data[15],data[14]), MAKEWORD(data[13],data[12]));
    m_TBasicConfig.dwNetBIP = MAKEDWORD(MAKEWORD(data[19],data[18]), MAKEWORD(data[17],data[16]));
    m_TBasicConfig.dwNetBMask = MAKEDWORD(MAKEWORD(data[23],data[22]), MAKEWORD(data[21],data[20]));
    m_TBasicConfig.dwNetBGWIP = MAKEDWORD(MAKEWORD(data[27],data[26]), MAKEWORD(data[25],data[24]));
    m_TBasicConfig.wNetAddress =  MAKEWORD(data[29],data[28]);
    memcpy(m_TBasicConfig.chPassWord1,data+30,8);
    memcpy(m_TBasicConfig.chPassWord2,data+38,8);
    m_TBasicConfig.wCheck = MAKEWORD(data[47],data[46]);

    return ;
}
void  CModuleObj::analysisBasiceventFile()
{
    SoeList.clear();
    OperateRecList.clear();
    QString name = moduleFilePath +"/Basicevent.dat";
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        if (QMessageBox::warning(0, QObject::tr("Warnning"), QObject::tr("Open local Basicevent.dat false!"),
                                 QMessageBox::Ok, QMessageBox::Cancel) == QMessageBox::Ok)

            return;
    }

    char temp[0XFFFF];
    file.seek(0);
    file.read(temp, file.size ());
    file.close();
    m_BaciscEventHead =ReversFileHead(temp);
    ReversBasicEventPtr(&temp[sizeof(m_BaciscEventHead)]);
    SOE_Struct m_soe;
    OperateRecord m_operateRecord;
    int s = sizeof(TbasicEventPtrList)+sizeof(TFileHead);
    if (m_BaciscEventPtrList.nSOEH<m_BaciscEventPtrList.nSOET)
    {
        for (int i =0;i<m_BaciscEventPtrList.nSOET;i++)
        {
            m_soe.wNo = MAKEWORD(temp[1+i*sizeof(SOE_Struct)+s],temp[0+i*sizeof(SOE_Struct)+s]);
            m_soe.bStatus =temp[2+i*sizeof(SOE_Struct)+s];

            m_soe.stTime.Lo = MAKEDWORD(MAKEWORD(temp[7+i*sizeof(SOE_Struct)+s],temp[6+i*sizeof(SOE_Struct)+s]), MAKEWORD(temp[5+i*sizeof(SOE_Struct)+s],temp[4+i*sizeof(SOE_Struct)+s]));
            m_soe.stTime.Hi = MAKEWORD(temp[9+i*sizeof(SOE_Struct)+s],temp[8+i*sizeof(SOE_Struct)+s]);
            SoeList.append(m_soe);
        }
    }else if (m_BaciscEventPtrList.nSOEH>m_BaciscEventPtrList.nSOET)
    {
        for (int i =m_BaciscEventPtrList.nSOEH;i<=m_BaciscEventPtrList.nMaxSOE;i++)
        {
            m_soe.wNo = MAKEWORD(temp[1+i*sizeof(SOE_Struct)+s],temp[0+i*sizeof(SOE_Struct)+s]);
            m_soe.bStatus =temp[2+i*sizeof(SOE_Struct)+s];
            m_soe.stTime.Lo = MAKEDWORD(MAKEWORD(temp[7+i*sizeof(SOE_Struct)+s],temp[6+i*sizeof(SOE_Struct)+s]), MAKEWORD(temp[5+i*sizeof(SOE_Struct)+s],temp[4+i*sizeof(SOE_Struct)+s]));
            m_soe.stTime.Hi = MAKEWORD(temp[9+i*sizeof(SOE_Struct)+s],temp[8+i*sizeof(SOE_Struct)+s]);
            SoeList.append(m_soe);
        }
        for (int i =0;i<m_BaciscEventPtrList.nSOET;i++)
        {
            m_soe.wNo = MAKEWORD(temp[1+i*sizeof(SOE_Struct)+s],temp[0+i*sizeof(SOE_Struct)+s]);
            m_soe.bStatus =temp[2+i*sizeof(SOE_Struct)+s];
            m_soe.stTime.Lo = MAKEDWORD(MAKEWORD(temp[7+i*sizeof(SOE_Struct)+s],temp[6+i*sizeof(SOE_Struct)+s]), MAKEWORD(temp[5+i*sizeof(SOE_Struct)+s],temp[4+i*sizeof(SOE_Struct)+s]));
            m_soe.stTime.Hi = MAKEWORD(temp[9+i*sizeof(SOE_Struct)+s],temp[8+i*sizeof(SOE_Struct)+s]);
            SoeList.append(m_soe);
        }
    }
    s = sizeof(TbasicEventPtrList)+sizeof(TFileHead)+1024*sizeof(SOE_Struct);
    if (m_BaciscEventPtrList.nOptRecordH<m_BaciscEventPtrList.nOptRecordT)
    {
        for (int i =0;i<m_BaciscEventPtrList.nOptRecordT;i++)
        {
            m_operateRecord.nClass = MAKEWORD(temp[1+i*sizeof(OperateRecord)+s],temp[0+i*sizeof(OperateRecord)+s]);

            m_operateRecord.absTime.Lo = MAKEDWORD(MAKEWORD(temp[5+i*sizeof(OperateRecord)+s+2],temp[4+i*sizeof(OperateRecord)+s+2]), MAKEWORD(temp[3+i*sizeof(OperateRecord)+s+2],temp[2+i*sizeof(OperateRecord)+s+2]));
            m_operateRecord.absTime.Hi = MAKEWORD(temp[7+i*sizeof(OperateRecord)+s+2],temp[6+i*sizeof(OperateRecord)+s+2]);


            m_operateRecord.dwDevName =MAKEDWORD(MAKEWORD(temp[11+i*sizeof(OperateRecord)+s+4],temp[10+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[9+i*sizeof(OperateRecord)+s+4],temp[8+i*sizeof(OperateRecord)+s+4]));
            m_operateRecord.dwOperator =MAKEDWORD(MAKEWORD(temp[15+i*sizeof(OperateRecord)+s+4],temp[14+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[13+i*sizeof(OperateRecord)+s+4],temp[12+i*sizeof(OperateRecord)+s+4]));
            m_operateRecord.dwValue =MAKEDWORD(MAKEWORD(temp[19+i*sizeof(OperateRecord)+s+4],temp[18+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[17+i*sizeof(OperateRecord)+s+4],temp[16+i*sizeof(OperateRecord)+s+4]));
            m_operateRecord.dwAttr =MAKEDWORD(MAKEWORD(temp[23+i*sizeof(OperateRecord)+s+4],temp[22+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[21+i*sizeof(OperateRecord)+s+4],temp[20+i*sizeof(OperateRecord)+s+4]));
            OperateRecList.append(m_operateRecord);
        }
    }else if (m_BaciscEventPtrList.nOptRecordH>m_BaciscEventPtrList.nOptRecordT)
    {
        for (int i =(m_BaciscEventPtrList.nOptRecordH-1);i<m_BaciscEventPtrList.nMaxOptRecord;i++)
        {
            m_operateRecord.nClass = MAKEWORD(temp[1+i*sizeof(OperateRecord)+s],temp[0+i*sizeof(OperateRecord)+s]);

            m_operateRecord.absTime.Lo = MAKEDWORD(MAKEWORD(temp[5+i*sizeof(OperateRecord)+s+2],temp[4+i*sizeof(OperateRecord)+s+2]), MAKEWORD(temp[3+i*sizeof(OperateRecord)+s+2],temp[2+i*sizeof(OperateRecord)+s+2]));
            m_operateRecord.absTime.Hi = MAKEWORD(temp[7+i*sizeof(OperateRecord)+s+2],temp[6+i*sizeof(OperateRecord)+s+2]);


            m_operateRecord.dwDevName =MAKEDWORD(MAKEWORD(temp[11+i*sizeof(OperateRecord)+s+4],temp[10+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[9+i*sizeof(OperateRecord)+s+4],temp[8+i*sizeof(OperateRecord)+s+4]));
            m_operateRecord.dwOperator =MAKEDWORD(MAKEWORD(temp[15+i*sizeof(OperateRecord)+s+4],temp[14+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[13+i*sizeof(OperateRecord)+s+4],temp[12+i*sizeof(OperateRecord)+s+4]));
            m_operateRecord.dwValue =MAKEDWORD(MAKEWORD(temp[19+i*sizeof(OperateRecord)+s+4],temp[18+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[17+i*sizeof(OperateRecord)+s+4],temp[16+i*sizeof(OperateRecord)+s+4]));
            m_operateRecord.dwAttr =MAKEDWORD(MAKEWORD(temp[23+i*sizeof(OperateRecord)+s+4],temp[22+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[21+i*sizeof(OperateRecord)+s+4],temp[20+i*sizeof(OperateRecord)+s+4]));
            OperateRecList.append(m_operateRecord);
        }
        for (int i =0;i<(m_BaciscEventPtrList.nOptRecordT-1);i++)
        {
            m_operateRecord.nClass = MAKEWORD(temp[1+i*sizeof(OperateRecord)+s],temp[0+i*sizeof(OperateRecord)+s]);

            m_operateRecord.absTime.Lo = MAKEDWORD(MAKEWORD(temp[5+i*sizeof(OperateRecord)+s+2],temp[4+i*sizeof(OperateRecord)+s+2]), MAKEWORD(temp[3+i*sizeof(OperateRecord)+s+2],temp[2+i*sizeof(OperateRecord)+s+2]));
            m_operateRecord.absTime.Hi = MAKEWORD(temp[7+i*sizeof(OperateRecord)+s+2],temp[6+i*sizeof(OperateRecord)+s+2]);


            m_operateRecord.dwDevName =MAKEDWORD(MAKEWORD(temp[11+i*sizeof(OperateRecord)+s+4],temp[10+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[9+i*sizeof(OperateRecord)+s+4],temp[8+i*sizeof(OperateRecord)+s+4]));
            m_operateRecord.dwOperator =MAKEDWORD(MAKEWORD(temp[15+i*sizeof(OperateRecord)+s+4],temp[14+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[13+i*sizeof(OperateRecord)+s+4],temp[12+i*sizeof(OperateRecord)+s+4]));
            m_operateRecord.dwValue =MAKEDWORD(MAKEWORD(temp[19+i*sizeof(OperateRecord)+s+4],temp[18+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[17+i*sizeof(OperateRecord)+s+4],temp[16+i*sizeof(OperateRecord)+s+4]));
            m_operateRecord.dwAttr =MAKEDWORD(MAKEWORD(temp[23+i*sizeof(OperateRecord)+s+4],temp[22+i*sizeof(OperateRecord)+s+4]), MAKEWORD(temp[21+i*sizeof(OperateRecord)+s+4],temp[20+i*sizeof(OperateRecord)+s+4]));
            OperateRecList.append(m_operateRecord);
        }
    }

}
void  CModuleObj::ReversBasicEventPtr(char* data)
{
    m_BaciscEventPtrList.nMaxSOE = MAKEWORD(data[1],data[0]);
    m_BaciscEventPtrList.nSOET = MAKEWORD(data[3],data[2]);
    m_BaciscEventPtrList.nSOEH = MAKEWORD(data[5],data[4]);
    m_BaciscEventPtrList.nMaxOptRecord = MAKEWORD(data[7],data[6]);
    m_BaciscEventPtrList.nOptRecordT = MAKEWORD(data[9],data[8]);
    m_BaciscEventPtrList.nOptRecordH = MAKEWORD(data[11],data[10]);
    for (int i =0;i<7;i++)
    {
        m_BaciscEventPtrList.Rsv[i]=MAKEWORD(data[13+i*sizeof(WORD)],data[12+i*sizeof(WORD)]);
    }

}
void  CModuleObj::analysisRelayeventFile()
{
    if (AlarmEventList.size()!=0)
    {
        AlarmEventList.clear();
    }
    if (RelayEventList.size()!=0)
    {
        RelayEventList.clear();
    }

    QString name = moduleFilePath +"/Relayevent.dat";
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        if (QMessageBox::warning(0, QObject::tr("Warnning"), QObject::tr("Open local Relayevent.dat false!"),
                                 QMessageBox::Ok, QMessageBox::Cancel) == QMessageBox::Ok)

            return;
    }

    char temp[0XFFFFF];
    file.seek(0);
    file.read(temp, file.size ());
    file.close();
    m_RelayEvetntHear =ReversFileHead(temp);
    ReversRelayEventPrt(&temp[sizeof(TFileHead)]);
    int s = sizeof(TFileHead);
    s+=sizeof(TRelayEventPtrList);
    KF13_ReadRelayEvent(&temp[s]);

    s+=512*128;
    KF13_ReadAlarmEvent(&temp[s]);



}
void  CModuleObj::ReversRelayEventPrt(char* data)
{
    m_RelayEventPtrList.nMaxRalayAction = MAKEWORD(data[1],data[0]);
    m_RelayEventPtrList.nRelayActionT = MAKEWORD(data[3],data[2]);
    m_RelayEventPtrList.nRelayActionH = MAKEWORD(data[5],data[4]);
    m_RelayEventPtrList.nRelayActionLEDR = MAKEWORD(data[7],data[6]);
    m_RelayEventPtrList.nRelayActionNet1R = MAKEWORD(data[9],data[8]);
    m_RelayEventPtrList.nRelayActionNet2R = MAKEWORD(data[11],data[10]);
    m_RelayEventPtrList.nMaxRalayAlarm = MAKEWORD(data[13],data[12]);
    m_RelayEventPtrList.nRelayAlarmT = MAKEWORD(data[15],data[14]);
    m_RelayEventPtrList.nRelayAlarmH = MAKEWORD(data[17],data[16]);
    m_RelayEventPtrList.nRelayAlarmLEDR = MAKEWORD(data[19],data[18]);
    m_RelayEventPtrList.nRelayAlarmNet1R = MAKEWORD(data[21],data[20]);
    m_RelayEventPtrList.nRelayAlarmNet2R = MAKEWORD(data[23],data[22]);
    m_RelayEventPtrList.nDistCnt = MAKEWORD(data[25],data[24]);
    for (int i =0;i<7;i++)
    {
        m_RelayEventPtrList.Rsv[i]= MAKEWORD(data[27+i*sizeof(WORD)],data[26+i*sizeof(WORD)]);
    }
}
void  CModuleObj::KF65_ReadAlarmEvent(char* data)
{
    TAlarmEventStruct m_AlarmEvent;
    memset(m_AlarmEvent.TAlarmEvent.FD_vector,0,50*sizeof(FD_struct));
    DWORD dstr;
    if (m_RelayEventPtrList.nRelayAlarmH<m_RelayEventPtrList.nRelayAlarmT)
    {
        for (int i =0;i<m_RelayEventPtrList.nRelayAlarmT;i++)
        {
            m_AlarmEvent.nSection	=MAKEWORD(data[1+i*224],data[0+i*224]);
            m_AlarmEvent.wFaultNo	=MAKEWORD(data[3+i*224],data[2+i*224]);
            m_AlarmEvent.TAlarmEvent.nINF = MAKEWORD(data[5+i*224],data[4+i*224]);
            m_AlarmEvent.TAlarmEvent.bStatus = MAKEWORD(data[7+i*224],data[6+i*224]);
            m_AlarmEvent.TAlarmEvent.FD_Num =  MAKEWORD(data[9+i*224],data[8+i*224]);
            m_AlarmEvent.TAlarmEvent.stTime.Hi = MAKEWORD(data[11+i*224],data[10+i*224]);
            m_AlarmEvent.TAlarmEvent.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*224],data[14+i*224]), MAKEWORD(data[13+i*224],data[12+i*224]));



            for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
            {
                m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[16+i*224+j*6],data[17+i*224+j*6]);
                dstr = (MAKEDWORD(MAKEWORD(data[18+i*224+j*6],data[19+i*224+j*6]), MAKEWORD(data[20+i*224+j*6],data[21+i*224+j*6])));

                float *dstrtemp;
                dstrtemp=(float*)&dstr;

                m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *dstrtemp;
            }
            AlarmEventList.append(m_AlarmEvent);
        }
    }else if (m_RelayEventPtrList.nRelayAlarmH>m_RelayEventPtrList.nRelayAlarmT)
    {
        for (int i =(m_RelayEventPtrList.nRelayAlarmH-1);i<m_RelayEventPtrList.nMaxRalayAlarm;i++)
        {
            m_AlarmEvent.nSection	=MAKEWORD(data[1+i*224],data[0+i*224]);
            m_AlarmEvent.wFaultNo	=MAKEWORD(data[3+i*224],data[2+i*224]);
            m_AlarmEvent.TAlarmEvent.nINF = MAKEWORD(data[5+i*224],data[4+i*224]);
            m_AlarmEvent.TAlarmEvent.bStatus = MAKEWORD(data[7+i*224],data[6+i*224]);
            m_AlarmEvent.TAlarmEvent.FD_Num =  MAKEWORD(data[9+i*224],data[8+i*224]);
            m_AlarmEvent.TAlarmEvent.stTime.Hi = MAKEWORD(data[11+i*224],data[10+i*224]);
            m_AlarmEvent.TAlarmEvent.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*224],data[14+i*224]), MAKEWORD(data[13+i*224],data[12+i*224]));
            for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
            {
                m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[16+i*224+j*6],data[17+i*224+j*6]);
                dstr = (MAKEDWORD(MAKEWORD(data[18+i*224+j*6],data[19+i*224+j*6]), MAKEWORD(data[20+i*224+j*6],data[21+i*224+j*6])));

                float *dstrtemp;
                dstrtemp=(float*)&dstr;

                m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *dstrtemp;
            }
            AlarmEventList.append(m_AlarmEvent);
        }
        for (int i =0;i<(m_RelayEventPtrList.nRelayAlarmT-1);i++)
        {
            m_AlarmEvent.nSection	=MAKEWORD(data[1+i*224],data[0+i*224]);
            m_AlarmEvent.wFaultNo	=MAKEWORD(data[3+i*224],data[2+i*224]);
            m_AlarmEvent.TAlarmEvent.nINF = MAKEWORD(data[5+i*224],data[4+i*224]);
            m_AlarmEvent.TAlarmEvent.bStatus = MAKEWORD(data[7+i*224],data[6+i*224]);
            m_AlarmEvent.TAlarmEvent.FD_Num =  MAKEWORD(data[9+i*224],data[8+i*224]);
            m_AlarmEvent.TAlarmEvent.stTime.Hi = MAKEWORD(data[11+i*224],data[10+i*224]);
            m_AlarmEvent.TAlarmEvent.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*224],data[14+i*224]), MAKEWORD(data[13+i*224],data[12+i*224]));
            for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
            {
                m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[16+i*224+j*6],data[17+i*224+j*6]);
                dstr = (MAKEDWORD(MAKEWORD(data[18+i*224+j*6],data[19+i*224+j*6]), MAKEWORD(data[20+i*224+j*6],data[21+i*224+j*6])));

                float *dstrtemp;
                dstrtemp=(float*)&dstr;

                m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *dstrtemp;
            }
            AlarmEventList.append(m_AlarmEvent);
        }
    }
}
void  CModuleObj::KF65_ReadRelayEvent(char* data)
{
    TRelayEventStruct m_RelayEvent;
    TRelayEventHead   m_RelayEventRep;
    memset(m_RelayEventRep.FD_vector,0,sizeof(FD_struct)*50);
    m_RelayEvent.RelayEventVect.clear();
    int offset;
    if (m_RelayEventPtrList.nRelayActionH<m_RelayEventPtrList.nRelayActionT)
    {

        for (int i =0;i<m_RelayEventPtrList.nRelayActionT;i++)
        {
            m_RelayEvent.nSection = MAKEWORD(data[1+i*512],data[0+i*512]);
            m_RelayEvent.wFaultNo = MAKEWORD(data[3+i*512],data[2+i*512]);
            offset =0;
            DWORD dstr;
            m_RelayEvent.RelayEventVect.clear();
            for (int j =0;j<m_RelayEvent.nSection;j++)
            {

                m_RelayEventRep.nINF = MAKEWORD(data[5+i*512+offset],data[4+i*512+offset]);
                m_RelayEventRep.bStatus = MAKEWORD(data[7+i*512+offset],data[6+i*512+offset]);
                m_RelayEventRep.FD_Num = MAKEWORD(data[9+i*512+offset],data[8+i*512+offset]);
                m_RelayEventRep.stTime.Hi = MAKEWORD(data[11+i*512+offset],data[10+i*512+offset]);
                m_RelayEventRep.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*512+offset],data[14+i*512+offset]), MAKEWORD(data[13+i*512+offset],data[12+i*512+offset]));


                for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                {
                    m_RelayEventRep.FD_vector[m].nFDIndex = MAKEWORD(data[16+i*512+offset+m*6],data[17+i*512+offset+m*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[18+i*512+offset+m*6],data[19+i*512+offset+m*6]), MAKEWORD(data[20+i*512+offset+m*6],data[21+i*512+offset+m*6])));
                    float *dstrtemp;
                    dstrtemp=(float*)&dstr;
                    m_RelayEventRep.FD_vector[m].fFDdata = *dstrtemp;

                }
                offset += m_RelayEventRep.FD_Num*6+12;
                m_RelayEvent.RelayEventVect.append(m_RelayEventRep);
            }
            RelayEventList.append(m_RelayEvent);


        }
    }else if (m_RelayEventPtrList.nRelayActionT<m_RelayEventPtrList.nRelayActionH)
    {

        for (int i =(m_RelayEventPtrList.nRelayActionH-1);i<m_RelayEventPtrList.nMaxRalayAction;i++)
        {
            m_RelayEvent.nSection = MAKEWORD(data[1+i*512],data[0+i*512]);
            m_RelayEvent.wFaultNo = MAKEWORD(data[3+i*512],data[2+i*512]);
            m_RelayEvent.RelayEventVect.clear();
            offset =0;
            DWORD dstr;
            for (int j =0;j<m_RelayEvent.nSection;j++)
            {
                m_RelayEventRep.nINF = MAKEWORD(data[5+i*512+offset],data[4+i*512+offset]);
                m_RelayEventRep.bStatus = MAKEWORD(data[7+i*512+offset],data[6+i*512+offset]);
                m_RelayEventRep.FD_Num = MAKEWORD(data[9+i*512+offset],data[8+i*512+offset]);
                m_RelayEventRep.stTime.Hi = MAKEWORD(data[11+i*512+offset],data[10+i*512+offset]);
                m_RelayEventRep.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*512+offset],data[14+i*512+offset]), MAKEWORD(data[13+i*512+offset],data[12+i*512+offset]));


                for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                {
                    m_RelayEventRep.FD_vector[m].nFDIndex = MAKEWORD(data[16+i*512+offset+m*6],data[17+i*512+offset+m*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[18+i*512+offset+m*6],data[19+i*512+offset+m*6]), MAKEWORD(data[20+i*512+offset+m*6],data[21+i*512+offset+m*6])));
                    float *dstrtemp;
                    dstrtemp=(float*)&dstr;
                    m_RelayEventRep.FD_vector[m].fFDdata = *dstrtemp;

                }
                offset += m_RelayEventRep.FD_Num*6+12;
                m_RelayEvent.RelayEventVect.append(m_RelayEventRep);
            }
            RelayEventList.append(m_RelayEvent);


        }
        for (int i =0;i<(m_RelayEventPtrList.nRelayActionT-1);i++)
        {
            m_RelayEvent.nSection = MAKEWORD(data[1+i*512],data[0+i*512]);
            m_RelayEvent.wFaultNo = MAKEWORD(data[3+i*512],data[2+i*512]);
            m_RelayEvent.RelayEventVect.clear();
            offset =0;
            DWORD dstr;
            for (int j =0;j<m_RelayEvent.nSection;j++)
            {
                m_RelayEventRep.nINF = MAKEWORD(data[5+i*512+offset],data[4+i*512+offset]);
                m_RelayEventRep.bStatus = MAKEWORD(data[7+i*512+offset],data[6+i*512+offset]);
                m_RelayEventRep.FD_Num = MAKEWORD(data[9+i*512+offset],data[8+i*512+offset]);
                m_RelayEventRep.stTime.Hi = MAKEWORD(data[11+i*512+offset],data[10+i*512+offset]);
                m_RelayEventRep.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*512+offset],data[14+i*512+offset]), MAKEWORD(data[13+i*512+offset],data[12+i*512+offset]));


                for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                {
                    m_RelayEventRep.FD_vector[m].nFDIndex = MAKEWORD(data[16+i*512+offset+m*6],data[17+i*512+offset+m*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[18+i*512+offset+m*6],data[19+i*512+offset+m*6]), MAKEWORD(data[20+i*512+offset+m*6],data[21+i*512+offset+m*6])));
                    float *dstrtemp;
                    dstrtemp=(float*)&dstr;
                    m_RelayEventRep.FD_vector[m].fFDdata = *dstrtemp;

                }
                offset += m_RelayEventRep.FD_Num*6+12;
                m_RelayEvent.RelayEventVect.append(m_RelayEventRep);
            }
            RelayEventList.append(m_RelayEvent);


        }
    }



}
void  CModuleObj::KF13_ReadAlarmEvent(char* data)
{
    TAlarmEventStruct m_AlarmEvent;
    memset(m_AlarmEvent.TAlarmEvent.FD_vector,0,50*sizeof(FD_struct));
    DWORD dstr;
    if (m_RelayEventPtrList.nRelayAlarmH<m_RelayEventPtrList.nRelayAlarmT)
    {
        for (int i =0;i<m_RelayEventPtrList.nRelayAlarmT;i++)
        {
            m_AlarmEvent.nSection	=MAKEWORD(data[1+i*128],data[0+i*128]);
            m_AlarmEvent.wFaultNo	=MAKEWORD(data[3+i*128],data[2+i*128]);
            m_AlarmEvent.TAlarmEvent.nINF = MAKEWORD(data[5+i*128],data[4+i*128]);
            m_AlarmEvent.TAlarmEvent.bStatus = MAKEWORD(data[7+i*128],data[6+i*128]);
            m_AlarmEvent.TAlarmEvent.FD_Num =  MAKEWORD(data[9+i*128],data[8+i*128]);
            m_AlarmEvent.TAlarmEvent.stTime.Hi = MAKEWORD(data[11+i*128],data[10+i*128]);
            m_AlarmEvent.TAlarmEvent.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*128],data[14+i*128]), MAKEWORD(data[13+i*128],data[12+i*128]));



            for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
            {
                m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[16+i*128+j*6],data[17+i*128+j*6]);
                dstr = (MAKEDWORD(MAKEWORD(data[18+i*128+j*6],data[19+i*128+j*6]), MAKEWORD(data[20+i*128+j*6],data[21+i*128+j*6])));
                float *dstrtemp;
                dstrtemp=(float*)&dstr;
                m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *dstrtemp;
            }
            AlarmEventList.append(m_AlarmEvent);
        }
    }else if (m_RelayEventPtrList.nRelayAlarmH>m_RelayEventPtrList.nRelayAlarmT)
    {
        for (int i =(m_RelayEventPtrList.nRelayAlarmH-1);i<m_RelayEventPtrList.nMaxRalayAlarm;i++)
        {
            m_AlarmEvent.nSection	=MAKEWORD(data[1+i*128],data[0+i*128]);
            m_AlarmEvent.wFaultNo	=MAKEWORD(data[3+i*128],data[2+i*128]);
            m_AlarmEvent.TAlarmEvent.nINF = MAKEWORD(data[5+i*128],data[4+i*128]);
            m_AlarmEvent.TAlarmEvent.bStatus = MAKEWORD(data[7+i*128],data[6+i*128]);
            m_AlarmEvent.TAlarmEvent.FD_Num =  MAKEWORD(data[9+i*128],data[8+i*128]);
            m_AlarmEvent.TAlarmEvent.stTime.Hi = MAKEWORD(data[11+i*128],data[10+i*128]);
            m_AlarmEvent.TAlarmEvent.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*128],data[14+i*128]), MAKEWORD(data[13+i*128],data[12+i*128]));
            for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
            {
                m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[16+i*128+j*6],data[17+i*128+j*6]);
                dstr = (MAKEDWORD(MAKEWORD(data[18+i*128+j*6],data[19+i*128+j*6]), MAKEWORD(data[20+i*128+j*6],data[21+i*128+j*6])));
                float *dstrtemp;
                dstrtemp=(float*)&dstr;
                m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *dstrtemp;
            }
            AlarmEventList.append(m_AlarmEvent);
        }
        for (int i =0;i<(m_RelayEventPtrList.nRelayAlarmT-1);i++)
        {
            m_AlarmEvent.nSection	=MAKEWORD(data[1+i*128],data[0+i*128]);
            m_AlarmEvent.wFaultNo	=MAKEWORD(data[3+i*128],data[2+i*128]);
            m_AlarmEvent.TAlarmEvent.nINF = MAKEWORD(data[5+i*128],data[4+i*128]);
            m_AlarmEvent.TAlarmEvent.bStatus = MAKEWORD(data[7+i*128],data[6+i*128]);
            m_AlarmEvent.TAlarmEvent.FD_Num =  MAKEWORD(data[9+i*128],data[8+i*128]);
            m_AlarmEvent.TAlarmEvent.stTime.Hi = MAKEWORD(data[11+i*128],data[10+i*128]);
            m_AlarmEvent.TAlarmEvent.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*128],data[14+i*128]), MAKEWORD(data[13+i*128],data[12+i*128]));
            for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
            {
                m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[16+i*128+j*6],data[17+i*128+j*6]);
                dstr = (MAKEDWORD(MAKEWORD(data[18+i*128+j*6],data[19+i*128+j*6]), MAKEWORD(data[20+i*128+j*6],data[21+i*128+j*6])));
                float *dstrtemp;
                dstrtemp=(float*)&dstr;
                m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *dstrtemp;
            }
            AlarmEventList.append(m_AlarmEvent);
        }
    }
}
void  CModuleObj::KF13_ReadRelayEvent(char* data)
{
    TRelayEventStruct m_RelayEvent;
    TRelayEventHead   m_RelayEventRep;
    memset(m_RelayEventRep.FD_vector,0,sizeof(FD_struct)*50);
    m_RelayEvent.RelayEventVect.clear();
    int offset;
    if (m_RelayEventPtrList.nRelayActionH<m_RelayEventPtrList.nRelayActionT)
    {

        for (int i =0;i<m_RelayEventPtrList.nRelayActionT;i++)
        {
            m_RelayEvent.nSection = MAKEWORD(data[1+i*512],data[0+i*512]);
            m_RelayEvent.wFaultNo = MAKEWORD(data[3+i*512],data[2+i*512]);
            offset =0;
            DWORD dstr;
            m_RelayEvent.RelayEventVect.clear();
            for (int j =0;j<m_RelayEvent.nSection;j++)
            {

                m_RelayEventRep.nINF = MAKEWORD(data[5+i*512+offset],data[4+i*512+offset]);
                m_RelayEventRep.bStatus = MAKEWORD(data[7+i*512+offset],data[6+i*512+offset]);
                m_RelayEventRep.FD_Num = MAKEWORD(data[9+i*512+offset],data[8+i*512+offset]);
                m_RelayEventRep.stTime.Hi = MAKEWORD(data[11+i*512+offset],data[10+i*512+offset]);
                m_RelayEventRep.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*512+offset],data[14+i*512+offset]), MAKEWORD(data[13+i*512+offset],data[12+i*512+offset]));


                for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                {
                    m_RelayEventRep.FD_vector[m].nFDIndex = MAKEWORD(data[16+i*512+offset+m*6],data[17+i*512+offset+m*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[18+i*512+offset+m*6],data[19+i*512+offset+m*6]), MAKEWORD(data[20+i*512+offset+m*6],data[21+i*512+offset+m*6])));
                    float *dstrtemp;
                    dstrtemp=(float*)&dstr;
                    m_RelayEventRep.FD_vector[m].fFDdata = *dstrtemp;

                }
                offset += m_RelayEventRep.FD_Num*6+12;
                m_RelayEvent.RelayEventVect.append(m_RelayEventRep);
            }
            RelayEventList.append(m_RelayEvent);


        }
    }else if (m_RelayEventPtrList.nRelayActionT<m_RelayEventPtrList.nRelayActionH)
    {

        for (int i =(m_RelayEventPtrList.nRelayActionH-1);i<m_RelayEventPtrList.nMaxRalayAction;i++)
        {
            m_RelayEvent.nSection = MAKEWORD(data[1+i*512],data[0+i*512]);
            m_RelayEvent.wFaultNo = MAKEWORD(data[3+i*512],data[2+i*512]);
            m_RelayEvent.RelayEventVect.clear();
            offset =0;
            DWORD dstr;
            for (int j =0;j<m_RelayEvent.nSection;j++)
            {
                m_RelayEventRep.nINF = MAKEWORD(data[5+i*512+offset],data[4+i*512+offset]);
                m_RelayEventRep.bStatus = MAKEWORD(data[7+i*512+offset],data[6+i*512+offset]);
                m_RelayEventRep.FD_Num = MAKEWORD(data[9+i*512+offset],data[8+i*512+offset]);
                m_RelayEventRep.stTime.Hi = MAKEWORD(data[11+i*512+offset],data[10+i*512+offset]);
                m_RelayEventRep.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*512+offset],data[14+i*512+offset]), MAKEWORD(data[13+i*512+offset],data[12+i*512+offset]));


                for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                {
                    m_RelayEventRep.FD_vector[m].nFDIndex = MAKEWORD(data[16+i*512+offset+m*6],data[17+i*512+offset+m*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[18+i*512+offset+m*6],data[19+i*512+offset+m*6]), MAKEWORD(data[20+i*512+offset+m*6],data[21+i*512+offset+m*6])));
                    float *dstrtemp;
                    dstrtemp=(float*)&dstr;
                    m_RelayEventRep.FD_vector[m].fFDdata = *dstrtemp;

                }
                offset += m_RelayEventRep.FD_Num*6+12;
                m_RelayEvent.RelayEventVect.append(m_RelayEventRep);
            }
            RelayEventList.append(m_RelayEvent);


        }
        for (int i =0;i<(m_RelayEventPtrList.nRelayActionT-1);i++)
        {
            m_RelayEvent.nSection = MAKEWORD(data[1+i*512],data[0+i*512]);
            m_RelayEvent.wFaultNo = MAKEWORD(data[3+i*512],data[2+i*512]);
            m_RelayEvent.RelayEventVect.clear();
            offset =0;
            DWORD dstr;
            for (int j =0;j<m_RelayEvent.nSection;j++)
            {
                m_RelayEventRep.nINF = MAKEWORD(data[5+i*512+offset],data[4+i*512+offset]);
                m_RelayEventRep.bStatus = MAKEWORD(data[7+i*512+offset],data[6+i*512+offset]);
                m_RelayEventRep.FD_Num = MAKEWORD(data[9+i*512+offset],data[8+i*512+offset]);
                m_RelayEventRep.stTime.Hi = MAKEWORD(data[11+i*512+offset],data[10+i*512+offset]);
                m_RelayEventRep.stTime.Lo = MAKEDWORD(MAKEWORD(data[15+i*512+offset],data[14+i*512+offset]), MAKEWORD(data[13+i*512+offset],data[12+i*512+offset]));


                for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                {
                    m_RelayEventRep.FD_vector[m].nFDIndex = MAKEWORD(data[16+i*512+offset+m*6],data[17+i*512+offset+m*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[18+i*512+offset+m*6],data[19+i*512+offset+m*6]), MAKEWORD(data[20+i*512+offset+m*6],data[21+i*512+offset+m*6])));
                    float *dstrtemp;
                    dstrtemp=(float*)&dstr;
                    m_RelayEventRep.FD_vector[m].fFDdata = *dstrtemp;

                }
                offset += m_RelayEventRep.FD_Num*6+12;
                m_RelayEvent.RelayEventVect.append(m_RelayEventRep);
            }
            RelayEventList.append(m_RelayEvent);


        }
    }



}
T65_TRelayDataTable CModuleObj::T65_ReversRelayDataTable(char* data)
{
    T65_TRelayDataTable sample;
    sample.nSW = MAKEWORD(data[1],data[0]);
    sample.nCFG = MAKEWORD(data[3],data[2]);
    sample.nSET = MAKEWORD(data[5],data[4]);
    sample.nSETArea = MAKEWORD(data[7],data[6]);
    sample.nSETAreaCur = MAKEWORD(data[9],data[8]);
    sample.nSETAreaCurB = MAKEWORD(data[11],data[10]);
    sample.nSystemSET = MAKEWORD(data[13],data[12]);
    sample.nRT = MAKEWORD(data[15],data[14]);
    sample.nCF = MAKEWORD(data[17],data[16]);
    for (int i =0;i<7;i++)
    {
        sample.Rsv[i]= MAKEWORD(data[19+i*2],data[18+i*2]);
    }


    return sample;
}
QString CModuleObj::GetAIName(int index,bool *ok)
{
    int count =0;
    QString str="";

    if((!m_bFinishLoadTrans))
        return str;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wAICount)
    {
        *ok =false;
        return str;
    }
    QByteArray byte;
    //    str =QString(NameDataList.at(index+count).name);
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetBIName(int index,bool *ok)
{
    int count =0;
    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;


    if(index<0)
    {
        *ok =false;

        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;

        return str;
    }
    if (index>=m_TNameConfTable.wBICount)
    {
        *ok =false;

        return str;
    }

    //if ((NameDataList.at(index+count).Rsv[0] & 0x1) == 0)
    if (NameDataList.at(index+count).Rsv[0]!=0)
    {

        *ok =false;
        return str;
    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetDBIName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wDBICount)
    {
        *ok =false;
        return str;
    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetCIName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wDBICount;

    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wCICount)
    {
        *ok =false;
        return str;
    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetBOName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wBOCount)
    {
        *ok =false;
        return str;
    }
//    if ((NameDataList.at(index+count).Rsv[0] & 0x1) == 0)
//    {
//        *ok =false;
//        return str;
//    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetInChannelName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wInChannelCount)
    {
        *ok =false;
        return str;
    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}

QString CModuleObj::GetOutChannelName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wOutChannelCount)
    {
        *ok =false;
        return str;
    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetRMName(int index,bool *ok)
{
    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    int count =0;
    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wRMCount)
    {
        *ok =false;
        return str;
    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}




QString CModuleObj::GetTCName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    count +=m_TNameConfTable.wRMCount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wTCCount)
    {
        *ok =false;
        return str;
    }
//    if ((NameDataList.at(index+count).Rsv[0] & 0x1) == 0)
//    {
//        *ok =false;
//        return str;
//    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetAIChannelName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    count +=m_TNameConfTable.wRMCount;
    count +=m_TNameConfTable.wTCCount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wAnalogChannelCount)
    {
        *ok =false;
        return str;
    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetDIChannelName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    count +=m_TNameConfTable.wRMCount;
    count +=m_TNameConfTable.wTCCount;
    count +=m_TNameConfTable.wAnalogChannelCount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wDigitalChannelCount)
    {
        *ok =false;
        return str;
    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetSystemSETName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    count +=m_TNameConfTable.wRMCount;
    count +=m_TNameConfTable.wTCCount;
    count +=m_TNameConfTable.wAnalogChannelCount;
    count +=m_TNameConfTable.wDigitalChannelCount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wSystemSETCount)
    {
        *ok =false;
        return str;
    }

    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}

QString CModuleObj::GetReportName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    count +=m_TNameConfTable.wRMCount;
    count +=m_TNameConfTable.wTCCount;
    count +=m_TNameConfTable.wAnalogChannelCount;
    count +=m_TNameConfTable.wDigitalChannelCount;
    count +=m_TNameConfTable.wSystemSETCount;

    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wReportCount)
    {
        *ok =false;
        return str;
    }
//    if ((NameDataList.at(index+count).Rsv[0] & 0x1) == 0)
//    {
//        *ok =false;
//        return str;
//    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}


QString CModuleObj::GetDOGOName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    count +=m_TNameConfTable.wRMCount;
    count +=m_TNameConfTable.wTCCount;
    count +=m_TNameConfTable.wAnalogChannelCount;
    count +=m_TNameConfTable.wDigitalChannelCount;
    count +=m_TNameConfTable.wSystemSETCount;
    count +=m_TNameConfTable.wReportCount;


    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wDOGOCount)
    {
        *ok =false;
        return str;
    }
//    if ((NameDataList.at(index+count).Rsv[0] & 0x1) == 0)
//    {
//        *ok =false;
//        return str;
//    }
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetVLEDName(int index,bool *ok)
{
    int count =0;

    QString str="";
    if((!m_bFinishLoadTrans))
        return str;

    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    count +=m_TNameConfTable.wRMCount;
    count +=m_TNameConfTable.wTCCount;
    count +=m_TNameConfTable.wAnalogChannelCount;
    count +=m_TNameConfTable.wDigitalChannelCount;
    count +=m_TNameConfTable.wSystemSETCount;
    count +=m_TNameConfTable.wReportCount;
    count +=m_TNameConfTable.wDOGOCount;


    if(index<0)
    {
        *ok =false;
        return str;
    }
    if ((index+count)>=NameDataList.size())
    {
        *ok =false;
        return str;
    }
    if (index>=m_TNameConfTable.wVLEDCount)
    {
        *ok =false;
        return str;
    }
//    if ((NameDataList.at(index+count).Rsv[0] & 0x1) == 0)
//    {
//        *ok =false;
//        return str;
//    }


    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}

TBILCConfigPara CModuleObj::ReversBILCConfigParaaTable(char *data)
{
    TBILCConfigPara table;
    table.wQnBIcount=MAKEWORD(data[1],data[0]);
    table.wQnLCcount=MAKEWORD(data[3],data[2]);
    table.wQnMapcount=MAKEWORD(data[5],data[4]);
    return table;
}

HMIBIConfigPara* CModuleObj::ReversHMIBIConfigPara(char* data)
{
    HMIBIConfigPara *sample = new HMIBIConfigPara;

    sample->wQn = MAKEWORD(data[1],data[0]);
    sample->wQnNO = MAKEWORD(data[3],data[2]);
    sample->wQnOFF = MAKEWORD(data[5],data[4]);
    return sample;
}

HMILCConfigPara* CModuleObj::ReversHMILCConfigPara(char* data)
{
    HMILCConfigPara *sample = new HMILCConfigPara;

    sample->wQn = MAKEWORD(data[1],data[0]);
    sample->wQnClose = MAKEWORD(data[3],data[2]);
    sample->wQnTrip = MAKEWORD(data[5],data[4]);

    return sample;
}

HMIBILCConfigMap* CModuleObj::ReversBILCConfigMap(char* data)
{

    HMIBILCConfigMap *sample = new HMIBILCConfigMap;

    memset(sample->str,0,8);
    memcpy(sample->str,data,8);

    sample->wQn=MAKEWORD(data[9],data[8]);

    return sample;
}


int  CModuleObj::GetCFGMaxReduceMin(int row)
{
    iCFGMaxReduceMin=0;

    if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
    {

     int location= KF130_SETList.length()-KF130_configWordList.length()+row-1;
    //防止溢出
     if(location<0)
         return 0;
     if(location>KF130_SETList.length())
         return 0;

    int max=QString::number(KF130_SETList.at(location).fMaxValue, 'f', KF130_SETList.at(location).wDec).toInt();
    int min=QString::number(KF130_SETList.at(location).fMinValue, 'f', KF130_SETList.at(location).wDec).toInt();

    iCFGMaxReduceMin=max-min;

    }


    return iCFGMaxReduceMin;
}

DWORD CModuleObj::GetVersion()
{

    QString strTemp;
    QString ver1;
    QString ver2;


    ver2=QString(("%1")).arg(LOWORD(wVersion), 4, 16,QLatin1Char('0')).toUpper();
    ver1 =QString(("%1")).arg(HIBYTE(wVersion), 4, 16,QLatin1Char('0')).toUpper();


    strTemp = QString(("%1%2"))
            .arg(ver1)
            .arg(ver2);
    if(strTemp.startsWith("FF"))
    {
        strTemp.replace(0,2,"");
    }


    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]=="V1")
        return 1;


    return strTemp.toInt();
}

int  CModuleObj::GetSetCount()
{
    if(moduleobject->GetVersion()>MIN_SETTING_CFG_VERSION)
    {
        return m_T130_RelayDispTable.wSETCount-m_T130_RelayDispTable.wConfigWordCount;
    }
    else
    {
        return m_T130_RelayDispTable.wSETCount;
    }
}



