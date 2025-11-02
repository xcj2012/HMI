#ifndef SAVEFORM_H
#define SAVEFORM_H

#include <QWidget>

namespace Ui {
class SaveForm;
}

class SaveForm : public QWidget
{
    Q_OBJECT

public:
    explicit SaveForm(QWidget *parent = 0);
    ~SaveForm();

private:
    Ui::SaveForm *ui;
};

#endif // SAVEFORM_H
