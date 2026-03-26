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

#ifndef QIMAGECACHE_H
#define QIMAGECACHE_H

#include <QDateTime>
#include <QString>
#include <QUrl>

#include "ImageData.h"

/*!
    \module QImageCache
    \title QImageCache C++ Classes
    \brief URL-keyed image disk cache for Qt applications.
*/

/*!
    \class QImageCache
    \inmodule QImageCache
    \brief Static class for caching images downloaded from the web to disk.

    QImageCache stores image files in
    QStandardPaths::CacheLocation/imagecache, using a truncated SHA-256 hash
    of the source URL as the filename. This makes it easy to serve cached
    images from a local web server or load them directly from disk.

    All methods are static and thread-safe for independent URLs. No instance
    needs to be created.

    \section1 Typical workflow

    \code
    // Build an ImageData object from downloaded bytes.
    ImageData data;
    data.image = downloadedImage;
    data.rawData = downloadedBytes;
    data.mimeType = "image/jpeg";

    // Cache it. Returns a bare filename like "a1b2c3d4e5f60718.jpeg".
    QString filename = QImageCache::saveImage(sourceUrl, data);

    // Later, serve it from cacheDir():
    QString fullPath = QImageCache::cacheDir() + "/" + filename;
    \endcode

    \section1 Cache eviction

    Call evictOlderThan() periodically to remove stale files:

    \code
    QDateTime cutoff = QDateTime::currentDateTime().addDays(-30);
    int removed = QImageCache::evictOlderThan(cutoff);
    \endcode

    \sa ImageData
*/
class QImageCache {
public:
    /*!
        Returns the absolute path to the image cache directory, creating it
        if it does not exist.

        The directory is located at
        \c{QStandardPaths::CacheLocation/imagecache}.
    */
    static QString cacheDir();

    /*!
        Saves \a imageData to the cache using \a url as the hash key.

        If the file already exists on disk the write is skipped. Returns a bare
        filename such as \c "a1b2c3d4e5f60718.jpeg" on success, or an empty
        string if \a imageData is invalid or the write fails.
    */
    static QString saveImage(const QUrl& url, const ImageData& imageData);

    /*!
        Deletes cached image files whose modification time is older than
        \a cutoff.

        Returns the number of files deleted.
    */
    static int evictOlderThan(const QDateTime& cutoff);

private:
    /*! \internal */
    static QString hashUrl(const QUrl& url);
    /*! \internal */
    static QString extensionForMimeType(const QString& mimeType);
};

#endif // QIMAGECACHE_H
