#pragma once
#include <QObject>
#include <QQmlListProperty>

class DownloadItem;

class DownloadManager : public QObject {
    Q_OBJECT
    Q_PROPERTY(QQmlListProperty<DownloadItem> downloads READ downloads NOTIFY downloadsChanged)
    Q_PROPERTY(int maxConcurrent READ maxConcurrent WRITE setMaxConcurrent NOTIFY maxConcurrentChanged)
    Q_PROPERTY(QString savePath READ savePath WRITE setSavePath NOTIFY savePathChanged)
public:
    explicit DownloadManager(QObject *parent = nullptr);

    QQmlListProperty<DownloadItem> downloads();

    Q_INVOKABLE void addDownload(const QString &url);
    Q_INVOKABLE void pause(int index);
    Q_INVOKABLE void resume(int index);
    int maxConcurrent() const { return m_maxConcurrent; }
    void setMaxConcurrent(int v) { if (m_maxConcurrent==v) return; m_maxConcurrent=v; emit maxConcurrentChanged(); tryStartNext(); }
    QString savePath() const { return m_savePath; }
    void setSavePath(const QString &p) { if (m_savePath==p) return; m_savePath = p; emit savePathChanged(); }

signals:
    void downloadsChanged();
    void maxConcurrentChanged();
    void savePathChanged();

private:
    QList<DownloadItem*> m_downloads;
    QList<DownloadItem*> m_queue;
    int m_maxConcurrent = 3;
    QString m_savePath;
};
