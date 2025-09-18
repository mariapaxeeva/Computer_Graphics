#ifndef MODEL_MAIN_H
#define MODEL_MAIN_H

#include <QMainWindow>
#include "model_view.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Model_main;
}
QT_END_NAMESPACE

class Model_main : public QMainWindow
{
    Q_OBJECT

public:
    Model_main(QWidget *parent = nullptr);
    ~Model_main();

private:
    Ui::Model_main *ui;
    ModelView *modelView;
};
#endif // MODEL_MAIN_H
