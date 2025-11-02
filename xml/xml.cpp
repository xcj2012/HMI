#include "QMessageBox"
#include "xml.h"
//#include "QDebug"

#include "qdebug.h"

xml::xml(QObject *parent) :
    QObject(parent)
{

}

//读取xml文件
bool xml::readDomXmlFile(const QString &fileName)
{
    QFile file(fileName);
    if(!file.open(QFile::ReadOnly | QFile::Text))
    {
//        KeyviaDebug() << "Error: Cannot read file " << fileName <<":"
//                 <<file.errorString() ;
        return false;
    }
    QString errorStr;
    int errorLine;
    int errorColumn;

    if (!doc.setContent(&file, false, &errorStr, &errorLine,
                        &errorColumn)) {
        std::cerr << "Error: Parse error at file "<< fileName.toLatin1().data() << " line " << errorLine << ", "
                  << "column " << errorColumn << ": "
                  << qPrintable(errorStr) << std::endl;
        return false;
    }
    file.close();
    //std::clog << "doc read finished";
    return true;
}

//读取屏幕大小和转向
bool xml::readWidgets(const QDomElement &element, KeyviaScreenDataClass *pdataclass)
{




    QDomNode child = element.firstChild();
    QDomElement tempElemnt;

    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("ROT" == tempElemnt.tagName())
            {
                pdataclass->rot = (ScreenROT)(tempElemnt.text().toInt());
            }
            if("size" == child.toElement().tagName())
            {
                if(tempElemnt.hasAttribute("h"))
                    pdataclass->screen.h = tempElemnt.attribute("h").toInt();
                if(tempElemnt.hasAttribute("w"))
                    pdataclass->screen.w = tempElemnt.attribute("w").toInt();
            }
            if("windowframeless" == child.toElement().tagName())
            {
                if("true" == tempElemnt.text() )
                    pdataclass->windowframeless = true;
                else if("false" == tempElemnt.text() )
                    pdataclass->windowframeless = false;
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readWidgets(const QDomElement &element, KeyviaMenusWidgetDataClass *pdataclass)
{
    QDomNode child = element.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("screen" == tempElemnt.tagName())
            {
                readScreen(child,&(pdataclass->screenstructdata));
            }
            if("title" == tempElemnt.tagName())
            {
                readTitle(child,&(pdataclass->titlestructdata));
            }
            if("menuitems" == tempElemnt.tagName())
            {
                readMenuItems(child,&(pdataclass->menuitemsdatalist));
            }
            if("connects" == tempElemnt.tagName())
            {
                readConnects(child,&(pdataclass->connectsdatalist));
            }
        }
        child = child.nextSibling();
    }
    return true;

}
bool xml::readWidgets(const QDomElement &element, KeyviaComWidgetDataClass *pdataclass)
{
    QDomNode child = element.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("screen" == tempElemnt.tagName())
            {
                readScreen(child,&(pdataclass->screenstructdata));
            }
            if("title" == tempElemnt.tagName())
            {
                readTitle(child,&(pdataclass->titlestructdata));
            }
            if("btns" == tempElemnt.tagName())
            {
                readComBtns(child,&(pdataclass->btnsdatalist));
            }
            if("tablewidgets" == tempElemnt.tagName())
            {
                readTableWidgets(child,&(pdataclass->tablesdatalist));
            }
            if("aiwidgets" == tempElemnt.tagName())
            {
                readTableAiWidgets(child,&(pdataclass->tableaisdatalist));
            }
            if("biwidgets" == tempElemnt.tagName())
            {
                readTableBiWidgets(child,&(pdataclass->tablebisdatalist));
            }
            if("settingswidgets" == tempElemnt.tagName())
            {
                readSettingsWidgets(child,&(pdataclass->settingslist));
            }
            if("reportswidgets" == tempElemnt.tagName())
            {
                readReportsWidgets(child,&(pdataclass->reportslist));
            }
            if("analoginputswidgets" == tempElemnt.tagName())
            {
                readAnalogInputsWidgets(child,&(pdataclass->analoginputdatalist));
            }
            if("analogoutputswidgets" == tempElemnt.tagName())
            {
                readAnalogOutputsWidgets(child,&(pdataclass->analogoutputdatalist));
            }
            if("parmswidgets" == tempElemnt.tagName())
            {
                readParmsWidgets(child,&(pdataclass->paramdatalist));
            }
            if("communitywidgets" == tempElemnt.tagName())
            {
                readCommunityWidgets(child,&(pdataclass->communitydatalist));
            }
            if("testwidgets" == tempElemnt.tagName())
            {
                readTestWidgets(child,&(pdataclass->testdatalist));
            }
            if("passwordwidgets" == tempElemnt.tagName())
            {
                readPasswordWidgets(child,&(pdataclass->passworddatalist));
            }
            if("languagewidgets" == tempElemnt.tagName())
            {
                readLanguageWidgets(child,&(pdataclass->languagedatalist));
            }
            if("timewidgets" == tempElemnt.tagName())
            {
                readTimeWidgets(child,&(pdataclass->timedatalist));
            }
            if("devicestatuswidgets" == tempElemnt.tagName())
            {
                readDeviceStatusWidgets(child,&(pdataclass->deviacestatusdatalist));
            }
            if("mainwirewidgets" == tempElemnt.tagName())
            {
                readMainWireWidgets(child,&(pdataclass->mainwiredatalist));
            }
            if("filetranslatewidgets" == tempElemnt.tagName())
            {
                readFileTranslateWidgets(child,&(pdataclass->filetranslatedatalist));
            }
            if("aboutwidgets" == tempElemnt.tagName())
            {
                readAboutWidgets(child,&(pdataclass->aboutdatalist));
            }

            if("connects" == tempElemnt.tagName())
            {
                readConnects(child,&(pdataclass->connectsdatalist));
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readWidgets(const QDomElement &element, KeyviaMainWireFrameDataClass *pdataclass)
{
    QDomNode child = element.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("Graph" == tempElemnt.tagName())
            {
                pdataclass->sEquipType = tempElemnt.attribute("EquipType");
                pdataclass->sBmpFile = tempElemnt.attribute("BmpFile");
                pdataclass->sBDFile = tempElemnt.attribute("DBFile");
                pdataclass->sTitle = tempElemnt.attribute("Title");
                pdataclass->sImgMD5 = tempElemnt.attribute("MD5");


                readGraph(child,pdataclass);
            }
            //if("Switchs" == tempElemnt.tagName())
            {
                //readMainWireSwitchs(child,&(pdataclass->switchdatalist));
            }
            //if("AIs" == tempElemnt.tagName())
            {
                //readMainWireAIs(child,&(pdataclass->aidatalist));
            }

        }

        child = child.nextSibling();

    }

    return true;
}
bool xml::writeKeyviaMainWireFrameDataClassXML(QString &fileName,int pdataclassptr)
{
    QString xmlfile = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH +fileName+"/" + fileName + ".xml";
    KeyviaMainWireFrameDataClass *pdataclass=(KeyviaMainWireFrameDataClass *)pdataclassptr;

    QFile file(xmlfile);
    if(file.exists())
    {
        QFile filebak(xmlfile+".bak");
        if(filebak.exists())
        {
            if(!filebak.remove())
            {
                QString str=tr("Delete ")+xmlfile+tr(".bak fail");
                QMessageBox message(QMessageBox::Warning, "Warning", str , QMessageBox::Close, NULL);
                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
                message.setButtonText(QMessageBox::Close,tr("Close"));
                if(message.exec() == QMessageBox::Close)
                {
                    return false;
                }

            }
        }

        if(!file.rename(xmlfile+".bak"))
        {
            QString str=tr("Rename ")+xmlfile+tr(".bak fail");
            QMessageBox message(QMessageBox::Warning, "Warning", str , QMessageBox::Close, NULL);
            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
            message.setButtonText(QMessageBox::Close,tr("Close"));
            if(message.exec() == QMessageBox::Close)
            {
                return false;
            }
        }
    }

    QFile file2(xmlfile);

    if(!file2.open(QIODevice::ReadWrite))
        return false;

    if(!checkDataclass(pdataclass))
        return false;

    QDomDocument doc;

    QDomProcessingInstruction instruction;
    instruction=doc.createProcessingInstruction("xml","version=\"1.0\" encoding=\"GB2312\"");
    doc.appendChild(instruction);

    QDomElement xmldataElemnt=doc.createElement("xmldata");
    xmldataElemnt.setAttribute("name","");

    QDomElement GraphElemnt=doc.createElement("Graph");
    GraphElemnt.setAttribute("EquipType",pdataclass->sEquipType);
    GraphElemnt.setAttribute("BmpFile",pdataclass->sBmpFile);
    GraphElemnt.setAttribute("sBDFile",pdataclass->sBDFile);
    GraphElemnt.setAttribute("sTitle",pdataclass->sTitle);
    GraphElemnt.setAttribute("MD5",pdataclass->sImgMD5);


    QDomElement SwitchsElemnt=doc.createElement("Switchs");

    for(int i=0;i<pdataclass->switchdatalist.size();i++)
    {
        QDomElement ItemElemnt=doc.createElement("Item");

        QDomAttr tempAttr=doc.createAttribute("BIType");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iBIType));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("Negative");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iNegative));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("BIOnId");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iBIOnId));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("BIOffId");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iBIOffId));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("BOType");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iBOType));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("BOOpenId");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iBOOpenId));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("BOCloseId");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iBOCloseId));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("BitmapType");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iBitmapType));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("BitmapGroup");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iBitmapGroup));
        ItemElemnt.setAttributeNode(tempAttr);
        tempAttr.appendChild(tempAttr);

        tempAttr=doc.createAttribute("ColorOn");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iColorOn));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("ColorOff");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iColorOff));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("ColorErr");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->iColorErr));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("x");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->x));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("y");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->y));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("hideLabel");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->hideLabel));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("xfix");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->xfix));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("yfix");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->yfix));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("NameX");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->NameX));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("NameY");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->NameY));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("NameFont");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->NameFont));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("FocusDisable");
        tempAttr.setValue(QString::number(pdataclass->switchdatalist.at(i)->FocusDisable));
        ItemElemnt.setAttributeNode(tempAttr);



        SwitchsElemnt.appendChild(ItemElemnt);
        GraphElemnt.appendChild(SwitchsElemnt);
    }

    QDomElement AIsElemnt=doc.createElement("AIs");

    for(int i=0;i<pdataclass->aidatalist.size();i++)
    {
        QDomElement ItemElemnt=doc.createElement("Item");

        QDomAttr tempAttr=doc.createAttribute("AIType");
        tempAttr.setValue(QString::number(pdataclass->aidatalist.at(i)->iAIType));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("AIId");
        tempAttr.setValue(QString::number(pdataclass->aidatalist.at(i)->iAIId));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("DisType");
        tempAttr.setValue(QString::number(pdataclass->aidatalist.at(i)->iDisType));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("Font");
        tempAttr.setValue(QString::number(pdataclass->aidatalist.at(i)->iFont));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("x");
        tempAttr.setValue(QString::number(pdataclass->aidatalist.at(i)->x));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("y");
        tempAttr.setValue(QString::number(pdataclass->aidatalist.at(i)->y));
        ItemElemnt.setAttributeNode(tempAttr);

        tempAttr=doc.createAttribute("FontSize");
        tempAttr.setValue(QString::number(pdataclass->aidatalist.at(i)->iFontSize));
        ItemElemnt.setAttributeNode(tempAttr);

        AIsElemnt.appendChild(ItemElemnt);
        GraphElemnt.appendChild(AIsElemnt);
    }


    xmldataElemnt.appendChild(GraphElemnt);
    doc.appendChild(xmldataElemnt);


    QTextStream out(&file2);
    doc.save(out,4);
    file2.close();

    return true;


}
bool xml::checkDataclass(KeyviaMainWireFrameDataClass *pdataclass)
{
    bool check=false;

    for(int i=0;i<pdataclass->switchdatalist.size();i++)
    {
        check=(pdataclass->switchdatalist.at(i)->iBIType!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iNegative!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBIOnId!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBIOnId!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBOType!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBOOpenId!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBOCloseId!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBitmapType!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iBitmapGroup!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iColorOn!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iColorOff!=0);
        check=check||(pdataclass->switchdatalist.at(i)->iColorErr!=0);
        check=check||(pdataclass->switchdatalist.at(i)->x!=0);
        check=check||(pdataclass->switchdatalist.at(i)->y!=0);


        if(!check)
        {
            QString str=tr("Check Switchdatalist fail");
            QMessageBox message(QMessageBox::Warning, "Warning", str , QMessageBox::Close, NULL);
            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
            message.setButtonText(QMessageBox::Close,tr("Close"));
            if(message.exec() == QMessageBox::Close)
            {
                return false;
            }
        }

    }

    for(int i=0;i<pdataclass->aidatalist.size();i++)
    {
       check=check||(pdataclass->aidatalist.at(i)->iAIType!=0);
       check=check||(pdataclass->aidatalist.at(i)->iAIId!=0);
       check=check||(pdataclass->aidatalist.at(i)->iDisType!=0);
       check=check||(pdataclass->aidatalist.at(i)->iFont!=0);
       check=check||(pdataclass->aidatalist.at(i)->x!=0);
       check=check||(pdataclass->aidatalist.at(i)->x!=0);
       if(!check)
       {
           QString str=tr("Check Aidatalist fail");
           QMessageBox message(QMessageBox::Warning, "Warning", str , QMessageBox::Close, NULL);
           ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
           message.setButtonText(QMessageBox::Close,tr("Close"));
           if(message.exec() == QMessageBox::Close)
           {
               return false;
           }
       }

    }
    return true;
}
bool xml::readHelpButtonList(const QDomElement &element,KeyviaHelpButtonListDataClass *pdataclass)
{
    QDomNode child = element.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            //KeyviaDebug() << "tempElemnt.tagName()"<<tempElemnt.tagName()<<qByteArrayCurrentLanguage.data();
            if(tempElemnt.tagName()=="nouse")
            {
                readHelpButtonsByLanguage(tempElemnt,pdataclass);
                child = child.nextSibling();
                continue;
            }
            if(QString(qByteArrayCurrentLanguage)==tempElemnt.tagName())
            {
                return readHelpButtonsByLanguage(tempElemnt,pdataclass);
            }
        }
        child = child.nextSibling();
    }
    return false;
}


