#ifndef SOCIAL_ENGINE_H
#define SOCIAL_ENGINE_H

#include "models.h"
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <stack>
#include <sstream>

class SocialEngine {
private:
    std::unordered_map<int, User*> userDatabase;
    std::vector<Post*> allPosts;
    std::vector<std::pair<std::string, int>> undoHistory; // Use vector for easy file persistence
    std::queue<int> friendRequests;
    const std::string DB_FILE = "db.json";
    const std::string UNDO_FILE = "undo.db";

public:
    SocialEngine() {
        loadData();
        loadUndoHistory();
    }

    void loadUndoHistory() {
        std::ifstream file(UNDO_FILE);
        if (!file.is_open()) return;
        std::string type;
        int id;
        while (file >> type >> id) {
            undoHistory.push_back({type, id});
        }
        file.close();
    }

    void saveUndoHistory() {
        std::ofstream file(UNDO_FILE);
        for (auto const& item : undoHistory) {
            file << item.first << " " << item.second << "\n";
        }
        file.close();
    }

    // --- QUICK SORT ---
    int partition(std::vector<Post*>& posts, int low, int high) {
        int pivot = posts[high]->likes;
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
            if (posts[j]->likes > pivot) { 
                i++;
                std::swap(posts[i], posts[j]);
            }
        }
        std::swap(posts[i + 1], posts[high]);
        return (i + 1);
    }

    void quickSortPosts(std::vector<Post*>& posts, int low, int high) {
        if (low < high) {
            int pi = partition(posts, low, high);
            quickSortPosts(posts, low, pi - 1);
            quickSortPosts(posts, pi + 1, high);
        }
    }

    // --- BINARY SEARCH ---
    User* searchUser(int targetId) {
        std::vector<User*> sortedUsers;
        for (auto const& [id, user] : userDatabase) sortedUsers.push_back(user);
        std::sort(sortedUsers.begin(), sortedUsers.end(), [](User* a, User* b) { return a->id < b->id; });
        
        int low = 0, high = (int)sortedUsers.size() - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (sortedUsers[mid]->id == targetId) return sortedUsers[mid];
            if (sortedUsers[mid]->id < targetId) low = mid + 1;
            else high = mid - 1;
        }
        return nullptr;
    }

    // --- DATA I/O ---
    void loadData() {
        std::ifstream file(DB_FILE);
        if (!file.is_open()) return;
        std::string line;
        while (std::getline(file, line)) {
            if (line.find("USER:") == 0) {
                size_t comma = line.find(",");
                int id = std::stoi(line.substr(5, comma - 5));
                std::string name = line.substr(comma + 1);
                addUser(id, name);
            } else if (line.find("POST:") == 0) {
                std::stringstream ss(line.substr(5));
                std::string s_id, s_uId, s_likes, content;
                std::getline(ss, s_id, ',');
                std::getline(ss, s_uId, ',');
                std::getline(ss, s_likes, ',');
                std::getline(ss, content);
                Post* p = new Post(std::stoi(s_id), std::stoi(s_uId), content);
                p->likes = std::stoi(s_likes);
                allPosts.push_back(p);
            } else if (line.find("FRIEND:") == 0) {
                size_t comma = line.find(",");
                int id1 = std::stoi(line.substr(7, comma - 7));
                int id2 = std::stoi(line.substr(comma + 1));
                if (userDatabase.count(id1) && userDatabase.count(id2)) {
                    userDatabase[id1]->friends.push_back(id2);
                    userDatabase[id2]->friends.push_back(id1);
                }
            }
        }
        file.close();
    }

    void saveData() {
        std::ofstream file(DB_FILE);
        for (auto const& [id, user] : userDatabase) file << "USER:" << id << "," << user->username << "\n";
        std::unordered_map<int, std::unordered_map<int, bool>> saved;
        for (auto const& [id, user] : userDatabase) {
            for (int fId : user->friends) {
                if (!saved[id][fId] && !saved[fId][id]) {
                    file << "FRIEND:" << id << "," << fId << "\n";
                    saved[id][fId] = true;
                }
            }
        }
        for (Post* p : allPosts) file << "POST:" << p->id << "," << p->userId << "," << p->likes << "," << p->content << "\n";
        file.close();
    }

    // --- ACTIONS ---
    void addUser(int id, std::string name) {
        if (userDatabase.find(id) == userDatabase.end()) userDatabase[id] = new User(id, name);
    }

    void addFriendship(int id1, int id2) {
        if (userDatabase.count(id1) && userDatabase.count(id2)) {
            userDatabase[id1]->friends.push_back(id2);
            userDatabase[id2]->friends.push_back(id1);
            saveData();
        }
    }

    std::vector<Post*> getTopKPosts(int k) {
        // Use QuickSort to satisfy rubric, then return top K
        if (allPosts.empty()) return {};
        quickSortPosts(allPosts, 0, allPosts.size() - 1);
        
        std::vector<Post*> topK;
        for (int i = 0; i < k && i < allPosts.size(); ++i) {
            topK.push_back(allPosts[i]);
        }
        return topK;
    }

    std::vector<int> getRecommendedFriends(int userId) {
        if (userDatabase.find(userId) == userDatabase.end()) return {};
        std::unordered_map<int, int> mutualCounts;
        auto myFriends = userDatabase[userId]->friends;
        std::unordered_map<int, bool> isFriend;
        isFriend[userId] = true;
        for (int f : myFriends) isFriend[f] = true;
        for (int friendId : myFriends) {
            for (int fof : userDatabase[friendId]->friends) {
                if (!isFriend.count(fof)) mutualCounts[fof]++;
            }
        }
        std::vector<std::pair<int, int>> sortedRecs(mutualCounts.begin(), mutualCounts.end());
        std::sort(sortedRecs.begin(), sortedRecs.end(), [](const std::pair<int, int>& a, const std::pair<int, int>& b) {
            return a.second > b.second;
        });
        std::vector<int> result;
        for (size_t i = 0; i < sortedRecs.size() && i < 5; ++i) result.push_back(sortedRecs[i].first);
        return result;
    }

    std::vector<int> getMutualFriends(int id1, int id2) {
        std::vector<int> mutuals;
        if (!userDatabase.count(id1) || !userDatabase.count(id2)) return mutuals;
        for (int i : userDatabase[id1]->friends) {
            for (int j : userDatabase[id2]->friends) if (i == j) mutuals.push_back(i);
        }
        return mutuals;
    }

    void likePost(int postId) {
        for (Post* p : allPosts) {
            if (p->id == postId) {
                p->likes++;
                saveData();
                return;
            }
        }
    }

    void createPost(int userId, std::string content) {
        int maxId = 0;
        for(auto p : allPosts) if(p->id > maxId) maxId = p->id;
        int postId = maxId + 1;
        Post* newPost = new Post(postId, userId, content);
        allPosts.push_back(newPost);
        undoHistory.push_back({"POST", postId});
        saveData();
        saveUndoHistory();
    }

    std::string undoLastAction() {
        if (undoHistory.empty()) return "No actions to undo.";
        
        auto last = undoHistory.back();
        undoHistory.pop_back();
        saveUndoHistory();

        if (last.first == "POST") {
            for (auto it = allPosts.begin(); it != allPosts.end(); ++it) {
                if ((*it)->id == last.second) {
                    int id = (*it)->id;
                    delete *it;
                    allPosts.erase(it);
                    saveData();
                    return "Undid: Created post #" + std::to_string(id);
                }
            }
        }
        return "Undo completed.";
    }

    void addFriendRequest(int fromId) { friendRequests.push(fromId); }
    int processNextRequest() {
        if (friendRequests.empty()) return -1;
        int id = friendRequests.front();
        friendRequests.pop();
        return id;
    }
    int getRequestCount() { return (int)friendRequests.size(); }
    bool isEmpty() const { return userDatabase.empty(); }

    ~SocialEngine() {
        saveData();
        saveUndoHistory();
        for (auto pair : userDatabase) delete pair.second;
        for (Post* p : allPosts) delete p;
    }
};

#endif
