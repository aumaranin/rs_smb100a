#include "smb100agui.h"
#include "ui_smb100agui.h"
#include <QMessageBox>
#include <QDebug>
#include <QTimer>

const QString STATUS_OK = R"(0,"No error")";

Smb100AGui::Smb100AGui(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Smb100AGui) {
    ui->setupUi(this);
    connect(ui->info_BTN, &QAction::triggered, &infoGui, &InfoGui::show);
    connect(ui->log_BTN, &QAction::triggered, &logForm, &LogForm::show);
}

void Smb100AGui::updateGenParams(){
    Smb100A::GenSettings genSettings;
    QString status = instrument.getGenParams(genSettings);
    if (status == STATUS_OK) {
        ui->gen_GRP->setChecked(genSettings.state);
        ui->genVoltage_DSB->setValue(genSettings.voltage);
        ui->genFreq_DSB->setValue(genSettings.freq);
        ui->genFreqU_CB->setCurrentIndex(0);
        ui->genShape_CB->setCurrentIndex(genSettings.shape);
    } else {
        QString message = "Ошибка запроса параметров внутреннего генератора: " + status;
        qDebug() << message;
        logForm.addMessage(message);
        statusBar()->showMessage(message);
    }
}

void Smb100AGui::updateModParams(){
    Smb100A::ModSettings modSettings;
    QString status = instrument.getModParams(modSettings);
    if (status == STATUS_OK) {
        ui->mod_GRP->setChecked(modSettings.amState || modSettings.fmState || modSettings.pmState);
        ui->mod_Tab->setCurrentIndex(modSettings.amState ? 0 : (modSettings.fmState ? 1 : 2));
        ui->modAMSource_CB->setCurrentIndex(modSettings.amSource);
        ui->modAMDepth_SB->setValue(modSettings.amDepth);
        ui->modFMSource_CB->setCurrentIndex(modSettings.fmSource);
        ui->modFMMod_CB->setCurrentIndex(modSettings.fmMode);
        ui->modFMDepth_SB->setValue(modSettings.fmDev);
        ui->modPMSource_CB->setCurrentIndex(modSettings.pmSource);
        ui->modPMMod_CB->setCurrentIndex(modSettings.pmMode);
        ui->modPMDepth_DSB->setValue(modSettings.pmDev);
    } else {
        QString message = "Ошибка запроса параметров модулятора: " + status;
        qDebug() << message;
        logForm.addMessage(message);
        statusBar()->showMessage(message);
    }
}

void Smb100AGui::updateRfParams(){
    Smb100A::RfSettings rfSettings;
    QString status = instrument.getRfParams(rfSettings);
    if (status == STATUS_OK) {
        ui->rf_GRP->setChecked(rfSettings.state);
        ui->rfFreq_DSB->setValue(rfSettings.freq);
        ui->rfFreqU_CB->setCurrentIndex(0);
        ui->rfLevel_DSB->setValue(rfSettings.level);
    } else {
        QString message = "Ошибка запроса параметров RF-выхода: " + status;
        qDebug() << message;
        logForm.addMessage(message);
        statusBar()->showMessage(message);
    }
}

Smb100AGui::~Smb100AGui() {
    delete ui;
}

void Smb100AGui::on_sensorRefresh_BTN_clicked() {
    logForm.addMessage(QString("Нажата кнопка \"%1\".").arg(ui->sensorRefresh_BTN->text()));
    ui->sensorRefresh_BTN->setStyleSheet("");
    instrument.connectInstrument();
    auto idn = instrument.identification();
    if (idn.size()) {
        logForm.addMessage(QString("Устройство обнаружено: %1.").arg(idn.mid(0,idn.size()-1)));
        statusBar()->showMessage(QString("Устройство обнаружено: %1.").arg(idn.mid(0,idn.size()-1)));
        infoGui.setVendor(instrument.vendor);
        infoGui.setModel(instrument.instrumentModel);
        infoGui.setSerial(instrument.instrumentSerial);
        infoGui.setFirmware(instrument.instrumentFirmware);
        infoGui.setAddress(instrument.tcpAddress);
        updateGenParams();
        updateModParams();
        updateRfParams();
    }
    else {
        logForm.addMessage(QString("Устройство по адресу %1 не обнаружено.").arg(instrument.tcpAddress));
        statusBar()->showMessage(QString("Устройство по адресу %1 не обнаружено.").arg(instrument.tcpAddress));
        infoGui.setVendor("---");
        infoGui.setModel("---");
        infoGui.setSerial("---");
        infoGui.setFirmware("---");
        infoGui.setAddress(instrument.tcpAddress);
    }
}

