#include <QApplication>
#include <QMainWindow>
#include <QMenuBar>
#include <QDialog>
#include <QFormLayout>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QLocalSocket>
#include <QProcess>
#include <QCoreApplication>
#include <QThread>

static QString exePath(const QString &name) {
    return QCoreApplication::applicationDirPath() + "/" + name;
}

static bool sendCmd(QLocalSocket &sock, const QByteArray &cmd) {
    sock.write(cmd);
    sock.flush();
    if (!sock.waitForReadyRead(5000)) return false;
    return sock.readLine().trimmed() == "OK";
}

static bool sendToObject(const QString &sockName, const QString &exeName, const QByteArray &cmd) {
    {
        QLocalSocket sock;
        sock.connectToServer(sockName);
        if (sock.waitForConnected(400))
            return sendCmd(sock, cmd);
    }
    if (!QProcess::startDetached(exePath(exeName))) return false;
    for (int i = 0; i < 30; i++) {
        QThread::msleep(100);
        QLocalSocket sock;
        sock.connectToServer(sockName);
        if (sock.waitForConnected(300))
            return sendCmd(sock, cmd);
    }
    return false;
}

int main(int argc, char **argv) {
    QApplication app(argc, argv);

    QMainWindow w;
    w.setWindowTitle("Lab6 - менеджер");
    w.move(50, 50); //позиція на екрані

    auto *act = w.menuBar()->addMenu("дії")->addAction("виконати");

    QObject::connect(act, &QAction::triggered, [&]() {
        QDialog dlg(&w);
        dlg.setWindowTitle("параметри");
        auto *lay = new QFormLayout(&dlg);

        QSpinBox sbN; sbN.setRange(2, 1000); sbN.setValue(20);
        QDoubleSpinBox sbMin, sbMax;
        sbMin.setRange(-1e6, 1e6); sbMin.setDecimals(4); sbMin.setValue(-10);
        sbMax.setRange(-1e6, 1e6); sbMax.setDecimals(4); sbMax.setValue(10);

        lay->addRow("n:", &sbN);
        lay->addRow("Min:", &sbMin);
        lay->addRow("Max:", &sbMax);

        auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        lay->addRow(box);
        QObject::connect(box, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
        QObject::connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
        if (dlg.exec() != QDialog::Accepted) return;

        QByteArray cmd = "RUN " + QByteArray::number(sbN.value()) + " "
                       + QByteArray::number(sbMin.value(), 'f', 6) + " "
                       + QByteArray::number(sbMax.value(), 'f', 6) + "\n";

        if (!sendToObject("lab6_object2", "Object2", cmd)) {
            QMessageBox::warning(&w, "помилка", "не вдалося зв'язатися з Object2");
            return;
        }
        if (!sendToObject("lab6_object3", "Object3", cmd)) {
            QMessageBox::warning(&w, "помилка", "не вдалося зв'язатися з Object3");
            return;
        }
    });

    QObject::connect(&app, &QApplication::aboutToQuit, []() {
        QLocalSocket s;
        s.connectToServer("lab6_object2");
        if (s.waitForConnected(300)) sendCmd(s, "QUIT\n");
        QLocalSocket s2;
        s2.connectToServer("lab6_object3");
        if (s2.waitForConnected(300)) sendCmd(s2, "QUIT\n");
    });

    w.resize(400, 200);
    w.show();
    return app.exec();
}