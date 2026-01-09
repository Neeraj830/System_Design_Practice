#include <bits/stdc++.h>
using namespace std;

class Twitter {
    static int timeStamp;

    struct Tweet {
        int id, time;
        Tweet* next;
        Tweet(int id) : id(id), time(timeStamp++), next(nullptr) {}
    };

    struct User {
        int id;
        unordered_set<int> followed;
        Tweet* head;
        User(int id) : id(id), head(nullptr) {
            followed.insert(id);
        }
        void follow(int uid) {
            followed.insert(uid);
        }
        void unfollow(int uid) {
            if (uid != id) followed.erase(uid);
        }
        void post(int tweetId) {
            Tweet* t = new Tweet(tweetId);
            t->next = head;
            head = t;
        }
    };

    unordered_map<int, User*> users;

public:
    void postTweet(int userId, int tweetId) {
        if (!users.count(userId))
            users[userId] = new User(userId);
        users[userId]->post(tweetId);
    }

    vector<int> getNewsFeed(int userId) {
        vector<int> res;
        if (!users.count(userId)) return res;

        auto cmp = [](Tweet* a, Tweet* b) {
            return a->time < b->time;
        };

        priority_queue<Tweet*, vector<Tweet*>, decltype(cmp)> pq(cmp);

        for (int uid : users[userId]->followed) {
            if (users.count(uid) && users[uid]->head)
                pq.push(users[uid]->head);
        }

        while (!pq.empty() && res.size() < 10) {
            Tweet* t = pq.top();
            pq.pop();
            res.push_back(t->id);
            if (t->next) pq.push(t->next);
        }
        return res;
    }

    void follow(int followerId, int followeeId) {
        if (!users.count(followerId))
            users[followerId] = new User(followerId);
        if (!users.count(followeeId))
            users[followeeId] = new User(followeeId);
        users[followerId]->follow(followeeId);
    }

    void unfollow(int followerId, int followeeId) {
        if (users.count(followerId))
            users[followerId]->unfollow(followeeId);
    }
};

int Twitter::timeStamp = 0;

int main() {
    Twitter t;
    t.postTweet(1, 5);
    t.postTweet(1, 3);
    t.postTweet(2, 101);
    t.follow(1, 2);

    vector<int> feed = t.getNewsFeed(1);
    for (int x : feed) cout << x << " ";
    cout << endl;

    t.unfollow(1, 2);
    feed = t.getNewsFeed(1);
    for (int x : feed) cout << x << " ";
}