void Smb100AGui::on_checkup_BTN_clicked(){
    logForm.addMessage(QString("Нажата кнопка \"%1\".").arg(ui->checkup_BTN->text()));
    ui->checkup_BTN->setStyleSheet("background-color: #FFFF00");
    statusBar()->showMessage("Запущен самоконтроль. Подождите 60 секунд.");
    QMessageBox::information(this, "Самоконтроль", "Запущен самоконтроль. Подождите 60 секунд.");
    auto response = instrument.selftest();
    if (response == "0") {
        logForm.addMessage("Самоконтроль: успешно завершен.");
        statusBar()->showMessage("Самоконтроль: успешно завершен.");
        ui->checkup_BTN->setStyleSheet("background-color: #00FF00");
        QMessageBox::information(this, "Самоконтроль", "Самоконтроль: успешно завершен.");
    }
    else {
        logForm.addMessage(QString("Самоконтроль:\n%1.").arg(response));
        statusBar()->showMessage(QString("Самоконтроль:\n%1.").arg(response));
        ui->checkup_BTN->setStyleSheet("background-color: #FF0000");
        QMessageBox::critical(this, "Самоконтроль", QString("Самоконтроль:\n%1.").arg(response));
    }
    QString systemMessages = instrument.getSystemMessages();
    logForm.addMessage(QString("Системные сообщения:\n%1").arg(systemMessages));
    QString errors = instrument.getErrors();
    logForm.addMessage(QString("Ошибки:\n%1").arg(errors));
    QTimer::singleShot(10000, [&](){
        ui->checkup_BTN->setStyleSheet("");
    });
}

void Smb100AGui::on_genSave_BTN_clicked() {
    int mul = 1;
    if (ui->genFreqU_CB->currentText() == "Гц")
        mul = 1;
    else if (ui->genFreqU_CB->currentText() == "кГц")
        mul = 1000;
    else if (ui->genFreqU_CB->currentText() == "МГц")
        mul = 1000000;
    else if (ui->genFreqU_CB->currentText() == "ГГц")
        mul = 1000000000;
    Smb100A::GenSettings genSettings;
    genSettings.freq = ui->genFreq_DSB->value() * mul;
    genSettings.voltage = ui->genVoltage_DSB->value();
    genSettings.shape = Smb100A::GEN_SHAPE(ui->genShape_CB->currentIndex());
    auto status = instrument.setGenParams(genSettings);
    updateGenParams();
    instrument.genState(true);
    QString message = (status == STATUS_OK ? "Параметрый внутреннего генератора сохранены." : "Ошибка сохранения параметров внутреннего генератора.");
    statusBar()->showMessage(message);
    message += QString("\nНапряжение: %1\nЧастота: %2 Гц\nФорма: %3").arg(ui->genVoltage_DSB->text()).arg(ui->genFreq_DSB->text()).arg(ui->genShape_CB->currentText());
    logForm.addMessage(message);
    qDebug() << message;
}

