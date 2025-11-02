/*************************************************************************
*
*   文件名称：
*
*
*   软件模块：AO页面
*
*
*	描述
*
*
*
*   函数
*
*
*	修改历史
*
*		修改人		修改日期		修改内容
*
*
*************************************************************************/
#include "keyviaanalogoutput2widget.h"

#define	   SCHANNELOBJECT_NUM		7

/*********************************************************************************************
*函数名 : KeyviaItemComboboxMapping
*函数功能描述 : 构建KeyviaItemComboboxMapping
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

KeyviaItemComboboxMapping::KeyviaItemComboboxMapping(QObject *parent )
    :QItemDelegate(parent)
{


}
/*********************************************************************************************
*函数名 : createEditor
*函数功能描述 : 构建编辑器
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
QWidget * KeyviaItemComboboxMapping::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{


    (void)option;
    (void)index;

    QComboBox *editor = new QComboBox(parent);

    editor->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 30px;"
                               "}");


    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);
    for(int i = 0 ; i< strList_AO_ChannelRange_AIMap.length() ; i++)
    {
        editor->addItem(icon,strList_AO_ChannelRange_AIMap.at(i));
    }


    return editor;

}
/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 给编辑器设置数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxMapping::setEditorData(QWidget *editor, const QModelIndex &index) const
{

    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);
    int i = box->findText(str);
    box->setCurrentIndex(i);

}
/*********************************************************************************************
*函数名 : setModelData
*函数功能描述 : 关闭控件并且向上层传递函数
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxMapping::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();
    model->setData(index,str);

}
/*********************************************************************************************
*函数名 : updateEditorGeometry
*函数功能描述 : 更新控件位置和大小
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxMapping::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{

    (void)index;
    editor->setGeometry(option.rect);


}
/*********************************************************************************************
*函数名 : KeyviaItemComboboxPolarity
*函数功能描述 : 构建KeyviaItemComboboxPolarity
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaItemComboboxPolarity::KeyviaItemComboboxPolarity(QObject *parent )
    :QItemDelegate(parent)
{

}
/*********************************************************************************************
*函数名 : createEditor
*函数功能描述 : 构建编辑器
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
QWidget * KeyviaItemComboboxPolarity::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{


    (void)option;
    (void)index;

    QComboBox *editor = new QComboBox(parent);
    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);
    for(int i = 0 ; i< strList_AO_ChannelRange_Polarity.length() ; i++)
    {
        editor->addItem(icon,strList_AO_ChannelRange_Polarity.at(i));
    }

    return editor;
}
/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 给编辑器设置数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxPolarity::setEditorData(QWidget *editor, const QModelIndex &index) const
{

    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);
    int i = box->findText(str);
    box->setCurrentIndex(i);

}
/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 关闭控件并且上层传递函数
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxPolarity::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();
    model->setData(index,str);

}
/*********************************************************************************************
*函数名 : updateEditorGeometry
*函数功能描述 : 更新控件的位置和大小
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxPolarity::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{

    (void)index;
    editor->setGeometry(option.rect);


}
/*********************************************************************************************
*函数名 : KeyviaItemComboboxAOType
*函数功能描述 : 构建KeyviaItemComboboxAOType
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaItemComboboxAOType::KeyviaItemComboboxAOType(QObject *parent )
    :QItemDelegate(parent)
{

}
/*********************************************************************************************
*函数名 : createEditor
*函数功能描述 : 构建编辑器并初始化内容
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
QWidget * KeyviaItemComboboxAOType::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{

    (void)option;
    (void)index;
    QComboBox *editor = new QComboBox(parent);
    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    editor->addItem(icon," 0 ~ 5 V");
    editor->addItem(icon," 0 ~10 V");
    editor->addItem(icon,"-5 ~ 5 V");
    editor->addItem(icon,"-10~10 V");
    editor->addItem(icon," 4 ~20mA");
    editor->addItem(icon," 0 ~20mA");
    editor->addItem(icon," 0 ~24mA");


    return editor;
}

/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 设置编辑器数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxAOType::setEditorData(QWidget *editor, const QModelIndex &index) const
{


    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);

    int i = box->findText(str);
    box->setCurrentIndex(i);


}
/*********************************************************************************************
*函数名 : setModelData
*函数功能描述 : 编辑编辑器并且向上传递数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxAOType::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{


    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();
    model->setData(index,str);

}
/*********************************************************************************************
*函数名 : updateEditorGeometry
*函数功能描述 : 更新控件的位置和大小
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxAOType::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{

    (void)index;
    editor->setGeometry(option.rect);


}
/*********************************************************************************************
*函数名 : KeyviaItemSpinBoxForChannelRangerValue
*函数功能描述 : 构建KeyviaItemSpinBoxForChannelRangerValue
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaItemSpinBoxForChannelRangerValue::KeyviaItemSpinBoxForChannelRangerValue(QObject *parent )
    :QItemDelegate(parent)
{


    iMaxValue = 65535;
    iMinValue = 0;

}
/*********************************************************************************************
*函数名 : setMaxValue
*函数功能描述 : 设置编辑器的最大值
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForChannelRangerValue::setMaxValue(int iMax)
{

    iMaxValue = iMax;

}
/*********************************************************************************************
*函数名 : setMinValue
*函数功能描述 : 设置编辑器的最小值
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForChannelRangerValue::setMinValue(int iMin)
{

    iMinValue = iMin;

}
/*********************************************************************************************
*函数名 : setRangeValue
*函数功能描述 : 更改编辑器的最大最小值
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForChannelRangerValue::setRangeValue(int iMin,int iMax)
{

    iMinValue = iMin;
    iMaxValue = iMax;

}
/*********************************************************************************************
*函数名 : createEditor
*函数功能描述 : 创建编辑器
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
QWidget * KeyviaItemSpinBoxForChannelRangerValue::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{

    (void)option;
    int row = index.row();
    if(row < 0)
        row = 0;
    KeyviaSpinBox *editor2 = new KeyviaSpinBox(parent);

    if(Screentype)
      editor2->setButtonSymbols(QAbstractSpinBox::NoButtons);

    editor2->installEventFilter((MainWindow *)pKeyviaMainWindow);
    editor2->setRange(0,2147483647);


    return editor2;
}
/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 设置编辑器数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForChannelRangerValue::setEditorData(QWidget *editor, const QModelIndex &index) const
{

    QString  text = index.model()->data(index,Qt::EditRole).toString();

    KeyviaSpinBox *editor2 = static_cast<KeyviaSpinBox*>(editor);
    editor2->setValue(text.toDouble());


}
/*********************************************************************************************
*函数名 : setModelData
*函数功能描述 : 关闭编辑器并且向上层传递数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForChannelRangerValue::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    int row = index.row();
     if(row < 0)
         row = 0;


    KeyviaSpinBox *editor2 = static_cast<KeyviaSpinBox*>(editor);
    QString text = QString::number(editor2->value());
    int iMaxValuetemp = (int)(moduleobject->outChannelList.at(row).wRangeMax);
    int iMinValuetemp= (int)(moduleobject->outChannelList.at(row).wRangeMin);
    double textValue;
    textValue=text.toDouble();
    if(textValue<iMinValuetemp)
    {
        text = QString::number(iMinValuetemp);
        model->setData(index,text,Qt::EditRole);
        return;
    }
    if(textValue>iMaxValuetemp)
    {
        text = QString::number(iMaxValuetemp);
        model->setData(index,text,Qt::EditRole);
        return;
    }



    model->setData(index,text,Qt::EditRole);

}
/*********************************************************************************************
*函数名 : updateEditorGeometry
*函数功能描述 : 更新控件的位置和大小
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForChannelRangerValue::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{

    (void)index;
    editor->setGeometry(option.rect);

}



/*********************************************************************************************
*函数名 : KeyviaAnalogOutput2Widget
*函数功能描述 : 创建AO页面
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

KeyviaAnalogOutput2Widget::KeyviaAnalogOutput2Widget(QWidget *parent) :
    QWidget(parent)
{

    bFinishLoadWidget = false;
    bFocusInTable=false;

}
/*********************************************************************************************
*函数名 : setupAOWidget
*函数功能描述 : 创建TAB
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::setupAOWidget()
{

    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;

    QVBoxLayout *outputLayout = new QVBoxLayout();
    setLayout(outputLayout);
    setContentsMargins(0,0,0,0);
    outputLayout->setContentsMargins(0,0,0,0);

    outputTabWidget = new QTabWidget(this);
    outputLayout->addWidget(outputTabWidget);

    configWidget = new QTableWidget(this);
    outputTabWidget->addTab(configWidget,tr("Channel Range"));

    calibrationWidget = new QWidget(this);
    outputTabWidget->addTab(calibrationWidget,tr("Calibration"));
#ifdef Q_OS_LINUX
    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="QWidge{background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_B_2)+");}\
                          QTabWidge{color:rgb(255,255,255)}\
                          QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                          QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                          QTabBar::tab{height:45}\
                          TabBar::scroller {width:45;border:0;padding: 0px;}\
                          QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                          TabBar::scroller:focus{background-color:rgb(85,170,255)}";

        outputTabWidget->setStyleSheet(setStyleSheetstr);

        QString setStyleSheetstr2="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_R_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_B_2)+")";

        configWidget->setStyleSheet(setStyleSheetstr2);
    }
    else
    {
        QString setStyleSheetstr;
        setStyleSheetstr="QWidge{background-color: rgb(255,255,255);}\
                          QTabWidge{color:rgb(255,255,255)}\
                          QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                          QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                          QTabBar::tab{height:45}\
                          TabBar::scroller {width:45;border:0;padding: 0px;}\
                          QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                          TabBar::scroller:focus{background-color:rgb(85,170,255)}";

        outputTabWidget->setStyleSheet(setStyleSheetstr);

        QString setStyleSheetstr2="background-color: rgb(255,255,255)";

        configWidget->setStyleSheet(setStyleSheetstr2);
    }
#else
    if(iColorStyle==2)
    {
        QString setStyleSheetstr;
        setStyleSheetstr="QWidge{background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_R_2)+");}\
                          QTabWidge{color:rgb(255,255,255)}\
                          QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                          QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                          QTabBar::tab{height:45}\
                          TabBar::scroller {width:45;border:0;padding: 0px;}\
                          QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                          TabBar::scroller:focus{background-color:rgb(255,170,85)}";

        outputTabWidget->setStyleSheet(setStyleSheetstr);

        QString setStyleSheetstr2="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                 +QString::number(SCREEN_BACK_COLOR_R_2)+")";

        configWidget->setStyleSheet(setStyleSheetstr2);

        calibrationWidget->setStyleSheet(setStyleSheetstr2);
    }
    else
    {
        QString setStyleSheetstr;
        setStyleSheetstr="QWidge{background-color: rgb(255,255,255);}\
                          QTabWidge{color:rgb(255,255,255)}\
                          QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                          QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                          QTabBar::tab{height:45}\
                          TabBar::scroller {width:45;border:0;padding: 0px;}\
                          QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                          TabBar::scroller:focus{background-color:rgb(255,170,85)}";

        outputTabWidget->setStyleSheet(setStyleSheetstr);

        QString setStyleSheetstr2="background-color: rgb(255,255,255)";

        configWidget->setStyleSheet(setStyleSheetstr2);


    }
#endif
    setupConfigWidget();
    setupCalibrationWidget();

}
/*********************************************************************************************
*函数名 : setupAOWidget
*函数功能描述 : 初始化AO子页面数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::setupAODataWidget()
{

    setupConfigDataWidget();
    setupCalibrationDataWidget();
    bFinishLoadWidget = true;
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;

}
/*********************************************************************************************
*函数名 : setupConfigWidget
*函数功能描述 : 创建Channel Range页面表格
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::setupConfigWidget()
{

    QVBoxLayout *configVLayout = new QVBoxLayout();
    configWidget->setLayout(configVLayout);
    configTable =  new KeyviaTableView(this);



    m_Modelconfig = new KeyviaCenterModel(this);
    configTable->setModel(m_Modelconfig);

    configVLayout->addWidget(configTable);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnCfgRefresh  = new QPushButton(this);
    pBtnCfgRefresh->setText(tr("Refresh"));
    pBtnCfgSave  = new QPushButton(this);
    pBtnCfgSave->setText(tr("Save"));
    pBtnCfgSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
    pBtnCfgRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnCfgSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    if(iColorStyle==2)
    {
        QString setStyleSheetstr2="background-color: rgb(255,255,255)";

        configTable->setStyleSheet(setStyleSheetstr2);
        pBtnCfgSave->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                    QPushButton:focus{background-color:rgb(85,170,255);}");
    }
#else
    pBtnCfgRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnCfgSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    if(iColorStyle==2)
    {
        QString setStyleSheetstr2="background-color: rgb(255,255,255)";

        configTable->setStyleSheet(setStyleSheetstr2);
        pBtnCfgSave->setStyleSheet("QPushButton{color:black;background-color:white;}\
                                    QPushButton:focus{background-color:rgb(255,170,85);}");
    }
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnCfgRefresh);
    pPbtnHBox->addWidget(pBtnCfgSave);
    pPbtnHBox->addStretch();
    configVLayout->addLayout(pPbtnHBox);

    connect(pBtnCfgRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnCFGRefresh_clicked()));
    connect(pBtnCfgSave ,SIGNAL(clicked()),this,SLOT(on_pBtnCFGSave_clicked()));
    connect(configTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));
    //设置table的大小
    wCfgRowCount = moduleobject->m_T130_RelayDispTable.wOutChannelCount;

    wCfgColCount = 6;

    m_Modelconfig->setRowCount(wCfgRowCount);
    m_Modelconfig->setColumnCount(wCfgColCount);

    configTable->verticalHeader()->setHidden(true);
    configTable->horizontalHeader()->setStretchLastSection(true);
    QStringList headers;
    headers<<tr("No.")<<tr("AI Mapping")<<tr("Polarity")<< tr("AO Type") << tr("Value") << tr("Limits");
    m_Modelconfig->setHorizontalHeaderLabels(headers);

    configTable->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);
    configTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    configTable->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    configTable->verticalScrollBar()->setStyleSheet(
                                                "QScrollBar:vertical {"
                                                "margin: 0px 0px 0px 0px;"
                                                "width: 30px;"
                                                "}"
                                                ".QScrollBar::add-line:vertical"
                                                "{"
                                                "height:0px;"
                                                "}"
                                              ".QScrollBar::sub-line:vertical"
                                              "{"
                                              "height:0px;"
                                              "}"
                                              );
    configTable->setColumnWidth(0,36);
    configTable->setColumnWidth(1,97);
    configTable->setColumnWidth(2,93);
    configTable->setColumnWidth(3,95);
    configTable->setColumnWidth(4,57);
    configTable->setColumnWidth(5,60);

    pBtnCfgRefresh->setHidden(true);

    strList_AO_ChannelRange_AIMap.clear();
    strList_AO_ChannelRange_AIMap << "NULL";
    for(int i = 0 ; i< moduleobject->m_T130_RelayDispTable.wInChannelCount ; i++)
    {
        strList_AO_ChannelRange_AIMap << tr("AI") + QString(" %1").arg(i+1);
    }

    mapping_combobox  = new KeyviaItemComboboxMapping;

    polarity_combobox = new KeyviaItemComboboxPolarity;
    aoType_combobox   = new KeyviaItemComboboxAOType;
    channelRange_spinbox   = new KeyviaItemSpinBoxForChannelRangerValue;

    configTable->setItemDelegateForColumn(1,mapping_combobox);
    configTable->setItemDelegateForColumn(2,polarity_combobox);
    configTable->setItemDelegateForColumn(3,aoType_combobox);
    configTable->setItemDelegateForColumn(4,channelRange_spinbox);


}
/*********************************************************************************************
*函数名 : setupConfigDataWidget
*函数功能描述 : 初始化Channel Range数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::setupConfigDataWidget()
{


    //初始化数据
    wCfgInChannelCount = moduleobject->m_T130_RelayDispTable.wInChannelCount;
    TOutputCH_Disp outChannelDisp;

    QList<TOutputCH_Disp> *list = &(moduleobject->outChannelList);
    QListIterator<TOutputCH_Disp> i(*list);

    QModelIndex s;
    int n = 0;

    while(i.hasNext())
    {
        outChannelDisp = i.next();
        QString str = GetCorrectUnicode(QByteArray(outChannelDisp.strSymbol));

        s = m_Modelconfig->index(n,0,QModelIndex());
        m_Modelconfig->setData(s,str);

        str = QString::number(outChannelDisp.wRangeMin)+"~"+QString::number(outChannelDisp.wRangeMax);
        s = m_Modelconfig->index(n,5,QModelIndex());
        m_Modelconfig->setData(s,str);


        str = tr("");
        s = m_Modelconfig->index(n,1,QModelIndex());
        m_Modelconfig->setData(s,str);

        str = tr("");
        s = m_Modelconfig->index(n,2,QModelIndex());
        m_Modelconfig->setData(s,str);

        str = tr("");
        s = m_Modelconfig->index(n,3,QModelIndex());
        m_Modelconfig->setData(s,str);

        str = tr("");
        s = m_Modelconfig->index(n,4,QModelIndex());
        m_Modelconfig->setData(s,str);

        m_Modelconfig->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_Modelconfig->item(n,5)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);


        configTable->setRowHeight(n,40);
        if(!bReadyAO)
        {
           m_Modelconfig->item(n,0) ->setEnabled(false);
           m_Modelconfig->item(n,1) ->setEnabled(false);
           m_Modelconfig->item(n,2) ->setEnabled(false);
           m_Modelconfig->item(n,3) ->setEnabled(false);
           m_Modelconfig->item(n,4) ->setEnabled(false);
           m_Modelconfig->item(n,5) ->setEnabled(false);
        }

        n++;
    }
    configTable->installEventFilter(this);

    QTimer::singleShot(100,this,SLOT(on_pBtnCFGRefresh_clicked()));

}
/*********************************************************************************************
*函数名 : setupCalibrationWidget
*函数功能描述 : 创建Calibration 页面
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::setupCalibrationWidget()
{


    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);

    //自动校验
    QVBoxLayout *VLay4 = new QVBoxLayout();
    QHBoxLayout *objectHLay = new QHBoxLayout();
    QHBoxLayout *channelHLay = new QHBoxLayout();
    QHBoxLayout *typeHLay = new QHBoxLayout();
    QHBoxLayout *initialHLay = new QHBoxLayout();
    QHBoxLayout *sourceHLay = new QHBoxLayout();

    calibrationWidget->setLayout(VLay4);

    QLabel *objectLabel = new QLabel(this);
    pComCaliObject = new QComboBox(this);
    pComCaliObject->setFixedWidth(130);
    objectLabel->setText(tr("Calibration Object"));
    pComCaliObject->addItem(tr("Zero Drift"));
    pComCaliObject->addItem(tr("Max. Range"));
    pComCaliObject->setCurrentIndex(0);
    objectHLay->addSpacing(70);
    objectHLay->addWidget(objectLabel);
    objectHLay->addWidget(pComCaliObject);
    objectHLay->addSpacing(70);

    QLabel *channelLabel = new QLabel(this);
    pComCaliChannel = new QComboBox(this);
    pComCaliChannel->setFixedWidth(130);
    channelLabel->setText(tr("Select AO"));
    pComCaliChannel->addItem(tr("AO 1"));
    pComCaliChannel->addItem(tr("AO 2"));
    pComCaliChannel->setCurrentIndex(0);
    channelHLay->addSpacing(70);
    channelHLay->addWidget(channelLabel);
    channelHLay->addWidget(pComCaliChannel);
    channelHLay->addSpacing(70);

    typeLabel = new QLabel(this);
    pComCaliType = new QComboBox(this);
    pComCaliType->setFixedWidth(130);
    typeLabel->setText(tr("AO Type"));
    pComCaliType->addItem("0 ~ 5  V");
    pComCaliType->addItem("0 ~ 10 V");
    pComCaliType->addItem("-5 ~ 5 V");
    pComCaliType->addItem("-10 ~ 10 V");
    pComCaliType->addItem("4 ~ 20 mA");
    pComCaliType->addItem("0 ~ 20 mA");
    pComCaliType->addItem("0 ~ 24 mA");

    pComCaliType->setCurrentIndex(0);
    typeHLay->addSpacing(70);
    typeHLay->addWidget(typeLabel);
    typeHLay->addWidget(pComCaliType);
    typeHLay->addSpacing(70);



    initvalueLabel = new QLabel(this);
    pSpinInitValue = new KeyviaSpinBox(this);

    pSpinInitValue->installEventFilter(this->parent()->parent());
    pSpinInitValue->setFixedWidth(130);
    pSpinInitValue->setRange(0,65535);

    initvalueLabel->setText(tr("Digital Output"));
    initialHLay->addSpacing(70);
    initialHLay->addWidget(initvalueLabel);
    initialHLay->addWidget(pSpinInitValue);
    initialHLay->addSpacing(70);


    resoultLabel = new QLabel(this);
    pSpinSourceValue = new KeyviaSpinBox(this);
    pSpinSourceValue->installEventFilter(this->parent()->parent());
    pSpinSourceValue->setFixedWidth(130);
    pSpinSourceValue->setRange(0,65535);
    resoultLabel->setText(tr("Measured Value"));
    resoultLabel->hide();
    pSpinSourceValue->hide();

    sourceHLay->addSpacing(70);
    sourceHLay->addWidget(resoultLabel);
    sourceHLay->addWidget(pSpinSourceValue);
    sourceHLay->addSpacing(70);

    QHBoxLayout *pInfoHBox  = new QHBoxLayout();
    labelNote2 = new QLabel(this);
    labelNote2->setText(tr(""));
    labelNote2->setFixedHeight(50);
    pInfoHBox->addStretch();
    pInfoHBox->addWidget(labelNote2);
    pInfoHBox->addStretch();

    //按钮
    QHBoxLayout *BtnsAllHbox = new QHBoxLayout();
    BtnsAllHbox->setSpacing(50);
    BtnsAllHbox->addStretch();
    QHBoxLayout *BtnLHBox = new QHBoxLayout();
    BtnsAllHbox->addLayout(BtnLHBox);
    BtnLHBox->setSpacing(10);
    QLabel *BtnLHLable = new QLabel(this);
    BtnLHLable->setText(tr("Coarse"));
    BtnLHBox->addWidget(BtnLHLable);
    QVBoxLayout *BtnLVBox = new QVBoxLayout();
    BtnLHBox->addLayout(BtnLVBox);
    BtnLVBox->setSpacing(0);

    pBtnLU = new QPushButton(this);
    BtnLVBox->addWidget(pBtnLU);
    pBtnLU->setFixedSize(32,32);
    pBtnLU->setIconSize(pBtnLU->size());

    pBtnLU->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconUp);


    pBtnLD = new QPushButton(this);
    BtnLVBox->addWidget(pBtnLD);
    pBtnLD->setFixedSize(32,32);
    pBtnLD->setIconSize(pBtnLD->size());
    pBtnLD->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconDown);



    QHBoxLayout *BtnNHBox = new QHBoxLayout();
    BtnsAllHbox->addLayout(BtnNHBox);
    BtnNHBox->setSpacing(10);
    QLabel *BtnNHLable = new QLabel(this);
    BtnNHLable->setText(tr("Middle"));
    BtnNHBox->addWidget(BtnNHLable);
    QVBoxLayout *BtnNVBox = new QVBoxLayout();
    BtnNHBox->addLayout(BtnNVBox);
    BtnNVBox->setSpacing(0);

    pBtnNU = new QPushButton(this);
    BtnNVBox->addWidget(pBtnNU);
    pBtnNU->setFixedSize(32,32);
    pBtnNU->setIconSize(pBtnNU->size());
    pBtnNU->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconUp);



    pBtnND = new QPushButton(this);
    BtnNVBox->addWidget(pBtnND);
    pBtnND->setFixedSize(32,32);
    pBtnND->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconDown);
    pBtnND->setIconSize(pBtnND->size());





    QHBoxLayout *BtnSHBox = new QHBoxLayout();
    BtnsAllHbox->addLayout(BtnSHBox);
    BtnsAllHbox->addStretch();
    BtnSHBox->setSpacing(10);
    QLabel *BtnSHLable = new QLabel(this);
    BtnSHLable->setText(tr("Fine"));
    BtnSHBox->addWidget(BtnSHLable);
    QVBoxLayout *BtnSVBox = new QVBoxLayout();
    BtnSHBox->addLayout(BtnSVBox);
    BtnSVBox->setSpacing(0);

    pBtnSU = new QPushButton(this);
    BtnSVBox->addWidget(pBtnSU);
    pBtnSU->setFixedSize(32,32);
    pBtnSU->setIconSize(pBtnSU->size());
    pBtnSU->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconUp);


    pBtnSD = new QPushButton(this);
    BtnSVBox->addWidget(pBtnSD);
    pBtnSD->setFixedSize(32,32);
    pBtnSD->setIconSize(pBtnSD->size());
    pBtnSD->setIcon(((MainWindow *)(pKeyviaMainWindow))->IconDown);


    QHBoxLayout *pPbtnHBox = new QHBoxLayout();

    pBtnCaliSave  = new QPushButton(this);
    pBtnCaliReadBase = new QPushButton(this);
    pBtnCaliStart = new QPushButton(this);
    pBtnCaliStop = new QPushButton(this);


  #ifdef Q_OS_LINUX
    pBtnLU->setStyleSheet("QPushButton{border:none;}\
                          QPushButton:focus{background-color:rgb(85,170,255);}");

    pBtnLD->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnNU->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnND->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnSU->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnSD->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnCaliSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnCaliReadBase->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnCaliStart->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnCaliStop->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");

#else
    pBtnLU->setStyleSheet("QPushButton{border:none;}\
                          QPushButton:focus{background-color:rgb(255,170,85);}");

    pBtnLD->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnNU->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnND->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnSU->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnSD->setStyleSheet("QPushButton{border:none;}\
                           QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnCaliSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnCaliReadBase->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnCaliStart->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnCaliStop->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");

#endif


    pBtnCaliSave->setText(tr("Save"));
    pBtnCaliSave->setFixedHeight(40);
    pBtnCaliReadBase->setText(tr("Read Basedata"));
    pBtnCaliReadBase->setFixedHeight(40);
    pBtnCaliStart->setText(tr("Start"));
    pBtnCaliStop->setText(tr("Stop"));

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnCaliReadBase);
    pPbtnHBox->addSpacing(20);
    pPbtnHBox->addWidget(pBtnCaliStart);
    pPbtnHBox->addWidget(pBtnCaliStop);
    pPbtnHBox->addWidget(pBtnCaliSave);
    pPbtnHBox->addStretch();

    VLay4->setSpacing(0);

    VLay4->addSpacing(50);

    VLay4->addLayout(objectHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(channelHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(typeHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(initialHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(sourceHLay);
    VLay4->addSpacing(40);
    VLay4->addLayout(pInfoHBox);
    VLay4->addStretch();
    VLay4->addLayout(BtnsAllHbox);
    VLay4->addSpacing(20);
    VLay4->addLayout(pPbtnHBox);


    connect(pBtnLU,SIGNAL(clicked()),this,SLOT(on_pBtnLU_clicked()));
    connect(pBtnLD,SIGNAL(clicked()),this,SLOT(on_pBtnLD_clicked()));
    connect(pBtnNU,SIGNAL(clicked()),this,SLOT(on_pBtnNU_clicked()));
    connect(pBtnND,SIGNAL(clicked()),this,SLOT(on_pBtnND_clicked()));
    connect(pBtnSU,SIGNAL(clicked()),this,SLOT(on_pBtnSU_clicked()));
    connect(pBtnSD,SIGNAL(clicked()),this,SLOT(on_pBtnSD_clicked()));

    connect(pComCaliObject,SIGNAL(currentIndexChanged(int)),this,SLOT(on_comboBoxObject_currentIndexChanged(int)));
    connect(pComCaliChannel,SIGNAL(currentIndexChanged(int)),this,SLOT(on_comboBoxChannel_currentIndexChanged(int)));
    connect(pComCaliType,SIGNAL(currentIndexChanged(int)),this,SLOT(on_comboBoxType_currentIndexChanged(int)));

    connect(pBtnCaliSave ,SIGNAL(clicked()),this,SLOT(on_pBtnCaliSave_clicked()));
    connect(pBtnCaliReadBase ,SIGNAL(clicked()),this,SLOT(on_pBtnCaliReadBase_clicked()));
    connect(pBtnCaliStart ,SIGNAL(clicked()),this,SLOT(on_pBtnCaliRefresh_clicked()));
    connect(pBtnCaliStop ,SIGNAL(clicked()),this,SLOT(on_pBtnCaliStop_clicked()));

    pBtnCaliStart->setVisible(false);
    pBtnCaliStop->setVisible(false);
    pBtnCaliSave->setEnabled(false);
    pBtnLU->setEnabled(false);
    pBtnLD->setEnabled(false);
    pBtnNU->setEnabled(false);
    pBtnND->setEnabled(false);
    pBtnSU->setEnabled(false);
    pBtnSD->setEnabled(false);
    pComCaliObject->setEnabled(false);
    pComCaliChannel->setEnabled(false);
    pComCaliType->setEnabled(false);
    pSpinInitValue->setEnabled(false);
    pSpinSourceValue->setEnabled(false);
    pBtnCaliReadBase->setEnabled(false);


    if(iColorStyle==2)
    {
       objectLabel->setPalette(paWhite);
       channelLabel->setPalette(paWhite);
       typeLabel->setPalette(paWhite);
       initvalueLabel ->setPalette(paWhite);
       resoultLabel->setPalette(paWhite);
       BtnLHLable ->setPalette(paWhite);
       BtnNHLable->setPalette(paWhite);
       BtnSHLable->setPalette(paWhite);
       labelNote2->setPalette(paWhite);
    }


#if defined(Q_OS_WIN)
    pBtnCaliSave->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
    pBtnCaliReadBase->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
    pComCaliObject->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
    pComCaliChannel->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
    pComCaliType->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pSpinSourceValue->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
    pSpinInitValue->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
    resoultLabel->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
#endif



}
/*********************************************************************************************
*函数名 : setupCalibrationWidget
*函数功能描述 : 初始化Calibration 数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::setupCalibrationDataWidget()
{


    wCaliFrameCount = 0;

    QTimer::singleShot(100, this, SLOT(on_pBtnCaliReadBase_clicked()));

    pCaliTimer = new QTimer(this);
    connect(pCaliTimer, SIGNAL(timeout()), this, SLOT(timeOutDone()));

    pBtnCaliStart->setDisabled(true);
    pTimerGetDataFromMpu=new QTimer(this);
    connect(pTimerGetDataFromMpu,SIGNAL(timeout()),this,SLOT(GetDataFromMpuTimerSlot()));
    pTimerGetDataFromMpu->start(5000);



}
/*********************************************************************************************
*函数名 : GetDataFromMpuTimerSlot
*函数功能描述 : 获取数据定时器的槽函数，如果Channel Range页面无数据，则刷新
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::GetDataFromMpuTimerSlot()
{

    if(""==m_Modelconfig->item(0,2)->text())
        initThis();
    else
        pTimerGetDataFromMpu->stop();



}
/*********************************************************************************************
*函数名 : initThis
*函数功能描述 : 刷新Chaneel Range和Calibration页面的数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::initThis()
{

    qDebug()<<"initThis";
    QTimer::singleShot(100,this,SLOT(on_pBtnCFGRefresh_clicked()));
    QTimer::singleShot(100, this, SLOT(on_pBtnCaliReadBase_clicked()));


}
/*********************************************************************************************
*函数名 : on_pBtnLU_clicked
*函数功能描述 : 槽函数，Calibration页面最左侧上按钮，功能数据+100
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnLU_clicked()
{

    WORD wValue = pSpinInitValue->value();
    wValue += 100;
    pSpinInitValue->setValue(wValue);
    timeOutDone();

}
/*********************************************************************************************
*函数名 : on_pBtnLD_clicked
*函数功能描述 : 槽函数，Calibration页面最左侧下按钮，功能数据-100
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnLD_clicked()
{

    WORD wValue = pSpinInitValue->value();
    wValue -= 100;
    pSpinInitValue->setValue(wValue);
    timeOutDone();

}
/*********************************************************************************************
*函数名 : on_pBtnNU_clicked
*函数功能描述 : 槽函数，Calibration页面最中间上按钮，功能数据+100
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnNU_clicked()
{

    WORD wValue = pSpinInitValue->value();
    wValue += 10;
    pSpinInitValue->setValue(wValue);
    timeOutDone();

}
/*********************************************************************************************
*函数名 : on_pBtnND_clicked
*函数功能描述 : 槽函数，Calibration页面最中间下按钮，功能数据-100
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnND_clicked()
{

    WORD wValue = pSpinInitValue->value();
    wValue -= 10;
    pSpinInitValue->setValue(wValue);
    timeOutDone();

}
/*********************************************************************************************
*函数名 : on_pBtnND_clicked
*函数功能描述 : 槽函数，Calibration页面最右侧上按钮，功能数据+100
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnSU_clicked()
{

    WORD wValue = pSpinInitValue->value();
    wValue += 1;
    pSpinInitValue->setValue(wValue);
    timeOutDone();

}
/*********************************************************************************************
*函数名 : on_pBtnSD_clicked
*函数功能描述 : 槽函数，Calibration页面最右侧下按钮，功能数据-100
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnSD_clicked()
{

    WORD wValue = pSpinInitValue->value();
    wValue -= 1;
    pSpinInitValue->setValue(wValue);
    timeOutDone();

}
/*********************************************************************************************
*函数名 : on_pBtnCFGRefresh_clicked
*函数功能描述 : 槽函数，Channel Range获取数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnCFGRefresh_clicked()
{

    if (isConnectedToService ==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETOUTCHNNELPARAM;

        emit sendOutMessage(message);
    }


}
/*********************************************************************************************
*函数名 : on_pBtnCFGSave_clicked
*函数功能描述 : 槽函数，Channel Range “save”按钮，保存数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnCFGSave_clicked()
{


    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETOUTCHNNELPARAM;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wCfgRowCount);
    message.data[3] = HIBYTE(wCfgRowCount);

    WORD wCtrlWord;
    WORD wInChannel;
    WORD wValue;
    int index;
    QByteArray log;
    for (int i = 0; i < wCfgRowCount; i++)
    {
        QString tempStr;

        tempStr = m_Modelconfig->item(i,1)->text();
        wInChannel = strList_AO_ChannelRange_AIMap.indexOf(tempStr);

        if(tempStr == tr("NULL") || tempStr == NULL)
        {
            wInChannel = 0xffff;
        }
        else
        {
            wInChannel--;
        }

        index = strList_AO_ChannelRange_Polarity.indexOf(m_Modelconfig->item(i,2)->text());
        wCtrlWord = ((WORD)index << 4);

        tempStr = m_Modelconfig->item(i,3)->text();
        if(" 0 ~ 5 V" == tempStr)
            index = 0;
        else if(" 0 ~10 V" == tempStr)
            index = 1;
        else if("-5 ~ 5 V" == tempStr)
            index = 2;
        else if("-10~10 V" == tempStr)
            index = 3;
        else if(" 4 ~20mA" == tempStr)
            index = 4;
        else if(" 0 ~20mA" == tempStr)
            index = 5;
        else if(" 0 ~24mA" == tempStr)
            index = 6;

        else
            index = 0;
        wCtrlWord |= ((WORD)index );


        message.data[4 + i*6] = LOBYTE(wCtrlWord);
        message.data[5 + i*6] = HIBYTE(wCtrlWord);


        message.data[6 + i*6] = LOBYTE(wInChannel);
        message.data[7 + i*6] = HIBYTE(wInChannel);

        if(NULL ==  m_Modelconfig->item(i,4)->text())
        {
            QString strInfo = (m_Modelconfig->item(i,0)->text() +  tr("value limits :")
                    + m_Modelconfig->item(i,5)->text() );
            QMessageBox message(QMessageBox::Warning, "Warning", strInfo , QMessageBox::Close, NULL);
            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
            if(message.exec() == QMessageBox::Close)
            {
                    return;
            }
        }
        wValue = m_Modelconfig->item(i,4)->text().toUShort();
        message.data[8 + i*6] = LOBYTE(wValue);
        message.data[9 + i*6] = HIBYTE(wValue);


        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_STRLIST_AO_CHANNELRANGE_POLARITY,strList_AO_ChannelRange_Polarity.indexOf(m_Modelconfig->item(i,2)->text()),0,(m_Modelconfig->item(i,0)->text()+" "+m_Modelconfig->item(i,1)->text()+"   "+"   "+m_Modelconfig->item(i,3)->text()+"   "+m_Modelconfig->item(i,4)->text()).toUtf8(),0));

    }


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+38,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendOutMessage(message);

}
/*********************************************************************************************
*函数名 : UpdateInitAndSourceValue
*函数功能描述 : Calibration页面，刷新三个下拉框的数据，同时刷新两个输入框数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::UpdateInitAndSourceValue()
{

    int channel = pComCaliChannel->currentIndex();
    int type = pComCaliObject->currentIndex();
    int object = pComCaliType->currentIndex();

    WORD wInitValue = g_wCaliInitValue[(channel * SCHANNELOBJECT_NUM * 3) + type * SCHANNELOBJECT_NUM + object];
    WORD wSourceValue = g_wCaliInitValue[(channel * SCHANNELOBJECT_NUM * 3) + 2 * SCHANNELOBJECT_NUM + object];

    pSpinInitValue->setValue(wInitValue);
    pSpinSourceValue->setValue(wSourceValue);


}
/*********************************************************************************************
*函数名 : timeOutDone
*函数功能描述 : Calibration页面，获取数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::timeOutDone()
{

    WORD wInitValue;
    TRXMessage message;
    message.type = 0;
    message.id = ID_CALIBRCHNNELAUTO;
    BYTE typedata;
    BYTE type = (BYTE)(pComCaliObject->currentIndex());
    BYTE channel = (BYTE)(pComCaliChannel->currentIndex());
    BYTE object = (BYTE)(pComCaliType->currentIndex());

    if (type == 1)		//满值
    {
        typedata = 120 + object;
    }
    else						//零漂
    {
        typedata = 100 + object;
    }

    message.data[0] = typedata;
    message.data[1] = channel;

    wInitValue = pSpinInitValue->value();
    message.data[2] = LOBYTE(wInitValue);
    message.data[3] = HIBYTE(wInitValue);

    emit sendOutMessage(message);

}
/*********************************************************************************************
*函数名 : on_comboBoxChannel_currentIndexChanged
*函数功能描述 : Calibration页面，刷新数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_comboBoxChannel_currentIndexChanged(int index)
{

    (void)index;
    UpdateInitAndSourceValue();

}
/*********************************************************************************************
*函数名 : on_comboBoxObject_currentIndexChanged
*函数功能描述 : Calibration页面，Calibration Object下拉框为Max时，Measured Value显示，否则隐藏
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_comboBoxObject_currentIndexChanged(int index)
{

    if(index == 0)
    {
        pSpinSourceValue->hide();
        resoultLabel->hide();
    }
    else
    {
        pSpinSourceValue->show();
        resoultLabel->show();
    }

    UpdateInitAndSourceValue();

}
/*********************************************************************************************
*函数名 : on_comboBoxType_currentIndexChanged
*函数功能描述 : Calibration页面，刷新数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_comboBoxType_currentIndexChanged(int index)
{

    (void)index;
    UpdateInitAndSourceValue();

}
/*********************************************************************************************
*函数名 : on_pBtnCaliStop_clicked
*函数功能描述 : Calibration页面，停止按钮的槽函数
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnCaliStop_clicked()
{

    if(isConnectedToService==true)
    {
      pBtnCaliStart->setEnabled(true);
      pBtnCaliStop->setDisabled(true);

      labelNote2->setText(tr("Stoped calibrate."));
    }

}
/*********************************************************************************************
*函数名 : on_pBtnCaliReadBase_clicked
*函数功能描述 : Calibration页面，Read Basedata按钮，获取Calibration页面的数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnCaliReadBase_clicked()
{

    if(!bReadyAO)
        return;

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCHNNELAUTO;
    emit sendOutMessage(message);

    labelNote2->setText(tr("reading..."));

}
/*********************************************************************************************
*函数名 : on_pBtnCaliRefresh_clicked
*函数功能描述 : 暂停
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnCaliRefresh_clicked()
{

    pBtnCaliStop->setEnabled(true);
    pBtnCaliStart->setDisabled(true);
    labelNote2->setText(tr("Start calibrating..."));


}
/*********************************************************************************************
*函数名 : on_pBtnCaliSave_clicked
*函数功能描述 : 保存Calibration页面的数据
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_pBtnCaliSave_clicked()
{

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    WORD wInitValue;
    WORD wSourceValue;
    TRXMessage message;
    message.type = 0;
    message.id = ID_SETCHNNELAUTO;

    BYTE datatype;

    BYTE type = (BYTE)(pComCaliObject->currentIndex());
    BYTE channel = (BYTE)(pComCaliChannel->currentIndex());
    BYTE object = (BYTE)(pComCaliType->currentIndex());

    QByteArray log;
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+32+type,0,"",0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+40+channel,0,"",0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+0,0,pComCaliType->currentText().toUtf8(),0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+0,0,QString::number(pSpinInitValue->value()).toUtf8(),0));

    if (type == 1)		//满值
    {
        message.data[0] = 2;
        datatype = 120 + object;
    }
    else						//零漂
    {
        message.data[0] = 1;
        datatype = 100 + object;
    }

    message.data[1] = datatype;
    message.data[2] = channel;

    wInitValue = pSpinInitValue->value();
    message.data[3] = LOBYTE(wInitValue);
    message.data[4] = HIBYTE(wInitValue);

    if (type == 1)		//满值
    {
        datatype = 140 + object;
        message.data[5] = datatype;
        message.data[6] = channel;
        wSourceValue = pSpinSourceValue->value();
        message.data[7] = LOBYTE(wSourceValue);
        message.data[8] = HIBYTE(wSourceValue);
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+0,0,QString::number(pSpinSourceValue->value()).toUtf8(),0));
    }
    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+39,0,"",0));
    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendOutMessage(message);
    labelNote2->setText(tr("Saving..."));

}
/*********************************************************************************************
*函数名 : receiveOutMessage
*函数功能描述 : AO页面的帧处理函数
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::receiveOutMessage(TRXMessage message)
{

    if (message.id == ID_GETOUTCHNNELPARAM)
    {
         QByteArray data = message.data;
         WORD wStart = MAKEWORD(data[13],data[14]);
         WORD wCount = MAKEWORD(data[15],data[16]);

         if ((0x20 == (data[10]&0x20))|| (wStart + wCount > wCfgRowCount))
         {
              return;
         }
         WORD wCtrlWord;
         WORD wInChannel;
         WORD wValue;
         WORD wPolarity;
         WORD wAOType;
         QModelIndex s;
         for (int i = 0; i < wCfgRowCount; i++)
         {
             wCtrlWord = MAKEWORD(data[17 + i*6],data[18 + i*6]);
             wInChannel = MAKEWORD(data[19 + i*6],data[20 + i*6]);
             wValue = MAKEWORD(data[21 + i*6],data[22 + i*6]);
             wAOType = wCtrlWord & 0x0F;
             wPolarity  = (wCtrlWord>>4) & 0x0F;

             if (wInChannel >= wCfgInChannelCount)     //可以关联无通道 就是不关联任何输入通道
             {
                 wInChannel = 0;
             }
             else
             {
                 wInChannel++;
             }

             s = m_Modelconfig->index(i,1,QModelIndex());
             m_Modelconfig->setData(s,strList_AO_ChannelRange_AIMap.at(wInChannel));



             s = m_Modelconfig->index(i,2,QModelIndex());
             m_Modelconfig->setData(s,strList_AO_ChannelRange_Polarity.at(wPolarity));
             s = m_Modelconfig->index(i,3,QModelIndex());
             if((WORD)0 == wAOType)
                m_Modelconfig->setData(s," 0 ~ 5 V" );
             else if((WORD)1 == wAOType)
                m_Modelconfig->setData(s," 0 ~10 V" );
             else if((WORD)2 == wAOType)
                m_Modelconfig->setData(s,"-5 ~ 5 V" );
             else if((WORD)3 == wAOType)
                m_Modelconfig->setData(s,"-10~10 V" );
             else if((WORD)4 == wAOType)
                m_Modelconfig->setData(s," 4 ~20mA" );
             else if((WORD)5 == wAOType)
                m_Modelconfig->setData(s," 0 ~20mA" );
             else if((WORD)6 == wAOType)
                m_Modelconfig->setData(s," 0 ~24mA" );
             else
                m_Modelconfig->setData(s,"" );

             s = m_Modelconfig->index(i,4,QModelIndex());
             m_Modelconfig->setData(s,QString::number(wValue) );

        }
    }
    else if (message.id == ID_SETOUTCHNNELPARAM)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13],data[14]);
        WORD wCount = MAKEWORD(data[15],data[16]);

        if (0x20 == (data[10]&0x20))
        {
            NoteBox(tr(""),tr("Save failed."),this,QMessageBox::Information);
            return;
        }
        if (wStart + wCount == wCfgRowCount)
        {
            WORD wCtrlWord;
            WORD wInChannel;
            WORD wValue;
            WORD wAOType;
            WORD wPolarity;
            QModelIndex s;
            for (int i = 0; i < wCfgRowCount; i++)
            {
                wCtrlWord = MAKEWORD(data[17 + i*6],data[18 + i*6]);
                wInChannel = MAKEWORD(data[19 + i*6],data[20 + i*6]);
                wValue = MAKEWORD(data[21 + i*6],data[22 + i*6]);
                wAOType = wCtrlWord & 0x0F;
                wPolarity  = (wCtrlWord>>4) & 0x0F;


                if (wInChannel >= wCfgInChannelCount)     //可以关联无通道 就是不关联任何输入通道
                {
                    wInChannel = 0;
                }
                else
                {
                    wInChannel++;
                }
                s = m_Modelconfig->index(i,1,QModelIndex());
                m_Modelconfig->setData(s,strList_AO_ChannelRange_AIMap.at(wInChannel));

                s = m_Modelconfig->index(i,2,QModelIndex());

                m_Modelconfig->setData(s,strList_AO_ChannelRange_Polarity.at(wPolarity));

                s = m_Modelconfig->index(i,3,QModelIndex());
                if((WORD)0 == wAOType)
                   m_Modelconfig->setData(s," 0 ~ 5 V" );
                else if((WORD)1 == wAOType)
                   m_Modelconfig->setData(s," 0 ~10 V" );
                else if((WORD)2 == wAOType)
                   m_Modelconfig->setData(s,"-5 ~ 5 V" );
                else if((WORD)3 == wAOType)
                   m_Modelconfig->setData(s,"-10~10 V" );
                else if((WORD)4 == wAOType)
                   m_Modelconfig->setData(s," 4 ~20mA" );
                else if((WORD)5 == wAOType)
                   m_Modelconfig->setData(s," 0 ~20mA" );
                else if((WORD)6 == wAOType)
                   m_Modelconfig->setData(s," 0 ~24mA" );
                else
                   m_Modelconfig->setData(s,"" );

                s = m_Modelconfig->index(i,4,QModelIndex());
                m_Modelconfig->setData(s,QString::number(wValue) );
           }

           NoteBox(tr(""),tr("Save successfully."),this,QMessageBox::Information);
        }
        else
        {
            NoteBox(tr(""),tr("Save failed."),this,QMessageBox::Information);
        }

    }
    else if (message.id == ID_GETCHNNELAUTO)
    {
         QByteArray data = message.data;
         WORD wCount = data[13];

         if ((0x20 == (data[10]&0x20)))
         {
              labelNote2->setText(tr("Read failed."));
              return;
         }

         BYTE type;
         BYTE channel;
         WORD wValue;
         int index;
         for (int i = 0; i < wCount; i++)
         {
             type = data[14 + i*4];
             channel = data[15 + i*4];
             wValue = MAKEWORD(data[16 + i*4], data[17 + i*4]);


             if (channel == 0)		//通道 AO 1
             {
                 index = 0;
             }
             else		        //通道 AO 2
             {
                 index = SCHANNELOBJECT_NUM * 3;
             }

             if (type < 107 && type >= 100)		//零漂
             {
                 index += (type - 100);
                 g_wCaliInitValue[index] = wValue;
             }
             else if (type < 127 && type >= 120)				//满值
             {
                 index += ((type - 120) + SCHANNELOBJECT_NUM);
                 g_wCaliInitValue[index] = wValue;
             }
             else														//源值
             {
                 index += ((type - 140) +SCHANNELOBJECT_NUM *2);
                 g_wCaliInitValue[index] = wValue;
             }
         }

         UpdateInitAndSourceValue();
         if(bReadyAO)
         {
           pBtnCaliSave->setEnabled(true);
           pBtnLU->setEnabled(true);
           pBtnLD->setEnabled(true);
           pBtnNU->setEnabled(true);
           pBtnND->setEnabled(true);
           pBtnSU->setEnabled(true);
           pBtnSD->setEnabled(true);
           pComCaliObject->setEnabled(true);
           pComCaliChannel->setEnabled(true);
           pComCaliType->setEnabled(true);
           pSpinInitValue->setEnabled(true);
           pSpinSourceValue->setEnabled(true);
           pBtnCaliReadBase->setEnabled(true);
         }
         labelNote2->setText(tr("Read successfully"));
    }
    else if (message.id == ID_SETCHNNELAUTO)
    {
         QByteArray data = message.data;

         if ((0x20 == (data[10]&0x20)))
         {
              labelNote2->setText(tr("Save failed."));
              return;
         }
         labelNote2->setText(tr("Save successfully."));
    }

}
/*********************************************************************************************
*函数名 : eventFilter
*函数功能描述 : Channel Range页面Tab按键的重定义函数。当按tab时，焦点按照表格--save按钮--tab栏的顺序切换，而不是表格内部切换
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
bool KeyviaAnalogOutput2Widget::eventFilter(QObject *obj, QEvent *event)
{

    if(!bFinishLoadWidget)
       return QWidget::eventFilter(obj,event);

    if(
            obj == configTable)
    {
        if(event->type() == QEvent::FocusIn)
        {
            bFocusInTable=true;
        }

        if(event->type() == QEvent::KeyRelease)
        {

            QKeyEvent *key_event = static_cast<QKeyEvent*>(event);
            if(key_event->key() == Qt::Key_Tab)
            {
                if(configTable->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_Modelconfig->index(0,1,QModelIndex());
                        configTable->setCurrentIndex(s);
                        configTable->selectRow(configTable->currentIndex().row());
                        return true;
                    }else
                    {
                        bFocusInTable=false;
                        configTable->clearSelection();
                        pBtnCfgSave->setFocus();
                        return true;
                    }
                    return true;
                }


            }
        }

    }


    return QWidget::eventFilter(obj,event);

}
/*********************************************************************************************
*函数名 : on_EnterKeyPressed
*函数功能描述 : Channel Range页面回车键重定义，当焦点在表格内，回车时编辑该表格
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogOutput2Widget::on_EnterKeyPressed()
{



        if(bFinishLoadWidget)
        {
            if(configTable->hasFocus())
                emit configTable->edit(
                        configTable->selectionModel()->currentIndex());
        }




}
/*********************************************************************************************
*函数名 : keyReleaseEvent
*函数功能描述 : Channel Range页面回车键重定义，当焦点在表格内，回车时编辑该表格
*函数参数 :
*函数返回值 : void
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

void  KeyviaAnalogOutput2Widget::keyReleaseEvent(QKeyEvent *event)
{


     switch (event->key())
     {
     case Qt::Key_ChannelUp:
     case Qt::Key_ChannelDown:
         break;
     case Qt::Key_Tab://数字键盘的Tab键
         break;
     case Qt::Key_Return://数字键盘的Enter键
     case Qt::Key_Enter://Enter键

         if(bFinishLoadWidget)
         {

             if(configTable->hasFocus())
                 emit configTable->clicked(
                         configTable->selectionModel()->currentIndex());
         }

        break;
     case Qt::Key_Left:
        break;
     case Qt::Key_Right:
        break;
     case Qt::Key_Up:
        break;
     case Qt::Key_Down:
        break;
     case Qt::Key_Stop:
        break;
     case Qt::Key_Open:
         break;

         default:
         break;
     }
     QWidget::keyReleaseEvent(event);

}
