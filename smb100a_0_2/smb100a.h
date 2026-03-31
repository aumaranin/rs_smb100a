#ifndef SMB100A_H
#define SMB100A_H

#include <QObject>
#include <QTcpSocket>

const int TIMEOUT = 10000;

class Smb100A : public QObject {
    Q_OBJECT
    QTcpSocket socket;

public:
    enum GEN_SHAPE {SIN = 0, SQU = 1};
    enum MOD_TYPE {AM = 0, FM = 1, PM = 2};
    enum MOD_SOURCE {INT = 0, EXT = 1, INT_EXT = 2};
    enum MOD_MODE {NORM = 0, LNO = 1, HDEV = 2};

    struct GenSettings {
        int state;
        double voltage;
        GEN_SHAPE shape;
        long long freq;
    };

    struct ModSettings {
        int amState;
        int fmState;
        int pmState;
        MOD_SOURCE amSource;
        int amDepth;
        MOD_SOURCE fmSource;
        MOD_MODE fmMode;
        long long fmDev;
        MOD_SOURCE pmSource;
        MOD_MODE pmMode;
        double pmDev;
    };

    struct RfSettings {
        int state;
        long long freq;
        double level;
    };

    QString tcpAddress, tcpPort;
    QString vendor, instrumentModel, instrumentSerial, instrumentFirmware;
    explicit Smb100A(QObject *parent = nullptr);
    void connectInstrument();
    QString identification();
    QString selftest();
    QString reset();
    QString getSystemMessages();
    QString getErrors();
    QString getGenParams(Smb100A::GenSettings& genSettings);
    QString getModParams(Smb100A::ModSettings& modSettings);
    QString getRfParams(Smb100A::RfSettings& rfSettings);
    QString setGenParams(const GenSettings genSettings);
    QString setModParams(Smb100A::ModSettings& modSettings);
    QString setRfParams(const Smb100A::RfSettings rfSettings);
    QString genState(bool state);
    QString modState(bool state, MOD_TYPE type);
    QString rfState(bool state);

    void writeData(const QString& request);
    QString readData(int timeout = TIMEOUT);

signals:

};

#endif // SMB100A_H
