#ifndef INFOGUI_H
#define INFOGUI_H

#include <QWidget>

namespace Ui {
class InfoGui;
}

class InfoGui : public QWidget
{
    Q_OBJECT

public:
    explicit InfoGui(QWidget *parent = nullptr);
    ~InfoGui();
    void setAddress(const QString &address);
    void setIdentification(const QString &identification);
    void setVendor(const QString& vendor);
    void setModel(const QString& model);
    void setSerial(const QString& serial);
    void setFirmware(const QString& firmware);

private:
    Ui::InfoGui *ui;
};

#endif // INFOGUI_H
