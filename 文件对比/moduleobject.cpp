#include "QtGui"
#include "moduleobject.h"


CModuleObj::CModuleObj()
{
    MainOS_name="/Main.os";
}

CModuleObj::~CModuleObj()
{
}

void CModuleObj::setModulePath(QString strPath)
{
    moduleFilePath = strPath;
}

bool CModuleObj::updateModuleObejct(QString strPath)
{
    memset(&m_TParaDispTable, 0, sizeof(TParaDispTable));
    memset(&m_ParaConfigTable, 0, sizeof(TParaConfigTable));
    memset(&m_T130_RelayDispTable, 0, sizeof(T130_RelayDispTable));
    memset(&m_T650_RelayDispTable, 0, sizeof(T650_RelayDispTable));
    memset(&m_Pub_RelayDispTable, 0, sizeof(Pub_RelayDispTable));
    memset(&m_TParaDispTable, 0, sizeof(TParaDispTable));
    memset(&m_TBasicConfig, 0, sizeof(TBasicConfig));
    memset(&m_TNameConfTable, 0, sizeof(TNameConfigTable));
    setModulePath(strPath);
#ifdef INTERNATIONAL
    QString name = moduleFilePath +MainOS_name;
    QFile file1(name);
    clearAllList();
    if(file1.exists())
    {
        MainOS_Flag=MAINOS;
        analysisMainFile();
    }else
    {
        NoteBox("Error", "Main.os is not exist");
        return false;
    }
#else
    MainOS_Flag=PARAFILE;
    clearAllList();
    analysisParaFile();
    analysisDispFile();
    analysisParaDispFile();
#endif
    analysisBasiceventFile();
    analysisRelayeventFile();
}
void getModuleType(char* dat,int len)
{
    QString str;
    str.append(dat);
    str=str.simplified();
    str=str.trimmed();
    if(str.startsWith("DCP3"))
    {
        if(str.startsWith("DCP3L"))
        {
            iCurrentModuleType =DEV_DCP3L;
        }else
        {
            iCurrentModuleType =DEV_DCP3;
        }
    }else
    {
        iCurrentModuleType =DEV_KF65;
    }
//    if(str==STR_KF1300)
//    {
//        iCurrentModuleType=DEVICE_KF1300;
//    }else if(str==STR_KF1305S)
//    {
//        iCurrentModuleType=DEVICE_KF1300S;
//    }else if(str==STR_KF6500S)
//    {
//        iCurrentModuleType=DEVICE_KF6500S;
//    }else if(str==STR_KF6520)
//    {
//        iCurrentModuleType=DEVICE_KF6520;
//    }else if(str==STR_KF6521)
//    {
//        iCurrentModuleType=DEVICE_KF6521;
//    }else if(str==STR_KF6530)
//    {
//        iCurrentModuleType=DEVICE_KF6530;
//    }else if(str==STR_KF6531)
//    {
//        iCurrentModuleType=DEVICE_KF6531;
//    }else if(str==STR_KF6533)
//    {
//        iCurrentModuleType=DEVICE_KF6533;
//    }else if(str==STR_KF6534)
//    {
//        iCurrentModuleType=DEVICE_KF6534;
//    }else if(str==STR_KF6535)
//    {
//        iCurrentModuleType=DEVICE_KF6535;
//    }else if(str==STR_KF6560)
//    {
//        iCurrentModuleType=DEVICE_KF6560;
//    }else if(str==STR_KF6561)
//    {
//        iCurrentModuleType=DEVICE_KF6561;
//    }else if(str==STR_KF6570)
//    {
//        iCurrentModuleType=DEVICE_KF6570;
//    }else if(str==STR_KF6580)
//    {
//        iCurrentModuleType=DEVICE_KF6580;
//    }else if(str==STR_KF6581)
//    {
//        iCurrentModuleType=DEVICE_KF6581;
//    }
//    else if(str==STR_DCP3)
//    {
//        iCurrentModuleType=DEVICE_KF1300;
//    }
//    else if(str==STR_DCP3L)
//    {
//        iCurrentModuleType=DEVICE_KF1300S;
//    }
}
bool CModuleObj::analysisMainFile()
{
    TFileHead_OS	fileHead;

    QString name = moduleFilePath +"/Main.os";
    MainOS_file.setFileName(name);
    if(!MainOS_file.open(QIODevice::ReadOnly))
    {
        NoteBox("Error", "Open Main.os file failed");
        return false;
    }
    MainOS_file.read((char*)&fileHead, sizeof(TFileHead_OS));
    strCurrentModuleType =QString(fileHead.Version);
    WORD File_Count ;
    MainOS_file.read((char*)&File_Count, sizeof(WORD));
    int iseek=0;
    iseek=sizeof(TFileHead_OS)+sizeof(WORD)+File_Count*sizeof(FILE_LEN);
    QList<FILE_LEN> file_lsit;
    for(int i=0;i<File_Count;i++)
    {
        FILE_LEN m_data;
        MainOS_file.read((char*)&m_data, sizeof(FILE_LEN));
        file_lsit.append(m_data);
    }
    for(int i=0;i<file_lsit.size();i++)
    {
        FILE_LEN m_data=file_lsit.at(i);
        QString file_name =QString(m_data.name);
        if(file_name.compare("ParaConf.dar",Qt::CaseInsensitive)==0)
        {
            analysisParaFile_FromOS(iseek);
        }
        if(file_name.compare("RELAYDISP.DAR",Qt::CaseInsensitive)==0)
        {
            analysisDispFile_FromOS(iseek);
        }
        if(file_name.compare("ParaDisp.DAR",Qt::CaseInsensitive)==0)
        {
            analysisParaDispFile_FromOS(iseek);
        }
        if(file_name.compare("NameDefine.DAR",Qt::CaseInsensitive)==0)
        {
            analysisNameConfFile_FromOS(iseek);
        }
        if(file_name.compare("Relaydata.DAR",Qt::CaseInsensitive)==0)
        {
            analysisDataFile_FromOS(iseek);
        }
        if(file_name.endsWith(".bhs",Qt::CaseInsensitive)==true)
        {
            analysisDataFile_FromOS(iseek);
        }
        if(file_name.endsWith(".dbbhs",Qt::CaseInsensitive)==true)
        {
            Block_Info info;
            info.seek =iseek;
            info.size =m_data.Len;
            Language_map.insert(file_name,info);
            //analysisDBbhsFile_FromOS(iseek,m_data.Len);
        }
        iseek+=m_data.Len;
    }
    MainOS_file.close();
    return true;
}
bool CModuleObj::analysisReportsFile()
{
    TFileHead_OS	fileHead;
    QString name = moduleFilePath +"/Reports.dat";
    Reports_file.setFileName(name);
    if(Reports_file.exists()==false)
    {
        return false;
    }
    if(!Reports_file.open(QIODevice::ReadOnly))
    {
        NoteBox("Error", "Open Reports.dat file failed");
        return false;
    }

    Reports_file.read((char*)&fileHead, sizeof(TFileHead_OS));
    WORD File_Count ;
    Reports_file.read((char*)&File_Count, sizeof(WORD));
    int iseek=0;
    iseek=sizeof(TFileHead_OS)+sizeof(WORD)+File_Count*sizeof(FILE_LEN);
    QList<FILE_LEN> file_lsit;
    for(int i=0;i<File_Count;i++)
    {
        FILE_LEN m_data;
        Reports_file.read((char*)&m_data, sizeof(FILE_LEN));
        file_lsit.append(m_data);
    }
    for(int i=0;i<file_lsit.size();i++)
    {
        FILE_LEN m_data=file_lsit.at(i);
        QString file_name =QString(m_data.name);
        if(file_name.compare("Basicevent.dat",Qt::CaseInsensitive)==0)
        {
            analysisBasiceventFile(iseek,m_data.Len);
        }
        if(file_name.compare("Relayevent.dat",Qt::CaseInsensitive)==0)
        {
            analysisRelayeventFile(iseek,m_data.Len);
        }
        iseek+=m_data.Len;
    }
    Reports_file.close();
    return true;
}

