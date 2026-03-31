#ifndef SMB100AGUI_H
#define SMB100AGUI_H

#include <QMainWindow>
#include <smb100a.h>
#include <logform.h>
#include <infogui.h>

QT_BEGIN_NAMESPACE
namespace Ui { class Smb100AGui; }
QT_END_NAMESPACE

class Smb100AGui : public QMainWindow {
    Q_OBJECT
    Smb100A instrument;

public:
    InfoGui infoGui;
    LogForm logForm;
    Smb100AGui(QWidget *parent = nullptr);
    void updateGenParams();
    void updateModParams();
    void updateRfParams();
    ~Smb100AGui();

private slots:
    void on_sensorRefresh_BTN_clicked();
    void on_checkup_BTN_clicked();
    void on_genSave_BTN_clicked();
    void on_modSave_BTN_clicked();
    void on_rfSave_BTN_clicked();
    void on_gen_GRP_clicked(bool checked);
    void on_mod_GRP_clicked(bool checked);
    void on_rf_GRP_clicked(bool checked);
    void on_reset_BTN_clicked();

private:
    Ui::Smb100AGui *ui;

protected:
    void closeEvent(QCloseEvent *) {exit(EXIT_SUCCESS);}
};
#endif // SMB100AGUI_H
