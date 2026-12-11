/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "platform/OSXClipboard.h"

// Local patch: macOS screenshots and most image copies put PNG (and TIFF) on
// the pasteboard, never BMP, so the BMP-only converter never grabbed them.
// This converter bridges public.png to the protocol bitmap format.
class OSXClipboardPNGConverter : public IOSXClipboardConverter
{
public:
  OSXClipboardPNGConverter() = default;
  ~OSXClipboardPNGConverter() override = default;

  IClipboard::Format getFormat() const override;
  CFStringRef getOSXFormat() const override;

  std::string fromIClipboard(const std::string &) const override;
  std::string toIClipboard(const std::string &) const override;
};