void CModuleObj::analysisParaFile_FromOS(int iseek)
{
    MainOS_file.seek(iseek);
    char temp[256];
    MainOS_file.read(temp, sizeof(TFileHead));
    m_ParaConfFileHead = ReversFileHead(temp);
    char temp1[20];
    memset(temp1,0,20);
    memcpy(temp1,(void*)&m_ParaConfFileHead.sysTime,sizeof(TSYSTIME));
    strCurrentModuleType.clear();
    strCurrentModuleType.append(temp1);
    getModuleType(strCurrentModuleType.toLocal8Bit().data(),VER_MAX_NUM);
    strCurrentDeviceType.clear();
    strCurrentDeviceType =QString::number(m_ParaConfFileHead.wVersion,16);

    if(QString(strCurrentDeviceType.at(0))+QString(strCurrentDeviceType.at(1))!="13")
    {
        if(strCurrentDeviceType.at(2)=='a'||strCurrentDeviceType.at(2)=='b'||strCurrentDeviceType.at(2)=='c')
        {
            strCurrentDeviceType ="KF65"+QString(strCurrentDeviceType.at(0))+QString(strCurrentDeviceType.at(1));
        }else if(strCurrentDeviceType.at(2)=='d'||strCurrentDeviceType.at(2)=='e'||strCurrentDeviceType.at(2)=='f')
        {
            strCurrentDeviceType ="KF65"+strCurrentDeviceType+"S";
        }else
        {
            strCurrentDeviceType ="KF"+strCurrentDeviceType;
        }
    }else
    {
        strCurrentDeviceType ="KF"+strCurrentDeviceType;
    }
    //解析配置表
    MainOS_file.read(temp, sizeof(TParaConfigTable));
    m_ParaConfigTable = ReversParaConfigTable(temp);
    //DAI 数字采样点个数
    for(int i=0;i<m_ParaConfigTable.wDAICount;i++)
    {
        MainOS_file.read(temp,sizeof(TDAIPara));
        DAIList.append(*ReversDAIPara(temp));
    }
    //DI 模拟量采样点个数
    for(WORD i=0;i<m_ParaConfigTable.wDICount;i++)
    {
        MainOS_file.read(temp,sizeof(TDIPara));
        DIList.append(*ReversDIPara(temp));
    }
    if((iCurrentModuleType!=DEV_DCP3)&&(iCurrentModuleType!=DEV_DCP3L))
    {
        for(int i=0;i<m_ParaConfigTable.wAICount;i++)
        {
            MainOS_file.read(temp, sizeof(TAIPara));
            AIList.append(*ReversAIPara(temp));
        }
        //BI
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_BIPara));
            T650_BIPara m_65data =*KF650_ReversBIPara(temp);
            KF650_BIList.append(m_65data);
            Pub_BIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65data);
            Pub_BIList.append(m_data);
        }

        //CI
        for(int i=0;i<m_ParaConfigTable.wCICount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_CIPara));
            T650_CIPara m_65Data;
            m_65Data= *KF650_ReversCIPara(temp);
            KF650_CIList.append(m_65Data);
            Pub_CIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65Data);
            Pub_CIList.append(m_data);
        }
        //BO
        for(int i=0;i<m_ParaConfigTable.wBOCount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_BOPara));
            T650_BOPara m_65Data;
            m_65Data= *KF650_ReversBOPara(temp);
            KF650_BOList.append(m_65Data);
            Pub_BOPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65Data);
            Pub_BOList.append(m_data);
        }
        //AO
        for(int i=0;i<m_ParaConfigTable.wAOCount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_AOPara));
            T650_AOPara m_65Data;
            m_65Data= *KF650_ReversAOPara(temp);
            KF650_AOList.append(m_65Data);
            Pub_AOPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65Data);
            Pub_AOList.append(m_data);
        }
        //Serial
        for(int i=0;i<m_ParaConfigTable.wSerCount;i++)
        {
            MainOS_file.read(temp, sizeof(TSerialPara));
            serialList.append(*ReversSerialPara(temp));
        }
        //CanBus
        for(int i=0;i<m_ParaConfigTable.wCanCount;i++)
        {
            MainOS_file.read(temp, sizeof(TCanBusPara));
            CanBusList.append(*ReversCanBusPara(temp));
        }
        //Eth
        for(int i=0;i<m_ParaConfigTable.wEthCount;i++)
        {
            MainOS_file.read(temp, sizeof(TEthPortPara));
            EthPortList.append(*ReversEthPortPara(temp));
        }
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_DBIPara));
            KF650_DBIList.append(*KF650_ReversDBIPara(temp));
            T650_DBIPara m_65Data;
            m_65Data= *KF650_ReversDBIPara(temp);
            KF650_DBIList.append(m_65Data);
            Pub_DBIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65Data);
            Pub_DBIList.append(m_data);
        }

    }else
    {
        //AI
        for(int i=0;i<m_ParaConfigTable.wAICount;i++)
        {
            MainOS_file.read(temp, sizeof(TAIPara));
            AIList.append(*ReversAIPara(temp));
        }
        //BI
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_BIPara));
            T130_BIPara m_13Data;
            m_13Data= *KF130_ReversBIPara(temp);
            KF130_BIList.append(m_13Data);
            Pub_BIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_BIList.append(m_data);
        }

        //CI
        for(int i=0;i<m_ParaConfigTable.wCICount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_CIPara));
            T130_CIPara m_13Data;
            m_13Data= *KF130_ReversCIPara(temp);
            KF130_CIList.append(m_13Data);
            Pub_CIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_CIList.append(m_data);
        }
        //BO
        for(int i=0;i<m_ParaConfigTable.wBOCount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_BOPara));
            T130_BOPara m_13Data;
            m_13Data= *KF130_ReversBOPara(temp);
            KF130_BOList.append(m_13Data);
            Pub_BOPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_BOList.append(m_data);
        }
        //AO
        for(int i=0;i<m_ParaConfigTable.wAOCount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_AOPara));
            T130_AOPara m_13Data;
            m_13Data= *KF130_ReversAOPara(temp);
            KF130_AOList.append(m_13Data);
            Pub_AOPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_AOList.append(m_data);
        }
        //Serial
        for(int i=0;i<m_ParaConfigTable.wSerCount;i++)
        {
            MainOS_file.read(temp, sizeof(TSerialPara));
            serialList.append(*ReversSerialPara(temp));
        }
        //CanBus
        for(int i=0;i<m_ParaConfigTable.wCanCount;i++)
        {
            MainOS_file.read(temp, sizeof(TCanBusPara));
            CanBusList.append(*ReversCanBusPara(temp));
        }
        //Eth
        for(int i=0;i<m_ParaConfigTable.wEthCount;i++)
        {
            MainOS_file.read(temp, sizeof(TEthPortPara));
            EthPortList.append(*ReversEthPortPara(temp));
        }
        //DBI
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_DBIPara));
            T130_DBIPara m_13Data;
            m_13Data= *KF130_ReversDBIPara(temp);
            KF130_DBIList.append(m_13Data);
            Pub_DBIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_DBIList.append(m_data);
        }

    }
    //    if(strCurrentModuleType.contains("DCP",Qt::CaseInsensitive)||strCurrentModuleType.contains("KF13",Qt::CaseInsensitive))
    //    {
    //        //AI
    //        for(int i=0;i<m_ParaConfigTable.wAICount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TAIPara));
    //            AIList.append(*ReversAIPara(temp));
    //        }
    //        //BI
    //        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_BIPara));
    //            T130_BIPara m_13Data;
    //            m_13Data= *KF130_ReversBIPara(temp);
    //            KF130_BIList.append(m_13Data);
    //            Pub_BIPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_13Data);
    //            Pub_BIList.append(m_data);
    //        }

    //        //CI
    //        for(int i=0;i<m_ParaConfigTable.wCICount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_CIPara));
    //            T130_CIPara m_13Data;
    //            m_13Data= *KF130_ReversCIPara(temp);
    //            KF130_CIList.append(m_13Data);
    //            Pub_CIPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_13Data);
    //            Pub_CIList.append(m_data);
    //        }
    //        //BO
    //        for(int i=0;i<m_ParaConfigTable.wBOCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_BOPara));
    //            T130_BOPara m_13Data;
    //            m_13Data= *KF130_ReversBOPara(temp);
    //            KF130_BOList.append(m_13Data);
    //            Pub_BOPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_13Data);
    //            Pub_BOList.append(m_data);
    //        }
    //        //AO
    //        for(int i=0;i<m_ParaConfigTable.wAOCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_AOPara));
    //            T130_AOPara m_13Data;
    //            m_13Data= *KF130_ReversAOPara(temp);
    //            KF130_AOList.append(m_13Data);
    //            Pub_AOPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_13Data);
    //            Pub_AOList.append(m_data);
    //        }
    //        //Serial
    //        for(int i=0;i<m_ParaConfigTable.wSerCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TSerialPara));
    //            serialList.append(*ReversSerialPara(temp));
    //        }
    //        //CanBus
    //        for(int i=0;i<m_ParaConfigTable.wCanCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TCanBusPara));
    //            CanBusList.append(*ReversCanBusPara(temp));
    //        }
    //        //Eth
    //        for(int i=0;i<m_ParaConfigTable.wEthCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TEthPortPara));
    //            EthPortList.append(*ReversEthPortPara(temp));
    //        }
    //        //DBI
    //        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_DBIPara));
    //            T130_DBIPara m_13Data;
    //            m_13Data= *KF130_ReversDBIPara(temp);
    //            KF130_DBIList.append(m_13Data);
    //            Pub_DBIPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_13Data);
    //            Pub_DBIList.append(m_data);
    //        }

    //    }
    //    else
    //    {
    //        for(int i=0;i<m_ParaConfigTable.wAICount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TAIPara));
    //            AIList.append(*ReversAIPara(temp));
    //        }
    //        //BI
    //        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_BIPara));
    //            T650_BIPara m_65data =*KF650_ReversBIPara(temp);
    //            KF650_BIList.append(m_65data);
    //            Pub_BIPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_65data);
    //            Pub_BIList.append(m_data);
    //        }

    //        //CI
    //        for(int i=0;i<m_ParaConfigTable.wCICount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_CIPara));
    //            T650_CIPara m_65Data;
    //            m_65Data= *KF650_ReversCIPara(temp);
    //            KF650_CIList.append(m_65Data);
    //            Pub_CIPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_65Data);
    //            Pub_CIList.append(m_data);
    //        }
    //        //BO
    //        for(int i=0;i<m_ParaConfigTable.wBOCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_BOPara));
    //            T650_BOPara m_65Data;
    //            m_65Data= *KF650_ReversBOPara(temp);
    //            KF650_BOList.append(m_65Data);
    //            Pub_BOPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_65Data);
    //            Pub_BOList.append(m_data);
    //        }
    //        //AO
    //        for(int i=0;i<m_ParaConfigTable.wAOCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_AOPara));
    //            T650_AOPara m_65Data;
    //            m_65Data= *KF650_ReversAOPara(temp);
    //            KF650_AOList.append(m_65Data);
    //            Pub_AOPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_65Data);
    //            Pub_AOList.append(m_data);
    //        }
    //        //Serial
    //        for(int i=0;i<m_ParaConfigTable.wSerCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TSerialPara));
    //            serialList.append(*ReversSerialPara(temp));
    //        }
    //        //CanBus
    //        for(int i=0;i<m_ParaConfigTable.wCanCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TCanBusPara));
    //            CanBusList.append(*ReversCanBusPara(temp));
    //        }
    //        //Eth
    //        for(int i=0;i<m_ParaConfigTable.wEthCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TEthPortPara));
    //            EthPortList.append(*ReversEthPortPara(temp));
    //        }
    //        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_DBIPara));
    //            KF650_DBIList.append(*KF650_ReversDBIPara(temp));
    //            T650_DBIPara m_65Data;
    //            m_65Data= *KF650_ReversDBIPara(temp);
    //            KF650_DBIList.append(m_65Data);
    //            Pub_DBIPara m_data;
    //            m_data.iDeviceType=iCurrentModuleType;
    //            m_data.Convert(m_65Data);
    //            Pub_DBIList.append(m_data);
    //        }

    //    }

}
void CModuleObj::analysisDispFile_FromOS(int iseek)
{
    MainOS_file.seek(iseek);
    char temp[256];
    MainOS_file.read(temp, sizeof(TFileHead));
    m_RelaydispFileHead = ReversFileHead(temp);
    strCurrentDeviceType =QString::number(m_RelaydispFileHead.wVersion,16);
    if(QString(strCurrentDeviceType.at(0))+QString(strCurrentDeviceType.at(1))!="13")
    {
        if(strCurrentDeviceType.at(2)=='a'||strCurrentDeviceType.at(2)=='b'||strCurrentDeviceType.at(2)=='c')
        {
            strCurrentDeviceType ="KF65"+QString(strCurrentDeviceType.at(0))+QString(strCurrentDeviceType.at(1));
        }else if(strCurrentDeviceType.at(2)=='d'||strCurrentDeviceType.at(2)=='e'||strCurrentDeviceType.at(2)=='f')
        {
            strCurrentDeviceType ="KF65"+strCurrentDeviceType+"S";
        }else
        {
            strCurrentDeviceType ="KF"+strCurrentDeviceType;
        }
    }else
    {
        strCurrentDeviceType ="KF"+strCurrentDeviceType;
    }
    char temp1[20];
    memset(temp1,0,20);
    memcpy(temp1,(void*)&m_RelaydispFileHead.sysTime,sizeof(TSYSTIME));
    strCurrentModuleType.clear();
    strCurrentModuleType.append(temp1);
    getModuleType(strCurrentModuleType.toLocal8Bit().data(),VER_MAX_NUM);
    if((iCurrentModuleType!=DEV_DCP3)&&(iCurrentModuleType!=DEV_DCP3L))
    {
        //解析配置表
        MainOS_file.read(temp, sizeof(T650_RelayDispTable));
        m_T650_RelayDispTable = KF650_ReversRelayDispTable(temp);
        m_Pub_RelayDispTable.Convert(m_T650_RelayDispTable);
        //软压板
        for(int i=0;i<m_T650_RelayDispTable.wSWCount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_SW_Disp));
            T650_SW_Disp m_65Data =*KF650_ReversSWDisp(temp);
            KF650_SWList.append(m_65Data);
            Pub_SW_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_SWList.append(m_data);
        }
        //配置字描述
        for(int i=0;i<m_T650_RelayDispTable.wConfigWordCount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_CFG_Disp));
            T650_CFG_Disp *m_disp =KF650_ReversCFGDisp(temp);
            KF650_configWordList.append(*m_disp);
            Pub_CFG_Disp m_date;
            m_date.iDeviceType =iCurrentModuleType;
            m_date.SetName(m_disp->strCHName);
            Pub_ConfigWordList.append(m_date);
        }
        //定值描述
        for(int i=0;i<m_T650_RelayDispTable.wSETCount; i++)
        {
            MainOS_file.read(temp, sizeof(T650_SET_Disp));
            T650_SET_Disp *Set_Disp =KF650_ReversSETDisp(temp);
            KF650_SETList.append(*Set_Disp);
            Pub_SET_Disp m_disp;
            m_disp.iDeviceType=iCurrentModuleType;
            m_disp.Convert(*Set_Disp);
            Pub_SETList.append(m_disp);
        }
        //辅助定值描述
        for(int i=0;i<m_T650_RelayDispTable.wPublicSETCount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_PublicSET_Disp));
            T650_PublicSET_Disp m_65Data =*KF650_ReversPublicSETDisp(temp);
            KF650_publicSETList.append(m_65Data);
            Pub_PublicSET_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_publicSETList.append(m_data);
        }
        //系数描述
        for(int i=0;i<m_T650_RelayDispTable.wCFCount; i++)
        {
            MainOS_file.read(temp, sizeof(TCF_Disp));
            CFList.append(*ReversCFDisp(temp));
        }
        //保护测量值描述
        for(int i=0;i<m_T650_RelayDispTable.wRMCount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_RM_Disp));
            T650_RM_Disp m_65Data =*KF650_ReversRMDisp(temp);
            KF650_RMList.append(m_65Data);
            Pub_RM_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_RMList.append(m_data);
        }
        //保护动作描述
        for(int i=0;i<m_T650_RelayDispTable.wRECount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_RE_Disp));
            T650_RE_Disp m_65Data =*KF650_ReversREDisp(temp);
            KF650_REList.append(m_65Data);
            Pub_RE_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_REList.append(m_data);
        }
        //录波参数只有一条
        MainOS_file.read(temp, sizeof(T650_Dist_Disp));
        T650_Dist_Disp m_65dat =*KF650_ReversDistDisp(temp);
        KF650_DistList.append(m_65dat);
        Pub_Dist_Disp m_data;
        m_data.Convert(m_65dat);
        Pub_DistList.append(m_data);
        //模拟通道描述
        m_wAnalogChannelNum = KF650_DistList.at(0).wAnalogChannelNum;
        m_wDigitalChannelNum = KF650_DistList.at(0).wDigitalChannelNum;
        for(int i=0;i< m_wAnalogChannelNum;i++)
        {
            MainOS_file.read(temp, sizeof(T650_AC_Disp));
            T650_AC_Disp m_65Data =*KF650_ReversACDisp(temp);
            KF650_ACList.append(m_65Data);
            Pub_AC_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_ACList.append(m_data);
        }
        //数字通道描述
        for(int i = 0; i < m_wDigitalChannelNum; i++)
        {
            MainOS_file.read(temp, sizeof(T650_DC_Disp));
            T650_DC_Disp m_65Data =*KF650_ReversDCDisp(temp);
            KF650_DCList.append(m_65Data);
            Pub_DC_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_DCList.append(m_data);
        }
        //名称表描述
        for(int i=0;i<m_T650_RelayDispTable.wDataNameCount;i++)
        {
            MainOS_file.read(temp, sizeof(TDataName_Disp));
            DataNameList.append(*ReversDataNameDisp(temp));
        }
        //传动描述
        for(int i=0;i<m_T650_RelayDispTable.wTCCount;i++)
        {
            MainOS_file.read(temp, sizeof(T650_TC_Disp));
            T650_TC_Disp m_65Data =*KF650_ReversTCDisp(temp);
            KF650_TCList.append(m_65Data);
            Pub_TC_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_TCList.append(m_data);
        }
        //镜像位
        for(int i=0; i<m_T650_RelayDispTable.wMapBitObjCount; i++)
        {
            MainOS_file.read(temp, sizeof(TMapBitObj_Disp));
            MBOList.append(*ReversMBODisp(temp));
        }
        //测距
        for(int i=0; i<m_T650_RelayDispTable.wFLCount; i++)
        {
            MainOS_file.read(temp, sizeof(TFL_Disp));
            FLList.append(*ReversFLDisp(temp));
        }
    }else
    {
        //解析配置表
        MainOS_file.read(temp, sizeof(T130_RelayDispTable));
        m_T130_RelayDispTable = KF130_ReversRelayDispTable(temp);
        m_Pub_RelayDispTable.Convert(m_T130_RelayDispTable);
        m_Pub_RelayDispTable.wSETAreaCount =16;
        //录波参数只有一条
        MainOS_file.read(temp, sizeof(T130_Dist_Disp));
        T130_Dist_Disp m_13Data =*KF130_ReversDistDisp(temp);
        KF130_DistList.append(m_13Data);
        Pub_Dist_Disp m_dat;
        m_dat.iDeviceType=iCurrentModuleType;
        m_dat.Convert(m_13Data);
        Pub_DistList.append(m_dat);
        //通道源描述
        for(int i=0;i<m_T130_RelayDispTable.wInChannelSrcCount;i++)
        {
            MainOS_file.read(temp, sizeof(TChannelSrc_Disp));
            inChannelSrcList.append(*ReverInChannelSrcDisp(temp));
        }
        //通道描述
        for(int i=0;i<m_T130_RelayDispTable.wInChannelCount;i++)
        {
            MainOS_file.read(temp, sizeof(TChannel_Disp));
            inChannelList.append(*ReversInChannelDisp(temp));
        }
        //输出通道
        for(int i = 0;i< m_T130_RelayDispTable.wOutChannelCount;i++)
        {
            MainOS_file.read(temp, sizeof(TOutputCH_Disp));
            outChannelList.append(*ReversOutChannelDisp(temp));
        }
        //系数描述
        for(int i=0;i<m_T130_RelayDispTable.wCFCount; i++)
        {
            MainOS_file.read(temp, sizeof(TCF_Disp));
            CFList.append(*ReversCFDisp(temp));
        }
        //保护测量值描述
        for(int i=0;i<m_T130_RelayDispTable.wRMCount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_RM_Disp));
            T130_RM_Disp m_13Data =*KF130_ReversRMDisp(temp);
            KF130_RMList.append(m_13Data);
            Pub_RM_Disp m_data;
            m_data.iDeviceType =iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_RMList.append(m_data);
        }
        //软压板
        for(int i=0;i<m_T130_RelayDispTable.wSWCount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_SW_Disp));
            T130_SW_Disp m_13Data=*KF130_ReversSWDisp(temp);
            KF130_SWList.append(m_13Data);
            Pub_SW_Disp m_data;
            m_data.iDeviceType =iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_SWList.append(m_data);
        }
        //配置字描述
        for(int i=0;i<m_T130_RelayDispTable.wConfigWordCount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_CFG_Disp));
            T130_CFG_Disp *m_disp =KF130_ReversCFGDisp(temp);
            KF130_configWordList.append(*m_disp);
            Pub_CFG_Disp m_date;
            m_date.iDeviceType =iCurrentModuleType;
            m_date.SetName(m_disp->strCHName);
            Pub_ConfigWordList.append(m_date);
        }
        //定值描述
        for(int i=0;i<m_T130_RelayDispTable.wSETCount; i++)
        {
            if(iCurrentModuleType==DEV_DCP3)
            {
                MainOS_file.read(temp, sizeof(T130_SET_Disp));
                T130_SET_Disp *Set_Disp =KF130_ReversSETDisp(temp);
                KF130_SETList.append(*Set_Disp);
                Pub_SET_Disp m_disp;
                m_disp.iDeviceType=iCurrentModuleType;
                m_disp.Convert(*Set_Disp);
                Pub_SETList.append(m_disp);
            }else if(iCurrentModuleType==DEV_DCP3L)
            {
                MainOS_file.read(temp, sizeof(TDCP3L_SET_Disp));
                TDCP3L_SET_Disp *Set_Disp =DCP3L_ReversSETDisp(temp);
                DCP3L_SETList.append(*Set_Disp);
                Pub_SET_Disp m_disp;
                m_disp.iDeviceType=iCurrentModuleType;
                m_disp.Convert(*Set_Disp);
                Pub_SETList.append(m_disp);
            }

        }
        //辅助定值描述
        for(int i=0;i<m_T130_RelayDispTable.wPublicSETCount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_PublicSET_Disp));
            T130_PublicSET_Disp m_13Data =*KF130_ReversPublicSETDisp(temp);
            KF130_publicSETList.append(m_13Data);
            Pub_PublicSET_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_publicSETList.append(m_data);
        }
        //保护动作描述
        for(int i=0;i<m_T130_RelayDispTable.wRECount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_RE_Disp));
            T130_RE_Disp m_13Data =*KF130_ReversREDisp(temp);
            KF130_REList.append(m_13Data);
            Pub_RE_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_REList.append(m_data);
        }
        //模拟通道描述
        for(int i=0;i< m_T130_RelayDispTable.wAnalogChannelCount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_AC_Disp));
            T130_AC_Disp m_13Data =*KF130_ReversACDisp(temp);
            KF130_ACList.append(m_13Data);
            Pub_AC_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_ACList.append(m_data);
        }
        //数字通道描述
        for(int i=0;i<m_T130_RelayDispTable.wDigitalChannelCount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_DC_Disp));
            T130_DC_Disp m_13Data =*KF130_ReversDCDisp(temp);
            KF130_DCList.append(m_13Data);
            Pub_DC_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_DCList.append(m_data);
        }
        //名称表描述
        for(int i=0;i<m_T130_RelayDispTable.wDataNameCount;i++)
        {
            MainOS_file.read(temp, sizeof(TDataName_Disp));
            DataNameList.append(*ReversDataNameDisp(temp));
        }
        //传动描述
        for(int i=0;i<m_T130_RelayDispTable.wTCCount;i++)
        {
            MainOS_file.read(temp, sizeof(T130_TC_Disp));
            T130_TC_Disp m_13Data =*KF130_ReversTCDisp(temp);
            KF130_TCList.append(m_13Data);
            Pub_TC_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_TCList.append(m_data);
        }
        //镜像位
        for(int i=0; i<m_T130_RelayDispTable.wMapBitObjCount; i++)
        {
            MainOS_file.read(temp, sizeof(TMapBitObj_Disp));
            MBOList.append(*ReversMBODisp(temp));
        }
    }
    //    if(strCurrentModuleType.startsWith("DCP",Qt::CaseInsensitive)
    //            ||strCurrentModuleType.startsWith("KF13",Qt::CaseInsensitive))
    //    {
    //        //解析配置表
    //        MainOS_file.read(temp, sizeof(T130_RelayDispTable));
    //        m_T130_RelayDispTable = KF130_ReversRelayDispTable(temp);
    //        m_Pub_RelayDispTable.Convert(m_T130_RelayDispTable);
    //        m_Pub_RelayDispTable.wSETAreaCount =16;
    //        //录波参数只有一条
    //        MainOS_file.read(temp, sizeof(T130_Dist_Disp));
    //        T130_Dist_Disp m_13Data =*KF130_ReversDistDisp(temp);
    //        KF130_DistList.append(m_13Data);
    //        Pub_Dist_Disp m_dat;
    //        m_dat.iDeviceType=iCurrentModuleType;
    //        m_dat.Convert(m_13Data);
    //        Pub_DistList.append(m_dat);
    //        //通道源描述
    //        for(int i=0;i<m_T130_RelayDispTable.wInChannelSrcCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TChannelSrc_Disp));
    //            inChannelSrcList.append(*ReverInChannelSrcDisp(temp));
    //        }
    //        //通道描述
    //        for(int i=0;i<m_T130_RelayDispTable.wInChannelCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TChannel_Disp));
    //            inChannelList.append(*ReversInChannelDisp(temp));
    //        }
    //        //输出通道
    //        for(int i = 0;i< m_T130_RelayDispTable.wOutChannelCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TOutputCH_Disp));
    //            outChannelList.append(*ReversOutChannelDisp(temp));
    //        }
    //        //系数描述
    //        for(int i=0;i<m_T130_RelayDispTable.wCFCount; i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TCF_Disp));
    //            CFList.append(*ReversCFDisp(temp));
    //        }
    //        //保护测量值描述
    //        for(int i=0;i<m_T130_RelayDispTable.wRMCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_RM_Disp));
    //            T130_RM_Disp m_13Data =*KF130_ReversRMDisp(temp);
    //            KF130_RMList.append(m_13Data);
    //            Pub_RM_Disp m_data;
    //            m_data.iDeviceType =iCurrentModuleType;
    //            m_data.Convert(m_13Data);
    //            Pub_RMList.append(m_data);
    //        }
    //        //软压板
    //        for(int i=0;i<m_T130_RelayDispTable.wSWCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_SW_Disp));
    //            T130_SW_Disp m_13Data=*KF130_ReversSWDisp(temp);
    //            KF130_SWList.append(m_13Data);
    //            Pub_SW_Disp m_data;
    //            m_data.iDeviceType =iCurrentModuleType;
    //            m_data.Convert(m_13Data);
    //            Pub_SWList.append(m_data);
    //        }
    //        //配置字描述
    //        for(int i=0;i<m_T130_RelayDispTable.wConfigWordCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_CFG_Disp));
    //            T130_CFG_Disp *m_disp =KF130_ReversCFGDisp(temp);
    //            KF130_configWordList.append(*m_disp);
    //            Pub_CFG_Disp m_date;
    //            m_date.iDeviceType =iCurrentModuleType;
    //            m_date.SetName(m_disp->strCHName);
    //            Pub_ConfigWordList.append(m_date);
    //        }
    //        //定值描述
    //        for(int i=0;i<m_T130_RelayDispTable.wSETCount; i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_SET_Disp));
    //            T130_SET_Disp *Set_Disp =KF130_ReversSETDisp(temp);
    //            KF130_SETList.append(*Set_Disp);
    //            Pub_SET_Disp m_disp;
    //            m_disp.iDeviceType=iCurrentModuleType;
    //            m_disp.Convert(*Set_Disp);
    //            Pub_SETList.append(m_disp);
    //        }
    //        //辅助定值描述
    //        for(int i=0;i<m_T130_RelayDispTable.wPublicSETCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_PublicSET_Disp));
    //            T130_PublicSET_Disp m_13Data =*KF130_ReversPublicSETDisp(temp);
    //            KF130_publicSETList.append(m_13Data);
    //            Pub_PublicSET_Disp m_data;
    //            m_data.Convert(m_13Data);
    //            Pub_publicSETList.append(m_data);
    //        }
    //        //保护动作描述
    //        for(int i=0;i<m_T130_RelayDispTable.wRECount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_RE_Disp));
    //            T130_RE_Disp m_13Data =*KF130_ReversREDisp(temp);
    //            KF130_REList.append(m_13Data);
    //            Pub_RE_Disp m_data;
    //            m_data.Convert(m_13Data);
    //            Pub_REList.append(m_data);
    //        }
    //        //模拟通道描述
    //        for(int i=0;i< m_T130_RelayDispTable.wAnalogChannelCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_AC_Disp));
    //            T130_AC_Disp m_13Data =*KF130_ReversACDisp(temp);
    //            KF130_ACList.append(m_13Data);
    //            Pub_AC_Disp m_data;
    //            m_data.Convert(m_13Data);
    //            Pub_ACList.append(m_data);
    //        }
    //        //数字通道描述
    //        for(int i=0;i<m_T130_RelayDispTable.wDigitalChannelCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_DC_Disp));
    //            T130_DC_Disp m_13Data =*KF130_ReversDCDisp(temp);
    //            KF130_DCList.append(m_13Data);
    //            Pub_DC_Disp m_data;
    //            m_data.Convert(m_13Data);
    //            Pub_DCList.append(m_data);
    //        }
    //        //名称表描述
    //        for(int i=0;i<m_T130_RelayDispTable.wDataNameCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TDataName_Disp));
    //            DataNameList.append(*ReversDataNameDisp(temp));
    //        }
    //        //传动描述
    //        for(int i=0;i<m_T130_RelayDispTable.wTCCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T130_TC_Disp));
    //            T130_TC_Disp m_13Data =*KF130_ReversTCDisp(temp);
    //            KF130_TCList.append(m_13Data);
    //            Pub_TC_Disp m_data;
    //            m_data.Convert(m_13Data);
    //            Pub_TCList.append(m_data);
    //        }
    //        //镜像位
    //        for(int i=0; i<m_T130_RelayDispTable.wMapBitObjCount; i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TMapBitObj_Disp));
    //            MBOList.append(*ReversMBODisp(temp));
    //        }
    //    }
    //    else
    //    {
    //        //解析配置表
    //        MainOS_file.read(temp, sizeof(T650_RelayDispTable));
    //        m_T650_RelayDispTable = KF650_ReversRelayDispTable(temp);
    //        m_Pub_RelayDispTable.Convert(m_T650_RelayDispTable);
    //        //软压板
    //        for(int i=0;i<m_T650_RelayDispTable.wSWCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_SW_Disp));
    //            T650_SW_Disp m_65Data =*KF650_ReversSWDisp(temp);
    //            KF650_SWList.append(m_65Data);
    //            Pub_SW_Disp m_data;
    //            m_data.Convert(m_65Data);
    //            Pub_SWList.append(m_data);
    //        }
    //        //配置字描述
    //        for(int i=0;i<m_T650_RelayDispTable.wConfigWordCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_CFG_Disp));
    //            T650_CFG_Disp *m_disp =KF650_ReversCFGDisp(temp);
    //            KF650_configWordList.append(*m_disp);
    //            Pub_CFG_Disp m_date;
    //            m_date.iDeviceType =iCurrentModuleType;
    //            m_date.SetName(m_disp->strCHName);
    //            Pub_ConfigWordList.append(m_date);
    //        }
    //        //定值描述
    //        for(int i=0;i<m_T650_RelayDispTable.wSETCount; i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_SET_Disp));
    //            T650_SET_Disp *Set_Disp =KF650_ReversSETDisp(temp);
    //            KF650_SETList.append(*Set_Disp);
    //            Pub_SET_Disp m_disp;
    //            m_disp.iDeviceType=iCurrentModuleType;
    //            m_disp.Convert(*Set_Disp);
    //            Pub_SETList.append(m_disp);
    //        }
    //        //辅助定值描述
    //        for(int i=0;i<m_T650_RelayDispTable.wPublicSETCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_PublicSET_Disp));
    //            T650_PublicSET_Disp m_65Data =*KF650_ReversPublicSETDisp(temp);
    //            KF650_publicSETList.append(m_65Data);
    //            Pub_PublicSET_Disp m_data;
    //            m_data.Convert(m_65Data);
    //            Pub_publicSETList.append(m_data);
    //        }
    //        //系数描述
    //        for(int i=0;i<m_T650_RelayDispTable.wCFCount; i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TCF_Disp));
    //            CFList.append(*ReversCFDisp(temp));
    //        }
    //        //保护测量值描述
    //        for(int i=0;i<m_T650_RelayDispTable.wRMCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_RM_Disp));
    //            T650_RM_Disp m_65Data =*KF650_ReversRMDisp(temp);
    //            KF650_RMList.append(m_65Data);
    //            Pub_RM_Disp m_data;
    //            m_data.Convert(m_65Data);
    //            Pub_RMList.append(m_data);
    //        }
    //        //保护动作描述
    //        for(int i=0;i<m_T650_RelayDispTable.wRECount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_RE_Disp));
    //            T650_RE_Disp m_65Data =*KF650_ReversREDisp(temp);
    //            KF650_REList.append(m_65Data);
    //            Pub_RE_Disp m_data;
    //            m_data.Convert(m_65Data);
    //            Pub_REList.append(m_data);
    //        }
    //        //录波参数只有一条
    //        MainOS_file.read(temp, sizeof(T650_Dist_Disp));
    //        T650_Dist_Disp m_65dat =*KF650_ReversDistDisp(temp);
    //        KF650_DistList.append(m_65dat);
    //        Pub_Dist_Disp m_data;
    //        m_data.Convert(m_65dat);
    //        Pub_DistList.append(m_data);
    //        //模拟通道描述
    //        m_wAnalogChannelNum = KF650_DistList.at(0).wAnalogChannelNum;
    //        m_wDigitalChannelNum = KF650_DistList.at(0).wDigitalChannelNum;
    //        for(int i=0;i< m_wAnalogChannelNum;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_AC_Disp));
    //            T650_AC_Disp m_65Data =*KF650_ReversACDisp(temp);
    //            KF650_ACList.append(m_65Data);
    //            Pub_AC_Disp m_data;
    //            m_data.Convert(m_65Data);
    //            Pub_ACList.append(m_data);
    //        }
    //        //数字通道描述
    //        for(int i = 0; i < m_wDigitalChannelNum; i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_DC_Disp));
    //            T650_DC_Disp m_65Data =*KF650_ReversDCDisp(temp);
    //            KF650_DCList.append(m_65Data);
    //            Pub_DC_Disp m_data;
    //            m_data.Convert(m_65Data);
    //            Pub_DCList.append(m_data);
    //        }
    //        //名称表描述
    //        for(int i=0;i<m_T650_RelayDispTable.wDataNameCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TDataName_Disp));
    //            DataNameList.append(*ReversDataNameDisp(temp));
    //        }
    //        //传动描述
    //        for(int i=0;i<m_T650_RelayDispTable.wTCCount;i++)
    //        {
    //            MainOS_file.read(temp, sizeof(T650_TC_Disp));
    //            T650_TC_Disp m_65Data =*KF650_ReversTCDisp(temp);
    //            KF650_TCList.append(m_65Data);
    //            Pub_TC_Disp m_data;
    //            m_data.Convert(m_65Data);
    //            Pub_TCList.append(m_data);
    //        }
    //        //镜像位
    //        for(int i=0; i<m_T650_RelayDispTable.wMapBitObjCount; i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TMapBitObj_Disp));
    //            MBOList.append(*ReversMBODisp(temp));
    //        }
    //        //测距
    //        for(int i=0; i<m_T650_RelayDispTable.wFLCount; i++)
    //        {
    //            MainOS_file.read(temp, sizeof(TFL_Disp));
    //            FLList.append(*ReversFLDisp(temp));
    //        }
    //    }
}
void CModuleObj::analysisDataFile_FromOS(int iseek)
{
    MainOS_file.seek(iseek);

    char temp[0XFFFF];
    memset(temp,0,0XFFFF);
    MainOS_file.read(temp, sizeof(TFileHead));
    m_RelayDataFileHead = ReversFileHead(temp);
    char temp1[20];
    memset(temp1,0,20);
    memcpy(temp1,(void*)&m_RelayDataFileHead.sysTime,sizeof(TSYSTIME));
    strCurrentModuleType.clear();
    strCurrentModuleType.append(temp1);
    strCurrentDeviceType.clear();
    strCurrentDeviceType =QString::number(m_RelayDataFileHead.wVersion,16);
    if (strCurrentModuleType.contains("DCP",Qt::CaseInsensitive)||strCurrentModuleType.contains("KF13",Qt::CaseInsensitive))
    {

        //解析配置表
        //T13_TRelayDataTable m_TRelayDataTable;
        memset(temp,0,0XFFFF);
        MainOS_file.read(temp, sizeof(T13_TRelayDataTable));
        m13_TRelayDataTable = T13_ReversRelayDataTable(temp);
        //通道源
        channelSrcDataList.clear();
        for(int i = 0; i < m13_TRelayDataTable.wInChannelSrcCount; i++)
        {
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, sizeof(TCHS_Data));
            channelSrcDataList.append(*ReversCHSData(temp));
        }
        if(m13_TRelayDataTable.wInChannelSrcCount!=0)
        {
            MainOS_file.read(temp, sizeof(DWORD));
        }
        //通道系数
        CFDataList.clear();
        for(int i = 0; i < m13_TRelayDataTable.wCFCount; i++)
        {
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, sizeof(TMCoef_Data));
            CFDataList.append(*ReversCFData(temp));
        }
        if(m13_TRelayDataTable.wCFCount!=0)
        {
            MainOS_file.read(temp, sizeof(DWORD));
        }
        //MainOS_file.read(temp,sizeof(DWORD));
        //通道零漂
        LPDataList.clear();
        fullValueDataList.clear();
        for(int i = 0; i <m13_TRelayDataTable.wInChannelCount; i++)
        {
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, sizeof(TCHLP_Data));
            LPDataList.append(*ReversCHLPData(temp));

        }
        if(m13_TRelayDataTable.wInChannelCount!=0)
        {
            MainOS_file.read(temp, sizeof(DWORD));
        }
        //MainOS_file.read(temp,sizeof(DWORD));
        //通道满值

        for(int i = 0; i < m13_TRelayDataTable.wInChannelCount; i++)
        {
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, sizeof(TCHFV_Data));
            fullValueDataList.append(*ReversCHFVData(temp));
        }
        if(m13_TRelayDataTable.wInChannelCount!=0)
        {
            MainOS_file.read(temp, sizeof(DWORD));
        }
        //MainOS_file.read(temp,sizeof(DWORD));
        int icount =m13_TRelayDataTable.wSWCount/32;
        if((m13_TRelayDataTable.wSWCount%32)!=0)
        {
            icount++;
        }
        for(int i=0;i<icount;i++)
        {
            MainOS_file.read(temp, sizeof(TSW_Data));
            SWDataList.append(*ReversSWData(temp));
        }
        //        if(icount==0)
        //        {
        //            MainOS_file.read(temp, sizeof(TSW_Data));
        //            SWDataList.append(*ReversSWData(temp));
        //        }
        //定值数据
        SETDataList->clear();
        for(int j=0;j<m13_TRelayDataTable.wSETAreaCount;j++)
        {
            for(int i=0;i<m13_TRelayDataTable.wSETCount;i++)
            {
                memset(temp,0,0XFFFF);
                MainOS_file.read(temp, sizeof(TSET_Data));
                SETDataList[j].append(*ReversSETData(temp));
            }
            //CRC校验
            MainOS_file.read(temp,sizeof(DWORD));
        }
        //辅助定值(变比数据作为辅助定值固定存储在最后的位置)
        Pub_SETDataList.clear();
        for(int i=0;i<m13_TRelayDataTable.wPublicSETCount;i++)
        {
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, sizeof(TPublicSET_Data));
            Pub_SETDataList.append(*ReversPublicSETData(temp));
        }
        MainOS_file.read(temp,sizeof(DWORD));
    }
    else
    {
        memset(temp,0,0XFFFF);
        MainOS_file.read(temp, sizeof(T65_TRelayDataTable));
        m65_TRelayDataTable = T65_ReversRelayDataTable(temp);
        memset(temp,0,0XFFFF);
        int icount =m65_TRelayDataTable.nSW/32;
        if((m65_TRelayDataTable.nSW%32)!=0)
        {
            icount++;
        }
        for(int i=0;i<icount;i++)
        {
            MainOS_file.read(temp, sizeof(TSW_Data));
            SWDataList.append(*ReversSWData(temp));
        }
        for(int j=0;j<m65_TRelayDataTable.nSETArea;j++)
        {
            for(int i=0;i<m65_TRelayDataTable.nSET;i++)
            {
                memset(temp,0,0XFFFF);
                MainOS_file.read(temp, sizeof(TSET_Data));
                SETDataList[j].append(*ReversSETData(temp));
            }
            //CRC校验
            MainOS_file.read(temp,sizeof(DWORD));
        }
        for(int i=0;i<m65_TRelayDataTable.nSystemSET;i++)
        {
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, sizeof(TPublicSET_Data));
            Pub_SETDataList.append(*ReversPublicSETData(temp));
        }
        MainOS_file.read(temp,sizeof(DWORD));
        Para5AList.clear();
        Para1AList.clear();
        for(int i=0;i<m65_TRelayDataTable.nCF;i++)
        {
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, sizeof(Para_5A));
            Para5AList.append(*ReversCoef5AData(temp));
        }
        MainOS_file.read(temp,sizeof(DWORD));
        for(int i=0;i<m65_TRelayDataTable.nCF;i++)
        {
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, sizeof(Para_1A));
            Para1AList.append(*ReversCoef1AData(temp));
        }
        MainOS_file.read(temp,sizeof(DWORD));
    }
}
void CModuleObj::analysisParaDispFile_FromOS(int iseek)
{

    BIDispList.clear();
    MainOS_file.seek(iseek);
    char temp[256];
    MainOS_file.read(temp, sizeof(TFileHead));
    m_ParaDispFileHead = ReversFileHead(temp);
    char temp1[20];
    memset(temp1,0,20);
    memcpy(temp1,(void*)&m_ParaDispFileHead.sysTime,sizeof(TSYSTIME));
    strCurrentModuleType.clear();
    strCurrentModuleType.append(temp1);
    //解析配置表
    MainOS_file.read(temp, sizeof(TParaDispTable));
    m_TParaDispTable = ReversParaDispTable(temp);
    //AI
    for(int i=0;i<m_TParaDispTable.wAICount;i++)
    {
        MainOS_file.read(temp, sizeof(TParaDispAll));
        AIDispList.append(*ReversBIParaDisp(temp));
    }
    //BI
    for(int i=0;i<m_TParaDispTable.wBICount;i++)
    {
        MainOS_file.read(temp, sizeof(TParaDispAll));
        BIDispList.append(*ReversBIParaDisp(temp));
    }
    //CI
    for(int i=0;i<m_TParaDispTable.wCICount;i++)
    {
        MainOS_file.read(temp, sizeof(TParaDispAll));
        CIDispList.append(*ReversBIParaDisp(temp));
    }
    //BO
    for(int i=0;i<m_TParaDispTable.wBOCount;i++)
    {
        MainOS_file.read(temp, sizeof(TParaDispAll));
        BODispList.append(*ReversBIParaDisp(temp));
    }
    //AO
    for(int i=0;i<m_TParaDispTable.wAOCount;i++)
    {
        MainOS_file.read(temp, sizeof(TParaDispAll));
        AODispList.append(*ReversBIParaDisp(temp));
    }
}
void CModuleObj::analysisNameConfFile_FromOS(int iseek)
{

    NameDataList.clear();
    MainOS_file.seek(iseek);
    char temp[256];

    MainOS_file.read(temp, sizeof(TFileHead));
    m_NameConfFileHead = ReversFileHead(temp);
    char temp1[20];
    memset(temp1,0,20);
    memcpy(temp1,(void*)&m_NameConfFileHead.sysTime,sizeof(TSYSTIME));
    strCurrentModuleType.clear();
    strCurrentModuleType.append(temp1);
    //解析配置表
    MainOS_file.read(temp, sizeof(TNameConfigTable));
    m_TNameConfTable = ReversNameConfigTable(temp);
    for(int i=0;i<m_TNameConfTable.wAICount;i++)
    {
        NameConf m_data;
        MainOS_file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wBICount;i++)
    {
        NameConf m_data;
        MainOS_file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wBICount;i++)
    {
        NameConf m_data;
        MainOS_file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wCICount;i++)
    {
        NameConf m_data;
        MainOS_file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wBOCount;i++)
    {
        NameConf m_data;
        MainOS_file.read(m_data.name,sizeof(NameConf));
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wInChannelCount;i++)
    {
        NameConf m_data;
        MainOS_file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wOutChannelCount;i++)
    {
        NameConf m_data;
        MainOS_file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wRMCount;i++)
    {
        NameConf m_data;
        MainOS_file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wTCCount;i++)
    {
        NameConf m_data;
        MainOS_file.read((char*)&m_data,sizeof(NameConf));
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wAnalogChannelCount;i++)
    {
        NameConf m_data;
        MainOS_file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
    for(int i=0;i<m_TNameConfTable.wDigitalChannelCount;i++)
    {
        NameConf m_data;
        MainOS_file.read(m_data.name,NAME_MAX_LEN);
        NameDataList.append(m_data);
    }
}
void CModuleObj::analysisBhsFile_FromOS(int iseek)
{
}
void CModuleObj::analysisDBbhsFile_FromOS(int iseek,int len)
{
    DWORD dwLen = len;
    if(MainOS_file.open(QIODevice::ReadOnly)==true)
    {
        MainOS_file.seek(iseek);
        MainOS_file.read((char*)dbTransatorBuf, dwLen);
        g_dbTranslator.Load(dbTransatorBuf,dwLen);
    }
    MainOS_file.close();
}
void CModuleObj::analysisDBbhsFile(QString filename)
{
    QFile m_file;
    m_file.setFileName(filename);
    m_file.read((char*)dbTransatorBuf, m_file.size());
    g_dbTranslator.Load(dbTransatorBuf,m_file.size());
}

TFileHead CModuleObj::ReversFileHead(char* data)
{
    TFileHead	fileHead;
    memcpy((void*)&fileHead,data,sizeof(TFileHead));
    fileHead.dwRev = MAKEWORD(data[23],data[22]);
    WORD Rev= fileHead.dwRev;
    Little_Flag =(Rev>>14)&0x01;
    if(Little_Flag==0)
    {
        fileHead.dwSize =CONVERTDWORD(fileHead.dwSize);
        fileHead.dwCheck =CONVERTDWORD(fileHead.dwCheck);
        fileHead.wVersion =CONVERTWORD(fileHead.wVersion);
    }
    return fileHead;
}

TParaConfigTable CModuleObj::ReversParaConfigTable(char *data)
{
    TParaConfigTable table;
    memcpy((void*)&table,data,sizeof(TParaConfigTable));
    if(Little_Flag==0)
    {
        table.dwDevID =  CONVERTDWORD(table.dwDevID);

        table.wAddress = CONVERTWORD(table.wAddress);
        table.wMainAddr = CONVERTWORD(table.wMainAddr);
        table.wTYPE = CONVERTWORD(table.wTYPE);
        table.wCRC = CONVERTWORD(table.wCRC);

        table.dwControl = CONVERTDWORD(table.dwControl);
        table.wAIFCycle = CONVERTWORD(table.wAIFCycle);
        table.wCIFCycle = CONVERTWORD(table.wCIFCycle);
        table.wDICount = CONVERTWORD(table.wDICount);
        table.wDAICount = CONVERTWORD(table.wDAICount);
        table.wAICount = CONVERTWORD(table.wAICount);
        table.wBICount = CONVERTWORD(table.wBICount);
        table.wDBICount = CONVERTWORD(table.wDBICount);
        table.wCICount = CONVERTWORD(table.wCICount);
        table.wSPICount = CONVERTWORD(table.wSPICount);
        table.wBCDCount = CONVERTWORD(table.wBCDCount);
        table.wBOCount = CONVERTWORD(table.wBOCount);
        table.wAOCount = CONVERTWORD(table.wAOCount);
        table.wSerCount = CONVERTWORD(table.wSerCount);
        table.wCanCount = CONVERTWORD(table.wCanCount);
        table.wEthCount = CONVERTWORD(table.wEthCount);
        table.nLanguageNo = CONVERTWORD(table.nLanguageNo);
        table.Rsv[0] =CONVERTWORD(table.Rsv[0]);
        table.Rsv[1] =CONVERTWORD(table.Rsv[1]);
        table.Rsv[2] =CONVERTWORD(table.Rsv[2]);
        table.Rsv[3] =CONVERTWORD(table.Rsv[3]);
        table.Rsv[4] =CONVERTWORD(table.Rsv[4]);
        table.Rsv[5] =CONVERTWORD(table.Rsv[5]);
        table.Rsv[6] =CONVERTWORD(table.Rsv[6]);
        table.Rsv[7] =CONVERTWORD(table.Rsv[7]);
        table.Rsv[8] =CONVERTWORD(table.Rsv[8]);
        table.Rsv[9] =CONVERTWORD(table.Rsv[9]);
        table.Rsv[10] =CONVERTWORD(table.Rsv[10]);
        table.Rsv[11] =CONVERTWORD(table.Rsv[11]);
    }
    return table;
}

TDAIPara* CModuleObj::ReversDAIPara(char* data)
{
    TDAIPara *sample = new TDAIPara;
    memcpy(sample,data,sizeof(TDAIPara));
    if(Little_Flag==0)
    {
        sample->wLineNo=CONVERTWORD(sample->wLineNo);
        sample->wClass=CONVERTWORD(sample->wClass);
    }
    return sample;
}

TDIPara* CModuleObj::ReversDIPara(char* data)
{
    TDIPara *sample = new TDIPara;
    memcpy(sample,data,sizeof(TDIPara));
    if(Little_Flag==0)
    {
        sample->wClass = CONVERTWORD(sample->wClass);
        sample->wFilterTime = CONVERTWORD(sample->wFilterTime);
        sample->wRsv =CONVERTWORD(sample->wRsv);
    }
    return sample;
}

TAIPara* CModuleObj::ReversAIPara(char* data)
{
    TAIPara *sample = new TAIPara;
    memcpy(sample,data,sizeof(TAIPara));
    if(Little_Flag==0)
    {
        sample->wNameIndex = CONVERTWORD( sample->wNameIndex);
        sample->wRatioIndex = CONVERTWORD(sample->wRatioIndex);
        sample->wControl = CONVERTWORD(sample->wControl);
        sample->a = CONVERTWORD(sample->a);
        sample->b = CONVERTWORD(sample->b);
        sample->c = CONVERTWORD(sample->c);
        sample->wDeadLine = CONVERTWORD(sample->wDeadLine);

        sample->lHiUpLimit = CONVERTDWORD(sample->lHiUpLimit );
        sample->lUpLimit = CONVERTDWORD(sample->lUpLimit );
        sample->lDownLimit = CONVERTDWORD(sample->lDownLimit );
        sample->lLowDownLimit = CONVERTDWORD(sample->lLowDownLimit );
        sample->lDispLimit12 = CONVERTDWORD(sample->lDispLimit12 );
        sample->lDispLimit13 = CONVERTDWORD(sample->lDispLimit13 );
        sample->nCFIndex = CONVERTWORD(sample->nCFIndex);
        sample->WRsv[0]=CONVERTWORD(sample->WRsv[0]);
        sample->WRsv[1]=CONVERTWORD(sample->WRsv[1]);
        sample->WRsv[2]=CONVERTWORD(sample->WRsv[2]);
    }
    return sample;
}

T130_BIPara* CModuleObj::KF130_ReversBIPara(char* data)
{
    T130_BIPara *sample = new T130_BIPara;
    memcpy(sample,data,sizeof(T130_BIPara));
    if(Little_Flag==0)
    {
        sample->wControl=CONVERTWORD(sample->wControl);
        sample->wMaptoDiNo=CONVERTWORD(sample->wMaptoDiNo);
    }
    return sample;
}

T650_BIPara* CModuleObj::KF650_ReversBIPara(char* data)
{
    T650_BIPara *sample = new T650_BIPara;

    memcpy(sample,data,sizeof(T650_BIPara));
    if(Little_Flag==0)
    {
        sample->wNameIndex=CONVERTWORD(sample->wNameIndex);
        sample->wControl=CONVERTWORD(sample->wControl);
        sample->wMaptoDiNo=CONVERTWORD(sample->wMaptoDiNo);
    }
    return sample;
}
T130_DBIPara* CModuleObj::KF130_ReversDBIPara(char* data)
{
    T130_DBIPara *sample = new T130_DBIPara;
    memcpy(sample,data,sizeof(T130_DBIPara));
    if(Little_Flag==0)
    {
        sample->wControl=CONVERTWORD(sample->wControl);
        sample->wMaptoDiNo=CONVERTWORD(sample->wMaptoDiNo);
        sample->wFilterTime=CONVERTWORD(sample->wFilterTime);
    }
    return sample;
}
T650_DBIPara* CModuleObj::KF650_ReversDBIPara(char* data)
{
    T650_DBIPara *sample = new T650_DBIPara;
    memcpy(sample,data,sizeof(T650_DBIPara));
    if(Little_Flag==0)
    {
        sample->wControl=CONVERTWORD(sample->wControl);
        sample->wMaptoDiNo=CONVERTWORD(sample->wMaptoDiNo);
        sample->wFilterTime=CONVERTWORD(sample->wFilterTime);

    }
    return sample;
}
T130_CIPara* CModuleObj::KF130_ReversCIPara(char* data)
{
    T130_CIPara *sample = new T130_CIPara;
    memcpy(sample,data,sizeof(T130_CIPara));
    if(Little_Flag==0)
    {
        sample->wControl=CONVERTWORD(sample->wControl);
        sample->a=CONVERTWORD(sample->a);
        sample->b=CONVERTWORD(sample->b);
        sample->wMaptoDiNo=CONVERTWORD(sample->wMaptoDiNo);
        sample->dwConst=CONVERTWORD(sample->dwConst);
        sample->wRvs[0]=CONVERTWORD(sample->wRvs[0]);
        sample->wRvs[1]=CONVERTWORD(sample->wRvs[1]);

    }
    return sample;
}

T650_CIPara* CModuleObj::KF650_ReversCIPara(char* data)
{
    T650_CIPara *sample = new T650_CIPara;
    memcpy(sample,data,sizeof(T650_CIPara));
    if(Little_Flag==0)
    {
        sample->wNameIndex=CONVERTWORD(sample->wNameIndex);
        sample->wControl=CONVERTWORD(sample->wControl);
        sample->dwConst=CONVERTWORD(sample->dwConst);
        sample->a=CONVERTWORD(sample->a);
        sample->b=CONVERTWORD(sample->b);
        sample->wMaptoDiNo=CONVERTWORD(sample->wMaptoDiNo);
        sample->wRvs=CONVERTWORD(sample->wRvs);

    }
    return sample;
}

T130_BOPara* CModuleObj::KF130_ReversBOPara(char* data)
{
    T130_BOPara *sample = new T130_BOPara;
    memcpy(sample,data,sizeof(T130_BOPara));
    if(Little_Flag==0)
    {
        sample->dwControl=CONVERTDWORD(sample->dwControl);
        sample->wSwitchNo=CONVERTWORD(sample->wSwitchNo);
        sample->wRelayNo=CONVERTWORD(sample->wRelayNo);
        sample->wLastTime=CONVERTWORD(sample->wLastTime);
        sample->wRsv[0]=CONVERTWORD(sample->wRsv[0]);
        sample->wRsv[1]=CONVERTWORD(sample->wRsv[1]);
        sample->wRsv[2]=CONVERTWORD(sample->wRsv[2]);

    }
    return sample;
}

T650_BOPara* CModuleObj::KF650_ReversBOPara(char* data)
{
    T650_BOPara *sample = new T650_BOPara;
    memcpy(sample,data,sizeof(T650_BOPara));
    if(Little_Flag==0)
    {
        sample->dwControl=CONVERTDWORD(sample->dwControl);
        sample->wNameIndex=CONVERTWORD(sample->wNameIndex);
        sample->wSwitchNo=CONVERTWORD(sample->wSwitchNo);
        sample->wRelayNo=CONVERTWORD(sample->wRelayNo);
        sample->wLastTime=CONVERTWORD(sample->wLastTime);
    }
    return sample;
}

T130_AOPara* CModuleObj::KF130_ReversAOPara(char* data)
{
    T130_AOPara *sample = new T130_AOPara;
    memcpy(sample,data,sizeof(T130_AOPara));
    if(Little_Flag==0)
    {
        sample->wCtrlWord=CONVERTWORD(sample->wCtrlWord);
        sample->wCHIndex=CONVERTWORD(sample->wCHIndex);
        sample->a=CONVERTWORD(sample->a);
        sample->b=CONVERTWORD(sample->b);
        sample->c=CONVERTWORD(sample->c);
        sample->wRsv=CONVERTWORD(sample->wRsv);

    }

    return sample;
}

T650_AOPara* CModuleObj::KF650_ReversAOPara(char* data)
{
    T650_AOPara *sample = new T650_AOPara;
    memcpy(sample,data,sizeof(T650_AOPara));
    if(Little_Flag==0)
    {
        sample->wNameIndex=CONVERTWORD(sample->wNameIndex);
        sample->wCtrlWord=CONVERTWORD(sample->wCtrlWord);
        sample->wREId=CONVERTWORD(sample->wREId);
        sample->a=CONVERTWORD(sample->a);
        sample->b=CONVERTWORD(sample->b);
        sample->c=CONVERTWORD(sample->c);

    }
    return sample;
}
TSerialPara* CModuleObj::ReversSerialPara(char* data)
{
    TSerialPara *sample = new TSerialPara;
    memcpy(sample,data,sizeof(TSerialPara));
    if(Little_Flag==0)
    {
        sample->wPortID=CONVERTWORD(sample->wPortID);
        sample->wFlag=CONVERTWORD(sample->wFlag);
    }
    return sample;
}

TCanBusPara* CModuleObj::ReversCanBusPara(char* data)
{
    TCanBusPara *sample = new TCanBusPara;
    memcpy(sample,data,sizeof(TCanBusPara));
    if(Little_Flag==0)
    {
        sample->wPortID=CONVERTWORD(sample->wPortID);
        sample->wBaud=CONVERTWORD(sample->wBaud);
        sample->dwMask=CONVERTDWORD(sample->dwMask);
    }
    return sample;
}

TEthPortPara* CModuleObj::ReversEthPortPara(char* data)
{
    TEthPortPara *sample = new TEthPortPara;
    memcpy(sample,data,sizeof(TEthPortPara));
    if(Little_Flag==0)
    {
        sample->wPortID=CONVERTWORD(sample->wPortID);
        sample->wDriver=CONVERTWORD(sample->wDriver);
        sample->dwMask=CONVERTDWORD(sample->dwMask);
        sample->dwSideIP=CONVERTDWORD(sample->dwSideIP);
        sample->dwSideMask=CONVERTDWORD(sample->dwSideMask);
        sample->dwSidePort=CONVERTDWORD(sample->dwSidePort);
        sample->dwSelfIP=CONVERTDWORD(sample->dwSelfIP);
        sample->dwSelfMask=CONVERTDWORD(sample->dwSelfMask);
        sample->dwSelfPort=CONVERTDWORD(sample->dwSelfPort);
        sample->dwMode=CONVERTDWORD(sample->dwMode);
        sample->dwGateWay1=CONVERTDWORD(sample->dwGateWay1);
        sample->dwGateWay2=CONVERTDWORD(sample->dwGateWay2);
        sample->dwDHCPIP=CONVERTDWORD(sample->dwDHCPIP);
        sample->dwRsv[0]=CONVERTDWORD(sample->dwRsv[0]);
        sample->dwRsv[1]=CONVERTDWORD(sample->dwRsv[1]);
        sample->dwRsv[2]=CONVERTDWORD(sample->dwRsv[2]);
        sample->dwRsv[3]=CONVERTDWORD(sample->dwRsv[3]);
    }
    return sample;
}

void CModuleObj::analysisParaFile()
{
    QString name = moduleFilePath +"/ParaConf.dar";
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        NoteBox("Error", "Open paraConf.dar file failed");
        return;
    }

    char temp[256];

    file.read(temp, sizeof(TFileHead));
    m_ParaConfFileHead = ReversFileHead(temp);
    char temp1[20];
    memset(temp1,0,20);
    memcpy(temp1,(void*)&m_ParaConfFileHead.sysTime,sizeof(TSYSTIME));
    strCurrentModuleType.clear();
    strCurrentModuleType.append(temp1);
    if(QString(strCurrentDeviceType.at(0))+QString(strCurrentDeviceType.at(1))!="13")
    {
        if(strCurrentDeviceType.at(2)=='a'||strCurrentDeviceType.at(2)=='b'||strCurrentDeviceType.at(2)=='c')
        {
            strCurrentDeviceType ="KF65"+QString(strCurrentDeviceType.at(0))+QString(strCurrentDeviceType.at(1));

        }else if(strCurrentDeviceType.at(2)=='d'||strCurrentDeviceType.at(2)=='e'||strCurrentDeviceType.at(2)=='f')
        {
            strCurrentDeviceType ="KF65"+strCurrentDeviceType+"S";
        }else
        {
            strCurrentDeviceType ="KF"+strCurrentDeviceType;
        }
    }else
    {
        strCurrentDeviceType ="KF"+strCurrentDeviceType;
    }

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

    if(strCurrentModuleType.contains("DCP",Qt::CaseInsensitive))
    {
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
            T130_BIPara m_13Data;
            m_13Data= *KF130_ReversBIPara(temp);
            KF130_BIList.append(m_13Data);
            Pub_BIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_BIList.append(m_data);
        }

        //CI
        for(int i=0;i<m_ParaConfigTable.wCICount;i++)
        {
            file.read(temp, sizeof(T130_CIPara));
            T130_CIPara m_13Data;
            m_13Data= *KF130_ReversCIPara(temp);
            KF130_CIList.append(m_13Data);
            Pub_CIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_CIList.append(m_data);
        }

        //BO
        for(int i=0;i<m_ParaConfigTable.wBOCount;i++)
        {
            file.read(temp, sizeof(T130_BOPara));
            T130_BOPara m_13Data;
            m_13Data= *KF130_ReversBOPara(temp);
            KF130_BOList.append(m_13Data);
            Pub_BOPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_BOList.append(m_data);
        }

        //AO
        for(int i=0;i<m_ParaConfigTable.wAOCount;i++)
        {
            file.read(temp, sizeof(T130_AOPara));
            T130_AOPara m_13Data;
            m_13Data= *KF130_ReversAOPara(temp);
            KF130_AOList.append(m_13Data);
            Pub_AOPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_AOList.append(m_data);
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
        //DBI
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            int size=file.read(temp, sizeof(T130_DBIPara));
            if(size!=sizeof(T130_DBIPara))
            {
                break;
            }
            Function_ver =CHINA_DPI;
            T130_DBIPara m_13Data;
            m_13Data= *KF130_ReversDBIPara(temp);
            KF130_DBIList.append(m_13Data);
            Pub_DBIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_DBIList.append(m_data);
        }
    }
    else
    {
        for(int i=0;i<m_ParaConfigTable.wAICount;i++)
        {
            file.read(temp, sizeof(TAIPara));
            AIList.append(*ReversAIPara(temp));
        }

        //BI
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            file.read(temp, sizeof(T650_BIPara));
            T650_BIPara m_65data =*KF650_ReversBIPara(temp);
            KF650_BIList.append(m_65data);
            Pub_BIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65data);
            Pub_BIList.append(m_data);
        }

        //CI
        for(int i=0;i<m_ParaConfigTable.wCICount;i++)
        {
            file.read(temp, sizeof(T650_CIPara));
            T650_CIPara m_65Data;
            m_65Data= *KF650_ReversCIPara(temp);
            KF650_CIList.append(m_65Data);
            Pub_CIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65Data);
            Pub_CIList.append(m_data);
        }

        //BO
        for(int i=0;i<m_ParaConfigTable.wBOCount;i++)
        {
            file.read(temp, sizeof(T650_BOPara));
            T650_BOPara m_65Data;
            m_65Data= *KF650_ReversBOPara(temp);
            KF650_BOList.append(m_65Data);
            Pub_BOPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65Data);
            Pub_BOList.append(m_data);
        }

        //AO
        for(int i=0;i<m_ParaConfigTable.wAOCount;i++)
        {
            file.read(temp, sizeof(T650_AOPara));
            T650_AOPara m_65Data;
            m_65Data= *KF650_ReversAOPara(temp);
            KF650_AOList.append(m_65Data);
            Pub_AOPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65Data);
            Pub_AOList.append(m_data);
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

        //DBI
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            int size =file.read(temp, sizeof(T650_DBIPara));
            if(size!=sizeof(T650_DBIPara))
            {
                break;
            }
            Function_ver =CHINA_DPI;
            KF650_DBIList.append(*KF650_ReversDBIPara(temp));
            T650_DBIPara m_65Data;
            m_65Data= *KF650_ReversDBIPara(temp);
            KF650_DBIList.append(m_65Data);
            Pub_DBIPara m_data;
            m_data.iDeviceType=iCurrentModuleType;
            m_data.Convert(m_65Data);
            Pub_DBIList.append(m_data);
        }
    }


    file.close();
}

