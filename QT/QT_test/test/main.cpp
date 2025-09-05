#include "mainwindow.h"
#include <QtCore>
#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QtSql>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QTranslator translator;
    const QStringList uiLanguages = QLocale::system().uiLanguages();
    for (const QString &locale : uiLanguages) {
        const QString baseName = "test_" + QLocale(locale).name();
        if (translator.load(":/i18n/" + baseName)) {
            a.installTranslator(&translator);
            break;
        }
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setHostName("127.0.0.1");
    db.setPort(3306);
    db.setDatabaseName("2");
    db.setUserName("root");
    db.setPassword("root");
    bool ok = db.open();
    if (ok){
        qDebug()<<"success"<<db.lastError().text();
    }
    else {
        qDebug()<<"error open database because"<<db.lastError().text();
    }

    MainWindow w;
    w.show();

    return a.exec();
}
