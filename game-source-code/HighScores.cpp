#include "HighScores.h"

#include <algorithm>
#include <cctype>
#include <fstream>

HighScores::HighScores(const std::string &file_path,
                       std::size_t maximum_entries)
    : file_path_(file_path), maximum_entries_(maximum_entries)
{
  Load();
}

void HighScores::Load()
{
  entries_.clear();

  std::ifstream file(file_path_);
  HighScoreEntry entry;
  while (file >> entry.initials >> entry.score)
  {
    if (entry.score >= 0)
    {
      entries_.push_back({NormaliseInitials(entry.initials), entry.score});
    }
  }

  SortAndLimit();
}

void HighScores::Save() const
{
  std::ofstream file(file_path_);
  for (const HighScoreEntry &entry : entries_)
  {
    file << entry.initials << ' ' << entry.score << '\n';
  }
}

bool HighScores::Qualifies(int score) const
{
  return score >= 0 &&
         (entries_.size() < maximum_entries_ ||
          score > entries_.back().score);
}

bool HighScores::Add(const std::string &initials, int score)
{
  if (!Qualifies(score))
  {
    return false;
  }

  entries_.push_back({NormaliseInitials(initials), score});
  SortAndLimit();
  Save();
  return true;
}

const std::vector<HighScoreEntry> &HighScores::GetEntries() const
{
  return entries_;
}

std::string HighScores::NormaliseInitials(const std::string &initials)
{
  std::string result;

  for (unsigned char character : initials)
  {
    if (std::isalpha(character) && result.size() < 3)
    {
      result += static_cast<char>(std::toupper(character));
    }
  }

  return result.empty() ? "AAA" : result;
}

void HighScores::SortAndLimit()
{
  std::sort(entries_.begin(), entries_.end(),
            [](const HighScoreEntry &left, const HighScoreEntry &right)
            { return left.score > right.score; });

  if (entries_.size() > maximum_entries_)
  {
    entries_.resize(maximum_entries_);
  }
}