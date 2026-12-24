#include "StringOps.h"
using namespace std;

// Q1
bool equalStrings(const string& s, const string& t)
{
    if (s.length() != t.length())
        return false;

    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] != t[i])
            return false;

    return true;
}

// Q2
bool isPrefix(const string& s, const string& t)
{
    if (s.length() > t.length())
        return false;

    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] != t[i])
            return false;

    return true;
}

bool isSuffix(const string& s, const string& t)
{
    if (s.length() > t.length())
        return false;

    int start = (int)t.length() - (int)s.length();

    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] != t[start + i])
            return false;

    return true;
}

// Q3
int matchLength(const string& text,
    const string& pattern, int shift)
{
    int n = (int)text.length();
    int m = (int)pattern.length();
    int j = 0;

    if (shift < 0 || shift >= n)
        return 0;

    while (j < m && j < n - shift &&
        text[shift + j] == pattern[j])
    {
        j++;
    }

    return j;
}

// Q4
MatchResult naiveSearch(const string& text,
    const string& pattern)
{
    MatchResult result;
    result.comparisons = 0;

    int n = (int)text.length();
    int m = (int)pattern.length();

    if (m == 0)
        return result;

    for (int s = 0; s <= n - m; s++)
    {
        int j = matchLength(text, pattern, s);

        if (j == m)
        {
            result.shifts.push_back(s);
            result.comparisons += m;
        }
        else
        {
            result.comparisons += j + 1;
        }
    }

    return result;
}

// Q5
int longestPrefixSuffix(const string& s)
{
    for (int k = (int)s.length() - 1; k > 0; k--)
    {
        if (isSuffix(s.substr(0, k), s))
            return k;
    }

    return 0;
}

// Q6
vector<int> computeLPS(const string& pattern)
{
    int m = (int)pattern.length();
    vector<int> lps(m, 0);

    int len = 0;
    int i = 1;

    while (i < m)
    {
        if (pattern[i] == pattern[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else if (len > 0)
        {
            len = lps[len - 1];
        }
        else
        {
            lps[i] = 0;
            i++;
        }
    }

    return lps;
}

// Q7
MatchResult kmpSearch(const string& text,
    const string& pattern)
{
    MatchResult result;
    result.comparisons = 0;

    int n = (int)text.length();
    int m = (int)pattern.length();

    if (m == 0)
        return result;

    vector<int> lps = computeLPS(pattern);

    int i = 0;
    int j = 0;

    while (i < n)
    {
        result.comparisons++;

        if (text[i] == pattern[j])
        {
            i++;
            j++;

            if (j == m)
            {
                result.shifts.push_back(i - m);
                j = lps[m - 1];
            }
        }
        else if (j > 0)
        {
            j = lps[j - 1];
        }
        else
        {
            i++;
        }
    }

    return result;
}

// Given
vector<int> lpsByDefinition(const string& pattern)
{
    vector<int> lps;

    for (int q = 0; q < (int)pattern.length(); q++)
    {
        int value = longestPrefixSuffix(
            pattern.substr(0, q + 1));

        lps.push_back(value);
    }

    return lps;
}