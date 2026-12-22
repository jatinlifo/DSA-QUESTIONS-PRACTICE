// You are given a string s and an array of strings words. All the strings of words are of the same length.

// A concatenated string is a string that exactly contains all the strings of any permutation of words concatenated.

// For example, if words = ["ab","cd","ef"], then "abcdef", "abefcd", "cdabef", "cdefab", "efabcd", and "efcdab" are all concatenated strings. "acdbef" is not a concatenated string because it is not the concatenation of any permutation of words.
// Return an array of the starting indices of all the concatenated substrings in s. You can return the answer in any order.

 

// Example 1:

// Input: s = "barfoothefoobarman", words = ["foo","bar"]

// Output: [0,9]

// Explanation:

// The substring starting at 0 is "barfoo". It is the concatenation of ["bar","foo"] which is a permutation of words.
// The substring starting at 9 is "foobar". It is the concatenation of ["foo","bar"] which is a permutation of words.

// Example 2:

// Input: s = "wordgoodgoodgoodbestword", words = ["word","good","best","word"]

// Output: []

// Explanation:

// There is no concatenated substring.

// Example 3:

// Input: s = "barfoofoobarthefoobarman", words = ["bar","foo","the"]

// Output: [6,9,12]

// Explanation:

// The substring starting at 6 is "foobarthe". It is the concatenation of ["foo","bar","the"].
// The substring starting at 9 is "barthefoo". It is the concatenation of ["bar","the","foo"].
// The substring starting at 12 is "thefoobar". It is the concatenation of ["the","foo","bar"].

 

// Constraints:

// 1 <= s.length <= 104
// 1 <= words.length <= 5000
// 1 <= words[i].length <= 30
// s and words[i] consist of lowercase English letters.


#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>

using namespace std;


class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        
        /*
        we can apply sliding window as word by word 
        Do the draw run then you will understand the approach
        
        using offest 0 to l
        cover all possible substring 

        do the draw run on offset
        */

        int n = s.length();
        int m = words.size();
        int l = words[0].length();

        vector<int> ans;

        if (m * l > n) {
            return ans;
        }

        unordered_map<string, int> map;

        for (string word : words) {
            map[word]++;
        }

        for (int offset = 0; offset < l; ++offset) {

            int left = offset;
            int count = 0;
            unordered_map<string, int> curr;

            for (int right = offset; right + l <= n; right += l) {

                string word = s.substr(right, l);

                // case 1: my current word doest not exist in My words break current substring 
                if (!map.count(word)) {
                    curr.clear(); // break current substring clear total have calculated 
                    count = 0;
                    left = right + l;

                    continue;
                }

                curr[word]++;
                count++;

                // my current word ka count > ho gaya shrink the window
                while (curr[word] > map[word]) {

                    string leftWord = s.substr(left, l);

                    curr[leftWord]--;
                    count--;
                    left += l;
                }

                if (count == m) {
                    ans.push_back(left);
                }
            }

        }

        return ans;
    }
};



int main () {

    string s = "barfoothefoobarman";
    vector<string> words = {"foo", "bar"};

    Solution obj;

    vector<int> ans = obj.findSubstring(s, words);

    cout << "==============Answer============" << endl;

    for (int i = 0; i < ans.size(); ++i) {

        cout << i+1 << "  index is : " << ans[i] << endl;
    }

    return 0;
}