bool xml::readHelpButtonsByLanguage(const QDomElement &element,KeyviaHelpButtonListDataClass *pdataclass)
{
     QDomNode child = element.firstChild();
     QDomElement tempElemnt;
     if(!child.isNull())
     {
         pdataclass->HelpButtonlist.clear();
     }
     while(!child.isNull())
     {
         if(child.isElement())
         {
             tempElemnt = child.toElement();
             struct KeyviaHelpButtonDataStruct *tempStruct=new KeyviaHelpButtonDataStruct;
             if("ButtonItem" == tempElemnt.tagName())
             {
                 tempStruct->iLinkable = tempElemnt.attribute("Linkable").toInt();
                 tempStruct->sThisButtonStr = tempElemnt.attribute("ThisButtonStr");
                 tempStruct->sLinkToNextPictureStr = tempElemnt.attribute("LinkToNextPictureStr");
                 tempStruct->ix0 = tempElemnt.attribute("x0").toInt();
                 tempStruct->iy0 = tempElemnt.attribute("y0").toInt();
                 tempStruct->ix1 = tempElemnt.attribute("x1").toInt();
                 tempStruct->iy1 = tempElemnt.attribute("y1").toInt();
                 pdataclass->HelpButtonlist.append(tempStruct);
             }
         }
         child = child.nextSibling();
     }
     return true;
}

