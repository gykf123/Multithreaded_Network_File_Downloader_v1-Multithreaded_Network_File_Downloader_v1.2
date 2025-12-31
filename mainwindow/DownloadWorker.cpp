#include "DownloadWorker.h"
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QFile>
#include <QTimer>
#include <QNetworkRequest>
#include <QHttpPart>
#include <QDebug>

DownloadWorker::DownloadWorker(QObject *parent)
    : QObject(parent)
{
    m_manager = new QNetworkAccessManager(this);
}

DownloadWorker::~DownloadWorker()
{
    if (m_reply) {
        m_reply->deleteLater();
    }
    delete m_file;
}

void DownloadWorker::start(const QUrl &url, const QString &destFile)
{
    if (!url.isValid()) {
        emit error("Invalid URL");
        emit finished();
        return;
    }
    m_url = url;
    m_dest = destFile;

    qint64 existingSize = 0;
    m_file = new QFile(destFile);
    if (m_file->exists()) {
        existingSize = m_file->size();
    }
    if (!m_file->open(QIODevice::ReadWrite)) {
        emit error("Cannot open file for writing");
        emit finished();
        delete m_file; m_file = nullptr;
        return;
    }

    if (existingSize > 0) {
        m_file->seek(existingSize);
    }

    QNetworkRequest req(url);
    if (existingSize > 0) {
        QByteArray range = QByteArray("bytes=") + QByteArray::number(existingSize) + "-";
        req.setRawHeader("Range", range);
    }

    m_reply = m_manager->get(req);

    connect(m_reply, &QNetworkReply::readyRead, this, &DownloadWorker::onReadyRead);
    connect(m_reply, &QNetworkReply::finished, this, &DownloadWorker::onFinished);
    connect(m_reply, &QNetworkReply::downloadProgress, this, &DownloadWorker::onDownloadProgress);
}

void DownloadWorker::cancel()
{
    if (m_reply) {
        m_reply->abort();
    }
}

void DownloadWorker::pause()
{
    m_paused = true;
    if (m_reply) m_reply->abort();
}

void DownloadWorker::resume()
{
    if (!m_url.isValid()) return;
    m_paused = false;
    // reopen file in append/readwrite
    if (m_file) {
        m_file->close();
        delete m_file;
        m_file = nullptr;
    }
    start(m_url, m_dest);
}

void DownloadWorker::onReadyRead()
{
    if (m_file && m_reply)
        m_file->write(m_reply->readAll());
}

void DownloadWorker::onFinished()
{
    QNetworkReply::NetworkError err = m_reply->error();
    if (err != QNetworkReply::NoError) {
        if (err == QNetworkReply::OperationCanceledError && m_paused) {
            // paused
            if (m_file) {
                m_file->flush();
                m_file->close();
            }
            emit paused();
        } else {
            QString msg = m_reply->errorString();
            if (m_file) {
                m_file->close();
                m_file->remove();
            }
            emit error(msg);
        }
    } else {
        if (m_file) m_file->close();
        emit finished();
    }
    m_reply->deleteLater();
    m_reply = nullptr;
}

void DownloadWorker::onDownloadProgress(qint64 received, qint64 total)
{
    emit progress(received, total);
}
