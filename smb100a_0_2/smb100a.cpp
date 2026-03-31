#include "smb100a.h"
#include <QFile>
#include <QJsonObject>
#include <QJsonDocument>

Smb100A::Smb100A(QObject *parent)
    : QObject{parent} {
    QFile settingsFile(":/settings.json");
    if (settingsFile.open(QIODevice::ReadOnly)) {
        QJsonObject jobj = QJsonDocument::fromJson(settingsFile.readAll()).object();
        settingsFile.close();
        tcpAddress = jobj["address"].toString();
        tcpPort = jobj["port"].toString();
    } else {
        qDebug() << "Файл \"settings.json\" не найден.";
        exit(EXIT_FAILURE);
    }
}

void Smb100A::connectInstrument() {
    socket.connectToHost(tcpAddress, tcpPort.toInt());
    socket.waitForConnected(TIMEOUT);
}

QString Smb100A::identification() {
    QString request = "*IDN?\n";
    QString response;
    writeData(request);
    response = readData();
    QStringList ll = response.split(",");
    if (ll.size() == 4) {
        vendor =  ll[0];
        instrumentModel =  ll[1];
        instrumentSerial =  ll[2];
        instrumentFirmware =  ll[3].mid(0, ll[3].size() - 1);
    }
    else {
        vendor =  "---";
        instrumentModel =  "---";
        instrumentSerial =  "---";
        instrumentFirmware =  "---";
    }
    return response;
}

QString Smb100A::selftest() {
    QString request = "*TST?\n";
    writeData(request);
    QString response = readData(60000);
    return response;
}

QString Smb100A::reset() {
    QString request = "SYST:PRES; *WAI\n";
    writeData(request);
    request = "SYST:ERR:ALL?\n";
    writeData(request);
    QString response = readData();
    return response;
}

QString Smb100A::getSystemMessages() {
    writeData("SYSTem:SERRor?\n");
    QString response = readData();
    return response;
}

QString Smb100A::getErrors() {
    writeData("SYSTem:ERRor:ALL?\n");
    QString response = readData();
    return response;
}

QString Smb100A::getGenParams(GenSettings& genSettings) {
    writeData("SOUR:LFO:STAT?; *WAI; SOUR:LFO:VOLT?; *WAI; SOUR:LFO:FREQ?; *WAI; SOUR:LFO:SHAP?; *WAI; SYST:ERR:ALL?\n");
    QString response = readData();
    QStringList ll = response.split(";");
    genSettings.state = ll.at(0).toInt();
    genSettings.voltage = ll.at(1).toDouble();
    genSettings.freq = ll.at(2).toLongLong();
    genSettings.shape = Smb100A::GEN_SHAPE(ll.at(3) == "SINE" ? GEN_SHAPE::SIN : GEN_SHAPE::SQU);
    QString status = ll.at(4);
    return status;
}

QString Smb100A::getModParams(Smb100A::ModSettings& modSettings) {
    writeData("SOUR:AM:STAT?; *WAI; SOUR:FM:STAT?; *WAI; SOUR:PM:STAT?; *WAI; SOUR:AM:SOUR?; *WAI; SOUR:AM:DEPT?; *WAI; SOUR:FM:SOUR?; *WAI; SOUR:FM:MODE?; *WAI; SOUR:FM:DEV?; *WAI; SOUR:PM:SOUR?; *WAI; SOUR:PM:MODE?; *WAI; SOUR:PM:DEV?; *WAI; SYST:ERR:ALL?\n");
    QString response = readData();
    QStringList ll = response.split(";");
    modSettings.amState = ll.at(0).toInt();
    modSettings.fmState = ll.at(1).toInt();
    modSettings.pmState = ll.at(2).toInt();
    modSettings.amSource = MOD_SOURCE(ll.at(3) == "INT" ? INT : (ll.at(3) == "EXT" ? EXT : INT_EXT));
    modSettings.amDepth = ll.at(4).toInt();
    modSettings.fmSource = MOD_SOURCE(ll.at(5) == "INT" ? INT : (ll.at(5) == "EXT" ? EXT : INT_EXT));
    modSettings.fmMode = MOD_MODE(ll.at(6) == "NORM" ? NORM : (ll.at(6) == "LNO" ? LNO : HDEV));
    modSettings.fmDev = ll.at(7).toLongLong();
    modSettings.pmSource = MOD_SOURCE(ll.at(8) == "INT" ? INT : (ll.at(8) == "EXT" ? EXT : INT_EXT));
    modSettings.pmMode = MOD_MODE(ll.at(9) == "NORM" ? NORM : (ll.at(9) == "LNO" ? LNO : HDEV));
    modSettings.pmDev = ll.at(10).toDouble();
    QString status = ll.at(11);
    return status;
}

