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

#ifndef IMAGEDATA_H
#define IMAGEDATA_H

#include <QByteArray>
#include <QImage>
#include <QString>

/*!
    \headerfile ImageData.h <ImageData.h>
    \inmodule QImageCache
    \brief Contains downloaded image data used by QImageCache.

    ImageData bundles a decoded QImage, raw bytes, and MIME type together.
*/

/*!
    \struct ImageData
    \inmodule QImageCache
    \brief Contains downloaded image data used by QImageCache.

    \list
    \li \c image: Decoded QImage (used to verify the image is loadable)
    \li \c rawData: Original bytes to write to disk
    \li \c mimeType:  MIME type (e.g. \c "image/jpeg"), used to choose the
        file extension
    \endlist

    Call isValid() to check whether both the image and raw data are present.
*/
struct ImageData {
    QImage image;       //!< Decoded image.
    QByteArray rawData; //!< Original bytes (written to the disk cache).
    QString mimeType;   //!< MIME type (e.g. "image/jpeg").

    /*!
        Returns \c true if the image is non-null and rawData is non-empty.
    */
    inline bool isValid() const { return !image.isNull() && !rawData.isEmpty(); }
};

#endif // IMAGEDATA_H
