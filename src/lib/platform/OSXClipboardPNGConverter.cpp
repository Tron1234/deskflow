/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "platform/OSXClipboardPNGConverter.h"

#include "base/Log.h"
#include "platform/OSXClipboardBMPConverter.h"

#include <QBuffer>
#include <QImage>

IClipboard::Format OSXClipboardPNGConverter::getFormat() const
{
  return IClipboard::Format::Bitmap;
}

CFStringRef OSXClipboardPNGConverter::getOSXFormat() const
{
  return CFSTR("public.png");
}

std::string OSXClipboardPNGConverter::fromIClipboard(const std::string &dib) const
{
  OSXClipboardBMPConverter bmpConverter;
  const std::string bmp = bmpConverter.fromIClipboard(dib);
  if (bmp.empty()) {
    return std::string();
  }
  QImage image;
  if (!image.loadFromData(reinterpret_cast<const uchar *>(bmp.data()), static_cast<int>(bmp.size()), "BMP")) {
    LOG_DEBUG("rejecting clipboard bitmap, could not decode bmp for png conversion");
    return std::string();
  }
  QByteArray png;
  QBuffer buffer(&png);
  buffer.open(QIODevice::WriteOnly);
  if (!image.save(&buffer, "PNG")) {
    return std::string();
  }
  return std::string(png.constData(), static_cast<size_t>(png.size()));
}

std::string OSXClipboardPNGConverter::toIClipboard(const std::string &png) const
{
  QImage image;
  if (!image.loadFromData(reinterpret_cast<const uchar *>(png.data()), static_cast<int>(png.size()), "PNG")) {
    LOG_DEBUG("rejecting clipboard png, could not decode");
    return std::string();
  }
  QByteArray bmp;
  QBuffer buffer(&bmp);
  buffer.open(QIODevice::WriteOnly);
  if (!image.save(&buffer, "BMP")) {
    return std::string();
  }
  OSXClipboardBMPConverter bmpConverter;
  return bmpConverter.toIClipboard(std::string(bmp.constData(), static_cast<size_t>(bmp.size())));
}