T130_RelayDispTable CModuleObj::KF130_ReversRelayDispTable(char* data)
{
    T130_RelayDispTable sample;
    memcpy((void*)&sample,data,sizeof(T130_RelayDispTable));
    if(Little_Flag==0)
    {
        sample.wInChannelSrcCount = CONVERTWORD(sample.wInChannelSrcCount);
        sample.wInChannelCount = CONVERTWORD(sample.wInChannelCount);
        sample.wOutChannelCount = CONVERTWORD(sample.wOutChannelCount);
        sample.wCFCount = CONVERTWORD(sample.wCFCount);
        sample.wSWCount = CONVERTWORD(sample.wSWCount);
        sample.wConfigWordCount = CONVERTWORD(sample.wConfigWordCount);
        sample.wSETCount = CONVERTWORD(sample.wSETCount);
        sample.wPublicSETCount = CONVERTWORD(sample.wPublicSETCount);
        sample.wRMCount = CONVERTWORD(sample.wRMCount);
        sample.wRECount = CONVERTWORD(sample.wRECount);

        sample.wDataNameCount = CONVERTWORD(sample.wDataNameCount);
        sample.wTCCount = CONVERTWORD(sample.wTCCount);
        sample.wAnalogChannelCount = CONVERTWORD(sample.wAnalogChannelCount);
        sample.wDigitalChannelCount = CONVERTWORD(sample.wDigitalChannelCount);
        sample.wMapBitObjCount = CONVERTWORD(sample.wMapBitObjCount);
        sample.Rsv[0] = CONVERTWORD(sample.Rsv[0]);
        sample.Rsv[1] = CONVERTWORD(sample.Rsv[1]);
        sample.Rsv[2] = CONVERTWORD(sample.Rsv[2]);
        sample.Rsv[3] = CONVERTWORD(sample.Rsv[3]);
        sample.Rsv[4] = CONVERTWORD(sample.Rsv[4]);
    }
    return sample;
}

T650_RelayDispTable CModuleObj::KF650_ReversRelayDispTable(char* data)
{
    T650_RelayDispTable sample;
    memcpy((void*)&sample,data,sizeof(T130_RelayDispTable));
    if(Little_Flag==0)
    {
        sample.wSWCount = CONVERTWORD(sample.wSWCount);
        sample.wConfigWordCount = CONVERTWORD(sample.wConfigWordCount);
        sample.wSETCount = CONVERTWORD(sample.wSETCount);
        sample.wSETAreaCount = CONVERTWORD(sample.wSETAreaCount);
        sample.wPublicSETCount = CONVERTWORD(sample.wPublicSETCount);
        sample.wRTCount = CONVERTWORD(sample.wRTCount);
        sample.wCFCount = CONVERTWORD(sample.wCFCount);
        sample.wRMCount = CONVERTWORD(sample.wRMCount);
        sample.wRECount = CONVERTWORD(sample.wRECount);
        sample.wRWCount = CONVERTWORD(sample.wRWCount);
        sample.wDataNameCount = CONVERTWORD(sample.wDataNameCount);
        sample.wTCCount = CONVERTWORD(sample.wTCCount);
        sample.wMapBitObjCount = CONVERTWORD(sample.wMapBitObjCount);
        sample.wFLCount = CONVERTWORD(sample.wFLCount);
        sample.Rsv[0] = CONVERTWORD(sample.Rsv[0]);
        sample.Rsv[1] = CONVERTWORD(sample.Rsv[1]);
    }
    return sample;
}

T130_Dist_Disp* CModuleObj::KF130_ReversDistDisp(char* data)
{
    T130_Dist_Disp *sample = new T130_Dist_Disp;

    memcpy(sample->strDevName, data, 64);
    sample->wSampleRate = MAKEWORD(data[65],data[64]);
    sample->wSysFrequency = MAKEWORD(data[67],data[66]);
    sample->dwTotalSampleNum = MAKEDWORD(MAKEWORD(data[71],data[70]), MAKEWORD(data[69],data[68]));
    sample->dwPrevSampleNum = MAKEDWORD(MAKEWORD(data[75],data[74]), MAKEWORD(data[73],data[72]));
    sample->wRecordCapacity = MAKEWORD(data[77],data[76]);
    sample->wRvs = MAKEWORD(data[79],data[78]);
    return sample;
}

T650_Dist_Disp* CModuleObj::KF650_ReversDistDisp(char* data)
{
    T650_Dist_Disp *sample = new T650_Dist_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strDevName, data, 64);
        sample->wSampleRate = MAKEWORD(data[64],data[65]);
        sample->wSysFrequency = MAKEWORD(data[66],data[67]);
        sample->dwTotalSampleNum = MAKEDWORD(MAKEWORD(data[68],data[69]), MAKEWORD(data[70],data[71]));
        sample->dwPrevSampleNum = MAKEDWORD(MAKEWORD(data[72],data[73]), MAKEWORD(data[74],data[75]));
        sample->wRecordCapacity = MAKEWORD(data[76],data[77]);
        sample->wAnalogChannelNum = MAKEWORD(data[78],data[79]);
        sample->wDigitalChannelNum = MAKEWORD(data[80],data[81]);
        sample->wRvs= MAKEWORD(data[82],data[83]);
    }else
    {
        memcpy(sample->strDevName, data, 64);
        sample->wSampleRate = MAKEWORD(data[65],data[64]);
        sample->wSysFrequency = MAKEWORD(data[67],data[66]);
        sample->dwTotalSampleNum = MAKEDWORD(MAKEWORD(data[71],data[70]), MAKEWORD(data[69],data[68]));
        sample->dwPrevSampleNum = MAKEDWORD(MAKEWORD(data[75],data[74]), MAKEWORD(data[73],data[72]));
        sample->wRecordCapacity = MAKEWORD(data[77],data[76]);
        sample->wAnalogChannelNum = MAKEWORD(data[79],data[78]);
        sample->wDigitalChannelNum = MAKEWORD(data[81],data[80]);
        sample->wRvs= MAKEWORD(data[83],data[82]);
    }


    return sample;
}

TChannelSrc_Disp* CModuleObj::ReverInChannelSrcDisp(char* data)
{
    TChannelSrc_Disp *sample = new TChannelSrc_Disp;

    memcpy(sample->strCHName, data, 32);

    return sample;
}

TChannel_Disp* CModuleObj::ReversInChannelDisp(char* data)
{
    TChannel_Disp *sample = new TChannel_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strCHName, data, 32);
        memcpy(sample->strUnit, data + 32, 8);
        sample->dwCtrlWord = MAKEDWORD(MAKEWORD(data[40],data[41]), MAKEWORD(data[42],data[43]));

        sample->wMeasureRange = MAKEWORD(data[44],data[45]);
        sample->wChannelType = MAKEWORD(data[46],data[47]);
        sample->wRangeMax = MAKEWORD(data[48],data[49]);
        sample->wRangeMin = MAKEWORD(data[50],data[51]);
        sample->wRsv[0] = MAKEWORD(data[52],data[53]);
        sample->wRsv[1] = MAKEWORD(data[54],data[55]);
        sample->wRsv[2] = MAKEWORD(data[56],data[57]);
        sample->wRsv[3] = MAKEWORD(data[58],data[59]);
    }else
    {
        memcpy(sample->strCHName, data, 32);
        memcpy(sample->strUnit, data + 32, 8);
        sample->dwCtrlWord = MAKEDWORD(MAKEWORD(data[43],data[42]), MAKEWORD(data[41],data[40]));

        sample->wMeasureRange = MAKEWORD(data[45],data[44]);
        sample->wChannelType = MAKEWORD(data[47],data[46]);
        sample->wRangeMax = MAKEWORD(data[49],data[48]);
        sample->wRangeMin = MAKEWORD(data[51],data[50]);
        sample->wRsv[0] = MAKEWORD(data[53],data[52]);
        sample->wRsv[1] = MAKEWORD(data[55],data[54]);
        sample->wRsv[2] = MAKEWORD(data[57],data[56]);
        sample->wRsv[3] = MAKEWORD(data[59],data[58]);
        // memset(sample->wRsv,0,4);
    }

    return sample;
}

TOutputCH_Disp* CModuleObj::ReversOutChannelDisp(char* data)
{
    TOutputCH_Disp *sample = new TOutputCH_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strSymbol, data, 8);
        sample->wControl = MAKEWORD(data[8],data[9]);
        sample->wCHIndex = MAKEWORD(data[10],data[11]);
        sample->wRange = MAKEWORD(data[12],data[13]);
        sample->wRangeMax = MAKEWORD(data[14],data[15]);
        sample->wRangeMin = MAKEWORD(data[16],data[17]);
        sample->wRsv[0]= MAKEWORD(data[18],data[19]);
        sample->wRsv[1]= MAKEWORD(data[20],data[21]);
        sample->wRsv[2]= MAKEWORD(data[22],data[23]);
        sample->wRsv[3]= MAKEWORD(data[24],data[25]);
        sample->wRsv[4]= MAKEWORD(data[26],data[27]);
        sample->wRsv[5]= MAKEWORD(data[28],data[29]);
        sample->wRsv[6]= MAKEWORD(data[30],data[31]);
        sample->wRsv[7]= MAKEWORD(data[32],data[33]);
        sample->wRsv[8]= MAKEWORD(data[34],data[35]);
        sample->wRsv[9]= MAKEWORD(data[36],data[37]);
        sample->wRsv[10]= MAKEWORD(data[38],data[39]);
    }else
    {
        memcpy(sample->strSymbol, data, 8);
        sample->wControl = MAKEWORD(data[9],data[8]);
        sample->wCHIndex = MAKEWORD(data[11],data[10]);
        sample->wRange = MAKEWORD(data[13],data[12]);
        sample->wRangeMax = MAKEWORD(data[15],data[14]);
        sample->wRangeMin = MAKEWORD(data[17],data[16]);
        sample->wRsv[0]= MAKEWORD(data[19],data[18]);
        sample->wRsv[1]= MAKEWORD(data[21],data[20]);
        sample->wRsv[2]= MAKEWORD(data[23],data[22]);
        sample->wRsv[3]= MAKEWORD(data[25],data[24]);
        sample->wRsv[4]= MAKEWORD(data[27],data[26]);
        sample->wRsv[5]= MAKEWORD(data[29],data[28]);
        sample->wRsv[6]= MAKEWORD(data[31],data[30]);
        sample->wRsv[7]= MAKEWORD(data[33],data[32]);
        sample->wRsv[8]= MAKEWORD(data[35],data[34]);
        sample->wRsv[9]= MAKEWORD(data[37],data[36]);
        sample->wRsv[10]= MAKEWORD(data[39],data[38]);
    }


    return sample;
}

