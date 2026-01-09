#include <bits/stdc++.h>
using namespace std;

class Codec {
    unordered_map<string, string> mp;
    unordered_map<string, string> rev;
    string base = "http://short.ly/";
    int id = 1;

public:
    string encode(string longUrl) {
        if (rev.count(longUrl))
            return base + rev[longUrl];
        string code;
        int n = id++;
        while (n) {
            int r = n % 36;
            code.push_back(r < 10 ? '0' + r : 'a' + r - 10);
            n /= 36;
        }
        reverse(code.begin(), code.end());
        mp[code] = longUrl;
        rev[longUrl] = code;
        return base + code;
    }

    string decode(string shortUrl) {
        string code = shortUrl.substr(base.size());
        return mp.count(code) ? mp[code] : "";
    }
};

int main() {
    Codec c;
    string s = c.encode("https://thegreatneeraj.com/design-tinyurl");
    cout << s << endl;
    cout << c.decode(s) << endl;
}
