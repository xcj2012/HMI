/*************************************************************************
*
*   文件名称：
*			KeyviaAnalogInput2Widget.cpp
*
*   软件模块：
*
*
*	描述:AI页面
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

#include "keyviaanaloginput2widget.h"
KeyviaItemComboboxPositive_Nagative::KeyviaItemComboboxPositive_Nagative(QObject *parent )
    :QItemDelegate(parent)
{
//    sLastFunction=QString(__FILE__)+",LINE"+QString(__LINE__)+",FUNC"+__FUNCTION__;


}
/*********************************************************************************************
*函数名 : KeyviaItemComboboxPositive_Nagative
*函数功能描述 : 创建KeyviaItemComboboxPositive_Nagative控件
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
QWidget * KeyviaItemComboboxPositive_Nagative::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{

    (void)option;
    (void)index;
    QComboBox *editor = new QComboBox(parent);
    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    editor->addItem(icon,strList_AI_AIRange_Polarity.at(0));
    editor->addItem(icon,strList_AI_AIRange_Polarity.at(1));

    return editor;
}
/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 根据上级表格内容设定Combobox序号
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
void  KeyviaItemComboboxPositive_Nagative::setEditorData(QWidget *editor, const QModelIndex &index) const
{

    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);
    int i = box->findText(str);
    box->setCurrentIndex(i);
}
/*********************************************************************************************
*函数名 : setModelData
*函数功能描述 : 根据combobox内容设定上级表格内容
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
void  KeyviaItemComboboxPositive_Nagative::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{


    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();
    model->setData(index,str);


}
/*********************************************************************************************
*函数名 : updateEditorGeometry
*函数功能描述 : 更新控件的显示范围（参数option.rect）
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
void  KeyviaItemComboboxPositive_Nagative::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    (void)index;
    editor->setGeometry(option.rect);
}
/*********************************************************************************************
*函数名 : KeyviaItemComboboxAIType
*函数功能描述 : 构建KeyviaItemComboboxAIType代理控件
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
KeyviaItemComboboxAIType::KeyviaItemComboboxAIType(QObject *parent )
    :QItemDelegate(parent)
{

}
/*********************************************************************************************
*函数名 : KeyviaItemComboboxAIType
*函数功能描述 : 创建编辑器
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
QWidget * KeyviaItemComboboxAIType::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{


    (void)option;
    (void)index;

    QComboBox *editor = new QComboBox(parent);
    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);


    int row=index.row();

    if(row<6)
    {
        editor->addItem(icon,strList_AI_AIRange_Type.at(0));//AI TYPE存放在strList_AI_AIRange_Type这个数组里面
        editor->addItem(icon,strList_AI_AIRange_Type.at(1));
        editor->addItem(icon,strList_AI_AIRange_Type.at(4));
        editor->addItem(icon,strList_AI_AIRange_Type.at(5));
    }
    else
    {
        editor->addItem(icon,strList_AI_AIRange_Type.at(2));
        editor->addItem(icon,strList_AI_AIRange_Type.at(6));
    }



    return editor;
}
/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 设置编辑器数据（上层传入）
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxAIType::setEditorData(QWidget *editor, const QModelIndex &index) const
{


    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);

    int i = box->findText(str);
    box->setCurrentIndex(i);


}
/*********************************************************************************************
*函数名 : setModelData
*函数功能描述 : 完成编辑，并向上层传递数据
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxAIType::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();

    model->setData(index,str);


}
/*********************************************************************************************
*函数名 : updateEditorGeometry
*函数功能描述 : 更新控件的位置
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxAIType::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{

    (void)index;
    editor->setGeometry(option.rect);


}

/*********************************************************************************************
*函数名 : KeyviaItemSpinBoxForAIRangerValue
*函数功能描述 : 构建KeyviaItemSpinBoxForAIRangerValue控件，并且设置控件可变己范围
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

KeyviaItemSpinBoxForAIRangerValue::KeyviaItemSpinBoxForAIRangerValue(QObject *parent )
    :QItemDelegate(parent)
{

    iMaxValue = 65535;
    iMinValue = 0;

}
/*********************************************************************************************
*函数名 : setMaxValue
*函数功能描述 : 更新最大值
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForAIRangerValue::setMaxValue(int iMax)
{

    iMaxValue = iMax;

}
/*********************************************************************************************
*函数名 : setMinValue
*函数功能描述 : 更新最小值
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForAIRangerValue::setMinValue(int iMin)
{

    iMinValue = iMin;

}
/*********************************************************************************************
*函数名 : setRangeValue
*函数功能描述 : 更新最大最小值
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForAIRangerValue::setRangeValue(int iMin,int iMax)
{

    iMinValue = iMin;
    iMaxValue = iMax;

}
/*********************************************************************************************
*函数名 : createEditor
*函数功能描述 : 创建编辑器
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
QWidget * KeyviaItemSpinBoxForAIRangerValue::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{


    (void)option;

    int row = index.row();
    if(row < 0)
        row = 0;
    KeyviaLineEdit *editor2=new KeyviaLineEdit(parent);
    editor2->installEventFilter((MainWindow *)pKeyviaMainWindow);

    return editor2;
}

/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 设置编辑器数据（上层传入）
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/


void  KeyviaItemSpinBoxForAIRangerValue::setEditorData(QWidget *editor, const QModelIndex &index) const
{

    QString  text = index.model()->data(index,Qt::EditRole).toString();

    KeyviaLineEdit *editor2=static_cast<KeyviaLineEdit*>(editor);
    editor2->setText(text);


}
/*********************************************************************************************
*函数名 : setModelData
*函数功能描述 : 完成编辑并向上层传递数据
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForAIRangerValue::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{


    int row = index.row();
     if(row < 0)
         row = 0;

     KeyviaLineEdit *editor2=static_cast<KeyviaLineEdit*>(editor);
     QString text=editor2->text();


    int iMaxValuetemp = (int)(moduleobject->inChannelList.at(row).wRangeMax);
    int iMinValuetemp= (int)(moduleobject->inChannelList.at(row).wRangeMin);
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
*函数功能描述 : 更新控件位置
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemSpinBoxForAIRangerValue::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{

    (void)index;
    editor->setGeometry(option.rect);

}
/*********************************************************************************************
*函数名 : KeyviaItemManualCalibrationValue
*函数功能描述 : 构建控件并且初始化最大最小值
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaItemManualCalibrationValue::KeyviaItemManualCalibrationValue(QObject *parent )
    :QItemDelegate(parent)
{

    iMaxValue = 32767;
    iMinValue = -32768;

}
/*********************************************************************************************
*函数名 : setMaxValue
*函数功能描述 : 设置最大值
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemManualCalibrationValue::setMaxValue(int iMax)
{

    iMaxValue = iMax;

}
/*********************************************************************************************
*函数名 : setMinValue
*函数功能描述 : 设置最小值
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemManualCalibrationValue::setMinValue(int iMin)
{

    iMinValue = iMin;

}
/*********************************************************************************************
*函数名 : setRangeValue
*函数功能描述 : 设置最大最小值
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemManualCalibrationValue::setRangeValue(int iMin,int iMax)
{

    iMinValue = iMin;
    iMaxValue = iMax;

}
/*********************************************************************************************
*函数名 : createEditor
*函数功能描述 : 创建编辑器
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
QWidget * KeyviaItemManualCalibrationValue::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{


    (void)option;

    int row = index.row();
    if(row < 0)
        row = 0;

    KeyviaLineEdit *editor2=new KeyviaLineEdit(parent);
    editor2->installEventFilter((MainWindow *)pKeyviaMainWindow);//焦点进入时调用软键盘
    pNumWidget->showPlusMinus();

    return editor2;
}
/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 设置编辑器数据
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

void  KeyviaItemManualCalibrationValue::setEditorData(QWidget *editor, const QModelIndex &index) const
{

    QString  text = index.model()->data(index,Qt::EditRole).toString();

    KeyviaLineEdit *editor2=static_cast<KeyviaLineEdit*>(editor);
    editor2->setText(text);


}
/*********************************************************************************************
*函数名 : setModelData
*函数功能描述 : 关闭控件并且传递数据
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemManualCalibrationValue::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{


    int row = index.row();
     if(row < 0)
         row = 0;

     KeyviaLineEdit *editor2=static_cast<KeyviaLineEdit*>(editor);
     QString text=editor2->text();


    int iMaxValuetemp = 32767;
    int iMinValuetemp= -32768;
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
*函数功能描述 : 更新控件位置和大小
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

void  KeyviaItemManualCalibrationValue::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{

    (void)index;
    editor->setGeometry(option.rect);

}
/*********************************************************************************************
*函数名 : KeyviaItemComboboxAIMapAI
*函数功能描述 : 构建KeyviaItemComboboxAIMapAI
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
KeyviaItemComboboxAIMapAI::KeyviaItemComboboxAIMapAI(QObject *parent )
    :QItemDelegate(parent)
{



}
/*********************************************************************************************
*函数名 : createEditor
*函数功能描述 : 创建编辑器
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
QWidget * KeyviaItemComboboxAIMapAI::createEditor(QWidget * parent,const QStyleOptionViewItem &option,
                                                 const QModelIndex &index) const
{


    (void)option;
    (void)index;

    QComboBox *editor = new QComboBox(parent);


    editor->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                               "QScrollBar:vertical {"
                               "margin: 0px 0px 0px 0px;"
                               "width: 40px;"
                               "}");


    editor->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);


    if(!bAnalysisDispFile)
    {
        NoteBox(tr("Warning"), tr("Disp File is Not ready"));
        return editor;
    }
    for(int i=0;i<strList_AI_AIMap_AI.length();i++)
    {
       editor->addItem(icon,strList_AI_AIMap_AI.at(i));
    }


    return editor;
}
/*********************************************************************************************
*函数名 : setEditorData
*函数功能描述 : 设置编辑器数据
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxAIMapAI::setEditorData(QWidget *editor, const QModelIndex &index) const
{


    QString  str = index.model()->data(index).toString();
    QComboBox* box = static_cast<QComboBox*>(editor);

    int i = box->findText(str);
    box->setCurrentIndex(i);


}
/*********************************************************************************************
*函数名 : setModelData
*函数功能描述 : 关闭编辑器并且向上层传递数据
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxAIMapAI::setModelData(QWidget *editor,QAbstractItemModel *model , const QModelIndex &index) const
{

    QComboBox* box = static_cast<QComboBox*>(editor);
    QString str = box->currentText();

    model->setData(index,str);


}
/*********************************************************************************************
*函数名 : updateEditorGeometry
*函数功能描述 : 更新控件位置大小
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaItemComboboxAIMapAI::updateEditorGeometry(QWidget * editor ,const QStyleOptionViewItem &option, const QModelIndex &index) const
{

    (void)index;
    editor->setGeometry(option.rect);


}

/*********************************************************************************************
*函数名 : KeyviaAnalogInput2Widget
*函数功能描述 : 创建AI页面
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

KeyviaAnalogInput2Widget::KeyviaAnalogInput2Widget(QWidget *parent) :
    QWidget(parent)
{

    bFinishLoadWidget = false;
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=false;
    bFocusInTable=false;
    this->setObjectName("Analog Input");
    setupWidget();

}
/*********************************************************************************************
*函数名 : setupWidget
*函数功能描述 : 原始内容为构建页面，因为卡顿所以变为分几步构建页面，这个函数是遗留的函数
*函数参数 :
*函数返回值 :
*作者 :
*函数创建日期 :
*函数修改日期 :
*修改人 ：
*修改原因 :
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaAnalogInput2Widget::setupWidget()
{

    setupWidgetStep1();


}
/*********************************************************************************************
*函数名 : setupWidgetStep1
*函数功能描述 : 初始化TabWidget并添加各子页面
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
void  KeyviaAnalogInput2Widget::setupWidgetStep1()
{

    QVBoxLayout *inputLayout = new QVBoxLayout();
    setLayout(inputLayout);
    setContentsMargins(0,0,0,0);
    inputLayout->setContentsMargins(0,0,0,0);



    inputTabWidget = new QTabWidget(this);
    inputLayout->addWidget(inputTabWidget);


    AIRangeWidget = new QWidget(this);
    inputTabWidget->addTab(AIRangeWidget,tr("AI Range"));

    AIMapWidget = new QWidget(this);
    inputTabWidget->addTab(AIMapWidget,tr("AI Map"));

    manualCalobrationWidget = new QWidget(this);
    inputTabWidget->addTab(manualCalobrationWidget,tr("Manual Calibration"));

    autoCalobrationWidget = new QWidget(this);
    inputTabWidget->addTab(autoCalobrationWidget,tr("Auto Calibration"));


    setupAIAIRangeWidget();
    QTimer::singleShot(100,this,SLOT(setupAIAIRangeDataWidget()));
#ifdef Q_OS_LINUX
    inputTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                   QTabBar::tab{height:45}\
                                   QTabBar::tab:focus{background-color:rgb(85,170,255)}\
                                   QTabBar::scroller {\
                                      width:45;\
                                      border:0;\
                                      padding: 0px;}\
                                    QTabBar QToolButton:focus{background-color:rgb(85,170,255)}\
                                  ");
#else
    inputTabWidget->setStyleSheet("QTabWidget::tab-bar{border-width:0px;margin-left:0; margin-right:120;}\
                                   QTabBar::tab{height:45}\
                                   QTabBar::tab:focus{background-color:rgb(255,170,85)}\
                                   QTabBar::scroller {width:45;border:0;padding: 0px;}\
                                   QTabBar QToolButton:focus{background-color:rgb(255,170,85)}\
                                   QTabWidget:pane{border: 1px solid black; top: -1px;background: transparent;}\
                                  ");


    if(iColorStyle==2)
      {
          QString setStyleSheetstr;
          setStyleSheetstr="background-color: rgb("+QString::number(SCREEN_BACK_COLOR_B_2)+","
                                                                               +QString::number(SCREEN_BACK_COLOR_G_2)+","
                                                                               +QString::number(SCREEN_BACK_COLOR_R_2)+");"
                                                                 +"color: rgb("+QString::number(TITLE_NAME_COLOR_B_2)+","
                                                                               +QString::number(TITLE_NAME_COLOR_G_2)+","
                                                                               +QString::number(TITLE_NAME_COLOR_R_2)+");";
         autoCalobrationWidget->setStyleSheet(setStyleSheetstr);
       }
#endif





}
/*********************************************************************************************
*函数名 : setupWidgetStep1
*函数功能描述 : 初始化各子页面内容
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
void  KeyviaAnalogInput2Widget::setupWidgetStep2()
{

    setupAIAIMapWidget();
    setupAIMeasureCalobrationWidget();
    setupAIAutoCalobrationWidget();


    QTimer::singleShot(100,this,SLOT(setupDataWidget()));//使用singleShot可以暂时退出GUI线程，让主线程处理其他事物，页面不会卡顿，100毫秒后继续构建页面

}
/*********************************************************************************************
*函数名 : setupDataWidget
*函数功能描述 : 初始化各子页面数据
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
void  KeyviaAnalogInput2Widget::setupDataWidget()
{

    setupAIAIMapDataWidget();
    setupAIMeasureCalobrationDataWidget();
    setupAIAutoCalobrationDataWidget();
    connect(inputTabWidget,SIGNAL(currentChanged(int)),this,SLOT(currentTabChanger(int)));
    bFinishLoadWidget = true;//完成构建，解决键盘操作时因为没有构建完成导致的崩溃问题
    ((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget=true;

    pTimerGetDataFromMpu=new QTimer(this);
    connect(pTimerGetDataFromMpu,SIGNAL(timeout()),this,SLOT(GetDataFromMpuTimerSlot()));
    pTimerGetDataFromMpu->start(5000);


}
/*********************************************************************************************
*函数名 : GetDataFromMpuTimerSlot
*函数功能描述 : 判断是否已经显示了相关数据，如果没有则重新获取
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
void  KeyviaAnalogInput2Widget::GetDataFromMpuTimerSlot()
{

    if(""==m_ModelAIR->item(0,2)->text())
        initThis();
    else
        pTimerGetDataFromMpu->stop();


}
/*********************************************************************************************
*函数名 : initThis
*函数功能描述 : 依次获取数据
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
void  KeyviaAnalogInput2Widget::initThis()
{
    qDebug()<<"initThis";
    QTimer::singleShot(100,this,SLOT(on_pBtnAIRRefresh_clicked()));
    QTimer::singleShot(200,this,SLOT(on_pBtnMCRefresh_clicked()));
    QTimer::singleShot(300,this, SLOT(on_pBtnACRefresh_clicked()));
    QTimer::singleShot(400,this,SLOT(on_pBtnAIMapRefresh_clicked()));
}
/*********************************************************************************************
*函数名 : setupAIAIRangeWidget
*函数功能描述 : 初始化测量范围页面内容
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
void  KeyviaAnalogInput2Widget::setupAIAIRangeWidget()
{


    QVBoxLayout *measureRangeVLayout = new QVBoxLayout();
    AIRangeWidget->setLayout(measureRangeVLayout);
    AIRTable =  new KeyviaTableView(this);
    m_ModelAIR = new KeyviaCenterModel(this);
    AIRTable->setModel(m_ModelAIR);
    measureRangeVLayout->addWidget(AIRTable);

    AIRTable->installEventFilter(this);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnAIRRefresh  = new QPushButton(this);
    pBtnAIRRefresh->setText(tr("Refresh"));

    pBtnAIRSave  = new QPushButton(this);
    pBtnAIRSave->setText(tr("Save"));
    pBtnAIRSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
    pBtnAIRRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnAIRSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnAIRRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnAIRSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnAIRRefresh);
    pPbtnHBox->addWidget(pBtnAIRSave);
    pPbtnHBox->addStretch();
    measureRangeVLayout->addLayout(pPbtnHBox);

    connect(pBtnAIRRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnAIRRefresh_clicked()));
    connect(pBtnAIRSave ,SIGNAL(clicked()),this,SLOT(on_pBtnAIRSave_clicked()));
    connect(AIRTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));

    wAIRRowCount = moduleobject->m_T130_RelayDispTable.wInChannelCount;


    bool enable=false;
    bool enableFiber=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
    {
        if(iMPUVersion>=30046)
            enable=true;
        if(iMPUVersion>=30071)
            enableFiber=true;
    }


    if(enable)
        wAIRColumnCount = 6;
    else
        wAIRColumnCount = 5;



    m_ModelAIR->setColumnCount(wAIRColumnCount);
    m_ModelAIR->setRowCount(wAIRRowCount);

    AIRTable->verticalHeader()->setHidden(true);
    QStringList headers;

    if(!enable)
      headers<<tr("No.")<<tr("Polarity")<< tr("Type") << tr("Range") << tr("Limits");
    else
      headers<<tr("No.")<<tr("Polarity")<< tr("Type") << tr("Range") << tr("Limits")<<tr("Zero Drift");

    m_ModelAIR->setHorizontalHeaderLabels(headers);

    AIRTable->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);

    AIRTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    AIRTable->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位

    AIRTable->horizontalHeader()->setStretchLastSection(true);
    AIRTable->verticalScrollBar()->setStyleSheet(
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
    //设置列宽

    if(enable)
    {
        AIRTable->setColumnWidth(0,35);
        AIRTable->setColumnWidth(1,80);
        AIRTable->setColumnWidth(2,100);
        AIRTable->setColumnWidth(3,80);
        AIRTable->setColumnWidth(4,90);
        AIRTable->setColumnWidth(5,60);
    }
    else
    {
        AIRTable->setColumnWidth(0,35);
        AIRTable->setColumnWidth(1,80);
        AIRTable->setColumnWidth(2,120);
        AIRTable->setColumnWidth(3,90);
        AIRTable->setColumnWidth(4,100);
    }


    pBtnAIRRefresh->setHidden(true);

    strList_AI_AIRange_Polarity.clear();
    strList_AI_AIRange_Polarity << tr("Positive") << tr("Negative");

    polarity_combobox = new KeyviaItemComboboxPositive_Nagative;
    aoType_combobox = new KeyviaItemComboboxAIType;
    channelRange_spinbox = new KeyviaItemSpinBoxForAIRangerValue;

    if(enable)
    {
      AIZerodrift_spinbox = new  KeyviaItemManualCalibrationValue;
      AIZerodrift_spinbox->setRangeValue(0,1000);
    }


    AIRTable->setItemDelegateForColumn(1,polarity_combobox);
    AIRTable->setItemDelegateForColumn(2,aoType_combobox);
    AIRTable->setItemDelegateForColumn(3,channelRange_spinbox);

    if(enable)
       AIRTable->setItemDelegateForColumn(5,AIZerodrift_spinbox);

}
/*********************************************************************************************
*函数名 : setupAIAIRangeWidget
*函数功能描述 : 初始化测量范围页面数据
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
void  KeyviaAnalogInput2Widget::setupAIAIRangeDataWidget()
{


    wRangeMinlist.clear();
    wRangeMaxlist.clear();
    //初始化数据
    TChannel_Disp inChannelRangeDisp;
    QList<TChannel_Disp> *list = &(moduleobject->inChannelList);
    QListIterator<TChannel_Disp> i(*list);
    int n = 0;
    QModelIndex s;
    while(i.hasNext())
    {
        inChannelRangeDisp = i.next();
        if (n >= wAIRRowCount) continue;


        QString str = QString::number(n+1);
        s = m_ModelAIR->index(n,0,QModelIndex());
        m_ModelAIR->setData(s,str);

        wRangeMinlist.append(inChannelRangeDisp.wRangeMin);
        wRangeMaxlist.append(inChannelRangeDisp.wRangeMax);
        str = QString::number(inChannelRangeDisp.wRangeMin)+
                "~" +
                QString::number(inChannelRangeDisp.wRangeMax);
        s = m_ModelAIR->index(n,4,QModelIndex());
        m_ModelAIR->setData(s,str);

        str = "";
        s = m_ModelAIR->index(n,1,QModelIndex());
        m_ModelAIR->setData(s,str);

        str = "";
        s = m_ModelAIR->index(n,2,QModelIndex());
        m_ModelAIR->setData(s,str);

        str = "";
        s = m_ModelAIR->index(n,3,QModelIndex());
        m_ModelAIR->setData(s,str);

        m_ModelAIR->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelAIR->item(n,4)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);

        AIRTable->setRowHeight(n,40);
        n++;
    }

    QTimer::singleShot(100,this,SLOT(setupWidgetStep2()));
    QTimer::singleShot(100,this,SLOT(on_pBtnAIRRefresh_clicked()));



}
/*********************************************************************************************
*函数名 : setupAIMeasureSourceWidget
*函数功能描述 : 弃用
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
void  KeyviaAnalogInput2Widget::setupAIMeasureSourceWidget()
{

    QVBoxLayout *VLay = new QVBoxLayout();
    measureSourceWidget->setLayout(VLay);
    QHBoxLayout *source1HLay = new QHBoxLayout();
    QHBoxLayout *source2HLay = new QHBoxLayout();
    QHBoxLayout *source3HLay = new QHBoxLayout();


    QLabel *source1Label = new QLabel();
    source1Com = new QComboBox(this);
    source1Com->setEnabled(false);

    source1Label->setText(tr("Current Loop"));
    source1Com->addItem(tr("Active"));
    source1Com->addItem(tr("Inactive"));
    source1HLay->addSpacing(100);
    source1HLay->addWidget(source1Label);
    source1HLay->addWidget(source1Com);
    source1HLay->addSpacing(100);

    QLabel *source2Label = new QLabel();
    source2Com = new QComboBox(this);
    source2Label->setText(tr("Fiber1"));
    source2Com->addItem(tr("Active"));
    source2Com->addItem(tr("Inactive"));
    source2HLay->addSpacing(100);
    source2HLay->addWidget(source2Label);
    source2HLay->addWidget(source2Com);
    source2HLay->addSpacing(100);

    QLabel *source3Label = new QLabel();
    source3Com = new QComboBox(this);
    source3Label->setText(tr("Fiber2"));
    source3Com->addItem(tr("Active"));
    source3Com->addItem(tr("Inactive"));
    source3HLay->addSpacing(100);
    source3HLay->addWidget(source3Label);
    source3HLay->addWidget(source3Com);
    source3HLay->addSpacing(100);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnMSRefresh  = new QPushButton(this);
    pBtnMSRefresh->setText(tr("Refresh"));
    pBtnMSSave  = new QPushButton(this);
    pBtnMSSave->setText(tr("Save"));
    pBtnMSSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
    pBtnMSRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnMSSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnMSRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnMSSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnMSRefresh);
    pPbtnHBox->addWidget(pBtnMSSave);
    pPbtnHBox->addStretch();

    VLay->setSpacing(70);
    VLay->addStretch();
    VLay->addLayout(source1HLay);
    VLay->addLayout(source2HLay);
    VLay->addLayout(source3HLay);
    VLay->addSpacing(40);
    VLay->addLayout(pPbtnHBox);
    VLay->addStretch();

    connect(pBtnMSRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnMSRefresh_clicked()));
    connect(pBtnMSSave ,SIGNAL(clicked()),this,SLOT(on_pBtnMSSave_clicked()));

}
/*********************************************************************************************
*函数名 : setupAIMeasureCalobrationWidget
*函数功能描述 : 弃用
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
void  KeyviaAnalogInput2Widget::setupAIMeasureCalobrationWidget()
{

    QVBoxLayout *manualCalibrationVLayout = new QVBoxLayout();
    manualCalobrationWidget->setLayout(manualCalibrationVLayout);
    MCTable =  new KeyviaTableView(this);
    m_ModelMC = new KeyviaCenterModel(this);
    MCTable->setModel(m_ModelMC);
    manualCalibrationVLayout->addWidget(MCTable);

    MCTable->installEventFilter(this);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnMCRefresh  = new QPushButton(this);
    pBtnMCRefresh->setText(tr("Refresh"));

    pBtnMCSave  = new QPushButton(this);
    pBtnMCSave->setText(tr("Save"));
    pBtnMCSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
    pBtnMCRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnMCSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnMCRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnMCSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif
    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnMCRefresh);
    pPbtnHBox->addWidget(pBtnMCSave);
    pPbtnHBox->addStretch();
    manualCalibrationVLayout->addLayout(pPbtnHBox);
    connect(pBtnMCRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnMCRefresh_clicked()));
    connect(pBtnMCSave ,SIGNAL(clicked()),this,SLOT(on_pBtnMCSave_clicked()));
    connect(MCTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));




    wMCRowCount = moduleobject->m_T130_RelayDispTable.wInChannelCount;
    wMCCurrentRow = 4;

    m_ModelMC->setColumnCount(wMCCurrentRow);
    m_ModelMC->setRowCount(wMCRowCount);


    MCTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("AI")<<tr("Name")<<tr("Zero Drift")<<tr("Max. Range");
    m_ModelMC->setHorizontalHeaderLabels(headers);

    MCTable->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);

    MCTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    MCTable->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    MCTable->horizontalHeader()->setStretchLastSection(true);
    MCTable->verticalScrollBar()->setStyleSheet(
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
    //设置列宽
    MCTable->setColumnWidth(0,45);
    MCTable->setColumnWidth(1,110);
    MCTable->setColumnWidth(2,120);
    MCTable->setColumnWidth(3,150);
    m_ModelMC->addAlignLeftColumn(1);

    pBtnMCRefresh->setHidden(true);

    mcZerodrift_spinbox = new  KeyviaItemManualCalibrationValue;
    mcMaxrange_spinbox  = new  KeyviaItemIntSpanBoxValueWithLimit;
    MCTable->setItemDelegateForColumn(2,mcZerodrift_spinbox);
    MCTable->setItemDelegateForColumn(3,mcZerodrift_spinbox);

}
/*********************************************************************************************
*函数名 : setupAIMeasureCalobrationDataWidget
*函数功能描述 : 初始化Manual Calibration页面元素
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
void  KeyviaAnalogInput2Widget::setupAIMeasureCalobrationDataWidget()
{

    //初始化数据
    TChannel_Disp inChannelRangeDisp;
    QList<TChannel_Disp> *list = &(moduleobject->inChannelList);
    QListIterator<TChannel_Disp> i(*list);

    int n = 0;
    QModelIndex s;
    while(i.hasNext())
    {
        inChannelRangeDisp = i.next();

        QString str = QString::number(n+1);
        s = m_ModelMC->index(n,0,QModelIndex());
        m_ModelMC->setData(s,str);

        str = tr("AI ") + QString("%1").arg(n+1);
        s = m_ModelMC->index(n,1,QModelIndex());
        m_ModelMC->setData(s,str);

        str = "";
        s = m_ModelMC->index(n,2,QModelIndex());
        m_ModelMC->setData(s,str);

        str = "";
        s = m_ModelMC->index(n,3,QModelIndex());
        m_ModelMC->setData(s,str);

        m_ModelMC->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelMC->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        MCTable->setRowHeight(n,40);
        n++;
    }
    QTimer::singleShot(100,this,SLOT(on_pBtnMCRefresh_clicked()));


}
/*********************************************************************************************
*函数名 : setupAIAutoCalobrationWidget
*函数功能描述 : 初始化Auto Calibration页面元素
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
void  KeyviaAnalogInput2Widget::setupAIAutoCalobrationWidget()
{

    //自动校验
    QVBoxLayout *VLay4 = new QVBoxLayout();

    autoCalobrationWidget->setLayout(VLay4);

    QHBoxLayout *objectHLay = new QHBoxLayout();
    QLabel *objectLabel = new QLabel();
    pComACObject = new QComboBox(this);
    objectLabel->setText(tr("Object"));
    if(iColorStyle==2)
    {
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    objectLabel->setPalette(paWhite);

    }
    pComACObject->addItem(tr("Zero Drift"));
    pComACObject->addItem(tr("Max. Range"));
    pComACObject->setCurrentIndex(0);
    pComACObject->setFixedWidth(150);
#if defined(Q_OS_WIN)
    pComACObject->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
#endif
    objectHLay->addSpacing(50);
    objectHLay->addWidget(objectLabel);
    objectHLay->addWidget(pComACObject);
    objectHLay->addSpacing(50);
#if 1
    QHBoxLayout *typeHLay = new QHBoxLayout();
    QLabel *typeLabel = new QLabel();
    pComACType = new QComboBox(this);
    typeLabel->setText(tr("Channel Type"));
    if(iColorStyle==2)
    {
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    typeLabel->setPalette(paWhite);
    }

    pComACType->addItem(tr("Current Loop"));
    pComACType->addItem(tr("Fiber. 1"));
    pComACType->addItem(tr("Fiber. 2"));
    pComACType->setCurrentIndex(0);
    pComACType->setFixedWidth(150);
    pComACType->setCurrentIndex(0);
    pComACType->setEnabled(false);

    typeLabel->setHidden(true); //2020 0223 add by du
    pComACType->setHidden(true);//2020 0223 add by du
#if defined(Q_OS_WIN)
    pComACType->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
#endif
    typeHLay->addSpacing(50);
    typeHLay->addWidget(typeLabel);
    typeHLay->addWidget(pComACType);
    typeHLay->addSpacing(50);
#endif
#if 1
    QHBoxLayout *channelHLay = new QHBoxLayout();
    QLabel *channelLabel = new QLabel();
    pComACChannel = new QComboBox(this);
    channelLabel->setText(tr("Select AI"));
    if(iColorStyle==2)
    {
        QPalette paWhite;
        paWhite.setColor(QPalette::WindowText,Qt::white);
        channelLabel->setPalette(paWhite);
    }

    if(!bAnalysisDispFile)
    {
        NoteBox(tr("Warning"), tr("Disp File is Not ready"));
        return;
    }

    pComACChannel->setIconSize(QSize(1,50));
    QPixmap imap(1,50);
    imap.fill(Qt::transparent);
    QIcon icon(imap);

    for(int i=0;i<strList_AI_AIMap_AI.length()-1;i++)
    {
        pComACChannel->addItem(icon,tr("AI ")+QString::number(i+1));
    }

    pComACChannel->setFixedHeight(30);
#ifdef Q_OS_LINUX
    pComACChannel->setStyleSheet("QComboBox QAbstractItemView::item {min-height: 30px;} "
                           "QScrollBar:vertical {"
                           "margin: 0px 0px 0px 0px;"
                           "width: 40px;"
                           "}");
#else
    pComACChannel->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
#endif

    pComACChannel->setCurrentIndex(0);
    pComACChannel->setFixedWidth(150);

    channelHLay->addSpacing(50);
    channelHLay->addWidget(channelLabel);
    channelHLay->addWidget(pComACChannel);
    channelHLay->addSpacing(50);
#endif
#if 1
    QHBoxLayout *resoultHLay = new QHBoxLayout();
    resoultLabel = new QLabel();
    pLineEditFullSource = new KeyviaSpinBox(this);

    if(Screentype)
      pLineEditFullSource->setButtonSymbols(QAbstractSpinBox::NoButtons);

    pLineEditFullSource->installEventFilter((MainWindow *)pKeyviaMainWindow);

    pLineEditFullSource->setRange(0,65535);
    resoultLabel->setText(tr("Source Input"));
    if(iColorStyle==2)
    {
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    resoultLabel->setPalette(paWhite);
    }
    resoultLabel->hide();
    pLineEditFullSource->hide();
    pLineEditFullSource->setFixedWidth(150);

#if defined(Q_OS_WIN)
    pLineEditFullSource->setStyleSheet("background-color:rgb(255,255,255);color:rgb(0,0,0);");
#endif
    resoultHLay->addSpacing(50);
    resoultHLay->addWidget(resoultLabel);
    resoultHLay->addWidget(pLineEditFullSource);
    resoultHLay->addSpacing(50);
#endif
#if 1

    QHBoxLayout *pInfoHBox  = new QHBoxLayout();
    labelNote = new QLabel(this);
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    labelNote->setPalette(paWhite);
    labelNote->setText(tr(""));
    labelNote->setFixedHeight(50);
    pInfoHBox->addStretch();
    pInfoHBox->addWidget(labelNote);
    pInfoHBox->addStretch();

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnACRefresh  = new QPushButton(this);
    pBtnACRefresh->setText(tr("Refresh"));

    pBtnACSave  = new QPushButton(this);
    pBtnACSave->setText(tr("Start"));
    pBtnACSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
    pBtnACRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnACSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnACRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                                 "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
    pBtnACSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}"
                              "QPushButton{background-color:rgb(255,255,255);color:rgb(0,0,0);}");
#endif

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnACRefresh);
    pPbtnHBox->addWidget(pBtnACSave);
    pPbtnHBox->addStretch();
#endif
    VLay4->addSpacing(50);
    VLay4->addLayout(typeHLay);
    VLay4->addSpacing(50);
    VLay4->addLayout(objectHLay);
    VLay4->addSpacing(50);
    VLay4->addLayout(channelHLay);
    VLay4->addSpacing(50);
    VLay4->addLayout(resoultHLay);
    VLay4->addSpacing(50);
    VLay4->addLayout(pInfoHBox);
    VLay4->addStretch();
    VLay4->addLayout(pPbtnHBox);

#if 1
    connect(pComACType,SIGNAL(currentIndexChanged(int)),this,SLOT(on_ComACType_currentIndexChanged(int)));
 #endif
    connect(pComACObject,SIGNAL(currentIndexChanged(int)),this,SLOT(on_ComACObject_currentIndexChanged(int)));
    connect(pBtnACRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnACRefresh_clicked()));
    connect(pBtnACSave ,SIGNAL(clicked()),this,SLOT(on_pBtnACSave_clicked()));

    pBtnACRefresh->setHidden(true);
    pBtnACSave->setEnabled(false);



}
/*********************************************************************************************
*函数名 : setupAIAutoCalobrationWidget
*函数功能描述 : 初始化Auto Calibration页面元素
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
void  KeyviaAnalogInput2Widget::setupAIAutoCalobrationDataWidget()
{

    isACOnCfg = true;
    initACComboxCurrent = true;

    wACCfgItemCount = ((moduleobject->m_T130_RelayDispTable.wConfigWordCount + 31)/32);
    QTimer::singleShot(100,this, SLOT(on_pBtnACRefresh_clicked()));

}
/*********************************************************************************************
*函数名 : setupAIAIMapWidget
*函数功能描述 : 初始化AI Map页面元素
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
void  KeyviaAnalogInput2Widget::setupAIAIMapWidget()
{

    QVBoxLayout *channelChooseHBoxLayout = new QVBoxLayout();
    AIMapWidget->setLayout(channelChooseHBoxLayout);
    AIMapTable = new KeyviaTableView(this);
    connect(AIMapTable, SIGNAL(enterKeyPressed()),this,SLOT(on_EnterKeyPressed()));
    m_ModelAIMap = new KeyviaCenterModel(this);

    AIMapTable->setModel(m_ModelAIMap);
    channelChooseHBoxLayout->addWidget(AIMapTable);

    AIMapTable->installEventFilter(this);

    QHBoxLayout *pPbtnHBox = new QHBoxLayout();
    pBtnAIMapRefresh  = new QPushButton(this);
    pBtnAIMapRefresh->setText(tr("Refresh"));
    pBtnAIMapSave  = new QPushButton(this);
    pBtnAIMapSave->setText(tr("Save"));
    pBtnAIMapSave->setFixedHeight(40);
#ifdef Q_OS_LINUX
    pBtnAIMapRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
    pBtnAIMapSave->setStyleSheet("QPushButton:focus{background-color:rgb(85,170,255);}");
#else
    pBtnAIMapRefresh->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
    pBtnAIMapSave->setStyleSheet("QPushButton:focus{background-color:rgb(255,170,85);}");
#endif

    pPbtnHBox->addStretch();
    pPbtnHBox->addWidget(pBtnAIMapRefresh);
    pPbtnHBox->addWidget(pBtnAIMapSave);
    pPbtnHBox->addStretch();
    channelChooseHBoxLayout->addLayout(pPbtnHBox);

    aiMapinfo = new QLabel(this);
    aiMapinfo->setText("");

    QHBoxLayout *pInfoHBox  = new QHBoxLayout();
#ifdef Q_OS_LINUX
    QPalette paWhite;
    paWhite.setColor(QPalette::WindowText,Qt::white);
    aiMapinfo->setPalette(paWhite);
#endif

    pInfoHBox->addWidget(aiMapinfo);
    pInfoHBox->addStretch();
    channelChooseHBoxLayout->addLayout(pInfoHBox);
    aiMapinfo->setAlignment(Qt::AlignLeft);
    aiMapinfo->setHidden(true);

    wAIMapRowCount = 0;
    wAIMapColCount = 4;

    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int count = 0;

    while(i.hasNext())
    {
        rmDisp = i.next();

        if (0x10 != (rmDisp.dwCtrlWord & 0x10))
        {
            break;
        }

        count++;
    }
    wAIMapRowCount = count;



    m_ModelAIMap->setColumnCount(wAIMapColCount);
    m_ModelAIMap->setRowCount(wAIMapRowCount);

    AIMapTable->verticalHeader()->setHidden(true);
    QStringList headers;
    headers<<tr("No.")<<tr("Name")<<tr("Index")<< tr("AI");
    m_ModelAIMap->setHorizontalHeaderLabels(headers);

    AIMapTable->setEditTriggers(QAbstractItemView::SelectedClicked|QAbstractItemView::AnyKeyPressed|QAbstractItemView::EditKeyPressed);

    AIMapTable->setSelectionBehavior ( QAbstractItemView::SelectItems); //设置选择行为，以行为单位
    AIMapTable->setSelectionMode ( QAbstractItemView::SingleSelection); //设置选择模式，选择单行
    AIMapTable->horizontalHeader()->setStretchLastSection(true);
    AIMapTable->verticalScrollBar()->setStyleSheet(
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
    //设置列宽
    AIMapTable->setColumnWidth(0,40);
    AIMapTable->setColumnWidth(1,200);
    AIMapTable->setColumnWidth(2,70);
    AIMapTable->setColumnWidth(3,100);
    m_ModelAIMap->addAlignLeftColumn(1);
    pBtnAIMapRefresh->setHidden(true);

    aiMapAI_combobox = new KeyviaItemComboboxAIMapAI;

    AIMapTable->setItemDelegateForColumn(3,aiMapAI_combobox);


}
/*********************************************************************************************
*函数名 : setupAIAIMapWidget
*函数功能描述 : 初始化AI Map页面数据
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
void  KeyviaAnalogInput2Widget::setupAIAIMapDataWidget()
{


    //初始化数据
    T130_RM_Disp rmDisp;
    QList<T130_RM_Disp> *list = &(moduleobject->KF130_RMList);
    QListIterator<T130_RM_Disp> i(*list);

    int n = 0;
    QModelIndex s;
    while(i.hasNext())
    {
        rmDisp = i.next();
        if (0x10 != (rmDisp.dwCtrlWord & 0x10))
        {
            break;
        }
        QString str = QString::number(n+1);
        s = m_ModelAIMap->index(n,0,QModelIndex());
        m_ModelAIMap->setData(s,str);

        str = "";
        bool ok = false;
        if(moduleobject->m_TNameConfTable.wRMCount!=0)
        {

            str = moduleobject->GetRMName(n,&ok);
        }

        if(!ok)
        {
            if (g_dbTranslator.m_bIsDBTransOk == true)
                str = QString::fromUtf8(g_dbTranslator.GetRMTr(n));
            else
                str = GetCorrectUnicode(QByteArray(rmDisp.strCHName));
        }



        s = m_ModelAIMap->index(n,1,QModelIndex());
        m_ModelAIMap->setData(s,str);

        str = GetCorrectUnicode(QByteArray(rmDisp.strSymbol));
        s = m_ModelAIMap->index(n,2,QModelIndex());
        m_ModelAIMap->setData(s,str);

        if(!bAnalysisDispFile)
        {
            NoteBox(tr("Warning"), tr("Disp File is Not ready"));
            return;
        }

        str = strList_AI_AIMap_AI.at(0);
        s = m_ModelAIMap->index(n,3,QModelIndex());
        m_ModelAIMap->setData(s,str);

        m_ModelAIMap->item(n,0)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelAIMap->item(n,1)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        m_ModelAIMap->item(n,2)->setFlags(Qt::ItemIsEnabled|Qt::ItemIsSelectable);
        AIMapTable->setRowHeight(n,40);
        n++;
    }
    connect(AIMapTable->selectionModel(),SIGNAL(currentChanged(QModelIndex,QModelIndex)),
            this,SLOT(cellAIMapwidgetCurrentChanged(QModelIndex,QModelIndex)));

    connect(pBtnAIMapRefresh ,SIGNAL(clicked()),this,SLOT(on_pBtnAIMapRefresh_clicked()));
    connect(pBtnAIMapSave ,SIGNAL(clicked()),this,SLOT(on_pBtnAIMapSave_clicked()));
    QTimer::singleShot(100,this,SLOT(on_pBtnAIMapRefresh_clicked()));


}
/*********************************************************************************************
*函数名 : on_pBtnAIRRefresh_clicked
*函数功能描述 : 当连接到MPU后刷新AI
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
void  KeyviaAnalogInput2Widget::on_pBtnAIRRefresh_clicked()
{

    if (isConnectedToService==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETINCHNNELRANGE;

        emit sendInMessage(message);
    }

}
/*********************************************************************************************
*函数名 : on_pBtnAIRSave_clicked
*函数功能描述 : 保存AI，权限是管理员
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
void  KeyviaAnalogInput2Widget::on_pBtnAIRSave_clicked()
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
    message.id = ID_SETINCHNNELRANGE;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wAIRRowCount);
    message.data[3] = HIBYTE(wAIRRowCount);

    WORD wRange;
    WORD wControl = 0;
    WORD wPolarity = 0;
    WORD wMaxValue = 0;
    WORD wMinValue = 0;
    QString strInfo;
    QByteArray log;
    for (int i = 0; i < wAIRRowCount; i++)
    {
        if(i >= wRangeMaxlist.length() || i >= wRangeMinlist.length())
        {
            strInfo = tr("Software donot match parament. save failed.");
            QMessageBox message(QMessageBox::Warning, "Warning", strInfo , QMessageBox::Close, NULL);
            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
            message.setButtonText(QMessageBox::Close,tr("Close"));
            if(message.exec() == QMessageBox::Close)
            {
                return;
            }
        }
        wMaxValue = wRangeMaxlist.at(i);
        wMinValue = wRangeMinlist.at(i);
        wRange = m_ModelAIR->item(i,3)->text().toUShort();
        if(wRange > wMaxValue || wRange < wMinValue)
        {
            AIRTable->selectRow(i);
            strInfo = m_ModelAIR->item(i,0)->text() +  tr(" value limits :")
                    + m_ModelAIR->item(i,4)->text();
            QMessageBox message(QMessageBox::Warning, "Warning", strInfo , QMessageBox::Close, NULL);
            ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
            message.setButtonText(QMessageBox::Close,tr("Close"));
            if(message.exec() == QMessageBox::Close)
            {
                    return;
            }
        }


        message.data[4+i*6] = LOBYTE(wRange);
        message.data[5+i*6] = HIBYTE(wRange);

        if (i < wAIRRowCount)
        {

            wControl = strList_AI_AIRange_Type.indexOf( m_ModelAIR->item(i,2)->text()) ;

            if(wControl==6)
                wControl=0xffff;

        }
        else
            wControl = 0;



        message.data[6+i*6] = LOBYTE(wControl);
        message.data[7+i*6] = HIBYTE(wControl);


        wPolarity = strList_AI_AIRange_Polarity.indexOf(m_ModelAIR->item(i,1)->text());

        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_AI_AIRANGE_POLARITY,int(wPolarity),0,(m_ModelAIR->item(i,2)->text()+" "+m_ModelAIR->item(i,3)->text()).toUtf8(),0));


        message.data[8+i*6] = LOBYTE(wPolarity);
        message.data[9+i*6] = HIBYTE(wPolarity);

    }


    bool enable=false;
    QStringList currentMPUVersionStrlist;
    currentMPUVersionStrlist=iMPUVersionStr.split(".");
    if(currentMPUVersionStrlist[0]!="V1")
        if(iMPUVersion>=30046)
            enable=true;



    if(enable)
    {
        WORD iZero;
        if((m_ModelAIR->columnCount()==6))
        {
            for(int i = 0; i < wAIRRowCount; i++)
            {
                iZero=WORD(m_ModelAIR->item(i,5)->text().toInt());

                message.data[4+i*2+wAIRRowCount*6] = LOBYTE(iZero);
                message.data[5+i*2+wAIRRowCount*6] = HIBYTE(iZero);
            }
        }
    }





    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+18,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendInMessage(message);

}
/*********************************************************************************************
*函数名 : on_pBtnMSRefresh_clicked
*函数功能描述 : 刷新CHNNEL SOURCE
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
void  KeyviaAnalogInput2Widget::on_pBtnMSRefresh_clicked()
{

    if (isConnectedToService==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETINCHNNELSOURCE;

        emit sendInMessage(message);
    }

}
/*********************************************************************************************
*函数名 : on_pBtnMSSave_clicked
*函数功能描述 : 保存CHNNEL SOURCE，权限是管理员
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
void  KeyviaAnalogInput2Widget::on_pBtnMSSave_clicked()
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
    message.id = ID_SETINCHNNELSOURCE;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = 3;
    message.data[3] = 0;
    DWORD valueOn = SOURCEVALIED;
    DWORD valueOff = 0;

    //电流环
    if(0 == source1Com->currentIndex())
        message.data += dwordToByte(valueOn);
    else
        message.data += dwordToByte(valueOff);

    //光纤1
    if(0 == source2Com->currentIndex())
        message.data += dwordToByte(valueOn);
    else
        message.data += dwordToByte(valueOff);

    //光纤2数据
    if(0 == source3Com->currentIndex())
        message.data += dwordToByte(valueOn);
    else
        message.data += dwordToByte(valueOff);



    emit sendInMessage(message);

}

/*********************************************************************************************
*函数名 : on_pBtnMCRefresh_clicked
*函数功能描述 : 刷新MANUAL CHNNEL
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
void  KeyviaAnalogInput2Widget::on_pBtnMCRefresh_clicked()
{

    if (isConnectedToService==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETINCHNNELMANUAL;

        emit sendInMessage(message);
    }

}
/*********************************************************************************************
*函数名 : on_pBtnMCSave_clicked
*函数功能描述 : 保存MANUAL CHNNEL，权限是管理员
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

void  KeyviaAnalogInput2Widget::on_pBtnMCSave_clicked()
{


    TRXMessage message;
    message.type = 0;
    message.id = ID_SETINCHNNELMANUAL;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wMCRowCount);
    message.data[3] = HIBYTE(wMCRowCount);

    long lLPValue;
    WORD wFullValue;
    QByteArray log;

    for (int i = 0; i < wMCRowCount; i++)
    {
        lLPValue = m_ModelMC->item(i,2)->text().toLong();
        wFullValue = m_ModelMC->item(i,3)->text().toUShort();

       //lLPValue=0;
       //wFullValue=32000;

        if((lLPValue>32767)||(lLPValue<-32768))
        {
            NoteBoxDeleteLater(tr("Warning"), tr("Data Error"));
            return;
        }

        if((wFullValue>32767))
        {
            NoteBoxDeleteLater(tr("Warning"), tr("Data Error"));
            return;
        }


        message.data += longToByte(lLPValue);
        message.data += wordToByte(wFullValue);


        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+20+i,LOG_CUT_BASE,("  "+m_ModelMC->item(i,2)->text()+" "+m_ModelMC->item(i,3)->text()).toUtf8(),0));

    }
    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

    //log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+20,LOG_CUT_BASE,"",0));

    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+19,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendInMessage(message);

}
/*********************************************************************************************
*函数名 : on_pBtnACRefresh_clicked
*函数功能描述 : 刷新AUTO CALIBRCHNNEL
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
void  KeyviaAnalogInput2Widget::on_pBtnACRefresh_clicked()
{
    if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
        getActiveSETArea();
    else
        getConfigWord();
}
/*********************************************************************************************
*函数名 : on_pBtnACSave_clicked
*函数功能描述 : 保存AUTO CALIBRCHNNEL，权限管理员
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
void  KeyviaAnalogInput2Widget::on_pBtnACSave_clicked()
{

    ((KeyviaFrameBase*)this->parentWidget())->disableReturnKey();
    KeyviaPasswordDialog *dlg = new KeyviaPasswordDialog(this,AdministratorUser);
    if(dlg->exec() != QDialog::Accepted)
    {
        ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();

        return;
    }
    ((KeyviaFrameBase*)this->parentWidget())->enableReturnKey();
    BYTE byChannel;
    BYTE byObject;
    WORD value = 0;
    TRXMessage message;
    message.type = 0;
    message.id = ID_CALIBRCHNNELAUTO;
    QByteArray log;
    int object = pComACObject->currentIndex();
    int channel = pComACChannel->currentIndex();
    int type = pComACType->currentIndex();

    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+31,pComACObject->currentIndex()+32,"",0));
    log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+34,0,pComACChannel->currentText().toUtf8(),0));


    if (type == 0)
    {
        byObject = 0;
        byChannel = 0;
    }
    else if (type == 1)
    {
        byObject = 2;
        byChannel = 5;
    }
    else
    {
        byObject = 4;
        byChannel = 7;
    }

    byObject += object;
    byChannel += channel;

    message.data[0] = byObject;
    message.data[1] = byChannel;

    if (object == 1)
    {
        value =  (pLineEditFullSource->text().toUShort()*100);
        log.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+36,LOG_CUT_BASE,pLineEditFullSource->text().toUtf8(),0));
    }

    message.data[2] = LOBYTE(value);
    message.data[3] = HIBYTE(value);

    emit sendInMessage(message);


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+35,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    labelNote->setText(tr("Calibrating..."));
    pBtnACSave->setDisabled(true);

}
/*********************************************************************************************
*函数名 : on_ComACType_currentIndexChanged
*函数功能描述 : 槽函数，当AUTO CALIBRCHNNEL改变时，更新消息提示内容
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
void  KeyviaAnalogInput2Widget::on_ComACType_currentIndexChanged(int index)
{

    pBtnACSave->setDisabled(true);
    pComACChannel->clear();

    if (0 == index)
    {
        if (initACComboxCurrent == true)
        {
            initACComboxCurrent = false;
            return;
        }

        pComACChannel->addItem(tr("Channel 1"));
        pComACChannel->addItem(tr("Channel 2"));
        pComACChannel->addItem(tr("Channel 3"));
        pComACChannel->addItem(tr("Channel 4"));
        pComACChannel->addItem(tr("Channel 5"));
        pComACChannel->setCurrentIndex(0);

        if (isACOnCfg == true)
        {
            labelNote->setText(tr("Please disable all the protective functions first."));
        }
        else
        {
            if (wACSourceState[0] == 0)
            {
                labelNote->setText(tr("Current loop is invalid,calibration failed."));
            }
            else
            {
                labelNote->setText(tr("Calibration can't be canceled once start."));
                pBtnACSave->setEnabled(true);
            }
        }
    }
    else if (1 == index)
    {
        pComACChannel->addItem(tr("Channel 6"));
        pComACChannel->addItem(tr("Channel 7"));
        pComACChannel->setCurrentIndex(0);

        if (isACOnCfg == true)
        {
            labelNote->setText(tr("Please disable all the protective functions first."));
        }
        else
        {
            if (wACSourceState[1] == 0)
            {
                labelNote->setText(tr("Fiber 1 is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
    }
    else if (2 == index)
    {
        pComACChannel->addItem(tr("Channel 8"));
        pComACChannel->addItem(tr("Channel 9"));
        pComACChannel->setCurrentIndex(0);

        if (isACOnCfg == true)
        {
            labelNote->setText(tr("Please disable all the protective functions first."));
        }
        else
        {
            if (wACSourceState[2] == 0)
            {
                labelNote->setText(tr("Fiber 2 is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
    }

}
/*********************************************************************************************
*函数名 : on_ComACType_currentIndexChanged
*函数功能描述 : 槽函数，当AUTO CALIBRCHNNEL改变时，是否显示消息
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
void  KeyviaAnalogInput2Widget::on_ComACObject_currentIndexChanged(int index)
{

    if(index == 0)
    {
        resoultLabel->hide();
        pLineEditFullSource->hide();
    }
    else
    {
        resoultLabel->show();
        pLineEditFullSource->show();
    }

}
/*********************************************************************************************
*函数名 : on_pBtnAIMapRefresh_clicked
*函数功能描述 : 更新CHANNEL CHOSE（AI MAP）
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
void  KeyviaAnalogInput2Widget::on_pBtnAIMapRefresh_clicked()
{


    if (isConnectedToService==true)
    {
        TRXMessage message;
        message.type = 0;
        message.id = ID_GETCHANNELCHOSE;

        emit sendInMessage(message);
    }

}
/*********************************************************************************************
*函数名 : on_pBtnAIMapSave_clicked
*函数功能描述 : 保存CHANNEL CHOSE（AI MAP），权限管理员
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
void  KeyviaAnalogInput2Widget::on_pBtnAIMapSave_clicked()
{

    if(!bAnalysisDispFile)
    {
        NoteBox(tr("Warning"), tr("Disp File is Not ready"));
        return;
    }

    QByteArray log;

    for(int i=0;i<wAIMapRowCount;i++)
    {
        int valuei = strList_AI_AIMap_AI.indexOf(m_ModelAIMap->item(i,3)->text());
        if(valuei==0)
            continue;
        for(int j=i+1;j<wAIMapRowCount;j++)
        {
            int valuej = strList_AI_AIMap_AI.indexOf(m_ModelAIMap->item(j,3)->text());
            if(valuej==0)
                continue;
            if(valuei==valuej)
            {
                QString setStyleSheetstr;
#ifdef Q_OS_LINUX
                   setStyleSheetstr="QMessageBox{color:white;background-color:rgb(80,120,200);}";
#else
                   setStyleSheetstr="QMessageBox{color:white;background-color:rgb(200,120,80);}";
#endif

                QString messagestr;
                messagestr=tr("Repeated Mapping");
                QMessageBox message(QMessageBox::Warning, "Warning", messagestr , QMessageBox::Close, this);
                ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&message);
                message.setButtonText(QMessageBox::Close,tr("Close"));
                message.setStyleSheet(setStyleSheetstr);
                message.exec();
                return;
            }
        }
    }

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
    message.id = ID_SETCHANNELCHOSE;

    message.data[0] = 0;
    message.data[1] = 0;
    message.data[2] = LOBYTE(wAIMapRowCount);
    message.data[3] = HIBYTE(wAIMapRowCount);
    for (int i = 0; i < wAIMapRowCount; i++)
    {

        int value = strList_AI_AIMap_AI.indexOf(m_ModelAIMap->item(i,3)->text());
        if (value !=0)
        {
            message.data[i*2+4] = LOBYTE(value-1);
            message.data[i*2+5] = HIBYTE(value-1);
        }
        else if (value ==0)
        {
            message.data[i*2+4] = LOBYTE(0xFFFF);
            message.data[i*2+5] = HIBYTE(0xFFFF);
        }

        log.append(ConvertHMILogToQByteArray(LOG_DATABASE_GETRM,i,LOG_CUT_BASE,m_ModelAIMap->item(i,3)->text().toUtf8(),0));

    }
    for (int i =wAIMapRowCount;i < moduleobject->KF130_RMList.size();i++)
    {
        message.data[i*2+4] = LOBYTE(0xFFFF);
        message.data[i*2+5] = HIBYTE(0xFFFF);
    }


    QByteArray title;
    title.append(ConvertHMILogToQByteArray(LOG_TYPE_LOCAL,LOG_INDEX_BASE+37,0,"",0));

    emit ((MainWindow *)pKeyviaMainWindow)->apendHMIlog(LOG_LEVEL_M,log.size()/sizeof(HMILogStruct),title,log);

    emit sendInMessage(message);


}
/*********************************************************************************************
*函数名 : cellAIMapwidgetCurrentChanged
*函数功能描述 : 当AI MAP下拉框改变时，页面底部显示详细信息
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
void  KeyviaAnalogInput2Widget::cellAIMapwidgetCurrentChanged(QModelIndex current,QModelIndex previous)
{

    if(!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)
        return;

    (void)previous;

    QModelIndex item = current;

    int row = item.row();

    if(row < 0)
        return;

    aiMapinfo->setText(m_ModelAIMap->item(row,1)->text());
    aiMapinfo->setHidden(false);

}
/*********************************************************************************************
*函数名 : getConfigWord
*函数功能描述 : 刷新AUTO CALIBRCHNNEL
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
void  KeyviaAnalogInput2Widget::getConfigWord()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETCFG;

    emit sendInMessage(message);
    labelNote->setText(tr("Reading configuration ..."));

}
/*********************************************************************************************
*函数名 : getConfigWord
*函数功能描述 : 弃用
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
void  KeyviaAnalogInput2Widget::getInChannelSource()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_GETINCHNNELSOURCE;

    emit sendInMessage(message);

}
/*********************************************************************************************
*函数名 : hotRset
*函数功能描述 : 热重启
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
void  KeyviaAnalogInput2Widget::hotRset()
{

    TRXMessage message;
    message.type = 0;
    message.id = ID_MODULERESET;
    message.data[0] = 0;
    emit sendInMessage(message);

}
/*********************************************************************************************
*函数名 : currentTabChanger
*函数功能描述 : 当切换tab时隐藏页面底部消息框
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
void  KeyviaAnalogInput2Widget::currentTabChanger(int tab)
{

    (void)tab;
    if(bFinishLoadWidget)
    {
        aiMapinfo->setText("");
        aiMapinfo->setHidden(true);
    }

}

//申请当前定值区号
void  KeyviaAnalogInput2Widget::getActiveSETArea()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETSETAREA;

    emit sendInMessage(message);
}
//申请当前定值值
void  KeyviaAnalogInput2Widget::getCurrentSETValue()
{
    TRXMessage message;
    message.type = 0;
    message.id = ID_GETSET;
    message.data[0] = LOBYTE(activeArea);
    message.data[1] = HIBYTE(activeArea);
    message.data[2] = 0;
    message.data[3] = 0;

    emit sendInMessage(message);
}

/*********************************************************************************************
*函数名 : receiveInMessage
*函数功能描述 : 帧处理函数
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
void  KeyviaAnalogInput2Widget::receiveInMessage(TRXMessage message)
{


    if((!((KeyviaFrameBase*)(this->parentWidget()))->bFinishLoadWidget)&&(message.id != ID_GETINCHNNELRANGE))
        return;

    if(message.id == ID_GETINCHNNELRANGE)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (0x20 == (data[10]&0x20)))
        {
            return;
        }

        WORD wRange;
        WORD wControl;
        WORD wMaxValue;
        WORD wMinValue;
        WORD wPolarity;
        WORD wZero;

        for(int i = 0; i < wCount; i++)
        {
            if(i  >= wAIRRowCount) continue;
            wRange = MAKEWORD(data[17 + i*6], data[18 + i*6]);
            wControl = MAKEWORD(data[19 + i*6], data[20 + i*6]);
            wPolarity = MAKEWORD(data[21 + i*6], data[22 + i*6]);

            if(wControl>6)
                wControl=6;

            wMaxValue = wRangeMaxlist.at(i+wStart);
            wMinValue = wRangeMinlist.at(i+wStart);
            if ((wRange >= wMinValue) && (wRange <= wMaxValue))
            {
            }
            else
            {
            }

            m_ModelAIR->item(i+wStart,3)->setText(QString::number(wRange));
            if (i < wAIRRowCount)
            {
                m_ModelAIR->item(i+wStart,2)->setText(strList_AI_AIRange_Type.at(wControl));
            }

            if((wPolarity == 0) || (wPolarity == 1))
            {
                m_ModelAIR->item(i+wStart,1)->setText(strList_AI_AIRange_Polarity.at(wPolarity));

            }
            else
            {
                m_ModelAIR->item(i+wStart,1)->setText("");
            }
        }

        bool enable=false;
        QStringList currentMPUVersionStrlist;
        currentMPUVersionStrlist=iMPUVersionStr.split(".");
        if(currentMPUVersionStrlist[0]!="V1")
            if(iMPUVersion>=30046)
                enable=true;

        if(enable)
        {
            QModelIndex s;
            if((m_ModelAIR->columnCount()==6)&&(message.data.length()>(17+wCount*6+wCount*2)))
            {
                for(int i = 0; i < wCount; i++)
                {
                    if(i>=m_ModelAIR->rowCount())
                        return;

                    wZero = MAKEWORD(data[17+(wCount)*6 + i*2], data[18 +(wCount)*6+ i*2]);

                    s = m_ModelAIR->index(i,5,QModelIndex());
                    m_ModelAIR->setData(s,QString::number(wZero));

                }
            }
        }

        if(currentUserType >= AdvancedUser)
        {
        }

    }
    if(message.id == ID_GETSETAREA)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            return;
        }
        activeArea = MAKEWORD(data[13], data[14]);
        //获取当前定值区定值
        getCurrentSETValue();
    }
    else if (message.id == ID_GETSET)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[15],data[16]);
        WORD wCount = MAKEWORD(data[17],data[18]);

        if ((0x20 == (data[10]&0x20)))
        {
            return;
        }

        if (activeArea != MAKEWORD(data[13], data[14]))
        {
            return;
        }


        if (wStart == 0)
        {
            cacheSETData.clear();
        }


        cacheSETData += data.mid(21, data.size() - 21 -1);
        //最后一个报文
        if (((data[8] & 0x40) == 0x40) || ((data[8] & 0xC0) == 0xC0))
        {

            WORD wCfgCount = moduleobject->m_T130_RelayDispTable.wConfigWordCount;
            WORD wAllItemCount=moduleobject->m_T130_RelayDispTable.wSETCount;

            if(wStart + wCount != wAllItemCount)
            {
                return;
            }

            if((moduleobject->GetVersion())>MIN_SETTING_CFG_VERSION)
            {

                if(cacheSETData.length()!=4*moduleobject->KF130_SETList.length())
                    NoteBox(QString(""),tr("Data Error"),this,QMessageBox::Information);


                memset(cfgStatusNew,0,128);

                for(int i=0;i<wCfgCount;i++)
                {
                    if(i>=128)
                        continue;

                    if(4*moduleobject->KF130_SETList.length()-4*wCfgCount+4*i+3>cacheSETData.length())
                        continue;

                    float fValue;
                    memcpy(&fValue, (cacheSETData.data()+ 4*moduleobject->KF130_SETList.length()-4*wCfgCount+4*i), 4);

                    cfgStatusNew[i]=fValue;

                }

                isACOnCfg=false;

                for(int i = 0 ; i < wCfgCount ; i++)
                {
                    if(i>=128)
                        continue;

                    if(cfgStatusNew[i]!=0)
                    {
                        isACOnCfg=true;
                        break;
                    }

                }

                if (true == isACOnCfg)
                {
                    labelNote->setText(tr("Please disable all the protective functions first."));
                    pBtnACSave->setEnabled(false);
                }
                else
                {
                    labelNote->setText(tr("Ready"));
                    pBtnACSave->setEnabled(true);
                }

            }

        }
    }
    else if(message.id == ID_SETINCHNNELRANGE)
    {
        QByteArray data = message.data;

        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wAIRRowCount) || (0x20 == (data[10]&0x20)))
        {
            NoteBox(tr(""),tr("Save AI Range failed."),this,QMessageBox::Information);
            return;
        }

        WORD wRange;
        WORD wControl;
        WORD wPolarity;
        for(int i = 0; i < wCount; i++)
        {
            wRange = MAKEWORD(data[17 + i*6], data[18 + i*6]);
            wControl = MAKEWORD(data[19 + i*6], data[20 + i*6]);
            wPolarity = MAKEWORD(data[21 + i*6], data[22 + i*6]);

            if(wControl>6)
                wControl=6;

            m_ModelAIR->item(i+wStart,3)->setText(QString::number(wRange));

            if (i < wAIRRowCount)
            {
                m_ModelAIR->item(i+wStart,2)->setText(strList_AI_AIRange_Type.at(wControl));
            }

            if((wPolarity == 0) || (wPolarity == 1))
            {
                m_ModelAIR->item(i+wStart,1)->setText(strList_AI_AIRange_Polarity.at(wPolarity));

            }
            else
            {
                m_ModelAIR->item(i+wStart,1)->setText("");

                return;
            }
        }


        NoteBox(tr(""),tr("Save AI Range successfully."),this,QMessageBox::Information);
    }
    else if (message.id == ID_GETCHANNELCHOSE)
    {

        if(!bAnalysisDispFile)
        {
            NoteBox(tr("Warning"), tr("Disp File is Not ready"));
            return;
        }

        QByteArray data = message.data;
        for (int i =0;i< wAIMapRowCount;i++)
        {
            WORD wChannel = MAKEWORD(data[17+i*2],data[18+i*2]);
            if (wChannel==0xFFFF)
            {

                //qDebug()<<wChannel;
                m_ModelAIMap->item(i,3)->setText(strList_AI_AIMap_AI.at(0));
                continue;
            }



            if((wChannel+1)<strList_AI_AIMap_AI.length())
               m_ModelAIMap->item(i,3)->setText(strList_AI_AIMap_AI.at(wChannel+1));

        }
    }
    else if (message.id == ID_SETCHANNELCHOSE)
    {
        QByteArray data = message.data;
        if (0x20 == (data[10]&0x20))
        {
            NoteBox(tr(""),tr("Save failed.Please check."),this,QMessageBox::Information);
            return;
        }

        if(!bAnalysisDispFile)
        {
            NoteBox(tr("Warning"), tr("Disp File is Not ready"));
            return;
        }

        for (int i =0;i<wAIMapRowCount;i++)
        {
            WORD wChannel = MAKEWORD(data[17+i*2],data[18+i*2]);
            int value = strList_AI_AIMap_AI.indexOf(m_ModelAIMap->item(i,3)->text());
            if (wChannel==0xFFFF)
            {
                if (value!=0)
                {
                    return;
                }
                continue;
            }
            else if (wChannel!=0xFFFF)
            {
                if (value !=wChannel+1)
                {
                    return;
                }
            }
        }
        QMessageBox messagea(QMessageBox::NoIcon, "Warning", tr("The Channel Changed Successfully.You can restart the device now or manually later.Reboot now?"), QMessageBox::Yes | QMessageBox::No, NULL);
        ((MainWindow*)(pKeyviaMainWindow))->appendMessageBoxSlot(&messagea);
        messagea.button(QMessageBox::Yes)->setText(tr("Yes"));
        messagea.button(QMessageBox::No)->setText(tr("No"));
        if(messagea.exec() != QMessageBox::Yes)
        {
            return;
        }

        TRXMessage message;
        message.type = 0;
        message.id = ID_MODULERESET;
        message.data[0] = 0;
        emit sendInMessage(message);

    }
    else if(message.id == ID_GETINCHNNELMANUAL)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != wMCRowCount) || (0x20 == (data[10]&0x20)))
        {
            return;
        }

        long lLPValue;
        WORD wFullValue;
        QModelIndex s;
        for(int i = 0; i < wCount; i++)
        {


            memcpy(&lLPValue, data.data()+17+i*6, 4);
            wFullValue = MAKEWORD(data[21 + i*6], data[22 + i*6]);

            s = m_ModelMC->index(i,2,QModelIndex());
            m_ModelMC->setData(s,QString::number(lLPValue));

            s = m_ModelMC->index(i,3,QModelIndex());
            m_ModelMC->setData(s,QString::number(wFullValue));

        }

        if(currentUserType >= AdvancedUser)
        {
        }

    }
    else if(message.id == ID_SETINCHNNELMANUAL)
    {
        QByteArray data = message.data;

        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        //qDebug()<<wCount<<wMCRowCount;

        if ((wStart != 0)|| (wCount != wMCRowCount) || (0x20 == (data[10]&0x20)))
        {
            NoteBox(tr(""),tr("Save failed.Please check."),this,QMessageBox::Information);
            return;
        }

         NoteBox(tr(""),tr("Save successfully."),this,QMessageBox::Information);

         on_pBtnMCRefresh_clicked();

    }
    else if(message.id == ID_GETINCHNNELSOURCE)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != 3) || (0x20 == (data[10]&0x20)))
        {

            return;
        }
        DWORD value;
        value =  MAKEDWORD(MAKEWORD(data[17],data[18]), MAKEWORD(data[19],data[20]));
        if (SOURCEVALIED == value)
            source1Com->setCurrentIndex(0);
        else
            source1Com->setCurrentIndex(1);

        value =  MAKEDWORD(MAKEWORD(data[21],data[22]), MAKEWORD(data[23],data[24]));
        if (SOURCEVALIED == value)
            source2Com->setCurrentIndex(0);
        else
            source2Com->setCurrentIndex(1);

        value =  MAKEDWORD(MAKEWORD(data[25],data[26]), MAKEWORD(data[27],data[28]));
        if (SOURCEVALIED == value)
            source3Com->setCurrentIndex(0);
        else
            source3Com->setCurrentIndex(1);

        if(currentUserType >= AdvancedUser)
        {
        }

    }
    else if(message.id == ID_SETINCHNNELSOURCE)
    {
        QByteArray data = message.data;

        if ((0x20 == (data[10]&0x20)))
        {
            return;
        }
    }
    else if(message.id == ID_GETCFG)
    {
        QByteArray data = message.data;
        DWORD  dwCfgValue;
        int i = 0;
        for(; i < wACCfgItemCount; i++)
        {
            memcpy(&dwCfgValue, data.data()+ 15 + 4 *i, 4);
            if ((dwCfgValue | 0x00000000)!= 0x00000000)
            {
                isACOnCfg = true;
                break;
            }
        }

        if (i == wACCfgItemCount)
        {
            isACOnCfg = false;
        }

        if (true == isACOnCfg)
        {
            labelNote->setText(tr("Please disable all the protective functions first."));
            pBtnACSave->setEnabled(false);
        }
        else
        {
            labelNote->setText(tr("Ready"));
            pBtnACSave->setEnabled(true);
        }
    }
    else if(message.id == ID_GETINCHNNELSOURCE)
    {
        QByteArray data = message.data;
        WORD wStart = MAKEWORD(data[13], data[14]);
        WORD wCount = MAKEWORD(data[15], data[16]);

        if ((wStart != 0)|| (wCount != 3) || (0x20 == (data[10]&0x20)))
        {
            labelNote->setText(tr("Read input source  status failed."));
            return;
        }
        DWORD value;
        value =  MAKEDWORD(MAKEWORD(data[17],data[18]), MAKEWORD(data[19],data[20]));
        if (SOURCEVALIED == value)
            wACSourceState[0] = 1;
        else
            wACSourceState[0] = 0;

        value =  MAKEDWORD(MAKEWORD(data[21],data[22]), MAKEWORD(data[23],data[24]));
        if (SOURCEVALIED == value)
            wACSourceState[1] = 1;
        else
            wACSourceState[1] = 0;

        value =  MAKEDWORD(MAKEWORD(data[25],data[26]), MAKEWORD(data[27],data[28]));
        if (SOURCEVALIED == value)
            wACSourceState[2] = 1;
        else
            wACSourceState[2] = 0;

        int currentIndex = pComACType->currentIndex();

        if (0 == currentIndex)
        {
            if (wACSourceState[0] == 0)
            {
                labelNote->setText(tr("Current loop is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
        else if (1 == currentIndex)
        {
            if (wACSourceState[1] == 0)
            {
                labelNote->setText(tr("Fiber 1 is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
        else if (2 == currentIndex)
        {
            if (wACSourceState[2] == 0)
            {
                labelNote->setText(tr("Fiber 2 is invalid,calibration failed."));
            }
            else
            {
                pBtnACSave->setEnabled(true);
                labelNote->setText(tr("Calibration can't be canceled once start."));
            }
        }
    }
    else if(message.id == ID_CALIBRCHNNELAUTO)
    {
        QByteArray data = message.data;

        if (0x20 == (data[10]&0x20))
        {
            labelNote->setText(tr("Calibration failed."));
            pBtnACSave->setEnabled(true);
        }
        else
        {
            labelNote->setText(tr("Calibration successfully."));
            pBtnACSave->setEnabled(true);
        }
    }


}
/*********************************************************************************************
*函数名 : on_EnterKeyPressed
*函数功能描述 : 回车键处理函数，连接到AITable、MCTable、AIMapTable三个表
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
void  KeyviaAnalogInput2Widget::on_EnterKeyPressed()
{

    if(bFinishLoadWidget)
    {
        if(AIRTable->hasFocus())
            emit AIRTable->edit(
                    AIRTable->selectionModel()->currentIndex());
        else if(AIMapTable->hasFocus())
            emit AIMapTable->edit(
                    AIMapTable->selectionModel()->currentIndex());
        else if(MCTable->hasFocus())
            emit MCTable->edit(
                    MCTable->selectionModel()->currentIndex());
    }



}
/*********************************************************************************************
*函数名 : eventFilter
*函数功能描述 : TAB键处理函数，当按tab键时，强制焦点转移到按钮或者表格，而不是在表格内轮转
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
bool KeyviaAnalogInput2Widget::eventFilter(QObject *obj, QEvent *event)
{


    if(!bFinishLoadWidget)
        return QWidget::eventFilter(obj,event);

    if(
            obj == AIRTable
            || obj == MCTable
            || obj == AIMapTable)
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

                if(AIRTable->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_ModelAIR->index(0,1,QModelIndex());
                        AIRTable->setCurrentIndex(s);
                        AIRTable->selectRow(AIRTable->currentIndex().row());
                        return true;
                    }else
                    {
                        bFocusInTable=false;
                        AIRTable->clearSelection();
                        pBtnAIRSave->setFocus();
                        return true;
                    }
                    return true;
                }
                else if(MCTable->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_ModelMC->index(0,1,QModelIndex());
                        MCTable->setCurrentIndex(s);
                        MCTable->selectRow(MCTable->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInTable=false;
                        MCTable->clearSelection();
                        pBtnMCSave->setFocus();
                        return true;
                    }
                    return true;
                }
                else if(AIMapTable->hasFocus())
                {
                    if(bFocusInTable)
                    {
                        bFocusInTable=false;
                        QModelIndex s;
                        s = m_ModelAIMap->index(0,1,QModelIndex());
                        AIMapTable->setCurrentIndex(s);
                        AIMapTable->selectRow(AIMapTable->currentIndex().row());
                        return true;
                    }else
                    {

                        bFocusInTable=false;
                        AIMapTable->clearSelection();
                        pBtnAIMapSave->setFocus();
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
*函数名 : keyReleaseEvent
*函数功能描述 : 回车键处理函数，当按回车键时，强制进入对应的表格项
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
void  KeyviaAnalogInput2Widget::keyReleaseEvent(QKeyEvent *event)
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
     {
#if 1
         if(bFinishLoadWidget)
         {

             if(AIRTable->hasFocus())
                 emit AIRTable->clicked(
                         AIRTable->selectionModel()->currentIndex());
             else if(AIMapTable->hasFocus())
                 emit AIMapTable->clicked(
                         AIMapTable->selectionModel()->currentIndex());
             else if(MCTable->hasFocus())
                 emit MCTable->clicked(
                         MCTable->selectionModel()->currentIndex());
         }
#endif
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
