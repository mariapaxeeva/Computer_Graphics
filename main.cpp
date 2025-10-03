#include "kg2.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    KG2 window;
    window.show();
    return a.exec();
}