TCF_Disp* CModuleObj::ReversCFDisp(char* data)
{
    TCF_Disp *sample = new TCF_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strSymbol, data, 8);
        sample->wCof = MAKEWORD(data[8],data[9]);
        sample->wRet = MAKEWORD(data[10],data[11]);
    }else
    {
        memcpy(sample->strSymbol, data, 8);
        sample->wCof = MAKEWORD(data[9],data[8]);
        sample->wRet = MAKEWORD(data[11],data[10]);
    }


    return sample;
}

TFL_Disp* CModuleObj::ReversFLDisp(char* data)
{
    TFL_Disp *sample = new TFL_Disp;
    if(Little_Flag==1)
    {
        sample->wControl = MAKEWORD(data[0],data[1]);
        sample->byNetAddr =data[2];
        sample->byFLNo = data[3];
        sample->dwMNetIP = MAKEDWORD(MAKEWORD(data[4],data[5]), MAKEWORD(data[6],data[7]));
        sample->dwSNetIP = MAKEDWORD(MAKEWORD(data[8],data[9]), MAKEWORD(data[10],data[11]));
        sample->dwRsv= MAKEDWORD(MAKEWORD(data[12],data[13]), MAKEWORD(data[14],data[15]));
    }else
    {
        sample->wControl = MAKEWORD(data[1],data[0]);
        sample->byNetAddr =data[2];
        sample->byFLNo = data[3];
        sample->dwMNetIP = MAKEDWORD(MAKEWORD(data[7],data[6]), MAKEWORD(data[5],data[4]));
        sample->dwSNetIP = MAKEDWORD(MAKEWORD(data[11],data[10]), MAKEWORD(data[9],data[8]));
        sample->dwRsv= MAKEDWORD(MAKEWORD(data[15],data[14]), MAKEWORD(data[13],data[12]));
    }

    return sample;
}

T130_RM_Disp* CModuleObj::KF130_ReversRMDisp(char* data)
{
    T130_RM_Disp *sample = new T130_RM_Disp;
    memcpy((void*)sample,data,sizeof(T130_RM_Disp));
    if(Little_Flag==0)
    {

        sample->dwCtrlWord = CONVERTDWORD(sample->dwCtrlWord);
        sample->wDec = CONVERTWORD(sample->wDec);
        sample->wIndex = CONVERTWORD(sample->wIndex);
        sample->wAttr = CONVERTWORD(sample->wAttr);
        sample->wCHIndex = CONVERTWORD(sample->wCHIndex);
        sample->wCFIndex = CONVERTWORD(sample->wCFIndex);
        sample->wRsv[0] = CONVERTWORD(sample->wRsv[0]);
        sample->wRsv[1]  = CONVERTWORD(sample->wRsv[1]);
        sample->wRsv[2]  = CONVERTWORD(sample->wRsv[2]);
    }

    return sample;
}

T650_RM_Disp* CModuleObj::KF650_ReversRMDisp(char* data)
{
    T650_RM_Disp *sample = new T650_RM_Disp;
    memcpy((void*)sample,data,sizeof(T650_RM_Disp));
    if(Little_Flag==0)
    {
        sample->wIndex = CONVERTWORD(sample->wIndex );
        sample->wRTIndex = CONVERTWORD(sample->wRTIndex );
        sample->wAttr = CONVERTWORD(sample->wAttr );
        sample->wCFIndex = CONVERTWORD(sample->wCFIndex );
    }
    return sample;
}

T130_SW_Disp* CModuleObj::KF130_ReversSWDisp(char* data)
{
    T130_SW_Disp *sample = new T130_SW_Disp;

    memcpy(sample->strCHName, data, 32);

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

    memcpy(sample->strCHName, data, 32);

    return sample;
}

T650_CFG_Disp* CModuleObj::KF650_ReversCFGDisp(char* data)
{
    T650_CFG_Disp *sample = new T650_CFG_Disp;

    memcpy(sample->strCHName, data, 20);

    return sample;
}
TDCP3L_SET_Disp* CModuleObj::DCP3L_ReversSETDisp(char* data)
{
    TDCP3L_SET_Disp *sample = new TDCP3L_SET_Disp;
    memcpy((void*)sample,(void*)data,sizeof(TDCP3L_SET_Disp));
    if(Little_Flag==0)
    {
        sample->fMaxValue=CONVERTFLOAT(sample->fMaxValue);
        sample->fMinValue=CONVERTFLOAT(sample->fMinValue);
        sample->wCFG=ReversWord(sample->wCFG);
        sample->wItemStart=ReversWord(sample->wItemStart);
        sample->wItemNum=ReversWord(sample->wItemNum);
        sample->wDec=ReversWord(sample->wDec);
        sample->wCFIndex=ReversWord(sample->wCFIndex);
        for(int i=0;i<3;i++)
        {
            sample->wRsv[i]=ReversWord(sample->wRsv[i]);
        }
    }
    return sample;
}

T130_SET_Disp* CModuleObj::KF130_ReversSETDisp(char* data)
{
    T130_SET_Disp *sample = new T130_SET_Disp;
    memcpy((void*)sample,(void*)data,sizeof(T130_SET_Disp));
    if(Little_Flag==0)
    {
        sample->fMaxValue=CONVERTFLOAT(sample->fMaxValue);
        sample->fMinValue=CONVERTFLOAT(sample->fMinValue);
        sample->wCFG=ReversWord(sample->wCFG);
        sample->wItemStart=ReversWord(sample->wItemStart);
        sample->wItemNum=ReversWord(sample->wItemNum);
        sample->wDec=ReversWord(sample->wDec);
        sample->wCFIndex=ReversWord(sample->wCFIndex);
        for(int i=0;i<3;i++)
        {
            sample->wRsv[i]=ReversWord(sample->wRsv[i]);
        }
    }
    return sample;
}

T650_SET_Disp* CModuleObj::KF650_ReversSETDisp(char* data)
{
    T650_SET_Disp *sample = new T650_SET_Disp;
    memcpy((void*)sample,(void*)data,sizeof(T650_SET_Disp));
    if(Little_Flag==0)
    {
        sample->fMaxValue = CONVERTFLOAT(sample->fMaxValue);
        sample->fMinValue = CONVERTFLOAT(sample->fMinValue);
        sample->wCFG =CONVERTWORD(sample->wCFG);
        sample->wItemStart =CONVERTWORD(sample->wItemStart);
        sample->wItemNum =CONVERTWORD(sample->wItemNum);
        sample->wDec =CONVERTWORD(sample->wDec);
        sample->wCFIndex =CONVERTWORD(sample->wCFIndex);
        for(int i=0;i<3;i++)
        {
            sample->wRsv[i] =CONVERTWORD(sample->wRsv[i]);
        }
    }
    return sample;
}

T130_PublicSET_Disp* CModuleObj::KF130_ReversPublicSETDisp(char* data)
{
    T130_PublicSET_Disp *sample = new T130_PublicSET_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strCHName, data, 32);
        memcpy(sample->strSymbol, data + 32, 16);
        memcpy(&(sample->fMaxValue), data + 48, 4);
        memcpy(&(sample->fMinValue), data + 52, 4);
        //        sample->fMaxValue = Reversfloat(sample->fMaxValue);
        //        sample->fMinValue = Reversfloat(sample->fMinValue);
        memcpy(sample->strUnit, data + 56, 8);
        sample->wItemStart = MAKEWORD(data[64],data[65]);
        sample->wItemNum = MAKEWORD(data[66],data[67]);
        sample->wDec = MAKEWORD(data[68],data[69]);
        sample->wCFIndex = MAKEWORD(data[70],data[71]);
        memcpy(sample->byRsv, data+72, 4);
    }else
    {
        memcpy(sample->strCHName, data, 32);
        memcpy(sample->strSymbol, data + 32, 16);
        memcpy(&(sample->fMaxValue), data + 48, 4);
        memcpy(&(sample->fMinValue), data + 52, 4);
        sample->fMaxValue = CONVERTFLOAT(sample->fMaxValue);
        sample->fMinValue = CONVERTFLOAT(sample->fMinValue);
        memcpy(sample->strUnit, data + 56, 8);
        sample->wItemStart = MAKEWORD(data[65],data[64]);
        sample->wItemNum = MAKEWORD(data[67],data[66]);
        sample->wDec = MAKEWORD(data[69],data[68]);
        sample->wCFIndex = MAKEWORD(data[71],data[70]);
        memcpy(sample->byRsv, data+72, 4);
    }

    return sample;
}

T650_PublicSET_Disp* CModuleObj::KF650_ReversPublicSETDisp(char* data)
{
    T650_PublicSET_Disp *sample = new T650_PublicSET_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strCHName, data, 20);
        memcpy(sample->strSymbol, data + 20, 16);
        memcpy(&(sample->fMaxValue), data + 36, 4);
        memcpy(&(sample->fMinValue), data + 40, 4);
        memcpy(sample->strUnit, data + 44, 8);
        sample->wItemStart = MAKEWORD(data[52],data[53]);
        sample->wItemNum = MAKEWORD(data[54],data[55]);
        sample->wDec = data[56];
        sample->wCFIndex = data[57];
    }else
    {
        memcpy(sample->strCHName, data, 20);
        memcpy(sample->strSymbol, data + 20, 16);
        memcpy(&(sample->fMaxValue), data + 36, 4);
        memcpy(&(sample->fMinValue), data + 40, 4);
        sample->fMaxValue = CONVERTFLOAT(sample->fMaxValue);
        sample->fMinValue = CONVERTFLOAT(sample->fMinValue);
        memcpy(sample->strUnit, data + 44, 8);
        sample->wItemStart = MAKEWORD(data[53],data[52]);
        sample->wItemNum = MAKEWORD(data[55],data[54]);
        sample->wDec = data[56];
        sample->wCFIndex = data[57];
    }
    memcpy(sample->byRsv, data+58, 6);

    return sample;
}


T130_RE_Disp* CModuleObj::KF130_ReversREDisp(char* data)
{
    T130_RE_Disp *sample = new T130_RE_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strCHName, data, 32);
        sample->wInf = MAKEWORD(data[32],data[33]);
        sample->wFD = MAKEWORD(data[34],data[35]);

        for (int i = 0; i < MAX_FD_NUM; i++)
        {
            sample->wFDList[i] = MAKEWORD(data[36 + i*2],data[37 + i*2]);
        }

        for (int i = 0; i < MAX_FD_NUM; i++)
        {
            sample->wRMList[i] = MAKEWORD(data[36 + MAX_FD_NUM*2 + i*2],data[37 + MAX_FD_NUM*2+ i*2]);
        }
    }else
    {
        memcpy(sample->strCHName, data, 32);
        sample->wInf = MAKEWORD(data[33],data[32]);
        sample->wFD = MAKEWORD(data[35],data[34]);

        for (int i = 0; i < MAX_FD_NUM; i++)
        {
            sample->wFDList[i] = MAKEWORD(data[37 + i*2],data[36 + i*2]);
        }

        for (int i = 0; i < MAX_FD_NUM; i++)
        {
            sample->wRMList[i] = MAKEWORD(data[37 + MAX_FD_NUM*2 + i*2],data[36 + MAX_FD_NUM*2+ i*2]);
        }
    }


    return sample;
}

T650_RE_Disp* CModuleObj::KF650_ReversREDisp(char* data)
{
    T650_RE_Disp *sample = new T650_RE_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strCHName, data, 20);
        sample->wInf = MAKEWORD(data[20],data[21]);
        sample->wFD = MAKEWORD(data[22],data[23]);

        for (int i = 0; i < KF65_MAX_FD_NUM; i++)
        {
            sample->wRMList[i] = MAKEWORD(data[24 + i*2],data[25 + i*2]);
        }

    }else
    {
        memcpy(sample->strCHName, data, 20);
        sample->wInf = MAKEWORD(data[21],data[20]);
        sample->wFD = MAKEWORD(data[23],data[22]);

        for (int i = 0; i < KF65_MAX_FD_NUM; i++)
        {
            sample->wRMList[i] = MAKEWORD(data[25 + i*2],data[24 + i*2]);
        }

    }

    return sample;
}

T130_AC_Disp* CModuleObj::KF130_ReversACDisp(char* data)
{
    T130_AC_Disp *sample = new T130_AC_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strName, data, 16);
        memcpy(sample->strUnit, data + 16, 8);
        sample->wChannelIndex = MAKEWORD(data[24],data[25]);
        sample->wCompressMultiple = MAKEWORD(data[26],data[27]);
        memcpy(sample->byRsv, data+28, 4);
    }else
    {
        memcpy(sample->strName, data, 16);
        memcpy(sample->strUnit, data + 16, 8);
        sample->wChannelIndex = MAKEWORD(data[25],data[24]);
        sample->wCompressMultiple = MAKEWORD(data[27],data[26]);
        memcpy(sample->byRsv, data+28, 4);
    }

    return sample;
}

T650_AC_Disp* CModuleObj::KF650_ReversACDisp(char* data)
{
    T650_AC_Disp *sample = new T650_AC_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strName, data, 16);
        memcpy(sample->strUnit, data + 16, 8);
        sample->wChannelIndex = MAKEWORD(data[24],data[25]);
        sample->wCoefIndex = MAKEWORD(data[26],data[27]);
        sample->wRTIndex = MAKEWORD(data[28],data[29]);
        sample->wCompressMultiple = MAKEWORD(data[30],data[31]);
        sample->wCFRatio = MAKEWORD(data[32],data[33]);

    }else
    {
        memcpy(sample->strName, data, 16);
        memcpy(sample->strUnit, data + 16, 8);
        sample->wChannelIndex = MAKEWORD(data[25],data[24]);
        sample->wCoefIndex = MAKEWORD(data[27],data[26]);
        sample->wRTIndex = MAKEWORD(data[29],data[28]);
        sample->wCompressMultiple = MAKEWORD(data[31],data[30]);
        sample->wCFRatio = MAKEWORD(data[33],data[32]);

    }
    memcpy(sample->byRsv, data+34, 8);
    return sample;
}

T130_DC_Disp* CModuleObj::KF130_ReversDCDisp(char* data)
{
    T130_DC_Disp *sample = new T130_DC_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strCHName, data, 16);
        sample->wRelayMacro = MAKEWORD(data[17],data[16]);
        sample->wRsv=MAKEWORD(data[19],data[18]);
    }else
    {
        memcpy(sample->strCHName, data, 16);
        sample->wRelayMacro = MAKEWORD(data[16],data[17]);
        sample->wRsv=MAKEWORD(data[18],data[19]);
    }

    return sample;
}

T650_DC_Disp* CModuleObj::KF650_ReversDCDisp(char* data)
{
    T650_DC_Disp *sample = new T650_DC_Disp;
    if(Little_Flag==1)
    {
        memcpy(sample->strCHName, data, 8);
        sample->wRelayMacro = MAKEWORD(data[8],data[9]);
        sample->wRsv=MAKEWORD(data[10],data[11]);
    }else
    {
        memcpy(sample->strCHName, data, 8);
        sample->wRelayMacro = MAKEWORD(data[9],data[8]);
        sample->wRsv=MAKEWORD(data[11],data[10]);
    }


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

    memcpy(sample->strCHName, data, 32);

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
    if(Little_Flag==1)
    {
        memcpy(sample->strStationName, data, 20);
        sample->wControl = MAKEWORD(data[20],data[21]);
        sample->bySelfAddr = data[22];
        sample->bySideAddr = data[23];
        sample->dwSideIp = MAKEDWORD(MAKEWORD(data[24],data[25]), MAKEWORD(data[26],data[27]));
        sample->dwBaud = MAKEDWORD(MAKEWORD(data[28],data[29]), MAKEWORD(data[30],data[31]));
        sample->bySMBStart = data[32];
        sample->bySMBNum = data[33];
        sample->byRMBStart = data[34];
        sample->byRMBNum = data[35];
        sample->dwRsv = MAKEDWORD(MAKEWORD(data[36],data[37]), MAKEWORD(data[38],data[39]));
    }else
    {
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
        sample->dwRsv = MAKEDWORD(MAKEWORD(data[39],data[38]), MAKEWORD(data[37],data[36]));

    }


    return sample;
}

void CModuleObj::analysisDispFile()
{
    QString name = moduleFilePath +"/RELAYDISP.DAR";
    QFile file(name);

    if(!file.open(QIODevice::ReadOnly))
    {
        NoteBox("Error", "Opne RELAYDISP.DAR file failed");
        return;
    }

    char temp[256];

    file.read(temp, sizeof(TFileHead));
    m_RelaydispFileHead = ReversFileHead(temp);
    char temp1[20];
    memset(temp1,0,20);
    memcpy(temp1,(void*)&m_RelaydispFileHead.sysTime,sizeof(TSYSTIME));
    strCurrentModuleType.clear();
    strCurrentModuleType.append(temp1);
    if(strCurrentModuleType.contains("DCP",Qt::CaseInsensitive))
    {
        //解析配置表
        file.read(temp, sizeof(T130_RelayDispTable));
        m_T130_RelayDispTable = KF130_ReversRelayDispTable(temp);

        int pos ;
        pos =file.pos();
        //录波参数只有一条
        file.read(temp, sizeof(T130_Dist_Disp));
        T130_Dist_Disp m_13Data =*KF130_ReversDistDisp(temp);
        KF130_DistList.append(m_13Data);
        Pub_Dist_Disp m_dat;
        m_dat.iDeviceType=iCurrentModuleType;
        m_dat.Convert(m_13Data);
        Pub_DistList.append(m_dat);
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
            T130_RM_Disp m_13Data =*KF130_ReversRMDisp(temp);
            KF130_RMList.append(m_13Data);
            Pub_RM_Disp m_data;
            m_data.iDeviceType =iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_RMList.append(m_data);
        }

        //软压板
        for(int i=0;i<m_T130_RelayDispTable.wSWCount;i++)
        {
            file.read(temp, sizeof(T130_SW_Disp));
            T130_SW_Disp m_13Data=*KF130_ReversSWDisp(temp);
            KF130_SWList.append(m_13Data);
            Pub_SW_Disp m_data;
            m_data.iDeviceType =iCurrentModuleType;
            m_data.Convert(m_13Data);
            Pub_SWList.append(m_data);
        }

        //配置字描述
        for(int i=0;i<m_T130_RelayDispTable.wConfigWordCount;i++)
        {
            file.read(temp, sizeof(T130_CFG_Disp));
            T130_CFG_Disp *m_disp =KF130_ReversCFGDisp(temp);
            KF130_configWordList.append(*m_disp);
            Pub_CFG_Disp m_date;
            m_date.iDeviceType =iCurrentModuleType;
            m_date.SetName(m_disp->strCHName);
            Pub_ConfigWordList.append(m_date);
        }

        //定值描述
        for(int i=0;i<m_T130_RelayDispTable.wSETCount; i++)
        {
            file.read(temp, sizeof(T130_SET_Disp));
            T130_SET_Disp *Set_Disp =KF130_ReversSETDisp(temp);
            KF130_SETList.append(*Set_Disp);
            Pub_SET_Disp m_disp;
            m_disp.iDeviceType=iCurrentModuleType;
            m_disp.Convert(*Set_Disp);
            Pub_SETList.append(m_disp);
        }

        //辅助定值描述
        for(int i=0;i<m_T130_RelayDispTable.wPublicSETCount;i++)
        {
            file.read(temp, sizeof(T130_PublicSET_Disp));
            T130_PublicSET_Disp m_13Data =*KF130_ReversPublicSETDisp(temp);
            KF130_publicSETList.append(m_13Data);
            Pub_PublicSET_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_publicSETList.append(m_data);
        }

        //保护动作描述
        for(int i=0;i<m_T130_RelayDispTable.wRECount;i++)
        {
            file.read(temp, sizeof(T130_RE_Disp));
            T130_RE_Disp m_13Data =*KF130_ReversREDisp(temp);
            KF130_REList.append(m_13Data);
            Pub_RE_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_REList.append(m_data);
        }

        //模拟通道描述
        for(int i=0;i< m_T130_RelayDispTable.wAnalogChannelCount;i++)
        {
            file.read(temp, sizeof(T130_AC_Disp));
            T130_AC_Disp m_13Data =*KF130_ReversACDisp(temp);
            KF130_ACList.append(m_13Data);
            Pub_AC_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_ACList.append(m_data);
        }

        //数字通道描述
        for(int i=0;i<m_T130_RelayDispTable.wDigitalChannelCount;i++)
        {
            file.read(temp, sizeof(T130_DC_Disp));
            T130_DC_Disp m_13Data =*KF130_ReversDCDisp(temp);
            KF130_DCList.append(m_13Data);
            Pub_DC_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_DCList.append(m_data);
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
            T130_TC_Disp m_13Data =*KF130_ReversTCDisp(temp);
            KF130_TCList.append(m_13Data);
            Pub_TC_Disp m_data;
            m_data.Convert(m_13Data);
            Pub_TCList.append(m_data);
        }

        //镜像位
        for(int i=0; i<m_T130_RelayDispTable.wMapBitObjCount; i++)
        {
            file.read(temp, sizeof(TMapBitObj_Disp));
            MBOList.append(*ReversMBODisp(temp));
        }
    }
    else
    {
        //解析配置表
        file.read(temp, sizeof(T650_RelayDispTable));
        m_T650_RelayDispTable = KF650_ReversRelayDispTable(temp);

        //软压板
        for(int i=0;i<m_T650_RelayDispTable.wSWCount;i++)
        {
            file.read(temp, sizeof(T650_SW_Disp));
            T650_SW_Disp m_65Data =*KF650_ReversSWDisp(temp);
            KF650_SWList.append(m_65Data);
            Pub_SW_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_SWList.append(m_data);
        }

        //配置字描述
        for(int i=0;i<m_T650_RelayDispTable.wConfigWordCount;i++)
        {
            file.read(temp, sizeof(T650_CFG_Disp));
            T650_CFG_Disp *m_disp =KF650_ReversCFGDisp(temp);
            KF650_configWordList.append(*m_disp);
            Pub_CFG_Disp m_date;
            m_date.iDeviceType =iCurrentModuleType;
            m_date.SetName(m_disp->strCHName);
            Pub_ConfigWordList.append(m_date);
        }

        //定值描述
        for(int i=0;i<m_T650_RelayDispTable.wSETCount; i++)
        {
            file.read(temp, sizeof(T650_SET_Disp));
            T650_SET_Disp *Set_Disp =KF650_ReversSETDisp(temp);
            KF650_SETList.append(*Set_Disp);
            Pub_SET_Disp m_disp;
            m_disp.iDeviceType=iCurrentModuleType;
            m_disp.Convert(*Set_Disp);
            Pub_SETList.append(m_disp);
        }

        //辅助定值描述
        for(int i=0;i<m_T650_RelayDispTable.wPublicSETCount;i++)
        {
            file.read(temp, sizeof(T650_PublicSET_Disp));
            T650_PublicSET_Disp m_65Data =*KF650_ReversPublicSETDisp(temp);
            KF650_publicSETList.append(m_65Data);
            Pub_PublicSET_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_publicSETList.append(m_data);
        }

        //系数描述
        for(int i=0;i<m_T650_RelayDispTable.wCFCount; i++)
        {
            file.read(temp, sizeof(TCF_Disp));
            CFList.append(*ReversCFDisp(temp));
        }

        //保护测量值描述
        for(int i=0;i<m_T650_RelayDispTable.wRMCount;i++)
        {
            file.read(temp, sizeof(T650_RM_Disp));
            T650_RM_Disp m_65Data =*KF650_ReversRMDisp(temp);
            KF650_RMList.append(m_65Data);
            Pub_RM_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_RMList.append(m_data);
        }


        //保护动作描述
        for(int i=0;i<m_T650_RelayDispTable.wRECount;i++)
        {
            file.read(temp, sizeof(T650_RE_Disp));
            T650_RE_Disp m_65Data =*KF650_ReversREDisp(temp);
            KF650_REList.append(m_65Data);
            Pub_RE_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_REList.append(m_data);
        }

        //录波参数只有一条
        file.read(temp, sizeof(T650_Dist_Disp));
        T650_Dist_Disp m_65dat =*KF650_ReversDistDisp(temp);
        KF650_DistList.append(m_65dat);
        Pub_Dist_Disp m_data;
        m_data.Convert(m_65dat);
        Pub_DistList.append(m_data);

        //模拟通道描述
        m_wAnalogChannelNum = KF650_DistList.at(0).wAnalogChannelNum;
        m_wDigitalChannelNum = KF650_DistList.at(0).wDigitalChannelNum;
        for(int i=0;i< m_wAnalogChannelNum;i++)
        {
            file.read(temp, sizeof(T650_AC_Disp));
            T650_AC_Disp m_65Data =*KF650_ReversACDisp(temp);
            KF650_ACList.append(m_65Data);
            Pub_AC_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_ACList.append(m_data);
        }

        //数字通道描述
        for(int i = 0; i < m_wDigitalChannelNum; i++)
        {
            file.read(temp, sizeof(T650_DC_Disp));
            T650_DC_Disp m_65Data =*KF650_ReversDCDisp(temp);
            KF650_DCList.append(m_65Data);
            Pub_DC_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_DCList.append(m_data);
        }

        //名称表描述
        for(int i=0;i<m_T650_RelayDispTable.wDataNameCount;i++)
        {
            file.read(temp, sizeof(TDataName_Disp));
            DataNameList.append(*ReversDataNameDisp(temp));
        }

        //传动描述
        for(int i=0;i<m_T650_RelayDispTable.wTCCount;i++)
        {
            file.read(temp, sizeof(T650_TC_Disp));
            T650_TC_Disp m_65Data =*KF650_ReversTCDisp(temp);
            KF650_TCList.append(m_65Data);
            Pub_TC_Disp m_data;
            m_data.Convert(m_65Data);
            Pub_TCList.append(m_data);
        }

        //镜像位
        for(int i=0; i<m_T650_RelayDispTable.wMapBitObjCount; i++)
        {
            file.read(temp, sizeof(TMapBitObj_Disp));
            MBOList.append(*ReversMBODisp(temp));
        }

        //测距
        for(int i=0; i<m_T650_RelayDispTable.wFLCount; i++)
        {
            file.read(temp, sizeof(TFL_Disp));
            FLList.append(*ReversFLDisp(temp));
        }
    }
    file.close();

}

T13_TRelayDataTable CModuleObj::T13_ReversRelayDataTable(char* data)
{
    T13_TRelayDataTable sample;
    memcpy((char*)&sample, data, sizeof(T13_TRelayDataTable));
    if(Little_Flag==0)
    {
        sample.wInChannelSrcCount = CONVERTWORD(sample.wInChannelSrcCount);
        sample.wInChannelCount = CONVERTWORD(sample.wInChannelCount);
        sample.wCFCount = CONVERTWORD(sample.wCFCount);
        sample.wSWCount = CONVERTWORD(sample.wSWCount);
        sample.wCFGCount = CONVERTWORD(sample.wCFGCount);
        sample.wSETCount = CONVERTWORD(sample.wSETCount);
        sample.wSETAreaCount = CONVERTWORD(sample.wSETAreaCount);
        sample.wSETAreaCurCount = CONVERTWORD(sample.wSETAreaCurCount);
        sample.wSETAreaCurBCount = CONVERTWORD(sample.wSETAreaCurBCount);
        sample.wPublicSETCount = CONVERTWORD(sample.wPublicSETCount);
        sample.Rsv[0] = CONVERTWORD(sample.Rsv[0]);
        sample.Rsv[1] = CONVERTWORD(sample.Rsv[1]);
        sample.Rsv[2] = CONVERTWORD(sample.Rsv[2]);
        sample.Rsv[3] = CONVERTWORD(sample.Rsv[3]);
        sample.Rsv[4] = CONVERTWORD(sample.Rsv[4]);
        sample.Rsv[5] = CONVERTWORD(sample.Rsv[5]);

    }

    return sample;
}

TMCoef_Data* CModuleObj::ReversCFData(char* data)
{
    TMCoef_Data *sample = new TMCoef_Data;
    memcpy((char*)sample,data,sizeof(TMCoef_Data));
    if(Little_Flag==0)
    {
        sample->lMeasureCoef=CONVERTDWORD( sample->lMeasureCoef);
    }


    return sample;
}

TCHS_Data* CModuleObj::ReversCHSData(char* data)
{
    TCHS_Data* sample = new TCHS_Data;
    memcpy((char*)sample,data,sizeof(TCHS_Data));
    if(Little_Flag==0)
    {
        sample->dwValue=CONVERTDWORD( sample->dwValue);
    }

    return sample;
}

