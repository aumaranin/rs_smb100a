#include "logform.h"
#include "ui_logform.h"

LogForm::LogForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::LogForm)
{
    ui->setupUi(this);
}

LogForm::~LogForm()
{
    delete ui;
}

void LogForm::addMessage(const QString &message)
{
    log.logMessage(message);
    ui->logTable_TE->append(QDate::currentDate().toString("yyyy.MM.dd") + QString(" ") + QTime::currentTime().toString("hh:mm:ss") + " : " + message);
}

void LogForm::on_clear_BTN_clicked()
{
    ui->logTable_TE->clear();
}

void LogForm::on_exit_BTN_clicked()
{
    hide();
}

Log::Log(QObject *parent) : QObject(parent)
{
    QString prevDir = QDir::currentPath();
    QDir::setCurrent(QApplication::applicationDirPath());
    QDir().mkdir("logs");
#ifdef _WIN32
    QString fileName = QApplication::applicationDirPath() + QString("\\logs\\") + QDate::currentDate().toString("yyyy.MM.dd") + "_" + QTime::currentTime().toString("hh-mm-ss") + QString(".txt");
#elif __linux__
    QString fileName = QApplication::applicationDirPath() + QString("/logs/") + QDate::currentDate().toString("yyyy.MM.dd") + "_" + QTime::currentTime().toString("hh-mm-ss") + QString(".txt");
#endif
    logFile.setFileName(fileName);
    QDir::setCurrent(prevDir);
}

Log::~Log()
{
}

void Log::logMessage(const QString &message)
{
    logFile.open(QIODevice::Append);
    QByteArray m = (QDate::currentDate().toString("yyyy.MM.dd") + QString(" ") + QTime::currentTime().toString("hh:mm:ss") + " : " + message).toUtf8() + "\n";
    logFile.write(m);
    logFile.close();
}