void Smb100AGui::on_modSave_BTN_clicked() {
    Smb100A::ModSettings modSettings;
    modSettings.amState = ui->mod_Tab->currentIndex() == 0 ? 1 : 0;
    modSettings.fmState = ui->mod_Tab->currentIndex() == 1 ? 1 : 0;
    modSettings.pmState = ui->mod_Tab->currentIndex() == 2 ? 1 : 0;
    modSettings.amSource = Smb100A::MOD_SOURCE(ui->modAMSource_CB->currentIndex());
    modSettings.amDepth = ui->modAMDepth_SB->value();
    modSettings.fmSource = Smb100A::MOD_SOURCE(ui->modFMSource_CB->currentIndex());
    modSettings.fmMode = Smb100A::MOD_MODE(ui->modFMMod_CB->currentIndex());
    modSettings.fmDev = ui->modFMDepth_SB->value();
    modSettings.pmSource = Smb100A::MOD_SOURCE(ui->modPMSource_CB->currentIndex());
    modSettings.pmMode = Smb100A::MOD_MODE(ui->modPMMod_CB->currentIndex());
    modSettings.pmDev = ui->modPMDepth_DSB->value();
    auto status = instrument.setModParams(modSettings);
    instrument.modState(true, Smb100A::MOD_TYPE(ui->mod_Tab->currentIndex()));
    updateModParams();
    QString message = (status == STATUS_OK ? "Параметрый модулятора сохранены." : "Ошибка сохранения параметров модулятора.");
    statusBar()->showMessage(message);
    if (ui->mod_Tab->currentIndex() == 0)
        message += QString("\nМодуляция: АМ\nИсточник: %1\nГлубина: %2").arg(ui->modAMSource_CB->currentText()).arg(ui->modAMDepth_SB->text());
    else if (ui->mod_Tab->currentIndex() == 1)
        message += QString("\nМодуляция: ЧМ\nИсточник: %1\nРежим: %2\nДевиация: %3").arg(ui->modFMSource_CB->currentText()).arg(ui->modFMMod_CB->currentText()).arg(ui->modFMDepth_SB->text());
    else if (ui->mod_Tab->currentIndex() == 2)
        message += QString("\nМодуляция: ФМ\nИсточник: %1\nРежим: %2\nДевиация: %3").arg(ui->modPMSource_CB->currentText()).arg(ui->modPMMod_CB->currentText()).arg(ui->modPMDepth_DSB->text());
    qDebug() << message;
    logForm.addMessage(message);
}

void Smb100AGui::on_rfSave_BTN_clicked() {
    int mul = 1;
    if (ui->rfFreqU_CB->currentText() == "Гц")
        mul = 1;
    else if (ui->rfFreqU_CB->currentText() == "кГц")
        mul = 1000;
    else if (ui->rfFreqU_CB->currentText() == "МГц")
        mul = 1000000;
    else if (ui->rfFreqU_CB->currentText() == "ГГц")
        mul = 1000000000;
    Smb100A::RfSettings rfSettings;
    rfSettings.freq = ui->rfFreq_DSB->value() * mul;
    rfSettings.level = ui->rfLevel_DSB->value();
    auto status = instrument.setRfParams(rfSettings);
    instrument.rfState(true);
    QString message = (status == STATUS_OK ? "Параметрый RF-выхода сохранены." : "Ошибка сохранения параметров RF-выхода.");
    statusBar()->showMessage(message);
    message += QString("\nЧастота: %1 Гц\nУровень: %2").arg(ui->rfFreq_DSB->text()).arg(ui->rfLevel_DSB->text());
    qDebug() << message;
    logForm.addMessage(message);
    updateRfParams();
}

void Smb100AGui::on_reset_BTN_clicked() {
    auto status = instrument.reset();
    QString message = QString("Сброс параметров: %1.").arg(status == STATUS_OK ? "успешно" : "ошибка");
    qDebug() << message;
    logForm.addMessage(message);
    statusBar()->showMessage(message);
    if (status == STATUS_OK) {
        updateGenParams();
        updateModParams();
        updateRfParams();
    }
}

void Smb100AGui::on_gen_GRP_clicked(bool checked) {
    auto status = instrument.genState(checked);
    QString message = (status == STATUS_OK ? QString("Внутренний генератор: %1.").arg(checked ? "Включен" : "Выключен") : (QString("Ошибка: %1.").arg(status)));
    qDebug() << message;
    logForm.addMessage(message);
    statusBar()->showMessage(message);
}

void Smb100AGui::on_mod_GRP_clicked(bool checked) {
    auto status = instrument.modState(checked, Smb100A::MOD_TYPE(ui->mod_Tab->currentIndex()));
    QString message = (status == STATUS_OK ? QString("Модулятор: %1.").arg(checked ? "Включен" : "Выключен") : (QString("Ошибка: %1.").arg(status)));
    qDebug() << message;
    logForm.addMessage(message);
    statusBar()->showMessage(message);
}

void Smb100AGui::on_rf_GRP_clicked(bool checked) {
    auto status = instrument.rfState(checked);
    QString message = (status == STATUS_OK ? QString("RF-выход: %1.").arg(checked ? "Включен" : "Выключен") : (QString("Ошибка: %1.").arg(status)));
    qDebug() << message;
    logForm.addMessage(message);
    statusBar()->showMessage(message);
}