TCHLP_Data* CModuleObj::ReversCHLPData(char*data )
{
    TCHLP_Data *sample = new TCHLP_Data;
    memcpy((char*)sample,data,sizeof(TCHLP_Data));
    if(Little_Flag==0)
    {
        sample->lZerlDrift=CONVERTDWORD( sample->lZerlDrift);
    }

    return sample;
}

TCHLPOFF_Data* CModuleObj::ReversCHLPOffData(char* data)
{
    TCHLPOFF_Data *sample = new TCHLPOFF_Data;
    memcpy((char*)sample,data,sizeof(TCHLPOFF_Data));
    if(Little_Flag==0)
    {
        sample->lZerlDriftOffset=CONVERTDWORD( sample->lZerlDriftOffset);
    }

    return sample;
}

TCHFV_Data* CModuleObj::ReversCHFVData(char* data)
{
    TCHFV_Data *sample = new TCHFV_Data;
    memcpy((char*)sample,data,sizeof(TCHFV_Data));
    if(Little_Flag==0)
    {
        sample->lFullValue=CONVERTDWORD( sample->lFullValue);
    }

    return sample;
}

TSW_Data* CModuleObj::ReversSWData(char *data)
{
    TSW_Data *sample = new TSW_Data;
    memcpy((char*)sample,data,sizeof(TSW_Data));
    if(Little_Flag==0)
    {
        sample->dwValue=CONVERTWORD( sample->dwValue);
        sample->dwReValue=CONVERTDWORD( sample->dwReValue);
    }

    return sample;
}

TSET_Data* CModuleObj::ReversSETData(char*data )
{
    TSET_Data *sample = new TSET_Data;
    memcpy((char*)sample,data,sizeof(TSET_Data));
    if(Little_Flag==0)
    {
        sample->fSetData= CONVERTFLOAT(sample->fSetData);
    }
    return sample;
}

TPublicSET_Data* CModuleObj::ReversPublicSETData(char* data)
{
    TPublicSET_Data *sample = new TPublicSET_Data;
    memcpy((char*)sample,data,sizeof(TPublicSET_Data));
    if(Little_Flag==0)
    {
        sample->fSysSetData= CONVERTFLOAT(sample->fSysSetData);
    }
    return sample;
}
Para_5A* CModuleObj::ReversCoef5AData(char* data)
{
    Para_5A *sample = new Para_5A;
    memcpy((char*)sample,data,sizeof(Para_5A));
    if(Little_Flag==0)
    {
        sample->lPare= CONVERTFLOAT(sample->lPare);
    }
    return sample;
}

Para_1A* CModuleObj::ReversCoef1AData(char* data)
{
    Para_1A *sample = new Para_1A;
    memcpy((char*)sample,data,sizeof(Para_1A));
    if(Little_Flag==0)
    {
        sample->lPare= CONVERTFLOAT(sample->lPare);
    }
    return sample;
}

void CModuleObj::analysisDataFile()
{
    if (isKF13Device(strCurrentModuleType))
    {
        QString name = moduleFilePath +"/RELAYDATA.DAR";
        QFile file(name);

        if(!file.open(QIODevice::ReadOnly))
        {
            NoteBox(("Error"), ("Open RELAYDATA.DAR file"));
            return;
        }
        //        TFileHead m_RelayDataFileHead;
        char temp[0XFFFF];
        memset(temp,0,0XFFFF);
        file.read(temp, sizeof(TFileHead));
        m_RelayDataFileHead = ReversFileHead(temp);


        //解析配置表
        //T13_TRelayDataTable m_TRelayDataTable;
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
        Pub_SETDataList.clear();
        for(int i=0;i<m13_TRelayDataTable.wPublicSETCount;i++)
        {
            memset(temp,0,0XFFFF);
            file.read(temp, sizeof(TPublicSET_Data));
            Pub_SETDataList.append(*ReversPublicSETData(temp));
        }

        file.read(temp,sizeof(DWORD));


        file.close();
    }
    else if (isKF65Device(strCurrentDeviceType))
    {
        QString name = moduleFilePath +"/RELAYDATA.DAR";
        QFile file(name);

        if(!file.open(QIODevice::ReadOnly))
        {
            NoteBox(("Error"), ("Open RELAYDATA.DAR file"));
            return;
        }
        //        TFileHead m_RelayDataFileHead;
        char temp[0XFFFF];
        memset(temp,0,0XFFFF);
        file.read(temp, sizeof(TFileHead));
        m_RelayDataFileHead = ReversFileHead(temp);


        //解析配置表
        //T65_TRelayDataTable m_TRelayDataTable;
        memset(temp,0,0XFFFF);
        file.read(temp, sizeof(T65_TRelayDataTable));
        m65_TRelayDataTable = T65_ReversRelayDataTable(temp);
        memset(temp,0,0XFFFF);
        file.read(temp, sizeof(TSW_Data));
        SWDataList.append(*ReversSWData(temp));

        for(int j=0;j<m65_TRelayDataTable.nSETArea;j++)
        {
            int pos =file.pos();
            for(int i=0;i<m65_TRelayDataTable.nSET;i++)
            {
                memset(temp,0,0XFFFF);
                file.read(temp, sizeof(TSET_Data));
                SETDataList[j].append(*ReversSETData(temp));
            }
            //CRC校验
            file.read(temp,sizeof(DWORD));
        }
        int pos =file.pos();
        for(int i=0;i<m65_TRelayDataTable.nSystemSET;i++)
        {
            memset(temp,0,0XFFFF);
            file.read(temp, sizeof(TPublicSET_Data));
            Pub_SETDataList.append(*ReversPublicSETData(temp));
        }
        file.read(temp,sizeof(DWORD));
        Para5AList.clear();
        Para1AList.clear();
        pos =file.pos();
        for(int i=0;i<m65_TRelayDataTable.nCF;i++)
        {
            memset(temp,0,0XFFFF);
            file.read(temp, sizeof(Para_5A));
            Para5AList.append(*ReversCoef5AData(temp));
        }
        file.read(temp,sizeof(DWORD));
        pos =file.pos();
        for(int i=0;i<m65_TRelayDataTable.nCF;i++)
        {
            memset(temp,0,0XFFFF);
            file.read(temp, sizeof(Para_1A));
            Para1AList.append(*ReversCoef1AData(temp));
        }
        file.read(temp,sizeof(DWORD));
        file.close();
    }

}

void CModuleObj::clearNameDataList()
{
    NameDataList.clear();
}
void CModuleObj::RewriteNameList()
{
    TFileHead_OS	fileHead;
    QString name = moduleFilePath +"/Main.os";
    QFile os_file;
    os_file.setFileName(name);
    if(!os_file.open(QIODevice::ReadWrite))
    {
        NoteBox("Error", "Open Main.os file failed");
        return ;
    }
    os_file.read((char*)&fileHead, sizeof(TFileHead_OS));
    WORD File_Count ;
    os_file.read((char*)&File_Count, sizeof(WORD));
    int iseek=0;
    iseek=sizeof(TFileHead_OS)+sizeof(WORD)+File_Count*sizeof(FILE_LEN);
    QList<FILE_LEN> file_lsit;
    for(int i=0;i<File_Count;i++)
    {
        FILE_LEN m_data;
        os_file.read((char*)&m_data, sizeof(FILE_LEN));
        file_lsit.append(m_data);
    }
    for(int i=0;i<file_lsit.size();i++)
    {
        FILE_LEN m_data=file_lsit.at(i);
        QString file_name =QString(m_data.name);
        if(file_name.compare("NameDefine.DAR",Qt::CaseInsensitive)==0)
        {
            os_file.seek(os_file.pos()+sizeof(TFileHead)+sizeof(TNameConfigTable));
            int count =0;
            for(int i=0;i<m_TNameConfTable.wAICount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
            }
            count+=m_TNameConfTable.wAICount;
            for(int i=0;i<m_TNameConfTable.wBICount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
                os_file.write((char*)&m_data.Rsv[0],sizeof(WORD));
                os_file.write((char*)&m_data.Rsv[1],sizeof(WORD));
            }
            count+=m_TNameConfTable.wBICount;
            for(int i=0;i<m_TNameConfTable.wBICount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
            }
            count+=m_TNameConfTable.wBICount;
            for(int i=0;i<m_TNameConfTable.wCICount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
            }
            count+=m_TNameConfTable.wCICount;
            for(int i=0;i<m_TNameConfTable.wBOCount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
            }
            count+=m_TNameConfTable.wBOCount;
            for(int i=0;i<m_TNameConfTable.wInChannelCount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
            }
            count+=m_TNameConfTable.wInChannelCount;
            for(int i=0;i<m_TNameConfTable.wOutChannelCount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
            }
            count+=m_TNameConfTable.wOutChannelCount;
            for(int i=0;i<m_TNameConfTable.wRMCount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
            }
            count+=m_TNameConfTable.wRMCount;
            for(int i=0;i<m_TNameConfTable.wTCCount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
                os_file.write((char*)&m_data.Rsv[0],sizeof(WORD));
                os_file.write((char*)&m_data.Rsv[1],sizeof(WORD));
            }
            count+=m_TNameConfTable.wTCCount;
            for(int i=0;i<m_TNameConfTable.wAnalogChannelCount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
            }
            count+=m_TNameConfTable.wAnalogChannelCount;
            for(int i=0;i<m_TNameConfTable.wDigitalChannelCount;i++)
            {
                NameConf m_data =NameDataList.at(i+count);
                os_file.write(m_data.name,NAME_MAX_LEN);
            }
            count+=m_TNameConfTable.wDigitalChannelCount;
            char temp[0XFFFF];
            os_file.seek(iseek);
            os_file.read(temp,m_data.Len-sizeof(WORD));
            WORD Crc =CheckSum333(temp,m_data.Len-sizeof(WORD));
            char ch;
            ch= LOBYTE(Crc);
            MainOS_file.write(&ch,sizeof(char));
            ch= HIBYTE(Crc);
            MainOS_file.write(&ch,sizeof(char));
            break;
        }
        iseek+=m_data.Len;
        os_file.seek(iseek);
    }
    os_file.close();
}
void CModuleObj::clearAllList()
{
    //常规参数
    DIList.clear();
    DAIList.clear();
    AIList.clear();
    KF130_BIList.clear();
    KF650_BIList.clear();
    Pub_BIList.clear();
    KF130_DBIList.clear();
    KF650_DBIList.clear();
    Pub_DBIList.clear();
    KF130_CIList.clear();
    KF650_CIList.clear();
    Pub_CIList.clear();
    KF130_BOList.clear();
    KF650_BOList.clear();
    Pub_BOList.clear();
    KF130_AOList.clear();
    KF650_AOList.clear();
    Pub_AOList.clear();
    serialList.clear();
    CanBusList.clear();
    EthPortList.clear();
    inChannelSrcList.clear();
    inChannelList.clear();
    outChannelList.clear();
    KF130_SWList.clear();
    KF650_SWList.clear();
    Pub_SWList.clear();
    KF130_configWordList.clear();
    KF650_configWordList.clear();
    Pub_ConfigWordList.clear();
    KF130_SETList.clear();
    KF650_SETList.clear();
    Pub_SETList.clear();
    KF130_publicSETList.clear();
    KF650_publicSETList.clear();
    Pub_publicSETList.clear();
    CFList.clear();
    KF130_RMList.clear();
    KF650_RMList.clear();
    Pub_RMList.clear();
    KF130_REList.clear();
    KF650_REList.clear();
    Pub_REList.clear();
    RWList.clear();
    KF130_DistList.clear();
    KF650_DistList.clear();
    Pub_DistList.clear();
    KF130_ACList.clear();
    KF650_ACList.clear();
    Pub_ACList.clear();
    KF130_DCList.clear();
    KF650_DCList.clear();
    Pub_DCList.clear();
    DataNameList.clear();
    KF130_TCList.clear();
    KF650_TCList.clear();
    Pub_TCList.clear();
    MBOList.clear();
    FLList.clear();
    channelSrcDataList.clear();
    CFDataList.clear();
    LPDataList.clear();
    LPOffDataList.clear();
    fullValueDataList.clear();
    SWDataList.clear();
    Pub_SETDataList.clear();
    for(int i=0;i<KF13_MAX_GROUP_NUM;i++)
    {
        SETDataList[i].clear();
    }
    BIDispList.clear();
    AIDispList.clear();
    CIDispList.clear();
    BODispList.clear();
    AODispList.clear();
    BITimeList.clear();
    Para5AList.clear();
    Para1AList.clear();
    RelayEventList.clear();
    AlarmEventList.clear();
    SoeList.clear();
    OperateRecList.clear();
    NameDataList.clear();
}

TParaDispTable CModuleObj::ReversParaDispTable(char *data)
{
    TParaDispTable	table;
    if(Little_Flag==1)
    {
        table.wAICount = MAKEWORD(data[0],data[1]);
        table.wBICount = MAKEWORD(data[2],data[3]);
        table.wCICount = MAKEWORD(data[4],data[5]);
        table.wBOCount = MAKEWORD(data[6],data[7]);
        table.wAOCount = MAKEWORD(data[8],data[9]);

        table.Rsv[0]= MAKEWORD(data[10],data[11]);
        table.Rsv[1]= MAKEWORD(data[12],data[13]);
        table.Rsv[2]= MAKEWORD(data[14],data[15]);
        table.Rsv[3]= MAKEWORD(data[16],data[17]);
        table.Rsv[4]= MAKEWORD(data[18],data[19]);
        table.Rsv[5]= MAKEWORD(data[20],data[21]);
        table.Rsv[6]= MAKEWORD(data[22],data[23]);
        table.Rsv[7]= MAKEWORD(data[24],data[25]);
        table.Rsv[8]= MAKEWORD(data[26],data[27]);
        table.Rsv[9]= MAKEWORD(data[28],data[29]);
        table.Rsv[10]= MAKEWORD(data[30],data[31]);
    }else
    {
        table.wAICount = MAKEWORD(data[1],data[0]);
        table.wBICount = MAKEWORD(data[3],data[2]);
        table.wCICount = MAKEWORD(data[5],data[4]);
        table.wBOCount = MAKEWORD(data[7],data[6]);
        table.wAOCount = MAKEWORD(data[9],data[8]);
        table.Rsv[0]= MAKEWORD(data[11],data[10]);
        table.Rsv[1]= MAKEWORD(data[13],data[12]);
        table.Rsv[2]= MAKEWORD(data[15],data[14]);
        table.Rsv[3]= MAKEWORD(data[17],data[16]);
        table.Rsv[4]= MAKEWORD(data[19],data[18]);
        table.Rsv[5]= MAKEWORD(data[21],data[20]);
        table.Rsv[6]= MAKEWORD(data[23],data[22]);
        table.Rsv[7]= MAKEWORD(data[25],data[24]);
        table.Rsv[8]= MAKEWORD(data[27],data[26]);
        table.Rsv[9]= MAKEWORD(data[29],data[28]);
        table.Rsv[10]= MAKEWORD(data[31],data[30]);
    }

    return table;
}
TNameConfigTable  CModuleObj::ReversNameConfigTable(char *data)
{
    TNameConfigTable	table;
    memcpy((void*)&table,data,sizeof(TNameConfigTable));
    if(Little_Flag==0)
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

void CModuleObj::analysisParaDispFile()
{
    //初始化
    memset(&m_TParaDispTable, 0, sizeof(TParaDispTable));
    BIDispList.clear();

    QString name = moduleFilePath +"/ParaDisp.DAR";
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
void CModuleObj::analysisParaDispFile(QString filepath)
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
bool CModuleObj::analysisEepromFile()
{
    //初始化


    //analysisParaDispFile();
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
        if(Little_Flag==1)
        {
            m_Time_Debounce.wTime =MAKEWORD(str1,str2);

        }else
        {
            m_Time_Debounce.wTime =MAKEWORD(str2,str1);

        }
        BITimeList.append(m_Time_Debounce);
    }
    Para5AList.clear();
    Para1AList.clear();
    for(int i=0;i<m_T650_RelayDispTable.wCFCount;i++)
    {

        Para_5A m_Para5A;
        if(Little_Flag==1)
            m_Para5A.lPare =MAKELONG(MAKEWORD(temp[0+4*i+1024+512],temp[1+4*i+1024+512]), MAKEWORD(temp[2+4*i+1024+512],temp[3+4*i+1024+512]));
        else
            m_Para5A.lPare =MAKELONG(MAKEWORD(temp[3+4*i+1024+512],temp[2+4*i+1024+512]), MAKEWORD(temp[1+4*i+1024+512],temp[0+4*i+1024+512]));


        Para5AList.append(m_Para5A);
    }
    int s = sizeof(LONG)*(m_T650_RelayDispTable.wCFCount+1)+1024+512;
    for(int i=0;i<m_T650_RelayDispTable.wCFCount;i++)
    {

        Para_1A m_Para1A;
        if(Little_Flag==1)
            m_Para1A.lPare =MAKELONG(MAKEWORD(temp[0+4*i+s],temp[1+4*i+s]), MAKEWORD(temp[2+4*i+s],temp[3+4*i+s]));
        else
            m_Para1A.lPare =MAKELONG(MAKEWORD(temp[3+4*i+s],temp[2+4*i+s]), MAKEWORD(temp[1+4*i+s],temp[0+4*i+s]));
        Para1AList.append(m_Para1A);
    }

    return true;
}

void CModuleObj::ReversBasicConfig(char* data)
{
    if(Little_Flag==1)
    {
        m_TBasicConfig.dwInitFlag = MAKEDWORD(MAKEWORD(data[0],data[1]), MAKEWORD(data[2],data[3]));
        m_TBasicConfig.dwNetAIP = MAKEDWORD(MAKEWORD(data[4],data[5]), MAKEWORD(data[6],data[7]));
        m_TBasicConfig.dwNetAMask = MAKEDWORD(MAKEWORD(data[8],data[9]), MAKEWORD(data[10],data[11]));
        m_TBasicConfig.dwNetAGWIP = MAKEDWORD(MAKEWORD(data[12],data[13]), MAKEWORD(data[14],data[15]));
        m_TBasicConfig.dwNetBIP = MAKEDWORD(MAKEWORD(data[16],data[17]), MAKEWORD(data[18],data[19]));
        m_TBasicConfig.dwNetBMask = MAKEDWORD(MAKEWORD(data[20],data[21]), MAKEWORD(data[22],data[23]));
        m_TBasicConfig.dwNetBGWIP = MAKEDWORD(MAKEWORD(data[24],data[25]), MAKEWORD(data[26],data[27]));
        m_TBasicConfig.wNetAddress =  MAKEWORD(data[28],data[29]);
        memcpy(m_TBasicConfig.chPassWord1,data+30,8);
        memcpy(m_TBasicConfig.chPassWord2,data+38,8);
        m_TBasicConfig.wCheck = MAKEWORD(data[46],data[47]);
    }else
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
    }


    return ;
}
//bacicEvent文件
void CModuleObj::analysisBasiceventFile(int iseek,int len)
{
    SoeList.clear();
    OperateRecList.clear();
    char temp[0XFFFF];
    Reports_file.read(temp, len);
    m_BaciscEventHead =ReversFileHead(temp);
    m_BaciscEventPtrList=ReversBasicEventPtr(&temp[sizeof(TFileHead)]);
    TEventBI m_soe;
    OperateRecord m_operateRecord;
    int seek = sizeof(TbasicEventPtrList)+sizeof(TFileHead);
    if (m_BaciscEventPtrList.nSOEH<m_BaciscEventPtrList.nSOET)
    {
        for (int i =0;i<m_BaciscEventPtrList.nSOET;i++)
        {
            if(Little_Flag==1)
            {
                m_soe.wNo = MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]);
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]);
                m_soe.stTime.Hi = MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]);
            }else
            {
                m_soe.wNo =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]));
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = CONVERTDWORD(MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]));
                m_soe.stTime.Hi = CONVERTWORD(MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]));
            }
            SoeList.append(m_soe);
        }
    }else if (m_BaciscEventPtrList.nSOEH>m_BaciscEventPtrList.nSOET)
    {
        for (int i =m_BaciscEventPtrList.nSOEH;i<=m_BaciscEventPtrList.nMaxSOE;i++)
        {
            if(Little_Flag==1)
            {
                m_soe.wNo = MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]);
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]);
                m_soe.stTime.Hi = MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]);

            }else
            {
                m_soe.wNo =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]));
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = CONVERTDWORD(MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]));
                m_soe.stTime.Hi = CONVERTWORD(MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]));
            }
            SoeList.append(m_soe);
        }
        for (int i =0;i<m_BaciscEventPtrList.nSOET;i++)
        {
            if(Little_Flag==1)
            {
                m_soe.wNo = MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]);
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]);
                m_soe.stTime.Hi = MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]);
            }else
            {
                m_soe.wNo =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]));
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = CONVERTDWORD(MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]));
                m_soe.stTime.Hi = CONVERTWORD(MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]));
            }

            SoeList.append(m_soe);
        }
    }
    seek = sizeof(TbasicEventPtrList)+sizeof(TFileHead)+1024*sizeof(TEventBI);
    if (m_BaciscEventPtrList.nOptRecordH<m_BaciscEventPtrList.nOptRecordT)
    {
        for (int i =0;i<=m_BaciscEventPtrList.nOptRecordT;i++)
        {
            if(Little_Flag==1)
            {
                m_operateRecord.nClass =MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Lo =MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Hi =MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwDevName =MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwOperator =MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwValue =MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwAttr =MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]);


            }else
            {
                m_operateRecord.nClass =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Lo =CONVERTDWORD(MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Hi =CONVERTWORD(MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwDevName =CONVERTDWORD(MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwOperator =CONVERTDWORD(MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwValue =CONVERTDWORD(MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwAttr =CONVERTDWORD(MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]));
            }
            OperateRecList.append(m_operateRecord);
        }
    }else if (m_BaciscEventPtrList.nOptRecordH>m_BaciscEventPtrList.nOptRecordT)
    {
        for (int i =(m_BaciscEventPtrList.nOptRecordH-1);i<m_BaciscEventPtrList.nMaxOptRecord;i++)
        {
            if(Little_Flag==1)
            {
                m_operateRecord.nClass =MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Lo =MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Hi =MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwDevName =MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwOperator =MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwValue =MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwAttr =MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]);


            }else
            {
                m_operateRecord.nClass =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Lo =CONVERTDWORD(MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Hi =CONVERTWORD(MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwDevName =CONVERTDWORD(MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwOperator =CONVERTDWORD(MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwValue =CONVERTDWORD(MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwAttr =CONVERTDWORD(MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]));
            }
            OperateRecList.append(m_operateRecord);
        }
        for (int i =0;i<(m_BaciscEventPtrList.nOptRecordT-1);i++)
        {
            if(Little_Flag==1)
            {
                m_operateRecord.nClass =MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Lo =MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Hi =MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwDevName =MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwOperator =MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwValue =MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwAttr =MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]);
            }else
            {
                m_operateRecord.nClass =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Lo =CONVERTDWORD(MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Hi =CONVERTWORD(MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwDevName =CONVERTDWORD(MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwOperator =CONVERTDWORD(MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwValue =CONVERTDWORD(MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwAttr =CONVERTDWORD(MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]));
            }
            OperateRecList.append(m_operateRecord);
        }
    }

}
//RelayEvent文件
void CModuleObj::analysisRelayeventFile(int iseek,int len)
{
    if (AlarmEventList.size()!=0)
    {
        AlarmEventList.clear();
    }
    if (RelayEventList.size()!=0)
    {
        RelayEventList.clear();
    }
    char temp[0XFFFFF];
    Reports_file.read(temp, len);
    m_RelayEvetntHear =ReversFileHead(temp);
    m_RelayEventPtrList=ReversRelayEventPrt(&temp[sizeof(TFileHead)]);
    int seek = sizeof(TFileHead);
    seek+=sizeof(TRelayEventPtrList);
    KF65_ReadRelayEvent(&temp[seek]);
    seek+=512*128;
    KF65_ReadAlarmEvent(&temp[seek]);
}
void CModuleObj::analysisBasiceventFile()
{
    SoeList.clear();
    OperateRecList.clear();
    QString name = moduleFilePath +"/Basicevent.dat";
    QFile file(name);
    if(file.exists()==false)
    {
        return;
    }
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
    m_BaciscEventPtrList=ReversBasicEventPtr(&temp[sizeof(m_BaciscEventHead)]);
    TEventBI m_soe;
    OperateRecord m_operateRecord;
    int seek = sizeof(TbasicEventPtrList)+sizeof(TFileHead);
    if (m_BaciscEventPtrList.nSOEH<m_BaciscEventPtrList.nSOET)
    {
        for (int i =0;i<m_BaciscEventPtrList.nSOET;i++)
        {
            if(Little_Flag==1)
            {
                m_soe.wNo = MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]);
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]);
                m_soe.stTime.Hi = MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]);
            }else
            {
                m_soe.wNo =(MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]));
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = (MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]));
                m_soe.stTime.Hi = (MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]));
                m_soe.wNo=CONVERTWORD(m_soe.wNo);
                m_soe.bStatus=CONVERTWORD(m_soe.bStatus);
                m_soe.stTime.Lo=CONVERTDWORD(m_soe.stTime.Lo);
                m_soe.stTime.Hi=CONVERTWORD(m_soe.stTime.Hi);
            }
            SoeList.append(m_soe);
        }
    }else if (m_BaciscEventPtrList.nSOEH>m_BaciscEventPtrList.nSOET)
    {
        for (int i =m_BaciscEventPtrList.nSOEH;i<=m_BaciscEventPtrList.nMaxSOE;i++)
        {
            if(Little_Flag==1)
            {
                m_soe.wNo = MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]);
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]);
                m_soe.stTime.Hi = MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]);

            }else
            {
                m_soe.wNo =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]));
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = CONVERTDWORD(MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]));
                m_soe.stTime.Hi = CONVERTWORD(MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]));
            }
            SoeList.append(m_soe);
        }
        for (int i =0;i<m_BaciscEventPtrList.nSOET;i++)
        {
            if(Little_Flag==1)
            {
                m_soe.wNo = MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]);
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]);
                m_soe.stTime.Hi = MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]);
            }else
            {
                m_soe.wNo =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]));
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = CONVERTDWORD(MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]));
                m_soe.stTime.Hi = CONVERTWORD(MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]));
            }

            SoeList.append(m_soe);
        }
    }
    seek = sizeof(TbasicEventPtrList)+sizeof(TFileHead)+1024*sizeof(TEventBI);
    if (m_BaciscEventPtrList.nOptRecordH<m_BaciscEventPtrList.nOptRecordT)
    {
        for (int i =0;i<=m_BaciscEventPtrList.nOptRecordT;i++)
        {
            if(Little_Flag==1)
            {
                m_operateRecord.nClass =MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Lo =MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Hi =MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwDevName =MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwOperator =MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwValue =MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwAttr =MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]);

            }else
            {
                m_operateRecord.nClass =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Lo =CONVERTDWORD(MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Hi =CONVERTWORD(MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwDevName =CONVERTDWORD(MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwOperator =CONVERTDWORD(MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwValue =CONVERTDWORD(MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwAttr =CONVERTDWORD(MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]));
            }
            OperateRecList.append(m_operateRecord);
        }
    }else if (m_BaciscEventPtrList.nOptRecordH>m_BaciscEventPtrList.nOptRecordT)
    {
        for (int i =(m_BaciscEventPtrList.nOptRecordH-1);i<m_BaciscEventPtrList.nMaxOptRecord;i++)
        {
            if(Little_Flag==1)
            {
                m_operateRecord.nClass =MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Lo =MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Hi =MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwDevName =MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwOperator =MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwValue =MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwAttr =MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]);


            }else
            {
                m_operateRecord.nClass =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Lo =CONVERTDWORD(MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Hi =CONVERTWORD(MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwDevName =CONVERTDWORD(MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwOperator =CONVERTDWORD(MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwValue =CONVERTDWORD(MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwAttr =CONVERTDWORD(MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]));
            }
            OperateRecList.append(m_operateRecord);
        }
        for (int i =0;i<(m_BaciscEventPtrList.nOptRecordT-1);i++)
        {
            if(Little_Flag==1)
            {
                m_operateRecord.nClass =MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Lo =MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.absTime.Hi =MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwDevName =MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwOperator =MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwValue =MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]);
                m_operateRecord.dwAttr =MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]);
            }else
            {
                m_operateRecord.nClass =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Lo =CONVERTDWORD(MakeDWord_Fun(&temp[2+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.absTime.Hi =CONVERTWORD(MakeWord_Fun(&temp[6+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwDevName =CONVERTDWORD(MakeDWord_Fun(&temp[8+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwOperator =CONVERTDWORD(MakeDWord_Fun(&temp[12+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwValue =CONVERTDWORD(MakeDWord_Fun(&temp[16+i*sizeof(OperateRecord)+seek]));
                m_operateRecord.dwAttr =CONVERTDWORD(MakeDWord_Fun(&temp[20+i*sizeof(OperateRecord)+seek]));
            }
            OperateRecList.append(m_operateRecord);
        }
    }
    seek = sizeof(TbasicEventPtrList)+sizeof(TFileHead)+1024*sizeof(TEventBI)+sizeof(OperateRecord)*m_BaciscEventPtrList.nMaxRelayStart;
    if (m_BaciscEventPtrList.nDPIH<m_BaciscEventPtrList.nDPIT)
    {
        for (int i =0;i<m_BaciscEventPtrList.nDPIT;i++)
        {
            if(Little_Flag==1)
            {
                m_soe.wNo = MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]);
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]);
                m_soe.stTime.Hi = MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]);
            }else
            {
                m_soe.wNo =(MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]));
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = (MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]));
                m_soe.stTime.Hi = (MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]));
                m_soe.wNo=CONVERTWORD(m_soe.wNo);
                m_soe.bStatus=CONVERTWORD(m_soe.bStatus);
                m_soe.stTime.Lo=CONVERTDWORD(m_soe.stTime.Lo);
                m_soe.stTime.Hi=CONVERTWORD(m_soe.stTime.Hi);
            }
            DPIList.append(m_soe);
        }
    }else if (m_BaciscEventPtrList.nDPIH>m_BaciscEventPtrList.nDPIT)
    {
        for (int i =m_BaciscEventPtrList.nDPIH;i<=m_BaciscEventPtrList.nMaxSOE;i++)
        {
            if(Little_Flag==1)
            {
                m_soe.wNo = MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]);
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]);
                m_soe.stTime.Hi = MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]);

            }else
            {
                m_soe.wNo =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]));
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = CONVERTDWORD(MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]));
                m_soe.stTime.Hi = CONVERTWORD(MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]));
            }
            DPIList.append(m_soe);
        }
        for (int i =0;i<m_BaciscEventPtrList.nDPIT;i++)
        {
            if(Little_Flag==1)
            {
                m_soe.wNo = MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]);
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]);
                m_soe.stTime.Hi = MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]);
            }else
            {
                m_soe.wNo =CONVERTWORD(MakeWord_Fun(&temp[0+i*sizeof(TEventBI)+seek]));
                m_soe.bStatus =temp[2+i*sizeof(TEventBI)+seek];
                m_soe.stTime.Lo = CONVERTDWORD(MakeDWord_Fun(&temp[4+i*sizeof(TEventBI)+seek]));
                m_soe.stTime.Hi = CONVERTWORD(MakeWord_Fun(&temp[8+i*sizeof(TEventBI)+seek]));
            }

            DPIList.append(m_soe);
        }
    }

}
void CModuleObj::analysisRelayeventFile()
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
    if(file.exists()==false)
    {
        return;
    }
    if(!file.open(QIODevice::ReadOnly))
    {
        if (QMessageBox::warning(0, QObject::tr("Warnning"), QObject::tr("Open local Relayevent.dat false!"),
                                 QMessageBox::Ok, QMessageBox::Cancel) == QMessageBox::Ok)

            return;
    }
    if (isKF13Device(strCurrentModuleType))
    {
        char temp[0XFFFFF];
        file.seek(0);
        file.read(temp, file.size ());
        file.close();
        m_RelayEvetntHear =ReversFileHead(temp);
        m_RelayEventPtrList=ReversRelayEventPrt(&temp[sizeof(TFileHead)]);
        int s = sizeof(TFileHead);
        s+=sizeof(TRelayEventPtrList);
        KF13_ReadRelayEvent(&temp[s]);

        s+=512*128;
        KF13_ReadAlarmEvent(&temp[s]);
    }else if (isKF65Device(strCurrentDeviceType))
    {
        char temp[0XFFFFF];
        file.seek(0);
        file.read(temp, file.size ());
        file.close();
        m_RelayEvetntHear =ReversFileHead(temp);
        ReversRelayEventPrt(&temp[sizeof(TFileHead)]);
        int s = sizeof(TFileHead);
        s+=sizeof(TRelayEventPtrList);
        KF65_ReadRelayEvent(&temp[s]);

        s+=512*128;
        KF65_ReadAlarmEvent(&temp[s]);
    }


}
//void CModuleObj::ReversRelayEventPrt(char* data)
//{
//    if(Little_Flag==1)
//    {
//        m_RelayEventPtrList.nMaxRalayAction = MAKEWORD(data[0],data[1]);
//        m_RelayEventPtrList.nRelayActionT = MAKEWORD(data[2],data[3]);
//        m_RelayEventPtrList.nRelayActionH = MAKEWORD(data[4],data[5]);
//        m_RelayEventPtrList.nRelayActionLEDR = MAKEWORD(data[6],data[7]);
//        m_RelayEventPtrList.nRelayActionNet1R = MAKEWORD(data[8],data[9]);
//        m_RelayEventPtrList.nRelayActionNet2R = MAKEWORD(data[10],data[11]);
//        m_RelayEventPtrList.nMaxRalayAlarm = MAKEWORD(data[12],data[13]);
//        m_RelayEventPtrList.nRelayAlarmT = MAKEWORD(data[14],data[15]);
//        m_RelayEventPtrList.nRelayAlarmH = MAKEWORD(data[16],data[17]);
//        m_RelayEventPtrList.nRelayAlarmLEDR = MAKEWORD(data[18],data[19]);
//        m_RelayEventPtrList.nRelayAlarmNet1R = MAKEWORD(data[20],data[21]);
//        m_RelayEventPtrList.nRelayAlarmNet2R = MAKEWORD(data[22],data[23]);
//        m_RelayEventPtrList.nDistCnt = MAKEWORD(data[24],data[25]);
//        for (int i =0;i<7;i++)
//        {
//            m_RelayEventPtrList.Rsv[i]= MAKEWORD(data[26+i*sizeof(WORD)],data[27+i*sizeof(WORD)]);
//        }
//    }else
//    {
//        m_RelayEventPtrList.nMaxRalayAction = MAKEWORD(data[1],data[0]);
//        m_RelayEventPtrList.nRelayActionT = MAKEWORD(data[3],data[2]);
//        m_RelayEventPtrList.nRelayActionH = MAKEWORD(data[5],data[4]);
//        m_RelayEventPtrList.nRelayActionLEDR = MAKEWORD(data[7],data[6]);
//        m_RelayEventPtrList.nRelayActionNet1R = MAKEWORD(data[9],data[8]);
//        m_RelayEventPtrList.nRelayActionNet2R = MAKEWORD(data[11],data[10]);
//        m_RelayEventPtrList.nMaxRalayAlarm = MAKEWORD(data[13],data[12]);
//        m_RelayEventPtrList.nRelayAlarmT = MAKEWORD(data[15],data[14]);
//        m_RelayEventPtrList.nRelayAlarmH = MAKEWORD(data[17],data[16]);
//        m_RelayEventPtrList.nRelayAlarmLEDR = MAKEWORD(data[19],data[18]);
//        m_RelayEventPtrList.nRelayAlarmNet1R = MAKEWORD(data[21],data[20]);
//        m_RelayEventPtrList.nRelayAlarmNet2R = MAKEWORD(data[23],data[22]);
//        m_RelayEventPtrList.nDistCnt = MAKEWORD(data[25],data[24]);
//        for (int i =0;i<7;i++)
//        {
//            m_RelayEventPtrList.Rsv[i]= MAKEWORD(data[27+i*sizeof(WORD)],data[26+i*sizeof(WORD)]);
//        }
//    }

