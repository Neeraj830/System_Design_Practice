#include <bits/stdc++.h>
using namespace std;

class HitCounter {
    queue<int> q;
public:
    void hit(int timestamp) {
        q.push(timestamp);
    }

    int getHits(int timestamp) {
        while (!q.empty() && timestamp - q.front() >= 300) {
            q.pop();
        }
        return q.size();
    }
};

int main() {
    HitCounter hc;
    hc.hit(1);
    hc.hit(2);
    hc.hit(3);
    cout << hc.getHits(4) << endl;
    hc.hit(300);
    cout << hc.getHits(300) << endl;
    cout << hc.getHits(301) << endl;
}
