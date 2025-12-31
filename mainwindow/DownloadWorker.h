#pragma once
#include <QObject>
#include <QUrl>

class QNetworkAccessManager;
class QNetworkReply;
class QFile;

class DownloadWorker : public QObject {
    Q_OBJECT
public:
    explicit DownloadWorker(QObject *parent = nullptr);
    ~DownloadWorker();

public slots:
    void start(const QUrl &url, const QString &destFile);
    void cancel();
    void pause();
    void resume();

signals:
    void progress(qint64 received, qint64 total);
    void finished();
    void paused();
    void error(const QString &message);

private slots:
    void onReadyRead();
    void onFinished();
    void onDownloadProgress(qint64, qint64);

private:
    QNetworkAccessManager *m_manager = nullptr;
    QNetworkReply *m_reply = nullptr;
    QFile *m_file = nullptr;
    QString m_dest;
};
