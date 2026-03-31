#ifndef LOGFORM_H
#define LOGFORM_H

#include <QWidget>
#include <QObject>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QApplication>

namespace Ui {
class LogForm;
}

class Log : public QObject
{
    Q_OBJECT
public:
    explicit Log(QObject *parent = nullptr);
    ~Log();

    QFile logFile;

    void logMessage(const QString &message);

signals:

public slots:
};

class LogForm : public QWidget
{
    Q_OBJECT

public:
    explicit LogForm(QWidget *parent = nullptr);
    ~LogForm();
    Log log;
    void addMessage(const QString &message);

private slots:
    void on_clear_BTN_clicked();

    void on_exit_BTN_clicked();

private:
    Ui::LogForm *ui;

};

#endif // LOGFORM_H
