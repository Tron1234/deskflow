/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "platform/OSXClipboardFileConverter.h"

#include "base/Log.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QUrl>

IClipboard::Format OSXClipboardFileConverter::getFormat() const
{
  return IClipboard::Format::File;
}

CFStringRef OSXClipboardFileConverter::getOSXFormat() const
{
  return CFSTR("public.file-url");
}

std::string OSXClipboardFileConverter::toIClipboard(const std::string &data) const
{
  const QUrl url(QString::fromUtf8(data.data(), static_cast<qsizetype>(data.size())));
  const QString path = url.toLocalFile();
  QFileInfo info(path);
  if (path.isEmpty() || !info.isFile()) {
    LOG_DEBUG("rejecting clipboard file, not a regular file: %s", qPrintable(path));
    return std::string();
  }
  QFile file(path);
  if (!file.open(QIODevice::ReadOnly)) {
    LOG_DEBUG("rejecting clipboard file, cannot read: %s", qPrintable(path));
    return std::string();
  }
  const QByteArray content = file.readAll();
  const QByteArray name = info.fileName().toUtf8();
  std::string result(name.constData(), static_cast<size_t>(name.size()));
  result.push_back('\0');
  result.append(content.constData(), static_cast<size_t>(content.size()));
  return result;
}

std::string OSXClipboardFileConverter::fromIClipboard(const std::string &data) const
{
  const size_t sep = data.find('\0');
  if (sep == std::string::npos || sep == 0) {
    return std::string();
  }
  QString name = QString::fromUtf8(data.data(), static_cast<qsizetype>(sep));
  name = QFileInfo(name).fileName();
  if (name.isEmpty()) {
    return std::string();
  }
  QDir dir(QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/DeskflowTransfer");
  if (!dir.mkpath(".")) {
    return std::string();
  }
  // Only the current clipboard file is kept; clear previous transfers.
  for (const QFileInfo &old : dir.entryInfoList(QDir::Files)) {
    QFile::remove(old.absoluteFilePath());
  }
  QString path = dir.filePath(name);
  const QFileInfo info(name);
  for (int i = 1; QFile::exists(path); ++i) {
    path = dir.filePath(QString("%1 (%2).%3").arg(info.completeBaseName()).arg(i).arg(info.suffix()));
  }
  QFile file(path);
  if (!file.open(QIODevice::WriteOnly)) {
    return std::string();
  }
  file.write(data.data() + sep + 1, static_cast<qint64>(data.size() - sep - 1));
  file.close();
  const QByteArray url = QUrl::fromLocalFile(path).toEncoded();
  return std::string(url.constData(), static_cast<size_t>(url.size()));
}
