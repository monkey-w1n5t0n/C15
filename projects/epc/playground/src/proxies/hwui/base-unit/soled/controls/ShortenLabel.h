#pragma once
#include <proxies/hwui/controls/Label.h>
#include <glibmm/ustring.h>
#include <proxies/hwui/TextCropper.h>

class ShortenLabel : public Label
{
 public:
  ShortenLabel(const Glib::ustring &text, const Rect &pos);

 protected:
  StringAndSuffix shortenStringIfNeccessary(const std::shared_ptr<Font> &font,
                                            const StringAndSuffix &text) const override;
};