QString Smb100A::getRfParams(Smb100A::RfSettings& rfSettings) {
    writeData("OUTP:STAT?; *WAI; SOUR:FREQ?; *WAI; SOUR:POW:LEV:IMM:AMPL?; *WAI; SYST:ERR:ALL?\n");
    QString response = readData();
    QStringList ll = response.split(";");
    rfSettings.state = ll.at(0).toInt();
    rfSettings.freq = ll.at(1).toLongLong();
    rfSettings.level = ll.at(2).toDouble();
    QString status = ll.at(3);
    return status;
}

QString Smb100A::setGenParams(const GenSettings genSettings) {
    writeData(QString("SOUR:LFO:VOLT %1; *WAI; SOUR:LFO:SHAP %2; *WAI; SOUR:LFO:FREQ %3; *WAI; SYST:ERR:ALL?\n").arg(genSettings.voltage).arg(genSettings.shape == SIN ? "SINE" : "SQU").arg(genSettings.freq));
    QString response = readData();
    return response;
}

QString Smb100A::setModParams(Smb100A::ModSettings& modSettings) {
    if (modSettings.amState) {
        writeData(QString("SOUR:AM:SOUR %1; *WAI; SOUR:AM:DEPT %2; *WAI; SYST:ERR:ALL?\n").arg(modSettings.amSource == INT ? "INT" : modSettings.amSource == EXT ? "EXT" : "INT,EXT").arg(modSettings.amDepth));
    } else if (modSettings.fmState) {
        writeData(QString("SOUR:FM:SOUR %1; *WAI; SOUR:FM:MODE %2; *WAI; SOUR:FM:DEV %3; *WAI; SYST:ERR:ALL?\n").arg(modSettings.fmSource == INT ? "INT" : (modSettings.fmSource == EXT ? "EXT" : "INT,EXT")).arg(modSettings.fmMode == NORM ? "NORM" : (modSettings.fmMode == LNO ? "LNO" : "HDEV")).arg(modSettings.fmDev));
    } else if (modSettings.pmState) {
        writeData(QString("SOUR:PM:SOUR %1; *WAI; SOUR:PM:MODE %2; *WAI; SOUR:PM:DEV %3; *WAI; SYST:ERR:ALL?\n").arg(modSettings.pmSource == INT ? "INT" : (modSettings.pmSource == EXT ? "EXT" : "INT,EXT")).arg(modSettings.pmMode == NORM ? "NORM" : (modSettings.pmMode == LNO ? "LNO" : "HDEV")).arg(modSettings.pmDev));
    }
    QString response = readData();
    return response;
}

QString Smb100A::setRfParams(const Smb100A::RfSettings rfSettings) {
    writeData(QString("SOUR:FREQ %1; *WAI; SOUR:POW:LEV:IMM:AMPL %2; *WAI; SYST:ERR:ALL?\n").arg(rfSettings.freq).arg(rfSettings.level));
    QString response = readData();
    return response;
}

QString Smb100A::genState(bool state) {
    writeData(QString("SOUR:LFO:STAT %1; *WAI; SYST:ERR:ALL?\n").arg(state ? "1" : "0"));
    QString response = readData();
    return response;
}

QString Smb100A::modState(bool state, MOD_TYPE type) {
    writeData(QString("SOUR:MOD:ALL:STAT 0; *WAI; SOUR:%1:STAT %2; *WAI; SYST:ERR:ALL?\n").arg(type == AM ? "AM" : (type == FM ? "FM" : "PM")).arg(state ? "1" : "0"));
    QString response = readData();
    return response;
}

QString Smb100A::rfState(bool state) {
    writeData(QString("OUTP:STAT %1; *WAI; SYST:ERR:ALL?\n").arg(state ? "1" : "0"));
    QString response = readData();
    return response;
}

void Smb100A::writeData(const QString &request) {
    if (socket.state() == QAbstractSocket::ConnectedState) {
        socket.write(request.toUtf8());
        socket.waitForBytesWritten(TIMEOUT);
    }
}

QString Smb100A::readData(int timeout) {
    socket.waitForReadyRead(timeout);
    QByteArray reply;
    if (socket.state() == QAbstractSocket::ConnectedState)
        reply = socket.readAll().trimmed();
    return reply;
}
