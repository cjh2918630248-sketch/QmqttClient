#ifndef APPSTYLESHEET_H
#define APPSTYLESHEET_H

#include <QApplication>
#include <QString>

class AppStyleSheet
{
public:
    static void Apply(QApplication &app, qreal scale = 1.0);
    static QString StyleSheet(qreal scale = 1.0);
};

#endif
