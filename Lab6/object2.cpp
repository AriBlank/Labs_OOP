#include <QApplication>
#include <QWidget>
#include <QLocalServer>
#include <QLocalSocket>
#include <QPainter>
#include <QTimer>
#include <QRandomGenerator>
#include <QClipboard>
#include <QVector>
#include <QCloseEvent>

class Object2Window : public QWidget {
public:
    Object2Window() {
        resize(500, 400);
        setWindowTitle("Object2 - вектор");
        move(50, 320);
        _server = new QLocalServer(this);
        if (!_server->listen("lab6_object2")) {
            QTimer::singleShot(0, qApp, &QApplication::quit);
            return;
        }
        connect(_server, &QLocalServer::newConnection, this, [this]() { onConn(); });
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.fillRect(rect(), Qt::white);
        p.setPen(Qt::black);
        if (_data.isEmpty()) { //якщо дані ще не встигли згенеруватися
            p.drawText(rect(), Qt::AlignCenter, "немає даних");
            return;
        }
        const int cols = 8; 
        int cw = (width() - 20) / cols;
        for (int i = 0; i < _data.size(); i++) {
            int x = 10 + (i % cols) * cw;
            int y = 25 + (i / cols) * 22;
            p.drawText(x, y, QString::number(_data[i], 'f', 3));
        }
    }
    //гарантує завершення процесу
    void closeEvent(QCloseEvent *e) override {
        e->accept();
        qApp->quit();          
    }

private:
    void onConn() {
        while (QLocalSocket *s = _server->nextPendingConnection()) {
            connect(s, &QLocalSocket::readyRead, this, [this, s]() { handle(s); });
            connect(s, &QLocalSocket::disconnected, s, &QObject::deleteLater);
        }
    }

    void handle(QLocalSocket *s) {
        while (s->canReadLine()) {
            QByteArray line = s->readLine().trimmed();
            if (line == "QUIT") {
                s->write("OK\n"); s->flush();
                QTimer::singleShot(30, qApp, &QApplication::quit);
            } else if (line.startsWith("RUN ")) {
                auto parts = line.split(' ');
                if (parts.size() == 4) {
                    generate(parts[1].toInt(), parts[2].toDouble(), parts[3].toDouble());
                    s->write("OK\n"); s->flush();
                }
            }
        }
    }

    void generate(int n, double mn, double mx) {
        _data.clear();
        _data.reserve(n);
        for (int i = 0; i < n; i++) {
            double r = QRandomGenerator::global()->generateDouble();
            _data.append(mn + r * (mx - mn));
        }
        QStringList parts;
        for (double v : _data) parts << QString::number(v, 'f', 6);
        QApplication::clipboard()->setText(parts.join(' '));
        update();
    }

    QLocalServer *_server;
    QVector<double> _data;
};

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    Object2Window w;
    w.show();
    return app.exec();
}