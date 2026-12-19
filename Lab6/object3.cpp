#include <QApplication>
#include <QWidget>
#include <QLocalServer>
#include <QLocalSocket>
#include <QPainter>
#include <QTimer>
#include <QClipboard>
#include <QVector>
#include <algorithm>
#include <QCloseEvent>

class Object3Window : public QWidget {
public:
    Object3Window() {
        resize(500, 400);
        setWindowTitle("Object3 - графік");
        move(620, 320);
        _server = new QLocalServer(this);
        if (!_server->listen("lab6_object3")) {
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
        if (_data.size() < 2) {
            p.drawText(rect(), Qt::AlignCenter, "немає даних");
            return;
        }
        const int L = 50, R = width() - 20, T = 20, B = height() - 30; //координати області графіка
        //знаходження мін та макс значень з переданих значень
        double mn = _data[0], mx = _data[0];
        for (double v : _data) { mn = std::min(mn, v); mx = std::max(mx, v); }
        if (mx == mn) mx = mn + 1;
        int n = _data.size();

        //перетворює індекс у координати x та y
        auto X = [&](int i) { return L + int(double(i) / (n - 1) * (R - L)); };
        auto Y = [&](double v) { return B - int((v - mn) / (mx - mn) * (B - T)); };

        //малює вісі координат
        p.drawLine(L, B, R, B);
        p.drawLine(L, B, L, T);
        //малює текст для координати х
        p.drawText(5, Y(mn) - 5,  QString::number(mn, 'f', 2));
        p.drawText(5, Y(mx) + 12, QString::number(mx, 'f', 2));
        //малює текст для координати у
        p.drawText(X(0) - 5,   B + 15, "0");
        p.drawText(X(n - 1) - 10, B + 15, QString::number(n - 1));

        //малює лінії графіка від точки до точки
        p.setPen(QPen(QColor(0, 0, 200), 2));
        for (int i = 1; i < n; i++)
            p.drawLine(X(i - 1), Y(_data[i - 1]), X(i), Y(_data[i]));
    }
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
            } else if (line.startsWith("RUN")) {
                _data.clear();
                for (const QString &tok : QApplication::clipboard()->text()
                                           .split(' ', Qt::SkipEmptyParts))
                    _data.append(tok.toDouble());
                update();
                s->write("OK\n"); s->flush();
            }
        }
    }

    QLocalServer *_server;
    QVector<double> _data;
};

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    Object3Window w;
    w.show();
    return app.exec();
}