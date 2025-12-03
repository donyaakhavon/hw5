#ifndef RECCHECK
// For debugging
#include <iostream>
// For std::remove
#include <algorithm> 
#include <map>
#include <set>
#endif

#include "wordle.h"
#include "dict-eng.h"
using namespace std;


// Add prototypes of helper functions here
static void
searchWords(string& pattern, int idx, int blanksLeft, string& floatingLeft, const set<string>& dict, set<string>& results)

{
  // base case

  if (idx == (int)pattern.size()) {
    if(floatingLeft.empty() && dict.find(pattern)!= dict.end()) {
      results.insert(pattern);
    }
    return;
  }
  // if this position is already fixed, move on.
  if(pattern[idx] != '-') {
    searchWords(pattern, idx+1, blanksLeft, floatingLeft, dict, results);
    return;
  }
  // this pos is a blank we have to fill. 
  // case 1: number of blanks equal number of flaoting letters left. 
  // then every reamining blank must use a floating letters
  if(blanksLeft == (int)floatingLeft.size()) {
    for(size_t i = 0; i < floatingLeft.size(); ++i) {
      char c = floatingLeft[i];

      // choose
      pattern[idx] = c;
      string backup = floatingLeft;
      floatingLeft.erase(i, 1); 

      // recurse
      searchWords(pattern,idx+1, blanksLeft -1, floatingLeft, dict, results);

      // undo
      floatingLeft = backup;
      pattern[idx] = '-';
    }
    return;
  }
  // case 2: we have more blanks than floating letters.
  // we can either place a floating letter or a non floating letter

  // first, place each floating letter
  for(size_t i = 0; i < floatingLeft.size(); ++i) {
    char c = floatingLeft[i];

    pattern[idx] = c;
    string backup = floatingLeft;
    floatingLeft.erase(i, 1);

    searchWords(pattern, idx+1, blanksLeft - 1, floatingLeft, dict, results);

    floatingLeft = backup;
    pattern[idx] = '-';
  }

  // second, place any non floating letter
  for(char c = 'a'; c <= 'z'; ++c) {
    // skip letters that must appear as floating, those are handled above
    if(floatingLeft.find(c) != string::npos) {
      continue;
    }
    pattern[idx] = c;
    searchWords(pattern, idx+1, blanksLeft - 1, floatingLeft, dict, results);
    pattern[idx] = '-';
  }

}

// Definition of primary wordle function
std::set<std::string> wordle(
    const std::string& in,
    const std::string& floating,
    const std::set<std::string>& dict)
{
    // Add your code here
    set<string> results;

    // start from the pattenr given by the user

    string pattern = in;
    string floatingLeft = floating;

    // count how many blanks remain to be filled

    int blanks = 0;
    for (char ch : pattern) {
      if(ch == '-') {
        ++blanks;
      }
    }
    // recursive searchW
    searchWords(pattern, 0, blanks, floatingLeft, dict, results);
    return results;

}



// Define any helper functions here
