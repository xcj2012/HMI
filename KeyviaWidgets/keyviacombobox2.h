#ifndef KEYVIACOMBOBOX2_H
#define KEYVIACOMBOBOX2_H
#include <QComboBox>
//#include <QtWidgets>
class KeyviaComboBox2 : public QComboBox
{
    Q_OBJECT
public:
    explicit KeyviaComboBox2(QWidget *parent = 0); //父控件于位置基控件同


protected:
    virtual void  mousePressEvent(QMouseEvent *e);



signals:
    void  clicked();
public slots:

};

#endif // KEYVIACOMBOBOX2_H
