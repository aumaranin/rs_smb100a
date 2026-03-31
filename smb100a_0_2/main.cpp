#include "smb100agui.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    Smb100AGui w;
    w.show();
    return a.exec();
}
