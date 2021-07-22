
// /pm/banks = {banks:[u]}
// /pm/selection = {midi:u, selected:u}
// /pm/bank[u]/presets = {presets:[u]}
// /pm/bank[u]/selection = {selected:u, loaded:u}
// /pm/preset[u] = {name:s, number:i, info:s, color:i}

// generated
// C++

#include <string>
#include <vector>
#include <tuple>

namespace Topics
{
  struct PmBanks
  {
    std::vector<std::string> banks;
  };

  struct PmSelection
  {
    std::string midi;
    std::string selected;
  };

  struct PmBankPresets
  {
    std::string bank;
    std::vector<std::string> presets;
  };

  struct PmBankSelection
  {
    std::string bank;
    std::vector<std::string> presets;
  };

  struct PmPreset
  {
    std::string name;
    int number;
    std::string info;
    int color;
  };

  void update(const PmBanks &t)
  {
    socket.write({ "/pm/banks", t.banks });
  }

  void update(const PmSelection &t)
  {
    socket.write({ "/pm/selection", { "midi", t.midi, "selected", t.selected } });
  }

  void update(const PmBankPresets &t);
}

// generated java:
class JTopics
{
  class pm
  {
    class presets
    {
    };
  };
};

// java:    class TopicPmPreset { String name; int number; String info; int color; }
// TS:      class TopicPmPreset { String name; int number; String info; int color; }
// json:    { "topicPmPreset": { "name": "", "number": 0, "info": "", color: 0 }
