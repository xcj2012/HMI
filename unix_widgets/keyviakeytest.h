#ifndef KEYVIAKEYTEST_H
#define KEYVIAKEYTEST_H

#include <QDialog>
#ifdef Q_OS_WIN
#include <input/input.h>
#else
#include <linux/input.h>
#endif
#include <unistd.h>
namespace Ui {
class KeyviaKeyTest;
}

class KeyviaKeyTest : public QDialog
{
    Q_OBJECT

public:
    explicit KeyviaKeyTest(QWidget *parent = 0);
    ~KeyviaKeyTest();

private:
    Ui::KeyviaKeyTest *ui;

public slots:
    void  receiveKeyEvent(input_event ev);
private slots:
    void  on_pBtn_start_clicked();
    void  on_pBtn_stop_clicked();
public :
signals:
    void  startTest();
    void  stopTest();
};

#endif // KEYVIAKEYTEST_H
