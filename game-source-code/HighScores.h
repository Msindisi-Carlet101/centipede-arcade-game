#ifndef HIGH_SCORES_H
#define HIGH_SCORES_H

#include <cstddef>
#include <string>
#include <vector>

struct HighScoreEntry
{
  std::string initials;
  int score = 0;
};

class HighScores
{
public:
  explicit HighScores(const std::string &file_path,
                      std::size_t maximum_entries = 5);

  void Load();
  void Save() const;
  bool Qualifies(int score) const;
  bool Add(const std::string &initials, int score);
  const std::vector<HighScoreEntry> &GetEntries() const;

private:
  static std::string NormaliseInitials(const std::string &initials);
  void SortAndLimit();

  std::string file_path_;
  std::size_t maximum_entries_;
  std::vector<HighScoreEntry> entries_;
};

#endif