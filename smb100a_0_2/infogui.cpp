#include "infogui.h"
#include "ui_infogui.h"

InfoGui::InfoGui(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::InfoGui) {
    ui->setupUi(this);
    QObject::connect(ui->close_BTN, SIGNAL(clicked()), SLOT(close()));
}

InfoGui::~InfoGui() {
    delete ui;
}

void InfoGui::setAddress(const QString &address) {
    ui->address_v_L->setText(address);
}

void InfoGui::setIdentification(const QString &identification) {
    QStringList ll = identification.split(",");
    if (ll.size() == 4) {
        ui->vendor_v_L->setText(ll[0]);
        ui->model_v_L->setText(ll[1]);
        ui->serial_v_L->setText(ll[2]);
        ui->version_HW_v_L->setText(ll[3].mid(0, ll[3].size() - 1));
    }
}

void InfoGui::setVendor(const QString &vendor) {
    ui->vendor_v_L->setText(vendor);
}

void InfoGui::setModel(const QString &model) {
    ui->model_v_L->setText(model);
}

void InfoGui::setSerial(const QString &serial) {
    ui->serial_v_L->setText(serial);
}

void InfoGui::setFirmware(const QString &firmware) {
    ui->version_HW_v_L->setText(firmware);
}
