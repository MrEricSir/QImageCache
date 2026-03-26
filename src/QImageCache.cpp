// MIT License
//
// Copyright (c) 2026 Eric Gregory <mrericsir@gmail.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include "QImageCache.h"
#include "QImageCacheLogging.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>

QString QImageCache::cacheDir()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + "/imagecache";
    QDir().mkpath(path);
    return path;
}

QString QImageCache::saveImage(const QUrl& url, const ImageData& imageData)
{
    if (!imageData.isValid()) {
        return "";
    }

    QString hash = hashUrl(url);
    QString ext = extensionForMimeType(imageData.mimeType);
    QString filename = hash + "." + ext;
    QString filePath = cacheDir() + "/" + filename;

    // Skip write if file already exists.
    if (QFile::exists(filePath)) {
        return filename;
    }

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly)) {
        return "";
    }

    file.write(imageData.rawData);
    file.close();

    return filename;
}

int QImageCache::evictOlderThan(const QDateTime& cutoff)
{
    QDir dir(cacheDir());
    if (!dir.exists()) {
        return 0;
    }

    int deleted = 0;
    QFileInfoList files = dir.entryInfoList(QDir::Files);
    for (const QFileInfo& info : files) {
        if (info.lastModified() < cutoff) {
            if (QFile::remove(info.absoluteFilePath())) {
                deleted++;
            }
        }
    }

    if (deleted > 0) {
        qCInfo(logImageCache) << "Image cache: evicted" << deleted << "expired files";
    }

    return deleted;
}

QString QImageCache::hashUrl(const QUrl& url)
{
    QByteArray hash = QCryptographicHash::hash(url.toEncoded(), QCryptographicHash::Sha256);
    return QString::fromLatin1(hash.toHex().left(16));
}

QString QImageCache::extensionForMimeType(const QString& mimeType)
{
    if (mimeType == "image/jpeg") {
        return "jpeg";
    } else if (mimeType == "image/png") {
        return "png";
    } else if (mimeType == "image/gif") {
        return "gif";
    } else if (mimeType == "image/webp") {
        return "webp";
    } else if (mimeType == "image/svg+xml") {
        return "svg";
    }
    return "bin";
}