//}
void CModuleObj::KF65_ReadAlarmEvent(char* data)
{
    TAlarmEventStruct m_AlarmEvent;
    memset(m_AlarmEvent.TAlarmEvent.FD_vector,0,50*sizeof(FD_struct));
    DWORD dstr;
    if (m_RelayEventPtrList.nRelayAlarmH<m_RelayEventPtrList.nRelayAlarmT)
    {
        for (int i =0;i<m_RelayEventPtrList.nRelayAlarmT;i++)
        {
            if(Little_Flag==1)
            {
                m_AlarmEvent.nSection	=MAKEWORD(data[0+i*224],data[1+i*224]);
                m_AlarmEvent.wFaultNo	=MAKEWORD(data[2+i*224],data[3+i*224]);
                m_AlarmEvent.TAlarmEvent.nINF = MAKEWORD(data[4+i*224],data[5+i*224]);
                m_AlarmEvent.TAlarmEvent.bStatus = MAKEWORD(data[6+i*224],data[7+i*224]);
                m_AlarmEvent.TAlarmEvent.FD_Num =  MAKEWORD(data[8+i*224],data[9+i*224]);
                m_AlarmEvent.TAlarmEvent.stTime.Hi = MAKEWORD(data[10+i*224],data[11+i*224]);
                m_AlarmEvent.TAlarmEvent.stTime.Lo = MAKEDWORD(MAKEWORD(data[12+i*224],data[13+i*224]), MAKEWORD(data[14+i*224],data[15+i*224]));
                for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
                {
                    m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[17+i*224+j*6],data[16+i*224+j*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[21+i*224+j*6],data[20+i*224+j*6]), MAKEWORD(data[19+i*224+j*6],data[18+i*224+j*6])));
                    m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *(float*)&dstr;
                }
            }else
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
                    m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *(float*)&dstr;
                }
            }

            AlarmEventList.append(m_AlarmEvent);
        }
    }else if (m_RelayEventPtrList.nRelayAlarmH>m_RelayEventPtrList.nRelayAlarmT)
    {
        for (int i =(m_RelayEventPtrList.nRelayAlarmH-1);i<m_RelayEventPtrList.nMaxRalayAlarm;i++)
        {
            if(Little_Flag==1)
            {
                m_AlarmEvent.nSection	=MAKEWORD(data[0+i*224],data[1+i*224]);
                m_AlarmEvent.wFaultNo	=MAKEWORD(data[2+i*224],data[3+i*224]);
                m_AlarmEvent.TAlarmEvent.nINF = MAKEWORD(data[4+i*224],data[5+i*224]);
                m_AlarmEvent.TAlarmEvent.bStatus = MAKEWORD(data[6+i*224],data[7+i*224]);
                m_AlarmEvent.TAlarmEvent.FD_Num =  MAKEWORD(data[8+i*224],data[9+i*224]);
                m_AlarmEvent.TAlarmEvent.stTime.Hi = MAKEWORD(data[10+i*224],data[11+i*224]);
                m_AlarmEvent.TAlarmEvent.stTime.Lo = MAKEDWORD(MAKEWORD(data[12+i*224],data[13+i*224]), MAKEWORD(data[14+i*224],data[15+i*224]));
                for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
                {
                    m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[17+i*224+j*6],data[16+i*224+j*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[21+i*224+j*6],data[20+i*224+j*6]), MAKEWORD(data[19+i*224+j*6],data[18+i*224+j*6])));
                    m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *(float*)&dstr;
                }
            }else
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
                    m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *(float*)&dstr;
                }
            }

            AlarmEventList.append(m_AlarmEvent);
        }
        for (int i =0;i<(m_RelayEventPtrList.nRelayAlarmT-1);i++)
        {
            if(Little_Flag==1)
            {
                m_AlarmEvent.nSection	=MAKEWORD(data[0+i*224],data[1+i*224]);
                m_AlarmEvent.wFaultNo	=MAKEWORD(data[2+i*224],data[3+i*224]);
                m_AlarmEvent.TAlarmEvent.nINF = MAKEWORD(data[4+i*224],data[5+i*224]);
                m_AlarmEvent.TAlarmEvent.bStatus = MAKEWORD(data[6+i*224],data[7+i*224]);
                m_AlarmEvent.TAlarmEvent.FD_Num =  MAKEWORD(data[8+i*224],data[9+i*224]);
                m_AlarmEvent.TAlarmEvent.stTime.Hi = MAKEWORD(data[10+i*224],data[11+i*224]);
                m_AlarmEvent.TAlarmEvent.stTime.Lo = MAKEDWORD(MAKEWORD(data[12+i*224],data[13+i*224]), MAKEWORD(data[14+i*224],data[15+i*224]));
                for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
                {
                    m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[17+i*224+j*6],data[16+i*224+j*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[21+i*224+j*6],data[20+i*224+j*6]), MAKEWORD(data[19+i*224+j*6],data[18+i*224+j*6])));
                    m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *(float*)&dstr;
                }
            }else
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
                    m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *(float*)&dstr;
                }
            }

            AlarmEventList.append(m_AlarmEvent);
        }
    }
}
TbasicEventPtrList CModuleObj::ReversBasicEventPtr(char*data)
{
    TbasicEventPtrList table;
    memcpy((void*)&table,data,sizeof(TbasicEventPtrList));
    if(Little_Flag==0)
    {
        table.nMaxOptRecord = CONVERTWORD(table.nMaxOptRecord);
        table.nMaxRelayStart = CONVERTWORD(table.nMaxRelayStart);
        table.nMaxSOE = CONVERTWORD(table.nMaxSOE);
        table.nOptRecordH = CONVERTWORD(table.nOptRecordH);
        table.nOptRecordT = CONVERTWORD(table.nOptRecordT);
        table.nRelayStartH = CONVERTWORD(table.nRelayStartH);
        table.nRelayStartT = CONVERTWORD(table.nRelayStartT);
        table.nSOEH = CONVERTWORD(table.nSOEH);
        table.nSOET = CONVERTWORD(table.nSOET);
        for (int i =0;i<7;i++)
        {
            table.Rsv[i]= CONVERTWORD(table.Rsv[i]);
        }
    }
    return table;
}
TRelayEventPtrList CModuleObj::ReversRelayEventPrt(char*data)
{
    TRelayEventPtrList table;
    memcpy((void*)&table,data,sizeof(TbasicEventPtrList));
    if(Little_Flag==0)
    {
        table.nMaxRalayAction = CONVERTWORD(table.nMaxRalayAction);
        table.nRelayActionT = CONVERTWORD(table.nRelayActionT);
        table.nRelayActionH = CONVERTWORD(table.nRelayActionH);
        table.nRelayActionLEDR = CONVERTWORD(table.nRelayActionLEDR);
        table.nRelayActionNet1R = CONVERTWORD(table.nRelayActionNet1R);
        table.nRelayActionNet2R = CONVERTWORD(table.nRelayActionNet2R);
        table.nMaxRalayAlarm = CONVERTWORD(table.nMaxRalayAlarm);
        table.nRelayAlarmT = CONVERTWORD(table.nRelayAlarmT);
        table.nRelayAlarmH = CONVERTWORD(table.nRelayAlarmH);
        table.nRelayAlarmLEDR = CONVERTWORD(table.nRelayAlarmLEDR);
        table.nRelayAlarmNet1R = CONVERTWORD(table.nRelayAlarmNet1R);
        table.nRelayAlarmNet2R = CONVERTWORD(table.nRelayAlarmNet2R);
        table.nDistCnt = CONVERTWORD(table.nDistCnt);
        for (int i =0;i<7;i++)
        {
            table.Rsv[i]= CONVERTWORD(table.Rsv[i]);
        }
    }
    return table;
}
void CModuleObj::KF65_ReadRelayEvent(char* data)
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
            if(Little_Flag==1)
            {
                m_RelayEvent.nSection =MakeWord_Fun(&data[0+i*512]);
                m_RelayEvent.wFaultNo =MakeWord_Fun(&data[2+i*512]);

            }else
            {
                m_RelayEvent.nSection =CONVERTWORD(MakeWord_Fun(&data[0+i*512]));
                m_RelayEvent.wFaultNo =CONVERTWORD(MakeWord_Fun(&data[2+i*512]));

            }
            offset =0;
            DWORD dstr;
            m_RelayEvent.RelayEventVect.clear();
            for (int j =0;j<m_RelayEvent.nSection;j++)
            {
                if(Little_Flag==1)
                {
                    m_RelayEventRep.nINF =MakeWord_Fun(&data[4+i*512]);
                    m_RelayEventRep.bStatus =MakeWord_Fun(&data[6+i*512]);
                    m_RelayEventRep.FD_Num =MakeWord_Fun(&data[8+i*512]);
                    m_RelayEventRep.stTime.Hi =MakeWord_Fun(&data[10+i*512]);
                    m_RelayEventRep.stTime.Lo =MakeDWord_Fun(&data[12+i*512]);
                    for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                    {
                        m_RelayEventRep.FD_vector[m].nFDIndex =MakeWord_Fun(&data[16+i*512]);
                        dstr =MakeDWord_Fun(&data[18+i*512]);
                        m_RelayEventRep.FD_vector[m].fFDdata = *(float*)&dstr;
                    }
                    offset += m_RelayEventRep.FD_Num*6+12;

                }else
                {
                    m_RelayEventRep.nINF =CONVERTWORD(MakeWord_Fun(&data[4+i*512]));
                    m_RelayEventRep.bStatus =CONVERTWORD(MakeWord_Fun(&data[6+i*512]));
                    m_RelayEventRep.FD_Num =CONVERTWORD(MakeWord_Fun(&data[8+i*512]));
                    m_RelayEventRep.stTime.Hi =CONVERTWORD(MakeWord_Fun(&data[10+i*512]));
                    m_RelayEventRep.stTime.Lo =CONVERTDWORD(MakeDWord_Fun(&data[12+i*512]));


                    for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                    {
                        m_RelayEventRep.FD_vector[m].nFDIndex =CONVERTWORD(MakeWord_Fun(&data[16+i*512]));
                        dstr =CONVERTDWORD(MakeDWord_Fun(&data[18+i*512]));
                        m_RelayEventRep.FD_vector[m].fFDdata = *(float*)&dstr;
                    }
                    offset += m_RelayEventRep.FD_Num*6+12;

                }
                m_RelayEvent.RelayEventVect.append(m_RelayEventRep);
            }
            RelayEventList.append(m_RelayEvent);
        }
    }else if (m_RelayEventPtrList.nRelayActionT<m_RelayEventPtrList.nRelayActionH)
    {

        for (int i =(m_RelayEventPtrList.nRelayActionH-1);i<m_RelayEventPtrList.nMaxRalayAction;i++)
        {
            if(Little_Flag==1)
            {
                m_RelayEvent.nSection =MakeWord_Fun(&data[0+i*512]);
                m_RelayEvent.wFaultNo =MakeWord_Fun(&data[2+i*512]);

            }else
            {
                m_RelayEvent.nSection =CONVERTWORD(MakeWord_Fun(&data[0+i*512]));
                m_RelayEvent.wFaultNo =CONVERTWORD(MakeWord_Fun(&data[2+i*512]));

            }
            offset =0;
            DWORD dstr;
            m_RelayEvent.RelayEventVect.clear();
            for (int j =0;j<m_RelayEvent.nSection;j++)
            {
                if(Little_Flag==1)
                {
                    m_RelayEventRep.nINF =MakeWord_Fun(&data[4+i*512]);
                    m_RelayEventRep.bStatus =MakeWord_Fun(&data[6+i*512]);
                    m_RelayEventRep.FD_Num =MakeWord_Fun(&data[8+i*512]);
                    m_RelayEventRep.stTime.Hi =MakeWord_Fun(&data[10+i*512]);
                    m_RelayEventRep.stTime.Lo =MakeDWord_Fun(&data[12+i*512]);
                    for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                    {
                        m_RelayEventRep.FD_vector[m].nFDIndex =MakeWord_Fun(&data[16+i*512]);
                        dstr =MakeDWord_Fun(&data[18+i*512]);
                        m_RelayEventRep.FD_vector[m].fFDdata = *(float*)&dstr;
                    }
                    offset += m_RelayEventRep.FD_Num*6+12;

                }else
                {
                    m_RelayEventRep.nINF =CONVERTWORD(MakeWord_Fun(&data[4+i*512]));
                    m_RelayEventRep.bStatus =CONVERTWORD(MakeWord_Fun(&data[6+i*512]));
                    m_RelayEventRep.FD_Num =CONVERTWORD(MakeWord_Fun(&data[8+i*512]));
                    m_RelayEventRep.stTime.Hi =CONVERTWORD(MakeWord_Fun(&data[10+i*512]));
                    m_RelayEventRep.stTime.Lo =CONVERTDWORD(MakeDWord_Fun(&data[12+i*512]));


                    for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                    {
                        m_RelayEventRep.FD_vector[m].nFDIndex =CONVERTWORD(MakeWord_Fun(&data[16+i*512]));
                        dstr =CONVERTDWORD(MakeDWord_Fun(&data[18+i*512]));
                        m_RelayEventRep.FD_vector[m].fFDdata = *(float*)&dstr;
                    }
                    offset += m_RelayEventRep.FD_Num*6+12;

                }
                m_RelayEvent.RelayEventVect.append(m_RelayEventRep);
            }
            RelayEventList.append(m_RelayEvent);
        }
        for (int i =0;i<(m_RelayEventPtrList.nRelayActionT-1);i++)
        {
            if(Little_Flag==1)
            {
                m_RelayEvent.nSection =MakeWord_Fun(&data[0+i*512]);
                m_RelayEvent.wFaultNo =MakeWord_Fun(&data[2+i*512]);

            }else
            {
                m_RelayEvent.nSection =CONVERTWORD(MakeWord_Fun(&data[0+i*512]));
                m_RelayEvent.wFaultNo =CONVERTWORD(MakeWord_Fun(&data[2+i*512]));

            }
            offset =0;
            DWORD dstr;
            m_RelayEvent.RelayEventVect.clear();
            for (int j =0;j<m_RelayEvent.nSection;j++)
            {
                if(Little_Flag==1)
                {
                    m_RelayEventRep.nINF =MakeWord_Fun(&data[4+i*512]);
                    m_RelayEventRep.bStatus =MakeWord_Fun(&data[6+i*512]);
                    m_RelayEventRep.FD_Num =MakeWord_Fun(&data[8+i*512]);
                    m_RelayEventRep.stTime.Hi =MakeWord_Fun(&data[10+i*512]);
                    m_RelayEventRep.stTime.Lo =MakeDWord_Fun(&data[12+i*512]);
                    for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                    {
                        m_RelayEventRep.FD_vector[m].nFDIndex =MakeWord_Fun(&data[16+i*512]);
                        dstr =MakeDWord_Fun(&data[18+i*512]);
                        m_RelayEventRep.FD_vector[m].fFDdata = *(float*)&dstr;
                    }
                    offset += m_RelayEventRep.FD_Num*6+12;

                }else
                {
                    m_RelayEventRep.nINF =CONVERTWORD(MakeWord_Fun(&data[4+i*512]));
                    m_RelayEventRep.bStatus =CONVERTWORD(MakeWord_Fun(&data[6+i*512]));
                    m_RelayEventRep.FD_Num =CONVERTWORD(MakeWord_Fun(&data[8+i*512]));
                    m_RelayEventRep.stTime.Hi =CONVERTWORD(MakeWord_Fun(&data[10+i*512]));
                    m_RelayEventRep.stTime.Lo =CONVERTDWORD(MakeDWord_Fun(&data[12+i*512]));


                    for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                    {
                        m_RelayEventRep.FD_vector[m].nFDIndex =CONVERTWORD(MakeWord_Fun(&data[16+i*512]));
                        dstr =CONVERTDWORD(MakeDWord_Fun(&data[18+i*512]));
                        m_RelayEventRep.FD_vector[m].fFDdata = *(float*)&dstr;
                    }
                    offset += m_RelayEventRep.FD_Num*6+12;

                }
                m_RelayEvent.RelayEventVect.append(m_RelayEventRep);
            }
            RelayEventList.append(m_RelayEvent);

        }
    }
}
void CModuleObj::KF13_ReadAlarmEvent(char* data)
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
            if(Little_Flag==1)
            {
                m_AlarmEvent.nSection=CONVERTWORD(m_AlarmEvent.nSection);
                m_AlarmEvent.wFaultNo=CONVERTWORD(m_AlarmEvent.wFaultNo);
                m_AlarmEvent.TAlarmEvent.nINF=CONVERTWORD(m_AlarmEvent.TAlarmEvent.nINF);
                m_AlarmEvent.TAlarmEvent.bStatus=CONVERTWORD(m_AlarmEvent.TAlarmEvent.bStatus);
                m_AlarmEvent.TAlarmEvent.FD_Num=CONVERTWORD(m_AlarmEvent.TAlarmEvent.FD_Num);
                m_AlarmEvent.TAlarmEvent.stTime.Hi=CONVERTWORD(m_AlarmEvent.TAlarmEvent.stTime.Hi);
                m_AlarmEvent.TAlarmEvent.stTime.Lo=CONVERTDWORD(m_AlarmEvent.TAlarmEvent.stTime.Lo);
            }
            for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
            {
                m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[16+i*128+j*6],data[17+i*128+j*6]);
                dstr = (MAKEDWORD(MAKEWORD(data[18+i*128+j*6],data[19+i*128+j*6]), MAKEWORD(data[20+i*128+j*6],data[21+i*128+j*6])));
                //                if(Little_Flag==1)
                //                {
                //                 m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex=CONVERTWORD(m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex);
                //                 dstr=CONVERTDWORD(dstr);
                //                }
                m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *(float*)&dstr;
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
            if(Little_Flag==1)
            {
                m_AlarmEvent.nSection=CONVERTWORD(m_AlarmEvent.nSection);
                m_AlarmEvent.wFaultNo=CONVERTWORD(m_AlarmEvent.wFaultNo);
                m_AlarmEvent.TAlarmEvent.nINF=CONVERTWORD(m_AlarmEvent.TAlarmEvent.nINF);
                m_AlarmEvent.TAlarmEvent.bStatus=CONVERTWORD(m_AlarmEvent.TAlarmEvent.bStatus);
                m_AlarmEvent.TAlarmEvent.FD_Num=CONVERTWORD(m_AlarmEvent.TAlarmEvent.FD_Num);
                m_AlarmEvent.TAlarmEvent.stTime.Hi=CONVERTWORD(m_AlarmEvent.TAlarmEvent.stTime.Hi);
                m_AlarmEvent.TAlarmEvent.stTime.Lo=CONVERTDWORD(m_AlarmEvent.TAlarmEvent.stTime.Lo);
            }
            for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
            {
                m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[16+i*128+j*6],data[17+i*128+j*6]);
                dstr = (MAKEDWORD(MAKEWORD(data[18+i*128+j*6],data[19+i*128+j*6]), MAKEWORD(data[20+i*128+j*6],data[21+i*128+j*6])));
                //                if(Little_Flag==1)
                //                {
                //                 m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex=CONVERTWORD(m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex);
                //                 dstr=CONVERTDWORD(dstr);
                //                }
                m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *(float*)&dstr;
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
            if(Little_Flag==1)
            {
                m_AlarmEvent.nSection=CONVERTWORD(m_AlarmEvent.nSection);
                m_AlarmEvent.wFaultNo=CONVERTWORD(m_AlarmEvent.wFaultNo);
                m_AlarmEvent.TAlarmEvent.nINF=CONVERTWORD(m_AlarmEvent.TAlarmEvent.nINF);
                m_AlarmEvent.TAlarmEvent.bStatus=CONVERTWORD(m_AlarmEvent.TAlarmEvent.bStatus);
                m_AlarmEvent.TAlarmEvent.FD_Num=CONVERTWORD(m_AlarmEvent.TAlarmEvent.FD_Num);
                m_AlarmEvent.TAlarmEvent.stTime.Hi=CONVERTWORD(m_AlarmEvent.TAlarmEvent.stTime.Hi);
                m_AlarmEvent.TAlarmEvent.stTime.Lo=CONVERTDWORD(m_AlarmEvent.TAlarmEvent.stTime.Lo);
            }
            for (int j =0;j<m_AlarmEvent.TAlarmEvent.FD_Num;j++)
            {
                m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex = MAKEWORD(data[16+i*128+j*6],data[17+i*128+j*6]);
                dstr = (MAKEDWORD(MAKEWORD(data[18+i*128+j*6],data[19+i*128+j*6]), MAKEWORD(data[20+i*128+j*6],data[21+i*128+j*6])));
                //                if(Little_Flag==1)
                //                {
                //                 m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex=CONVERTWORD(m_AlarmEvent.TAlarmEvent.FD_vector[j].nFDIndex);
                //                 dstr=CONVERTDWORD(dstr);
                //                }
                m_AlarmEvent.TAlarmEvent.FD_vector[j].fFDdata = *(float*)&dstr;
            }
            AlarmEventList.append(m_AlarmEvent);
        }
    }
}
void CModuleObj::KF13_ReadRelayEvent(char* data)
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
            if(Little_Flag==1)
            {
                m_RelayEvent.nSection=CONVERTWORD(m_RelayEvent.nSection);
                m_RelayEvent.wFaultNo=CONVERTWORD(m_RelayEvent.wFaultNo);
            }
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
                if(Little_Flag==1)
                {
                    m_RelayEventRep.nINF=CONVERTWORD(m_RelayEventRep.nINF);
                    m_RelayEventRep.bStatus=CONVERTWORD(m_RelayEventRep.bStatus);
                    m_RelayEventRep.FD_Num=CONVERTWORD(m_RelayEventRep.FD_Num);
                    m_RelayEventRep.stTime.Hi=CONVERTWORD(m_RelayEventRep.stTime.Hi);
                    m_RelayEventRep.stTime.Lo=CONVERTDWORD(m_RelayEventRep.stTime.Lo);
                }
                for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                {
                    m_RelayEventRep.FD_vector[m].nFDIndex = MAKEWORD(data[16+i*512+offset+m*6],data[17+i*512+offset+m*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[18+i*512+offset+m*6],data[19+i*512+offset+m*6]), MAKEWORD(data[20+i*512+offset+m*6],data[21+i*512+offset+m*6])));
                    //                    if(Little_Flag==1)
                    //                    {
                    //                     m_RelayEventRep.FD_vector[m].nFDIndex=CONVERTWORD(m_RelayEventRep.FD_vector[m].nFDIndex);
                    //                     dstr=CONVERTDWORD(dstr);
                    //                    }
                    m_RelayEventRep.FD_vector[m].fFDdata = *(float*)&dstr;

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
            if(Little_Flag==1)
            {
                m_RelayEvent.nSection=CONVERTWORD(m_RelayEvent.nSection);
                m_RelayEvent.wFaultNo=CONVERTWORD(m_RelayEvent.wFaultNo);
            }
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
                if(Little_Flag==1)
                {
                    m_RelayEventRep.nINF=CONVERTWORD(m_RelayEventRep.nINF);
                    m_RelayEventRep.bStatus=CONVERTWORD(m_RelayEventRep.bStatus);
                    m_RelayEventRep.FD_Num=CONVERTWORD(m_RelayEventRep.FD_Num);
                    m_RelayEventRep.stTime.Hi=CONVERTWORD(m_RelayEventRep.stTime.Hi);
                    m_RelayEventRep.stTime.Lo=CONVERTDWORD(m_RelayEventRep.stTime.Lo);
                }

                for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                {
                    m_RelayEventRep.FD_vector[m].nFDIndex = MAKEWORD(data[16+i*512+offset+m*6],data[17+i*512+offset+m*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[18+i*512+offset+m*6],data[19+i*512+offset+m*6]), MAKEWORD(data[20+i*512+offset+m*6],data[21+i*512+offset+m*6])));
                    //                    if(Little_Flag==1)
                    //                    {
                    //                     m_RelayEventRep.FD_vector[m].nFDIndex=CONVERTWORD(m_RelayEventRep.FD_vector[m].nFDIndex);
                    //                     dstr=CONVERTDWORD(dstr);
                    //                    }
                    m_RelayEventRep.FD_vector[m].fFDdata = *(float*)&dstr;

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
            if(Little_Flag==1)
            {
                m_RelayEvent.nSection=CONVERTWORD(m_RelayEvent.nSection);
                m_RelayEvent.wFaultNo=CONVERTWORD(m_RelayEvent.wFaultNo);
            }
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
                if(Little_Flag==1)
                {
                    m_RelayEventRep.nINF=CONVERTWORD(m_RelayEventRep.nINF);
                    m_RelayEventRep.bStatus=CONVERTWORD(m_RelayEventRep.bStatus);
                    m_RelayEventRep.FD_Num=CONVERTWORD(m_RelayEventRep.FD_Num);
                    m_RelayEventRep.stTime.Hi=CONVERTWORD(m_RelayEventRep.stTime.Hi);
                    m_RelayEventRep.stTime.Lo=CONVERTDWORD(m_RelayEventRep.stTime.Lo);
                }

                for (int m =0;m<m_RelayEventRep.FD_Num;m++)
                {
                    m_RelayEventRep.FD_vector[m].nFDIndex = MAKEWORD(data[16+i*512+offset+m*6],data[17+i*512+offset+m*6]);
                    dstr = (MAKEDWORD(MAKEWORD(data[18+i*512+offset+m*6],data[19+i*512+offset+m*6]), MAKEWORD(data[20+i*512+offset+m*6],data[21+i*512+offset+m*6])));
                    //                    if(Little_Flag==1)
                    //                    {
                    //                     m_RelayEventRep.FD_vector[m].nFDIndex=CONVERTWORD(m_RelayEventRep.FD_vector[m].nFDIndex);
                    //                     dstr=CONVERTDWORD(dstr);
                    //                    }
                    m_RelayEventRep.FD_vector[m].fFDdata = *(float*)&dstr;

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
    memcpy((char*)&sample, data, sizeof(T65_TRelayDataTable));
    if(Little_Flag==0)
    {
        sample.nSW = CONVERTWORD(sample.nSW);
        sample.nCFG = CONVERTWORD(sample.nCFG);
        sample.nSET = CONVERTWORD(sample.nSET);
        sample.nSETArea = CONVERTWORD(sample.nSETArea);
        sample.nSETAreaCur = CONVERTWORD(sample.nSETAreaCur);
        sample.nSETAreaCurB = CONVERTWORD(sample.nSETAreaCurB);
        sample.nSystemSET = CONVERTWORD(sample.nSystemSET);
        sample.nRT = CONVERTWORD(sample.nRT);
        sample.nCF = CONVERTWORD(sample.nCF);
        for (int i =0;i<7;i++)
        {
            sample.Rsv[i]= CONVERTWORD(sample.Rsv[i]);
        }
    }
    return sample;
}
void CModuleObj::LoadModuleObejct(QString strPath)
{
    setModulePath(strPath);

    clearAllList();
    analysisParaFile();
    analysisDispFile();
    analysisParaDispFile();
    analysisDataFile();
}
QString CModuleObj::GetAIName(int index,bool *ok)
{
    int count =0;
    QString str;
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
    count +=m_TNameConfTable.wAICount;
    QString str;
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
    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    QString str;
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
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetCIName(int index,bool *ok)
{
    int count =0;
    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    QString str;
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
    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    QString str;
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
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetInChannelName(int index,bool *ok)
{
    int count =0;
    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    QString str;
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
    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    QString str;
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
    int count =0;
    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    QString str;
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
    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    count +=m_TNameConfTable.wRMCount;
    QString str;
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
    QByteArray byte;
    byte =QByteArray(NameDataList.at(index+count).name);
    str =GetCorrectUnicode(byte);
    *ok=true;
    return str;
}
QString CModuleObj::GetAIChannelName(int index,bool *ok)
{
    int count =0;
    count +=m_TNameConfTable.wAICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wBICount;
    count +=m_TNameConfTable.wCICount;
    count +=m_TNameConfTable.wBOCount;
    count +=m_TNameConfTable.wInChannelCount;
    count +=m_TNameConfTable.wOutChannelCount;
    count +=m_TNameConfTable.wRMCount;
    count +=m_TNameConfTable.wTCCount;
    QString str;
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
    QString str;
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
void CModuleObj::RewriteFile()
{
#ifdef INTERNATIONAL
    RewriteMainOSFile();

#else
    WritePara( );
    //WriteDisp( );
    WriteData( );
#endif
}
void CModuleObj::RewriteMainOSFile()
{
    TFileHead_OS	fileHead;
    QString name = moduleFilePath +"/Main.os";
    MainOS_file.setFileName(name);
    if(!MainOS_file.open(QIODevice::ReadWrite))
    {
        NoteBox("Error", "Open Main.os file failed");
        return ;
    }
    MainOS_file.read((char*)&fileHead, sizeof(TFileHead_OS));
    WORD File_Count ;
    MainOS_file.read((char*)&File_Count, sizeof(WORD));
    int iseek=0;
    iseek=sizeof(TFileHead_OS)+sizeof(WORD)+File_Count*sizeof(FILE_LEN);
    QList<FILE_LEN> file_lsit;
    for(int i=0;i<File_Count;i++)
    {
        FILE_LEN m_data;
        MainOS_file.read((char*)&m_data, sizeof(FILE_LEN));
        file_lsit.append(m_data);
    }
    for(int i=0;i<file_lsit.size();i++)
    {
        FILE_LEN m_data=file_lsit.at(i);
        QString file_name =QString(m_data.name);
        if(file_name.compare("ParaConf.dar",Qt::CaseInsensitive)==0)
        {
            RewriteParaFile_FromOS(iseek,m_data.Len);
        }
        if(file_name.compare("NameDefine.DAR",Qt::CaseInsensitive)==0)
        {
            //RewriteNameConfFile_FromOS(iseek,m_data.Len);
        }
        if(file_name.compare("Relaydata.DAR",Qt::CaseInsensitive)==0)
        {
            RewriteDataFile_FromOS(iseek,m_data.Len);
        }

        iseek+=m_data.Len;
        MainOS_file.seek(iseek);
    }
    MainOS_file.seek(0);
    TFileHead_OS m_header;
    MainOS_file.read((char*)&m_header,sizeof(TFileHead_OS));
    char* cBuffer=new char[MainOS_file.size()];
    memset(cBuffer, 0, sizeof(MainOS_file.size()));
    int len= MainOS_file.read(cBuffer,MainOS_file.size()-sizeof(TFileHead_OS));
    DWORD dwCrc = helpCalcCRC16(cBuffer, MainOS_file.size()-sizeof(TFileHead_OS), true);
    m_header.dwSize =MainOS_file.size();
    BYTE Byte1, Byte2, Byte3, Byte4;
    Byte1 = HIBYTE(dwCrc);
    Byte2 = LOBYTE(dwCrc);
    Byte3 = 0;
    Byte4 = 0;
    m_header.dwCheck = dwCrc;
    m_header.dwSize=MainOS_file.size();
    MainOS_file.seek(0);
    MainOS_file.write((char*)&m_header,sizeof(TFileHead_OS));
    MainOS_file.close();
    return ;
}
void CModuleObj::RewriteParaFile_FromOS(int iseek,int len)
{
    TFileHead m_filehead;
    MainOS_file.read((char*)&m_filehead,sizeof(TFileHead));
    m_filehead=ReversFileHead((char*)&m_filehead);
    TParaConfigTable	m_ParaTable;
    m_ParaTable =ReversParaConfigTable((char*)&m_ParaConfigTable);
    MainOS_file.write((char*)&m_ParaTable,sizeof(TParaConfigTable));
    for(int i=0;i<DAIList.size();i++)
    {
        TDAIPara *m_para= ReversDAIPara((char*)&DAIList[i]);
        MainOS_file.write((char*)m_para,sizeof(TDAIPara));
    }
    for(int i=0;i<DIList.size();i++)
    {
        TDIPara *m_para= ReversDIPara((char*)&DIList[i]);
        MainOS_file.write((char*)m_para,sizeof(TDIPara));
    }

    if(strCurrentModuleType.contains("DCP",Qt::CaseInsensitive)||strCurrentModuleType.contains("KF13",Qt::CaseInsensitive))
    {
        for(int i=0;i<m_ParaConfigTable.wAICount;i++)
        {
            TAIPara *m_para= ReversAIPara((char*)&AIList[i]);
            MainOS_file.write((char*)m_para,sizeof(TAIPara));
        }
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            T130_BIPara m_para =Pub_BIList[i].GetT13_BIPara();
            T130_BIPara *m_data= KF130_ReversBIPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T130_BIPara));
        }

        for(int i=0;i<m_ParaConfigTable.wCICount;i++)
        {
            T130_CIPara m_para =Pub_CIList[i].GetT130_CIPara();
            T130_CIPara *m_data= KF130_ReversCIPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T130_CIPara));
        }
        for(int i=0;i<m_ParaConfigTable.wBOCount;i++)
        {
            T130_BOPara m_para =Pub_BOList[i].GetT130_BOPara();
            T130_BOPara *m_data= KF130_ReversBOPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T130_BOPara));
        }
        for(int i=0;i<m_ParaConfigTable.wAOCount;i++)
        {
            T130_AOPara m_para =Pub_AOList[i].GetT130_AOPara();
            T130_AOPara *m_data= KF130_ReversAOPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T130_AOPara));
        }
        for(int i=0;i<serialList.size();i++)
        {
            TSerialPara m_para =serialList[i];
            TSerialPara *m_data= ReversSerialPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(TSerialPara));
        }
        for(int i=0;i<CanBusList.size();i++)
        {
            TCanBusPara m_para =CanBusList[i];
            TCanBusPara *m_data= ReversCanBusPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(TCanBusPara));
        }
        for(int i=0;i<EthPortList.size();i++)
        {
            TEthPortPara m_para =EthPortList[i];
            TEthPortPara *m_data= ReversEthPortPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(TEthPortPara));
        }
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            T130_DBIPara m_para =Pub_DBIList[i].GetT130_DBIPara();
            T130_DBIPara *m_data= KF130_ReversDBIPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T130_DBIPara));
        }
    }else
    {
        for(int i=0;i<m_ParaConfigTable.wAICount;i++)
        {
            TAIPara *m_para= ReversAIPara((char*)&AIList[i]);
            MainOS_file.write((char*)m_para,sizeof(TAIPara));
        }
        for(int i=0;i<Pub_BIList.size();i++)
        {
            T650_BIPara m_para =Pub_BIList[i].GetT65_BIPara();
            T650_BIPara *m_data= KF650_ReversBIPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T650_BIPara));
        }

        for(int i=0;i<Pub_CIList.size();i++)
        {
            T650_CIPara m_para =Pub_CIList[i].GetT650_CIPara();
            T650_CIPara *m_data= KF650_ReversCIPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T650_CIPara));
        }
        for(int i=0;i<Pub_BOList.size();i++)
        {
            T650_BOPara m_para =Pub_BOList[i].GetT650_BOPara();
            T650_BOPara *m_data= KF650_ReversBOPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T650_BOPara));
        }
        for(int i=0;i<Pub_AOList.size();i++)
        {
            T650_AOPara m_para =Pub_AOList[i].GetT650_AOPara();
            T650_AOPara *m_data= KF650_ReversAOPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T650_AOPara));
        }
        for(int i=0;i<serialList.size();i++)
        {
            TSerialPara m_para =serialList[i];
            TSerialPara *m_data= ReversSerialPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(TSerialPara));
        }
        for(int i=0;i<CanBusList.size();i++)
        {
            TCanBusPara m_para =CanBusList[i];
            TCanBusPara *m_data= ReversCanBusPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(TCanBusPara));
        }
        for(int i=0;i<EthPortList.size();i++)
        {
            TEthPortPara m_para =EthPortList[i];
            TEthPortPara *m_data= ReversEthPortPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(TEthPortPara));
        }
        for(int i=0;i<Pub_DBIList.size();i++)
        {
            T650_DBIPara m_para =Pub_DBIList[i].GetT650_DBIPara();
            T650_DBIPara *m_data= KF650_ReversDBIPara((char*)&m_para);
            MainOS_file.write((char*)m_data,sizeof(T650_DBIPara));
        }
    }

    MainOS_file.seek(iseek);
    char *temp =new char[0xFFFFFF];
    memset(temp,0,0xFFFFFF);
    MainOS_file.read(temp,len-sizeof(WORD));
    WORD Crc =CheckSum333(temp,len-sizeof(WORD));
    char ch;
    ch= LOBYTE(Crc);
    MainOS_file.write(&ch,sizeof(char));
    ch= HIBYTE(Crc);
    MainOS_file.write(&ch,sizeof(char));
    delete [] temp;
}
void CModuleObj::RewriteDataFile_FromOS(int iseek,int len)
{
    char temp[0XFFFF];
    if((iCurrentModuleType==DEV_DCP3)||(iCurrentModuleType==DEV_DCP3L))
    {
        MainOS_file.seek(iseek+sizeof(T13_TRelayDataTable)+sizeof(TFileHead));
        //通道源
        int pos;
        pos =MainOS_file.pos();
        for(int i = 0; i < m13_TRelayDataTable.wInChannelSrcCount; i++)
        {
            TCHS_Data m_Para =channelSrcDataList.at(i);
            MainOS_file.write((char*)ReversCHSData((char*)&m_Para),sizeof(TCHS_Data));
        }
        MainOS_file.seek(pos);
        memset(temp,0,0XFFFF);
        MainOS_file.read(temp, m13_TRelayDataTable.wInChannelSrcCount*sizeof(TCHS_Data));
        WORD Crc =CheckSum333(temp,m13_TRelayDataTable.wInChannelSrcCount*sizeof(TCHS_Data));
        DWORD dcrc =Crc;
        dcrc|=Crc<<16;
        if(Little_Flag==0)
        {
            dcrc =CONVERTDWORD(dcrc);
        }
        MainOS_file.write((char*)&dcrc, sizeof(DWORD));
        //通道系数
        pos =MainOS_file.pos();
        for(int i = 0; i < m13_TRelayDataTable.wCFCount; i++)
        {
            TMCoef_Data m_Para =CFDataList.at(i);
            MainOS_file.write((char*)ReversCFData((char*)&m_Para),sizeof(TMCoef_Data));
        }
        if(m13_TRelayDataTable.wCFCount!=0)
        {
            MainOS_file.seek(pos);
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, m13_TRelayDataTable.wCFCount*sizeof(TMCoef_Data));
            Crc =CheckSum333(temp,m13_TRelayDataTable.wCFCount*sizeof(TMCoef_Data));
            dcrc =Crc;
            dcrc|=Crc<<16;
            if(Little_Flag==0)
            {
                dcrc =CONVERTDWORD(dcrc);
            }
            MainOS_file.write((char*)&dcrc, sizeof(DWORD));
            pos =MainOS_file.pos();
        }
        //通道零漂
        for(int i = 0; i < m13_TRelayDataTable.wInChannelCount; i++)
        {
            TCHLP_Data m_Para =LPDataList.at(i);
            MainOS_file.write((char*)ReversCHLPData((char*)&m_Para),sizeof(TCHLP_Data));
        }
        if(m13_TRelayDataTable.wInChannelCount!=0)
        {
            MainOS_file.seek(pos);
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, m13_TRelayDataTable.wInChannelCount*sizeof(TCHLP_Data));
            Crc =CheckSum333(temp,m13_TRelayDataTable.wInChannelCount*sizeof(TCHLP_Data));
            dcrc =Crc;
            dcrc|=Crc<<16;

            if(Little_Flag==0)
            {
                dcrc =CONVERTDWORD(dcrc);
            }
            MainOS_file.write((char*)&dcrc, sizeof(DWORD));
            pos =MainOS_file.pos();
        }
        for(int i = 0; i < m13_TRelayDataTable.wInChannelCount; i++)
        {
            TCHFV_Data m_Para =fullValueDataList.at(i);
            MainOS_file.write((char*)ReversCHFVData((char*)&m_Para),sizeof(TCHFV_Data));
        }
        if(m13_TRelayDataTable.wInChannelCount!=0)
        {
            MainOS_file.seek(pos);
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, m13_TRelayDataTable.wInChannelCount*sizeof(TCHFV_Data));
            Crc =CheckSum333(temp,m13_TRelayDataTable.wInChannelCount*sizeof(TCHFV_Data));
            dcrc =Crc;
            dcrc|=Crc<<16;

            if(Little_Flag==0)
            {
                dcrc =CONVERTDWORD(dcrc);
            }
            MainOS_file.write((char*)&dcrc, sizeof(DWORD));
        }
        int icount =m13_TRelayDataTable.wSWCount/32;
        if((m13_TRelayDataTable.wSWCount%32)!=0)
        {
            icount++;
        }
        for(int i=0;i<icount;i++)
        {
            TSW_Data sw_Para =SWDataList.at(i);
            MainOS_file.write((char*)ReversSWData((char*)&sw_Para),sizeof(TSW_Data));
        }

        //定值数据
        for(int j=0;j<m13_TRelayDataTable.wSETAreaCount;j++)
        {
            pos =MainOS_file.pos();
            for(int i=0;i<m13_TRelayDataTable.wSETCount;i++)
            {
                TSET_Data m_Para =SETDataList[j].at(i);
                MainOS_file.write((char*)ReversSETData((char*)&m_Para),sizeof(TSET_Data));

            }
            //CRC校验
            MainOS_file.seek(pos);
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, m13_TRelayDataTable.wSETCount*sizeof(TSET_Data));
            Crc =CheckSum333(temp,m13_TRelayDataTable.wSETCount*sizeof(TSET_Data));
            dcrc =Crc;
            dcrc|=Crc<<16;

            if(Little_Flag==0)
            {
                dcrc =CONVERTDWORD(dcrc);
            }
            MainOS_file.write((char*)&dcrc, sizeof(DWORD));
        }
        pos =MainOS_file.pos();
        for(int i=0;i<m13_TRelayDataTable.wPublicSETCount;i++)
        {
            TPublicSET_Data m_Para =Pub_SETDataList.at(i);
            MainOS_file.write((char*)ReversPublicSETData((char*)&m_Para),sizeof(TPublicSET_Data));
        }

        MainOS_file.seek(pos);
        memset(temp,0,0XFFFF);
        MainOS_file.read(temp, m13_TRelayDataTable.wPublicSETCount*sizeof(TPublicSET_Data));
        Crc =CheckSum333(temp,m13_TRelayDataTable.wPublicSETCount*sizeof(TPublicSET_Data));
        dcrc =Crc;
        dcrc|=Crc<<16;

        if(Little_Flag==0)
        {
            dcrc =CONVERTDWORD(dcrc);
        }
        MainOS_file.write((char*)&dcrc, sizeof(DWORD));
        MainOS_file.seek(iseek);
        memset(temp,0,0XFFFF);
        MainOS_file.read(temp,len- sizeof(WORD));
        Crc =CheckSum333(temp,len- sizeof(WORD));
        char ch= LOBYTE(Crc);
        MainOS_file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        MainOS_file.write(&ch,sizeof(char));
    }else
    {
        MainOS_file.seek(iseek+sizeof(T65_TRelayDataTable)+sizeof(TFileHead));
        int icount =m65_TRelayDataTable.nSW/32;
        if((m65_TRelayDataTable.nSW%32)!=0)
        {
            icount++;
        }
        for(int i=0;i<icount;i++)
        {
            TSW_Data sw_Para =SWDataList.at(i);
            MainOS_file.write((char*)ReversSWData((char*)&sw_Para),sizeof(TSW_Data));
        }
        //定值数据
        int pos=0;
        for(int j=0;j<m65_TRelayDataTable.nSETArea;j++)
        {
            pos =MainOS_file.pos();
            for(int i=0;i<m65_TRelayDataTable.nSET;i++)
            {
                TSET_Data m_Para =SETDataList[j].at(i);
                MainOS_file.write((char*)ReversSETData((char*)&m_Para),sizeof(TSET_Data));
            }
            //CRC校验
            MainOS_file.seek(pos);
            memset(temp,0,0XFFFF);
            MainOS_file.read(temp, m65_TRelayDataTable.nSETArea*sizeof(TSET_Data));
            WORD Crc =CheckSum333(temp,m65_TRelayDataTable.nSET*sizeof(TSET_Data));
            DWORD dcrc =Crc;
            dcrc|=Crc<<16;

            if(Little_Flag==0)
            {
                dcrc =CONVERTDWORD(dcrc);
            }
            MainOS_file.write((char*)&dcrc, sizeof(DWORD));
        }
        pos =MainOS_file.pos();
        for(int i=0;i<m65_TRelayDataTable.nSystemSET;i++)
        {
            TPublicSET_Data m_Para =Pub_SETDataList.at(i);
            MainOS_file.write((char*)ReversPublicSETData((char*)&m_Para),sizeof(TPublicSET_Data));
        }
        //CRC校验
        MainOS_file.seek(pos);
        memset(temp,0,0XFFFF);
        MainOS_file.read(temp, m65_TRelayDataTable.nSystemSET*sizeof(TPublicSET_Data));
        WORD Crc =CheckSum333(temp,m65_TRelayDataTable.nSystemSET*sizeof(TPublicSET_Data));
        DWORD dcrc =Crc;
        dcrc|=Crc<<16;

        if(Little_Flag==0)
        {
            dcrc =CONVERTDWORD(dcrc);
        }
        MainOS_file.write((char*)&dcrc, sizeof(DWORD));
        pos =MainOS_file.pos();
        for(int i=0;i<m65_TRelayDataTable.nCF;i++)
        {
            Para_5A m_Para =Para5AList.at(i);
            MainOS_file.write((char*)ReversCoef5AData((char*)&m_Para),sizeof(Para_5A));

        }
        MainOS_file.seek(pos);
        MainOS_file.read(temp, m65_TRelayDataTable.nCF*sizeof(Para_5A));
        Crc =CheckSum333(temp,m65_TRelayDataTable.nCF*sizeof(Para_5A));
        dcrc =Crc;
        dcrc|=Crc<<16;
        if(Little_Flag==0)
        {
            dcrc =CONVERTDWORD(dcrc);
        }
        MainOS_file.write((char*)&dcrc, sizeof(DWORD));
        pos =MainOS_file.pos();
        for(int i=0;i<m65_TRelayDataTable.nCF;i++)
        {
            Para_5A m_Para =Para5AList.at(i);
            MainOS_file.write((char*)ReversCoef5AData((char*)&m_Para),sizeof(Para_1A));
        }
        MainOS_file.seek(pos);
        MainOS_file.read(temp, m65_TRelayDataTable.nCF*sizeof(Para_1A));
        Crc =CheckSum333(temp,m65_TRelayDataTable.nCF*sizeof(Para_1A));
        dcrc =Crc;
        dcrc|=Crc<<16;

        if(Little_Flag==0)
        {
            dcrc =CONVERTDWORD(dcrc);
        }
        MainOS_file.write((char*)&dcrc, sizeof(DWORD));
        MainOS_file.seek(iseek);
        memset(temp,0,0XFFFF);
        MainOS_file.read(temp,len- sizeof(WORD));
        Crc =CheckSum333(temp,len- sizeof(WORD));
        char ch= LOBYTE(Crc);
        MainOS_file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        MainOS_file.write(&ch,sizeof(char));
    }

}
void CModuleObj::LoadDBTranslation(int index)
{
    QString key =QString::number(index)+".DBbhs";
    if(Language_map.keys().contains(key))
    {
        Block_Info info = Language_map.value(key);
        analysisDBbhsFile_FromOS(info.seek,info.size);
    }
}

