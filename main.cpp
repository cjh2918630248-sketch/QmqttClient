#include "mainwidget.h"
#include "appstylesheet.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    AppStyleSheet::Apply(a);

    MainWidget w;
    w.resize(880, 660);
    w.show();
    return QApplication::exec();
}
