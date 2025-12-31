#pragma once
#include <QObject>
#include <QUrl>

class DownloadWorker;
class QThread;

class DownloadItem : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString url MEMBER m_url CONSTANT)
    Q_PROPERTY(int progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(QString status READ status NOTIFY statusChanged)
public:
    explicit DownloadItem(const QUrl &url, QObject *parent = nullptr);
    ~DownloadItem();

    Q_INVOKABLE void setDestination(const QString &dest);

    int progress() const { return m_progress; }
    QString status() const { return m_status; }

public slots:
    Q_INVOKABLE void start();
    Q_INVOKABLE void cancel();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void resume();

signals:
    void progressChanged();
    void statusChanged();

private slots:
    void onProgress(qint64 received, qint64 total);
    void onFinished();
    void onError(const QString &msg);

private:
    QString m_url;
    int m_progress = 0;
    QString m_status = "idle";
    DownloadWorker *m_worker = nullptr;
    QThread *m_thread = nullptr;
};
