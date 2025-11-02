/*************************************************************************
*
*   文件名称：keyviacombobox
*
*
*   软件模块：没有使用此文件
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
#include "keyviacombobox.h"
#include "keyviatablewidget.h"
KeyviaComboBoxList::KeyviaComboBoxList(QWidget *parent) :
    QComboBox(parent)
{


}
void  KeyviaComboBoxList::mousePressEvent(QMouseEvent *e)
{
    QComboBox::mousePressEvent(e);
}
KeyviaComboBox::KeyviaComboBox(QWidget *parent) :
    QComboBox(parent)
{
    list = new KeyviaComboBoxList(parent);
#if KEYVIACOMBOBOX_DEBUG
    list->setVisible(true);
#else
    list->setVisible(false);
#endif

    basicparent = parent;
    rot = KeyviaComboBox::WIDGETROT0; //默认不旋转
    first = true;

    connect(list,SIGNAL(activated(int)),this,SLOT(setCurrentIndex(int)));
    connect(this,SIGNAL(activated(int)),list,SLOT(setCurrentIndex(int)));
    connect(list,SIGNAL(activated(QString)),this,SLOT(setCurrentText(QString)));
    connect(this,SIGNAL(activated(QString)),list,SLOT(setCurrentText(QString)));
    connect(this,SIGNAL(currentIndexChanged(int)),list,SIGNAL(currentIndexChanged(int)));
}

/***********************************************************************************************
*函数名 : setRot
*函数功能描述 : 传递给控件界面旋转的方向
*函数参数 : windowrot 类型WIDGETROT，即旋转的角度0,90,180,270
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.15
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/

void  KeyviaComboBox::setRot(WIDGETROT windowrot)
{

    rot = windowrot;
    //重新绘制摆放列表位置
    setListGeometry();
}
/***********************************************************************************************
*函数名 : resizeEvent
*函数功能描述 : 重定义resize事件,list随title变化
*函数参数 : QResizeEvent *e
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.15
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaComboBox::resizeEvent(QResizeEvent *e)
{
    QComboBox::resizeEvent(e);
    list->resize(this->size());
}
void  KeyviaComboBox::addItem(const QString & text, const QVariant & userData )
{
    QComboBox::addItem(text,userData);
    list->addItem(text,userData);
}
void  KeyviaComboBox::addItem(const QIcon & icon, const QString & text, const QVariant & userData )
{
    QComboBox::addItem(icon,text,userData);
    list->addItem(icon,text,userData);
}
void  KeyviaComboBox::addItems(const QStringList &texts)
{
    QComboBox::addItems(texts);
    list->addItems(texts);
}
void  KeyviaComboBox::insertItem(int index, const QString & text, const QVariant & userData)
{
    QComboBox::insertItem(index,text,userData);
    list->insertItem(index,text,userData);
}
void  KeyviaComboBox::insertItem(int index, const QIcon & icon, const QString & text, const QVariant & userData)
{
    QComboBox::insertItem(index,icon,text,userData);
    list->insertItem(index,icon,text,userData);
}
void  KeyviaComboBox::insertItems(int index, const QStringList & list)
{
    QComboBox::insertItems(index,list);
    this->list->insertItems(index,list);
}
void  KeyviaComboBox::insertSeparator(int index)
{
    QComboBox::insertSeparator(index);
    list->insertSeparator(index);
}
void  KeyviaComboBox::removeItem(int index)
{
    QComboBox::removeItem(index);
    list->removeItem(index);
}
void  KeyviaComboBox::setCompleter(QCompleter * completer)
{
    QComboBox::setCompleter(completer);
    list->setCompleter(completer);
}
void  KeyviaComboBox::setDuplicatesEnabled(bool enable)
{
    QComboBox::setDuplicatesEnabled(enable);
    list->setDuplicatesEnabled(enable);
}
void  KeyviaComboBox::setEditable(bool editable)
{
    QComboBox::setEditable(editable);
    list->setEditable(editable);

}
void  KeyviaComboBox::setFrame(bool f)
{
    QComboBox::setFrame(f);
    list->setFrame(f);
}
void  KeyviaComboBox::setIconSize(const QSize & size)
{
    QComboBox::setIconSize(size);
    list->setIconSize(size);
}
void  KeyviaComboBox::setInsertPolicy(InsertPolicy policy)
{
    QComboBox::setInsertPolicy(policy);
    list->setInsertPolicy(policy);
}
void  KeyviaComboBox::setItemData(int index, const QVariant & value, int role)
{
    QComboBox::setItemData(index,value,role);
    list->setItemData(index,value,role);
}
void  KeyviaComboBox::setItemDelegate(QAbstractItemDelegate * delegate)
{
    QComboBox::setItemDelegate(delegate);
    list->setItemDelegate(delegate);
}
void  KeyviaComboBox::setItemIcon(int index, const QIcon & icon)
{
    QComboBox::setItemIcon(index,icon);
    list->setItemIcon(index,icon);
}
void  KeyviaComboBox::setItemText(int index, const QString & text)
{
    QComboBox::setItemText(index,text);
    list->setItemText(index,text);
}
void  KeyviaComboBox::setLineEdit(QLineEdit * edit)
{
    QComboBox::setLineEdit(edit);
    list->setLineEdit(edit);
}
void  KeyviaComboBox::setMaxCount(int max)
{
    QComboBox::setMaxCount(max);
    list->setMaxCount(max);
}
void  KeyviaComboBox::setMaxVisibleItems(int maxItems)
{
    QComboBox::setMaxVisibleItems(maxItems);
    list->setMaxVisibleItems(maxItems);
}
void  KeyviaComboBox::setMinimumContentsLength(int characters)
{
    QComboBox::setMinimumContentsLength(characters);
    list->setMinimumContentsLength(characters);
}
void  KeyviaComboBox::setModel(QAbstractItemModel * model)
{
    QComboBox::setModel(model);
    list->setModel(model);
}
void  KeyviaComboBox::setModelColumn(int visibleColumn)
{
    QComboBox::setModelColumn(visibleColumn);
    list->setModelColumn(visibleColumn);
}
void  KeyviaComboBox::setRootModelIndex(const QModelIndex & index)
{
    QComboBox::setRootModelIndex(index);
    list->setRootModelIndex(index);
}
void  KeyviaComboBox::setSizeAdjustPolicy(SizeAdjustPolicy policy)
{
    QComboBox::setSizeAdjustPolicy(policy);
    list->setSizeAdjustPolicy(policy);
}
void  KeyviaComboBox::setValidator(const QValidator * validator)
{
    QComboBox::setValidator(validator);
    list->setValidator(validator);
}
void  KeyviaComboBox::setView(QAbstractItemView * itemView)
{
    QComboBox::setView(itemView);
    list->setView(itemView);
}
void  KeyviaComboBox::clear()
{
    QComboBox::clear();
    list->clear();
}
/***********************************************************************************************
*函数名 : showPopup
*函数功能描述 : 重定义showPopup槽,不显示title的下拉表，显示list的下拉表
*函数参数 : 无
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.15
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaComboBox::showPopup()
{
#if KEYVIACOMBOBOX_DEBUG
    QComboBox::showPopup();
#endif
    list->showPopup();
}
void  KeyviaComboBox::hidePopup()
{
    QComboBox::hidePopup();
    list->hidePopup();

}
/***********************************************************************************************
*函数名 : moveEvent
*函数功能描述 : 重定义移动事件，在移动时重新定义list位置
*函数参数 : QMoveEvent *e
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.15
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaComboBox::moveEvent(QMoveEvent *e)
{
    QComboBox::moveEvent(e);
    setListGeometry();
}
/***********************************************************************************************
*函数名 : mousePressEvent
*函数功能描述 : 重定义鼠标点击事件
*函数参数 : QMouseEvent *e
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.15
*函数修改日期 : 2018.2.5
*修改人 zjm
*修改原因 :  此处的static变量是针对函数static不是针对对象static
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaComboBox::mousePressEvent(QMouseEvent *e)
{
    //首次点击时设置list的位置
    emit clicked();
    if(first)
    {
        setListGeometry();
        first = false;
    }

    //给列表控件发送鼠标点击消息
#if KEYVIACOMBOBOX_DEBUG
    QComboBox::mousePressEvent(e);
#endif
    list->mousePressEvent(e);
}
/***********************************************************************************************
*函数名 : setListGeometry
*函数功能描述 : 设定下拉列表位置
*函数参数 : NULL
*函数返回值 : void
*作者 : zjm
*函数创建日期 : 2017.12.15
*函数修改日期 : 尚未修改
*修改人 ：尚未修改
*修改原因 :  尚未修改
*版本 : 1.0
*历史版本 : 无
***********************************************************************************************/
void  KeyviaComboBox::setListGeometry()
{

    QPoint title_basicparent; //相对基控件位置
    QPoint title_window; //相对窗口位置
    QPoint list_basicparent;
    QPoint list_window;

    //获取相对父控件位置
    if(basicparent != 0)
        title_basicparent = mapTo(basicparent,QPoint(0,0));//相对基控件的位置
    else
        title_basicparent = pos();

    //获取相对窗口位置
    title_window = title_basicparent;
    KeyviaTableWidget *tablewidget = qobject_cast<KeyviaTableWidget *>(basicparent);
    if(tablewidget != NULL)
    {
        title_window.setX(  title_basicparent.x() + tablewidget->pos().x() );
        title_window.setY(  title_basicparent.y() + tablewidget->pos().y() );
        //title_basicparent = mapTo(basicparent,QPoint(0,0));
    }

    //转换为list的相对窗口位置
    int x = title_window.x();
    int y = title_window.y();

    /*根据转变方向选择坐标变换方式*/
    switch(rot)
        {
    //popview（xp，yp)不在lineedit(x,y)的正下方,对应关系如下
    //旋转90：xp = 2x-y； yp = x + 2y；
    //旋转180：xp = 3x； yp = 3y；
    //旋转270：xp = 2x+y； yp = 2y-x；
    case WIDGETROT180:
        list_window.setX( (x)/3 );
        list_window.setY( (y)/3 );
        break;

    case WIDGETROT90:
        list_window.setX( (2*x+y)/5 );
        list_window.setY( (2*y-x)/5 );
        break;
    case WIDGETROT270:
        list_window.setX( (2*x-y)/5 );
        list_window.setY( (2*y+x)/5 );
        break;
    case WIDGETROT0:
    default:
        list_window.setX(x);
        list_window.setY(y);

    }


    //转换为list相对父窗口位置
    list_basicparent = list_window;

    if(tablewidget != NULL)
    {
        //转换到相对于table位置
        list_basicparent.setX( list_basicparent.x()  - tablewidget->pos().x() ) ;
        list_basicparent.setY( list_basicparent.y()  - tablewidget->pos().y() ) ;
    }

    //设置列表位置
    list->setGeometry(list_basicparent.x(),list_basicparent.y(),width(),height());
}
