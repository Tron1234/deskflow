/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "platform/OSXClipboard.h"

// Local patch: carry a copied file (public.file-url) through the clipboard
// channel as "name\0content". The receiver writes it under
// ~/Downloads/DeskflowTransfer and puts a file URL on its pasteboard, so
// Cmd+C on one Mac and Cmd+V on the other works like Universal Control.
// Single regular file only; folders are rejected.
class OSXClipboardFileConverter : public IOSXClipboardConverter
{
public:
  OSXClipboardFileConverter() = default;
  ~OSXClipboardFileConverter() override = default;

  IClipboard::Format getFormat() const override;
  CFStringRef getOSXFormat() const override;

  std::string fromIClipboard(const std::string &) const override;
  std::string toIClipboard(const std::string &) const override;
};