void CModuleObj::RewriteNameConfFile_FromOS(int iseek,int len)
{
    TFileHead m_filehead;
    m_filehead=ReversFileHead((char*)&m_NameConfFileHead);
    MainOS_file.write((char*)&m_filehead,sizeof(TFileHead));
    TNameConfigTable	m_ParaTable;
    m_ParaTable =ReversNameConfigTable((char*)&m_TNameConfTable);
    MainOS_file.write((char*)&m_ParaTable,sizeof(TNameConfigTable));
    int count =0;
    for(int i=0;i<m_TNameConfTable.wAICount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        MainOS_file.write(m_data.name,NAME_MAX_LEN);
    }
    count +=m_TNameConfTable.wAICount;
    for(int i=0;i<m_TNameConfTable.wBICount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        if(Little_Flag==0)
        {
            m_data.Rsv[0]=CONVERTWORD(m_data.Rsv[0]);
            m_data.Rsv[1]=CONVERTWORD(m_data.Rsv[1]);
        }
        MainOS_file.write((char*)&m_data,sizeof(NameConf));
    }
    count +=m_TNameConfTable.wBICount;
    for(int i=0;i<m_TNameConfTable.wBICount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        MainOS_file.write(m_data.name,NAME_MAX_LEN);
    }
    count +=m_TNameConfTable.wBICount;
    for(int i=0;i<m_TNameConfTable.wCICount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        MainOS_file.write(m_data.name,NAME_MAX_LEN);
    }
    count +=m_TNameConfTable.wCICount;
    for(int i=0;i<m_TNameConfTable.wBOCount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        if(Little_Flag==0)
        {
            m_data.Rsv[0]=CONVERTWORD(m_data.Rsv[0]);
            m_data.Rsv[1]=CONVERTWORD(m_data.Rsv[1]);
        }
        MainOS_file.write(m_data.name,sizeof(NameConf));
    }
    count +=m_TNameConfTable.wBOCount;
    for(int i=0;i<m_TNameConfTable.wInChannelCount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        MainOS_file.write(m_data.name,NAME_MAX_LEN);
    }
    count +=m_TNameConfTable.wInChannelCount;
    for(int i=0;i<m_TNameConfTable.wOutChannelCount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        MainOS_file.write(m_data.name,NAME_MAX_LEN);
    }
    count +=m_TNameConfTable.wOutChannelCount;
    for(int i=0;i<m_TNameConfTable.wRMCount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        MainOS_file.write(m_data.name,NAME_MAX_LEN);
    }
    count +=m_TNameConfTable.wRMCount;
    for(int i=0;i<m_TNameConfTable.wTCCount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        if(Little_Flag==0)
        {
            m_data.Rsv[0]=CONVERTWORD(m_data.Rsv[0]);
            m_data.Rsv[1]=CONVERTWORD(m_data.Rsv[1]);
        }
        MainOS_file.write((char*)&m_data,sizeof(NameConf));
    }
    count +=m_TNameConfTable.wTCCount;
    for(int i=0;i<m_TNameConfTable.wAnalogChannelCount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        MainOS_file.write(m_data.name,NAME_MAX_LEN);
    }
    count +=m_TNameConfTable.wAnalogChannelCount;
    for(int i=0;i<m_TNameConfTable.wDigitalChannelCount;i++)
    {
        NameConf m_data  =NameDataList.at(i+count);
        MainOS_file.write(m_data.name,NAME_MAX_LEN);
    }
    MainOS_file.seek(iseek);
    char *temp =new char[0xFFFFFF];
    memset(temp,0,0xFFFFFF);
    MainOS_file.read(temp,len-sizeof(WORD));
    WORD Crc =CheckSum333(temp,len-sizeof(WORD));
    char ch;
    ch= LOBYTE(Crc);
    MainOS_file.write(&ch,sizeof(char));
    ch= HIBYTE(Crc);
    MainOS_file.write(&ch,sizeof(char));
    delete [] temp;
}
void CModuleObj::WritePara()
{
    QString name = moduleFilePath +"/ParaConf.dar";
    QFile file(name);

    if(!file.open(QIODevice::ReadWrite))
    {
        NoteBox("Error", "Open paraConf.dar file failed");
        return;
    }

    char *temp =new char[0xFFFFFF];
    int pos;
    file.seek(file.pos()+sizeof(TFileHead));
    TParaConfigTable paraconfig;
    paraconfig = ReversParaConfigTable((char*)&m_ParaConfigTable);
    file.write((char*)&paraconfig, sizeof(TParaConfigTable));
    for(int i=0;i<DAIList.size();i++)
    {
        TDAIPara *m_para= ReversDAIPara((char*)&DAIList[i]);
        file.write((char*)m_para,sizeof(TDAIPara));
    }
    for(int i=0;i<DIList.size();i++)
    {
        TDIPara *m_para= ReversDIPara((char*)&DIList[i]);
        file.write((char*)m_para,sizeof(TDIPara));
    }

    if(strCurrentModuleType.contains("DCP",Qt::CaseInsensitive)||strCurrentModuleType.contains("KF13",Qt::CaseInsensitive))
    {
        for(int i=0;i<m_ParaConfigTable.wAICount;i++)
        {
            TAIPara *m_para= ReversAIPara((char*)&AIList[i]);
            file.write((char*)m_para,sizeof(TAIPara));
        }
        for(int i=0;i<m_ParaConfigTable.wBICount;i++)
        {
            T130_BIPara m_para =Pub_BIList[i].GetT13_BIPara();
            T130_BIPara *m_data= KF130_ReversBIPara((char*)&m_para);
            file.write((char*)m_data,sizeof(T130_BIPara));
        }

        for(int i=0;i<m_ParaConfigTable.wCICount;i++)
        {
            T130_CIPara m_para =Pub_CIList[i].GetT130_CIPara();
            T130_CIPara *m_data= KF130_ReversCIPara((char*)&m_para);
            file.write((char*)m_data,sizeof(T130_CIPara));
        }
        for(int i=0;i<m_ParaConfigTable.wBOCount;i++)
        {
            T130_BOPara m_para =Pub_BOList[i].GetT130_BOPara();
            T130_BOPara *m_data= KF130_ReversBOPara((char*)&m_para);
            file.write((char*)m_data,sizeof(T130_BOPara));
        }
        for(int i=0;i<m_ParaConfigTable.wAOCount;i++)
        {
            T130_AOPara m_para =Pub_AOList[i].GetT130_AOPara();
            T130_AOPara *m_data= KF130_ReversAOPara((char*)&m_para);
            file.write((char*)m_data,sizeof(T130_AOPara));
        }
        for(int i=0;i<serialList.size();i++)
        {
            TSerialPara m_para =serialList[i];
            TSerialPara *m_data= ReversSerialPara((char*)&m_para);
            file.write((char*)m_data,sizeof(TSerialPara));
        }
        for(int i=0;i<CanBusList.size();i++)
        {
            TCanBusPara m_para =CanBusList[i];
            TCanBusPara *m_data= ReversCanBusPara((char*)&m_para);
            file.write((char*)m_data,sizeof(TCanBusPara));
        }
        for(int i=0;i<EthPortList.size();i++)
        {
            TEthPortPara m_para =EthPortList[i];
            TEthPortPara *m_data= ReversEthPortPara((char*)&m_para);
            file.write((char*)m_data,sizeof(TEthPortPara));
        }
        if(Function_ver==CHINA_DPI)
        {
            for(int i=0;i<m_ParaConfigTable.wBICount;i++)
            {
                T130_DBIPara m_para =Pub_DBIList[i].GetT130_DBIPara();
                T130_DBIPara *m_data= KF130_ReversDBIPara((char*)&m_para);
                file.write((char*)m_data,sizeof(T130_DBIPara));
            }
        }

    }else
    {
        for(int i=0;i<Pub_BIList.size();i++)
        {
            T650_BIPara m_para =Pub_BIList[i].GetT65_BIPara();
            T650_BIPara *m_data= KF650_ReversBIPara((char*)&m_para);
            file.write((char*)m_data,sizeof(T650_BIPara));
        }

        for(int i=0;i<Pub_CIList.size();i++)
        {
            T650_CIPara m_para =Pub_CIList[i].GetT650_CIPara();
            T650_CIPara *m_data= KF650_ReversCIPara((char*)&m_para);
            file.write((char*)m_data,sizeof(T650_CIPara));
        }
        for(int i=0;i<Pub_BOList.size();i++)
        {
            T650_BOPara m_para =Pub_BOList[i].GetT650_BOPara();
            T650_BOPara *m_data= KF650_ReversBOPara((char*)&m_para);
            file.write((char*)m_data,sizeof(T650_BOPara));
        }
        for(int i=0;i<Pub_AOList.size();i++)
        {
            T650_AOPara m_para =Pub_AOList[i].GetT650_AOPara();
            T650_AOPara *m_data= KF650_ReversAOPara((char*)&m_para);
            file.write((char*)m_data,sizeof(T650_AOPara));
        }
        for(int i=0;i<serialList.size();i++)
        {
            TSerialPara m_para =serialList[i];
            TSerialPara *m_data= ReversSerialPara((char*)&m_para);
            file.write((char*)m_data,sizeof(TSerialPara));
        }
        for(int i=0;i<CanBusList.size();i++)
        {
            TCanBusPara m_para =CanBusList[i];
            TCanBusPara *m_data= ReversCanBusPara((char*)&m_para);
            file.write((char*)m_data,sizeof(TCanBusPara));
        }
        for(int i=0;i<EthPortList.size();i++)
        {
            TEthPortPara m_para =EthPortList[i];
            TEthPortPara *m_data= ReversEthPortPara((char*)&m_para);
            file.write((char*)m_data,sizeof(TEthPortPara));
        }
        if(Function_ver==CHINA_DPI)
        {
            for(int i=0;i<Pub_DBIList.size();i++)
            {
                T650_DBIPara m_para =Pub_DBIList[i].GetT650_DBIPara();
                T650_DBIPara *m_data= KF650_ReversDBIPara((char*)&m_para);
                file.write((char*)m_data,sizeof(T650_DBIPara));
            }
        }
    }
    file.seek(0);
    file.read(temp,file.size()-2);
    WORD Crc =CheckSum333(temp,file.size()-2);
    file.seek(file.size()-2);
    char ch;
    ch= LOBYTE(Crc);
    file.write(&ch,sizeof(char));
    //file.seek(file.size()-1);
    ch= HIBYTE(Crc);
    file.write(&ch,sizeof(char));
    file.close();

}

