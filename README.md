# QImageCache

[![Unit Tests](https://github.com/MrEricSir/QImageCache/workflows/CI/badge.svg)](https://github.com/MrEricSir/QImageCache/actions)

URL-keyed image disk cache for Qt applications. Saves images downloaded from
the web to a cache directory using SHA-256 and provides cache eviction as needed
for stale cache files.

## Project Origins

Originally developed for the [Fang newsreader](https://github.com/MrEricSir/Fang)
to cache news item images for offline viewing and fast local serving via an
embedded HTTP server.

## Quick Start

```cpp
#include "QImageCache.h"

// Build an ImageData object from downloaded bytes.
ImageData data;
data.image = QImage::fromData(downloadedBytes);
data.rawData = downloadedBytes;
data.mimeType = "image/jpeg";

// Cache it. Returns a bare filename like "a1b2c3d4e5f60718.jpeg".
QString filename = QImageCache::saveImage(sourceUrl, data);

// The file lives at:
QString fullPath = QImageCache::cacheDir() + "/" + filename;
```

Evict stale entries with:

```cpp
QDateTime cutoff = QDateTime::currentDateTime().addDays(-30);
int removed = QImageCache::evictOlderThan(cutoff);
```

## API

| Method | Description |
|--------|-------------|
| `QImageCache::cacheDir()` | Returns the cache directory path, creating it if it does not exist. This path includes the application name. |
| `QImageCache::saveImage(url, imageData)` | Writes image bytes to disk. Returns the filename, or empty string on failure. Skips the write if the file already exists. |
| `QImageCache::evictOlderThan(cutoff)` | Deletes files older than `cutoff`. Returns the number of files removed. |

`saveImage()` returns a bare filename (e.g. `"a1b2c3d4e5f60718.jpeg"`). If
you need a URL path for a web server route, prepend it yourself:

```cpp
QString webPath = "/images/" + QImageCache::saveImage(url, data);
```

For full details see [the documentation.](https://mrericsir.github.io/QImageCache/qimagecache.html)

## How To Include

The simplest way to include this library is via a submodule. You can use
the original repo or a forked version if you would like to modify it.

### Git Submodule

In the root directory of your project:

```bash
git submodule add https://github.com/MrEricSir/QImageCache.git external/QImageCache
git add .gitmodules
git commit -m "Add QImageCache submodule"
```

Then in your `CMakeLists.txt`:

```cmake
add_subdirectory(external/QImageCache)

target_link_libraries(YourApp PRIVATE QImageCache)
```


## Building and Running the Tests

```bash
cmake -B build
cmake --build build
ctest --test-dir build
```

## Documentation

QDoc documentation can be generated with:

```bash
cmake --build build --target QImageCache_docs
```

The HTML output will be written to `docs/html/`.

## Logging

QImageCache uses the Qt logging category `qimagecache`. Enable it with:

```
QT_LOGGING_RULES="qimagecache.info=true"
```

## Contributing

Found a bug? Want to propose an improvement? File
[a ticket](https://github.com/MrEricSir/QImageCache/issues) and/or submit
[a pull request](https://github.com/MrEricSir/QImageCache/pulls).

Contributions are welcome!