bool xml::readLanguagesList(const QDomElement &element,class KeyviaLanguagesDataClass *pdataclass)
{
    //KeyviaDebug() << "readLanguagesList";
    QDomNode child = element.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            //KeyviaDebug() << "tempElemnt.tagName()"<<tempElemnt.tagName();
            if("language" == tempElemnt.tagName())
            {

                readLangList(child,&(pdataclass->langList));
            }

        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readGlobalData(const QDomElement &element, KeyviaGlobalDataClass *pdataclass)
{
    QDomNode child = element.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("DEVICESDIR" == tempElemnt.tagName())
            {
                pdataclass->devicesDir = tempElemnt.text();
            }
            if("DEVICENAME" == tempElemnt.tagName())
            {
                pdataclass->deviceName = tempElemnt.text();
            }
            if("MODULENAME" == tempElemnt.tagName())
            {
                pdataclass->moduleName = tempElemnt.text();
            }

        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readScreen(const QDomNode &screen,struct KeyviaScreenStructData *screendata)
{
    QDomNode child = screen.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("size" == tempElemnt.tagName())
            {
                screendata->size.w = tempElemnt.attribute("w").toInt();
                screendata->size.h = tempElemnt.attribute("h").toInt();
            }
            if("backcolor" == tempElemnt.tagName())
            {
#ifdef KF_BGR_COLOR
                screendata->backgroundcolor.r = tempElemnt.attribute("b").toInt();
                screendata->backgroundcolor.g = tempElemnt.attribute("g").toInt();
                screendata->backgroundcolor.b = tempElemnt.attribute("r").toInt();
#else
                screendata->backgroundcolor.r = tempElemnt.attribute("r").toInt();
                screendata->backgroundcolor.g = tempElemnt.attribute("g").toInt();
                screendata->backgroundcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
        }

        child = child.nextSibling();
    }
    return true;
}
bool xml::readTitle(const QDomNode &title,struct KeyviaTitleStructData * titledata)
{
    QDomNode child = title.firstChild();
    while(!child.isNull())
    {
        if(child.isElement())
        {
            if("frame" == child.toElement().tagName())
            {
                readFrame(child,&(titledata->frame));
            }
            if("name_lable" == child.toElement().tagName())
            {
                readNameLable(child,&(titledata->name));
            }
            if("time_lable" == child.toElement().tagName())
            {
                readTimeLable(child,&(titledata->time));
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readFrame(const QDomNode &Frame,struct KeyviaFrameStructData *framedata )
{
    QDomNode child = Frame.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("geometry" == tempElemnt.tagName())
            {
                //int x = (child.toElement()).attribute("x").toInt();
                //KeyviaDebug()<< "x::" +QString::number(x);
                (framedata->geometry).x = tempElemnt.attribute("x").toInt();
                framedata->geometry.y = tempElemnt.attribute("y").toInt();
                framedata->geometry.w = tempElemnt.attribute("w").toInt();
                framedata->geometry.h = tempElemnt.attribute("h").toInt();
            }
            if("backcolor" == tempElemnt.tagName())
            {
#ifdef KF_BGR_COLOR
                framedata->backcolor.r = tempElemnt.attribute("b").toInt();
                framedata->backcolor.g = tempElemnt.attribute("g").toInt();
                framedata->backcolor.b = tempElemnt.attribute("r").toInt();
#else
                framedata->backcolor.r = tempElemnt.attribute("r").toInt();
                framedata->backcolor.g = tempElemnt.attribute("g").toInt();
                framedata->backcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readNameLable(const QDomNode &NameLable,struct KeyviaLableStructData *labledata)
{
    QDomNode child = NameLable.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(labledata->frame));
            }
            if("pacolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                labledata->pacolor.r = tempElemnt.attribute("b").toInt();
                labledata->pacolor.g = tempElemnt.attribute("g").toInt();
                labledata->pacolor.b = tempElemnt.attribute("r").toInt();
#else
                labledata->pacolor.r = tempElemnt.attribute("r").toInt();
                labledata->pacolor.g = tempElemnt.attribute("g").toInt();
                labledata->pacolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("string" == tempElemnt.tagName())
            {
                labledata->string = tempElemnt.text();
            }
            if("ftsize" == tempElemnt.tagName())
            {
                labledata->ftpointsize = tempElemnt.text().toInt();
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTimeLable(const QDomNode &TimeLable,struct KeyviaLableStructData *labledata)
{
    QDomNode child = TimeLable.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("pacolor" == tempElemnt.tagName())
            {
#ifdef KF_BGR_COLOR
                labledata->pacolor.r = tempElemnt.attribute("b").toInt();
                labledata->pacolor.g = tempElemnt.attribute("g").toInt();
                labledata->pacolor.b = tempElemnt.attribute("r").toInt();
#else
                labledata->pacolor.r = tempElemnt.attribute("r").toInt();
                labledata->pacolor.g = tempElemnt.attribute("g").toInt();
                labledata->pacolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("string" == tempElemnt.tagName())
            {
                labledata->string = tempElemnt.text();
                /*QString(tr("2017-08-15 07:05"))*/;
            }
            if("ftsize" == tempElemnt.tagName())
            {
                labledata->ftpointsize = tempElemnt.text().toInt();
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readComBtns(const QDomNode &btns,QList<KeyviaBtnStructDataClass *> *list)
{
    QDomNode child = btns.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("btn" == tempElemnt.tagName())
            {
                KeyviaBtnStructDataClass *btndataclass = new KeyviaBtnStructDataClass();
                btndataclass->name = tempElemnt.attribute("name");
                list->append(btndataclass);
                readComBtn(child,btndataclass);
            }
        }
        child = child.nextSibling();
    }
    return true;

}
bool xml::readComBtn(const QDomNode &btn, KeyviaBtnStructDataClass *btndata)
{
    QDomNode child = btn.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("geometry" == tempElemnt.tagName())
            {
                btndata->geometry.x = tempElemnt.attribute("x").toInt();
                btndata->geometry.y = tempElemnt.attribute("y").toInt();
                btndata->geometry.w = tempElemnt.attribute("w").toInt();
                btndata->geometry.h = tempElemnt.attribute("h").toInt();
            }
            if("string" == tempElemnt.tagName())
            {
                btndata->string = tempElemnt.text();
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readMenuItems(const QDomNode &menuitems,QList <KeyviaMenuItemDataClass *> *list)
{
    QDomNode child = menuitems.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("menuitem" == tempElemnt.tagName())
            {
                KeyviaMenuItemDataClass *menuitemdata = new KeyviaMenuItemDataClass();
                menuitemdata->name = tempElemnt.attribute("name");
                if(readMenuItem(child,menuitemdata))
                    list->append(menuitemdata);
                //readComBtn(child,btndataclass);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readMenuItem(const QDomNode &menuitem, KeyviaMenuItemDataClass *menuitemdata)
{
    QDomNode child = menuitem.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(menuitemdata->frame));
            }
            if("text" == tempElemnt.tagName())
            {
                menuitemdata->text = tempElemnt.text();
            }
            if("ftsize" == tempElemnt.tagName() )
            {
                menuitemdata->ftsize = tempElemnt.text().toInt();
            }
            if("lablehight" == tempElemnt.tagName())
            {
                menuitemdata->lablehight = tempElemnt.text().toInt() ;
            }
            if("pacolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                menuitemdata->pacolor.r = tempElemnt.attribute("b").toInt();
                menuitemdata->pacolor.g = tempElemnt.attribute("g").toInt();
                menuitemdata->pacolor.b = tempElemnt.attribute("r").toInt();
#else
                menuitemdata->pacolor.r = tempElemnt.attribute("r").toInt();
                menuitemdata->pacolor.g = tempElemnt.attribute("g").toInt();
                menuitemdata->pacolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("picUP" == tempElemnt.tagName() )
            {
                menuitemdata->picUp = tempElemnt.text();
            }
            if("picDOWN" == tempElemnt.tagName() )
            {
                menuitemdata->picDown = tempElemnt.text();
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readConnects(const QDomNode &connects , QList<KeyviaConnectDataClass *> *list)
{
    QDomNode child = connects.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("connect" == tempElemnt.tagName())
            {
                KeyviaConnectDataClass *connectdata = new KeyviaConnectDataClass();
                connectdata->name = tempElemnt.attribute("name");
                readConnect(child,connectdata);
                list->append(connectdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readConnect(const QDomNode &connect,KeyviaConnectDataClass *connectdata)
{
    QDomNode child = connect.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("signalobjtype" == tempElemnt.tagName())
            {
                connectdata->signalObjType =( (KeyviaObjectType)(tempElemnt.text().toInt()) );
            }
            if("signalobjname" == tempElemnt.tagName())
            {
                connectdata->signalObjName = tempElemnt.text();
            }
            if("signal" == tempElemnt.tagName() )
            {
                connectdata->signal = tempElemnt.text();
            }
            if("slotobjtype" == tempElemnt.tagName())
            {
                connectdata->slotObjType =( (KeyviaObjectType)(tempElemnt.text().toInt()) );
            }
            if("slotobjname" == tempElemnt.tagName())
            {
                connectdata->slotObjName = tempElemnt.text();
            }
            if("slot" == tempElemnt.tagName() )
            {
                connectdata->slot = tempElemnt.text();
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableWidgets(const QDomNode &tables ,QList<KeyviaTableDataClass *> *list)
{
    QDomNode child = tables.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("tablewidget" == tempElemnt.tagName())
            {
                KeyviaTableDataClass *tablesdata = new KeyviaTableDataClass();
                tablesdata->name = tempElemnt.attribute("name");
                readTableWidget(child,tablesdata);
                list->append(tablesdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
/**/
bool xml::readTableWidget(const QDomNode &table, KeyviaTableDataClass *tabledata)
{
    QDomNode child = table.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(tabledata->frame));
            }
            if("columns" == tempElemnt.tagName())
            {
                tabledata->columncount = tempElemnt.attribute("columncount").toInt();
                int normalwidth = tempElemnt.attribute("normalwidth").toInt();
                tabledata->columnswidth.clear();
                for(int i = 0 ; i < tabledata->columncount ; i++)
                    tabledata->columnswidth.append(normalwidth);
                //add specialwidth CODE
                readTableColumnsWidth(child,&(tabledata->columnswidth));
            }
            if("rows" == tempElemnt.tagName())
            {
                tabledata->rowcount = tempElemnt.attribute("rowcount").toInt();
                int normalhight = tempElemnt.attribute("normalhight").toInt();
                tabledata->rowshight.clear();
                for(int i = 0 ; i < (tabledata->rowcount) ; i++)
                    tabledata->rowshight.append(normalhight);
                //add specialwidth CODE
                readTableRowsHight(child,&(tabledata->rowshight));
            }
            if("rowheaders" == tempElemnt.tagName())
            {
                if("true" == tempElemnt.attribute("show"))
                    tabledata->rowsheadershow = true;
                else
                    tabledata->rowsheadershow = false;
                tabledata->rowsheaderheight = tempElemnt.attribute("rowsheaderheight").toInt();
            }
            if("headers" == tempElemnt.tagName())
            {
                if("true" == tempElemnt.attribute("show"))
                    tabledata->columnheadershow = true;
                else
                    tabledata->columnheadershow = false;
                tabledata->headsheight = tempElemnt.attribute("height").toInt();
                tabledata->headftsize = tempElemnt.attribute("ftsize").toInt();
                int headercount  = tempElemnt.attribute("headercount").toInt();
                QString normalheader = tempElemnt.attribute("normalheader");
                tabledata->heads.clear();
                for(int i = 0 ; i < headercount ; i++)
                    tabledata->heads.append(normalheader);
                //add specialwidth CODE
                readTableHeadersText(child,&(tabledata->heads));
            }
            if("headbackcolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                tabledata->headcolor.r = tempElemnt.attribute("b").toInt();
                tabledata->headcolor.g = tempElemnt.attribute("g").toInt();
                tabledata->headcolor.b = tempElemnt.attribute("r").toInt();
#else
                tabledata->headcolor.r = tempElemnt.attribute("r").toInt();
                tabledata->headcolor.g = tempElemnt.attribute("g").toInt();
                tabledata->headcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("items" == tempElemnt.tagName())
            {
                //读取单元格
                readTableItems(child,&(tabledata->itemslist));
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableAiWidgets(const QDomNode &tableais ,QList<KeyviaTableAIDataClass *> *list)
{
    QDomNode child = tableais.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("aiwidget" == tempElemnt.tagName())
            {
                KeyviaTableAIDataClass *tableaisdata = new KeyviaTableAIDataClass();
                tableaisdata->name = tempElemnt.attribute("name");
                readTableAiWidget(child,tableaisdata);
                list->append(tableaisdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
/**/
bool xml::readTableAiWidget(const QDomNode &tableai, KeyviaTableAIDataClass *tableaidata)
{
    QDomNode child = tableai.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(tableaidata->frame));
            }
            if("aicount" == tempElemnt.tagName())
            {
                tableaidata->aicount = tempElemnt.text().toInt();
            }
            if("aistart" == tempElemnt.tagName())
            {
                tableaidata->aistart = tempElemnt.text().toInt();
            }
            if("columns" == tempElemnt.tagName())
            {
                tableaidata->columncount = tempElemnt.attribute("columncount").toInt();
                int normalwidth = tempElemnt.attribute("normalwidth").toInt();
                tableaidata->columnswidth.clear();
                for(int i = 0 ; i < tableaidata->columncount ; i++)
                    tableaidata->columnswidth.append(normalwidth);
                //add specialwidth CODE
                readTableColumnsWidth(child,&(tableaidata->columnswidth));
            }
            if("rows" == tempElemnt.tagName())
            {
                tableaidata->rowcount = tempElemnt.attribute("rowcount").toInt();
                int normalhight = tempElemnt.attribute("normalhight").toInt();
                tableaidata->rowshight.clear();
                for(int i = 0 ; i < (tableaidata->rowcount) ; i++)
                    tableaidata->rowshight.append(normalhight);
                //add specialwidth CODE
                readTableRowsHight(child,&(tableaidata->rowshight));
            }
            if("rowheaders" == tempElemnt.tagName())
            {
                if("true" == tempElemnt.attribute("show"))
                    tableaidata->rowsheadershow = true;
                else
                    tableaidata->rowsheadershow = false;
                tableaidata->rowsheaderheight = tempElemnt.attribute("rowsheaderheight").toInt();
            }
            if("headers" == tempElemnt.tagName())
            {
                if("true" == tempElemnt.attribute("show"))
                    tableaidata->columnheadershow = true;
                else
                    tableaidata->columnheadershow = false;
                tableaidata->headsheight = tempElemnt.attribute("height").toInt();
                tableaidata->headftsize = tempElemnt.attribute("ftsize").toInt();
                int headercount  = tempElemnt.attribute("headercount").toInt();
                QString normalheader = tempElemnt.attribute("normalheader");
                tableaidata->heads.clear();
                for(int i = 0 ; i < headercount ; i++)
                    tableaidata->heads.append(normalheader);
                //add specialwidth CODE
                readTableHeadersText(child,&(tableaidata->heads));
            }
            if("headbackcolor" == tempElemnt.tagName())
            {
#ifdef KF_BGR_COLOR
                tableaidata->headcolor.r = tempElemnt.attribute("b").toInt();
                tableaidata->headcolor.g = tempElemnt.attribute("g").toInt();
                tableaidata->headcolor.b = tempElemnt.attribute("r").toInt();
#else
                tableaidata->headcolor.r = tempElemnt.attribute("r").toInt();
                tableaidata->headcolor.g = tempElemnt.attribute("g").toInt();
                tableaidata->headcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("columntypes" == tempElemnt.tagName())
            {
                //tableaidata->columntypes.clear();
                readTableAiColumnTypes(child,&(tableaidata->columntypes));

            }
            if("rowitems" == tempElemnt.tagName())
            {
                //读取单元格
                readTableAiRows(child,&(tableaidata->rowslist));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readTableBiWidgets(const QDomNode &tablebis ,QList<KeyviaTableBIDataClass *> *list)
{
    QDomNode child = tablebis.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("biwidget" == tempElemnt.tagName())
            {
                KeyviaTableBIDataClass *tablebisdata = new KeyviaTableBIDataClass();
                tablebisdata->name = tempElemnt.attribute("name");
                readTableBiWidget(child,tablebisdata);
                list->append(tablebisdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
/**/
bool xml::readTableBiWidget(const QDomNode &tablebi, KeyviaTableBIDataClass *tablebidata)
{
    QDomNode child = tablebi.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(tablebidata->frame));
            }
            if("columns" == tempElemnt.tagName())
            {
                tablebidata->columncount = tempElemnt.attribute("columncount").toInt();
                int normalwidth = tempElemnt.attribute("normalwidth").toInt();
                tablebidata->columnswidth.clear();
                for(int i = 0 ; i < tablebidata->columncount ; i++)
                    tablebidata->columnswidth.append(normalwidth);
                //add specialwidth CODE
                readTableColumnsWidth(child,&(tablebidata->columnswidth));
            }
            if("rows" == tempElemnt.tagName())
            {
                tablebidata->rowcount = tempElemnt.attribute("rowcount").toInt();
                int normalhight = tempElemnt.attribute("normalhight").toInt();
                tablebidata->rowshight.clear();
                for(int i = 0 ; i < (tablebidata->rowcount) ; i++)
                    tablebidata->rowshight.append(normalhight);
                //add specialwidth CODE
                readTableRowsHight(child,&(tablebidata->rowshight));
            }
            if("rowheaders" == tempElemnt.tagName())
            {
                if("true" == tempElemnt.attribute("show"))
                    tablebidata->rowsheadershow = true;
                else
                    tablebidata->rowsheadershow = false;
                tablebidata->rowsheaderheight = tempElemnt.attribute("rowsheaderheight").toInt();
            }
            if("headers" == tempElemnt.tagName())
            {
                if("true" == tempElemnt.attribute("show"))
                    tablebidata->columnheadershow = true;
                else
                    tablebidata->columnheadershow = false;
                tablebidata->headsheight = tempElemnt.attribute("height").toInt();
                tablebidata->headftsize = tempElemnt.attribute("ftsize").toInt();
                int headercount  = tempElemnt.attribute("headercount").toInt();
                QString normalheader = tempElemnt.attribute("normalheader");
                tablebidata->heads.clear();
                for(int i = 0 ; i < headercount ; i++)
                    tablebidata->heads.append(normalheader);
                //add specialwidth CODE
                readTableHeadersText(child,&(tablebidata->heads));
            }
            if("headbackcolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                tablebidata->headcolor.r = tempElemnt.attribute("b").toInt();
                tablebidata->headcolor.g = tempElemnt.attribute("g").toInt();
                tablebidata->headcolor.b = tempElemnt.attribute("r").toInt();
#else
                tablebidata->headcolor.r = tempElemnt.attribute("r").toInt();
                tablebidata->headcolor.g = tempElemnt.attribute("g").toInt();
                tablebidata->headcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("columntypes" == tempElemnt.tagName())
            {
                //tableaidata->columntypes.clear();
                readTableBiColumnTypes(child,&(tablebidata->columntypes));
            }
            if("rowitems" == tempElemnt.tagName())
            {
                //读取单元格
                readTableBiRows(child,&(tablebidata->rowslist));
            }
            if("bicount" == tempElemnt.tagName())
            {
                tablebidata->bicount = tempElemnt.text().toInt();
            }
            if("bistart" == tempElemnt.tagName())
            {
                tablebidata->bistart = tempElemnt.text().toInt();
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readSettingsWidgets(const QDomNode &settingss ,QList<KeyviaSettingsDataClass *> *list)
{
    QDomNode child = settingss.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("settingswidget" == tempElemnt.tagName())
            {
                KeyviaSettingsDataClass *settingssdata = new KeyviaSettingsDataClass();
                settingssdata->name = tempElemnt.attribute("name");
                readSettingsWidget(child,settingssdata);
                list->append(settingssdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readSettingsWidget(const QDomNode &settings, KeyviaSettingsDataClass *settingsdata)
{

    QDomNode child = settings.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(settingsdata->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readReportsWidgets(const QDomNode &reports ,QList<KeyviaReportDataClass *> *list)
{
    QDomNode child = reports.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("settingswidget" == tempElemnt.tagName())
            {
                KeyviaReportDataClass *reportsdata = new KeyviaReportDataClass();
                reportsdata->name = tempElemnt.attribute("name");
                readReportsWidget(child,reportsdata);
                list->append(reportsdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readReportsWidget(const QDomNode &report, KeyviaReportDataClass *reportsdata)
{

    QDomNode child = report.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(reportsdata->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}


bool xml::readAnalogInputsWidgets(const QDomNode &targets ,QList<KeyviaAnalogInputDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("analoginputswidget" == tempElemnt.tagName())
            {
                KeyviaAnalogInputDataClass *targetdata = new KeyviaAnalogInputDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readAnalogInputsWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readAnalogInputsWidget(const QDomNode &target, KeyviaAnalogInputDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}


bool xml::readAnalogOutputsWidgets(const QDomNode &targets ,QList<KeyviaAnalogOutputDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("analogoutputswidget" == tempElemnt.tagName())
            {
                KeyviaAnalogOutputDataClass *targetdata = new KeyviaAnalogOutputDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readAnalogOutputsWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readAnalogOutputsWidget(const QDomNode &target, KeyviaAnalogOutputDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readParmsWidgets(const QDomNode &targets ,QList<KeyviaParmDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("parmswidget" == tempElemnt.tagName())
            {
                KeyviaParmDataClass *targetdata = new KeyviaParmDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readParmWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readParmWidget(const QDomNode &target, KeyviaParmDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readCommunityWidgets(const QDomNode &targets ,QList<KeyviaCommunityDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("communitywidget" == tempElemnt.tagName())
            {
                KeyviaCommunityDataClass *targetdata = new KeyviaCommunityDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readCommunityWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readCommunityWidget(const QDomNode &target, KeyviaCommunityDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readTestWidgets(const QDomNode &targets ,QList<KeyviaTestDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("testwidget" == tempElemnt.tagName())
            {
                KeyviaTestDataClass *targetdata = new KeyviaTestDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readTestWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTestWidget(const QDomNode &target, KeyviaTestDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readPasswordWidgets(const QDomNode &targets ,QList<KeyviaPasswordDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("passwordwidget" == tempElemnt.tagName())
            {
                KeyviaPasswordDataClass *targetdata = new KeyviaPasswordDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readPasswordWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readPasswordWidget(const QDomNode &target, KeyviaPasswordDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readLanguageWidgets(const QDomNode &targets ,QList<KeyviaLanguageDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("languagewidget" == tempElemnt.tagName())
            {
                KeyviaLanguageDataClass *targetdata = new KeyviaLanguageDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readLanguageWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readLanguageWidget(const QDomNode &target, KeyviaLanguageDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readTimeWidgets(const QDomNode &targets ,QList<KeyviaTimeDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("timewidget" == tempElemnt.tagName())
            {
                KeyviaTimeDataClass *targetdata = new KeyviaTimeDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readTimeWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTimeWidget(const QDomNode &target, KeyviaTimeDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readDeviceStatusWidgets(const QDomNode &targets ,QList<KeyviaDeviceStatusDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("devicestatuswidget" == tempElemnt.tagName())
            {
                KeyviaDeviceStatusDataClass *targetdata = new KeyviaDeviceStatusDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readDeviceStatusWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readDeviceStatusWidget(const QDomNode &target, KeyviaDeviceStatusDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readMainWireWidgets(const QDomNode &targets ,QList<KeyviaMainWireDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("mainwirewidget" == tempElemnt.tagName())
            {
                KeyviaMainWireDataClass *targetdata = new KeyviaMainWireDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readMainWireWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readMainWireWidget(const QDomNode &target, KeyviaMainWireDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readFileTranslateWidgets(const QDomNode &targets ,QList<KeyviaFileTranslateDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("filetranslatewidget" == tempElemnt.tagName())
            {
                KeyviaFileTranslateDataClass *targetdata = new KeyviaFileTranslateDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readFileTranslateWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readFileTranslateWidget(const QDomNode &target, KeyviaFileTranslateDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readAboutWidgets(const QDomNode &targets ,QList<KeyviaAboutDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("aboutwidget" == tempElemnt.tagName())
            {
                KeyviaAboutDataClass *targetdata = new KeyviaAboutDataClass();
                targetdata->name = tempElemnt.attribute("name");
                readAboutWidget(child,targetdata);
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readAboutWidget(const QDomNode &target, KeyviaAboutDataClass *data)
{

    QDomNode child = target.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("frame" == tempElemnt.tagName())
            {
                readFrame(child,&(data->frame));
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readGraph(const QDomNode &element, KeyviaMainWireFrameDataClass *pdataclass)
{
    QDomNode child = element.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("Switchs" == tempElemnt.tagName())
            {
                readMainWireSwitchs(child,&(pdataclass->switchdatalist));
            }
            if("AIs" == tempElemnt.tagName())
            {
                readMainWireAIs(child,&(pdataclass->aidatalist));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readMainWireSwitchs(const QDomNode &targets ,QList<KeyviaMainWireSwitchDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("Item" == tempElemnt.tagName())
            {
                KeyviaMainWireSwitchDataClass *targetdata = new KeyviaMainWireSwitchDataClass();

                targetdata->iColorOn = tempElemnt.attribute("ColorOn").toInt();
                targetdata->iColorOff = tempElemnt.attribute("ColorOff").toInt();
                targetdata->iColorErr = tempElemnt.attribute("ColorErr").toInt();
                targetdata->iBitmapGroup = tempElemnt.attribute("BitmapGroup").toInt();
                targetdata->iBitmapType = tempElemnt.attribute("BitmapType").toInt();
                targetdata->iBIType = tempElemnt.attribute("BIType").toInt();
                targetdata->iNegative = tempElemnt.attribute("Negative").toInt();
                targetdata->iBOType = tempElemnt.attribute("BOType").toInt();
                targetdata->x = tempElemnt.attribute("x").toInt();
                targetdata->y = tempElemnt.attribute("y").toInt();
                targetdata->hideLabel=tempElemnt.attribute("hideLabel").toInt();
                targetdata->xfix=tempElemnt.attribute("xfix").toInt();
                targetdata->yfix=tempElemnt.attribute("yfix").toInt();
                targetdata->NameX=int(tempElemnt.attribute("NameX").toDouble());
                targetdata->NameY=int(tempElemnt.attribute("NameY").toDouble());
                targetdata->NameFont=int(tempElemnt.attribute("NameFont").toDouble());
                targetdata->FocusDisable=int(tempElemnt.attribute("FocusDisable").toDouble());

                QStringList currentMPUVersionStrlist;
                currentMPUVersionStrlist=iMPUVersionStr.split(".");
                if(currentMPUVersionStrlist[0]!="V1")
                {   int n=65535;

                    for(int i=0;i<moduleobject-> HMIBIConfigParaList.length();i++)
                    {
                        if(moduleobject-> HMIBIConfigParaList.at(i).wQn==targetdata->iBOType)
                        {
                            n=i;
                            break;
                        }
                    }
                    if(n!=65535)
                    {
                        targetdata->iBIOnId = moduleobject-> HMIBIConfigParaList.at(n).wQnNO;
                        targetdata->iBIOffId = moduleobject-> HMIBIConfigParaList.at(n).wQnOFF;
                    }
                    else
                    {
                        targetdata->iBIOnId = 65535;
                        targetdata->iBIOffId = 65535;
                    }

                    n=65535;

                    for(int i=0;i<moduleobject-> HMILCConfigParaList.length();i++)
                    {
                        if(moduleobject-> HMILCConfigParaList.at(i).wQn==targetdata->iBOType)
                        {
                            n=i;
                            break;
                        }
                    }

                    if(n!=65535)
                    {
                        if(moduleobject-> HMILCConfigParaList.at(n).wQnClose==1)
                            targetdata->iBOCloseId = (targetdata->iBOType)*2+1;
                        else
                            targetdata->iBOCloseId = 0;

                        if(moduleobject-> HMILCConfigParaList.at(n).wQnTrip==1)
                            targetdata->iBOOpenId = (targetdata->iBOType)*2;
                        else
                            targetdata->iBOOpenId = 0;
                    }
                    else
                    {
                        targetdata->iBOOpenId = 0;
                        targetdata->iBOCloseId = 0;
                    }



                }
                else
                {
                    targetdata->iBIOnId = tempElemnt.attribute("BIOnId").toInt();
                    targetdata->iBIOffId = tempElemnt.attribute("BIOffId").toInt();
                    targetdata->iBOOpenId = tempElemnt.attribute("BOOpenId").toInt();
                    targetdata->iBOCloseId = tempElemnt.attribute("BOCloseId").toInt();

                }

               if((targetdata->iColorOn==0)&&(targetdata->iColorOff==0)&&(targetdata->iColorErr==0))
               {
                   targetdata->iColorOn  = 1;
                   targetdata->iColorOff = 0;
                   targetdata->iColorErr = 2;
               }

                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readMainWireAIs(const QDomNode &targets ,QList<KeyviaMainWireAIDataClass *> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("Item" == tempElemnt.tagName())
            {
                KeyviaMainWireAIDataClass *targetdata = new KeyviaMainWireAIDataClass();
                targetdata->iAIType = tempElemnt.attribute("AIType").toInt();

                int temp=tempElemnt.attribute("nIndex").toInt();
                bool ok=false;
                if(temp!=0)
                {
                    for(int ii=0;ii<moduleobject->KF130_RMList.length();ii++)
                    {
                        if(moduleobject->KF130_RMList.at(ii).wIndex==temp)
                        {
                            ok=true;
                            targetdata->iAIId=ii;
                            bUsenIndex=true;
                            break;
                        }
                    }
                }

                if(!ok)
                  targetdata->iAIId = tempElemnt.attribute("AIId").toInt();
                targetdata->iDisType = tempElemnt.attribute("DisType").toInt();
                targetdata->iFont = tempElemnt.attribute("Font").toInt();
                targetdata->x = tempElemnt.attribute("x").toInt();
                targetdata->y = tempElemnt.attribute("y").toInt();
                targetdata->iFontSize = tempElemnt.attribute("FontSize").toInt();
                list->append(targetdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}

/**/
bool xml::readTableRowsHight(const QDomNode &rows, QList<int> *rowshight)
{
    QDomNode child = rows.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("hight" == tempElemnt.tagName())
            {
                (*rowshight)[tempElemnt.attribute("row").toInt()] = tempElemnt.text().toInt();
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableColumnsWidth(const QDomNode &column, QList<int> *columnswidth)
{
    QDomNode child = column.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("width" == tempElemnt.tagName())
            {
                (*columnswidth)[tempElemnt.attribute("colum").toInt()] = tempElemnt.text().toInt();
            }
        }
        child = child.nextSibling();
    }
    return true;
}
/**/
bool xml::readTableHeadersText(const QDomNode &headers, QStringList *stringlist)
{
    QDomNode child = headers.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("header" == tempElemnt.tagName())
            {
                (*stringlist)[tempElemnt.attribute("colum").toInt()] = tempElemnt.text();
            }
        }
        child = child.nextSibling();
    }
    return true;
}
/**/
bool xml::readTableItems(const QDomNode &items, QList <KeyviaTableItemDataClass *> *list)
{
    QDomNode child = items.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("item" == tempElemnt.tagName())
            {
                KeyviaTableItemDataClass *itemdata = new KeyviaTableItemDataClass();
                itemdata->name = tempElemnt.attribute("name");
                readTableItem(child,itemdata);
                list->append(itemdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableItem(const QDomNode &item, KeyviaTableItemDataClass *itemdata)
{
    QDomNode child = item.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("itemtype" == tempElemnt.tagName())
            {
                itemdata->type = (TableItemType)tempElemnt.text().toInt();
            }
            if("column" == tempElemnt.tagName())
            {
                itemdata->column = tempElemnt.text().toInt();
            }
            if("row" == tempElemnt.tagName())
            {
                itemdata->row = (TableItemType)tempElemnt.text().toInt();
            }
            if("lineeditdata" == tempElemnt.tagName())
            {
                readTableLineeditItem(child,&(itemdata->Lineeditdata));
                itemdata->Lineeditdata.name = tempElemnt.attribute("name");
            }
            if("labeldata" == tempElemnt.tagName())
            {
                readTableLabelItem(child,&(itemdata->Labeldata));
                itemdata->Labeldata.name = tempElemnt.attribute("name");
            }
            if("stringdata" == tempElemnt.tagName())
            {
                readTableStringItem(child,&(itemdata->Stringdata));
                itemdata->Stringdata.name = tempElemnt.attribute("name");
            }
            if("comboxdata" == tempElemnt.tagName())
            {
                readTableComboBoxItem(child,&(itemdata->comdata));
                itemdata->comdata.name = tempElemnt.attribute("name");
            }
            if("btndata" == tempElemnt.tagName())
            {
                readTableBtnItem(child,&(itemdata->Btndata));
                itemdata->Btndata.name = tempElemnt.attribute("name");
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableStringItem(const QDomNode &item, KeyviaTableStringItemDataClass * pstringitemdata )
{
    QDomNode child = item.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("string" == tempElemnt.tagName())
            {
                pstringitemdata->string = tempElemnt.text();
            }
            if("ftsize" == tempElemnt.tagName())
            {
                pstringitemdata->ftpointsize = tempElemnt.text().toInt();
            }
            if("alignment" == tempElemnt.tagName())
            {
                pstringitemdata->alignmentflag = tempElemnt.text().toInt();
            }
            if("backcolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                pstringitemdata->backcolor.r = tempElemnt.attribute("b").toInt();
                pstringitemdata->backcolor.g = tempElemnt.attribute("g").toInt();
                pstringitemdata->backcolor.b = tempElemnt.attribute("r").toInt();
#else
                pstringitemdata->backcolor.r = tempElemnt.attribute("r").toInt();
                pstringitemdata->backcolor.g = tempElemnt.attribute("g").toInt();
                pstringitemdata->backcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("textcolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                pstringitemdata->textcolor.r = tempElemnt.attribute("b").toInt();
                pstringitemdata->textcolor.g = tempElemnt.attribute("g").toInt();
                pstringitemdata->textcolor.b = tempElemnt.attribute("r").toInt();
#else
                pstringitemdata->textcolor.r = tempElemnt.attribute("r").toInt();
                pstringitemdata->textcolor.g = tempElemnt.attribute("g").toInt();
                pstringitemdata->textcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableLabelItem(const QDomNode &item, KeyviaTableLabelItemDataClass * plabelitemdata )
{
    QDomNode child = item.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("string" == tempElemnt.tagName())
            {
                plabelitemdata->string = tempElemnt.text();
            }
            if("ftsize" == tempElemnt.tagName())
            {
                plabelitemdata->ftpointsize = tempElemnt.text().toInt();
            }
            if("alignment" == tempElemnt.tagName())
            {
                plabelitemdata->alignmentflag = tempElemnt.text().toInt();
            }
            if("backcolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                plabelitemdata->backcolor.r = tempElemnt.attribute("b").toInt();
                plabelitemdata->backcolor.g = tempElemnt.attribute("g").toInt();
                plabelitemdata->backcolor.b = tempElemnt.attribute("r").toInt();
#else
                plabelitemdata->backcolor.r = tempElemnt.attribute("r").toInt();
                plabelitemdata->backcolor.g = tempElemnt.attribute("g").toInt();
                plabelitemdata->backcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("textcolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                plabelitemdata->textcolor.r = tempElemnt.attribute("b").toInt();
                plabelitemdata->textcolor.g = tempElemnt.attribute("g").toInt();
                plabelitemdata->textcolor.b = tempElemnt.attribute("r").toInt();
#else
                plabelitemdata->textcolor.r = tempElemnt.attribute("r").toInt();
                plabelitemdata->textcolor.g = tempElemnt.attribute("g").toInt();
                plabelitemdata->textcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readTableComboBoxItem(const QDomNode &item, KeyviaTableComItemDataClass  * pcomboboxitemdata)
{
    QDomNode child = item.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("item" == tempElemnt.tagName())
            {
                pcomboboxitemdata->items.append(tempElemnt.text());
            }

        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableBtnItem(const QDomNode &item, KeyviaTableBtnItemDataClass *pbtnitemdata)
{
    QDomNode child = item.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("string" == tempElemnt.tagName())
            {
                pbtnitemdata->string = tempElemnt.text();
            }

        }
        child = child.nextSibling();
    }
    return true;

}
bool xml::readTableLineeditItem(const QDomNode &item, KeyviaTableLineEditItemDataClass *pedititemdata)
{
    QDomNode child = item.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("string" == tempElemnt.tagName())
            {
                pedititemdata->string = tempElemnt.text();
            }
            if("ftsize" == tempElemnt.tagName())
            {
                pedititemdata->ftpointsize = tempElemnt.text().toInt();
            }
            if("alignment" == tempElemnt.tagName())
            {
                pedititemdata->alignmentflag = tempElemnt.text().toInt();
            }
            if("font" == tempElemnt.tagName())
            {
                pedititemdata->font = tempElemnt.text();
                if("true" == tempElemnt.attribute("bold"))
                    pedititemdata->font_bold = true;
                else
                    pedititemdata->font_bold = false;
                if("true" == tempElemnt.attribute("italic"))
                    pedititemdata->font_italic = true;
                else
                    pedititemdata->font_italic = false;
                if("true" == tempElemnt.attribute("large"))
                    pedititemdata->font_large = true;
                else
                    pedititemdata->font_large = false;
            }
            //if("height" == tempElemnt.tagName())
            //{
            //    pedititemdata->height = tempElemnt.text().toInt();
            //}
            if("border" == tempElemnt.tagName())
            {
                pedititemdata->borderwidth = tempElemnt.text().toInt();
            }
            if("border-radius" == tempElemnt.tagName())
            {
                pedititemdata->borderradius = tempElemnt.text().toInt();
            }
            if("border-line" == tempElemnt.tagName())
            {
                pedititemdata->borderlinemode = tempElemnt.text();
            }
            if("backcolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                pedititemdata->backcolor.r = tempElemnt.attribute("b").toInt();
                pedititemdata->backcolor.g = tempElemnt.attribute("g").toInt();
                pedititemdata->backcolor.b = tempElemnt.attribute("r").toInt();
#else
                pedititemdata->backcolor.r = tempElemnt.attribute("r").toInt();
                pedititemdata->backcolor.g = tempElemnt.attribute("g").toInt();
                pedititemdata->backcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("bordercolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                pedititemdata->bordercolor.r = tempElemnt.attribute("b").toInt();
                pedititemdata->bordercolor.g = tempElemnt.attribute("g").toInt();
                pedititemdata->bordercolor.b = tempElemnt.attribute("r").toInt();
#else
                pedititemdata->bordercolor.r = tempElemnt.attribute("r").toInt();
                pedititemdata->bordercolor.g = tempElemnt.attribute("g").toInt();
                pedititemdata->bordercolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("selectioncolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                pedititemdata->selectioncolor.r = tempElemnt.attribute("b").toInt();
                pedititemdata->selectioncolor.g = tempElemnt.attribute("g").toInt();
                pedititemdata->selectioncolor.b = tempElemnt.attribute("r").toInt();
#else
                pedititemdata->selectioncolor.r = tempElemnt.attribute("r").toInt();
                pedititemdata->selectioncolor.g = tempElemnt.attribute("g").toInt();
                pedititemdata->selectioncolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
            if("textcolor" == tempElemnt.tagName())
            {

#ifdef KF_BGR_COLOR
                pedititemdata->textcolor.r = tempElemnt.attribute("b").toInt();
                pedititemdata->textcolor.g = tempElemnt.attribute("g").toInt();
                pedititemdata->textcolor.b = tempElemnt.attribute("r").toInt();
#else
                pedititemdata->textcolor.r = tempElemnt.attribute("r").toInt();
                pedititemdata->textcolor.g = tempElemnt.attribute("g").toInt();
                pedititemdata->textcolor.b = tempElemnt.attribute("b").toInt();
#endif
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readTableAiRows(const QDomNode &rows, QList <KeyviaTableAIRowDataClass *> *list)
{
    QDomNode child = rows.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("rowitem" == tempElemnt.tagName())
            {
                KeyviaTableAIRowDataClass *rowdata = new KeyviaTableAIRowDataClass();
                rowdata->name = tempElemnt.attribute("name");
                readTableAiRow(child,rowdata);
                list->append(rowdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableAiRow(const QDomNode &row, KeyviaTableAIRowDataClass *rowdata)
{
    QDomNode child = row.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("rownumber" == tempElemnt.tagName())
            {
                rowdata->rowNumber = tempElemnt.text().toInt();
            }
            if("dec" == tempElemnt.tagName())
            {
                rowdata->dec = tempElemnt.text().toInt();
            }
            if("ainumber" == tempElemnt.tagName())
            {
                rowdata->AINumber = tempElemnt.text().toInt();
            }
            if("abbr" == tempElemnt.tagName())
            {
                rowdata->abbr = tempElemnt.text();
            }
            if("name" == tempElemnt.tagName())
            {
                rowdata->name = tempElemnt.text();
            }
            if("unit" == tempElemnt.tagName())
            {
                rowdata->unit = tempElemnt.text();
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readTableAiColumnTypes(const QDomNode &types,QList<TableAIColumnType> *columntypeslist)
{
    columntypeslist->clear();
    QDomNode child = types.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("columntype" == tempElemnt.tagName())
            {
                columntypeslist->append((TableAIColumnType)(tempElemnt.text().toInt()));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readTableBiRows(const QDomNode &rows, QList <KeyviaTableBIRowDataClass *> *list)
{
    QDomNode child = rows.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("rowitem" == tempElemnt.tagName())
            {
                KeyviaTableBIRowDataClass *rowdata = new KeyviaTableBIRowDataClass();
                rowdata->name = tempElemnt.attribute("name");
                readTableBiRow(child,rowdata);
                list->append(rowdata);
            }
        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableBiRow(const QDomNode &row, KeyviaTableBIRowDataClass *rowdata)
{
    QDomNode child = row.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("rownumber" == tempElemnt.tagName())
            {
                rowdata->rowNumber = tempElemnt.text().toInt();
            }

            if("binumber" == tempElemnt.tagName())
            {
                rowdata->BINumber = tempElemnt.text().toInt();
            }

            if("name" == tempElemnt.tagName())
            {
                rowdata->name = tempElemnt.text();
            }

        }
        child = child.nextSibling();
    }
    return true;
}


bool xml::readLangList(const QDomNode &targets,QList<struct KeyviaLanguageStruct> *list)
{
    QDomNode child = targets.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();

            struct KeyviaLanguageStruct tempStruct;
            if("LanItem" == tempElemnt.tagName())
            {

                tempStruct.code = tempElemnt.attribute("code");
                tempStruct.qmfile = tempElemnt.attribute("qmfile");
                tempStruct.dbtrfile = tempElemnt.attribute("dbtrfile");
                tempStruct.showText = tempElemnt.attribute("showText");


                list->append(tempStruct);
            }

        }
        child = child.nextSibling();
    }
    return true;
}
bool xml::readTableBiColumnTypes(const QDomNode &types,QList<TableBIColumnType> *columntypeslist)
{
    columntypeslist->clear();
    QDomNode child = types.firstChild();
    QDomElement tempElemnt;
    while(!child.isNull())
    {
        if(child.isElement())
        {
            tempElemnt = child.toElement();
            if("columntype" == tempElemnt.tagName())
            {
                columntypeslist->append((TableBIColumnType)(tempElemnt.text().toInt()));
            }
        }
        child = child.nextSibling();
    }
    return true;
}

bool xml::readScreenCfg(const QString &xmlname,class KeyviaScreenDataClass *pdataclass)
{
    QString xmlfile = QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH +xmlname+".xml";
    if(false == readDomXmlFile(xmlfile))
    {
        KeyviaDebug() << "File :" << xmlfile << "read error.";
        return false;
    }

    QDomElement root = doc.documentElement();
    if (root.tagName() != xmlname) {
        KeyviaDebug() << "file is not " << xmlname <<" file";
        return false;
    }
    //KeyviaDebug() << "doc read "<< xmlname <<" cfg finished. ";
    readWidgets(root,pdataclass);
    return true;
}

bool xml::readWidgetCfg(const QString &xmlname, DataClassType type, PTR pdataclass)
{
    //读取文件
    QString xmlfile ;

    if(MAINWIREFRAMETTYPE == type)
        xmlfile = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH +xmlname+"/" + xmlname + ".xml";
        //xmlfile = QDir::currentPath()+"/" +(QString)CONFIG_MIMIC_PATH +xmlname+"/MainWireCfg.xml";
    else if(LANGUAGETYPE == type)
        xmlfile = QDir::currentPath()+(QString)CONFIG_LANGUAGE_PATH +xmlname+".xml";
    else if(HELPBUTTONTYPE==type)
        xmlfile = QDir::currentPath()+(QString)CONFIG_HELP_PATH +xmlname+".xml";
    else
        xmlfile = QDir::currentPath()+(QString)CONFIG_RELATIVE_PATH +xmlname+".xml";
    if(false == readDomXmlFile(xmlfile))
    {
        qWarning() << "File :" << xmlfile << "read error.";
        return false;
    }
    //判断数据结构类型
    if(type < 0 || type > TYPENUMBER)
    {
        qWarning() << "the 2 parameter  is out of DataClassType";
        return false;
    }

    //验证文件内容
    QDomElement root = doc.documentElement();
    if (root.tagName() != xmlname&& root.tagName()!= QString("xmldata") ) {
        qWarning() << "file is not " << xmlname <<" file";
        return false;
    }
    //qInfo() << "doc read "<< xmlname <<" cfg finished. ";

    //读取数据到数据结构中
    switch(type)
    {

    case MENUSWIDGETTYPE:
        readWidgets(root,(KeyviaMenusWidgetDataClass *)pdataclass);
        break;
    case SCREENTYPE:
        readWidgets(root,(KeyviaScreenDataClass *)pdataclass);
        break;
    case COMMONWIDGETTYPE:
        readWidgets(root,(KeyviaComWidgetDataClass *)pdataclass);
        break;
    case MAINWIREFRAMETTYPE:
        readWidgets(root,(KeyviaMainWireFrameDataClass *)pdataclass);
        break;
    case GLOBALDATATYPE:
        readGlobalData(root,(KeyviaGlobalDataClass *)pdataclass);
        break;
    case LANGUAGETYPE:
        readLanguagesList(root,(KeyviaLanguagesDataClass *)pdataclass);
        break;
    case HELPBUTTONTYPE:
        readHelpButtonList(root,(KeyviaHelpButtonListDataClass *)pdataclass);
        break;
    case OTHERWIDGETTYPE:

    case TYPENUMBER:
    default:
        qWarning() << "the 2 parameter  is not support";
        return false;
    }
    return true;
}
/*void  xml::testsignal1(DataClassType widgettype,PTR pdataclass)
{}
*/
