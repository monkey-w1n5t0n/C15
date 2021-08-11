#include "ShortenLabel.h"

ShortenLabel::ShortenLabel(const Glib::ustring &text, const Rect &pos)
    : Label(StringAndSuffix { text }, pos)
{
}

StringAndSuffix ShortenLabel::shortenStringIfNeccessary(const std::shared_ptr<Font> &font,
                                                        const StringAndSuffix &text) const
{
  return StringAndSuffix { TextCropper::shortenStringIfNeccessary(font, text.text, getPosition().getWidth()) };
}
