#pragma once

#include <presets/UndoableVector.h>
#include <tools/Uuid.h>

namespace nlohmann
{
  template <typename A, typename B> struct adl_serializer<UndoableVector<A, B>>
  {
    static void to_json(json &j, const UndoableVector<A, B> &v)
    {
      v.forEach([&](B *a) { j.push_back(a->getUuid()); });
    }
  };

  template <> struct adl_serializer<Glib::ustring>
  {
    static void to_json(json &j, const Glib::ustring &v)
    {
      j = v.raw();
    }
  };

  template <> struct adl_serializer<Uuid>
  {
    static void to_json(json &j, const Uuid &v)
    {
      j = v.raw();
    }
  };
}
