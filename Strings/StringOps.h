#pragma once
#include <string>
#include <vector>

struct MatchResult
{
    std::vector<int> shifts;
    int comparisons;
};

bool equalStrings(const std::string& s, const std::string& t);

bool isPrefix(const std::string& s, const std::string& t);
bool isSuffix(const std::string& s, const std::string& t);

int matchLength(const std::string& text,
    const std::string& pattern, int shift);

MatchResult naiveSearch(const std::string& text,
    const std::string& pattern);

int longestPrefixSuffix(const std::string& s);

std::vector<int> lpsByDefinition(const std::string& pattern);

std::vector<int> computeLPS(const std::string& pattern);

MatchResult kmpSearch(const std::string& text,
    const std::string& pattern);