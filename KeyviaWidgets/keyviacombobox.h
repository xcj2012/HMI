#ifndef KEYVIACOMBOBOX_H
#define KEYVIACOMBOBOX_H

#include <QComboBox>
#include <QtWidgets>
#include <global/global.h>

#define KEYVIACOMBOBOX_DEBUG 0
class global;

class KeyviaComboBoxList : public QComboBox
{

    Q_OBJECT

public:
    explicit KeyviaComboBoxList(QWidget *parent = 0);

signals:

public slots:

public:
    virtual void  mousePressEvent(QMouseEvent *e);

};
class KeyviaComboBox : public QComboBox
{
    Q_OBJECT

public:
//定义屏幕旋转方向
enum WIDGETROT
{
    WIDGETROT0 = 0,             //不旋转
    WIDGETROT90,                //旋转90
    WIDGETROT180,               //旋转180
    WIDGETROT270,               //旋转270
};
public:
    explicit KeyviaComboBox(QWidget *parent = 0); //父控件于位置基控件同
    KeyviaComboBoxList *list;
    WIDGETROT rot;
    /*static */bool first;
public:
    void  setRot(WIDGETROT windowrot);
    virtual void  addItem(const QString & text, const QVariant & userData = QVariant());
    virtual void  addItem(const QIcon & icon, const QString & text, const QVariant & userData = QVariant());
    virtual void  addItems(const QStringList & texts);
    virtual void  insertItem(int index, const QString & text, const QVariant & userData = QVariant());
    virtual void  insertItem(int index, const QIcon & icon, const QString & text, const QVariant & userData = QVariant());
    virtual void  insertItems(int index, const QStringList & list);

    virtual void  insertSeparator(int index);
    virtual void  removeItem(int index);

    virtual void  setCompleter(QCompleter * completer);
    virtual void  setDuplicatesEnabled(bool enable);
    virtual void  setEditable(bool editable);
    virtual void  setFrame(bool);
    virtual void  setIconSize(const QSize & size);
    virtual void  setInsertPolicy(InsertPolicy policy);
    virtual void  setItemData(int index, const QVariant & value, int role = Qt::UserRole);
    virtual void  setItemDelegate(QAbstractItemDelegate * delegate);
    virtual void  setItemIcon(int index, const QIcon & icon);
    virtual void  setItemText(int index, const QString & text);
    virtual void  setLineEdit(QLineEdit * edit);
    virtual void  setMaxCount(int max);
    virtual void  setMaxVisibleItems(int maxItems);
    virtual void  setMinimumContentsLength(int characters);
    virtual void  setModel(QAbstractItemModel * model);
    virtual void  setModelColumn(int visibleColumn);
    virtual void  setRootModelIndex(const QModelIndex & index);
    virtual void  setSizeAdjustPolicy(SizeAdjustPolicy policy);
    virtual void  setValidator(const QValidator * validator);
    virtual void  setView(QAbstractItemView * itemView);

    virtual void  clear();

protected:
    //设置列表框的位置在lineedit下方
    void  setListGeometry();
    virtual void  resizeEvent(QResizeEvent *e);
    virtual void  moveEvent(QMoveEvent *);
    virtual void  mousePressEvent(QMouseEvent *e);
private:
    QWidget * basicparent;
signals:
    void  clicked();
public slots:
    virtual void  showPopup();
    virtual void  hidePopup();

};

#endif // KEYVIACOMBOBOX_H
