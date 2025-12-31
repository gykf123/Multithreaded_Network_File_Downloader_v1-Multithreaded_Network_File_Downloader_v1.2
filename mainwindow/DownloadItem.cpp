#include "DownloadItem.h"
#include "DownloadWorker.h"
#include <QThread>
#include <QUrl>
#include <QFileInfo>
#include <QDir>

DownloadItem::DownloadItem(const QUrl &url, QObject *parent)
    : QObject(parent), m_url(url.toString())
{
}

DownloadItem::~DownloadItem()
{
    if (m_thread) {
        m_thread->quit();
        m_thread->wait();
        delete m_thread;
    }
}

void DownloadItem::start()
{
    if (m_status == "downloading") return;
    m_status = "downloading";
    emit statusChanged();

    m_thread = new QThread;
    m_worker = new DownloadWorker;
    m_worker->moveToThread(m_thread);

    connect(m_thread, &QThread::started, [this]() {
        QUrl url(m_url);
        QString fileName = QFileInfo(url.path()).fileName();
        if (fileName.isEmpty()) fileName = "download.bin";
        QString dest = m_dest.isEmpty() ? (QDir::currentPath() + QDir::separator() + fileName) : m_dest;
        QMetaObject::invokeMethod(m_worker, "start", Qt::QueuedConnection,
                                  Q_ARG(QUrl, url), Q_ARG(QString, dest));
    });

    connect(m_worker, &DownloadWorker::progress, this, &DownloadItem::onProgress);
    connect(m_worker, &DownloadWorker::finished, this, &DownloadItem::onFinished);
    connect(m_worker, &DownloadWorker::error, this, &DownloadItem::onError);
    connect(m_worker, &DownloadWorker::paused, this, [this]() {
        m_status = "paused";
        emit statusChanged();
    });

    connect(m_worker, &DownloadWorker::finished, m_thread, &QThread::quit);
    connect(m_worker, &DownloadWorker::finished, m_worker, &QObject::deleteLater);
    connect(m_thread, &QThread::finished, m_thread, &QObject::deleteLater);

    m_thread->start();
}

void DownloadItem::cancel()
{
    if (m_worker) {
        QMetaObject::invokeMethod(m_worker, "cancel", Qt::QueuedConnection);
    }
    m_status = "canceled";
    emit statusChanged();
}

void DownloadItem::pause()
{
    if (m_worker) {
        QMetaObject::invokeMethod(m_worker, "pause", Qt::QueuedConnection);
    }
    m_status = "pausing";
    emit statusChanged();
}

void DownloadItem::resume()
{
    if (m_status == "paused" || m_status == "error") {
        // Create a new worker/thread and start again
        start();
    }
}

void DownloadItem::setDestination(const QString &dest)
{
    m_dest = dest;
}

void DownloadItem::onProgress(qint64 received, qint64 total)
{
    int p = 0;
    if (total > 0) p = int((received * 100) / total);
    m_progress = p;
    emit progressChanged();
}

void DownloadItem::onFinished()
{
    m_status = "finished";
    emit statusChanged();
}

void DownloadItem::onError(const QString &msg)
{
    Q_UNUSED(msg)
    m_status = "error";
    emit statusChanged();
}