void CModuleObj::WriteDisp()
{
    QString name = moduleFilePath +"/RELAYDISP.DAR";
    QFile file(name);

    //char temp[0xFFFFFFF];

    if(isKF13Device(strCurrentModuleType))
    {
        if(!file.open(QIODevice::ReadWrite))
        {
            NoteBox("Error", "Opne RELAYDISP.DAR file failed");
            return;
        }
        //解析配置表
        file.seek(sizeof(T130_RelayDispTable)+sizeof(TFileHead));
        int pos ;
        pos =file.pos();
        //录波参数只有一条
        T130_Dist_Disp Disp_Data = KF130_DistList.at(0);
        file.write((char*)KF130_ReversDistDisp((char*)&Disp_Data),sizeof(T130_Dist_Disp));

        //通道源描述
        for(int i=0;i<m_T130_RelayDispTable.wInChannelSrcCount;i++)
        {
            TChannelSrc_Disp m_Data = inChannelSrcList.at(i);
            file.write((char*)ReverInChannelSrcDisp((char*)&m_Data),sizeof(TChannelSrc_Disp));
        }

        //通道描述
        for(int i=0;i<m_T130_RelayDispTable.wInChannelCount;i++)
        {
            TChannel_Disp m_Data = inChannelList.at(i);
            file.write((char*)ReversInChannelDisp((char*)&m_Data),sizeof(TChannel_Disp));
        }

        //输出通道
        for(int i = 0;i< m_T130_RelayDispTable.wOutChannelCount;i++)
        {
            TOutputCH_Disp m_Data = outChannelList.at(i);
            file.write((char*)ReversOutChannelDisp((char*)&m_Data),sizeof(TOutputCH_Disp));
        }

        //系数描述
        for(int i=0;i<m_T130_RelayDispTable.wCFCount; i++)
        {
            TCF_Disp m_Data = CFList.at(i);
            file.write((char*)ReversCFDisp((char*)&m_Data),sizeof(TCF_Disp));

        }

        //保护测量值描述
        for(int i=0;i<m_T130_RelayDispTable.wRMCount;i++)
        {
            T130_RM_Disp m_Data = KF130_RMList.at(i);
            file.write((char*)KF130_ReversRMDisp((char*)&m_Data),sizeof(T130_RM_Disp));

        }

        //软压板
        for(int i=0;i<m_T130_RelayDispTable.wSWCount;i++)
        {
            T130_SW_Disp m_Data = KF130_SWList.at(i);
            file.write((char*)KF130_ReversSWDisp((char*)&m_Data),sizeof(T130_SW_Disp));

        }

        //配置字描述
        for(int i=0;i<m_T130_RelayDispTable.wConfigWordCount;i++)
        {
            T130_CFG_Disp m_Data = KF130_configWordList.at(i);
            file.write((char*)KF130_ReversCFGDisp((char*)&m_Data),sizeof(T130_CFG_Disp));

        }

        //定值描述
        for(int i=0;i<m_T130_RelayDispTable.wSETCount; i++)
        {
            T130_SET_Disp m_Data = KF130_SETList.at(i);
            file.write((char*)KF130_ReversSETDisp((char*)&m_Data),sizeof(T130_SET_Disp));

        }

        //辅助定值描述
        for(int i=0;i<m_T130_RelayDispTable.wPublicSETCount;i++)
        {
            T130_PublicSET_Disp m_Data = KF130_publicSETList.at(i);
            file.write((char*)KF130_ReversPublicSETDisp((char*)&m_Data),sizeof(T130_PublicSET_Disp));

        }

        //保护动作描述
        for(int i=0;i<m_T130_RelayDispTable.wRECount;i++)
        {
            T130_RE_Disp m_Data = KF130_REList.at(i);
            file.write((char*)KF130_ReversREDisp((char*)&m_Data),sizeof(T130_RE_Disp));

        }

        //模拟通道描述
        for(int i=0;i< m_T130_RelayDispTable.wAnalogChannelCount;i++)
        {
            T130_AC_Disp m_Data = KF130_ACList.at(i);
            file.write((char*)KF130_ReversACDisp((char*)&m_Data),sizeof(T130_AC_Disp));

        }

        //数字通道描述
        for(int i=0;i<m_T130_RelayDispTable.wDigitalChannelCount;i++)
        {
            T130_DC_Disp m_Data = KF130_DCList.at(i);
            file.write((char*)KF130_ReversDCDisp((char*)&m_Data),sizeof(T130_DC_Disp));

        }

        //名称表描述
        for(int i=0;i<m_T130_RelayDispTable.wDataNameCount;i++)
        {
            TDataName_Disp m_Data = DataNameList.at(i);
            file.write((char*)ReversDataNameDisp((char*)&m_Data),sizeof(TDataName_Disp));

        }

        //传动描述
        for(int i=0;i<m_T130_RelayDispTable.wTCCount;i++)
        {
            T130_TC_Disp m_Data = KF130_TCList.at(i);
            file.write((char*)KF130_ReversTCDisp((char*)&m_Data),sizeof(T130_TC_Disp));
        }

        //镜像位
        for(int i=0; i<m_T130_RelayDispTable.wMapBitObjCount; i++)
        {
            TMapBitObj_Disp m_Data = MBOList.at(i);
            file.write((char*)ReversMBODisp((char*)&m_Data),sizeof(TMapBitObj_Disp));

        }
        file.seek(0);
        file.read((char*)CheckBuf,file.size()-2);
        DWORD Crc =CheckSum333((char*)CheckBuf,file.size()-2);
        file.seek(file.size()-2);
        char ch;
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        //file.seek(file.size()-1);
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));

        file.close();
    }
    else if(isKF65Device(strCurrentDeviceType))
    {
        //解析配置表
        if(!file.open(QIODevice::ReadWrite))
        {
            NoteBox("Error", "Opne RELAYDISP.DAR file failed");
            return;
        }
        //解析配置表
        file.seek(sizeof(T650_RelayDispTable)+sizeof(TFileHead));

        //软压板
        for(int i=0;i<m_T650_RelayDispTable.wSWCount;i++)
        {
            T650_SW_Disp m_Data = KF650_SWList.at(i);
            file.write((char*)KF650_ReversSWDisp((char*)&m_Data),sizeof(T650_SW_Disp));
        }

        //配置字描述
        for(int i=0;i<m_T650_RelayDispTable.wConfigWordCount;i++)
        {
            T650_CFG_Disp m_Data = KF650_configWordList.at(i);
            file.write((char*)KF650_ReversCFGDisp((char*)&m_Data),sizeof(T650_CFG_Disp));
        }

        //定值描述
        for(int i=0;i<m_T650_RelayDispTable.wSETCount; i++)
        {
            T650_SET_Disp m_Data = KF650_SETList.at(i);
            file.write((char*)KF650_ReversSETDisp((char*)&m_Data),sizeof(T650_SET_Disp));
        }

        //辅助定值描述
        for(int i=0;i<m_T650_RelayDispTable.wPublicSETCount;i++)
        {
            T650_PublicSET_Disp m_Data = KF650_publicSETList.at(i);
            file.write((char*)KF650_ReversPublicSETDisp((char*)&m_Data),sizeof(T650_PublicSET_Disp));
        }

        //系数描述
        for(int i=0;i<m_T650_RelayDispTable.wCFCount; i++)
        {
            TCF_Disp m_Data = CFList.at(i);
            file.write((char*)ReversCFDisp((char*)&m_Data),sizeof(TCF_Disp));
        }

        //保护测量值描述
        for(int i=0;i<m_T650_RelayDispTable.wRMCount;i++)
        {
            T650_RM_Disp m_Data = KF650_RMList.at(i);
            file.write((char*)KF650_ReversRMDisp((char*)&m_Data),sizeof(T650_RM_Disp));
        }


        //保护动作描述
        for(int i=0;i<m_T650_RelayDispTable.wRECount;i++)
        {
            T650_RE_Disp m_Data = KF650_REList.at(i);
            file.write((char*)KF650_ReversREDisp((char*)&m_Data),sizeof(T650_RE_Disp));
        }

        //录波参数只有一条
        //file.read(temp, sizeof(T650_Dist_Disp));
        //KF650_DistList.append(*KF650_ReversDistDisp(temp));
        T650_Dist_Disp Disp_Data = KF650_DistList.at(0);
        file.write((char*)KF650_ReversDistDisp((char*)&Disp_Data),sizeof(T650_Dist_Disp));

        //模拟通道描述
        m_wAnalogChannelNum = KF650_DistList.at(0).wAnalogChannelNum;
        m_wDigitalChannelNum = KF650_DistList.at(0).wDigitalChannelNum;
        for(int i=0;i< m_wAnalogChannelNum;i++)
        {
            T650_AC_Disp m_Data = KF650_ACList.at(i);
            file.write((char*)KF650_ReversACDisp((char*)&m_Data),sizeof(T650_AC_Disp));

        }

        //数字通道描述
        for(int i = 0; i < m_wDigitalChannelNum; i++)
        {
            T650_DC_Disp m_Data = KF650_DCList.at(i);
            file.write((char*)KF650_ReversDCDisp((char*)&m_Data),sizeof(T650_DC_Disp));
        }

        //名称表描述
        for(int i=0;i<m_T650_RelayDispTable.wDataNameCount;i++)
        {
            TDataName_Disp m_Data = DataNameList.at(i);
            file.write((char*)ReversDataNameDisp((char*)&m_Data),sizeof(TDataName_Disp));

        }

        //传动描述
        for(int i=0;i<m_T650_RelayDispTable.wTCCount;i++)
        {
            T650_TC_Disp m_Data = KF650_TCList.at(i);
            file.write((char*)KF650_ReversTCDisp((char*)&m_Data),sizeof(T650_TC_Disp));

        }

        //镜像位
        for(int i=0; i<m_T650_RelayDispTable.wMapBitObjCount; i++)
        {
            TMapBitObj_Disp m_Data = MBOList.at(i);
            file.write((char*)ReversMBODisp((char*)&m_Data),sizeof(TMapBitObj_Disp));
        }

        //测距
        for(int i=0; i<m_T650_RelayDispTable.wFLCount; i++)
        {
            TFL_Disp m_Data = FLList.at(i);
            file.write((char*)ReversFLDisp((char*)&m_Data),sizeof(TFL_Disp));
        }
        file.seek(0);
        file.read((char*)CheckBuf,file.size()-2);
        DWORD Crc =CheckSum333((char*)CheckBuf,file.size()-2);
        file.seek(file.size()-2);
        char ch;
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        //file.seek(file.size()-1);
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));

        file.close();
    }


}

void CModuleObj::WriteData()
{
    if (isKF13Device(strCurrentModuleType))
    {
        QString name = moduleFilePath +"/RELAYDATA.DAR";
        QFile file(name);

        if(!file.open(QIODevice::ReadWrite))
        {
            NoteBox(("Error"), ("Open RELAYDATA.DAR file"));
            return;
        }
        char temp[0XFFFF];
        memset(temp,0,0XFFFF);
        file.seek(sizeof(T13_TRelayDataTable)+sizeof(TFileHead));

        //通道源
        int pos;
        pos =file.pos();
        for(int i = 0; i < m13_TRelayDataTable.wInChannelSrcCount; i++)
        {
            TCHS_Data m_Para =channelSrcDataList.at(i);
            file.write((char*)ReversCHSData((char*)&m_Para),sizeof(TCHS_Data));
        }
        file.seek(pos);
        file.read(temp, m13_TRelayDataTable.wInChannelSrcCount*sizeof(TCHS_Data));
        WORD Crc =CheckSum333(temp,m13_TRelayDataTable.wInChannelSrcCount*sizeof(TCHS_Data));
        char ch;
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        //通道系数
        pos =file.pos();
        for(int i = 0; i < m13_TRelayDataTable.wCFCount; i++)
        {
            TMCoef_Data m_Para =CFDataList.at(i);
            file.write((char*)ReversCFData((char*)&m_Para),sizeof(TMCoef_Data));
        }
        file.seek(pos);
        file.read(temp, m13_TRelayDataTable.wCFCount*sizeof(TMCoef_Data));
        Crc =CheckSum333(temp,m13_TRelayDataTable.wCFCount*sizeof(TMCoef_Data));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));



        //通道零漂
        pos =file.pos();
        for(int i = 0; i < m13_TRelayDataTable.wInChannelCount; i++)
        {
            TCHLP_Data m_Para =LPDataList.at(i);
            file.write((char*)ReversCHLPData((char*)&m_Para),sizeof(TCHLP_Data));
        }
        file.seek(pos);
        file.read(temp, m13_TRelayDataTable.wInChannelCount*sizeof(TCHLP_Data));
        Crc =CheckSum333(temp,m13_TRelayDataTable.wInChannelCount*sizeof(TCHLP_Data));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        file.read(temp,sizeof(DWORD));
        file.read(temp,sizeof(DWORD));
        //通道满值
        pos =file.pos();
        for(int i = 0; i < m13_TRelayDataTable.wInChannelCount; i++)
        {
            TCHFV_Data m_Para =fullValueDataList.at(i);
            file.write((char*)ReversCHFVData((char*)&m_Para),sizeof(TCHFV_Data));
        }
        file.seek(pos);
        file.read(temp, m13_TRelayDataTable.wInChannelCount*sizeof(TCHFV_Data));
        Crc =CheckSum333(temp,m13_TRelayDataTable.wInChannelCount*sizeof(TCHFV_Data));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));





        TSW_Data sw_Para =SWDataList.at(0);
        file.write((char*)ReversSWData((char*)&sw_Para),sizeof(TSW_Data));

        //定值数据
        for(int j=0;j<m13_TRelayDataTable.wSETAreaCount;j++)
        {
            pos =file.pos();
            for(int i=0;i<m13_TRelayDataTable.wSETCount;i++)
            {
                TSET_Data m_Para =SETDataList[j].at(i);
                file.write((char*)ReversSETData((char*)&m_Para),sizeof(TSET_Data));

            }
            //CRC校验
            file.seek(pos);
            file.read(temp, m13_TRelayDataTable.wSETCount*sizeof(TSET_Data));
            Crc =CheckSum333(temp,m13_TRelayDataTable.wSETCount*sizeof(TSET_Data));
            ch= LOBYTE(Crc);
            file.write(&ch,sizeof(char));
            ch= HIBYTE(Crc);
            file.write(&ch,sizeof(char));
            ch= LOBYTE(Crc);
            file.write(&ch,sizeof(char));
            ch= HIBYTE(Crc);
            file.write(&ch,sizeof(char));
        }



        //辅助定值(变比数据作为辅助定值固定存储在最后的位置)
        pos =file.pos();
        for(int i=0;i<m13_TRelayDataTable.wPublicSETCount;i++)
        {
            TPublicSET_Data m_Para =Pub_SETDataList.at(i);
            file.write((char*)ReversPublicSETData((char*)&m_Para),sizeof(TPublicSET_Data));
        }

        file.seek(pos);
        file.read(temp, m13_TRelayDataTable.wPublicSETCount*sizeof(TPublicSET_Data));
        Crc =CheckSum333(temp,m13_TRelayDataTable.wPublicSETCount*sizeof(TPublicSET_Data));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        file.seek(0);
        file.read(temp,file.size()-2);
        Crc =CheckSum333(temp,file.size()-2);
        file.seek(file.size()-2);

        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        //file.seek(file.size()-1);
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));

        file.close();
    }
    else if (isKF65Device(strCurrentDeviceType))
    {
        QString name = moduleFilePath +"/RELAYDATA.DAR";
        QFile file(name);

        if(!file.open(QIODevice::ReadWrite))
        {
            NoteBox(("Error"), ("Open RELAYDATA.DAR file"));
            return;
        }
        //        TFileHead m_RelayDataFileHead;
        char temp[0XFFFF];
        memset(temp,0,0XFFFF);
        file.seek(sizeof(T65_TRelayDataTable)+sizeof(TFileHead));

        //通道源
        int pos;
        pos =file.pos();
        DWORD Crc;
        char ch;
        //解析配置表
        //T65_TRelayDataTable m_TRelayDataTable;

        TSW_Data sw_Para =SWDataList.at(0);
        file.write((char*)ReversSWData((char*)&sw_Para),sizeof(TSW_Data));

        for(int j=0;j<m65_TRelayDataTable.nSETArea;j++)
        {
            pos =file.pos();
            for(int i=0;i<m65_TRelayDataTable.nSET;i++)
            {
                TSET_Data m_Para =SETDataList[j].at(i);
                file.write((char*)ReversSETData((char*)&m_Para),sizeof(TSET_Data));
            }
            //CRC校验
            file.seek(pos);
            file.read(temp, m65_TRelayDataTable.nSET*sizeof(TSET_Data));
            Crc =CheckSum333(temp,m65_TRelayDataTable.nSET*sizeof(TSET_Data));
            ch= LOBYTE(Crc);
            file.write(&ch,sizeof(char));
            ch= HIBYTE(Crc);
            file.write(&ch,sizeof(char));
            ch= LOBYTE(Crc);
            file.write(&ch,sizeof(char));
            ch= HIBYTE(Crc);
            file.write(&ch,sizeof(char));
        }
        pos =file.pos();
        for(int i=0;i<m65_TRelayDataTable.nSystemSET;i++)
        {
            TPublicSET_Data m_Para =Pub_SETDataList.at(i);
            file.write((char*)ReversPublicSETData((char*)&m_Para),sizeof(TPublicSET_Data));

        }
        file.seek(pos);
        file.read(temp, m65_TRelayDataTable.nSystemSET*sizeof(TPublicSET_Data));
        Crc =CheckSum333(temp,m65_TRelayDataTable.nSystemSET*sizeof(TPublicSET_Data));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));

        pos =file.pos();
        for(int i=0;i<m65_TRelayDataTable.nCF;i++)
        {
            Para_5A m_Para =Para5AList.at(i);
            file.write((char*)ReversCoef5AData((char*)&m_Para),sizeof(Para_5A));

        }
        file.seek(pos);
        file.read(temp, m65_TRelayDataTable.nCF*sizeof(Para_5A));
        Crc =CheckSum333(temp,m65_TRelayDataTable.nCF*sizeof(Para_5A));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));

        pos =file.pos();
        for(int i=0;i<m65_TRelayDataTable.nCF;i++)
        {
            Para_1A m_Para =Para1AList.at(i);
            file.write((char*)ReversCoef1AData((char*)&m_Para),sizeof(Para_1A));
        }
        file.seek(pos);
        file.read(temp, m65_TRelayDataTable.nCF*sizeof(Para_1A));
        Crc =CheckSum333(temp,m65_TRelayDataTable.nCF*sizeof(Para_1A));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        file.seek(0);
        file.read(temp,file.size()-2);
        Crc =CheckSum333(temp,file.size()-2);
        file.seek(file.size()-2);

        ch= LOBYTE(Crc);
        file.write(&ch,sizeof(char));
        //file.seek(file.size()-1);
        ch= HIBYTE(Crc);
        file.write(&ch,sizeof(char));
        file.close();
    }

}
void CModuleObj::writeParaDispFile()
{

}
