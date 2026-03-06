#include <iostream>
#include <string>
#include <vector>
#include "SocialEngine.h"

int main(int argc, char* argv[]) {
    static SocialEngine engine;

    // Load initial data only if the database is empty
    if (engine.isEmpty()) {
        for(int i=1; i<=10; ++i) engine.addUser(i, "User " + std::to_string(i));
        // Alice (1) friends with 2 and 3
        engine.addFriendship(1, 2);
        engine.addFriendship(1, 3);
        // User 2 friends with 4 and 5
        engine.addFriendship(2, 4);
        engine.addFriendship(2, 5);
        // User 3 friends with 5 and 6
        engine.addFriendship(3, 5);
        engine.addFriendship(3, 6);
        // This makes User 5 the strongest recommendation for Alice (2 mutuals)
    }

    if (argc < 2) return 1;

    std::string command = argv[1];

    if (command == "get_recommendations") {
        if (argc < 3) return 1;
        std::vector<int> recs = engine.getRecommendedFriends(std::stoi(argv[2]));
        std::cout << "[";
        for (size_t i = 0; i < recs.size(); ++i) {
            std::cout << recs[i] << (i == recs.size() - 1 ? "" : ",");
        }
        std::cout << "]" << std::endl;
    }
    else if (command == "get_mutuals") {
        if (argc < 4) return 1;
        std::vector<int> mutuals = engine.getMutualFriends(std::stoi(argv[2]), std::stoi(argv[3]));
        std::cout << "[";
        for (size_t i = 0; i < mutuals.size(); ++i) {
            std::cout << mutuals[i] << (i == mutuals.size() - 1 ? "" : ",");
        }
        std::cout << "]" << std::endl;
    } 
    else if (command == "get_top_posts") {
        std::vector<Post*> top = engine.getTopKPosts(20);
        std::cout << "[";
        for (size_t i = 0; i < top.size(); ++i) {
            std::cout << "{\"id\":" << top[i]->id << ",\"content\":\"" << top[i]->content << "\",\"likes\":" << top[i]->likes << "}";
            if (i < top.size() - 1) std::cout << ",";
        }
        std::cout << "]" << std::endl;
    }
    else if (command == "add_post") {
        if (argc < 4) return 1;
        engine.createPost(std::stoi(argv[2]), argv[3]);
        std::cout << "{\"status\":\"success\"}" << std::endl;
    }
    else if (command == "add_friend") {
        if (argc < 4) return 1;
        engine.addFriendship(std::stoi(argv[2]), std::stoi(argv[3]));
        std::cout << "{\"status\":\"success\"}" << std::endl;
    }
    else if (command == "undo") {
        std::string result = engine.undoLastAction();
        std::cout << "{\"message\":\"" << result << "\",\"status\":\"success\"}" << std::endl;
    }
    else if (command == "search_user") {
        if (argc < 3) return 1;
        User* u = engine.searchUser(std::stoi(argv[2]));
        if (u) std::cout << "{\"id\":" << u->id << ",\"name\":\"" << u->username << "\"}" << std::endl;
        else std::cout << "" << std::endl;
    }
    else if (command == "like_post") {
        if (argc < 3) return 1;
        engine.likePost(std::stoi(argv[2]));
        std::cout << "{\"status\":\"success\"}" << std::endl;
    }
    else if (command == "request_friend") {
        if (argc < 3) return 1;
        engine.addFriendRequest(std::stoi(argv[2]));
        std::cout << "{\"status\":\"success\",\"count\":" << engine.getRequestCount() << "}" << std::endl;
    }
    else if (command == "process_request") {
        int id = engine.processNextRequest();
        std::cout << "{\"id\":" << id << ",\"status\":\"success\"}" << std::endl;
    }

    return 0;
}
