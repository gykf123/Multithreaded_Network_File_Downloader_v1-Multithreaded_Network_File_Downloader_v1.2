#include "DownloadManager.h"
#include "DownloadItem.h"

DownloadManager::DownloadManager(QObject *parent)
    : QObject(parent)
{
}

QQmlListProperty<DownloadItem> DownloadManager::downloads()
{
    return QQmlListProperty<DownloadItem>(this, m_downloads);
}

void DownloadManager::addDownload(const QString &url)
{
    QUrl u(url);
    DownloadItem *item = new DownloadItem(u, this);
    // set destination based on savePath if provided
    QString fileName = QFileInfo(u.path()).fileName();
    if (fileName.isEmpty()) fileName = "download.bin";
    QString dest = m_savePath.isEmpty() ? (QDir::currentPath() + QDir::separator() + fileName) : (m_savePath + QDir::separator() + fileName);
    item->setDestination(dest);

    m_downloads.append(item);
    m_queue.append(item);
    emit downloadsChanged();
    tryStartNext();
}

void DownloadManager::tryStartNext()
{
    int active = 0;
    for (auto it : m_downloads) {
        if (it->status() == "downloading") ++active;
    }
    while (active < m_maxConcurrent && !m_queue.isEmpty()) {
        DownloadItem *it = m_queue.takeFirst();
        it->start();
        ++active;
    }
}

void DownloadManager::pause(int index)
{
    if (index < 0 || index >= m_downloads.size()) return;
    auto it = m_downloads.at(index);
    it->pause();
}

void DownloadManager::resume(int index)
{
    if (index < 0 || index >= m_downloads.size()) return;
    auto it = m_downloads.at(index);
    // if queued, start immediately if concurrent slot available
    if (m_queue.contains(it)) {
        // move to front and try start
        m_queue.removeAll(it);
        m_queue.prepend(it);
        tryStartNext();
    } else {
        it->resume();
    }
}
